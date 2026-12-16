// Included by the offline material fixture. Exercises native blend encodings
// through the same original-fragment adaptation used at ray hits.
#include "rt_material_layers.h"
static int rt_probe_layered_materials(VkRtHybrid *hybrid,VkAccelerationStructureKHR scene,const VkDescriptorImageInfo *environment) {
    enum { COUNT=3,CAPACITY=3,N=8 };Buffer data[N]={0};void *mapped=NULL;int bad=0;
    RtHybridReceiver receivers[COUNT]={0};RtNativeRay rays[COUNT]={0};RtNativeRayResult hits[COUNT]={0};
    RtMaterialOutput materials[COUNT*4]={0};RtHybridResult results[COUNT]={0};RtMaterialGeometry geometry[2]={0};
    struct { RtMaterialLayerHeader header;RtMaterialLayer layer[CAPACITY]; } layers[COUNT]={0};
    struct { uint64_t layers;uint32_t capacity,pad;uint64_t geometry,count; } header={.capacity=CAPACITY,.count=2};
    float constant[4]={0};blend_st native={.src_rgb=5,.dst_rgb=6,.src_a=2,.dst_a=6,.eq_rgb=1,.eq_a=1};
    RtMaterialBlend blend=rt_material_blend_capture(native,(color_st){.blend_en=1},(chmask_st){.mask=15},0,constant);
    for (unsigned i=0;i<2;i++) { geometry[i].blend_factors=blend.factors;geometry[i].blend_control=blend.control; }
    for (unsigned i=0;i<COUNT;i++) {
        receivers[i]=(RtHybridReceiver){.position={0,0,0,1},.normal={0,0,1,0},.view={0,0,1,0},.diffuse={1,1,1,0}};
        rays[i].direction[2]=1;
        layers[i].header.count=2;
        float near_distance=1,far_distance=2;
        memcpy(&layers[i].layer[0].identity[0],&near_distance,4);
        memcpy(&layers[i].layer[1].identity[0],&far_distance,4);
        layers[i].layer[0].colour[0]=1;layers[i].layer[0].colour[3]=.5f;
        layers[i].layer[1].identity[1]=1;layers[i].layer[1].colour[2]=1;layers[i].layer[1].colour[3]=.25f;
        if (i==1) { RtMaterialLayer swap=layers[i].layer[0];layers[i].layer[0]=layers[i].layer[1];layers[i].layer[1]=swap; }
        if (i==2) layers[i].header.overflow=1;
    }
    const void *sources[]={receivers,rays,hits,materials,results,geometry,layers,&header};
    size_t sizes[]={sizeof receivers,sizeof rays,sizeof hits,sizeof materials,sizeof results,sizeof geometry,sizeof layers,sizeof header};
    for (unsigned i=0;i<N;i++) if (!buffer(data+i,sizes[i],VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT,sources[i])) { bad++;goto done; }
    header.layers=data[6].address;header.geometry=data[5].address;
    if (vmaMapMemory(R.c->vma,data[4].a,&mapped)!=VK_SUCCESS) { bad++;goto done; }
    RtNativeBounceParameters p={.receivers=data[0].address,.rays=data[1].address,.hits=data[2].address,.materials=data[3].address,
        .results=data[4].address,.lights=data[7].address+32,.count=COUNT,.samples=2,.effect=2,
        .world={{1,0,0,0},{0,1,0,0},{0,0,1,0}},.material={2,0,0,8}};
    VkCommandBuffer cb=vk_upload_begin();vkCmdUpdateBuffer(cb,data[7].b,0,sizeof header,&header);
    if (!vk_rt_hybrid_bounce_record(hybrid,cb,0,scene,environment,&p)) bad++;
    p.effect=1;p.samples=1;
    if (!vk_rt_hybrid_bounce_record(hybrid,cb,0,scene,environment,&p)) bad++;
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,data[4].a,0,VK_WHOLE_SIZE);
    memcpy(results,mapped,sizeof results);
    for (unsigned i=0;i<2;i++) for (unsigned k=0;k<3;k++) {
        float sky=(float[]){64/255.f,128/255.f,192/255.f}[k];
        float expected=(k==0?.5f:0)+(k==2?.125f:0)+sky*.375f;
        if (fabsf(results[i].diffuse_bounce[k]-expected)>1e-5f || results[i].diffuse_bounce[3]!=1) bad++;
    }
    if (results[2].diffuse_bounce[3]!=0) bad++;
    // The area-light estimator must transmit through intervening native
    // layers, ignore layers beyond its sampled point, and reject overflow.
    for (unsigned i=0;i<COUNT;i++) {
        memset(results+i,0,sizeof *results);results[i].diffuse_bounce[3]=1;
        rays[i].identity[1]=0;rays[i].identity[2]=0;
        float weight=2;memcpy(&rays[i].identity[3],&weight,4);rays[i].dx_origin[3]=2;
        hits[i].state[0]=1;hits[i].state[2]=i;hits[i].position[3]=2;
        materials[i*4].flags[0]=1;
        float albedo[]={.5f,.75f,1,.25f};memcpy(materials[i*4].target[3],albedo,16);
    }
    // First ray: both layers in front; second: one behind the emitter.
    float distance=1.5f;memcpy(&layers[0].layer[1].identity[0],&distance,4);
    distance=3;memcpy(&layers[1].layer[0].identity[0],&distance,4);
    RtNativeEmissionParameters ep={.receivers=data[0].address,.rays=data[1].address,.hits=data[2].address,
        .materials=data[3].address,.results=data[4].address,.count=COUNT,.samples=2,.stage=1,
        .layers=data[6].address,.geometry=data[5].address,.layer_capacity=CAPACITY,.geometry_count=2};
    float gamma=1;memcpy(&ep.gamma_bits,&gamma,4);
    cb=vk_upload_begin();
    for (unsigned i=1;i<=4;i++) vkCmdUpdateBuffer(cb,data[i].b,0,sizes[i],sources[i]);
    vkCmdUpdateBuffer(cb,data[6].b,0,sizeof layers,layers);
    if (!vk_rt_hybrid_emission_record(hybrid,cb,&ep)) bad++;
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,data[4].a,0,VK_WHOLE_SIZE);
    memcpy(results,mapped,sizeof results);
    for (unsigned i=0;i<2;i++) for (unsigned k=0;k<3;k++) {
        float expected=(float[]){.5f,.75f,1}[k]*.25f*(i?.5f:.375f);
        if (fabsf(results[i].diffuse_bounce[k]-expected)>1e-6f || results[i].diffuse_bounce[3]!=1) bad++;
    }
    if (results[2].diffuse_bounce[3]!=0) bad++;
    // A different instance of the same triangle must not count as the target.
    memset(results,0,sizeof results);hits[0].position[3]=1;
    cb=vk_upload_begin();vkCmdUpdateBuffer(cb,data[2].b,0,sizeof hits,hits);
    vkCmdUpdateBuffer(cb,data[4].b,0,sizeof results,results);
    if (!vk_rt_hybrid_emission_record(hybrid,cb,&ep)) bad++;
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,data[4].a,0,VK_WHOLE_SIZE);
    if (((RtHybridResult*)mapped)[0].diffuse_bounce[0]!=0) bad++;
    // Intrinsic forward emission is selected by exact instance and range,
    // includes native source-alpha scaling, and is blocked by nearer geometry.
    native.dst_rgb=2;blend=rt_material_blend_capture(native,(color_st){.blend_en=1},(chmask_st){.mask=15},0,constant);
    geometry[1].flags=33;geometry[1].blend_factors=blend.factors;geometry[1].blend_control=blend.control;
    for (unsigned i=0;i<COUNT;i++) {
        memset(hits+i,0,sizeof *hits);memset(results+i,0,sizeof *results);memset(layers+i,0,sizeof *layers);
        results[i].diffuse_bounce[3]=1;rays[i].identity[1]=1;
        uint32_t forward=2,instance=7;memcpy(&rays[i].dy_direction[3],&forward,4);memcpy(&rays[i].dy_origin[3],&instance,4);
        layers[i].header.count=2;
        distance=1;memcpy(&layers[i].layer[0].identity[0],&distance,4);layers[i].layer[0].colour[3]=.5f;
        distance=2;memcpy(&layers[i].layer[1].identity[0],&distance,4);
        layers[i].layer[1].identity[1]=1;layers[i].layer[1].identity[2]=i==1?8:7;
        layers[i].layer[1].colour[0]=4;layers[i].layer[1].colour[1]=2;layers[i].layer[1].colour[2]=1;layers[i].layer[1].colour[3]=.25f;
        if (i==2) { hits[i].state[0]=1;hits[i].position[3]=1; }
    }
    cb=vk_upload_begin();
    for (unsigned i=1;i<7;i++) vkCmdUpdateBuffer(cb,data[i].b,0,sizes[i],sources[i]);
    if (!vk_rt_hybrid_emission_record(hybrid,cb,&ep)) bad++;
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,data[4].a,0,VK_WHOLE_SIZE);
    memcpy(results,mapped,sizeof results);
    for (unsigned i=0;i<COUNT;i++) for (unsigned k=0;k<3;k++) {
        float expected=i==0?(float[]){.5f,.25f,.125f}[k]:0;
        if (fabsf(results[i].diffuse_bounce[k]-expected)>1e-6f) bad++;
    }
