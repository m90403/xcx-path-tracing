// Included by the isolated hybrid fixture; no game startup or saves.
#include "vk_rt_material.h"
#include "rt_material_probe_shaders.h"
#include "vk_rt_resources.h"
static int rt_probe_native_bounce(VkRtHybrid *hybrid,VkAccelerationStructureKHR scene,const VkDescriptorImageInfo *environment) {
    enum { COUNT=7, N=7 };Buffer data[N]={0};void *mapped=NULL;int bad=0;
    RtHybridReceiver receivers[COUNT]={0};RtNativeRay rays[COUNT]={0};RtNativeRayResult hits[COUNT]={0};
    RtMaterialOutput materials[COUNT*4]={0};RtHybridResult results[COUNT]={0};
    RtHybridLight light={.direction={0,0,1,0},.radiance={0.4f,0.6f,0.8f,1}};
    struct { uint64_t geometry,count;RtHybridLight light; } light_data={.count=COUNT};
    RtMaterialGeometry geometry[COUNT]={0};
    for (unsigned i=0;i<COUNT;i++) {
        receivers[i]=(RtHybridReceiver){.position={0,0,0,1},.normal={0,0,1,0},.view={0,0,1,0},.diffuse={0.5f,0.25f,1,0},.specular={0.2f,0.3f,0.4f,10}};
        rays[i].direction[2]=1;hits[i].normal[2]=-1;hits[i].position[2]=1;hits[i].state[0]=i==1?0:i==2?2:1;hits[i].state[2]=i;
        float albedo[]={0.25f,0.5f,1,1},depth[]={0,0,0,0.5f};memcpy(materials[i*4].target[3],albedo,16);memcpy(materials[i*4].target[4],depth,16);
        materials[i*4].flags[0]=i==3?0:1;
        if (i>=4) {
            albedo[3]=i==4?0:i==5?0.25f:1;
            float specular[]={0.5f,0.25f,0.75f,i==5?1:0};
            memcpy(materials[i*4].target[3],albedo,16);memcpy(materials[i*4].target[1],specular,16);
        }
    }
    light_data.light=light;
    const void *sources[]={receivers,rays,hits,materials,results,&light_data,geometry};
    size_t bytes[]={sizeof receivers,sizeof rays,sizeof hits,sizeof materials,sizeof results,sizeof light_data,sizeof geometry};
    for (unsigned i=0;i<N;i++) if (!buffer(data+i,bytes[i],VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT,sources[i])) { bad=1;goto done; }
    if (vmaMapMemory(R.c->vma,data[4].a,&mapped)!=VK_SUCCESS) { bad=1;goto done; }
    RtNativeBounceParameters p={.receivers=data[0].address,.rays=data[1].address,.hits=data[2].address,.materials=data[3].address,
        .results=data[4].address,.lights=data[5].address+16,.world={{1,0,0,0},{0,1,0,0},{0,0,1,0}},.material={2,0,0.1f,0},
        .count=COUNT,.samples=3,.effect=2,.light_count=1};
    VkCommandBuffer cb=vk_upload_begin();if (!vk_rt_hybrid_bounce_record(hybrid,cb,0,scene,environment,&p)) bad++;
    p.samples=1;
    for (p.effect=0;p.effect<2;p.effect++) if (!vk_rt_hybrid_bounce_record(hybrid,cb,0,scene,environment,&p)) bad++;
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,data[4].a,0,VK_WHOLE_SIZE);memcpy(results,mapped,sizeof results);
    for (unsigned i=0;i<COUNT;i++) {
        float emitted[]={0.0625f,0.25f,1},sky[]={64/255.0f,128/255.0f,192/255.0f};
        for (unsigned k=0;k<3;k++) {
            float radiance=i==0?emitted[k]:i==1?sky[k]:0;
            if (i>=4) {
                float weight=i==4?0:i==5?0.25f:1,specular[]={0.25f,0.0625f,0.5625f};
                radiance=emitted[k]*weight+(emitted[k]+specular[k])*(1-weight)*light.radiance[k];
            }
            if (!isfinite(results[i].reflection[k]) || fabsf(results[i].reflection[k]-radiance*receivers[i].specular[k]*12/11)>0.00001f ||
                !isfinite(results[i].diffuse_bounce[k]) || fabsf(results[i].diffuse_bounce[k]-radiance*receivers[i].diffuse[k])>0.00001f) bad++;
        }
        if (results[i].reflection[3]!=((i<2 || i>=4)?1:0) || results[i].diffuse_bounce[3]!=((i<2 || i>=4)?1:0)) bad++;
    }
    for (unsigned variant=0;variant<3;variant++) {
        light.position[3]=variant?4:3;light.direction[2]=-1;
        light.cone[0]=variant==2?2:.25f;light.cone[1]=2;light.cone[2]=.5f;light.cone[3]=2;
        cb=vk_upload_begin();vkCmdUpdateBuffer(cb,data[5].b,16,sizeof light,&light);rt_probe_barrier(cb);
        p.effect=2;p.samples=3;
        if (!vk_rt_hybrid_bounce_record(hybrid,cb,0,scene,environment,&p)) bad++;
        p.effect=1;p.samples=1;
        if (!vk_rt_hybrid_bounce_record(hybrid,cb,0,scene,environment,&p)) bad++;
        vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,data[4].a,0,VK_WHOLE_SIZE);memcpy(results,mapped,sizeof results);
        for (unsigned i=4;i<COUNT;i++) for (unsigned k=0;k<3;k++) {
            float emission[]={.0625f,.25f,1},specular[]={.25f,.0625f,.5625f};
            float weight=i==4?0:i==5?.25f:1,attenuation=variant==2?0:.5625f;
            float radiance=emission[k]*weight+2*attenuation*(1-weight)*(emission[k]*light.radiance[k]+specular[k]*light.radiance[3]);
            if (!isfinite(results[i].diffuse_bounce[k]) || fabsf(results[i].diffuse_bounce[k]-radiance*receivers[i].diffuse[k])>1e-5f) bad++;
        }
    }
    // Half-vector reflection weights include the change-of-variable PDF.
    // Check unclamped, clamped, grazing and below-surface directions against
    // a double-precision evaluation of the original directional formula.
    for (unsigned variant=0;variant<3;variant++) {
        for (unsigned i=0;i<COUNT;i++) {
            receivers[i].normal[3]=1;receivers[i].view[0]=.6f;receivers[i].view[2]=.8f;
            receivers[i].specular[3]=(float[]){1,64,4096}[variant];
            float z=(float[]){1,.95f,.8f,.5f,.1f,-.1f,-1}[i];
            rays[i].direction[0]=sqrtf(1-z*z)*(i==1 || i==2?-1:1);rays[i].direction[2]=z;hits[i].state[0]=0;
        }
        cb=vk_upload_begin();
        vkCmdUpdateBuffer(cb,data[0].b,0,sizeof receivers,receivers);
        vkCmdUpdateBuffer(cb,data[1].b,0,sizeof rays,rays);
        vkCmdUpdateBuffer(cb,data[2].b,0,sizeof hits,hits);rt_probe_barrier(cb);
        p.effect=2;p.samples=3;if (!vk_rt_hybrid_bounce_record(hybrid,cb,0,scene,environment,&p)) bad++;
        p.effect=0;p.samples=1;if (!vk_rt_hybrid_bounce_record(hybrid,cb,0,scene,environment,&p)) bad++;
        vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,data[4].a,0,VK_WHOLE_SIZE);memcpy(results,mapped,sizeof results);
        for (unsigned i=0;i<COUNT;i++) {
            double g=receivers[i].specular[3],nl=rays[i].direction[2],weight=0;
            double hx=.6+rays[i].direction[0],hz=.8+nl,len=sqrt(hx*hx+hz*hz);
            hx/=len;hz/=len;double vh=.6*hx+.8*hz,power=pow(fmax(hz,0),g);
            double pdf=(g+1)*power/(8*3.141592653589793*vh);
            if (nl>0 && pdf>1e-35) weight=fmin((g+1)*power*nl/(16*vh),1)/pdf;
            for (unsigned k=0;k<3;k++) {
                double sky=(double[]){64/255.0,128/255.0,192/255.0}[k];
                if (!isfinite(results[i].reflection[k]) || fabs(results[i].reflection[k]-sky*receivers[i].specular[k]*weight)>0.0001) bad++;
            }
            if (results[i].reflection[3]!=1) bad++;
        }
    }
    // The secondary surface chooses its own class, independently of the
    // receiver. Exercise both faces, absent metadata, and exponent changes.
    light_data.geometry=data[6].address;
    light_data.light=(RtHybridLight){.direction={-.6f,0,.8f,0},.radiance={.4f,.6f,.8f,1}};
    for (unsigned i=0;i<COUNT;i++) {
        unsigned front=(i&1),kind=i<2?1:i<4?3:i<6?5:0;
        geometry[i].reserved=kind<<(front?0:8);
        rays[i]=(RtNativeRay){.direction={0,0,1,0}};
        hits[i]=(RtNativeRayResult){.normal={0,0,-1,0},.position={0,0,1,0},.state={1,0,i,0}};
        hits[i].hit.identity[0]=i;hits[i].hit.identity[2]=front;
        float albedo[]={.25f,.5f,1,0},spec[]={.5f,.25f,.75f,1},depth[]={0,0,0,.5f};
        memcpy(materials[i*4].target[3],albedo,16);memcpy(materials[i*4].target[1],spec,16);
        memcpy(materials[i*4].target[4],depth,16);materials[i*4].flags[0]=1;
    }
    cb=vk_upload_begin();
    vkCmdUpdateBuffer(cb,data[1].b,0,sizeof rays,rays);vkCmdUpdateBuffer(cb,data[2].b,0,sizeof hits,hits);
    vkCmdUpdateBuffer(cb,data[3].b,0,sizeof materials,materials);vkCmdUpdateBuffer(cb,data[5].b,0,sizeof light_data,&light_data);
    vkCmdUpdateBuffer(cb,data[6].b,0,sizeof geometry,geometry);rt_probe_barrier(cb);
    p.material[1]=.2f;p.material[3]=4;p.effect=2;p.samples=3;
    if (!vk_rt_hybrid_bounce_record(hybrid,cb,0,scene,environment,&p)) bad++;
    p.effect=1;p.samples=1;if (!vk_rt_hybrid_bounce_record(hybrid,cb,0,scene,environment,&p)) bad++;
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,data[4].a,0,VK_WHOLE_SIZE);memcpy(results,mapped,sizeof results);
    for (unsigned i=0;i<COUNT;i++) {
        if (results[i].diffuse_bounce[3]!=(i<6?1:0)) bad++;
        if (i==6) continue;
        double highlight=pow(.8,50);
        if (i>=2 && i<4) highlight=fmin(65*pow(sqrt(.9),64)*.8/(16*sqrt(.9)),1);
        for (unsigned k=0;k<3;k++) {
            double albedo=(double[]){.0625,.25,1}[k],specular=(double[]){.25,.0625,.5625}[k]+(i<4?.2:0);
            double expected=(albedo*.8+specular*highlight)*light_data.light.radiance[k]*receivers[i].diffuse[k];
            if (!isfinite(results[i].diffuse_bounce[k]) || fabs(results[i].diffuse_bounce[k]-expected)>1e-5) bad++;
        }
    }
