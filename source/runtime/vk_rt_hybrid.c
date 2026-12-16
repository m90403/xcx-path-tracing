#include "vk_rt_hybrid.h"
#include "vk_rt_hybrid_shaders.h"
#include "vk_rt_resources.h"
#include "platform/platform.h"
#include <stdlib.h>
#include <math.h>
#include "cfg.h"
// Every getenv below names a start-up switch by a string literal.
#define getenv cfg_env

typedef struct HybridDescriptors HybridDescriptors;
typedef struct {
    VkDescriptorSetLayout layout;
    uint32_t count;
    struct { uint32_t binding,type;VkDescSlot value; } writes[17];
} HybridDescriptorKey;
struct VkRtHybrid {
    VkCtx *c;
    VkDescriptorSetLayout sets[2];
    VkPipelineLayout layout;
    VkPipeline pipeline;
    VkDescriptorSetLayout native_set;
    VkPipelineLayout native_layout;
    VkDescriptorSetLayout guide_set;
    VkPipelineLayout guide_layout;
    VkPipeline native_pipelines[12];
    VkRtResources *defaults;
    VkDescriptorBufferInfo default_coverage;
    VkDescriptorSetLayout gather_set;
    VkPipelineLayout gather_layout;
    VkPipeline gather_pipeline;
    VkDescriptorSetLayout queue_set;
    VkPipelineLayout queue_layout;
    VkPipeline queue_pipeline;
    VkDescriptorSetLayout bounce_set;
    VkPipelineLayout bounce_layout;
    VkPipeline bounce_pipeline;
    VkDescriptorSetLayout sky_set;
    VkPipelineLayout sky_layout;
    VkPipeline sky_pipeline;
    VkDescriptorSetLayout visibility_set;
    VkPipelineLayout visibility_layout;
    VkPipeline visibility_pipeline[2];
    VkDescriptorSetLayout opaque_visibility_set;
    VkPipelineLayout opaque_visibility_layout;
    VkPipeline opaque_visibility_pipeline[2];
    VkPipeline emission_pipeline;
    VkPipelineLayout emission_layout;
    VkPipeline hit_vertices_pipeline;
    VkPipelineLayout hit_vertices_layout;
    VkPipeline vertex_fetch_pipeline;
    VkPipeline vertex_segments_pipeline;
    VkPipelineLayout vertex_fetch_layout;
    uint32_t texture_capacity;
    PlatMutex descriptor_lock;
    HybridDescriptors *available,*retained;
    HybridDescriptors *descriptor_cache[64];
    uint64_t descriptor_pools,descriptor_requests,descriptor_hits;
};
struct HybridDescriptors {
    VkDevice device;VkDescriptorPool pool;VkRtHybrid *owner;HybridDescriptors *next,*cache_next;
    HybridDescriptorKey key;VkDescriptorSet set;uint64_t fence;uint32_t bucket;int cached;
};
static void release_descriptors(void *data) {
    HybridDescriptors *d=data;
    __atomic_sub_fetch(&d->owner->descriptor_pools,1,__ATOMIC_RELAXED);
    vkDestroyDescriptorPool(d->device,d->pool,NULL);free(d);
}
static void recycle_descriptors(void *data) {
    HybridDescriptors *d=data;VkRtHybrid *p=d->owner;
    plat_mutex_lock(&p->descriptor_lock);
    if (d->cached) {
        HybridDescriptors **slot=p->descriptor_cache+d->bucket;
        while (*slot && *slot!=d) slot=&(*slot)->cache_next;
        if (*slot==d) *slot=d->cache_next;
        d->cached=0;d->cache_next=NULL;
    }
    d->next=p->available;p->available=d;plat_mutex_unlock(&p->descriptor_lock);
}
void vk_rt_hybrid_descriptor_stats(VkRtHybrid *p,uint64_t stats[3]) {
    stats[0]=p?__atomic_load_n(&p->descriptor_pools,__ATOMIC_RELAXED):0;
    stats[1]=p?__atomic_load_n(&p->descriptor_requests,__ATOMIC_RELAXED):0;
    stats[2]=p?__atomic_load_n(&p->descriptor_hits,__ATOMIC_RELAXED):0;
}
void vk_rt_hybrid_destroy(VkRtHybrid *p) {
    if (!p) return;
    vk_rt_resources_destroy(p->defaults);
    if (p->hit_vertices_pipeline) vkDestroyPipeline(p->c->device,p->hit_vertices_pipeline,NULL);
    if (p->hit_vertices_layout) vkDestroyPipelineLayout(p->c->device,p->hit_vertices_layout,NULL);
    if (p->vertex_fetch_pipeline) vkDestroyPipeline(p->c->device,p->vertex_fetch_pipeline,NULL);
    if (p->vertex_segments_pipeline) vkDestroyPipeline(p->c->device,p->vertex_segments_pipeline,NULL);
    if (p->vertex_fetch_layout) vkDestroyPipelineLayout(p->c->device,p->vertex_fetch_layout,NULL);
    if (p->emission_pipeline) vkDestroyPipeline(p->c->device,p->emission_pipeline,NULL);
    if (p->emission_layout) vkDestroyPipelineLayout(p->c->device,p->emission_layout,NULL);
    while (p->available) { HybridDescriptors *d=p->available;p->available=d->next;release_descriptors(d); }
    while (p->retained) { HybridDescriptors *d=p->retained;p->retained=d->next;release_descriptors(d); }
    if (p->queue_pipeline) vkDestroyPipeline(p->c->device,p->queue_pipeline,NULL);
    if (p->queue_layout) vkDestroyPipelineLayout(p->c->device,p->queue_layout,NULL);
    if (p->queue_set) vkDestroyDescriptorSetLayout(p->c->device,p->queue_set,NULL);
    if (p->gather_pipeline) vkDestroyPipeline(p->c->device,p->gather_pipeline,NULL);
    if (p->gather_layout) vkDestroyPipelineLayout(p->c->device,p->gather_layout,NULL);
    if (p->gather_set) vkDestroyDescriptorSetLayout(p->c->device,p->gather_set,NULL);
    if (p->bounce_pipeline) vkDestroyPipeline(p->c->device,p->bounce_pipeline,NULL);
    if (p->sky_pipeline) vkDestroyPipeline(p->c->device,p->sky_pipeline,NULL);
    if (p->sky_layout) vkDestroyPipelineLayout(p->c->device,p->sky_layout,NULL);
    if (p->sky_set) vkDestroyDescriptorSetLayout(p->c->device,p->sky_set,NULL);
    if (p->bounce_layout) vkDestroyPipelineLayout(p->c->device,p->bounce_layout,NULL);
    if (p->bounce_set) vkDestroyDescriptorSetLayout(p->c->device,p->bounce_set,NULL);
    for (unsigned i=0;i<2;i++) if (p->visibility_pipeline[i]) vkDestroyPipeline(p->c->device,p->visibility_pipeline[i],NULL);
    if (p->visibility_layout) vkDestroyPipelineLayout(p->c->device,p->visibility_layout,NULL);
    if (p->visibility_set) vkDestroyDescriptorSetLayout(p->c->device,p->visibility_set,NULL);
    for(unsigned i=0;i<2;i++)if(p->opaque_visibility_pipeline[i])vkDestroyPipeline(p->c->device,p->opaque_visibility_pipeline[i],NULL);
    if(p->opaque_visibility_layout)vkDestroyPipelineLayout(p->c->device,p->opaque_visibility_layout,NULL);
    if(p->opaque_visibility_set)vkDestroyDescriptorSetLayout(p->c->device,p->opaque_visibility_set,NULL);
    for (unsigned i=0;i<12;i++) if (p->native_pipelines[i]) vkDestroyPipeline(p->c->device,p->native_pipelines[i],NULL);
    if (p->guide_layout) vkDestroyPipelineLayout(p->c->device,p->guide_layout,NULL);
    if (p->guide_set) vkDestroyDescriptorSetLayout(p->c->device,p->guide_set,NULL);
    if (p->native_layout) vkDestroyPipelineLayout(p->c->device,p->native_layout,NULL);
    if (p->native_set) vkDestroyDescriptorSetLayout(p->c->device,p->native_set,NULL);
    if (p->pipeline) vkDestroyPipeline(p->c->device,p->pipeline,NULL);
    if (p->layout) vkDestroyPipelineLayout(p->c->device,p->layout,NULL);
    for (unsigned i=0;i<2;i++) if (p->sets[i]) vkDestroyDescriptorSetLayout(p->c->device,p->sets[i],NULL);
    free(p);
}
VkRtHybrid *vk_rt_hybrid_create(VkCtx *c,uint32_t capacity) {
    if (!c || !c->has_rt_hybrid || !capacity) return NULL;
    const VkPhysicalDeviceLimits *l=&c->props.limits;
    if (capacity>l->maxDescriptorSetSampledImages || capacity>l->maxPerStageDescriptorSampledImages ||
        capacity>l->maxDescriptorSetSamplers || capacity>l->maxPerStageDescriptorSamplers ||
        l->maxPerStageDescriptorStorageBuffers<8 || l->maxPerStageDescriptorSampledImages<10 ||
        l->maxPerStageDescriptorSamplers<10 || l->maxPerStageDescriptorStorageImages<3 || l->maxDescriptorSetStorageImages<3 || l->maxPerStageResources<17 ||
        capacity+9u<capacity || capacity+9u>l->maxPerStageResources) return NULL;
    VkRtHybrid *p=calloc(1,sizeof *p);if (!p) return NULL;p->c=c;p->texture_capacity=capacity;
    VkDescriptorSetLayoutBinding bindings[9];
    for (uint32_t i=0;i<9;i++) bindings[i]=(VkDescriptorSetLayoutBinding){i,
        i ? VK_DESCRIPTOR_TYPE_STORAGE_BUFFER : VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL};
    VkDescriptorSetLayoutCreateInfo si={.sType=VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,.bindingCount=9,.pBindings=bindings};
    if (vkCreateDescriptorSetLayout(c->device,&si,NULL,p->sets)!=VK_SUCCESS) goto fail;
    VkDescriptorSetLayoutBinding texture={0,VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,capacity,VK_SHADER_STAGE_COMPUTE_BIT,NULL};
    si.bindingCount=1;si.pBindings=&texture;
    if (vkCreateDescriptorSetLayout(c->device,&si,NULL,p->sets+1)!=VK_SUCCESS) goto fail;
    VkPushConstantRange range={VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof(RtHybridSettings)};
    VkPipelineLayoutCreateInfo li={.sType=VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,.setLayoutCount=2,.pSetLayouts=p->sets,
        .pushConstantRangeCount=1,.pPushConstantRanges=&range};
    if (vkCreatePipelineLayout(c->device,&li,NULL,&p->layout)!=VK_SUCCESS) goto fail;
    // Select only the renderer-owned shaders when diagnosing buffer-address
    // accesses. Native material modules have a separate instrumentation switch.
    const char *validate=getenv("XCX_RT_VALIDATE_HYBRID");
    VkValidationFeatureEnableEXT gpu_validation=VK_VALIDATION_FEATURE_ENABLE_GPU_ASSISTED_EXT;
    VkValidationFeaturesEXT validation={.sType=VK_STRUCTURE_TYPE_VALIDATION_FEATURES_EXT,
        .enabledValidationFeatureCount=1,.pEnabledValidationFeatures=&gpu_validation};
    VkShaderModuleCreateInfo mi={.sType=VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .pNext=validate && !strcmp(validate,"1")?&validation:NULL,
        .codeSize=sizeof rt_hybrid_transport_spv,.pCode=rt_hybrid_transport_spv};
    VkShaderModule module;
    if (vkCreateShaderModule(c->device,&mi,NULL,&module)!=VK_SUCCESS) goto fail;
    VkComputePipelineCreateInfo pi={.sType=VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,.layout=p->layout,
        .stage={.sType=VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,.stage=VK_SHADER_STAGE_COMPUTE_BIT,.module=module,.pName="main"}};
    VkResult result=vkCreateComputePipelines(c->device,VK_NULL_HANDLE,1,&pi,NULL,&p->pipeline);
    vkDestroyShaderModule(c->device,module,NULL);
    if (result!=VK_SUCCESS) goto fail;
    uint32_t coverage_default[132]={0};p->defaults=vk_rt_resources_create_compact(c);
    if (!p->defaults || !vk_rt_resources_data(p->defaults,coverage_default,sizeof coverage_default,&p->default_coverage)) goto fail;
    VkDescriptorSetLayoutBinding native[17];
    for (uint32_t i=0;i<15;i++) native[i]=(VkDescriptorSetLayoutBinding){i,(i<9 || i==13)?VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
        i==9?VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL};
    native[15]=(VkDescriptorSetLayoutBinding){15,VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL};
    native[16]=(VkDescriptorSetLayoutBinding){16,VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL};
    si.bindingCount=17;si.pBindings=native;
    if (vkCreateDescriptorSetLayout(c->device,&si,NULL,&p->native_set)!=VK_SUCCESS) goto fail;
    range.size=sizeof(RtNativeRayParameters);li.setLayoutCount=1;li.pSetLayouts=&p->native_set;
    if (vkCreatePipelineLayout(c->device,&li,NULL,&p->native_layout)!=VK_SUCCESS) goto fail;
    // Guides share the native receiver bindings, but use the two panel slots
    // for the other guide outputs. No panel data is read by this pass.
    native[15].descriptorType=native[16].descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_IMAGE;
    if (vkCreateDescriptorSetLayout(c->device,&si,NULL,&p->guide_set)!=VK_SUCCESS) goto fail;
    li.pSetLayouts=&p->guide_set;
    if (vkCreatePipelineLayout(c->device,&li,NULL,&p->guide_layout)!=VK_SUCCESS) goto fail;
    const uint32_t *code[]={rt_hybrid_receivers_spv,rt_hybrid_compose_spv,rt_native_rays_spv,rt_hybrid_bloom_spv,rt_native_direct_spv,rt_hybrid_compact_spv,rt_hybrid_work_spv,rt_native_accumulate_spv,rt_hybrid_guides_spv,rt_hybrid_panels_spv,rt_hybrid_dramatic_spv,rt_hybrid_panel_mask_spv};
    size_t bytes[]={sizeof rt_hybrid_receivers_spv,sizeof rt_hybrid_compose_spv,sizeof rt_native_rays_spv,sizeof rt_hybrid_bloom_spv,sizeof rt_native_direct_spv,sizeof rt_hybrid_compact_spv,sizeof rt_hybrid_work_spv,sizeof rt_native_accumulate_spv,sizeof rt_hybrid_guides_spv,sizeof rt_hybrid_panels_spv,sizeof rt_hybrid_dramatic_spv,sizeof rt_hybrid_panel_mask_spv};
    for (unsigned i=0;i<12;i++) {
        mi.pCode=code[i];mi.codeSize=bytes[i];
        if (vkCreateShaderModule(c->device,&mi,NULL,&module)!=VK_SUCCESS) goto fail;
        pi.layout=i==8?p->guide_layout:p->native_layout;pi.stage.module=module;
        result=vkCreateComputePipelines(c->device,VK_NULL_HANDLE,1,&pi,NULL,&p->native_pipelines[i]);
        vkDestroyShaderModule(c->device,module,NULL);
        if (result!=VK_SUCCESS) goto fail;
    }
    VkPushConstantRange emission_range={VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof(RtNativeEmissionParameters)};
    VkPipelineLayoutCreateInfo emission_layout={.sType=VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,
        .pushConstantRangeCount=1,.pPushConstantRanges=&emission_range};
    if (vkCreatePipelineLayout(c->device,&emission_layout,NULL,&p->emission_layout)!=VK_SUCCESS) goto fail;
    mi.pCode=rt_native_emission_spv;mi.codeSize=sizeof rt_native_emission_spv;
    if (vkCreateShaderModule(c->device,&mi,NULL,&module)!=VK_SUCCESS) goto fail;
    pi.layout=p->emission_layout;pi.stage.module=module;
    result=vkCreateComputePipelines(c->device,VK_NULL_HANDLE,1,&pi,NULL,&p->emission_pipeline);
    vkDestroyShaderModule(c->device,module,NULL);if (result!=VK_SUCCESS) goto fail;
    emission_range.size=sizeof(RtVertexFetchParameters);
    if (vkCreatePipelineLayout(c->device,&emission_layout,NULL,&p->vertex_fetch_layout)!=VK_SUCCESS) goto fail;
    mi.pCode=rt_vertex_fetch_spv;mi.codeSize=sizeof rt_vertex_fetch_spv;
    if (vkCreateShaderModule(c->device,&mi,NULL,&module)!=VK_SUCCESS) goto fail;
    pi.layout=p->vertex_fetch_layout;pi.stage.module=module;
    result=vk_pipeline_external_compute(c->device,&pi,&p->vertex_fetch_pipeline);
    vkDestroyShaderModule(c->device,module,NULL);if (result!=VK_SUCCESS) goto fail;
    mi.pCode=rt_vertex_segments_spv;mi.codeSize=sizeof rt_vertex_segments_spv;
    if (vkCreateShaderModule(c->device,&mi,NULL,&module)!=VK_SUCCESS) goto fail;
    pi.stage.module=module;
    result=vk_pipeline_external_compute(c->device,&pi,&p->vertex_segments_pipeline);
    vkDestroyShaderModule(c->device,module,NULL);if (result!=VK_SUCCESS) goto fail;
    emission_range.size=sizeof(RtHitVertexParameters);
    if (vkCreatePipelineLayout(c->device,&emission_layout,NULL,&p->hit_vertices_layout)!=VK_SUCCESS) goto fail;
    mi.pCode=rt_native_hit_vertices_spv;mi.codeSize=sizeof rt_native_hit_vertices_spv;
    if (vkCreateShaderModule(c->device,&mi,NULL,&module)!=VK_SUCCESS) goto fail;
    pi.layout=p->hit_vertices_layout;pi.stage.module=module;
    result=vk_pipeline_external_compute(c->device,&pi,&p->hit_vertices_pipeline);
    vkDestroyShaderModule(c->device,module,NULL);if (result!=VK_SUCCESS) goto fail;
    VkDescriptorSetLayoutBinding gather[3];
    for (unsigned i=0;i<3;i++) gather[i]=(VkDescriptorSetLayoutBinding){i,VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL};
    si.bindingCount=3;si.pBindings=gather;
    if (vkCreateDescriptorSetLayout(c->device,&si,NULL,&p->gather_set)!=VK_SUCCESS) goto fail;
    range.size=24;li.pSetLayouts=&p->gather_set;
    if (vkCreatePipelineLayout(c->device,&li,NULL,&p->gather_layout)!=VK_SUCCESS) goto fail;
    mi.pCode=rt_material_gather_spv;mi.codeSize=sizeof rt_material_gather_spv;
    if (vkCreateShaderModule(c->device,&mi,NULL,&module)!=VK_SUCCESS) goto fail;
    pi.layout=p->gather_layout;pi.stage.module=module;
    result=vkCreateComputePipelines(c->device,VK_NULL_HANDLE,1,&pi,NULL,&p->gather_pipeline);
    vkDestroyShaderModule(c->device,module,NULL);
    if (result!=VK_SUCCESS) goto fail;
    VkDescriptorSetLayoutBinding queue={0,VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL};
    si.bindingCount=1;si.pBindings=&queue;
    if (vkCreateDescriptorSetLayout(c->device,&si,NULL,&p->queue_set)!=VK_SUCCESS) goto fail;
    range.size=sizeof(RtRayQueueParameters);li.pSetLayouts=&p->queue_set;
    if (vkCreatePipelineLayout(c->device,&li,NULL,&p->queue_layout)!=VK_SUCCESS) goto fail;
    mi.pCode=rt_ray_queue_spv;mi.codeSize=sizeof rt_ray_queue_spv;
    if(validate && !strcmp(validate,"queue"))mi.pNext=&validation;
    if (vkCreateShaderModule(c->device,&mi,NULL,&module)!=VK_SUCCESS) goto fail;
    if(validate && !strcmp(validate,"queue"))mi.pNext=NULL;
    pi.layout=p->queue_layout;pi.stage.module=module;
    result=vkCreateComputePipelines(c->device,VK_NULL_HANDLE,1,&pi,NULL,&p->queue_pipeline);
    vkDestroyShaderModule(c->device,module,NULL);
    if (result!=VK_SUCCESS) goto fail;
    VkDescriptorSetLayoutBinding bounce[]={{0,VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL},
        {1,VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
    si.bindingCount=2;si.pBindings=bounce;
    if (vkCreateDescriptorSetLayout(c->device,&si,NULL,&p->bounce_set)!=VK_SUCCESS) goto fail;
    range.size=sizeof(RtNativeBounceParameters);li.pSetLayouts=&p->bounce_set;
    if (vkCreatePipelineLayout(c->device,&li,NULL,&p->bounce_layout)!=VK_SUCCESS) goto fail;
    mi.pCode=rt_native_bounce_spv;mi.codeSize=sizeof rt_native_bounce_spv;
    if (vkCreateShaderModule(c->device,&mi,NULL,&module)!=VK_SUCCESS) goto fail;
    pi.layout=p->bounce_layout;pi.stage.module=module;
    result=vkCreateComputePipelines(c->device,VK_NULL_HANDLE,1,&pi,NULL,&p->bounce_pipeline);
    vkDestroyShaderModule(c->device,module,NULL);
    if (result!=VK_SUCCESS) goto fail;
    VkDescriptorSetLayoutBinding sky[]={{0,VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL},
        {1,VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
    si.bindingCount=2;si.pBindings=sky;
    if (vkCreateDescriptorSetLayout(c->device,&si,NULL,&p->sky_set)!=VK_SUCCESS) goto fail;
    range.size=sizeof(RtSkyCaptureParameters);li.pSetLayouts=&p->sky_set;
    if (vkCreatePipelineLayout(c->device,&li,NULL,&p->sky_layout)!=VK_SUCCESS) goto fail;
    mi.pCode=rt_hybrid_sky_spv;mi.codeSize=sizeof rt_hybrid_sky_spv;
    if (vkCreateShaderModule(c->device,&mi,NULL,&module)!=VK_SUCCESS) goto fail;
    pi.layout=p->sky_layout;pi.stage.module=module;
    result=vkCreateComputePipelines(c->device,VK_NULL_HANDLE,1,&pi,NULL,&p->sky_pipeline);
    vkDestroyShaderModule(c->device,module,NULL);
    if (result!=VK_SUCCESS) goto fail;
    VkDescriptorSetLayoutBinding visibility[4];
    for (unsigned i=0;i<4;i++) visibility[i]=(VkDescriptorSetLayoutBinding){i,
        i<2?VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:i==2?VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC,
        1,VK_SHADER_STAGE_COMPUTE_BIT,NULL};
    si.bindingCount=4;si.pBindings=visibility;
    if (vkCreateDescriptorSetLayout(c->device,&si,NULL,&p->visibility_set)!=VK_SUCCESS) goto fail;
    li.pSetLayouts=&p->visibility_set;li.pushConstantRangeCount=0;
    if (vkCreatePipelineLayout(c->device,&li,NULL,&p->visibility_layout)!=VK_SUCCESS) goto fail;
    const uint32_t *visibility_code[]={rt_visibility_sun_spv,rt_visibility_ao_spv};
    size_t visibility_bytes[]={sizeof rt_visibility_sun_spv,sizeof rt_visibility_ao_spv};
    for (unsigned i=0;i<2;i++) {
        mi.pCode=visibility_code[i];mi.codeSize=visibility_bytes[i];
        if (vkCreateShaderModule(c->device,&mi,NULL,&module)!=VK_SUCCESS) goto fail;
        pi.layout=p->visibility_layout;pi.stage.module=module;
        result=vkCreateComputePipelines(c->device,VK_NULL_HANDLE,1,&pi,NULL,p->visibility_pipeline+i);
        vkDestroyShaderModule(c->device,module,NULL);if (result!=VK_SUCCESS) goto fail;
    }
    VkDescriptorSetLayoutBinding opaque_visibility[5];memcpy(opaque_visibility,visibility,sizeof visibility);
    opaque_visibility[4]=(VkDescriptorSetLayoutBinding){4,VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL};
    si.bindingCount=5;si.pBindings=opaque_visibility;
    if(vkCreateDescriptorSetLayout(c->device,&si,NULL,&p->opaque_visibility_set)!=VK_SUCCESS)goto fail;
    li.pSetLayouts=&p->opaque_visibility_set;
    if(vkCreatePipelineLayout(c->device,&li,NULL,&p->opaque_visibility_layout)!=VK_SUCCESS)goto fail;
    const uint32_t *opaque_code[]={rt_visibility_opaque_sun_spv,rt_visibility_opaque_ao_spv};
    size_t opaque_bytes[]={sizeof rt_visibility_opaque_sun_spv,sizeof rt_visibility_opaque_ao_spv};
    for(unsigned i=0;i<2;i++) {
        mi.pCode=opaque_code[i];mi.codeSize=opaque_bytes[i];
        if(vkCreateShaderModule(c->device,&mi,NULL,&module)!=VK_SUCCESS)goto fail;
        pi.layout=p->opaque_visibility_layout;pi.stage.module=module;
        result=vkCreateComputePipelines(c->device,VK_NULL_HANDLE,1,&pi,NULL,p->opaque_visibility_pipeline+i);
        vkDestroyShaderModule(c->device,module,NULL);if(result!=VK_SUCCESS)goto fail;
    }
    return p;
fail: vk_rt_hybrid_destroy(p);return NULL;
}
static HybridDescriptors *allocate_descriptors(VkRtHybrid *p) {
    plat_mutex_lock(&p->descriptor_lock);
    HybridDescriptors *d=p->available;if (d) p->available=d->next;
    plat_mutex_unlock(&p->descriptor_lock);
    if (d) {
        if (vkResetDescriptorPool(d->device,d->pool,0)!=VK_SUCCESS) { release_descriptors(d);return NULL; }
    } else {
    d=calloc(1,sizeof *d);if (!d) return NULL;d->device=p->c->device;d->owner=p;
    VkDescriptorPoolSize sizes[]={{VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,1},{VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,10},
        {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,p->texture_capacity>10?p->texture_capacity:10},{VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,3},
        {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC,1}};
    VkDescriptorPoolCreateInfo ci={.sType=VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,.maxSets=2,.poolSizeCount=5,.pPoolSizes=sizes};
    if (vkCreateDescriptorPool(d->device,&ci,NULL,&d->pool)!=VK_SUCCESS) { free(d);return NULL; }
    __atomic_add_fetch(&p->descriptor_pools,1,__ATOMIC_RELAXED);
    }
    return d;
}
// These passes bind one descriptor per binding. Samples, lights and tiles
// change push constants or buffer contents, not the descriptor identity.
// Share immutable sets only within the same completion fence. Never update
// a set while earlier recorded commands can still read it.
static int cached_descriptors(VkRtHybrid *p,uint64_t fence,VkDescriptorSetLayout layout,
    VkWriteDescriptorSet *writes,uint32_t count,VkDescriptorSet *set) {
    if (count>17) return 0;
    HybridDescriptorKey key;memset(&key,0,sizeof key);key.layout=layout;key.count=count;
    for (uint32_t i=0;i<count;i++) {
        const VkWriteDescriptorSet *w=writes+i;
        if (w->descriptorCount!=1 || w->dstArrayElement) return 0;
        key.writes[i].binding=w->dstBinding;key.writes[i].type=w->descriptorType;
        VkDescSlot *v=&key.writes[i].value;
        switch (w->descriptorType) {
        case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC:
            if (w->pNext || !w->pBufferInfo) return 0;
            v->buffer.buffer=w->pBufferInfo->buffer;v->buffer.offset=w->pBufferInfo->offset;v->buffer.range=w->pBufferInfo->range;break;
        case VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:
            if (w->pNext || !w->pImageInfo) return 0;
            v->image.sampler=w->pImageInfo->sampler;v->image.imageView=w->pImageInfo->imageView;v->image.imageLayout=w->pImageInfo->imageLayout;break;
        case VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR: {
            const VkWriteDescriptorSetAccelerationStructureKHR *as=w->pNext;
            if (!as || as->sType!=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR ||
                as->pNext || as->accelerationStructureCount!=1 || !as->pAccelerationStructures) return 0;
            v->w[0]=(uint64_t)(uintptr_t)*as->pAccelerationStructures;break;
        }
        default:return 0;
        }
    }
    uint32_t hash=2166136261u;
    for (size_t i=0;i<sizeof key;i++) hash=(hash^((const unsigned char*)&key)[i])*16777619u;
    uint32_t bucket=hash%64;
    __atomic_add_fetch(&p->descriptor_requests,1,__ATOMIC_RELAXED);
    if (fence) {
        plat_mutex_lock(&p->descriptor_lock);
        for (HybridDescriptors *d=p->descriptor_cache[bucket];d;d=d->cache_next)
            if (d->fence==fence && !memcmp(&d->key,&key,sizeof key)) {
                *set=d->set;__atomic_add_fetch(&p->descriptor_hits,1,__ATOMIC_RELAXED);
                plat_mutex_unlock(&p->descriptor_lock);return 1;
            }
        plat_mutex_unlock(&p->descriptor_lock);
    }
    HybridDescriptors *d=allocate_descriptors(p);if (!d) return 0;
    VkDescriptorSetAllocateInfo ai={.sType=VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .descriptorPool=d->pool,.descriptorSetCount=1,.pSetLayouts=&layout};
    if (vkAllocateDescriptorSets(d->device,&ai,&d->set)!=VK_SUCCESS) { release_descriptors(d);return 0; }
    for (uint32_t i=0;i<count;i++) writes[i].dstSet=d->set;
    vkUpdateDescriptorSets(d->device,count,writes,0,NULL);*set=d->set;
    if (fence) {
        d->key=key;d->fence=fence;d->bucket=bucket;d->cached=1;
        plat_mutex_lock(&p->descriptor_lock);d->cache_next=p->descriptor_cache[bucket];p->descriptor_cache[bucket]=d;plat_mutex_unlock(&p->descriptor_lock);
        vk_completion_add(fence,recycle_descriptors,d);
    } else { d->next=p->retained;p->retained=d; }
    return 1;
}
int vk_rt_hybrid_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,const VkRtHybridBindings *b,const RtHybridSettings *settings) {
    if (!p || !cb || !b || !settings || !b->scene || !b->receiver_count || !b->textures ||
        b->texture_count!=p->texture_capacity || b->receiver_count>(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*64) return 0;
    if (!isfinite(settings->rays[0]) || settings->rays[0]<=0.001f || !isfinite(settings->rays[1]) || settings->rays[1]<=0 ||
        !isfinite(settings->rays[2]) || settings->rays[2]<0 || settings->samples[3]&~31u) return 0;
    for (unsigned i=0;i<3;i++) if (!isfinite(settings->environment[i]) || settings->environment[i]<0 ||
        !isfinite(settings->coverage[i]) || settings->coverage[i]<0) return 0;
    if (settings->coverage[1]>1) return 0;
    for (unsigned i=0;i<8;i++) if (!b->buffers[i].buffer || !b->buffers[i].range ||
        b->buffers[i].range>p->c->props.limits.maxStorageBufferRange ||
        b->buffers[i].offset%p->c->props.limits.minStorageBufferOffsetAlignment) return 0;
    if (b->buffers[6].range!=(uint64_t)b->receiver_count*sizeof(RtHybridReceiver) ||
        b->buffers[7].range<(uint64_t)b->receiver_count*sizeof(RtHybridResult)) return 0;
    HybridDescriptors *d=allocate_descriptors(p);if (!d) return 0;
    VkDescriptorSet sets[2];
    VkDescriptorSetAllocateInfo ai={.sType=VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,.descriptorPool=d->pool,.descriptorSetCount=2,.pSetLayouts=p->sets};
    if (vkAllocateDescriptorSets(d->device,&ai,sets)!=VK_SUCCESS) { release_descriptors(d);return 0; }
    VkWriteDescriptorSetAccelerationStructureKHR as={.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR,
        .accelerationStructureCount=1,.pAccelerationStructures=&b->scene};
    VkWriteDescriptorSet w[10]={{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.pNext=&as,.dstSet=sets[0],.dstBinding=0,
        .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR}};
    for (unsigned i=1;i<9;i++) w[i]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstSet=sets[0],.dstBinding=i,
        .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,.pBufferInfo=b->buffers+i-1};
    w[9]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstSet=sets[1],.dstBinding=0,
        .descriptorCount=b->texture_count,.descriptorType=VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,.pImageInfo=b->textures};
    vkUpdateDescriptorSets(d->device,10,w,0,NULL);
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
        .dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT|VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(cb,&dep);
    vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->pipeline);
    vkCmdBindDescriptorSets(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->layout,0,2,sets,0,NULL);
    vkCmdPushConstants(cb,p->layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof *settings,settings);
    vkCmdDispatch(cb,(b->receiver_count+63)/64,1,1);
    memory.srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;memory.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT;
    vkCmdPipelineBarrier2(cb,&dep);
    if (fence) vk_completion_add(fence,recycle_descriptors,d);
    else { d->next=p->retained;p->retained=d; } // offline uploads: retain until explicit pipeline destruction
    return 1;
}


static int native_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    const VkRtHybridNativeBindings *b,const RtHybridNativeParameters *parameters,int compose,uint32_t parameter_bytes,
    const VkDescriptorImageInfo *guides) {
    if(b && b->work.buffer && (b->work.range<16 || b->work.offset%4))return 0;
    if (!p || !cb || !b || !parameters || compose<0 || compose>8 || (compose==8)!=(guides!=NULL)) return 0;
    uint32_t count=parameters->tile[1],width=parameters->tile[2],height=parameters->tile[3];
    uint64_t pixels=(uint64_t)width*height;
    if (!width || !height || !count || pixels>UINT32_MAX || (compose!=6 && compose!=5 && (parameters->tile[0]>(parameters->tile[0]>=pixels?2*pixels:pixels) || count>(parameters->tile[0]>=pixels?2*pixels:pixels)-parameters->tile[0])) ||
        count>(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*64) return 0;
    const float *values=(const float*)parameters;
    for (unsigned i=0;i<24;i++) if (!isfinite(values[i])) return 0;
    if (!(parameters->material[0]>0) || parameters->fog[2]<0 || parameters->fog[3]<0 || parameters->fog[3]>1) return 0;
    for (unsigned i=0;i<10;i++) if (!b->images[i].imageView || (i<9 && !b->images[i].sampler)) return 0;
    const VkDescriptorBufferInfo buffers[4]={b->receivers,b->results,b->coverage.buffer?b->coverage:p->default_coverage,
        b->pixel_map.buffer?b->pixel_map:p->default_coverage};
    if (buffers[2].range<48 || buffers[2].range>p->c->props.limits.maxStorageBufferRange ||
        buffers[2].offset%p->c->props.limits.minStorageBufferOffsetAlignment) return 0;
    for (unsigned i=0;i<2;i++) if (!buffers[i].buffer || buffers[i].offset%p->c->props.limits.minStorageBufferOffsetAlignment ||
        buffers[i].range>p->c->props.limits.maxStorageBufferRange ||
        (compose!=5 && compose!=6 && buffers[i].range!=(uint64_t)count*(i?sizeof(RtHybridResult):sizeof(RtHybridReceiver)))) return 0;
    if (!buffers[3].buffer || buffers[3].range<8 || buffers[3].range>p->c->props.limits.maxStorageBufferRange ||
        buffers[3].offset%p->c->props.limits.minStorageBufferOffsetAlignment ||
        (compose==5 && (!b->pixel_map.buffer || buffers[3].range<8+pixels*4*((parameters->tile[0]&1)?2:1)))) return 0;
    VkDescriptorSet set=VK_NULL_HANDLE; // assigned after the immutable descriptor key is built
    VkDescriptorImageInfo flags=b->flags.imageView?b->flags:b->images[1];
    VkWriteDescriptorSet writes[17];
    for (unsigned i=0;i<15;i++) writes[i]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstSet=set,
        .dstBinding=i,.descriptorCount=1,.descriptorType=(i<9 || i==13)?VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
        i==9?VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,
        .pImageInfo=i<10?b->images+i:i==13?&flags:NULL,.pBufferInfo=i==14?buffers+3:i>=10 && i<13?buffers+i-10:NULL};
    int panels=!guides && b->panel_scene && b->panels.buffer;
    VkWriteDescriptorSetAccelerationStructureKHR as={.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR,
        .accelerationStructureCount=1,.pAccelerationStructures=&b->panel_scene};
    if (panels) {
        writes[15]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=15,
            .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,.pBufferInfo=&b->panels};
        writes[16]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=16,
            .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,.pNext=&as};
    } else if (guides) {
        for (uint32_t i=0;i<2;i++) writes[15+i]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
            .dstBinding=15+i,.descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,.pImageInfo=&guides[i+1]};
    }
    VkPipelineLayout layout=guides?p->guide_layout:p->native_layout;
    if (!cached_descriptors(p,fence,guides?p->guide_set:p->native_set,writes,(panels||guides)?17:15,&set)) return 0;
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
        .dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT};
    VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    if (panels) memory.dstAccessMask|=VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR;
    if(b->work.buffer){memory.dstStageMask|=VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;memory.dstAccessMask|=VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT;}
    vkCmdPipelineBarrier2(cb,&dependency);
    vkCmdBindDescriptorSets(cb,VK_PIPELINE_BIND_POINT_COMPUTE,layout,0,1,&set,0,NULL);
    vkCmdPushConstants(cb,layout,VK_SHADER_STAGE_COMPUTE_BIT,0,parameter_bytes,parameters);
    // Both checkerboard phases read the same full-resolution G-buffer. Build
    // the grid before compaction, outside the replayed tile commands (all
    // replays push a tile start of zero). Linear draws use the first tile.
    if (panels && (compose==5 || (compose==0 && !b->pixel_map.buffer && !parameters->tile[0]))) {
        vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->native_pipelines[9]);
        vkCmdDispatch(cb,(width+23)/24,(height+23)/24,1);
        vkCmdPipelineBarrier2(cb,&dependency);
        vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->native_pipelines[11]);
        vkCmdDispatch(cb,(width+191)/192,(height+191)/192,1);
        vkCmdPipelineBarrier2(cb,&dependency);
    }
    vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->native_pipelines[panels && compose==1?10:compose]);
    if(b->work.buffer && compose!=5 && compose!=6)vkCmdDispatchIndirect(cb,b->work.buffer,b->work.offset);
    else vkCmdDispatch(cb,(count+63)/64,1,1);
    memory.srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;memory.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT;
    vkCmdPipelineBarrier2(cb,&dependency);

    return 1;
}
int vk_rt_hybrid_native_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    const VkRtHybridNativeBindings *b,const RtHybridNativeParameters *parameters,int compose) {
    if (compose!=0 && compose!=1 && compose!=5 && compose!=6) return 0;return native_record(p,cb,fence,b,parameters,compose,sizeof *parameters,NULL);
}
int vk_rt_hybrid_emission_work_record(VkRtHybrid *p,VkCommandBuffer cb,const RtNativeEmissionParameters *pc,const VkDescriptorBufferInfo *work) {
    if(work && (!pc || !pc->work || !work->buffer || work->range<16 || work->offset%4))return 0;
    if (!p || !cb || !pc || !pc->count || !pc->samples || pc->stage>1 ||
        (pc->stage==0 && (!pc->emitter_count || !pc->total_triangles || !pc->emitters || pc->emitters%16)) ||
        pc->count>(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*64) return 0;
    const uint64_t addresses[]={pc->receivers,pc->rays,pc->hits,pc->materials,pc->results};
    for (unsigned i=0;i<5;i++) if (!addresses[i] || addresses[i]%16) return 0;
    if (pc->layers && (pc->layers%16 || !pc->layer_capacity || !pc->geometry || pc->geometry%16 || !pc->geometry_count)) return 0;
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
        .dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    if(work){memory.dstStageMask|=VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;memory.dstAccessMask|=VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT;}
    vkCmdPipelineBarrier2(cb,&dep);vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->emission_pipeline);
    vkCmdPushConstants(cb,p->emission_layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof *pc,pc);
    if(work)vkCmdDispatchIndirect(cb,work->buffer,work->offset);else vkCmdDispatch(cb,(pc->count+63)/64,1,1);
    memory.srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;memory.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT;
    vkCmdPipelineBarrier2(cb,&dep);return 1;
}
int vk_rt_hybrid_emission_record(VkRtHybrid *p,VkCommandBuffer cb,const RtNativeEmissionParameters *pc) {
    return vk_rt_hybrid_emission_work_record(p,cb,pc,NULL);
}
// Decode receivers and write DLSS Ray Reconstruction guides together:
// diffuse albedo, specular albedo, normal
// with roughness. state 2: the images are new (undefined layout); 1: first
// use this frame; both clear them first, so pixels no lighting draw covers
// (the sky) read as zero.
int vk_rt_hybrid_guides_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    const VkRtHybridNativeBindings *b,const RtHybridNativeParameters *parameters,
    const VkDescriptorImageInfo views[3],const VkImage images[3],int state) {
    if (!p || !cb || !b || !parameters || !views || !images) return 0;
    for (unsigned i=0;i<3;i++) if (!views[i].imageView || (state && !images[i])) return 0;
    if (state) {
        VkImageMemoryBarrier2 ib[3];
        for (unsigned i=0;i<3;i++) ib[i]=(VkImageMemoryBarrier2){.sType=VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
            .srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.srcAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT,
            .dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT,
            .oldLayout=state==2?VK_IMAGE_LAYOUT_UNDEFINED:VK_IMAGE_LAYOUT_GENERAL,.newLayout=VK_IMAGE_LAYOUT_GENERAL,
            .srcQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,.dstQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,.image=images[i],
            .subresourceRange={VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,1}};
        VkDependencyInfo di={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.imageMemoryBarrierCount=3,.pImageMemoryBarriers=ib};
        vkCmdPipelineBarrier2(cb,&di);
        VkClearColorValue zero={{0,0,0,0}};VkImageSubresourceRange all={VK_IMAGE_ASPECT_COLOR_BIT,0,1,0,1};
        for (unsigned i=0;i<3;i++) vkCmdClearColorImage(cb,images[i],VK_IMAGE_LAYOUT_GENERAL,&zero,1,&all);
    }
    VkRtHybridNativeBindings bindings=*b;
    bindings.images[9]=views[0];
    return native_record(p,cb,fence,&bindings,parameters,8,sizeof *parameters,views);
}
int vk_rt_hybrid_bloom_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    const VkRtHybridNativeBindings *b,const RtHybridNativeParameters *parameters) {
    if (!b || !parameters || !b->bloom[0].imageView || !b->bloom[1].imageView) return 0;
    VkRtHybridNativeBindings bindings=*b;RtHybridNativeParameters pc=*parameters;
    memcpy(bindings.images+8,b->bloom,sizeof b->bloom);
    for (unsigned i=0;i<3;i++) { if (!isfinite(b->bloom_weights[i])) return 0;pc.projection[i]=b->bloom_weights[i]; }
    // Bloom uses xyz as luminance weights and does not reconstruct position.
    pc.projection[3]=b->panel_scene?1.0f:0.0f;
    return native_record(p,cb,fence,&bindings,&pc,3,sizeof pc,NULL);
}
int vk_rt_hybrid_rays_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    const VkRtHybridNativeBindings *b,const RtNativeRayParameters *parameters) {
    if (!parameters || !parameters->rays || parameters->rays%16 || (parameters->effect&255)>1 || ((parameters->effect>>8)&255)>3 || parameters->effect>>18) return 0;
    return native_record(p,cb,fence,b,&parameters->native,2,sizeof *parameters,NULL);
}