done:
    vk_upload_flush(1);if (mapped) vmaUnmapMemory(R.c->vma,data[4].a);
    for (unsigned i=0;i<N;i++) free_buffer(data+i);
    rt_log("native transparent layers: blend, area transmission, intrinsic forward emission, exact instance/range, blockers and overflow: %d mismatches",bad);return bad;
}
static int rt_probe_material_blend(void) {
    enum { FACTORS=19,COUNT=FACTORS*6 };
    const unsigned factors[FACTORS]={1,2,3,4,5,6,7,8,9,10,11,16,17,18,19,97,98,99,100};
    const float s[4]={2,.4f,.7f,.25f},d[4]={.3f,3,.1f,.6f},second[4]={.2f,.5f,.8f,.4f},constant[4]={.8f,.3f,.6f,.7f};
    float expected[COUNT][4];
    RtMaterialInput *input=calloc(COUNT*4,sizeof *input);RtMaterialOutput *output=calloc(COUNT*4,sizeof *output);
    Buffer buffers[2]={0};void *mapped=NULL;uint32_t reason=0;int bad=0;
    VkRtMaterial *p=vk_rt_material_create(R.c,rt_blend_probe_spv,sizeof rt_blend_probe_spv/4,NULL,0,&reason);
    if (!input || !output || !p) { bad++;goto done; }
    for (unsigned i=0;i<COUNT;i++) {
        unsigned which=i%FACTORS,equation=i/FACTORS;
        blend_st state={.src_rgb=factors[which],.dst_rgb=2,.src_a=factors[which],.dst_a=2,
            .eq_rgb=equation,.eq_a=equation};
        RtMaterialBlend blend=rt_material_blend_capture(state,(color_st){.blend_en=equation?1:0},
            (chmask_st){.mask=(i&1)?7:15},0,constant);
        for (unsigned k=0;k<4;k++) {
            // Values of the original enum's factors for this known input.
            float table[FACTORS]={0,1,s[k],1-s[k],s[3],1-s[3],d[3],1-d[3],d[k],1-d[k],
                k==3?1:.25f,second[k],1-second[k],second[3],1-second[3],constant[k],1-constant[k],constant[3],1-constant[3]};
            float product=s[k]*table[which],v=s[k];
            if (equation==1) v=product+d[k];
            if (equation==2) v=product-d[k];
            if (equation==3) v=d[k]-product;
            if (equation==4) v=fminf(s[k],d[k]);
            if (equation==5) v=fmaxf(s[k],d[k]);
            expected[i][k]=k==3 && (i&1)?d[k]:v;
        }
        for (unsigned lane=0;lane<4;lane++) {
            RtMaterialInput *v=input+i*4+lane;
            memcpy(v->varying[0],s,16);memcpy(v->varying[1],d,16);
            memcpy(v->varying[2],second,16);memcpy(v->varying[3],constant,16);
            v->varying[4][0]=blend.factors;v->varying[4][1]=blend.control;
            v->flags[0]=v->flags[1]=1;v->flags[3]=lane!=0;
        }
    }
    if (!buffer(buffers,COUNT*4*sizeof *input,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,input) ||
        !buffer(buffers+1,COUNT*4*sizeof *output,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,output) ||
        vmaMapMemory(R.c->vma,buffers[1].a,&mapped)!=VK_SUCCESS) { bad++;goto done; }
    VkDescriptorBufferInfo in={buffers[0].b,0,COUNT*4*sizeof *input},out={buffers[1].b,0,COUNT*4*sizeof *output};
    VkCommandBuffer cb=vk_upload_begin();
    if (!vk_rt_material_record(p,cb,0,NULL,0,&in,&out,COUNT)) bad++;
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,buffers[1].a,0,VK_WHOLE_SIZE);
    memcpy(output,mapped,COUNT*4*sizeof *output);
    for (unsigned i=0;i<COUNT;i++) for (unsigned k=0;k<4;k++) {
        float actual;memcpy(&actual,&output[i*4].target[0][k],4);
        if (!isfinite(actual) || fabsf(actual-expected[i][k])>1e-6f) bad++;
    }
done:
    vk_upload_flush(1);if (mapped) vmaUnmapMemory(R.c->vma,buffers[1].a);
    free_buffer(buffers);free_buffer(buffers+1);vk_rt_material_destroy(p);free(input);free(output);
    rt_log("native material blend fixture: 19 factors, five equations, disabled blending, HDR and alpha masks: %d mismatches",bad);return bad;
}