done:
    vk_upload_flush(1);if (mapped) vmaUnmapMemory(R.c->vma,data[4].a);
    for (unsigned i=0;i<N;i++) free_buffer(data+i);
    rt_log("native bounce fixture: emission, environment, direct specular, native point/spot falloff and radius: %d mismatches",bad);return bad;
}
static int rt_probe_ray_material_queue(VkRtHybrid *hybrid,VkAccelerationStructureKHR scene,VkDeviceAddress positions,const RtHybridVertex *vertices,int merge) {
    enum { COUNT=65, MATERIALS=3, BUFFER_COUNT=13 };
    Buffer data[BUFFER_COUNT]={0};void *mapped[3]={0};int bad=0;uint32_t reason=0;
    VkRtMaterial *material=vk_rt_material_create(R.c,rt_material_probe_spv,sizeof rt_material_probe_spv/4,NULL,0,&reason);
    RtNativeRay rays[COUNT]={0};RtNativeRayResult results[COUNT]={0};RtMaterialBatch batches[MATERIALS]={0};
    RtMaterialHit hits[COUNT]={0};RtMaterialInput inputs[COUNT*4]={0};RtMaterialOutput outputs[COUNT*4]={0};
    RtRayInstance instance={.positions=positions,.vertices=6,.draws=2,.stride=sizeof(RtHybridVertex)};
    RtRayDraw draws[]={{0,3,0,0},{3,3,1,1}};float clip[6][4];uint32_t attributes[6][3];
    const uint32_t reordered_indices[]={2,0,1,5,3,4};RtHybridVertex reordered[6];
    if (merge) draws[1].batch=0;
    RtMaterialGeometry geometry[MATERIALS]={0};RtVertexCaptureLayout layout={.stride=12};
    memset(layout.offset,0xff,sizeof layout.offset);memset(layout.type,0xff,sizeof layout.type);
    layout.offset[0][0]=0;layout.offset[0][1]=4;layout.type[0][0]=layout.type[0][1]=0;
    layout.offset[1][2]=8;layout.type[1][2]=1;
    if (!material) { bad=1;goto done; }
    for (unsigned i=0;i<6;i++) { unsigned at=merge?reordered_indices[i]:i;
        reordered[at]=vertices[i];memcpy(clip[at],vertices[i].position,16);
        float uv[]={(clip[at][0]+1000)/2000,(clip[at][1]+1000)/2000};memcpy(attributes[at],uv,8);attributes[at][2]=(uint32_t)(i<3?-37:-38); }
    for (unsigned i=0;i<COUNT;i++) {
        rays[i].origin[0]=i<32?100:-100;rays[i].origin[1]=i<32?-100:100;rays[i].origin[3]=10;
        rays[i].direction[2]=i==COUNT-1?-1:1;rays[i].direction[3]=0.001f;rays[i].identity[0]=i;
        memcpy(rays[i].dx_origin,rays[i].origin,16);memcpy(rays[i].dy_origin,rays[i].origin,16);
        memcpy(rays[i].dx_direction,rays[i].direction,16);memcpy(rays[i].dy_direction,rays[i].direction,16);
        rays[i].dx_origin[0]+=2;rays[i].dy_origin[1]+=3;
    }
    const void *sources[]={rays,&instance,draws,results,batches,hits,inputs,outputs,geometry,clip,attributes,reordered_indices,reordered};
    size_t bytes[]={sizeof rays,sizeof instance,sizeof draws,sizeof results,sizeof batches,sizeof hits,sizeof inputs,sizeof outputs,sizeof geometry,sizeof clip,sizeof attributes,sizeof reordered_indices,sizeof reordered};
    for (unsigned i=0;i<BUFFER_COUNT;i++) if (!buffer(data+i,bytes[i],VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT|
        (i==4?VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT:0),sources[i])) { bad=1;goto done; }
    for (unsigned i=0;i<MATERIALS;i++) {
        geometry[i].clip=data[9].address+(i%2)*3*16;geometry[i].varyings=data[10].address+(i%2)*3*12;
        geometry[i].vertices=3;geometry[i].provoking=2;
        if (merge) { geometry[i].indices=data[11].address;geometry[i].index_count=3; }
        for (unsigned k=0;k<3;k++) geometry[i].viewport_scale[k]=1;
        if (!rt_material_link(geometry+i,&layout,vk_rt_material_interface(material))) { bad=1;goto done; }
    }
    const unsigned reads[]={3,4,7};
    for (unsigned i=0;i<3;i++) if (vmaMapMemory(R.c->vma,data[reads[i]].a,mapped+i)!=VK_SUCCESS) { bad=1;goto done; }
    VkCommandBuffer cb=vk_upload_begin();vkCmdUpdateBuffer(cb,data[8].b,0,sizeof geometry,geometry);
    if (merge) {
        instance.positions=data[12].address;instance.indices=data[11].address;instance.index_count=6;
        vkCmdUpdateBuffer(cb,data[1].b,0,sizeof instance,&instance);
    }
    rt_probe_barrier(cb);
    RtRayQueueParameters pc={.rays=data[0].address,.instances=data[1].address,.draws=data[2].address,.results=data[3].address,
        .batches=data[4].address,.hits=data[5].address,.count=COUNT,.instance_count=1,.draw_count=2,
        .material_count=merge?1:MATERIALS,.geometry_count=MATERIALS,.mask=255};
    VkDescriptorBufferInfo gather[]={{data[8].b,0,sizeof geometry},{data[5].b,0,sizeof hits},{data[6].b,0,sizeof inputs}};
    VkDescriptorBufferInfo output={data[7].b,0,sizeof outputs},commands={data[4].b,0,sizeof batches};
    if (!vk_rt_hybrid_queue_record(hybrid,cb,0,scene,&pc) || !vk_rt_hybrid_gather_record(hybrid,cb,0,gather,COUNT)) bad++;
    for (unsigned i=0;i<pc.material_count;i++) if (!vk_rt_material_batch_record(material,cb,0,NULL,0,gather+2,&output,&commands,i,COUNT)) bad++;
    vk_upload_end();vk_upload_flush(1);
    for (unsigned i=0;i<3;i++) vmaInvalidateAllocation(R.c->vma,data[reads[i]].a,0,VK_WHOLE_SIZE);
    memcpy(results,mapped[0],sizeof results);memcpy(batches,mapped[1],sizeof batches);memcpy(outputs,mapped[2],sizeof outputs);
    for (unsigned i=0;i<pc.material_count;i++) if (batches[i].count!=(merge?64u:i<2?32u:0u) ||
        batches[i].first!=(merge?0:i<2?i*32:64) || batches[i].y!=1 || batches[i].z!=1) bad++;
    for (unsigned i=0;i<COUNT;i++) {
        if (i==COUNT-1) { if (results[i].state[0]!=0) bad++;continue; }
        unsigned group=i<32?0:1,slot=results[i].state[2];
        if (results[i].state[0]!=1 || results[i].hit.identity[0]!=group || results[i].state[3]!=(merge?0:group) ||
            slot<(merge?0:group*32) || slot>=(merge?64:(group+1)*32) ||
            results[i].hit.identity[3]!=i || fabsf(results[i].position[2]-1)>0.00001f) { bad++;continue; }
        for (unsigned lane=0;lane<4;lane++) {
            RtMaterialOutput *o=outputs+slot*4+lane;float color[4];memcpy(color,o->target[0],16);
            float x=(group?0.45f:0.55f)+(lane&1?0.001f:0),y=(group?0.55f:0.45f)+(lane&2?0.0015f:0);
            float dx=2*(group?0.45f:0.55f)*0.001f+0.000001f,dy=2*(group?0.55f:0.45f)*0.0015f+0.00000225f;
            if (fabsf(color[0]-dx)>0.00001f || fabsf(color[1]-dy)>0.00001f || fabsf(color[2]-x)>0.00001f || fabsf(color[3]-y)>0.00001f ||
                o->target[1][0]!=(uint32_t)(group?-38:-37) || o->flags[0]!=(group?0u:1u)) bad++;
        }
    }
    // A native persistent mesh replaces its captured draw, including opaque
    // intersection candidates. It must not be counted twice or stop a ray.
    draws[0].flags=draws[1].flags=RT_RAY_DRAW_REPLACED;
    cb=vk_upload_begin();vkCmdUpdateBuffer(cb,data[2].b,0,sizeof draws,draws);
    if (!vk_rt_hybrid_queue_record(hybrid,cb,0,scene,&pc)) bad++;
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,data[3].a,0,VK_WHOLE_SIZE);
    for (unsigned i=0;i<COUNT;i++) if (((RtNativeRayResult*)mapped[0])[i].state[0]!=0) bad++;

done:
    vk_upload_flush(1);
    for (unsigned i=0;i<3;i++) if (mapped[i]) vmaUnmapMemory(R.c->vma,data[(unsigned[]){3,4,7}[i]].a);
    for (unsigned i=0;i<BUFFER_COUNT;i++) free_buffer(data+i);vk_rt_material_destroy(material);
    rt_log("native ray queue fixture: 65 rays, %s, independent geometry, helper gradients and cutouts: %d mismatches",
        merge?"merged material batch":"two material batches and empty batch",bad);return bad;
}
static int rt_probe_material_gather(void) {
    VkRtHybrid *p=vk_rt_hybrid_create(R.c,1);Buffer data[5]={0};void *mapped=NULL;int bad=0;
    const float clip[3][4]={{-1,-1,0.2f,1},{2,-2,0.8f,2},{0,4,2.4f,4}};
    uint32_t attributes[3][4];const float values[3][3]={{0,10,100},{1,20,200},{2,30,300}};
    for (unsigned i=0;i<3;i++) { memcpy(attributes[i],values[i],12);attributes[i][3]=(uint32_t)(-37-(int)i); }
    RtVertexCaptureLayout v={.stride=16};RtMaterialInterface f={0};
    memset(v.offset,0xff,sizeof v.offset);memset(v.type,0xff,sizeof v.type);
    memset(f.input_type,0xff,sizeof f.input_type);
    for (unsigned k=0;k<4;k++) { v.offset[0][k]=k*4;v.type[0][k]=k==3?1:0;f.input_type[0][k]=v.type[0][k]; }
    f.interpolation[0][1]=2;f.interpolation[0][2]=f.interpolation[0][3]=1;
    RtMaterialGeometry g={.vertices=3,.provoking=2,.viewport_scale={100,-50,0.4f,0},.viewport_bias={110,70,0.2f,0}};
    RtMaterialHit hits[2]={0};RtMaterialInput output[8]={0};
    const float bary[4][4]={{0.5f,0.25f,0.25f,0},{0.4f,0.35f,0.25f,0},{0.4f,0.25f,0.35f,0},{0.3f,0.35f,0.35f,0}};
    memcpy(hits[0].barycentrics,bary,sizeof bary);hits[0].identity[2]=1;hits[0].identity[3]=123;
    hits[1]=hits[0];hits[1].identity[1]=1; // three vertices starting at 1 would exceed the draw
    if (!p || !rt_material_link(&g,&v,&f) ||
        !buffer(data,sizeof clip,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,clip) ||
        !buffer(data+1,sizeof attributes,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,attributes)) { bad=1;goto done; }
    g.clip=data[0].address;g.varyings=data[1].address;
    if (!buffer(data+2,sizeof g,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,&g) ||
        !buffer(data+3,sizeof hits,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,hits) ||
        !buffer(data+4,sizeof output,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,output) ||
        vmaMapMemory(R.c->vma,data[4].a,&mapped)!=VK_SUCCESS) { bad=1;goto done; }
    VkDescriptorBufferInfo buffers[]={{data[2].b,0,sizeof g},{data[3].b,0,sizeof hits},{data[4].b,0,sizeof output}};
    VkCommandBuffer cb=vk_upload_begin();if (!vk_rt_hybrid_gather_record(p,cb,0,buffers,2)) bad++;
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,data[4].a,0,VK_WHOLE_SIZE);memcpy(output,mapped,sizeof output);
    for (unsigned lane=0;lane<4;lane++) {
        float position[4]={0},smooth=0,linear=0,actual[4],frag[4];
        for (unsigned i=0;i<3;i++) { smooth+=bary[lane][i]*values[i][0];linear+=bary[lane][i]*clip[i][3]*values[i][1];
            for (unsigned k=0;k<4;k++) position[k]+=bary[lane][i]*clip[i][k]; }
        linear/=position[3];memcpy(actual,output[lane].varying[0],16);memcpy(frag,output[lane].frag_coord,16);
        if (fabsf(actual[0]-smooth)>0.00001f || fabsf(actual[1]-linear)>0.00001f || actual[2]!=300 ||
            output[lane].varying[0][3]!=(uint32_t)-39 || output[lane].flags[0]!=1 || output[lane].flags[1]!=1 ||
            output[lane].flags[2]!=123 || output[lane].flags[3]!=(lane!=0)) bad++;
        for (unsigned k=0;k<4;k++) { float expected=k==3?1/position[3]:position[k]/position[3]*g.viewport_scale[k]+g.viewport_bias[k];
            if (!isfinite(frag[k]) || fabsf(frag[k]-expected)>0.00002f) bad++; }
        if (output[4+lane].flags[1]) bad++;
    }