// Path-traced lighting: blends a tile's new results with the reprojected
// history. parameters->rays is the address of the history header
// (rt_native_accumulate.comp), written before the tile runs.
int vk_rt_hybrid_accumulate_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    const VkRtHybridNativeBindings *b,const RtNativeRayParameters *parameters) {
    if (!parameters || !parameters->rays || parameters->rays%16) return 0;
    return native_record(p,cb,fence,b,&parameters->native,7,sizeof *parameters,NULL);
}
int vk_rt_hybrid_direct_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    const VkRtHybridNativeBindings *b,const RtNativeRayParameters *parameters) {
    if (!parameters || !parameters->rays || parameters->rays%16 || (parameters->effect&255)>1) return 0;
    return native_record(p,cb,fence,b,&parameters->native,4,sizeof *parameters,NULL);
}

static int gather_vertices_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    const VkDescriptorBufferInfo buffers[3],uint32_t hits,uint64_t vertex_outputs,
    const VkDescriptorBufferInfo *work,uint64_t work_address) {
    if (work && (!work->buffer || work->range<16 || work->offset%4 || !work_address || work_address%16)) return 0;
    if (!p || !cb || !buffers || !hits || hits>UINT32_MAX/4 ||
        hits>(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*16) return 0;
    for (unsigned i=0;i<3;i++) if (!buffers[i].buffer || !buffers[i].range ||
        buffers[i].range>p->c->props.limits.maxStorageBufferRange ||
        buffers[i].offset%p->c->props.limits.minStorageBufferOffsetAlignment) return 0;
    if (buffers[0].range%sizeof(RtMaterialGeometry) || buffers[1].range!=(uint64_t)hits*sizeof(RtMaterialHit) ||
        buffers[2].range!=(uint64_t)hits*4*sizeof(RtMaterialInput)) return 0;
    VkDescriptorSet set=VK_NULL_HANDLE; // assigned after the immutable descriptor key is built
    VkWriteDescriptorSet writes[3];
    for (unsigned i=0;i<3;i++) writes[i]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstSet=set,
        .dstBinding=i,.descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,.pBufferInfo=buffers+i};
    if (!cached_descriptors(p,fence,p->gather_set,writes,3,&set)) return 0;
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
        .dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT};
    VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    if (work) {
        memory.dstStageMask|=VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;
        memory.dstAccessMask|=VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT;
    }
    vkCmdPipelineBarrier2(cb,&dependency);
    vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->gather_pipeline);
    vkCmdBindDescriptorSets(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->gather_layout,0,1,&set,0,NULL);
    struct { uint32_t count,reserved;uint64_t outputs,work; } pc={hits,0,vertex_outputs,work?work_address:0};
    vkCmdPushConstants(cb,p->gather_layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof pc,&pc);
    if (work) vkCmdDispatchIndirect(cb,work->buffer,work->offset);
    else vkCmdDispatch(cb,(hits+15)/16,1,1);
    memory.srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;memory.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT;
    vkCmdPipelineBarrier2(cb,&dependency);

    return 1;
}

