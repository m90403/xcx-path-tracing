// Included by vk_rt_sun_gpu.c: exercise the actual shaders against an analytic
// half-plane. No game assets, shader census or gameplay automation is required.
typedef struct { VkImage image; VmaAllocation allocation; VkImageView view; } RtProbeImage;
static void rt_probe_camera(unsigned pose,float camera[14][4]) {
    memset(camera,0,14*4*sizeof(float));
    float angle=pose==1 ? 0.61f : pose==2 ? -1.2f : 0;
    float c=cosf(angle),s=sinf(angle),ca=cosf(pose==2 ? 0.7f : 0),sa=sinf(pose==2 ? 0.7f : 0);
    float inverse[3][4]={{c,s*sa,s*ca,pose ? -1950.0f : 0},
        {0,ca,-sa,pose==2 ? 60000.0f : pose==1 ? 150.0f : 0},
        {-s,c*sa,c*ca,pose ? 7400.0f : 0}};
    memcpy(camera+11,inverse,sizeof inverse);
    for (unsigned r=0;r<3;r++) {
        for (unsigned k=0;k<3;k++) camera[r][k]=inverse[k][r];
        for (unsigned k=0;k<3;k++) camera[r][3]-=camera[r][k]*inverse[k][3];
    }
}
static void rt_probe_basis(const float camera[14][4],double u[3],double v[3]) {
    double n[3]={camera[11][2],camera[12][2],camera[13][2]};
    if (fabs(n[2])<0.95) { u[0]=-n[1];u[1]=n[0];u[2]=0; }
    else { u[0]=0;u[1]=-n[2];u[2]=n[1]; }
    double length=sqrt(u[0]*u[0]+u[1]*u[1]+u[2]*u[2]);
    for (unsigned k=0;k<3;k++) u[k]/=length;
    v[0]=n[1]*u[2]-n[2]*u[1];v[1]=n[2]*u[0]-n[0]*u[2];v[2]=n[0]*u[1]-n[1]*u[0];
}
static void rt_probe_fixed_camera(unsigned pose,float camera[14][4]) {
    rt_probe_camera(pose,camera);
    camera[11][3]=-1950.0f+(pose?0.125f:0);
    camera[12][3]=60000.0f+(pose==2?0.25f:0);
    camera[13][3]=7400.0f+(pose==1?0.125f:0);
    for (unsigned r=0;r<3;r++) {
        camera[r][3]=0;
        for (unsigned k=0;k<3;k++) camera[r][3]-=camera[r][k]*camera[11+k][3];
    }
}
static int rt_probe_image(RtProbeImage *out,VkFormat format,int storage) {
    VkImageCreateInfo ci={.sType=VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,.imageType=VK_IMAGE_TYPE_2D,
        .format=format,.extent={64,1,1},.mipLevels=1,.arrayLayers=1,.samples=VK_SAMPLE_COUNT_1_BIT,
        .tiling=VK_IMAGE_TILING_OPTIMAL,.usage=VK_IMAGE_USAGE_TRANSFER_DST_BIT|VK_IMAGE_USAGE_TRANSFER_SRC_BIT|
            VK_IMAGE_USAGE_SAMPLED_BIT|(storage?VK_IMAGE_USAGE_STORAGE_BIT:0),.sharingMode=VK_SHARING_MODE_EXCLUSIVE};
    VmaAllocationCreateInfo ai={.usage=VMA_MEMORY_USAGE_AUTO};
    if (vmaCreateImage(R.c->vma,&ci,&ai,&out->image,&out->allocation,NULL)!=VK_SUCCESS) return 0;
    VkImageViewCreateInfo vi={.sType=VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,.image=out->image,
        .viewType=VK_IMAGE_VIEW_TYPE_2D,.format=format,.subresourceRange={VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,1}};
    return vkCreateImageView(R.c->device,&vi,NULL,&out->view)==VK_SUCCESS;
}
static void rt_probe_barrier(VkCommandBuffer cb) {
    VkMemoryBarrier2 m={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT};
    VkDependencyInfo d={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&m};
    vkCmdPipelineBarrier2(cb,&d);
}
int probe_rt_lighting(void) {
    if (!vk_init() || !init() || !R.ao) { printf("probe-rt-lighting: requires rt_sun=1 and rt_ao=1\n"); return 1; }
    int bad=0,checked=0,partial=0;
    RtProbeImage images[4]={0}; Buffer readback={0}; void *pixels=NULL;
    Page *page=calloc(1,sizeof *page); R.pages=page;
    if (!page) { bad=1; goto done; }
    // Two triangles covering x <= 0 at z=0. Receivers sit at z=-1.
    const float vertices[6][4]={{-1000,-1000,0,1},{0,-1000,0,1},{0,1000,0,1},
                              {-1000,-1000,0,1},{0,1000,0,1},{-1000,1000,0,1}};
    page->capacity=page->vertices=6;
    if (!buffer(&page->geometry,sizeof vertices,VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR,vertices)) { bad=1; goto done; }
    VkAccelerationStructureGeometryKHR triangle=triangles(page);
    if (!acceleration(0,&triangle,2,&page->store,&page->scratch,&page->blas,&page->scratch_address)) { bad=1; goto done; }
    VkAccelerationStructureDeviceAddressInfoKHR address={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR,.accelerationStructure=page->blas};
    VkAccelerationStructureInstanceKHR instance={.transform={.matrix={{1,0,0,0},{0,1,0,0},{0,0,1,0}}},
        .mask=255,.flags=VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR,.accelerationStructureReference=R.address(R.c->device,&address)};
    if (!buffer(&R.top.instances,sizeof instance,VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR|VK_BUFFER_USAGE_TRANSFER_DST_BIT,&instance)) { bad=1; goto done; }
    VkAccelerationStructureGeometryKHR inst=instances(&R.top);
    if (!acceleration(1,&inst,1,&R.top.store,&R.top.scratch,&R.top.as,&R.top.scratch_address)) { bad=1; goto done; }
    if (!rt_probe_image(images,VK_FORMAT_R8G8B8A8_UNORM,0) || !rt_probe_image(images+1,VK_FORMAT_R16G16_SFLOAT,0) ||
        !rt_probe_image(images+2,VK_FORMAT_R8G8B8A8_UNORM,1) || !rt_probe_image(images+3,VK_FORMAT_R8G8_UNORM,1)) { bad=1; goto done; }
    // A second set of cases uses a genuinely fixed world object at altitude
    // 60,000 with a moving, rotating camera and no submitted capture geometry.
    // Release the CPU snapshot immediately after command recording to exercise
    // the same command-owned instance upload used by the live renderer.
    uint64_t prop_storage[18]={0};RtPropCache prop_cache={(unsigned char*)prop_storage,sizeof prop_storage};
    RtPropHeader *ph=(void*)prop_storage;ph->group_count=1;ph->groups=80;
    RtPropGroup *pg=(void*)(prop_cache.data+80);pg->prop_count=pg->instance_count=1;pg->props=112;
    RtPropBinding *pb=(void*)(prop_cache.data+112);pb->meshes=128;pb->count=1;
    R.props=calloc(1,sizeof *R.props);if (!R.props) { bad=1;goto done; }
    R.prop_mesh_count=1;R.props[0].address=instance.accelerationStructureReference;
    R.prop_cache=&prop_cache;R.props_ready=1;
    uint8_t zero[36*256]={0};
    if (!buffer(&readback,sizeof zero,VK_BUFFER_USAGE_TRANSFER_DST_BIT,zero) || vmaMapMemory(R.c->vma,readback.a,&pixels)!=VK_SUCCESS) { bad=1; goto done; }
    VkCommandBuffer cb=vk_upload_begin();
    VkAccelerationStructureBuildRangeInfoKHR tr={.primitiveCount=2},ir={.primitiveCount=1};
    const VkAccelerationStructureBuildRangeInfoKHR *range=&tr;
    VkAccelerationStructureBuildGeometryInfoKHR bi=build_info(0,&triangle,page->blas,page->scratch_address);
    R.build(cb,1,&bi,&range);rt_probe_barrier(cb);
    range=&ir;bi=build_info(1,&inst,R.top.as,R.top.scratch_address);
    R.build(cb,1,&bi,&range);rt_probe_barrier(cb);
    VkImageSubresourceRange sub={VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,1};
    for (int i=0;i<4;i++) {
        VkImageMemoryBarrier2 transition={.sType=VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
            .srcStageMask=VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,
            .dstAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT,.oldLayout=VK_IMAGE_LAYOUT_UNDEFINED,.newLayout=VK_IMAGE_LAYOUT_GENERAL,
            .srcQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,.dstQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,.image=images[i].image,.subresourceRange=sub};
        VkDependencyInfo d={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.imageMemoryBarrierCount=1,.pImageMemoryBarriers=&transition};
        vkCmdPipelineBarrier2(cb,&d);
        VkClearColorValue color={.float32={i==0?1.0f:0,0,0,0}};
        vkCmdClearColorImage(cb,images[i].image,VK_IMAGE_LAYOUT_GENERAL,&color,1,&sub);
    }
    rt_probe_barrier(cb);
    for (int run=0;run<36;run++) {
        int test=run%6;
        if (!test) {
            unsigned pose=(unsigned)(run%18)/6;
            if (run<18) rt_probe_camera(pose,R.camera);else rt_probe_fixed_camera(pose,R.camera);
            if (!rt_world_camera_valid(R.camera)) bad++;
            RtSceneSnapshot *snapshot=NULL;
            if (run>=18) {
                const float world[16]={1,0,0,0,0,1,0,0,0,0,1,0,-1950,60000,7400,1};
                unsigned char record[108]={0},switches[2]={0};memcpy(record,world,sizeof world);
                if (!rt_scene_publish(1,1,0,0,0,1,record,switches)) { bad++;break; }
                snapshot=rt_scene_acquire();rt_scene_replay_set(snapshot);
                page->vertices=0;
                if (!snapshot || !count_prop_instances(snapshot) || R.prop_instances!=1) { bad++;rt_scene_replay_set(NULL);rt_scene_release(snapshot);break; }
            }
            update_world_instances(cb);rt_probe_barrier(cb);
            rt_scene_replay_set(NULL);rt_scene_release(snapshot);rt_scene_clear();
            range=&ir;bi=build_info(1,&inst,R.top.as,R.top.scratch_address);
            R.build(cb,1,&bi,&range);rt_probe_barrier(cb);
            VkClearColorValue depth={.float32={1,0,0,0}};
            vkCmdClearColorImage(cb,images[0].image,VK_IMAGE_LAYOUT_GENERAL,&depth,1,&sub);
            rt_probe_barrier(cb);
        }
        int ao=test==2 || test==4, fallback=test==3 || test==4;
        unsigned target=ao?3:2;
        VkClearColorValue color={.float32={0.6f,0.4f,0.2f,0.8f}};
        vkCmdClearColorImage(cb,images[target].image,VK_IMAGE_LAYOUT_GENERAL,&color,1,&sub);
        if (test==5) { VkClearColorValue sky={0};vkCmdClearColorImage(cb,images[0].image,VK_IMAGE_LAYOUT_GENERAL,&sky,1,&sub); }
        rt_probe_barrier(cb);
        VkWriteDescriptorSetAccelerationStructureKHR as={.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR,
            .accelerationStructureCount=1,.pAccelerationStructures=&R.top.as};
        VkDescriptorImageInfo info[3]={{R.sampler,images[0].view,VK_IMAGE_LAYOUT_GENERAL},
            {R.sampler,images[ao?1:2].view,VK_IMAGE_LAYOUT_GENERAL},{VK_NULL_HANDLE,images[3].view,VK_IMAGE_LAYOUT_GENERAL}};
        VkWriteDescriptorSet writes[4]={{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.pNext=&as,
            .dstBinding=0,.descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR}};
        for (unsigned i=1;i<(ao?4u:3u);i++) writes[i]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
            .dstBinding=i,.descriptorCount=1,.descriptorType=i==(ao?3u:2u)?VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,.pImageInfo=info+i-1};
        float sun[32]={1,1,0,0,-1,0,0,0,R.camera[11][2],R.camera[12][2],R.camera[13][2],0.04f,1,0,(float)fallback,100,0.2f,test==0?1:64};
        if (run>=18) { sun[8]=sun[9]=0;sun[10]=1; }
        float ambient[28]={1,1,0,0,-1,0,0,0,3,0.04f,1,64,(float)fallback};
        rt_world_transform((float (*)[4])(sun+20),R.camera);
        rt_world_transform((float (*)[4])(ambient+16),R.camera);
        VkPipelineLayout layout=ao?R.ao_layout:R.trace_layout;
        R.push(cb,VK_PIPELINE_BIND_POINT_COMPUTE,layout,0,ao?4:3,writes);
        vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,ao?R.ao:R.trace);
        vkCmdPushConstants(cb,layout,VK_SHADER_STAGE_COMPUTE_BIT,0,ao?sizeof ambient:sizeof sun,ao?ambient:sun);
        vkCmdDispatch(cb,8,1,1);rt_probe_barrier(cb);
        VkBufferImageCopy copy={.bufferOffset=(uint64_t)run*256,.imageSubresource={VK_IMAGE_ASPECT_COLOR_BIT,0,0,1},.imageExtent={64,1,1}};
        vkCmdCopyImageToBuffer(cb,images[target].image,VK_IMAGE_LAYOUT_GENERAL,readback.b,1,&copy);rt_probe_barrier(cb);
    }
    vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,readback.a,0,VK_WHOLE_SIZE);
    for (int run=0;run<36;run++) for (int x=0;x<64;x++) {
        int test=run%6;
        float camera[14][4];unsigned pose=(unsigned)(run%18)/6;
        if (run<18) rt_probe_camera(pose,camera);else rt_probe_fixed_camera(pose,camera);
        double u[3],v[3];rt_probe_basis(camera,u,v);
        int ao=test==2 || test==4, fallback=test==3 || test==4;
        if (run>=18 && !ao) { u[0]=u[2]=0;u[1]=-1;v[0]=1;v[1]=v[2]=0; }
        float origin=((float)x+0.5f)/32.0f-1.0f, expected=0;
        unsigned count=test==0?1:64;
        for (unsigned i=0;i<count;i++) {
            double radius=sqrt(((double)i+0.5)/count), angle=(double)i*2.399963229728653;
            double dx=radius*cos(angle),dy=radius*sin(angle),distance;
            double view_x=0;
            for (unsigned k=0;k<3;k++) view_x+=camera[0][k]*(dx*u[k]+dy*v[k]);
            int hit;
            if (run>=18) {
                const double position[3]={-1950,60000,7400};double o[3],d[3];
                for (unsigned k=0;k<3;k++) {
                    double n=ao?camera[11+k][2]:(k==2);
                    o[k]=camera[11+k][3]-position[k]+camera[11+k][0]*origin-camera[11+k][2]+n*0.04;
                    d[k]=ao ? dx*u[k]+dy*v[k]+n*sqrt(1-radius*radius) : n+(count==1?0:0.2*(dx*u[k]+dy*v[k]));
                }
                double length=sqrt(d[0]*d[0]+d[1]*d[1]+d[2]*d[2]);
                for (unsigned k=0;k<3;k++) d[k]/=length;
                distance=d[2]!=0 ? -o[2]/d[2] : -1;
                double px=o[0]+distance*d[0],py=o[1]+distance*d[1];
                hit=distance>=0.001 && distance<=(ao?3:100) && px<=0 && px>=-1000 && fabs(py)<=1000;
            } else if (ao) { double dz=sqrt(1-radius*radius);distance=0.96/dz;hit=distance<=3 && origin+distance*view_x<=0; }
            else { distance=0.96;hit=origin+distance*(count==1?0:0.2*view_x)<=0; }
            expected+=hit?0:1.0f/count;
        }
        if (fallback && expected>0.6f) expected=0.6f;
        if (test==5) expected=0.6f;
        uint8_t *actual=(uint8_t*)pixels+run*256+x*(ao?2:4);
        if (fabsf(actual[0]/255.0f-expected)>1.5f/255 || actual[1]!=102 || (!ao && (actual[2]!=51 || actual[3]!=204))) {
            if (bad<8) printf("probe-rt-lighting: pose %d case %d pixel %d got %u expected %.6g or changed native channels\n",run/6,test,x,actual[0],expected);
            bad++;
        }
        if (test==1 && expected>0 && expected<1) partial++;
        checked++;
    }
    if (!partial) bad++;
done:
    if (R.c) {
        vk_upload_flush(1);
        if (pixels) vmaUnmapMemory(R.c->vma,readback.a);
        free_buffer(&readback);
        for (int i=0;i<4;i++) {
            if (images[i].view) vkDestroyImageView(R.c->device,images[i].view,NULL);
            if (images[i].image) vmaDestroyImage(R.c->vma,images[i].image,images[i].allocation);
        }
        vk_rt_sun_shutdown();vk_mem_shutdown();vk_shutdown();
    }
    long errors=vk_validation_errors_total();
    printf("probe-rt-lighting: %s; %d pixels checked, %d penumbra pixels, %ld validation errors\n",bad||errors?"FAILED":"passed",checked,partial,errors);
    return bad||errors?1:0;
}