done:
    vk_upload_flush(1);if (mapped) vmaUnmapMemory(R.c->vma,data[4].a);
    for (unsigned i=0;i<5;i++) free_buffer(data+i);vk_rt_hybrid_destroy(p);
    rt_log("material gather fixture: smooth, noperspective, flat integer, viewport and invalid primitive: %d mismatches",bad);return bad;
}
static int rt_probe_material_resources(void) {
    VkRtResources *resources=vk_rt_resources_create(R.c);RtProbeImage texture={0};Buffer buffers[3]={0};void *mapped=NULL;
    VkRtResources *retained=vk_rt_resources_create(R.c);
    int bad=0;uint32_t reason=0;
    VkRtMaterialBinding bindings[]={{0,{1,VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}},
        {0,{2,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}},
        {0,{3,VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}}};
    VkRtMaterial *pipeline=vk_rt_material_create(R.c,rt_resource_probe_spv,sizeof rt_resource_probe_spv/4,bindings,3,&reason);
    RtMaterialInput input[4]={0};RtMaterialOutput output[8]={0};float factor[4]={2,3,4,5},later[4]={10,20,30,40};
    for (unsigned i=0;i<4;i++) input[i].flags[1]=1;
    if (!resources || !retained || !pipeline || !rt_probe_image(&texture,VK_FORMAT_R8G8B8A8_UNORM,1) ||
        !buffer(buffers,sizeof factor,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_SRC_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT,factor) ||
        !buffer(buffers+1,sizeof input,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,input) ||
        !buffer(buffers+2,sizeof output,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,output) ||
        vmaMapMemory(R.c->vma,buffers[2].a,&mapped)!=VK_SUCCESS) { bad=1;goto done; }
    VkCommandBuffer cb=vk_upload_begin();
    VkImageMemoryBarrier2 bar={.sType=VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,.dstAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT,
        .oldLayout=VK_IMAGE_LAYOUT_UNDEFINED,.newLayout=VK_IMAGE_LAYOUT_GENERAL,.image=texture.image,
        .srcQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,.dstQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,
        .subresourceRange={VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,1}};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.imageMemoryBarrierCount=1,.pImageMemoryBarriers=&bar};
    vkCmdPipelineBarrier2(cb,&dep);VkClearColorValue red={.float32={1,0,0,1}},blue={.float32={0,0,1,1}};
    vkCmdClearColorImage(cb,texture.image,VK_IMAGE_LAYOUT_GENERAL,&red,1,&bar.subresourceRange);rt_probe_barrier(cb);
    VkTexImage original={.image=texture.image,.format=VK_FORMAT_R8G8B8A8_UNORM,.type=VK_IMAGE_TYPE_2D,
        .view_type=VK_IMAGE_VIEW_TYPE_2D,.aspect=VK_IMAGE_ASPECT_COLOR_BIT,.usage=VK_IMAGE_USAGE_SAMPLED_BIT|VK_IMAGE_USAGE_STORAGE_BIT|VK_IMAGE_USAGE_TRANSFER_SRC_BIT|VK_IMAGE_USAGE_TRANSFER_DST_BIT,
        .width=64,.height=1,.depth=1,.levels=1,.layers=1,.samples=1,.content_version=1};
    VkImageViewCreateInfo view={.sType=VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,.image=texture.image,.viewType=VK_IMAGE_VIEW_TYPE_2D,
        .format=original.format,.subresourceRange=bar.subresourceRange};
    VkDescriptorImageInfo images[2];VkDescriptorBufferInfo uniforms[2],source={buffers[0].b,0,sizeof factor};
    if (!vk_rt_resources_image(resources,cb,&original,&view,R.sampler,images) ||
        !vk_rt_resources_buffer(resources,cb,&source,NULL,1,uniforms)) bad++;
    vkCmdUpdateBuffer(cb,buffers[0].b,0,sizeof later,later);rt_probe_barrier(cb);
    vkCmdClearColorImage(cb,texture.image,VK_IMAGE_LAYOUT_GENERAL,&blue,1,&bar.subresourceRange);rt_probe_barrier(cb);
    original.content_version=2;
    if (!vk_rt_resources_image(resources,cb,&original,&view,R.sampler,images+1) ||
        !vk_rt_resources_buffer(resources,cb,&source,later,2,uniforms+1)) bad++;
    vk_rt_resources_image_gone(texture.image); // frame ownership must survive native unload
    for (unsigned run=0;run<2 && !bad;run++) {
        VkDescriptorImageInfo image;VkDescriptorBufferInfo uniform;
        if (!vk_rt_resources_retain_image(retained,resources,images+run,&image)) { bad++;break; }
        // A private material retains a logical identity for explicit pose
        // replacement, but refresh must not read that identity's native bytes.
        // This deliberately unresolvable identity proves the copy stays owned.
        VkRtMaterialWrite write={0,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=2,.descriptorCount=1,
            .descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,.pBufferInfo=uniforms+run}};
        RtNativeBufferRef reference={.owner=0xdeadbeef,.generation=97,.size=16,.rings=2};uint8_t private_bytes=1;
        VkRtMaterialSnapshot original_snapshot={.pipeline=pipeline,.writes=&write,.count=1,
            .native_buffers=&reference,.private_buffers=&private_bytes},copy={0};
        VkExec execution={.cb=cb};
        if (!vk_exec_material_copy(&execution,&original_snapshot,resources,retained,1,&copy)) { bad++;break; }
        if (!copy.private_buffers[0] || memcmp(copy.native_buffers,&reference,sizeof reference)) bad++;
        uniform=copy.writes[0].write.pBufferInfo[0];vk_rt_material_snapshot_free(&copy);
        images[run]=image;uniforms[run]=uniform;
    }
    // Finish the copies, then release and reuse the entire source frame arena.
    // The retained material owns only its selected images and copied constants.
    vk_upload_end();vk_upload_flush(1);vk_rt_resources_destroy(resources);
    resources=vk_rt_resources_create(R.c);cb=vk_upload_begin();
    float overwrite[4]={0};VkDescriptorBufferInfo erased;
    for (unsigned i=0;i<2;i++) if (!vk_rt_resources_buffer(resources,cb,&source,overwrite,99+i,&erased)) bad++;
    if (!bad) for (unsigned run=0;run<2;run++) {
        VkRtMaterialWrite writes[]={{0,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=1,.descriptorCount=1,
            .descriptorType=VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,.pImageInfo=images+run}},
            {0,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=2,.descriptorCount=1,
            .descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,.pBufferInfo=uniforms+run}},
            {0,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=3,.descriptorCount=1,
            .descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,.pImageInfo=images+run}}};
        VkDescriptorBufferInfo in={buffers[1].b,0,sizeof input},out={buffers[2].b,run*4*sizeof(RtMaterialOutput),4*sizeof(RtMaterialOutput)};
        if (!vk_rt_material_record(pipeline,cb,0,writes,3,&in,&out,1)) bad++;
    }
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,buffers[2].a,0,VK_WHOLE_SIZE);
    memcpy(output,mapped,sizeof output);
    for (unsigned i=0;i<8;i++) {
        float color[4];memcpy(color,output[i].target[0],16);float expected[4]={i<4?2:0,0,i<4?0:30,i<4?5:40};
        for (unsigned k=0;k<4;k++) if (!isfinite(color[k]) || fabsf(color[k]-expected[k])>0.00001f) bad++;
        memcpy(color,output[i].target[1],16);
        for (unsigned k=0;k<4;k++) if (!isfinite(color[k]) || fabsf(color[k]-expected[k])>0.00001f) bad++;
        if (output[i].flags[0]!=1) bad++;
    }
done:
    vk_upload_flush(1);if (mapped) vmaUnmapMemory(R.c->vma,buffers[2].a);
    vk_rt_resources_destroy(resources);vk_rt_resources_destroy(retained);vk_rt_material_destroy(pipeline);
    if (texture.image) vk_rt_resources_image_gone(texture.image);
    if (texture.view) vkDestroyImageView(R.c->device,texture.view,NULL);
    if (texture.image) vmaDestroyImage(R.c->vma,texture.image,texture.allocation);
    for (unsigned i=0;i<3;i++) free_buffer(buffers+i);
    rt_log("material resource fixture: CPU/GPU uniforms, retained sampled/storage images, source arena reuse and unloaded versions: %d mismatches",bad);return bad;
}
static int rt_probe_native_material(void) {
    RtMaterialInput input[4]={0};RtMaterialOutput output[4]={0};Buffer buffers[2]={0};void *mapped=NULL;
    uint32_t reason=0;int bad=0;
    VkRtMaterial *p=vk_rt_material_create(R.c,rt_material_probe_spv,sizeof rt_material_probe_spv/4,NULL,0,&reason);
    if (!p) { rt_log("native material fixture creation failed, reason %u, derivatives %d",reason,R.c->has_rt_material_derivatives);return 1; }
    for (unsigned i=0;i<4;i++) {
        float uv[2]={i&1?0.75f:0.25f,i&2?0.6f:0.1f};memcpy(input[i].varying[0],uv,8);
        input[i].varying[1][2]=(uint32_t)-37;input[i].flags[0]=input[i].flags[1]=1;input[i].flags[3]=i!=0;
    }
    if (!buffer(buffers,sizeof input,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,input) ||
        !buffer(buffers+1,sizeof output,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,output) ||
        vmaMapMemory(R.c->vma,buffers[1].a,&mapped)!=VK_SUCCESS) { bad=1;goto done; }
    VkDescriptorBufferInfo in={buffers[0].b,0,sizeof input},out={buffers[1].b,0,sizeof output};
    VkCommandBuffer cb=vk_upload_begin();
    if (!vk_rt_material_record(p,cb,0,NULL,0,&in,&out,1)) bad++;
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,buffers[1].a,0,VK_WHOLE_SIZE);
    memcpy(output,mapped,sizeof output);
    for (unsigned i=0;i<4;i++) {
        float color[4];memcpy(color,output[i].target[0],16);
        float uv[2];memcpy(uv,input[i].varying[0],8);
        if (fabsf(color[0]-0.5f)>0.00001f || fabsf(color[1]-0.35f)>0.00001f || color[2]!=uv[0] || color[3]!=uv[1] ||
            output[i].target[1][0]!=(uint32_t)-37 || output[i].target[1][1]!=(uint32_t)-9 ||
            output[i].target[1][2]!=1 || output[i].target[1][3]!=1 || output[i].flags[0]!=(i&1)) bad++;
    }