int vk_rt_hybrid_gather_vertices_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    const VkDescriptorBufferInfo buffers[3],uint32_t hits,uint64_t vertex_outputs) {
    return gather_vertices_record(p,cb,fence,buffers,hits,vertex_outputs,NULL,0);
}
int vk_rt_hybrid_gather_compact_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    const VkDescriptorBufferInfo buffers[3],uint32_t hits,uint64_t vertex_outputs,
    const VkDescriptorBufferInfo *work,uint64_t work_address) {
    if (!work) return 0;
    return gather_vertices_record(p,cb,fence,buffers,hits,vertex_outputs,work,work_address);
}

int vk_rt_hybrid_queue_work_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    VkAccelerationStructureKHR scene,const RtRayQueueParameters *parameters,const VkDescriptorBufferInfo *work) {
    if(work && (!parameters || !work->buffer || work->offset%4 || work->range<16 || (!parameters->work && (!(parameters->candidate_reserved&RT_RAY_QUEUE_GPU_WORK) || !parameters->resolved_materials))))return 0;
    if (!p || !cb || !scene || !parameters || !parameters->count || !parameters->material_count ||
        (parameters->stage>5 && parameters->stage!=7 && parameters->stage!=9) ||
        ((parameters->candidate_reserved&RT_RAY_QUEUE_DIRECT_COLOUR) &&
         (parameters->stage!=0 || (parameters->candidate_reserved&RT_RAY_QUEUE_VISIBILITY) ||
          !parameters->materials || parameters->materials%16 || !parameters->resolved_materials ||
          parameters->resolved_materials%8 || parameters->layer_reserved<parameters->count ||
          parameters->work_reserved>=parameters->material_count)) ||
        (parameters->stage==9 && (!parameters->materials || parameters->materials%16 ||
          !parameters->resolved_materials || parameters->resolved_materials%8 || parameters->layer_reserved<parameters->count)) ||
        (parameters->stage==7 && (!parameters->materials || parameters->materials%16 || !parameters->candidates ||
          !parameters->layer_reserved || parameters->layer_reserved>parameters->material_count || !parameters->geometry_count ||
          parameters->geometry_count>(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*8)) ||
        (parameters->stage==5 && (!parameters->materials || parameters->materials%16 ||
        !parameters->candidates || parameters->layer_reserved>=parameters->material_count || !parameters->geometry_count ||
        parameters->geometry_count>(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*8)) ||
        (parameters->stage==4 && (!parameters->materials || parameters->materials%16 ||
        !parameters->resolved_materials || parameters->resolved_materials%16)) ||
        parameters->count>(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*64 ||
        parameters->material_count>(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*64 ||
        !parameters->mask || parameters->mask>255 ||
        (parameters->candidates && (parameters->candidates%4 ||
         parameters->candidate_words<((parameters->candidate_reserved&RT_RAY_QUEUE_SPARSE_CANDIDATES)?1u:parameters->material_count/32u+(parameters->material_count%32u!=0))))) return 0;
    const uint64_t addresses[]={parameters->rays,parameters->instances,parameters->draws,parameters->results,parameters->batches,parameters->hits};
    for (unsigned i=0;i<6;i++) if (!addresses[i] || addresses[i]%16) return 0;
    VkDescriptorSet set=VK_NULL_HANDLE; // assigned after the immutable descriptor key is built
    VkWriteDescriptorSetAccelerationStructureKHR as={.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR,
        .accelerationStructureCount=1,.pAccelerationStructures=&scene};
    VkWriteDescriptorSet write={.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.pNext=&as,.dstSet=set,.dstBinding=0,
        .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR};
    if (!cached_descriptors(p,fence,p->queue_set,&write,1,&set)) return 0;
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
        .dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT|VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    if(work){memory.dstStageMask|=VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;memory.dstAccessMask|=VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT;}
    vkCmdPipelineBarrier2(cb,&dep);
    vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->queue_pipeline);
    vkCmdBindDescriptorSets(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->queue_layout,0,1,&set,0,NULL);
    RtRayQueueParameters pc=*parameters;
    uint32_t first=parameters->stage==4?4:0,last=parameters->stage==4?5:4;
    if (first==0 && (pc.candidate_reserved&RT_RAY_QUEUE_VISIBILITY)) last=2;
    if (pc.candidate_reserved&(RT_RAY_QUEUE_DIRECT_COLOUR|RT_RAY_QUEUE_INDEXED_COLOUR)) last=2;
    if (parameters->stage==5) { first=5;last=7; }
    if (parameters->stage==7) { first=7;last=9; }
    if (parameters->stage==9) { first=0;last=7; }
    static const uint32_t colour_stages[]={9,11,12,13,14,15,10};
    for (uint32_t step=first;step<last;step++) {
        pc.stage=parameters->stage==9?colour_stages[step]:step;
        uint32_t count=(pc.stage==9 || pc.stage==11 || pc.stage==12 || pc.stage==14 || pc.stage==15)?pc.material_count:
            pc.stage==13?1:pc.stage==7?pc.layer_reserved:pc.stage==0?pc.material_count:(pc.stage==2 || pc.stage==5)?1:pc.count;
        vkCmdPushConstants(cb,p->queue_layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof pc,&pc);
        if(work && pc.work_scale<=1 && (pc.stage==1 || pc.stage==3 || pc.stage==4 || pc.stage==6 || pc.stage==8 || pc.stage==10))
            vkCmdDispatchIndirect(cb,work->buffer,work->offset);
        else vkCmdDispatch(cb,(count+63)/64,1,1);
        memory.srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;memory.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT;
        memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT;
        if (step+1<last) {
            // The queue graph only consumes shader storage and indirect counts
            // until its final export. Avoid global graphics/transfer ordering
            // between its reset, trace, prefix and scatter operations.
            memory.dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT|VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;
            memory.dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT|VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT;
        }
        vkCmdPipelineBarrier2(cb,&dep);
    }

    return 1;
}

int vk_rt_hybrid_queue_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    VkAccelerationStructureKHR scene,const RtRayQueueParameters *parameters) {
    return vk_rt_hybrid_queue_work_record(p,cb,fence,scene,parameters,NULL);
}

int vk_rt_hybrid_bounce_work_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    VkAccelerationStructureKHR scene,const VkDescriptorImageInfo *environment,const RtNativeBounceParameters *parameters,const VkDescriptorBufferInfo *work) {
    if(work && (!parameters || !parameters->work || !work->buffer || work->range<16 || work->offset%4))return 0;
    if (!p || !cb || !scene || !environment || !environment->imageView || !environment->sampler || !parameters ||
        !parameters->count || !parameters->samples || parameters->effect>9 ||
        (parameters->effect>=3 && parameters->effect<=8 && parameters->samples>parameters->light_count) ||
        parameters->count>(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*64) return 0;
    const uint64_t addresses[]={parameters->receivers,parameters->rays,parameters->hits,parameters->materials,parameters->results,parameters->lights};
    for (unsigned i=0;i<6;i++) if (!addresses[i] || addresses[i]%16) return 0;
    VkDescriptorSet set=VK_NULL_HANDLE; // assigned after the immutable descriptor key is built
    VkWriteDescriptorSetAccelerationStructureKHR as={.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR,
        .accelerationStructureCount=1,.pAccelerationStructures=&scene};
    VkWriteDescriptorSet writes[]={{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.pNext=&as,.dstSet=set,.dstBinding=0,
        .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR},
        {.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstSet=set,.dstBinding=1,.descriptorCount=1,
        .descriptorType=VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,.pImageInfo=environment}};
    if (!cached_descriptors(p,fence,p->bounce_set,writes,2,&set)) return 0;
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
        .dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT|VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    if(work){memory.dstStageMask|=VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;memory.dstAccessMask|=VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT;}
    vkCmdPipelineBarrier2(cb,&dep);vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->bounce_pipeline);
    vkCmdBindDescriptorSets(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->bounce_layout,0,1,&set,0,NULL);
    vkCmdPushConstants(cb,p->bounce_layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof *parameters,parameters);
    if(work && parameters->work_scale<=1)vkCmdDispatchIndirect(cb,work->buffer,work->offset);
    else vkCmdDispatch(cb,(parameters->count+63)/64,1,1);
    memory.srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;memory.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT;
    vkCmdPipelineBarrier2(cb,&dep);

    return 1;
}

// Sky capture (rt_hybrid_sky.comp): images are the G-buffer's packed depth and the finished scene, both sampled.
int vk_rt_hybrid_sky_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,const VkDescriptorImageInfo images[2],
    const RtSkyCaptureParameters *parameters) {
    if (!p || !cb || !images || !parameters || !parameters->sky || parameters->sky%16 || !parameters->grid[0] || !parameters->grid[1]) return 0;
    for (unsigned i=0;i<2;i++) if (!images[i].imageView || !images[i].sampler) return 0;
    VkDescriptorSet set=VK_NULL_HANDLE;VkWriteDescriptorSet writes[2];
    for (unsigned i=0;i<2;i++) writes[i]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstSet=set,.dstBinding=i,
        .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,.pImageInfo=images+i};
    if (!cached_descriptors(p,fence,p->sky_set,writes,2,&set)) return 0;
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
        .dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(cb,&dep);vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->sky_pipeline);
    vkCmdBindDescriptorSets(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->sky_layout,0,1,&set,0,NULL);
    vkCmdPushConstants(cb,p->sky_layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof *parameters,parameters);
    vkCmdDispatch(cb,(parameters->grid[0]+7)/8,(parameters->grid[1]+7)/8,1);
    memory.srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;memory.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT;
    vkCmdPipelineBarrier2(cb,&dep);
    return 1;
}

