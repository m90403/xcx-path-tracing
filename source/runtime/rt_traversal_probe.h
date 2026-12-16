// An analytic stack deeper than a conventional fixed alpha-peeling budget.
// This uses the original fragment program, including its derivative operations.
#include "rt_material_traversal.h"
#include "rt_material_layers.h"
static int rt_probe_native_visibility(const VkRtNativeFrame *frame) {
    enum { COUNT=64 };RtProbeImage images[3]={0};Buffer output={0};void *mapped=NULL;int bad=0;
    uint8_t zero[COUNT*4]={0};uint32_t limit=R.c->props.limits.maxStorageBufferRange;
    R.c->props.limits.maxStorageBufferRange=7*4*sizeof(RtMaterialInput);
    VkRtNative *renderer=vk_rt_native_create(R.c);R.c->props.limits.maxStorageBufferRange=limit;
    if (!renderer || !buffer(&output,sizeof zero,VK_BUFFER_USAGE_TRANSFER_DST_BIT,zero) ||
        vmaMapMemory(R.c->vma,output.a,&mapped)!=VK_SUCCESS ||
        !rt_probe_image(images,VK_FORMAT_R32G32B32A32_SFLOAT,1) ||
        !rt_probe_image(images+1,VK_FORMAT_R32G32B32A32_SFLOAT,1)) { bad++;goto done; }
    RtRayDraw *replaced=malloc((size_t)frame->draw_count*sizeof *replaced);
    if (!replaced) { bad++;goto done; }
    memcpy(replaced,frame->draws,(size_t)frame->draw_count*sizeof *replaced);
    for (uint32_t i=0;i<frame->draw_count;i++) replaced[i].flags|=RT_RAY_DRAW_REPLACED;
    VkRtNativeFrame no_duplicates=*frame;no_duplicates.draws=replaced;
    for (unsigned run=0;run<4;run++) {
        unsigned effect=run==1;
        if (!rt_probe_image(images+2,effect?VK_FORMAT_R8G8_UNORM:VK_FORMAT_R8G8B8A8_UNORM,1)) { bad++;break; }
        VkCommandBuffer cb=vk_upload_begin();
        for (unsigned i=run?2:0;i<3;i++) {
            VkImageMemoryBarrier2 bar={.sType=VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT,
                .dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,.dstAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT,
                .oldLayout=VK_IMAGE_LAYOUT_UNDEFINED,.newLayout=VK_IMAGE_LAYOUT_GENERAL,
                .srcQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,.dstQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,
                .image=images[i].image,.subresourceRange={VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,1}};
            VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.imageMemoryBarrierCount=1,.pImageMemoryBarriers=&bar};
            vkCmdPipelineBarrier2(cb,&dep);VkClearColorValue color={.float32={0,0,0,0}};
            if (i==0) color.float32[0]=-1;
            if (i==2) { color.float32[0]=0.8f;color.float32[1]=0.4f;color.float32[2]=0.6f;color.float32[3]=0.7f; }
            vkCmdClearColorImage(cb,images[i].image,VK_IMAGE_LAYOUT_GENERAL,&color,1,&bar.subresourceRange);
        }
        rt_probe_barrier(cb);
        VkDescriptorImageInfo info[3];for (unsigned i=0;i<3;i++) info[i]=(VkDescriptorImageInfo){i<2?R.sampler:VK_NULL_HANDLE,images[i].view,VK_IMAGE_LAYOUT_GENERAL};
        RtVisibilityParameters params={.projection={2000,0,0,0},.depth_decode={1,0,0,0},.sun={0,0,1,0},
            .quality={run==2?19.5f:100,0.04f,effect?0.75f:0.8f,0.2f},.world={{1,0,0,0},{0,1,0,0},{0,0,1,0}},
            .width=COUNT,.height=1,.samples=1,.effect=effect,.pad=run==2?7:0};
        if (!vk_rt_native_visibility(renderer,cb,0,run==3?&no_duplicates:frame,info,&params)) bad++;
        rt_probe_barrier(cb);VkBufferImageCopy copy={.imageSubresource={VK_IMAGE_ASPECT_COLOR_BIT,0,0,1},.imageExtent={COUNT,1,1}};
        vkCmdCopyImageToBuffer(cb,images[2].image,VK_IMAGE_LAYOUT_GENERAL,output.b,1,&copy);rt_probe_barrier(cb);
        vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,output.a,0,VK_WHOLE_SIZE);
        for (unsigned i=0;i<COUNT;i++) {
            const uint8_t *actual=(uint8_t*)mapped+i*(effect?2:4);int expected=run!=3 && i>=16 && i<48?(effect?64:51):255;
            if (abs((int)actual[0]-expected)>1 || actual[1]!=(run==2?expected:102) || (!effect && (actual[2]!=(run==2?255:153) || abs((int)actual[3]-179)>1))) {
                if (bad<8) rt_log("visibility mismatch effect=%u pixel=%u actual=%u expected=%d",effect,i,actual[0],expected);bad++;
            }
        }
        vkDestroyImageView(R.c->device,images[2].view,NULL);vmaDestroyImage(R.c->vma,images[2].image,images[2].allocation);memset(images+2,0,sizeof images[2]);
    }
    free(replaced);