done:
    vk_upload_flush(1);if (mapped) vmaUnmapMemory(R.c->vma,buffers[1].a);
    free_buffer(buffers);free_buffer(buffers+1);vk_rt_material_destroy(p);
    rt_log("native material fixture: four derivative lanes, cutout helpers and integer varying: %d mismatches",bad);return bad;
}
static int rt_probe_vertex_varyings(void) {
    uint64_t words=0;RtVertexCaptureLayout layout;int bad=0;uint32_t *code=rt_vertex_capture_patch(
        rt_vertex_probe_spv,sizeof rt_vertex_probe_spv/4,&words,&layout,R.c->rt_varying_stride);
    VkShaderModule module=VK_NULL_HANDLE;VkPipelineLayout pipeline_layout=VK_NULL_HANDLE;VkPipeline pipeline=VK_NULL_HANDLE;
    Buffer buffers[2]={0};void *mapped[2]={0};uint32_t zero[6*16]={0};
    if (!code || layout.stride!=12) { free(code);return 1; }
    VkShaderModuleCreateInfo mi={.sType=VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,.codeSize=(size_t)words*4,.pCode=code};
    VkPipelineLayoutCreateInfo li={.sType=VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO};
    if (vkCreateShaderModule(R.c->device,&mi,NULL,&module)!=VK_SUCCESS ||
        vkCreatePipelineLayout(R.c->device,&li,NULL,&pipeline_layout)!=VK_SUCCESS) { bad=1;goto done; }
    VkPipelineShaderStageCreateInfo stage={.sType=VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,
        .stage=VK_SHADER_STAGE_VERTEX_BIT,.module=module,.pName="main"};
    VkPipelineVertexInputStateCreateInfo vertex={.sType=VK_STRUCTURE_TYPE_PIPELINE_VERTEX_INPUT_STATE_CREATE_INFO};
    VkPipelineInputAssemblyStateCreateInfo assembly={.sType=VK_STRUCTURE_TYPE_PIPELINE_INPUT_ASSEMBLY_STATE_CREATE_INFO,.topology=VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST};
    VkPipelineRasterizationStateCreateInfo raster={.sType=VK_STRUCTURE_TYPE_PIPELINE_RASTERIZATION_STATE_CREATE_INFO,.rasterizerDiscardEnable=VK_TRUE,.lineWidth=1};
    VkPipelineRenderingCreateInfo render={.sType=VK_STRUCTURE_TYPE_PIPELINE_RENDERING_CREATE_INFO};
    VkGraphicsPipelineCreateInfo pi={.sType=VK_STRUCTURE_TYPE_GRAPHICS_PIPELINE_CREATE_INFO,.pNext=&render,.stageCount=1,.pStages=&stage,
        .pVertexInputState=&vertex,.pInputAssemblyState=&assembly,.pRasterizationState=&raster,.layout=pipeline_layout};
    if (vkCreateGraphicsPipelines(R.c->device,VK_NULL_HANDLE,1,&pi,NULL,&pipeline)!=VK_SUCCESS) { bad=1;goto done; }
    for (unsigned i=0;i<2;i++) if (!buffer(buffers+i,i?6*layout.stride:6*16,VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT,zero) ||
        vmaMapMemory(R.c->vma,buffers[i].a,mapped+i)!=VK_SUCCESS) { bad=1;goto done; }
    VkCommandBuffer cb=vk_upload_begin();
    VkRenderingInfo ri={.sType=VK_STRUCTURE_TYPE_RENDERING_INFO,.renderArea={.extent={1,1}},.layerCount=1};
    vkCmdBeginRendering(cb,&ri);vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_GRAPHICS,pipeline);
    VkBuffer capture[]={buffers[0].b,buffers[1].b};VkDeviceSize offsets[]={0,0},sizes[]={6*16,6*layout.stride};
    rec_xfb_begin_material(R.bind_xfb,R.begin_xfb,cb,capture,offsets,sizes);
    vkCmdDraw(cb,3,2,0,0);rec_xfb_end(R.end_xfb,cb);vkCmdEndRendering(cb);rt_probe_barrier(cb);
    vk_upload_end();vk_upload_flush(1);
    for (unsigned i=0;i<2;i++) vmaInvalidateAllocation(R.c->vma,buffers[i].a,0,VK_WHOLE_SIZE);
    for (unsigned i=0;i<6;i++) {
        const float *position=(const float*)mapped[0]+4*i;const uint8_t *varying=(const uint8_t*)mapped[1]+layout.stride*i;
        float uv[2];int32_t id;memcpy(uv,varying+layout.offset[0][0],8);memcpy(&id,varying+layout.offset[1][2],4);
        if (position[0]!=i || position[1]!=i+1 || position[2]!=i+2 || position[3]!=1 ||
            uv[0]!=i*0.25f || uv[1]!=i*-0.5f || id!=-100-(int)i) bad++;
    }
done:
    vk_upload_flush(1);
    for (unsigned i=0;i<2;i++) { if (mapped[i]) vmaUnmapMemory(R.c->vma,buffers[i].a);free_buffer(buffers+i); }
    if (pipeline) vkDestroyPipeline(R.c->device,pipeline,NULL);
    if (pipeline_layout) vkDestroyPipelineLayout(R.c->device,pipeline_layout,NULL);
    if (module) vkDestroyShaderModule(R.c->device,module,NULL);free(code);
    rt_log("vertex varying fixture: two instanced triangles, separate position/float/integer output: %d mismatches",bad);return bad;
}

static int rt_probe_vertex_compute(void) {
    enum { COUNT=6 };
    RtVertexInput input[COUNT]={0};RtVertexOutput output[COUNT]={0};Buffer buffers[4]={0};void *mapped=NULL;int bad=0;
    float skeleton[36]={0};for (unsigned i=0;i<4;i++) skeleton[i*5]=1;
    skeleton[12]=10;for (unsigned i=0;i<3;i++) skeleton[16+i*5]=2;
    skeleton[31]=1;skeleton[29]=20;skeleton[32]=1;skeleton[33]=2;skeleton[34]=3;
    for (unsigned i=0;i<COUNT;i++) {
        float position[]={i,2,3},weights[]={0.25f,0.75f};
        memcpy(input[i].attributes[0],position,sizeof position);memcpy(input[i].attributes[2],weights,sizeof weights);
        input[i].attributes[4][1]=1;input[i].indices[0]=(uint32_t)((int)i-3);input[i].indices[1]=i%2;
    }
    VkRtMaterialBinding binding={0,{1,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
    uint32_t reason;VkRtMaterial *p=vk_rt_vertex_create(R.c,rt_deform_probe_spv,sizeof rt_deform_probe_spv/4,&binding,1,&reason);
    if (!p) { rt_log("vertex compute fixture creation failed: %u",reason);return 1; }
    const RtVertexInterface *face=vk_rt_vertex_interface(p);
    if (!face || face->input_mask!=((1<<0)|(1<<2)|(1<<4)) || face->output_mask!=3 || face->input_type[4][0]!=2) bad++;
    if (!buffer(buffers,sizeof input,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,input) ||
        !buffer(buffers+1,sizeof output,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,output) ||
        !buffer(buffers+2,sizeof skeleton,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,skeleton) ||
        vmaMapMemory(R.c->vma,buffers[1].a,&mapped)!=VK_SUCCESS) { bad++;goto done; }
    VkDescriptorBufferInfo in={buffers[0].b,0,sizeof input},out={buffers[1].b,0,sizeof output},bones={buffers[2].b,0,sizeof skeleton};
    VkRtMaterialWrite write={0,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=1,.descriptorCount=1,
        .descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,.pBufferInfo=&bones}};
    RtMaterialBatch batches[]={{0,1,1,0},{2,1,1,4},{4,1,1,0}};
    if (!buffer(buffers+3,sizeof batches,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT,batches)) { bad++;goto done; }
    VkDescriptorBufferInfo commands={buffers[3].b,0,sizeof batches};
    VkCommandBuffer cb=vk_upload_begin();
    // Empty and out-of-order batches exercise command offsets independently
    // of the invocation index; every original vertex is evaluated once.
    for (uint32_t batch=0;batch<3;batch++)
        if (!vk_rt_material_batch_record(p,cb,0,&write,1,&in,&out,&commands,batch,COUNT)) bad++;
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,buffers[1].a,0,VK_WHOLE_SIZE);memcpy(output,mapped,sizeof output);
    for (unsigned i=0;i<COUNT;i++) {
        float world[3];memcpy(world,output[i].attributes[0],sizeof world);
        float expected[]={i*1.75f+2.5f+i%2,18.5f+2*(i%2),5.25f+3*(i%2)};
        for (unsigned k=0;k<3;k++) if (fabsf(world[k]-expected[k])>0.00001f || fabsf(output[i].position[k]-expected[k]*2)>0.00001f) bad++;
        if (output[i].position[3]!=1 || (int32_t)output[i].attributes[1][2]!=(int)i-3-100*(int)(i%2)) bad++;
    }
done:
    vk_upload_flush(1);if (mapped) vmaUnmapMemory(R.c->vma,buffers[1].a);
    for (unsigned i=0;i<4;i++) free_buffer(buffers+i);vk_rt_material_destroy(p);
    rt_log("native vertex compute fixture: six batched vertices, empty batch, two bones, float/integer attributes and signed instance identity: %d mismatches",bad);return bad;
}

static int rt_probe_private_preparation(void) {
    enum { COUNT=6 };RtVertexInput input[COUNT]={0};RtVertexOutput output[COUNT]={0};
    float palette[8][4],sentinel[COUNT][4],result[3][COUNT][4]={0};Buffer data[5]={0};
    VkRtResources *resources=NULL;VkRtMaterial *pipeline=NULL;int bad=0;uint32_t reason=0;
    for (unsigned i=0;i<8;i++) for (unsigned k=0;k<4;k++) palette[i][k]=(float)(i*4+k);
    for (unsigned i=0;i<COUNT;i++) {
        float weights[]={.25f,.75f,0,0};memcpy(input[i].attributes[0],weights,16);
        input[i].attributes[1][0]=i;input[i].attributes[1][1]=i+1;input[i].indices[0]=i;
        for (unsigned k=0;k<4;k++) sentinel[i][k]=-100-(float)(i*4+k);
    }
    input[COUNT-1].draw[3]=1; // A rejected fetch cannot execute a storage write.
    VkRtMaterialBinding bindings[]={
        {0,{1,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}},
        {0,{2,VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}}};
    pipeline=vk_rt_vertex_create(R.c,rt_preparation_probe_spv,sizeof rt_preparation_probe_spv/4,bindings,2,&reason);
    if (pipeline || reason!=RT_MATERIAL_SHADER_SIDE_EFFECT) { bad++;vk_rt_material_destroy(pipeline); }
    pipeline=vk_rt_preparation_create(R.c,rt_preparation_probe_spv,sizeof rt_preparation_probe_spv/4,bindings,2,&reason);
    resources=vk_rt_resources_create_compact(R.c);
    if (!pipeline || !resources || !buffer(data,sizeof input,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,input) ||
        !buffer(data+1,sizeof output,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,output) ||
        !buffer(data+2,sizeof palette,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,palette) ||
        !buffer(data+3,sizeof sentinel,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_SRC_BIT,sentinel) ||
        !buffer(data+4,sizeof result,VK_BUFFER_USAGE_TRANSFER_DST_BIT,result)) { bad++;goto done; }
    VkDescriptorBufferInfo in={data[0].b,0,sizeof input},out={data[1].b,0,sizeof output},bones={data[2].b,0,sizeof palette};
    VkDescriptorBufferInfo live={data[3].b,0,sizeof sentinel},owned[2];
    VkCommandBuffer cb=vk_upload_begin();
    for (unsigned i=0;i<2;i++) if (!vk_rt_resources_private_buffer(resources,cb,&live,owned+i)) bad++;
    if (!bad) {
        if (owned[0].buffer==owned[1].buffer && owned[0].offset==owned[1].offset) bad++;
        VkRtMaterialWrite writes[]={
            {0,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=1,.descriptorCount=1,
                .descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,.pBufferInfo=&bones}},
            {0,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=2,.descriptorCount=1,
                .descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,.pBufferInfo=owned}}};
        if (!vk_rt_material_record(pipeline,cb,0,writes,2,&in,&out,COUNT)) bad++;
        rt_probe_barrier(cb);
        for (unsigned i=0;i<3;i++) {
            const VkDescriptorBufferInfo *source=i<2?owned+i:&live;
            VkBufferCopy copy={source->offset,i*sizeof sentinel,sizeof sentinel};
            vkCmdCopyBuffer(cb,source->buffer,data[4].b,1,&copy);
        }
        rt_probe_barrier(cb);
    }
    vk_upload_end();vk_upload_flush(1);
    void *mapped=NULL;
    if (vmaMapMemory(R.c->vma,data[4].a,&mapped)!=VK_SUCCESS) bad++;
    else {
        vmaInvalidateAllocation(R.c->vma,data[4].a,0,VK_WHOLE_SIZE);memcpy(result,mapped,sizeof result);
        vmaUnmapMemory(R.c->vma,data[4].a);
        for (unsigned i=0;i<COUNT;i++) for (unsigned k=0;k<4;k++) {
            float expected=i==COUNT-1?sentinel[i][k]:.25f*palette[i][k]+.75f*palette[i+1][k];
            if (!isfinite(result[0][i][k]) || fabsf(result[0][i][k]-expected)>1e-6f ||
                result[1][i][k]!=sentinel[i][k] || result[2][i][k]!=sentinel[i][k]) bad++;
        }
    }