int vk_rt_hybrid_bounce_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    VkAccelerationStructureKHR scene,const VkDescriptorImageInfo *environment,const RtNativeBounceParameters *parameters) {
    return vk_rt_hybrid_bounce_work_record(p,cb,fence,scene,environment,parameters,NULL);
}

int vk_rt_hybrid_visibility_work_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    const VkDescriptorImageInfo images[3],const VkDescriptorBufferInfo *parameters,uint32_t effect,uint32_t count,
    VkAccelerationStructureKHR scene,const VkDescriptorBufferInfo *work) {
    if(work && (!work->buffer || work->offset%4 || work->range<16 || scene))return 0;
    if (!p || !cb || !images || !parameters || effect>1 || !count ||
        count>(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*64 || !parameters->buffer ||
        parameters->range<sizeof(RtVisibilityParameters) || parameters->range>p->c->props.limits.maxStorageBufferRange ||
        parameters->offset>UINT32_MAX || parameters->offset%p->c->props.limits.minStorageBufferOffsetAlignment) return 0;
    for (unsigned i=0;i<3;i++) if (!images[i].imageView || (i<2 && !images[i].sampler) ||
        (i==2 && images[i].imageLayout!=VK_IMAGE_LAYOUT_GENERAL)) return 0;
    VkDescriptorSet set=VK_NULL_HANDLE; // assigned after the immutable descriptor key is built
    VkWriteDescriptorSet writes[5];
    VkDescriptorSetLayout set_layout=scene?p->opaque_visibility_set:p->visibility_set;
    VkPipelineLayout layout=scene?p->opaque_visibility_layout:p->visibility_layout;
    VkPipeline pipeline=scene?p->opaque_visibility_pipeline[effect]:p->visibility_pipeline[effect];
    for (unsigned i=0;i<3;i++) writes[i]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstSet=set,
        .dstBinding=i,.descriptorCount=1,.descriptorType=i<2?VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,
        .pImageInfo=images+i};
    uint32_t parameter_offset=(uint32_t)parameters->offset;
    VkDescriptorBufferInfo parameter_base=*parameters;parameter_base.offset=0;
    writes[3]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstSet=set,.dstBinding=3,.descriptorCount=1,
        .descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC,.pBufferInfo=&parameter_base};
    VkWriteDescriptorSetAccelerationStructureKHR as={.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR,
        .accelerationStructureCount=1,.pAccelerationStructures=&scene};
    if(scene)writes[4]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.pNext=&as,.dstBinding=4,
        .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR};
    if (!cached_descriptors(p,fence,set_layout,writes,scene?5:4,&set)) return 0;
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
        .dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    if(work){memory.dstStageMask|=VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;memory.dstAccessMask|=VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT;}
    vkCmdPipelineBarrier2(cb,&dep);vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,pipeline);
    vkCmdBindDescriptorSets(cb,VK_PIPELINE_BIND_POINT_COMPUTE,layout,0,1,&set,1,&parameter_offset);
    if(work)vkCmdDispatchIndirect(cb,work->buffer,work->offset);else vkCmdDispatch(cb,(count+63)/64,1,1);
    memory.srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;memory.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT;
    vkCmdPipelineBarrier2(cb,&dep);
    return 1;
}

