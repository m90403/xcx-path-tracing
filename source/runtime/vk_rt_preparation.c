#include "vk_rt_preparation.h"
#include "vk_rt_preparation_ranges.h"
#include "vk_rt_resources.h"
#include "vk_rt_hybrid.h"
#include "vk_exec.h"
#include <stdlib.h>
#include <string.h>

struct VkRtPreparation {
    unsigned references;
    struct VkRtPreparation *next;
    const GfxShader *shader;
    RtVertexFetch source;
    VkRtMaterialSnapshot snapshot;
    VkRtResources *resources;
};
void vk_rt_prepared_free(VkRtPrepared *p) { if (p) { free(p->ranges);free(p); } }
VkRtPreparation *vk_rt_preparation_retain(VkRtPreparation *p) { if (p) p->references++;return p; }
void vk_rt_preparation_release(VkRtPreparation *p,uint64_t fence) {
    while (p && !--p->references) {
        VkRtPreparation *next=p->next;vk_rt_material_snapshot_free(&p->snapshot);
        if (fence) vk_rt_resources_retire(p->resources,fence);else vk_rt_resources_destroy(p->resources);
        free(p);p=next;
    }
}
int vk_rt_preparation_capture(VkRtPreparation **list,VkExec *ex,const GfxShader *shader,const RtVertexFetch *source) {
    if (!list || !ex || !shader || !source || !source->count || source->index_size) return 0;
    int state;VkRtMaterial *pipeline=vk_rt_preparation_cache_request(shader,&state,NULL);
    if (state<0) return 0;
    VkRtPreparation *p=calloc(1,sizeof *p);if (!p) return 0;
    p->references=1;p->shader=shader;p->source=*source;p->resources=vk_rt_resources_create_compact(vk_ctx());
    if (!p->resources || !vk_exec_preparation_snapshot(ex,shader,pipeline,p->resources,&p->snapshot)) {
        vk_rt_preparation_release(p,ex->fence);return 0;
    }
    size_t at=0;unsigned writes=0;
    for (uint32_t i=0;i<p->snapshot.count;i++) for (uint32_t k=0;k<p->snapshot.writes[i].write.descriptorCount;k++,at++)
        writes+=p->snapshot.writable_buffers[at]!=0;
    if (!writes) { vk_rt_preparation_release(p,ex->fence);return 0; }
    // Immutable prefixes let a mesh retain exactly the preparation operations
    // that preceded its draw, even when a later part appends another operation.
    p->next=*list;*list=p;return 1;
}
static uint64_t address_of(const VkDescriptorBufferInfo *b) {
    VkBufferDeviceAddressInfo info={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=b->buffer};
    uint64_t base=vkGetBufferDeviceAddress(vk_ctx()->device,&info);
    return base && b->offset<=UINT64_MAX-base?base+b->offset:0;
}
int vk_rt_prepared_fetch(const VkRtPrepared *p,const RtVertexFetch *source,RtVertexFetch *out) {
    if (!source || !out || source==out) return 0;
    if (!vk_exec_vertex_sources_resolve(source,out)) return 0;
    for (unsigned i=0;i<32;i++) {
        const RtVertexAttribute *a=source->attributes+i;
        if (!(source->mask&(1u<<i)) || !a->address || !a->bytes) continue;
        uint64_t prefix=a->address%4;if (a->bytes>UINT64_MAX-prefix) return 0;
        VkDescriptorBufferInfo b;int found=find_range(p,a->address-prefix,a->bytes+prefix,&b);
        if (found<0) return 0;
        if (found) {
            if (prefix>UINT32_MAX-a->offset) return 0;
            out->attributes[i]=*a;out->attributes[i].address=address_of(&b);
            out->attributes[i].bytes=b.range;out->attributes[i].offset+=(uint32_t)prefix;
            if (!out->attributes[i].address) return 0;
        }
    }
    return 1;
}
static int uses_transform(const VkRtMaterialSnapshot *s,uint64_t owner) {
    size_t at=0;
    if (!owner || !s->native_buffers) return 0;
    for (uint32_t i=0;i<s->count;i++) for (uint32_t k=0;k<s->writes[i].write.descriptorCount;k++,at++)
        if (s->native_buffers[at].owner==owner) return 1;
    return 0;
}
int vk_rt_preparation_run(VkRtHybrid *pipeline,VkExec *ex,const VkRtMeshRecord *mesh,const RtSceneChunk *object,
    const float world[16],const float camera[14][4],float opacity,VkRtResources *resources,
    VkRtMaterialSnapshot *vertex,VkRtMaterialSnapshot *fragment) {
    if (!mesh || !vertex || !fragment) return 0;
    if (!mesh->preparation) return 1;
    if (!pipeline || !ex || !object || !resources || vertex->prepared) return 0;
    if (object->count!=1) return 0;
    // 0x9910b0 prepares against entry zero of the transform container; the
    // subsequent material draw can select a different per-part entry.
    VkRtMeshRecord root=*mesh;int root_found=0;
    for (uint32_t i=0;i<object->mesh_count;i++) {
        const RtSceneMesh *m=object->meshes+i;
        if (m->model!=mesh->identity.model || m->mesh!=mesh->identity.mesh || m->pass!=mesh->identity.pass) continue;
        if (m->transform_buffer<56ull*m->transform) return 0;
        root.identity.transform_buffer=m->transform_buffer-56ull*m->transform;root_found=1;break;
    }
    if (!root_found) return 0;
    size_t count=0;for (const VkRtPreparation *p=mesh->preparation;p;p=p->next) count++;
    if (count>SIZE_MAX/sizeof(VkRtPreparation*)) return 0;
    const VkRtPreparation **steps=malloc(count*sizeof *steps);VkRtPrepared *prepared=calloc(1,sizeof *prepared);
    if (!steps || !prepared) { free(steps);free(prepared);return 0; }
    size_t index=count;for (const VkRtPreparation *p=mesh->preparation;p;p=p->next) steps[--index]=p;
    int ok=1;
    for (size_t step=0;step<count && ok;step++) {
        const VkRtPreparation *p=steps[step];VkRtMaterialSnapshot source=p->snapshot,snapshot={0};
        source.pipeline=vk_rt_preparation_cache_request(p->shader,NULL,NULL);
        if (!source.pipeline || !vk_exec_material_copy(ex,&source,p->resources,resources,1,&snapshot)) { ok=0;break; }
        ok=vk_rt_mesh_pose_uniforms(mesh,ex,object,&snapshot) &&
            (!uses_transform(&snapshot,root.identity.transform_buffer) ||
                vk_rt_mesh_object_uniforms(&root,ex,object->placements[0].world,camera,opacity,&snapshot)) &&
            bind_ranges(prepared,&snapshot,1) && bind_ranges(prepared,&snapshot,0);
        RtVertexFetch fetch;VkDescriptorBufferInfo fetch_buffer,input,output;
        uint32_t n=p->source.count;
        if (ok) ok=vk_rt_prepared_fetch(prepared,&p->source,&fetch) &&
            vk_rt_resources_data(resources,&fetch,sizeof fetch,&fetch_buffer) &&
            vk_rt_resources_reserve(resources,(uint64_t)n*sizeof(RtVertexInput),&input) &&
            vk_rt_resources_reserve(resources,(uint64_t)n*sizeof(RtVertexOutput),&output);
        if (ok) {
            uint64_t source_address=address_of(&fetch_buffer),destination=address_of(&input);
            int restore=ex->in_pass;vk_exec_barrier(ex);rec_drain();ex->recorded++;
            uint32_t limit=vk_ctx()->props.limits.maxComputeWorkGroupCount[0],first=0;
            // Descriptor offsets retain the required Vulkan alignment while
            // original vertexIndex is carried in the fetched input record.
            uint64_t alignment=vk_ctx()->props.limits.minStorageBufferOffsetAlignment;uint32_t stride=1;
            while (alignment && (((uint64_t)stride*sizeof(RtVertexInput))%alignment ||
                ((uint64_t)stride*sizeof(RtVertexOutput))%alignment)) {
                if (stride>UINT32_MAX/2) { stride=0;break; }stride*=2;
            }
            if (!stride) { vk_rt_material_snapshot_free(&snapshot);ok=0;break; }
            limit=limit/stride*stride;
            ok=source_address && destination && limit;
            while (first<n && ok) {
                uint32_t batch=n-first;if (batch>limit) batch=limit;
                RtVertexFetchParameters parameters={source_address,destination,batch,first};
                VkDescriptorBufferInfo in=input,out=output;
                in.offset+=(uint64_t)first*sizeof(RtVertexInput);in.range=(uint64_t)batch*sizeof(RtVertexInput);
                out.offset+=(uint64_t)first*sizeof(RtVertexOutput);out.range=(uint64_t)batch*sizeof(RtVertexOutput);
                ok=vk_rt_hybrid_vertex_fetch_record(pipeline,ex->cb,&parameters) &&
                    vk_rt_material_record(snapshot.pipeline,ex->cb,ex->fence,snapshot.writes,snapshot.count,&in,&out,batch);
                first+=batch;
            }
            vk_exec_draw_new_cb();if (restore) vk_exec_pass_begin(ex);ex->dirty|=VK_EXEC_DIRTY_ALL;
        }
        vk_rt_material_snapshot_free(&snapshot);
    }
    if (ok) ok=bind_ranges(prepared,vertex,0) && bind_ranges(prepared,fragment,0);
    free(steps);
    if (!ok) { vk_rt_prepared_free(prepared);return 0; }
    vertex->prepared=prepared;return 1;
}