done:
    vk_upload_flush(1);vk_rt_material_destroy(pipeline);vk_rt_resources_destroy(resources);
    for (unsigned i=0;i<5;i++) free_buffer(data+i);
    rt_log("private vertex preparation fixture: native buffer and sibling copy unchanged, owned palette output and rejected fetch: %d mismatches",bad);
    return bad;
}

static int rt_probe_preparation_replay(VkRtHybrid *hybrid) {
    if (!vk_rt_material_cache_init(R.c)) { rt_log("private preparation replay: material cache initialization failed");return 1; }
    enum { COUNT=6 };int bad=0,ready=0,pool_ready=0;Buffer readback={0};float result[COUNT][4]={0};
    pool_t pool={.flags=NVN_MEMORY_POOL_FLAGS_PHYSICAL|NVN_MEMORY_POOL_FLAGS_GPU_NO_ACCESS,.size=65536};
    pool.mem=calloc(1,(size_t)pool.size);VkMemSpan span={0};VkRtPreparation *preparation=NULL;
    VkRtResources *resources=NULL;RtSceneChunk *object=NULL;
    const GfxShader *shader=gfx_shader_own(rt_preparation_probe_spv,sizeof rt_preparation_probe_spv/4,
        "{\"stage\":\"vs\",\"cbufs\":[{\"binding\":1,\"slot\":3}],\"sbufs\":[{\"binding\":2,\"cb_slot\":0,\"cb_offset\":68,\"flags\":1}]}");
    if (!shader || !pool.mem || !(pool_ready=vk_pool_init(&pool)) ||
        !buffer(&readback,sizeof result,VK_BUFFER_USAGE_TRANSFER_DST_BIT,result)) { bad++;goto done; }
    uint64_t base=((uintptr_t)pool.mem+255)&~255ull;
    if (!vk_mem_resolve(base,1024,&span)) { bad++;goto done; }
    unsigned char raw[1024]={0};float palette[8][4];
    for (unsigned i=0;i<8;i++) for (unsigned k=0;k<4;k++) palette[i][k]=(float)(i*4+k);
    for (unsigned i=0;i<COUNT;i++) {
        float weights[]={.25f,.75f,0,0};uint32_t joints[]={i,i+1,0,0};
        memcpy(raw+512+32*i,weights,16);memcpy(raw+528+32*i,joints,16);
    }
    p_rt_bind_bytes *private_palette=calloc(1,sizeof *private_palette+sizeof palette);
    if (!private_palette) { bad++;goto done; }
    private_palette->binding=(p_bind_buf){0 /* NVN vertex stage */,0,base,sizeof palette};memcpy(private_palette->data,palette,sizeof palette);
    VkExec ex={.cb=vk_upload_begin(),.native_recipe=1,.barrier_at=-1};
    ex.ubo[0 /* NVN vertex stage */][0]=private_palette->binding;ex.private_ubo[0 /* NVN vertex stage */][0]=private_palette;
    ex.native_ubo[0 /* NVN vertex stage */][0]=(RtNativeBufferRef){.owner=88,.generation=1,.size=sizeof palette,.rings=2};
    ex.ssbo[0 /* NVN vertex stage */][0]=(p_bind_buf){0 /* NVN vertex stage */,0,base+256,sizeof result};
    vkCmdUpdateBuffer(ex.cb,span.buffer,span.offset,sizeof raw,raw);rt_probe_barrier(ex.cb);
    RtVertexFetch fetch={.count=COUNT,.vertices=COUNT,.mask=3};
    fetch.attributes[0]=(RtVertexAttribute){base+512,COUNT*32,32,0,rt_vertex_fetch_format(VK_FORMAT_R32G32B32A32_SFLOAT),0};
    fetch.attributes[1]=(RtVertexAttribute){base+512,COUNT*32,32,16,rt_vertex_fetch_format(VK_FORMAT_R32G32B32A32_UINT),0};
    if (!vk_rt_preparation_capture(&preparation,&ex,shader,&fetch)) { rt_log("private preparation replay: binding capture failed");bad++; }
    vk_upload_end();vk_upload_flush(1);free(private_palette);
    uint64_t deadline=kern_now_ns()+5000000000ull;
    do { vk_rt_preparation_cache_request(shader,&ready,NULL);if (ready) break;plat_sleep_ms(1); } while (kern_now_ns()<deadline);
    if (ready!=1 || !preparation) { rt_log("private preparation replay: pipeline state %d",ready);bad++;goto done; }
    object=calloc(1,sizeof *object+sizeof(RtScenePlacement));if (!object) { bad++;goto done; }
    float world[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1},camera[14][4]={0};
    RtSceneMesh selected={.transform_buffer=77};RtSceneBuffer pose={88,1,sizeof palette,palette};
    *object=(RtSceneChunk){.owner=1001,.generation=1,.count=1,.mesh_count=1,.meshes=&selected,.buffer_count=1,.buffers=&pose};
    memcpy(object->placements[0].world,world,sizeof world);
    VkRtMeshRecord mesh={.identity={.owner=1001,.generation=1,.kind=RT_NATIVE_DRAW_OBJECT,.transform_buffer=77},.preparation=preparation};
    for (unsigned run=0;run<2;run++) {
        if (run) for (unsigned i=0;i<8;i++) for (unsigned k=0;k<4;k++) palette[i][k]+=10;
        resources=vk_rt_resources_create_compact(R.c);if (!resources) { bad++;break; }
        VkDescSlot descriptor={.buffer={span.buffer,span.offset+256,sizeof result}};
        VkRtMaterialWrite write={0,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.descriptorCount=1,
            .descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,.pBufferInfo=&descriptor.buffer}};
        uint64_t alias=base+256;
        VkRtMaterialSnapshot vertex={.count=1,.descriptors=&descriptor,.writes=&write,.native_addresses=&alias},fragment={0};
        ex=(VkExec){.cb=vk_upload_begin(),.barrier_at=-1};
        if (!vk_rt_preparation_run(hybrid,&ex,&mesh,object,world,camera,1,resources,&vertex,&fragment)) {
            rt_log("private preparation replay: queued pose %u failed",run);bad++;
        }
        else {
            VkBufferCopy copy={descriptor.buffer.offset,0,sizeof result};rt_probe_barrier(ex.cb);
            vkCmdCopyBuffer(ex.cb,descriptor.buffer.buffer,readback.b,1,&copy);rt_probe_barrier(ex.cb);
        }
        vk_upload_end();vk_upload_flush(1);vk_rt_prepared_free(vertex.prepared);
        void *mapped=NULL;
        if (vmaMapMemory(R.c->vma,readback.a,&mapped)!=VK_SUCCESS) bad++;
        else {
            vmaInvalidateAllocation(R.c->vma,readback.a,0,VK_WHOLE_SIZE);memcpy(result,mapped,sizeof result);vmaUnmapMemory(R.c->vma,readback.a);
            for (unsigned i=0;i<COUNT;i++) for (unsigned k=0;k<4;k++)
                if (!isfinite(result[i][k]) || fabsf(result[i][k]-(.25f*palette[i][k]+.75f*palette[i+1][k]))>1e-6f) bad++;
        }
        vk_rt_resources_destroy(resources);resources=NULL;
    }
done:
    vk_upload_flush(1);vk_rt_resources_destroy(resources);vk_rt_preparation_release(preparation,0);
    free(object);free_buffer(&readback);if (pool_ready) vk_pool_fini(&pool);free(pool.mem);gfx_shader_release_private(shader);
    rt_log("private preparation replay fixture: native binding capture, changed queued pose and consumer alias: %d mismatches",bad);return bad;
}

static int rt_probe_hit_vertices(VkRtHybrid *hybrid) {
    enum { N=8 };Buffer data[N]={0};void *mapped=NULL;int bad=0;uint32_t reason;
    VkRtMaterial *pipeline=vk_rt_vertex_create(R.c,rt_vertex_probe_spv,sizeof rt_vertex_probe_spv/4,NULL,0,&reason);
    if (!pipeline) return 1;
    RtVertexFetch fetch={.count=6,.vertices=6,.first_instance=2};
    RtMaterialGeometry geometry={.vertices=6,.provoking=2,.viewport_scale={1,1,1,0}};
    RtMaterialInterface fragment={0};memset(fragment.input_type,0xff,sizeof fragment.input_type);
    fragment.input_type[0][0]=fragment.input_type[0][1]=0;
    fragment.input_type[1][2]=1;fragment.interpolation[1][2]=1;
    RtMaterialHit hits[3]={0};
    for (unsigned i=0;i<2;i++) {
        for (unsigned lane=0;lane<4;lane++) { hits[i].barycentrics[lane][0]=0.5f;hits[i].barycentrics[lane][1]=hits[i].barycentrics[lane][2]=0.25f; }
        hits[i].identity[1]=i*3;hits[i].identity[2]=1;hits[i].identity[3]=i+30;
    }
    hits[2].identity[0]=UINT32_MAX;
    RtMaterialBatch commands[]={{2,1,1,0},{0,1,1,2}},empty[2]={0};
    RtVertexInput input[9]={0};RtVertexOutput vertices[9]={0};RtMaterialInput result[12]={0};
    if (!rt_material_vertex_link(&geometry,vk_rt_vertex_interface(pipeline),&fragment) ||
        !buffer(data+7,sizeof fetch,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,&fetch)) { bad++;goto done; }
    geometry.vertex_source=data[7].address;
    const void *values[]={&geometry,hits,input,commands,empty,vertices,result};
    size_t sizes[]={sizeof geometry,sizeof hits,sizeof input,sizeof commands,sizeof empty,sizeof vertices,sizeof result};
    for (unsigned i=0;i<7;i++) if (!buffer(data+i,sizes[i],VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|
        (i==4?VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT:0),values[i])) { bad++;goto done; }
    if (vmaMapMemory(R.c->vma,data[6].a,&mapped)!=VK_SUCCESS) { bad++;goto done; }
    RtHitVertexParameters parameters={data[0].address,data[1].address,data[2].address,data[3].address,data[4].address,3,1,2,0};
    VkDescriptorBufferInfo in={data[2].b,0,sizeof input},out={data[5].b,0,sizeof vertices},batch={data[4].b,0,sizeof commands};
    VkDescriptorBufferInfo gather[]={{data[0].b,0,sizeof geometry},{data[1].b,0,sizeof hits},{data[6].b,0,sizeof result}};
    VkCommandBuffer cb=vk_upload_begin();
    if (!vk_rt_hybrid_hit_vertices_record(hybrid,cb,&parameters) ||
        !vk_rt_material_batch_record(pipeline,cb,0,NULL,0,&in,&out,&batch,1,9) ||
        !vk_rt_material_batch_record(pipeline,cb,0,NULL,0,&in,&out,&batch,0,9) ||
        !vk_rt_hybrid_gather_vertices_record(hybrid,cb,0,gather,3,data[5].address)) bad++;
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,data[6].a,0,VK_WHOLE_SIZE);
    memcpy(result,mapped,sizeof result);
    for (unsigned i=0;i<2;i++) for (unsigned lane=0;lane<4;lane++) {
        RtMaterialInput *r=result+i*4+lane;float uv[2],fragment_x;memcpy(uv,r->varying[0],sizeof uv);memcpy(&fragment_x,r->frag_coord,4);
        float value=6.75f+3*i;
        if (fabsf(uv[0]-value*0.25f)>1e-6f || fabsf(uv[1]+value*0.5f)>1e-6f ||
            (int32_t)r->varying[1][2]!=-108-(int)i*3 || r->flags[1]!=1 || r->flags[2]!=i+30 ||
            fabsf(fragment_x-value)>1e-6f) bad++;
    }
    for (unsigned lane=0;lane<4;lane++) if (result[8+lane].flags[1]) bad++;