done:
    vk_upload_flush(1);if (mapped) vmaUnmapMemory(R.c->vma,output.a);free_buffer(&output);vk_rt_native_destroy(renderer);
    for (unsigned i=0;i<3;i++) { if (images[i].view) vkDestroyImageView(R.c->device,images[i].view,NULL);if (images[i].image) vmaDestroyImage(R.c->vma,images[i].image,images[i].allocation); }
    rt_log("native visibility fixture: tiled sun and AO through 19 cutout layers, range and native channel preservation: %d mismatches",bad);return bad;
}
static int rt_probe_material_traversal(VkAccelerationStructureKHR blas,VkDeviceAddress positions,const RtHybridVertex *vertices,int native_vertex) {
    enum { COUNT=65, LAYERS=19, N=14 };Buffer data[N]={0};Top top={0};void *mapped[2]={0};int bad=0;
    VkRtMaterial *pair=NULL,*vertex_pipeline=NULL;
    uint32_t reason=0;VkRtMaterial *material=vk_rt_material_create(R.c,rt_material_probe_spv,sizeof rt_material_probe_spv/4,NULL,0,&reason);
    if (!material || !vk_rt_material_prepare_traversal(material,rt_material_probe_spv,sizeof rt_material_probe_spv/4,&reason)) { bad++;goto done; }
    VkAccelerationStructureDeviceAddressInfoKHR address={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR,.accelerationStructure=blas};
    VkDeviceAddress bottom=R.address(R.c->device,&address);
    VkAccelerationStructureInstanceKHR as_instances[LAYERS]={0};RtRayInstance instances_[LAYERS]={0};RtRayDraw draws[LAYERS]={0};
    RtVertexFetch fetches[LAYERS]={0};
    RtMaterialGeometry geometry[LAYERS]={0};float clip[LAYERS][6][4];uint32_t attributes[LAYERS][6][3];
    const uint32_t reordered_indices[]={2,0,1,5,3,4};RtHybridVertex reordered[6];
    for (unsigned i=0;i<6;i++) reordered[reordered_indices[i]]=vertices[i];
    RtNativeRay rays[COUNT]={0};RtNativeRayResult results[COUNT]={0};RtMaterialInput inputs[COUNT*4]={0};
    RtMaterialOutput outputs[COUNT*4]={0},final[COUNT*4]={0};
    RtVertexCaptureLayout layout={.stride=12};memset(layout.offset,0xff,sizeof layout.offset);memset(layout.type,0xff,sizeof layout.type);
    layout.offset[0][0]=0;layout.offset[0][1]=4;layout.type[0][0]=layout.type[0][1]=0;layout.offset[1][2]=8;layout.type[1][2]=1;
    for (unsigned layer=0;layer<LAYERS;layer++) {
        as_instances[layer]=(VkAccelerationStructureInstanceKHR){.transform={.matrix={{1,0,0,0},{0,1,0,0},{0,0,1,(float)layer}}},
            .mask=255,.flags=VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR,.accelerationStructureReference=bottom};
        instances_[layer]=(RtRayInstance){.positions=positions,.vertices=6,.stride=sizeof(RtHybridVertex),.first_draw=layer,.draws=1};
        draws[layer]=(RtRayDraw){.vertices=6,.material=layer,.batch=0,.flags=RT_RAY_DRAW_CUTOUT|(layer==17?RT_RAY_DRAW_DYNAMIC:0)};
        for (unsigned i=0;i<6;i++) {
            unsigned at=layer&1?reordered_indices[i]:i;
            memcpy(clip[layer][at],vertices[i].position,16);clip[layer][at][2]+=(float)layer;
            float uv[]={(layer>=17?0.75f:0.25f)+clip[layer][at][0]/20000,0.5f+clip[layer][at][1]/20000};
            memcpy(attributes[layer][at],uv,8);attributes[layer][at][2]=(uint32_t)(-37-(int)layer);
        }
    }
    for (unsigned i=0;i<COUNT;i++) {
        rays[i].origin[0]=i>=48?2000:100;rays[i].origin[1]=-100;rays[i].origin[3]=i>=16 && i<32?17.5f:100;
        rays[i].direction[2]=1;rays[i].direction[3]=0.001f;rays[i].identity[0]=i;
        memcpy(rays[i].dx_origin,rays[i].origin,16);memcpy(rays[i].dy_origin,rays[i].origin,16);
        memcpy(rays[i].dx_direction,rays[i].direction,16);memcpy(rays[i].dy_direction,rays[i].direction,16);
        rays[i].dx_origin[0]+=2;rays[i].dy_origin[1]+=3;
        if (i>=32 && i<48) { results[i].state[0]=2;results[i].position[3]=10; }
    }
    float mapping[]={2,3,0.1f,-0.2f};
    const void *sources[]={rays,instances_,draws,geometry,results,inputs,outputs,final,clip,attributes,reordered_indices,reordered,fetches,mapping};
    size_t sizes[]={sizeof rays,sizeof instances_,sizeof draws,sizeof geometry,sizeof results,sizeof inputs,sizeof outputs,sizeof final,sizeof clip,sizeof attributes,sizeof reordered_indices,sizeof reordered,sizeof fetches,sizeof mapping};
    for (unsigned i=0;i<N;i++) if (!buffer(data+i,sizes[i],VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT,sources[i])) { bad++;goto done; }
    for (unsigned i=0;i<LAYERS;i++) {
        geometry[i]=(RtMaterialGeometry){.clip=data[8].address+i*sizeof clip[0],.varyings=data[9].address+i*sizeof attributes[0],
            .vertices=6,.provoking=2,.viewport_scale={1,1,1,0}};
        if (i&1) {
            geometry[i].indices=data[10].address;geometry[i].index_count=6;
            instances_[i].positions=data[11].address;instances_[i].indices=data[10].address;instances_[i].index_count=6;
        }
        if (!rt_material_link(geometry+i,&layout,vk_rt_material_interface(material))) { bad++;goto done; }
    }
    VkRtMaterialWrite pair_write={.set=3,.write={.dstBinding=1,.descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER}};
    VkDescriptorBufferInfo mapping_info={data[13].b,0,sizeof mapping};pair_write.write.pBufferInfo=&mapping_info;
    if (native_vertex) {
        VkRtMaterialBinding binding={3,{1,VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
        pair=vk_rt_material_pair_create(R.c,rt_material_probe_spv,sizeof rt_material_probe_spv/4,
            rt_cutout_vertex_probe_spv,sizeof rt_cutout_vertex_probe_spv/4,&binding,1,&reason);
        binding.set=0;
        vertex_pipeline=vk_rt_vertex_create(R.c,rt_cutout_vertex_probe_spv,sizeof rt_cutout_vertex_probe_spv/4,&binding,1,&reason);
        if (!pair || !vertex_pipeline) { bad++;goto done; }
        for (unsigned i=0;i<LAYERS;i++) {
            fetches[i]=(RtVertexFetch){.count=6,.vertices=6,.mask=7};
            if (i&1) { fetches[i].indices=data[10].address;fetches[i].index_bytes=sizeof reordered_indices;fetches[i].index_size=4; }
            fetches[i].attributes[0]=(RtVertexAttribute){data[8].address+i*sizeof clip[0],sizeof clip[0],16,0,rt_vertex_fetch_format(VK_FORMAT_R32G32B32A32_SFLOAT),0};
            fetches[i].attributes[1]=(RtVertexAttribute){data[9].address+i*sizeof attributes[0],sizeof attributes[0],12,0,rt_vertex_fetch_format(VK_FORMAT_R32G32_SFLOAT),0};
            fetches[i].attributes[2]=(RtVertexAttribute){data[9].address+i*sizeof attributes[0],sizeof attributes[0],12,8,rt_vertex_fetch_format(VK_FORMAT_R32_SINT),0};
            // Feed inverse-mapped attributes so the expected alpha, derivatives
            // and flat integers stay identical to the captured-vertex test.
            for (unsigned j=0;j<6;j++) {
                float uv[2];memcpy(uv,attributes[i][j],8);
                for (unsigned k=0;k<2;k++) uv[k]=(uv[k]-mapping[k+2])/mapping[k];
                memcpy(attributes[i][j],uv,8);
            }
            geometry[i].clip=geometry[i].varyings=0;geometry[i].vertex_source=data[12].address+i*sizeof fetches[0];
            if (!rt_material_vertex_link(geometry+i,vk_rt_vertex_interface(vertex_pipeline),vk_rt_material_interface(material))) { bad++;goto done; }
        }
    }
    if (!buffer(&top.instances,sizeof as_instances,VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR,as_instances)) { bad++;goto done; }
    VkAccelerationStructureGeometryKHR inst=instances(&top);
    if (!acceleration(1,&inst,LAYERS,&top.store,&top.scratch,&top.as,&top.scratch_address)) { bad++;goto done; }
    for (unsigned i=0;i<2;i++) if (vmaMapMemory(R.c->vma,data[i?7:4].a,mapped+i)!=VK_SUCCESS) { bad++;goto done; }
    RtMaterialTraversalParameters parameters={.rays=data[0].address,.instances=data[1].address,.draws=data[2].address,.geometry=data[3].address,
        .results=data[4].address,.materials=data[7].address,.count=COUNT,.instance_count=LAYERS,.draw_count=LAYERS,.geometry_count=LAYERS,.mask=255};
    Buffer params={0};if (!buffer(&params,sizeof parameters,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,&parameters)) { bad++;goto done; }
    VkCommandBuffer cb=vk_upload_begin();
    if (native_vertex) {
        vkCmdUpdateBuffer(cb,data[9].b,0,sizeof attributes,attributes);vkCmdUpdateBuffer(cb,data[12].b,0,sizeof fetches,fetches);
    }
    vkCmdUpdateBuffer(cb,data[3].b,0,sizeof geometry,geometry);
    vkCmdUpdateBuffer(cb,data[1].b,0,sizeof instances_,instances_);rt_probe_barrier(cb);
    VkAccelerationStructureBuildRangeInfoKHR range={.primitiveCount=LAYERS};const VkAccelerationStructureBuildRangeInfoKHR *ranges=&range;
    VkAccelerationStructureBuildGeometryInfoKHR build=build_info(1,&inst,top.as,top.scratch_address);
    R.build(cb,1,&build,&ranges);rt_probe_barrier(cb);
    VkDescriptorBufferInfo input={data[5].b,0,sizeof inputs},output={data[6].b,0,sizeof outputs},parameter={params.b,0,sizeof parameters};
    if (!vk_rt_material_traversal_record(native_vertex?pair:vk_rt_material_traversal(material),cb,0,native_vertex?&pair_write:NULL,native_vertex?1:0,&input,&output,&parameter,top.as,COUNT)) bad++;
    vk_upload_end();vk_upload_flush(1);free_buffer(&params);
    for (unsigned i=0;i<2;i++) vmaInvalidateAllocation(R.c->vma,data[i?7:4].a,0,VK_WHOLE_SIZE);
    memcpy(results,mapped[0],sizeof results);memcpy(final,mapped[1],sizeof final);
    for (unsigned i=0;i<COUNT;i++) {
        if (i<16) {
            float color[4];memcpy(color,final[i*4].target[0],16);
            if (results[i].state[0]!=1 || results[i].hit.identity[0]!=17 || results[i].state[2]!=i ||
                fabsf(results[i].position[3]-18)>0.0001f || final[i*4].flags[0]!=1 || final[i*4].target[1][0]!=(uint32_t)-54 ||
                fabsf(color[0]-(2*0.755f*0.0001f+0.00000001f))>0.00001f ||
                fabsf(color[1]-(2*0.495f*0.00015f+0.0000000225f))>0.00001f) bad++;
        } else if (i>=32 && i<48) { if (results[i].state[0]!=2 || results[i].position[3]!=10) bad++; }
        else if (results[i].state[0]!=0) bad++;
    }
    VkRtMaterialSnapshot snapshot={.pipeline=material};const VkRtMaterialSnapshot *materials[]={&snapshot};
    VkRtNativeFrame frame={.scene=top.as,.instances=instances_,.instance_count=LAYERS,.draws=draws,.draw_count=LAYERS,
        .geometry=geometry,.geometry_count=LAYERS,.materials=materials,.material_count=1};
    VkRtMaterialSnapshot pair_snapshot={.pipeline=pair,.writes=&pair_write,.count=1};const VkRtMaterialSnapshot *paired[]={&pair_snapshot};
    if (native_vertex) frame.traversal_materials=paired;
    bad+=rt_probe_native_visibility(&frame);
    for (unsigned facing=0;facing<9;facing++) for (unsigned capacity=1;capacity<=2;capacity++) {
        uint64_t stride=rt_material_layer_stride(capacity),bytes=stride*COUNT;
        void *zero=calloc(1,(size_t)bytes),*layer_data=NULL;Buffer storage={0},settings={0};
        uint32_t face_flags=facing?16u|(((facing-1)&3u)<<1)|(((facing-1)&4u)?8u:0u):0;
        // Fixture triangles face -Z, while rays travel +Z. Explicit native
        // front/back culling and its flipped convention must agree.
        int front=(face_flags&8u)==0,culled=(face_flags&(front?2u:4u))!=0;
        for (unsigned i=0;i<LAYERS;i++) geometry[i].flags=1|face_flags;
        memset(results,0,sizeof results);
        for (unsigned i=32;i<48;i++) { results[i].state[0]=2;results[i].position[3]=10; }
        parameters.layers=0;parameters.layer_capacity=capacity;
        if (!zero || !buffer(&storage,bytes,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,zero)) bad++;
        else {
            parameters.layers=storage.address;
            if (!buffer(&settings,sizeof parameters,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,&parameters) ||
                vmaMapMemory(R.c->vma,storage.a,&layer_data)!=VK_SUCCESS) bad++;
            else {
                parameter=(VkDescriptorBufferInfo){settings.b,0,sizeof parameters};
                cb=vk_upload_begin();vkCmdUpdateBuffer(cb,data[3].b,0,sizeof geometry,geometry);
                vkCmdUpdateBuffer(cb,data[4].b,0,sizeof results,results);rt_probe_barrier(cb);
                if (!vk_rt_material_traversal_record(native_vertex?pair:vk_rt_material_traversal(material),cb,0,
                    native_vertex?&pair_write:NULL,native_vertex?1:0,&input,&output,&parameter,top.as,COUNT)) bad++;
                vk_upload_end();vk_upload_flush(1);vmaInvalidateAllocation(R.c->vma,storage.a,0,VK_WHOLE_SIZE);
                vmaInvalidateAllocation(R.c->vma,data[4].a,0,VK_WHOLE_SIZE);
                for (unsigned i=0;i<COUNT;i++) {
                    const RtMaterialLayerHeader *h=(const void*)((const unsigned char*)layer_data+i*stride);
                    unsigned expected=i<16 && !culled?capacity:0;
                    if (h->count!=expected || h->overflow!=(i<16 && !culled && capacity==1)) bad++;
                    if (i<16 && ((const RtNativeRayResult*)mapped[0])[i].state[0]!=0) bad++;
                }
            }
        }
        if (layer_data) vmaUnmapMemory(R.c->vma,storage.a);
        free_buffer(&storage);free_buffer(&settings);free(zero);
    }
done:
    vk_upload_flush(1);for (unsigned i=0;i<2;i++) if (mapped[i]) vmaUnmapMemory(R.c->vma,data[i?7:4].a);
    if (top.as) R.destroy_as(R.c->device,top.as,NULL);free_buffer(&top.instances);free_buffer(&top.store);free_buffer(&top.scratch);
    for (unsigned i=0;i<N;i++) free_buffer(data+i);vk_rt_material_destroy(material);vk_rt_material_destroy(pair);vk_rt_material_destroy(vertex_pipeline);
    rt_log("native traversal fixture: inline vertex=%d, 19 layers, original alpha and derivatives, nearest acceptance, range and opaque bounds: %d mismatches",native_vertex,bad);return bad;
}
