// Included by vk_rt_sun_gpu.c. Runs the production transport on analytic
// materials and geometry, without loading a game or touching a save.
#include "vk_rt_hybrid.h"
#include "rt_material_probe.h"
#include "rt_blend_probe.h"
#include "rt_native_frame_probe.h"
#include "rt_traversal_probe.h"
void vk_exec_draw_shutdown(void);
int probe_rt_hybrid(void) {
    if (!vk_init() || !init()) return 1;
    int bad=rt_probe_native_material()+rt_probe_material_blend()+rt_probe_vertex_varyings()+rt_probe_vertex_compute()+rt_probe_private_preparation()+rt_probe_material_resources()+rt_probe_material_gather();VkRtHybrid *pipeline=NULL;RtProbeImage texture={0},native_output={0};Buffer data[8]={0},native_readback={0},coverage_data={0};
    void *mapped=NULL,*native_pixels=NULL,*native_receivers=NULL;Page *page=calloc(1,sizeof *page);R.pages=page;
    RtHybridVertex vertices[6]={0};
    const float xyz[6][3]={{-1000,-1000,1},{1000,1000,1},{1000,-1000,1},
                         {-1000,-1000,1},{-1000,1000,1},{1000,1000,1}};
    for (unsigned i=0;i<6;i++) {
        memcpy(vertices[i].position,xyz[i],12);vertices[i].position[3]=1;
        vertices[i].normal[2]=-1;vertices[i].tangent[0]=vertices[i].tangent[3]=1;
        for (unsigned j=0;j<4;j++) vertices[i].color[j]=1;
    }
    uint32_t indices[6]={0,1,2,3,4,5};RtHybridMesh mesh={0,0,2,0};
    RtHybridMaterial material={.diffuse={0,0,0,1},.emission={2,0.5f,0.25f,0.5f},
        .textures={RT_NO_TEXTURE,RT_NO_TEXTURE,RT_NO_TEXTURE,RT_NO_TEXTURE},
        .options={RT_MATERIAL_VALID|RT_TWO_SIDED,RT_NO_TEXTURE,0,0},.uv_row0={1,0,0,0},.uv_row1={0,1,0,0}};
    RtHybridLight light={.direction={0,0,-1,0},.radiance={1,1,1,1}};
    RtHybridReceiver receiver[64]={0};RtHybridResult zero[3*64]={0};uint32_t dummy[4]={0};
    for (unsigned i=0;i<64;i++) {
        receiver[i].position[3]=1;receiver[i].normal[2]=receiver[i].view[2]=1;
        receiver[i].diffuse[0]=0.5f;receiver[i].diffuse[1]=0.25f;receiver[i].diffuse[2]=1;
        receiver[i].specular[0]=receiver[i].specular[1]=receiver[i].specular[2]=0.5f;receiver[i].specular[3]=100;
    }
    const void *source[]={vertices,indices,&mesh,&material,&light,dummy,receiver,zero};
    size_t bytes[]={sizeof vertices,sizeof indices,sizeof mesh,sizeof material,sizeof light,sizeof dummy,sizeof receiver,sizeof zero};
    if (!page || !rt_hybrid_geometry_valid(vertices,6,indices,6,&mesh,1,1) || !rt_hybrid_material_valid(&material,1)) { bad=1;goto done; }
    for (unsigned i=0;i<8;i++) if (!buffer(data+i,bytes[i],VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT|
        (i==0?VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR:0),source[i])) { bad=1;goto done; }
    page->geometry=data[0];page->capacity=page->vertices=6;
    VkAccelerationStructureGeometryKHR triangle=triangles(page);triangle.geometry.triangles.vertexStride=sizeof(RtHybridVertex);
    if (!acceleration(0,&triangle,2,&page->store,&page->scratch,&page->blas,&page->scratch_address)) { bad=1;goto done; }
    VkAccelerationStructureDeviceAddressInfoKHR address={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR,.accelerationStructure=page->blas};
    VkAccelerationStructureInstanceKHR instance={.transform={.matrix={{1,0,0,0},{0,1,0,0},{0,0,1,0}}},.mask=255,
        .flags=VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR,.accelerationStructureReference=R.address(R.c->device,&address)};
    if (!buffer(&R.top.instances,sizeof instance,VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR,&instance)) { bad=1;goto done; }
    VkAccelerationStructureGeometryKHR inst=instances(&R.top);
    if (!acceleration(1,&inst,1,&R.top.store,&R.top.scratch,&R.top.as,&R.top.scratch_address) ||
        !rt_probe_image(&texture,VK_FORMAT_R8G8B8A8_UNORM,0) || !(pipeline=vk_rt_hybrid_create(R.c,1)) ||
        vmaMapMemory(R.c->vma,data[7].a,&mapped)!=VK_SUCCESS) { bad=1;goto done; }
    VkCommandBuffer cb=vk_upload_begin();
    VkAccelerationStructureBuildRangeInfoKHR ranges[2]={{.primitiveCount=2},{.primitiveCount=1}};
    const VkAccelerationStructureBuildRangeInfoKHR *range=ranges;
    VkAccelerationStructureBuildGeometryInfoKHR build=build_info(0,&triangle,page->blas,page->scratch_address);
    R.build(cb,1,&build,&range);rt_probe_barrier(cb);
    range=ranges+1;build=build_info(1,&inst,R.top.as,R.top.scratch_address);R.build(cb,1,&build,&range);rt_probe_barrier(cb);
    VkImageMemoryBarrier2 transition={.sType=VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,.dstAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT,
        .oldLayout=VK_IMAGE_LAYOUT_UNDEFINED,.newLayout=VK_IMAGE_LAYOUT_GENERAL,.srcQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,
        .dstQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,.image=texture.image,.subresourceRange={VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,1}};
    VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.imageMemoryBarrierCount=1,.pImageMemoryBarriers=&transition};
    vkCmdPipelineBarrier2(cb,&dependency);
    VkClearColorValue color={.float32={64/255.0f,128/255.0f,192/255.0f,128/255.0f}};
    vkCmdClearColorImage(cb,texture.image,VK_IMAGE_LAYOUT_GENERAL,&color,1,&transition.subresourceRange);rt_probe_barrier(cb);
    VkDescriptorImageInfo image={R.sampler,texture.view,VK_IMAGE_LAYOUT_GENERAL};
    VkRtHybridBindings bindings={.scene=R.top.as,.textures=&image,.texture_count=1,.receiver_count=64};
    for (unsigned i=0;i<8;i++) bindings.buffers[i]=(VkDescriptorBufferInfo){data[i].b,0,bytes[i]};
    RtHybridSettings settings={.samples={64,64,0,1|2|8|16},.rays={10000,0.04f,0,0},.environment={0.25f,0.5f,1,0},
        .occlusion={1,64,0,0},.coverage={100,1,0,0}};
    for (unsigned run=0;run<3;run++) {
        material.options[0]=RT_MATERIAL_VALID|RT_TWO_SIDED|(run==1?RT_ALPHA_TEST:0);
        material.diffuse[3]=run==1?0:1;material.textures[2]=run==2?0:RT_NO_TEXTURE;
        rt_probe_barrier(cb);vkCmdUpdateBuffer(cb,data[3].b,0,sizeof material,&material);rt_probe_barrier(cb);
        bindings.buffers[7].offset=run*64*sizeof(RtHybridResult);bindings.buffers[7].range=64*sizeof(RtHybridResult);
        if (!vk_rt_hybrid_record(pipeline,cb,0,&bindings,&settings)) bad++;
    }
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,data[7].a,0,VK_WHOLE_SIZE);
    bad+=rt_probe_ray_material_queue(pipeline,R.top.as,data[0].address,vertices,0);
    bad+=rt_probe_ray_material_queue(pipeline,R.top.as,data[0].address,vertices,1);
    bad+=rt_probe_native_bounce(pipeline,R.top.as,&image);
    bad+=rt_probe_layered_materials(pipeline,R.top.as,&image);
    bad+=rt_probe_vertex_fetch(pipeline);
    bad+=rt_probe_preparation_replay(pipeline);
    bad+=rt_probe_native_frame(R.top.as,data[0].address,vertices,0);
    bad+=rt_probe_native_frame(R.top.as,data[0].address,vertices,1);
    bad+=rt_probe_native_frame(R.top.as,data[0].address,vertices,2);
    bad+=rt_probe_native_frame(R.top.as,data[0].address,vertices,3);
    bad+=rt_probe_native_frame(R.top.as,data[0].address,vertices,4);
    for (int mode=5;mode<=20;mode++) bad+=rt_probe_native_frame(R.top.as,data[0].address,vertices,mode);
    bad+=rt_probe_material_traversal(page->blas,data[0].address,vertices,0);
    bad+=rt_probe_material_traversal(page->blas,data[0].address,vertices,1);
    double specular=0;
    for (unsigned i=0;i<64;i++) specular+=pow((i+0.5)/64.0,1.0/101.0)*102.0/101.0/64.0;
    for (unsigned run=0;run<3;run++) for (unsigned i=0;i<64;i++) {
        const RtHybridResult *r=(const RtHybridResult*)mapped+run*64+i;
        float radiance[3]={2,0.5f,0.25f};
        if (run==1) memcpy(radiance,settings.environment,12);
        if (run==2) for (unsigned k=0;k<3;k++) radiance[k]*=(64.0f*(k+1))/255;
        for (unsigned k=0;k<3;k++) {
            float reflection=(float)(radiance[k]*0.5*specular),bounce=radiance[k]*receiver[i].diffuse[k];
            if (!isfinite(r->reflection[k]) || fabsf(r->reflection[k]-reflection)>0.0001f ||
                !isfinite(r->diffuse_bounce[k]) || fabsf(r->diffuse_bounce[k]-bounce)>0.0001f) bad++;
        }
        float visibility=run==1?1:0;
        if (r->reflection[3]!=1 || r->diffuse_bounce[3]!=1 || r->visibility[0]!=visibility ||
            r->visibility[1]!=visibility || r->visibility[2]!=1 || r->visibility[3]!=1) bad++;
    }
    // Native reconstruction and replacement composition use the same production
    // pipelines, with a synthetic G-buffer and independently computed CPU terms.
    float empty_pixels[64][4]={0};
    if (!rt_probe_image(&native_output,VK_FORMAT_R32G32B32A32_SFLOAT,1) ||
        !buffer(&native_readback,sizeof empty_pixels,VK_BUFFER_USAGE_TRANSFER_DST_BIT,empty_pixels) ||
        vmaMapMemory(R.c->vma,native_readback.a,&native_pixels)!=VK_SUCCESS ||
        vmaMapMemory(R.c->vma,data[6].a,&native_receivers)!=VK_SUCCESS) { bad++;goto done; }
    RtHybridResult replacement[64];
    for (unsigned i=0;i<64;i++) replacement[i]=(RtHybridResult){.reflection={0.2f,0.4f,0.6f,1},
        .diffuse_bounce={0.3f,0.2f,0.1f,1},.emissive={0.02f,0.03f,0.04f,1}};
    RtNativeCoverage native_coverage={0};
    if (!buffer(&coverage_data,sizeof native_coverage,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT,&native_coverage)) { bad++;goto done; }
    for (unsigned variant=0;variant<6;variant++) {
    unsigned kind=variant%4;int half_vector=variant>=4;
    native_coverage=(RtNativeCoverage){.flags=(kind>=2?8:0)|(variant&1?4:0)|(half_vector?16:0),.ambient={0.65f,0.4f,0.1f,0}};
    cb=vk_upload_begin();
    transition.image=native_output.image;if (!variant) vkCmdPipelineBarrier2(cb,&dependency);
    vkCmdUpdateBuffer(cb,coverage_data.b,0,sizeof native_coverage,&native_coverage);
    vkCmdUpdateBuffer(cb,data[7].b,0,sizeof replacement,replacement);rt_probe_barrier(cb);
    VkRtHybridNativeBindings native={.coverage={coverage_data.b,0,sizeof native_coverage},.receivers={data[6].b,0,sizeof receiver},.results={data[7].b,0,sizeof replacement}};
    for (unsigned i=0;i<9;i++) native.images[i]=image;
    native.images[9]=(VkDescriptorImageInfo){VK_NULL_HANDLE,native_output.view,VK_IMAGE_LAYOUT_GENERAL};
    RtHybridNativeParameters parameters={.world={{1,0,0,0},{0,1,0,0},{0,0,1,0}},.projection={0.75f,0.5f,0.25f,0},
        .material={2.2f,0.05f,0.1f,0.35f},.fog={100,0.001f,2,0.4f},.tile={0,64,64,1}};
    if (!vk_rt_hybrid_native_record(pipeline,cb,0,&native,&parameters,0) ||
        !vk_rt_hybrid_native_record(pipeline,cb,0,&native,&parameters,1)) bad++;
    rt_probe_barrier(cb);
    VkBufferImageCopy copy={.imageSubresource={VK_IMAGE_ASPECT_COLOR_BIT,0,0,1},.imageExtent={64,1,1}};
    vkCmdCopyImageToBuffer(cb,native_output.image,VK_IMAGE_LAYOUT_GENERAL,native_readback.b,1,&copy);rt_probe_barrier(cb);
    vk_upload_end();vk_upload_flush(1);
    vmaInvalidateAllocation(R.c->vma,data[6].a,0,VK_WHOLE_SIZE);
    vmaInvalidateAllocation(R.c->vma,native_readback.a,0,VK_WHOLE_SIZE);
    double rgb[3]={64.0/255,128.0/255,192.0/255},alpha=128.0/255;
    double distance=rgb[0]*0.12451171875+rgb[1]*31.875+rgb[2]*8160;
    double shadow=kind>=2?fmin(1,rgb[1]+0.5)*rgb[2]:rgb[0];
    double weight=(1-alpha)*(kind>=2?1:(rgb[0]+rgb[0]*0.35*(1-rgb[0])));
    if (variant&1) weight*=fmax(fmin(1-rgb[1]*0.65*(1+fmax(0,fmin(1,(shadow-0.5)*2))*(0.4-1)),1),0.1);
    double linear[3],lift=0;
    for (unsigned k=0;k<3;k++) { linear[k]=pow(rgb[k],2.2);lift+=10*linear[k]; }
    lift=kind>=2?0:fmin(1,lift)*0.05;
    for (unsigned i=0;i<64;i++) {
        const RtHybridReceiver *r=(const RtHybridReceiver*)native_receivers+i;
        const float *actual=(const float*)native_pixels+4*i;
        double x=(((i+0.5-0.25)/64)*2-1)*0.75*distance;
        if (fabs(r->position[0]-x)>0.002 || fabs(r->position[2]+distance)>0.002 || r->position[3]!=1) bad++;
        for (unsigned k=0;k<3;k++) {
            double spec=linear[k]+lift;
            double old=2*rgb[k]*linear[k]*weight+spec*((kind>=2?0:5*alpha*rgb[k])+2*alpha*weight);
            double added=replacement[i].reflection[k]+replacement[i].diffuse_bounce[k]+replacement[i].emissive[k];
            double expected=rgb[k]+(added-old)*0.6;
            if (!isfinite(actual[k]) || fabs(actual[k]-expected)>0.0001 ||
                fabs(r->diffuse[k]-linear[k]*(1-alpha))>0.0001 || fabs(r->specular[k]-spec*(kind>=2?1-alpha:alpha))>0.0001) bad++;
        }
        if (fabs(actual[3]-alpha)>0.0001 || r->normal[3]!=(float)half_vector ||
            fabs(r->specular[3]-(half_vector?exp2(alpha*12):alpha*100))>0.0001) bad++;
    }
    }