done:
    vk_upload_flush(1);if (mapped) vmaUnmapMemory(R.c->vma,data[6].a);
    for (unsigned i=0;i<N;i++) free_buffer(data+i);vk_rt_material_destroy(pipeline);
    rt_log("native hit vertices: two triangles, original vertex program, flat and smooth interpolation, empty batch and absent hit: %d mismatches",bad);
    return bad;
}

static int rt_probe_native_instance(VkRtHybrid *hybrid,const pool_t *pool,Buffer *input,Buffer *output,void *mapped,int mode) {
    int terrain=mode==1;
    uint32_t reason;VkRtMaterial *pipeline=vk_rt_vertex_create(R.c,
        terrain?rt_surface_vertex_probe_spv:rt_instance_probe_spv,
        terrain?sizeof rt_surface_vertex_probe_spv/4:sizeof rt_instance_probe_spv/4,NULL,0,&reason);
    if (!pipeline) return 1;
    VkRtMeshRecord mesh={.vertex={.pipeline=pipeline},.primitive=4};
    if (mode==2) { mesh.identity.kind=RT_NATIVE_DRAW_PROP;mesh.identity.model_flags=8; }
    mesh.source=(RtVertexFetch){.indices=(uintptr_t)pool->mem+33,.index_bytes=3,.count=3,.vertices=3,.index_size=1,
        .base_vertex=(uint32_t)-3,.first_instance=2,.mask=(1<<0)|(1<<3)|(1<<4)|(1<<5)|(1<<6)};
    mesh.source.attributes[0]=(RtVertexAttribute){(uintptr_t)pool->mem,24,8,0,rt_vertex_fetch_format(VK_FORMAT_R16G16B16_SFLOAT),0};
    for (unsigned i=0;i<4;i++) mesh.source.attributes[i+3]=(RtVertexAttribute){0xbad,52,52,i*16,
        rt_vertex_fetch_format(i==3?VK_FORMAT_R32_SFLOAT:VK_FORMAT_R32G32B32A32_SFLOAT),1};
    if (terrain) { mesh.identity.kind=RT_NATIVE_DRAW_TERRAIN;mesh.source.mask=1; }
    float camera[14][4]={0},world[16]={2,0,0,0,0,3,0,0,0,0,4,0,1004,60006,1008,1};
    camera[0][2]=1;camera[1][1]=1;camera[2][0]=-1;
    camera[0][3]=-1000;camera[1][3]=-60000;camera[2][3]=1000;
    camera[11][2]=-1;camera[12][1]=1;camera[13][0]=1;
    camera[11][3]=1000;camera[12][3]=60000;camera[13][3]=1000;
    VkRtResources *resources=vk_rt_resources_create_compact(R.c);
    VkExec ex={.cb=vk_upload_begin(),.barrier_at=-1};
    VkDescriptorBufferInfo in={input->b,0,3*sizeof(RtVertexInput)},out={output->b,0,3*sizeof(RtVertexOutput)};
    int bad=!vk_rt_mesh_vertex_record(hybrid,&ex,&mesh,&mesh.vertex,world,camera,0.75f,resources,&in,&out);
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,output->a,0,VK_WHOLE_SIZE);
    for (unsigned i=0;i<3;i++) {
        const RtVertexOutput *v=(const RtVertexOutput*)mapped+i;float x=(float[]){2,0,1}[i];
        float expected[]={20,12,-4-2*x,1};
        if (terrain) { expected[0]=x;expected[1]=2;expected[2]=3; }
        for (unsigned k=0;k<4;k++) if (fabsf(v->position[k]-expected[k])>1e-5f) bad++;
        float alpha;memcpy(&alpha,v->attributes[2],4);
        if (!terrain && (v->attributes[1][0]!=2 || alpha!=0.75f)) bad++;
    }
    vk_rt_resources_destroy(resources);vk_rt_material_destroy(pipeline);
    rt_log("native %s fixture: indexed vertex recipe at altitude: %d mismatches",terrain?"terrain":mode==2?"proximity prop":"prop instance",bad);
    return bad;
}
static int rt_probe_object_uniforms(void) {
    float source[64],expected[64];for (unsigned i=0;i<64;i++) source[i]=(float)i+0.5f;
    memcpy(expected,source,sizeof source);
    float world[16]={2,0,0,0,0,3,0,0,0,0,4,0,1004,60006,1008,1},camera[14][4]={0};
    for (unsigned i=0;i<3;i++) { camera[i][i]=1;camera[11+i][i]=1; }
    camera[11][3]=1000;camera[12][3]=60000;camera[13][3]=1000;
    for (unsigned i=0;i<3;i++) camera[i][3]=-camera[11+i][3];
    camera[3][0]=1.3f;camera[4][1]=1.7f;camera[5][3]=0.1f;camera[6][2]=-1;
    expected[40]=0.375f;if (!rt_world_object_uniform(expected,world,camera)) return 1;
    VkRtResources *resources=vk_rt_resources_create_compact(R.c);Buffer readback={0};void *mapped=NULL;
    VkDescriptorBufferInfo copy;int bad=0;
    if (!resources || !vk_rt_resources_data(resources,source,sizeof source,&copy) ||
        !buffer(&readback,sizeof source,VK_BUFFER_USAGE_TRANSFER_DST_BIT,source) ||
        vmaMapMemory(R.c->vma,readback.a,&mapped)!=VK_SUCCESS) { bad++;goto done; }
    VkRtMeshRecord mesh={.identity={.kind=RT_NATIVE_DRAW_OBJECT,.transform_buffer=42}};
    RtNativeBufferRef ref={.owner=42,.generation=1,.size=sizeof source};
    VkRtMaterialWrite write={0,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.descriptorCount=1,
        .descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,.pBufferInfo=&copy}};
    VkRtMaterialSnapshot snapshot={.writes=&write,.count=1,.native_buffers=&ref};
    VkExec ex={.cb=vk_upload_begin(),.barrier_at=-1};
    if (!vk_rt_mesh_object_uniforms(&mesh,&ex,world,camera,0.375f,&snapshot)) bad++;
    VkBufferCopy region={copy.offset,0,sizeof source};vkCmdCopyBuffer(ex.cb,copy.buffer,readback.b,1,&region);
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,readback.a,0,VK_WHOLE_SIZE);
    for (unsigned i=0;i<64;i++) if (fabsf(((float*)mapped)[i]-expected[i])>1e-5f) bad++;
    float palette[24];for (unsigned i=0;i<24;i++) palette[i]=300+(float)i;
    RtSceneBuffer pose={43,7,sizeof palette,palette};
    mesh.identity.owner=101;mesh.identity.generation=11;
    RtSceneChunk object={.owner=101,.generation=11,.count=1,.buffers=&pose,.buffer_count=1};
    ref.owner=43;ref.generation=8;ex.cb=vk_upload_begin();
    if (vk_rt_mesh_pose_uniforms(&mesh,&ex,&object,&snapshot)) bad++;
    ref.generation=7;
    if (!vk_rt_mesh_pose_uniforms(&mesh,&ex,&object,&snapshot)) bad++;
    vkCmdCopyBuffer(ex.cb,copy.buffer,readback.b,1,&region);
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,readback.a,0,VK_WHOLE_SIZE);
    memcpy(expected,palette,sizeof palette);
    for (unsigned i=0;i<64;i++) if (fabsf(((float*)mapped)[i]-expected[i])>1e-5f) bad++;
done:
    vk_upload_flush(1);if (mapped) vmaUnmapMemory(R.c->vma,readback.a);
    free_buffer(&readback);vk_rt_resources_destroy(resources);
    rt_log("native object uniform fixture: queued transform and opacity, preserved unrelated bytes: %d mismatches",bad);return bad;
}
static int rt_probe_dynamic_object(VkRtHybrid *hybrid,const pool_t *pool,Buffer *input,Buffer *output) {
    uint32_t reason;int bad=0;
    VkRtMaterialBinding bindings[2]={0};
    for (unsigned i=0;i<2;i++) bindings[i].layout=(VkDescriptorSetLayoutBinding){
        .binding=i,.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,.descriptorCount=1,
        .stageFlags=VK_SHADER_STAGE_COMPUTE_BIT};
    VkRtMaterial *vertex=vk_rt_vertex_create(R.c,rt_object_probe_spv,sizeof rt_object_probe_spv/4,bindings,2,&reason);
    VkRtResources *resources=vk_rt_resources_create_compact(R.c);Buffer clip={0};void *mapped=NULL;
    VkDescriptorSetLayout set=0;VkPipelineLayout layout=0;VkPipeline convert=0;
    float zero[60]={0},positions[12]={0};VkDescriptorBufferInfo constants[2];
    if (!vertex || !resources || !vk_rt_resources_data(resources,zero,sizeof zero,constants) ||
        !vk_rt_resources_data(resources,zero,96,constants+1) ||
        !buffer(&clip,sizeof positions,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,positions) ||
        vmaMapMemory(R.c->vma,clip.a,&mapped)!=VK_SUCCESS ||
        !pipeline(&set,&layout,&convert,NULL,0,24,rt_dynamic_vertices_spv,sizeof rt_dynamic_vertices_spv)) { bad++;goto done; }
    RtNativeBufferRef refs[]={{42,1,0,240,0,2},{43,2,0,96,0,2}};
    VkRtMaterialWrite writes[2]={0};
    for (unsigned i=0;i<2;i++) writes[i].write=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstBinding=i,.descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,.pBufferInfo=constants+i};
    VkRtMaterialSnapshot snapshot={.pipeline=vertex,.writes=writes,.count=2,.native_buffers=refs};
    VkRtMeshRecord mesh={.identity={.owner=1001,.generation=7,.kind=RT_NATIVE_DRAW_OBJECT,.transform_buffer=42},.vertex={.pipeline=vertex},.primitive=4};
    mesh.source=(RtVertexFetch){.indices=(uintptr_t)pool->mem+33,.index_bytes=3,.count=3,.vertices=3,.index_size=1,
        .base_vertex=(uint32_t)-3,.mask=1};
    mesh.source.attributes[0]=(RtVertexAttribute){(uintptr_t)pool->mem,24,8,0,rt_vertex_fetch_format(VK_FORMAT_R16G16B16_SFLOAT),0};
    float world[16]={2,0,0,0,0,3,0,0,0,0,4,0,1004,60006,1008,1},camera[14][4]={0};
    for (unsigned i=0;i<3;i++) { camera[i][i]=1;camera[11+i][i]=1; }
    camera[11][3]=1000;camera[12][3]=60000;camera[13][3]=1000;
    for (unsigned i=0;i<3;i++) camera[i][3]=-camera[11+i][3];
    camera[3][0]=1.3f;camera[4][1]=1.7f;camera[5][3]=0.1f;camera[6][2]=-1;
    float bones[24]={1,0,0,1,0,1,0,0,0,0,1,0,1,0,0,3,0,1,0,2,0,0,1,0};
    RtSceneBuffer pose={43,2,sizeof bones,bones};
    for (unsigned run=0;run<2;run++) {
        world[13]+=run*20;bones[15]+=run*4;
        if (!rt_scene_publish_object(1001,7,world,&pose,1)) { bad++;break; }
        RtSceneSnapshot *scene=rt_scene_acquire();const RtSceneSnapshot *old=rt_scene_replay_set(scene);
        VkExec ex={.cb=vk_upload_begin(),.barrier_at=-1};
        VkDescriptorBufferInfo in={input->b,0,3*sizeof(RtVertexInput)},out={output->b,0,3*sizeof(RtVertexOutput)};
        if (!vk_rt_mesh_vertex_record(hybrid,&ex,&mesh,&snapshot,world,camera,1,resources,&in,&out)) bad++;
        rt_scene_replay_set(old);rt_scene_release(scene);
        rt_probe_barrier(ex.cb);vkCmdBindPipeline(ex.cb,VK_PIPELINE_BIND_POINT_COMPUTE,convert);
        struct { uint64_t source,destination;uint32_t count,first; } pc={output->address,clip.address,3,0};
        vkCmdPushConstants(ex.cb,layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof pc,&pc);vkCmdDispatch(ex.cb,1,1,1);
        vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,clip.a,0,VK_WHOLE_SIZE);
        float uniforms[60]={0};rt_world_object_uniform(uniforms,world,camera);
        for (unsigned i=0;i<3;i++) {
            float local[4]={(float[]){2,0,1}[i]+2.5f+3*run,3.5f,3,1};
            for (unsigned r=0;r<4;r++) {
                float expected=0;for (unsigned k=0;k<4;k++) expected+=uniforms[r*4+k]*local[k];
                if (fabsf(((float*)mapped)[i*4+r]-expected)>1e-4f) bad++;
            }
        }
    }
    rt_scene_remove(1001);
