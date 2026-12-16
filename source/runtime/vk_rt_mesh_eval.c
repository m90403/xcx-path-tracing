#include "vk_rt_mesh.h"
#include "vk_rt_resources.h"
#include "vk_rt_hybrid.h"
#include "vk_exec.h"
#include "rt_world_space.h"
#include "vk_rt_preparation.h"
#include <stdlib.h>
#include <string.h>

static uint64_t device_address(VkCtx *c,const VkDescriptorBufferInfo *buffer) {
    VkBufferDeviceAddressInfo info={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=buffer->buffer};
    uint64_t address=vkGetBufferDeviceAddress(c->device,&info);
    return address && buffer->offset<=UINT64_MAX-address?address+buffer->offset:0;
}
static int replace_uniform(uint64_t owner,uint64_t offset,const void *data,size_t bytes,
    VkRtResources *resources,VkRtMaterialSnapshot *snapshot) {
    if (!resources || !snapshot || !data || !bytes || !owner ||
        (snapshot->count && (!snapshot->writes || !snapshot->native_buffers || !snapshot->descriptors))) return -1;
    size_t descriptor=0;unsigned matches=0;
    for (uint32_t i=0;i<snapshot->count;i++) {
        VkWriteDescriptorSet *w=&snapshot->writes[i].write;
        for (uint32_t k=0;k<w->descriptorCount;k++,descriptor++) {
            const RtNativeBufferRef *ref=snapshot->native_buffers+descriptor;
            if (ref->owner!=owner || ref->offset!=offset) continue;
            if ((w->descriptorType!=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER && w->descriptorType!=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER) ||
                !w->pBufferInfo || !ref->generation) return -1;
            const VkPhysicalDeviceLimits *limits=&vk_ctx()->props.limits;
            if (bytes>(w->descriptorType==VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER?
                limits->maxUniformBufferRange:limits->maxStorageBufferRange)) return -1;
            VkDescriptorBufferInfo replacement;
            if (!vk_rt_resources_data(resources,data,bytes,&replacement)) return -1;
            // Descriptors belong to this fresh submission snapshot. Pair
            // construction follows this replacement, so cutout rays share it.
            snapshot->descriptors[descriptor].buffer=replacement;matches++;
        }
    }
    return (int)matches;
}
int vk_rt_mesh_animation_uniforms(const VkRtMeshRecord *mesh,const RtSceneAnimation *animation,
    VkRtResources *resources,VkRtMaterialSnapshot *snapshot,int required) {
    if (!mesh || !animation || animation->kind || animation->model!=mesh->identity.model || animation->size<16) return 0;
    int matches=replace_uniform(mesh->identity.animation_buffer,mesh->identity.animation_offset,
        animation->data,animation->size,resources,snapshot);
    return matches>=0 && (matches || !required);
}
int vk_rt_mesh_auxiliary_uniforms(const VkRtMeshRecord *mesh,const RtSceneAnimation *auxiliary,
    VkRtResources *resources,VkRtMaterialSnapshot *vertex,VkRtMaterialSnapshot *fragment) {
    if (!mesh || !auxiliary || auxiliary->kind!=1 || auxiliary->model!=mesh->identity.model ||
        !auxiliary->data || auxiliary->size%16 || mesh->identity.auxiliary_channel>=auxiliary->size/16) return 0;
    const void *data=(const unsigned char*)auxiliary->data+16ull*mesh->identity.auxiliary_channel;
    int a=replace_uniform(mesh->identity.auxiliary_buffer,mesh->identity.auxiliary_offset,data,16,resources,vertex);
    int b=replace_uniform(mesh->identity.auxiliary_buffer,mesh->identity.auxiliary_offset,data,16,resources,fragment);
    return a>=0 && b>=0 && a+b>0;
}
// Diagnostic: the numbered refusal of the last failed call below.
int vk_rt_mesh_why,vk_rt_mesh_why_detail;
int vk_rt_mesh_pose_uniforms(const VkRtMeshRecord *mesh,VkExec *ex,const RtSceneChunk *object,
    const VkRtMaterialSnapshot *snapshot) {
    if (!mesh || !ex || !object || !snapshot || object->owner!=mesh->identity.owner ||
        object->generation!=mesh->identity.generation || object->count!=1) return (vk_rt_mesh_why_detail=!object?30:object->count!=1?31:23,0);
    if (!object->buffer_count) return 1;
    if (!snapshot->native_buffers || !snapshot->writes) return (vk_rt_mesh_why_detail=24,0);
    size_t descriptor=0;unsigned matches=0;
    for (uint32_t i=0;i<snapshot->count;i++) {
        const VkWriteDescriptorSet *w=&snapshot->writes[i].write;
        for (uint32_t k=0;k<w->descriptorCount;k++,descriptor++) {
            const RtNativeBufferRef *ref=snapshot->native_buffers+descriptor;
            for (uint32_t b=0;b<object->buffer_count;b++) {
                const RtSceneBuffer *pose=object->buffers+b;if (pose->owner!=ref->owner) continue;
                if (pose->generation!=ref->generation ||
                    (w->descriptorType!=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER && w->descriptorType!=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER) ||
                    !w->pBufferInfo || !w->pBufferInfo[k].buffer || w->pBufferInfo[k].range<ref->size ||
                    ref->offset%4 || ref->size%4 || w->pBufferInfo[k].offset%4 || pose->size%4) return (vk_rt_mesh_why_detail=pose->generation!=ref->generation?25:29,0);
                if (ref->offset<pose->size) matches++;
            }
        }
    }
    if (!matches) return 1; // A fragment stage need not bind a skeleton.
    int restore_pass=ex->in_pass;vk_exec_barrier(ex);rec_drain();ex->recorded++;
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT|VK_ACCESS_2_MEMORY_READ_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,
        .dstAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT};
    VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(ex->cb,&dependency);descriptor=0;
    for (uint32_t i=0;i<snapshot->count;i++) {
        const VkWriteDescriptorSet *w=&snapshot->writes[i].write;
        for (uint32_t k=0;k<w->descriptorCount;k++,descriptor++) {
            const RtNativeBufferRef *ref=snapshot->native_buffers+descriptor;
            for (uint32_t b=0;b<object->buffer_count;b++) {
                const RtSceneBuffer *pose=object->buffers+b;
                if (pose->owner!=ref->owner || ref->offset>=pose->size) continue;
                uint64_t bytes=pose->size-ref->offset;if (bytes>ref->size) bytes=ref->size;
                for (uint64_t at=0;at<bytes;) {
                    uint64_t n=bytes-at;if (n>65536) n=65536; // Vulkan vkCmdUpdateBuffer byte limit.
                    vkCmdUpdateBuffer(ex->cb,w->pBufferInfo[k].buffer,w->pBufferInfo[k].offset+at,n,
                        (const unsigned char*)pose->data+ref->offset+at);at+=n;
                }
            }
        }
    }
    memory.srcStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT;memory.srcAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT;
    vkCmdPipelineBarrier2(ex->cb,&dependency);
    vk_exec_draw_new_cb();if (restore_pass) vk_exec_pass_begin(ex);ex->dirty|=VK_EXEC_DIRTY_ALL;return 1;
}
int vk_rt_mesh_object_uniforms(const VkRtMeshRecord *mesh,VkExec *ex,const float world[16],
    const float camera[14][4],float opacity,const VkRtMaterialSnapshot *snapshot) {
    if (!mesh || !ex || mesh->identity.kind!=RT_NATIVE_DRAW_OBJECT || !mesh->identity.transform_buffer ||
        !world || !camera || !snapshot || !snapshot->native_buffers || !snapshot->writes) return (vk_rt_mesh_why_detail=26,0);
    float data[60]={0};data[40]=opacity;if (!rt_world_object_uniform(data,world,camera)) return (vk_rt_mesh_why_detail=32,0);
    size_t descriptor=0;unsigned matches=0;
    for (uint32_t i=0;i<snapshot->count;i++) {
        const VkWriteDescriptorSet *w=&snapshot->writes[i].write;
        for (uint32_t k=0;k<w->descriptorCount;k++,descriptor++) {
            const RtNativeBufferRef *ref=snapshot->native_buffers+descriptor;
            if (ref->owner!=mesh->identity.transform_buffer || !ref->generation) continue;
            if ((w->descriptorType!=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER && w->descriptorType!=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER) ||
                !w->pBufferInfo || !w->pBufferInfo[k].buffer || w->pBufferInfo[k].range<ref->size ||
                ref->offset%4 || ref->size%4 || w->pBufferInfo[k].offset%4 || ref->size>UINT64_MAX-ref->offset) return (vk_rt_mesh_why_detail=27,0);
            if (ref->offset<sizeof data) matches++;
        }
    }
    if (!matches) return (vk_rt_mesh_why_detail=28,0);
    int restore_pass=ex->in_pass;vk_exec_barrier(ex);rec_drain();ex->recorded++;
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT|VK_ACCESS_2_MEMORY_READ_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,
        .dstAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT};
    VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(ex->cb,&dependency);descriptor=0;
    for (uint32_t i=0;i<snapshot->count;i++) {
        const VkWriteDescriptorSet *w=&snapshot->writes[i].write;
        for (uint32_t k=0;k<w->descriptorCount;k++,descriptor++) {
            const RtNativeBufferRef *ref=snapshot->native_buffers+descriptor;
            if (ref->owner!=mesh->identity.transform_buffer || !ref->generation) continue;
            {
                uint64_t first=ref->offset;
                uint64_t end=ref->offset+ref->size<sizeof data?ref->offset+ref->size:sizeof data;
                if (first<end) vkCmdUpdateBuffer(ex->cb,w->pBufferInfo[k].buffer,w->pBufferInfo[k].offset+first-ref->offset,
                    end-first,(const unsigned char*)data+first);
            }
        }
    }
    memory.srcStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT;memory.srcAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT;
    vkCmdPipelineBarrier2(ex->cb,&dependency);
    vk_exec_draw_new_cb();if (restore_pass) vk_exec_pass_begin(ex);ex->dirty|=VK_EXEC_DIRTY_ALL;return 1;
}
uint64_t vk_rt_mesh_fetch_prepare(VkRtHybrid *pipeline,VkExec *ex,const VkRtMeshRecord *mesh,const float world[16],const float camera[14][4],
    float opacity,VkRtResources *resources,const VkRtPrepared *prepared) {
    if (!mesh || !world || !camera || !resources || !mesh->source.vertices) return (vk_rt_mesh_why=1,0);
    int direct=mesh->identity.kind==RT_NATIVE_DRAW_TERRAIN || mesh->identity.kind==RT_NATIVE_DRAW_OBJECT;
    // Flag 8 uses the same affine record. Its native producer hides nearby
    // props by camera-distance opacity and a dummy off-world translation
    // (0x9f9078..0x9f9298). Secondary rays use the resident world placement;
    // copying that presentation transform would make shadows follow the camera.
    VkCtx *c=vk_ctx();
    float instance[13];if (!rt_world_instance(instance,world,camera,opacity)) return (vk_rt_mesh_why=2,0);
    RtVertexFetch native=mesh->source,fetch;native.count=native.vertices;uint32_t instance_attributes=0;
    // This independent draw owns exactly one animation palette. Its native
    // instance ID must index that palette, not the original multi-prop batch.
    if (!direct && (mesh->identity.model_flags&4)) native.first_instance=0;
    for (unsigned i=0;i<32;i++) if ((native.mask&(1u<<i)) && native.attributes[i].instance) {
        if (direct) return (vk_rt_mesh_why=3,0);
        // Native 0x9f86b0 emits 52-byte records for this ordinary prop path.
        // Other layouts need their original producer, not a guessed transform.
        if (native.attributes[i].stride!=sizeof instance || native.attributes[i].offset>=sizeof instance) return (vk_rt_mesh_why=4,0);
        instance_attributes|=1u<<i;memset(native.attributes+i,0,sizeof native.attributes[i]);
    }
    if ((!direct && !instance_attributes) || !vk_rt_prepared_fetch(prepared,&native,&fetch)) return (vk_rt_mesh_why=5,0);
    VkDescriptorBufferInfo instance_buffer,fetch_buffer;
    uint64_t instance_address=0;
    if (instance_attributes) {
        if (!vk_rt_resources_data(resources,instance,sizeof instance,&instance_buffer)) return (vk_rt_mesh_why=6,0);
        instance_address=device_address(c,&instance_buffer);if (!instance_address) return (vk_rt_mesh_why=7,0);
    }
    for (unsigned i=0;i<32;i++) if (instance_attributes&(1u<<i)) {
        fetch.attributes[i]=mesh->source.attributes[i];fetch.attributes[i].address=instance_address;
        fetch.attributes[i].bytes=sizeof instance;fetch.attributes[i].instance=2;
    }
    // Capture APIs retain the original index sequence. Expand only for the
    // independent ray mesh, keeping original vertex and instance identities.
    uint32_t restart=mesh->restart && fetch.index_size;
    uint32_t count=rt_vertex_triangle_count(mesh->source.vertices,mesh->primitive,restart);
    if (!count) return (vk_rt_mesh_why=8,0);
    fetch.vertices=fetch.count=count;
    fetch.source_vertices=mesh->source.vertices;
    fetch.topology=mesh->primitive==4 && !restart?0:mesh->primitive;
    fetch.restart=restart;fetch.restart_index=mesh->restart_index;
    VkDescriptorBufferInfo segments={0};
    if (restart) {
        if (!pipeline || !ex || !vk_rt_resources_reserve(resources,(uint64_t)fetch.source_vertices*4,&segments)) return (vk_rt_mesh_why=9,0);
        fetch.segments=device_address(c,&segments);fetch.segment_bytes=segments.range;
        if (!fetch.segments) return (vk_rt_mesh_why=10,0);
    }
    if (!vk_rt_resources_data(resources,&fetch,sizeof fetch,&fetch_buffer)) return (vk_rt_mesh_why=11,0);
    uint64_t address=device_address(c,&fetch_buffer);
    if (restart) {
        int restore=ex->in_pass;vk_exec_barrier(ex);rec_drain();ex->recorded++;
        RtVertexFetchParameters pc={address,fetch.segments,fetch.source_vertices,0};
        int ok=vk_rt_hybrid_vertex_segments_record(pipeline,ex->cb,&pc);
        vk_exec_draw_new_cb();if (restore) vk_exec_pass_begin(ex);ex->dirty|=VK_EXEC_DIRTY_ALL;
        if (!ok) return (vk_rt_mesh_why=12,0);
    }
    return address;
}
int vk_rt_mesh_vertex_record(VkRtHybrid *pipeline,VkExec *ex,const VkRtMeshRecord *mesh,const VkRtMaterialSnapshot *vertex,
    const float world[16],const float camera[14][4],float opacity,VkRtResources *resources,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output) {
    if (!pipeline || !ex || !mesh || !vertex || !vertex->pipeline ||
        vertex->pipeline!=(mesh->vertex.pipeline?mesh->vertex.pipeline:vk_rt_vertex_cache_request(mesh->vertex_shader,NULL,NULL)) ||
        !resources || !world || !camera || !input || !output || !input->buffer || !output->buffer ||
        !mesh->source.vertices) return (vk_rt_mesh_why=13,0);
    uint32_t count=rt_vertex_triangle_count(mesh->source.vertices,mesh->primitive,mesh->restart && mesh->source.index_size);VkCtx *c=vk_ctx();
    if (!count) return (vk_rt_mesh_why=14,0);
    if (input->range<(uint64_t)count*sizeof(RtVertexInput) || output->range<(uint64_t)count*sizeof(RtVertexOutput)) return (vk_rt_mesh_why=15,0);
    if (mesh->identity.kind==RT_NATIVE_DRAW_OBJECT) {
        const RtSceneSnapshot *scene=rt_scene_replaying();const RtSceneChunk *object=NULL;
        if (scene) for (uint32_t i=0;i<scene->count;i++) if (scene->chunks[i]->owner==mesh->identity.owner) { object=scene->chunks[i];break; }
        // A skinned vertex program places its vertices by the bone palette alone
        // and does not bind the object's transform record; only a program that
        // binds the record needs it rewritten (as for the fragment stage).
        int transform=0;size_t at=0;
        if (vertex->native_buffers && mesh->identity.transform_buffer) for (uint32_t i=0;i<vertex->count && !transform;i++)
            for (uint32_t k=0;k<vertex->writes[i].write.descriptorCount;k++,at++)
                if (vertex->native_buffers[at].owner==mesh->identity.transform_buffer) { transform=1;break; }
        // Posing every animated object the frame did not draw costs more than a
        // whole lighting pass at a busy place (160 meshes, 310k vertices: 14 fps
        // against 26). Off unless XCX_RT_UNDRAWN_SKINNED=1; refusal 28 as before.
        static int undrawn=-1;
        if (undrawn<0) { const char *v=getenv("XCX_RT_UNDRAWN_SKINNED");undrawn=v && !strcmp(v,"1"); }
        if (!transform && !undrawn) return (vk_rt_mesh_why=28,0);
        if (!vk_rt_mesh_pose_uniforms(mesh,ex,object,vertex) ||
            (transform && !vk_rt_mesh_object_uniforms(mesh,ex,world,camera,opacity,vertex))) return (vk_rt_mesh_why=vk_rt_mesh_why_detail,0);
    }
    uint64_t fetch_address=vk_rt_mesh_fetch_prepare(pipeline,ex,mesh,world,camera,opacity,resources,vertex->prepared),input_address=device_address(c,input);
    if (!fetch_address || !input_address) return (vk_rt_mesh_why=17,0);
    uint64_t alignment=c->props.limits.minStorageBufferOffsetAlignment;
    if (!alignment || input->offset%alignment || output->offset%alignment) return (vk_rt_mesh_why=18,0);
    uint32_t step=1;
    while (((uint64_t)step*sizeof(RtVertexInput))%alignment || ((uint64_t)step*sizeof(RtVertexOutput))%alignment) {
        if (step>UINT32_MAX/2) return (vk_rt_mesh_why=19,0);step*=2;
    }
    uint32_t capacity=c->props.limits.maxComputeWorkGroupCount[0];
    uint32_t by_bytes=c->props.limits.maxStorageBufferRange/sizeof(RtVertexInput);
    if (capacity>by_bytes) capacity=by_bytes;
    by_bytes=c->props.limits.maxStorageBufferRange/sizeof(RtVertexOutput);
    if (capacity>by_bytes) capacity=by_bytes;
    capacity=capacity/step*step;
    if (!capacity) return (vk_rt_mesh_why=20,0);
    int restore_pass=ex->in_pass;
    vk_exec_barrier(ex);rec_drain();ex->recorded++;int ok=1;
    for (uint32_t first=0;first<count;) {
        uint32_t n=count-first;if (n>capacity) n=capacity;
        RtVertexFetchParameters parameters={fetch_address,input_address,n,first};
        VkDescriptorBufferInfo in=*input,out=*output;
        in.offset+=(uint64_t)first*sizeof(RtVertexInput);in.range=(uint64_t)n*sizeof(RtVertexInput);
        out.offset+=(uint64_t)first*sizeof(RtVertexOutput);out.range=(uint64_t)n*sizeof(RtVertexOutput);
        if (!vk_rt_hybrid_vertex_fetch_record(pipeline,ex->cb,&parameters) ||
            !vk_rt_material_record(vertex->pipeline,ex->cb,ex->fence,vertex->writes,vertex->count,&in,&out,n)) { ok=0;vk_rt_mesh_why=21;break; }
        first+=n;
    }
    vk_exec_draw_new_cb();if (restore_pass) vk_exec_pass_begin(ex);ex->dirty|=VK_EXEC_DIRTY_ALL;return ok;
}
