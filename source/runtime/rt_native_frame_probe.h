// Complete production native-material orchestration over an analytic scene.
// The tiny tile capacity exercises buffer reuse and GPU barriers across tiles.
#include "vk_rt_native.h"
#include "rt_native_lighting.h"
#include "rt_material_fog.h"
static uint32_t rt_probe_hash(uint32_t x) { x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;return x^(x>>16); }
static float rt_probe_reflection_cosine(unsigned pixel,unsigned sample) {
    uint32_t seed=rt_probe_hash(pixel)^rt_probe_hash(sample+1);
    float u=((float)rt_probe_hash(seed)+0.5f)/4294967296.0f;
    float v=((float)rt_probe_hash(seed^0x3c6ef372u)+0.5f)/4294967296.0f;
    float cosine=powf(u,1.0f/101),sine=sqrtf(fmaxf(0,1-cosine*cosine));
    float x=(((pixel+0.5f)/64)*2-1)*0.5f;
    float az=1/sqrtf(x*x+1),ax=x*az;
    // axis=(x,0,1)/length, tangent from the same stable reference basis.
    float tz=fabsf(az)<0.999f?0:-ax;
    float bz=fabsf(az)<0.999f?fabsf(ax):0;
    return fmaxf(0,az*cosine+(tz*cosf(6.28318530718f*v)+bz*sinf(6.28318530718f*v))*sine);
}
static float rt_probe_diffuse_visibility(unsigned pixel,unsigned sample) {
    uint32_t seed=rt_probe_hash(pixel)^rt_probe_hash(sample+1);
    double u=((float)rt_probe_hash(seed)+0.5f)/4294967296.0f;
    double v=((float)rt_probe_hash(seed^0x3c6ef372u)+0.5f)/4294967296.0f;
    double cosine=sqrt(u),sine=sqrt(1-u),distance=1.96/cosine;
    double x=(((pixel+0.5)/64)*2-1)*0.5+cos(6.28318530718*v)*sine*distance;
    double y=sin(6.28318530718*v)*sine*distance;
    // A finite two-triangle emitter is not an infinite plane. In particular,
    // the deterministic sequence contains near-tangent rays at seed zero.
    return fabs(x)<=1000 && fabs(y)<=1000?1:0;
}
static double rt_probe_emitter_weight(unsigned pixel,unsigned sample,const RtHybridVertex *vertices) {
    uint32_t state=rt_probe_hash(pixel)^rt_probe_hash(sample+0x59f111f1u);
    state=rt_probe_hash(state+0x9e3779b9u);unsigned triangle=state%2;
    state=rt_probe_hash(state+0x9e3779b9u);float u=sqrtf(((state>>8)+0.5f)/16777216.0f);
    state=rt_probe_hash(state+0x9e3779b9u);float v=((state>>8)+0.5f)/16777216.0f;
    double delta[3],bary[]={1-u,u*(1-v),u*v};
    for (unsigned k=0;k<3;k++) {
        delta[k]=0;for (unsigned j=0;j<3;j++) delta[k]+=vertices[triangle*3+j].position[k]*bary[j];
    }
    delta[0]-=(((pixel+0.5)/64)*2-1)*0.5;delta[2]+=0.96;
    double distance2=delta[0]*delta[0]+delta[1]*delta[1]+delta[2]*delta[2];
    // Each of two triangles covers half a 2000 x 2000 plane. Convert uniform
    // area samples into projected solid angle at the diffuse receiver.
    return 4000000.0*delta[2]*delta[2]/(3.14159265358979323846*distance2*distance2);
}
static int rt_probe_native_frame(VkAccelerationStructureKHR scene,VkDeviceAddress positions,const RtHybridVertex *vertices,int cutout) {
    enum { COUNT=64, IMAGE_COUNT=12 };RtProbeImage images[IMAGE_COUNT]={0};Buffer captured={0},readback={0},index_buffer={0},reordered_buffer={0},fetch_buffer={0},coverage_buffer={0};
    VkRtMaterial *vertex_pipeline=NULL,*pair_pipeline=NULL;
    void *mapped=NULL;int bad=0;uint32_t reason=0;VkRtNative *renderer=NULL;
    int forward=cutout>=15 && cutout<=20,additive=cutout==16,forward_shadow=cutout==17 || cutout==18,forward_local=cutout==19 || cutout==20;
    const uint32_t *fragment=forward?rt_forward_probe_spv:rt_surface_probe_spv;
    size_t fragment_words=forward?sizeof rt_forward_probe_spv/4:sizeof rt_surface_probe_spv/4;
    VkRtMaterial *pipeline=vk_rt_material_create(R.c,fragment,fragment_words,NULL,0,&reason);
    if (!pipeline) return 1;
    if ((cutout==1 || cutout==2) && !vk_rt_material_prepare_traversal(pipeline,rt_surface_probe_spv,sizeof rt_surface_probe_spv/4,&reason)) {
        vk_rt_material_destroy(pipeline);return 1;
    }
    uint32_t old_limit=R.c->props.limits.maxStorageBufferRange;
    R.c->props.limits.maxStorageBufferRange=7*4*sizeof(RtMaterialInput);
    renderer=vk_rt_native_create(R.c);R.c->props.limits.maxStorageBufferRange=old_limit;
    uint32_t reordered_indices[]={2,0,1,5,3,4};RtHybridVertex reordered[6];
    float clip[6][4];for (unsigned i=0;i<6;i++) {
        unsigned at=cutout==2?reordered_indices[i]:i;memcpy(clip[at],vertices[i].position,16);reordered[at]=vertices[i];
    }
    float zeros[COUNT*2][4]={0};
    if (!renderer || !buffer(&captured,sizeof clip,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,clip) ||
        !buffer(&readback,sizeof zeros,VK_BUFFER_USAGE_TRANSFER_DST_BIT,zeros) ||
        vmaMapMemory(R.c->vma,readback.a,&mapped)!=VK_SUCCESS) { bad++;goto done; }
    for (unsigned i=0;i<IMAGE_COUNT;i++) if (!rt_probe_image(images+i,VK_FORMAT_R32G32B32A32_SFLOAT,1)) { bad++;goto done; }
    VkRtMaterialSnapshot material={.pipeline=pipeline};const VkRtMaterialSnapshot *materials[]={&material};
    RtRayInstance instance={.positions=positions,.vertices=6,.draws=1,.stride=sizeof(RtHybridVertex)};
    RtRayDraw draw={0,6,0,0};
    if (cutout==1 || cutout==2 || cutout==4 || forward) draw.flags=RT_RAY_DRAW_CUTOUT;
    RtHybridLight light[2]={{.direction={0,0,1,0},.radiance={1,1,1,1}},
        {.position={0,0,cutout==14?2:0,4},.radiance={0.3f,0.4f,0.5f,0.2f},.direction={0,0,1,0},.cone={0.25f,1,0.8f,5}}};
    if (cutout==20) light[1].cone[0]=1000000; // valid light whose native attenuation is zero at every hit
    RtMaterialGeometry geometry={.clip=captured.address,.varyings=captured.address,.vertices=6,
        .viewport_scale={1,1,1,0},.reserved=0x101};
    if (forward) {
        float constant[4]={0};
        RtMaterialBlend blend=rt_material_blend_capture((blend_st){.src_rgb=5,.dst_rgb=additive?2:6,.src_a=2,.dst_a=6,.eq_rgb=1,.eq_a=1},
            (color_st){.blend_en=1},(chmask_st){.mask=15},0,constant);
        geometry.flags=1;geometry.blend_factors=blend.factors;geometry.blend_control=blend.control;
    }
    if (cutout==2) {
        if (!buffer(&index_buffer,sizeof reordered_indices,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,reordered_indices) ||
            !buffer(&reordered_buffer,sizeof reordered,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,reordered)) { bad++;goto done; }
        instance.positions=reordered_buffer.address;instance.indices=index_buffer.address;instance.index_count=6;
        instance.flags=RT_RAY_INSTANCE_MODEL;for (unsigned k=0;k<3;k++) instance.model[k][k]=1;
        geometry.indices=index_buffer.address;geometry.index_count=6;
    }
    RtVertexCaptureLayout layout={.stride=16};memset(layout.offset,0xff,sizeof layout.offset);memset(layout.type,0xff,sizeof layout.type);
    if (!rt_material_link(&geometry,&layout,vk_rt_material_interface(pipeline))) { bad++;goto done; }
    VkRtNativeFrame frame={.scene=scene,.instances=&instance,.instance_count=1,.draws=&draw,.draw_count=1,
        .geometry=&geometry,.geometry_count=1,.materials=materials,.material_count=1,
        .lights=light,.light_count=cutout==13 || cutout==14 || cutout==20?2:1,
        .parameters={.world={{1,0,0,0},{0,1,0,0},{0,0,1,0}},.projection={0.5f,0.5f,0,0},
            .material={1,0,1,0},.fog={100,1,1,0},.tile={0,COUNT,COUNT,1}},.reflection_samples=4,.diffuse_samples=4,
        .emission_samples=(cutout>=2 && !forward) || additive?4:0,.lighting_classes=1,.layer_capacity=4};
    if (cutout>=5 && cutout<=12) {
        struct { RtNativeCoverage header;uint8_t stencil[COUNT]; } mask={
            .header={.flags=3,.compare=(uint32_t)cutout-4,.mask=15,.reference=21,.bounds={8,0,56,1}}};
        for (unsigned i=0;i<COUNT;i++) mask.stencil[i]=(uint8_t)(i|0x80);
        if (!buffer(&coverage_buffer,sizeof mask,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,&mask)) { bad++;goto done; }
        frame.native.coverage=(VkDescriptorBufferInfo){coverage_buffer.b,0,sizeof mask};
    }
    VkRtMaterialSnapshot vertex_material={0},pair_material={0};const VkRtMaterialSnapshot *vertex_materials[]={&vertex_material},*pair_materials[]={&pair_material};
    if (cutout>=3) {
        vertex_pipeline=vk_rt_vertex_create(R.c,rt_surface_vertex_probe_spv,sizeof rt_surface_vertex_probe_spv/4,NULL,0,&reason);
        RtVertexFetch fetch={.count=6,.vertices=6,.mask=1};
        fetch.attributes[0]=(RtVertexAttribute){captured.address,sizeof clip,16,0,rt_vertex_fetch_format(VK_FORMAT_R32G32B32A32_SFLOAT),0};
        if (!vertex_pipeline || !buffer(&fetch_buffer,sizeof fetch,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,&fetch) ||
            !rt_material_vertex_link(&geometry,vk_rt_vertex_interface(vertex_pipeline),vk_rt_material_interface(pipeline))) { bad++;goto done; }
        geometry.vertex_source=fetch_buffer.address;geometry.clip=geometry.varyings=0;
        vertex_material.pipeline=vertex_pipeline;frame.vertex_materials=vertex_materials;
    }
    if (cutout==4 || forward) {
        pair_pipeline=vk_rt_material_pair_create(R.c,forward_local?rt_forward_local_probe_spv:forward_shadow?rt_forward_shadow_probe_spv:fragment,
            forward_local?sizeof rt_forward_local_probe_spv/4:forward_shadow?sizeof rt_forward_shadow_probe_spv/4:fragment_words,
            rt_surface_vertex_probe_spv,sizeof rt_surface_vertex_probe_spv/4,NULL,0,&reason);
        if (!pair_pipeline) { bad++;goto done; }
        if (forward_local) {
            vk_rt_material_set_local_interface(pair_pipeline,31,8);
            if (!rt_material_vertex_link(&geometry,vk_rt_vertex_interface(vertex_pipeline),vk_rt_material_interface(pair_pipeline))) { bad++;goto done; }
        }
        if (forward_shadow) {
            vk_rt_material_set_shadow_input(pair_pipeline,32);
            if (!rt_material_vertex_link(&geometry,vk_rt_vertex_interface(vertex_pipeline),vk_rt_material_interface(pair_pipeline))) { bad++;goto done; }
            frame.sun[2]=1;frame.sun_remap[0]=cutout==18?.5f:1;frame.sun_remap[1]=cutout==18?.25f:0;
            frame.sun_samples=3;frame.sun[3]=.004f;
        }
        if (additive) {
            int proven=rt_material_proves_unlit(rt_surface_vertex_probe_spv,sizeof rt_surface_vertex_probe_spv/4,NULL,0,
                fragment,fragment_words,NULL,0);
            if (!proven) { bad++;goto done; }
            vk_rt_material_set_intrinsic_forward(pair_pipeline,proven);
        }
        pair_material.pipeline=pair_pipeline;frame.traversal_materials=pair_materials;
    }
    const float values[IMAGE_COUNT][4]={{1/0.12451171875f,0,0,1},{0,0,0,0},{0,0.25f,1,0},
        {0.2f,0.3f,0.4f,1},{0,0,0,0},{0,0,0,0},{1,1,1,1},{1,1,1,1},{0.1f,0.2f,0.3f,0.7f},{0,0,0,0},
        {0.15f,0.25f,0.35f,0.7f},{0,0,0,0}};
    for (unsigned k=0;k<3;k++) frame.native.bloom_weights[k]=1.0f/6;
    VkCommandBuffer cb=vk_upload_begin();
    for (unsigned i=0;i<IMAGE_COUNT;i++) {
        VkImageMemoryBarrier2 bar={.sType=VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT,
            .dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,.dstAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT,
            .oldLayout=VK_IMAGE_LAYOUT_UNDEFINED,.newLayout=VK_IMAGE_LAYOUT_GENERAL,
            .srcQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,.dstQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,
            .image=images[i].image,.subresourceRange={VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,1}};
        VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.imageMemoryBarrierCount=1,.pImageMemoryBarriers=&bar};
        vkCmdPipelineBarrier2(cb,&dep);VkClearColorValue color;memcpy(color.float32,values[i],16);
        if (cutout>=5 && cutout<=12 && (i==9 || i==11)) memcpy(color.float32,values[i-1],16);
        vkCmdClearColorImage(cb,images[i].image,VK_IMAGE_LAYOUT_GENERAL,&color,1,&bar.subresourceRange);
        VkDescriptorImageInfo info={i==9 || i==11?VK_NULL_HANDLE:R.sampler,images[i].view,VK_IMAGE_LAYOUT_GENERAL};
        if (i<10) frame.native.images[i]=info;else frame.native.bloom[i-10]=info;
    }
    rt_probe_barrier(cb);
    if (!vk_rt_native_record(renderer,cb,0,&frame)) bad++;
    rt_probe_barrier(cb);
    VkBufferImageCopy copy={.imageSubresource={VK_IMAGE_ASPECT_COLOR_BIT,0,0,1},.imageExtent={COUNT,1,1}};
    vkCmdCopyImageToBuffer(cb,images[9].image,VK_IMAGE_LAYOUT_GENERAL,readback.b,1,&copy);rt_probe_barrier(cb);
    copy.bufferOffset=COUNT*4*sizeof(float);
    vkCmdCopyImageToBuffer(cb,images[11].image,VK_IMAGE_LAYOUT_GENERAL,readback.b,1,&copy);rt_probe_barrier(cb);
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,readback.a,0,VK_WHOLE_SIZE);
    for (unsigned i=0;i<COUNT;i++) {
        const float *actual=(const float*)mapped+4*i;float cosine=0,visibility=0;
        if (cutout>=5 && cutout<=12) {
            unsigned a=5,b=i&15;int comparisons[]={0,0,a<b,a==b,a<=b,a>b,a!=b,a>=b,1};
            if (i<8 || i>=56 || !comparisons[cutout-4]) {
                for (unsigned k=0;k<4;k++) {
                    if (fabsf(actual[k]-values[8][k])>0.00001f) bad++;
                    if (fabsf(((const float*)mapped)[4*(COUNT+i)+k]-values[10][k])>0.00001f) bad++;
                }
                continue;
            }
        }
        for (unsigned j=0;j<4;j++) {
            cosine+=rt_probe_reflection_cosine(i,j)/4;
            visibility+=rt_probe_diffuse_visibility(i,j)/4;
        }
        float diffuse=visibility;
        if (forward) { diffuse*=.5f;cosine*=.5f; }
        if (cutout==18) { diffuse*=.75f;cosine*=.75f; }
        if (additive) {
            diffuse=0;
            for (unsigned j=0;j<frame.emission_samples;j++) diffuse+=(float)(0.5*rt_probe_emitter_weight(i,j,vertices)/frame.emission_samples);
        } else if (frame.emission_samples) {
            diffuse=0.75f*visibility;
            for (unsigned j=0;j<frame.emission_samples;j++) diffuse+=(float)(0.25*rt_probe_emitter_weight(i,j,vertices)/frame.emission_samples);
        }
        float direct[4]={0};
        if (cutout==13) {
            float x=(((i+0.5f)/64)*2-1)*0.5f,dist=sqrtf(1+x*x),cosine=1/dist;
            float attenuation=(1-dist*0.25f)*(cosine-0.8f)*5;
            for (unsigned k=0;k<3;k++) direct[k]=cosine*light[1].radiance[k]*attenuation;
            direct[3]=powf(cosine,80)*light[1].radiance[3]*attenuation;
        }
        for (unsigned k=0;k<3;k++) {
            float emission=(float[]){0.25f,0.5f,1}[k];
            float expected=values[8][k]+emission*(values[2][k]*diffuse+values[3][k]*102/101*cosine)+2*(direct[k]*values[2][k]+direct[3]*values[3][k]);
            if (!isfinite(actual[k]) || fabsf(actual[k]-expected)>0.0001f) {
                if (bad<12) rt_log("native frame mismatch: pixel=%u channel=%u actual=%.9g expected=%.9g",i,k,actual[k],expected);
                bad++;
            }
        }
        if (fabsf(actual[3]-0.7f)>0.00001f) bad++;
        const float *bloom=(const float*)mapped+4*(COUNT+i);
        for (unsigned k=0;k<3;k++) if (fabsf(bloom[k]-values[10][k])>0.00001f) bad++;
        float expected_bloom=0.7f+1.75f*diffuse/6+2*(direct[0]+direct[1]+direct[2]+direct[3]*0.9f)/6;
        if (!isfinite(bloom[3]) || fabsf(bloom[3]-expected_bloom)>0.0001f) {
            if (bad<12) rt_log("native bloom mismatch: pixel=%u actual=%.9g expected=%.9g",i,bloom[3],expected_bloom);bad++;
        }
    }
done:
    vk_upload_flush(1);if (mapped) vmaUnmapMemory(R.c->vma,readback.a);
    free_buffer(&captured);free_buffer(&readback);free_buffer(&index_buffer);free_buffer(&reordered_buffer);
    free_buffer(&fetch_buffer);free_buffer(&coverage_buffer);vk_rt_material_destroy(vertex_pipeline);vk_rt_material_destroy(pair_pipeline);
    vk_rt_native_destroy(renderer);vk_rt_material_destroy(pipeline);
    for (unsigned i=0;i<IMAGE_COUNT;i++) {
        if (images[i].view) vkDestroyImageView(R.c->device,images[i].view,NULL);
        if (images[i].image) vmaDestroyImage(R.c->vma,images[i].image,images[i].allocation);
    }
    rt_log("native frame fixture: mode=%d (2=direct emission, 3=native hit vertices, 4=inline VS cutout), tiled rays, visibility, reflections, bounce, HDR and bloom with black albedo: %d mismatches",cutout,bad);
    return bad;
}