done:
    vk_upload_flush(1);if (mapped) vmaUnmapMemory(R.c->vma,clip.a);free_buffer(&clip);
    if (convert) vkDestroyPipeline(R.c->device,convert,NULL);
    if (layout) vkDestroyPipelineLayout(R.c->device,layout,NULL);
    if (set) vkDestroyDescriptorSetLayout(R.c->device,set,NULL);
    vk_rt_resources_destroy(resources);vk_rt_material_destroy(vertex);
    rt_log("dynamic object fixture: current root and two-bone pose, indexed native VS and persistent geometry emission: %d mismatches",bad);return bad;
}
static int rt_probe_animated_prop(VkRtHybrid *hybrid,const pool_t *pool,Buffer *input,Buffer *output,void *mapped) {
    uint32_t reason;int bad=0;
    VkRtMaterialBinding binding={0,{.binding=0,.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
        .descriptorCount=1,.stageFlags=VK_SHADER_STAGE_COMPUTE_BIT}};
    VkRtMaterial *vertex=vk_rt_vertex_create(R.c,rt_animated_prop_probe_spv,sizeof rt_animated_prop_probe_spv/4,&binding,1,&reason);
    VkRtResources *resources=vk_rt_resources_create_compact(R.c);
    if (!vertex || !resources) { bad++;goto done; }
    VkRtMeshRecord mesh={.identity={.kind=RT_NATIVE_DRAW_PROP,.model=7,.model_flags=4,
        .animation_buffer=42,.animation_offset=256},.vertex={.pipeline=vertex},.primitive=4};
    mesh.source=(RtVertexFetch){.indices=(uintptr_t)pool->mem+33,.index_bytes=3,.count=3,.vertices=3,.index_size=1,
        .base_vertex=(uint32_t)-3,.first_instance=19,.mask=1|(1<<3)|(1<<4)|(1<<5)};
    mesh.source.attributes[0]=(RtVertexAttribute){(uintptr_t)pool->mem,24,8,0,rt_vertex_fetch_format(VK_FORMAT_R16G16B16_SFLOAT),0};
    for (unsigned i=0;i<3;i++) mesh.source.attributes[i+3]=(RtVertexAttribute){0xbad,52,52,i*16,
        rt_vertex_fetch_format(VK_FORMAT_R32G32B32A32_SFLOAT),1};
    float camera[14][4]={0},world[16]={2,0,0,0,0,3,0,0,0,0,4,0,1004,60006,1008,1};
    for (unsigned i=0;i<3;i++) { camera[i][i]=1;camera[11+i][i]=1; }
    camera[11][3]=1000;camera[12][3]=60000;camera[13][3]=1000;
    for (unsigned i=0;i<3;i++) camera[i][3]=-camera[11+i][3];
    for (unsigned run=0;run<2;run++) {
        float palette[28]={1,0,0,0,1,0,0,3+run,0,1,0,4,0,0,1,5};
        RtSceneAnimation animation={3,7,sizeof palette,palette};
        // An undisplayed model can borrow only the descriptor identity of an
        // existing native slot. The complete owned palette must replace even
        // a smaller slot before its vertex program reads it.
        RtNativeBufferRef ref={.owner=42,.generation=1,.offset=256,.size=run?16:sizeof palette};
        VkDescSlot descriptor={0};
        VkRtMaterialWrite write={0,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=0,.descriptorCount=1,
            .descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,.pBufferInfo=&descriptor.buffer}};
        VkRtMaterialSnapshot snapshot={.pipeline=vertex,.writes=&write,.descriptors=&descriptor,.count=1,.native_buffers=&ref};
        ref.offset=0;if (vk_rt_mesh_animation_uniforms(&mesh,&animation,resources,&snapshot,1)) bad++;ref.offset=256;
        if (!vk_rt_mesh_animation_uniforms(&mesh,&animation,resources,&snapshot,1)) { bad++;break; }
        memset(palette,0,sizeof palette); // queued resources must already own the pose
        VkExec ex={.cb=vk_upload_begin(),.barrier_at=-1};
        VkDescriptorBufferInfo in={input->b,0,3*sizeof(RtVertexInput)},out={output->b,0,3*sizeof(RtVertexOutput)};
        if (!vk_rt_mesh_vertex_record(hybrid,&ex,&mesh,&snapshot,world,camera,1,resources,&in,&out)) bad++;
        vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,output->a,0,VK_WHOLE_SIZE);
        for (unsigned i=0;i<3;i++) {
            const RtVertexOutput *v=(const RtVertexOutput*)mapped+i;float x=(float[]){2,0,1}[i];
            float expected[]={10+2*x+2*run,24,40,1};
            for (unsigned k=0;k<4;k++) if (fabsf(v->position[k]-expected[k])>1e-5f) bad++;
            if (v->attributes[1][0]!=0) bad++;
        }
    }
done:
    vk_upload_flush(1);vk_rt_resources_destroy(resources);vk_rt_material_destroy(vertex);
    rt_log("animated prop fixture: current owned palette, original instance rebasing, native vertex pipeline at altitude: %d mismatches",bad);
    return bad;
}
static int rt_probe_auxiliary_prop(VkRtHybrid *hybrid,const pool_t *pool,Buffer *input,Buffer *output,void *mapped) {
    uint32_t reason;int bad=0;
    VkRtMaterialBinding binding={0,{.binding=0,.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,
        .descriptorCount=1,.stageFlags=VK_SHADER_STAGE_COMPUTE_BIT}};
    VkRtMaterial *vertex=vk_rt_vertex_create(R.c,rt_auxiliary_prop_probe_spv,sizeof rt_auxiliary_prop_probe_spv/4,&binding,1,&reason);
    VkRtResources *resources=vk_rt_resources_create_compact(R.c);
    if (!vertex || !resources) { bad++;goto done; }
    VkRtMeshRecord mesh={.identity={.kind=RT_NATIVE_DRAW_PROP,.model=7,
        .auxiliary_buffer=42,.auxiliary_offset=256,.auxiliary_channel=1},.vertex={.pipeline=vertex},.primitive=4};
    mesh.source=(RtVertexFetch){.indices=(uintptr_t)pool->mem+33,.index_bytes=3,.count=3,.vertices=3,.index_size=1,
        .base_vertex=(uint32_t)-3,.first_instance=19,.mask=1|(1<<3)|(1<<4)|(1<<5)};
    mesh.source.attributes[0]=(RtVertexAttribute){(uintptr_t)pool->mem,24,8,0,rt_vertex_fetch_format(VK_FORMAT_R16G16B16_SFLOAT),0};
    for (unsigned i=0;i<3;i++) mesh.source.attributes[i+3]=(RtVertexAttribute){0xbad,52,52,i*16,
        rt_vertex_fetch_format(VK_FORMAT_R32G32B32A32_SFLOAT),1};
    float camera[14][4]={0},world[16]={2,0,0,0,0,3,0,0,0,0,4,0,1004,60006,1008,1};
    for (unsigned i=0;i<3;i++) { camera[i][i]=1;camera[11+i][i]=1; }
    camera[11][3]=1000;camera[12][3]=60000;camera[13][3]=1000;
    for (unsigned i=0;i<3;i++) camera[i][3]=-camera[11+i][3];
    for (unsigned run=0;run<2;run++) {
        float values[8]={-99,-99,-99,-99,3+run,4,5,0};
        RtSceneAnimation auxiliary={3,7,sizeof values,values,1};
        RtNativeBufferRef ref={.owner=42,.generation=1,.offset=256,.size=4096};
        VkDescSlot descriptor={0};
        VkRtMaterialWrite write={0,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=0,.descriptorCount=1,
            .descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,.pBufferInfo=&descriptor.buffer}};
        VkRtMaterialSnapshot snapshot={.pipeline=vertex,.writes=&write,.descriptors=&descriptor,.count=1,.native_buffers=&ref},empty={0};
        mesh.identity.auxiliary_channel=2;
        if (vk_rt_mesh_auxiliary_uniforms(&mesh,&auxiliary,resources,&snapshot,&empty)) bad++;
        mesh.identity.auxiliary_channel=1;
        if (!vk_rt_mesh_auxiliary_uniforms(&mesh,&auxiliary,resources,&snapshot,&empty)) { bad++;break; }
        memset(values,0,sizeof values);
        VkExec ex={.cb=vk_upload_begin(),.barrier_at=-1};
        VkDescriptorBufferInfo in={input->b,0,3*sizeof(RtVertexInput)},out={output->b,0,3*sizeof(RtVertexOutput)};
        if (!vk_rt_mesh_vertex_record(hybrid,&ex,&mesh,&snapshot,world,camera,1,resources,&in,&out)) bad++;
        vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,output->a,0,VK_WHOLE_SIZE);
        for (unsigned i=0;i<3;i++) {
            const RtVertexOutput *v=(const RtVertexOutput*)mapped+i;float x=(float[]){2,0,1}[i];
            float expected[]={10+2*x+2*run,24,40,1};
            for (unsigned k=0;k<4;k++) if (fabsf(v->position[k]-expected[k])>1e-5f) bad++;
        }
    }