int vk_rt_hybrid_visibility_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    const VkDescriptorImageInfo images[3],const VkDescriptorBufferInfo *parameters,uint32_t effect,uint32_t count) {
    return vk_rt_hybrid_visibility_work_record(p,cb,fence,images,parameters,effect,count,VK_NULL_HANDLE,NULL);
}

static int vertex_fetch_record(VkRtHybrid *p,VkCommandBuffer cb,const RtVertexFetchParameters *parameters,int segments) {
    if (!p || !cb || !parameters || !parameters->source || parameters->source%8 ||
        !parameters->destination || parameters->destination%16 || !parameters->count ||
        parameters->count>UINT32_MAX-parameters->first ||
        (!segments && parameters->count>(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*64)) return 0;
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
        .dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(cb,&dep);vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,segments?p->vertex_segments_pipeline:p->vertex_fetch_pipeline);
    vkCmdPushConstants(cb,p->vertex_fetch_layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof *parameters,parameters);
    vkCmdDispatch(cb,segments?1:(parameters->count+63)/64,1,1);
    memory.srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;memory.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT;
    vkCmdPipelineBarrier2(cb,&dep);return 1;
}
int vk_rt_hybrid_vertex_fetch_record(VkRtHybrid *p,VkCommandBuffer cb,const RtVertexFetchParameters *parameters) {
    return vertex_fetch_record(p,cb,parameters,0);
}
int vk_rt_hybrid_vertex_segments_record(VkRtHybrid *p,VkCommandBuffer cb,const RtVertexFetchParameters *parameters) {
    return vertex_fetch_record(p,cb,parameters,1);
}