done:
    vk_upload_flush(1);
    if (native_receivers) vmaUnmapMemory(R.c->vma,data[6].a);
    if (native_pixels) vmaUnmapMemory(R.c->vma,native_readback.a);
    free_buffer(&native_readback);free_buffer(&coverage_data);
    if (native_output.view) vkDestroyImageView(R.c->device,native_output.view,NULL);
    if (native_output.image) vmaDestroyImage(R.c->vma,native_output.image,native_output.allocation);
    if (mapped) vmaUnmapMemory(R.c->vma,data[7].a);
    vk_rt_hybrid_destroy(pipeline);
    for (unsigned i=0;i<8;i++) if (i!=0 || !page || !page->geometry.b) free_buffer(data+i);
    if (texture.view) vkDestroyImageView(R.c->device,texture.view,NULL);
    if (texture.image) vmaDestroyImage(R.c->vma,texture.image,texture.allocation);
    vk_rt_sun_shutdown();
    // The fixture records on the upload queue. Retire draw resources queued at
    // fence zero before releasing the renderer's pools and stand-in textures.
    vk_sync_submit(NULL,0);vk_sync_finish();vk_sync_shutdown();
    vk_exec_draw_shutdown();vk_mem_shutdown();vk_shutdown();
    long errors=vk_validation_errors_total();
    printf("probe-rt-hybrid: %s; opaque, alpha-cutout, textured emission; 192 ray receivers, 64 native reconstruction/composition pixels; %d mismatches, %ld validation errors\n",bad||errors?"FAILED":"passed",bad,errors);
    return bad||errors?1:0;
}