done:
    vk_upload_flush(1);vk_rt_resources_destroy(resources);vk_rt_material_destroy(vertex);
    rt_log("auxiliary prop fixture: owned per-instance channel selection and native vertex evaluation: %d mismatches",bad);
    return bad;
}
static int rt_probe_topology(VkRtHybrid *hybrid) {
    enum { N=530, MAX_OUTPUT=(N-2)*3*2 };
    int bad=0;uint32_t raw[N+1],expected[N],starts[N];
    RtVertexInput *zero=calloc(MAX_OUTPUT,sizeof *zero);if (!zero) return 1;
    if (rt_vertex_triangle_count(2,4,0) || rt_vertex_triangle_count(UINT32_MAX,5,0) ||
        rt_vertex_triangle_count(5,4,0)!=3 || rt_vertex_triangle_count(6,5,0)!=12) bad++;
    for (unsigned primitive=4;primitive<=6;primitive++) for (unsigned size=1;size<=4;size*=2)
    for (unsigned restart=0;restart<2;restart++) {
        Buffer buffers[4]={0};void *mapped=NULL;memset(raw,0,sizeof raw);
        uint32_t marker=size==1?255:size==2?65535:UINT32_MAX,start=0;
        for (unsigned i=0;i<N;i++) {
            uint32_t value=10+i%190;
            if (restart && (i==0 || i==1 || i==4 || i==6 || i==254 || i==256 || i==257 || i==529)) value=marker;
            expected[i]=value;memcpy((unsigned char*)raw+(i+1)*size,&value,size);
            if (restart && value==marker) start=i+1;
            starts[i]=start;
        }
        uint32_t vertices=rt_vertex_triangle_count(N,primitive,restart),count=vertices*2;
        RtVertexFetch fetch={.count=count,.vertices=vertices,.first=1,.base_vertex=(uint32_t)-3,
            .first_instance=7,.index_size=size,.topology=primitive==4 && !restart?0:primitive,
            .source_vertices=N,.restart=restart,.restart_index=marker};
        if (!buffer(buffers,sizeof raw,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,raw) ||
            !buffer(buffers+1,sizeof starts,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,NULL) ||
            !buffer(buffers+2,(uint64_t)count*sizeof *zero,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,zero)) { bad++;goto topology_done; }
        fetch.indices=buffers[0].address;fetch.index_bytes=(N+1)*size;
        fetch.segments=buffers[1].address;fetch.segment_bytes=sizeof starts;
        if (!buffer(buffers+3,sizeof fetch,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,&fetch) ||
            vmaMapMemory(R.c->vma,buffers[2].a,&mapped)!=VK_SUCCESS) { bad++;goto topology_done; }
        VkCommandBuffer cb=vk_upload_begin();
        RtVertexFetchParameters pc={buffers[3].address,buffers[1].address,N,0};
        if (restart && !vk_rt_hybrid_vertex_segments_record(hybrid,cb,&pc)) bad++;
        pc.destination=buffers[2].address;pc.count=count;
        if (!vk_rt_hybrid_vertex_fetch_record(hybrid,cb,&pc)) bad++;
        vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,buffers[2].a,0,VK_WHOLE_SIZE);
        for (unsigned i=0;i<count;i++) {
            unsigned v=i%vertices,t=v/3,k=v%3,index=v;int valid=1;
            if (fetch.topology) {
                unsigned begin=starts[t+2];valid=begin<=t;
                if (primitive==4) { valid=valid && (t-begin)%3==0;index=t+k; }
                if (primitive==5) index=t+(k==0?0:k==1?1+((t-begin)%2):2-((t-begin)%2));
                if (primitive==6) index=k==2?begin:t+1+k;
            }
            const RtVertexInput *out=(const RtVertexInput*)mapped+i;
            if (!valid) { if (!out->draw[3]) bad++;continue; }
            if (out->draw[3] || out->indices[0]!=expected[index]-3 ||
                out->indices[1]!=i/vertices+7 || out->indices[2]!=(uint32_t)-3 || out->indices[3]!=7) bad++;
        }
topology_done:
        vk_upload_flush(1);if (mapped) vmaUnmapMemory(R.c->vma,buffers[2].a);
        for (unsigned i=0;i<4;i++) free_buffer(buffers+i);
    }
    free(zero);rt_log("native topology fixture: lists, strips, fans, three index widths, restart boundaries and base instance: %d mismatches",bad);
    return bad;
}
static int rt_probe_vertex_fetch(VkRtHybrid *hybrid) {
    enum { COUNT=8 };Buffer buffers[5]={0};void *mapped[2]={0};int bad=0;
    pool_t pool={.flags=NVN_MEMORY_POOL_FLAGS_PHYSICAL|NVN_MEMORY_POOL_FLAGS_GPU_NO_ACCESS,.size=65536};
    pool.mem=malloc((size_t)pool.size);int pool_ready=0;VkMemSpan pool_span={0};
    RtVertexInput zero_input[COUNT]={0};RtVertexOutput zero_output[COUNT]={0};
    uint8_t raw[64]={0};uint16_t positions[]={0,0x4000,0x4200,0,0x3c00,0x4000,0x4200,0,0x4000,0x4000,0x4200,0};
    uint16_t weights[]={0x3400,0x3a00};uint8_t joints[]={0,1},indices[]={0,5,3,4,102};
    int8_t normal[]={-128,-64,0,127};uint32_t packed=1023u|(512u<<10)|(2u<<30);
    uint32_t ufloat=0x3c0u|(0x400u<<11)|(0x1c0u<<22);
    memcpy(raw,positions,sizeof positions);memcpy(raw+24,weights,4);memcpy(raw+28,joints,2);
    memcpy(raw+32,indices,5);memcpy(raw+40,normal,4);memcpy(raw+44,&packed,4);memcpy(raw+48,&ufloat,4);
    float skeleton[36]={0};for (unsigned i=0;i<4;i++) skeleton[i*5]=1;
    skeleton[12]=10;for (unsigned i=0;i<3;i++) skeleton[16+i*5]=2;
    skeleton[31]=1;skeleton[29]=20;skeleton[32]=1;skeleton[33]=2;skeleton[34]=3;
    VkRtMaterialBinding binding={0,{1,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
    uint32_t reason;VkRtMaterial *pipeline=vk_rt_vertex_create(R.c,rt_deform_probe_spv,sizeof rt_deform_probe_spv/4,&binding,1,&reason);
    if (!pipeline) { free(pool.mem);return 1; }
    if (!pool.mem || !(pool_ready=vk_pool_init(&pool)) || !vk_mem_resolve((uintptr_t)pool.mem,sizeof raw,&pool_span)) { bad++;goto done; }
    VkBufferDeviceAddressInfo pool_address={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=pool_span.buffer};
    uint64_t address=vkGetBufferDeviceAddress(R.c->device,&pool_address)+pool_span.offset;
    if (!address || !buffer(buffers+1,sizeof zero_input,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,zero_input) ||
        !buffer(buffers+2,sizeof zero_output,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,zero_output) ||
        !buffer(buffers+3,sizeof skeleton,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,skeleton)) { bad++;goto done; }
    RtVertexFetch fetch={.count=COUNT,.vertices=4,
        .first=1,.base_vertex=(uint32_t)-3,.first_instance=2,.index_size=1,.mask=(1<<0)|(1<<2)|(1<<4)|(1<<6)|(1<<7)|(1<<8)};
    if (!vk_exec_vertex_indices_borrow((uintptr_t)pool.mem+33,4,&fetch)) { bad++;goto done; }
    // The borrowed source begins one byte into a word; first zero now selects
    // the same index 5 as the original aligned source's first one.
    fetch.first--;
    fetch.attributes[0]=(RtVertexAttribute){address,22,8,0,rt_vertex_fetch_format(VK_FORMAT_R16G16B16_SFLOAT),0};
    fetch.attributes[2]=(RtVertexAttribute){address+24,4,0,0,rt_vertex_fetch_format(VK_FORMAT_R16G16_SFLOAT),0};
    fetch.attributes[4]=(RtVertexAttribute){address+28,2,0,0,rt_vertex_fetch_format(VK_FORMAT_R8G8_UINT),0};
    fetch.attributes[6]=(RtVertexAttribute){address+40,4,0,0,rt_vertex_fetch_format(VK_FORMAT_R8G8B8A8_SNORM),0};
    fetch.attributes[7]=(RtVertexAttribute){address+44,4,0,0,rt_vertex_fetch_format(VK_FORMAT_A2B10G10R10_UNORM_PACK32),0};
    fetch.attributes[8]=(RtVertexAttribute){address+48,4,0,0,rt_vertex_fetch_format(VK_FORMAT_B10G11R11_UFLOAT_PACK32),0};
    if (!buffer(buffers+4,sizeof fetch,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,&fetch)) { bad++;goto done; }
    for (unsigned i=0;i<2;i++) if (vmaMapMemory(R.c->vma,buffers[i+1].a,mapped+i)!=VK_SUCCESS) { bad++;goto done; }
    VkCommandBuffer cb=vk_upload_begin();
    vkCmdUpdateBuffer(cb,pool_span.buffer,pool_span.offset,sizeof raw,raw);
    RtVertexFetchParameters parameters={buffers[4].address,buffers[1].address,COUNT,0};
    VkDescriptorBufferInfo in={buffers[1].b,0,COUNT*sizeof(RtVertexInput)},out={buffers[2].b,0,COUNT*sizeof(RtVertexOutput)},
        bones={buffers[3].b,0,sizeof skeleton};
    VkRtMaterialWrite write={0,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=1,.descriptorCount=1,
        .descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,.pBufferInfo=&bones}};
    if (!vk_rt_hybrid_vertex_fetch_record(hybrid,cb,&parameters) || !vk_rt_material_record(pipeline,cb,0,&write,1,&in,&out,COUNT)) bad++;
    vk_upload_end();vk_upload_flush(1);
    for (unsigned i=0;i<2;i++) vmaInvalidateAllocation(R.c->vma,buffers[i+1].a,0,VK_WHOLE_SIZE);
    for (unsigned i=0;i<COUNT;i++) {
        const RtVertexInput *input=(const RtVertexInput*)mapped[0]+i;const RtVertexOutput *output=(const RtVertexOutput*)mapped[1]+i;
        if (i%4==3) { if (!input->draw[3]) bad++;for (unsigned k=0;k<4;k++) if (output->position[k]!=0) bad++;continue; }
        float vertex=(float[]){2,0,1}[i%4],instance=(float)(i/4+2),world[3];memcpy(world,output->attributes[0],12);
        float expected[]={vertex*1.75f+2.5f+instance,18.5f+2*instance,5.25f+3*instance};
        for (unsigned k=0;k<3;k++) if (fabsf(world[k]-expected[k])>0.00001f) bad++;
        if (input->draw[3] || input->indices[2]!=(uint32_t)-3 || input->indices[3]!=2 ||
            (int32_t)output->attributes[1][2]!=(int)vertex-100*(int)instance) bad++;
        float values[4];memcpy(values,input->attributes[6],16);
        if (values[0]!=-1 || fabsf(values[1]+64.0f/127)>1e-6f || values[2]!=0 || values[3]!=1) bad++;
        memcpy(values,input->attributes[7],16);
        if (values[0]!=1 || fabsf(values[1]-512.0f/1023)>1e-6f || values[2]!=0 || fabsf(values[3]-2.0f/3)>1e-6f) bad++;
        memcpy(values,input->attributes[8],16);if (values[0]!=1 || values[1]!=2 || values[2]!=0.5f || values[3]!=1) bad++;
    }
    bad+=rt_probe_native_instance(hybrid,&pool,buffers+1,buffers+2,mapped[1],0);
    bad+=rt_probe_native_instance(hybrid,&pool,buffers+1,buffers+2,mapped[1],1);
    bad+=rt_probe_native_instance(hybrid,&pool,buffers+1,buffers+2,mapped[1],2);
    bad+=rt_probe_hit_vertices(hybrid);
    bad+=rt_probe_object_uniforms();
    bad+=rt_probe_dynamic_object(hybrid,&pool,buffers+1,buffers+2);
    bad+=rt_probe_animated_prop(hybrid,&pool,buffers+1,buffers+2,mapped[1]);
    bad+=rt_probe_auxiliary_prop(hybrid,&pool,buffers+1,buffers+2,mapped[1]);
    bad+=rt_probe_topology(hybrid);
done:
    vk_upload_flush(1);for (unsigned i=0;i<2;i++) if (mapped[i]) vmaUnmapMemory(R.c->vma,buffers[i+1].a);
    if (pool_ready) vk_pool_fini(&pool);free(pool.mem);
    for (unsigned i=0;i<5;i++) free_buffer(buffers+i);vk_rt_material_destroy(pipeline);
    rt_log("native vertex fetch fixture: packed/half/integer formats, indexed skinning, base instance and invalid range: %d mismatches",bad);return bad;
}