int vk_rt_hybrid_gather_record(VkRtHybrid *p,VkCommandBuffer cb,uint64_t fence,
    const VkDescriptorBufferInfo buffers[3],uint32_t hits) {
    return vk_rt_hybrid_gather_vertices_record(p,cb,fence,buffers,hits,0);
}
int vk_rt_hybrid_hit_vertices_record(VkRtHybrid *p,VkCommandBuffer cb,const RtHitVertexParameters *pc) {
    if (!p || !cb || !pc || !pc->count || pc->count>UINT32_MAX/3 || !pc->geometry_count || !pc->batches) return 0;
    const uint64_t addresses[]={pc->geometry,pc->hits,pc->inputs,pc->commands,pc->vertex_commands};
    for (unsigned i=0;i<5;i++) if (!addresses[i] || addresses[i]%16) return 0;
    uint64_t count=(uint64_t)pc->count*3;if (pc->batches>count) count=pc->batches;
    if (count>(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*64) return 0;
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
        .dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(cb,&dep);vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->hit_vertices_pipeline);
    vkCmdPushConstants(cb,p->hit_vertices_layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof *pc,pc);
    vkCmdDispatch(cb,(uint32_t)((count+63)/64),1,1);
    memory.srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;memory.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT;
    vkCmdPipelineBarrier2(cb,&dep);return 1;
}
