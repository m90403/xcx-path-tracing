#include "vk_rt_material.h"
#include "vk_rt_reserve.h"
#include "rt_material_traversal.h"
#include "rt_resource_table.h"
#include "rt_generated_commands.h"
#include "platform/platform.h"
#include "vk_rt_preparation.h"
#include "host.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "cfg.h"
// Every getenv below names a start-up switch by a string literal.
#define getenv cfg_env
typedef struct MaterialDescriptors MaterialDescriptors;
struct VkRtMaterialTableResources { VkCtx *c;VkBuffer buffer;VmaAllocation allocation; };
// Common typed tables follow the inspected Remix bindless layout architecture.
// These are descriptor page dimensions, not material/scene limits. Unsupported
// shapes use the original evaluator; full pages continue in additional pages.
enum { COMMON_SLOTS=16,COMMON_TYPES=8,COMMON_BINDINGS=COMMON_SLOTS*COMMON_TYPES,COMMON_ROWS=4096 };
typedef struct GeneratedProgramCache {
    RtGeneratedCommands owner;uint32_t references,count;VkPipeline *pipelines;
    VkRtMaterial **members;uint64_t last_fence;
    RtGeneratedBank *bank;PlatMutex publish_lock;struct GeneratedProgramCache *next;
} GeneratedProgramCache;
// Single compiler-worker ownership; anchors are released after worker join.
static GeneratedProgramCache *program_banks;
static uint64_t material_pools,material_requests,material_reuses;
void vk_rt_material_descriptor_stats(uint64_t stats[3]) {
    stats[0]=__atomic_load_n(&material_pools,__ATOMIC_RELAXED);
    stats[1]=__atomic_load_n(&material_requests,__ATOMIC_RELAXED);
    stats[2]=__atomic_load_n(&material_reuses,__ATOMIC_RELAXED);
}
struct VkRtMaterial {
    VkCtx *c;VkDescriptorSetLayout sets[5];VkPipelineLayout layout;VkPipeline pipeline;
    RtMaterialInterface material_interface;RtVertexInterface vertex_interface;VkRtMaterialBinding *bindings;uint32_t count;
    VkDescriptorPoolSize sizes[12];uint32_t size_count;int traversal,vertex,pair;uint32_t set_count;
    VkRtMaterial *alpha,*table;uint32_t resource_capacity,vertex_group;
    uint32_t *native_slots,native_count;int common,gather;
    uint64_t shader_key;
    GeneratedProgramCache *generated_cache;uint32_t generated_index;
    RtGeneratedCommands nv_template;
    VkBuffer nv_metadata;VmaAllocation nv_allocation;VkDeviceAddress nv_address;int nv_initialized;
    PlatMutex lock;MaterialDescriptors *available,*retained,*active;
    struct KeptSets *kept; // record(): the resource sets of earlier frames, by the content of their writes
    uint32_t *native_fragment,*native_vertex;uint64_t native_fragment_words,native_vertex_words;
    nvn_hmap bank_indices;uint32_t bank_count;
    int bank_unsupported_reported;
    VkRtMaterial *colour_view; // Source-only alias, owned by this paired program.
};
// The resource descriptor sets (every set but 2, the frame's buffers) of one content, kept across frames. Measured
// at the hangar: 86 percent of the sets written named exactly the views and buffers of an earlier write, 70 to 500
// descriptors each, and writing them again was 14 percent of the replay thread on a larger view.
#define KEPT_SETS 6
typedef struct KeptSets { uint64_t hash,epoch,used;VkDescriptorPool pool;VkDescriptorSet sets[5]; } KeptSets;
uint64_t vk_descriptor_object_epoch;
static void destroy_kept_pool(void *arg) {
    struct { VkDevice device;VkDescriptorPool pool; } *gone=arg;
    vkDestroyDescriptorPool(gone->device,gone->pool,NULL);free(gone);
}
struct MaterialDescriptors {
    VkRtMaterial *owner;VkDescriptorPool pool;MaterialDescriptors *next,*active_next,*shared_next;
    VkDescriptorSet sets[5];const VkRtMaterialWrite *source;VkDescriptorBufferInfo buffers[3],parameters;
    VkAccelerationStructureKHR scene;uint64_t fence;
};
// Program pages already share immutable CPU resource tables. Keep their GPU
// descriptors shared too, instead of reserving the same bindless arrays once
// per program. Only identical layouts and submission-local resources qualify.
static PlatMutex shared_descriptor_lock;
static MaterialDescriptors *shared_descriptors;
static int shared_descriptor_layout(const VkRtMaterial *a,const VkRtMaterial *b) {
    if (!a->common || a->common!=b->common || a->c!=b->c || a->set_count!=b->set_count ||
        a->traversal!=b->traversal || a->vertex!=b->vertex || a->pair!=b->pair ||
        a->count!=b->count || a->resource_capacity!=b->resource_capacity) return 0;
    for (uint32_t i=0;i<a->count;i++) {
        const VkRtMaterialBinding *x=a->bindings+i,*y=b->bindings+i;
        if (x->set!=y->set || x->layout.binding!=y->layout.binding ||
            x->layout.descriptorType!=y->layout.descriptorType || x->layout.descriptorCount!=y->layout.descriptorCount ||
            x->layout.pImmutableSamplers || y->layout.pImmutableSamplers) return 0;
    }
    // create() gives all these layouts identical compute-stage flags, binding
    // flags, internal set 2 and push constants, independently of native code.
    return 1;
}
static void release(MaterialDescriptors *d) {
    __atomic_sub_fetch(&material_pools,1,__ATOMIC_RELAXED);
    vkDestroyDescriptorPool(d->owner->c->device,d->pool,NULL);free(d);
}
static void recycle(void *arg) {
    MaterialDescriptors *d=arg;VkRtMaterial *p=d->owner;
    plat_mutex_lock(&shared_descriptor_lock);
    MaterialDescriptors **shared=&shared_descriptors;
    while (*shared && *shared!=d) shared=&(*shared)->shared_next;
    if (*shared==d) *shared=d->shared_next;d->shared_next=NULL;
    plat_mutex_unlock(&shared_descriptor_lock);
    plat_mutex_lock(&p->lock);
    MaterialDescriptors **slot=&p->active;while (*slot && *slot!=d) slot=&(*slot)->active_next;
    if (*slot==d) *slot=d->active_next;d->active_next=NULL;
    d->next=p->available;p->available=d;plat_mutex_unlock(&p->lock);
}
static void release_generated_programs(GeneratedProgramCache *cache) {
    if (__atomic_sub_fetch(&cache->references,1,__ATOMIC_ACQ_REL)!=0)return;
    VkDevice device=cache->owner.device;
    if(cache->bank){rt_generated_bank_destroy(cache->bank);free(cache->bank);}
    else rt_generated_destroy(&cache->owner);
    for(uint32_t i=0;i<cache->count;i++)vkDestroyPipeline(device,cache->pipelines[i],NULL);
    free(cache->members);free(cache->pipelines);free(cache);
}
void vk_rt_material_destroy(VkRtMaterial *p) {
    if (!p) return;
    vk_rt_material_destroy(p->alpha);vk_rt_material_destroy(p->table);
    if (p->kept) { for (unsigned i=0;i<KEPT_SETS;i++) if (p->kept[i].pool) vkDestroyDescriptorPool(p->c->device,p->kept[i].pool,NULL);free(p->kept);p->kept=NULL; }
    while (p->available) { MaterialDescriptors *d=p->available;p->available=d->next;release(d); }
    while (p->retained) { MaterialDescriptors *d=p->retained;p->retained=d->next;release(d); }
    // The initial pipeline must remain bindable while any cohort member lives.
    if (p->generated_cache) {
        p->generated_cache->members[p->generated_index]=NULL;
        release_generated_programs(p->generated_cache);
    }
    else if (p->pipeline) vkDestroyPipeline(p->c->device,p->pipeline,NULL);
    rt_generated_destroy(&p->nv_template);
    if(p->nv_metadata)vmaDestroyBuffer(p->c->vma,p->nv_metadata,p->nv_allocation);
    if (p->layout) vkDestroyPipelineLayout(p->c->device,p->layout,NULL);
    for (unsigned i=0;i<p->set_count;i++) if (p->sets[i]) vkDestroyDescriptorSetLayout(p->c->device,p->sets[i],NULL);
    free(p->colour_view);free(p->native_fragment);free(p->native_vertex);free(p->bank_indices.keys);free(p->bank_indices.vals);
    free(p->native_slots);free(p->bindings);free(p);
}
static int common_layout_supported(const VkCtx *c,const VkRtMaterialBinding *bindings,uint32_t count) {
    const char *option=getenv("XCX_RT_COMMON_MATERIAL_LAYOUT");
    if (!c->has_rt_partial_descriptors || !c->has_rt_generated_commands || (option && !strcmp(option,"0")))return 0;
    uint32_t counts[COMMON_TYPES]={0};
    for(uint32_t i=0;i<count;i++) {
        unsigned type=bindings[i].layout.descriptorType;
        if(type>=COMMON_TYPES || bindings[i].layout.descriptorCount!=1 || bindings[i].layout.pImmutableSamplers ||
            bindings[i].set==2 || ++counts[type]>COMMON_SLOTS)return 0;
    }
    const VkPhysicalDeviceLimits *l=&c->props.limits;uint32_t bank=COMMON_SLOTS*COMMON_ROWS;
    return l->maxPerStageResources>=COMMON_TYPES*bank+4 &&
        l->maxPerStageDescriptorSamplers>=2*bank && l->maxDescriptorSetSamplers>=2*bank &&
        l->maxPerStageDescriptorSampledImages>=3*bank && l->maxDescriptorSetSampledImages>=3*bank &&
        l->maxPerStageDescriptorStorageImages>=2*bank && l->maxDescriptorSetStorageImages>=2*bank &&
        l->maxPerStageDescriptorUniformBuffers>=bank && l->maxDescriptorSetUniformBuffers>=bank &&
        l->maxPerStageDescriptorStorageBuffers>=bank+4 && l->maxDescriptorSetStorageBuffers>=bank+4;
}
static VkRtMaterial *create(VkCtx *c,const uint32_t *fragment,uint64_t words,
    const VkRtMaterialBinding *bindings,uint32_t count,uint32_t *reason,int mode,const uint32_t *vertex_words,uint64_t vertex_count) {
    int table=mode==5 || mode==7 || mode==8 || mode==9 || mode==10;
    int traversal=mode==1 || mode==3 || mode==5 || mode==7 || mode==9,vertex=mode==2 || mode==4;
    if (!c || (!vertex && !c->has_rt_material_derivatives) || (count && !bindings)) return NULL;
    VkRtMaterial *p=calloc(1,sizeof *p);if (!p) return NULL;p->c=c;p->count=count;
    p->vertex_group=mode==2?64:1;p->traversal=traversal;p->vertex=vertex;p->pair=mode==3 || mode==7;p->set_count=p->pair?5:3;
    // This is a resource-table page size, not a scene/material limit. The
    // scheduler emits further pages when necessary, retaining every material.
    const char *bank_option=getenv("XCX_RT_UNIFIED_TRAVERSAL_BANK");
    p->common=(mode==8 || ((mode==5 || mode==7) && bank_option && !strcmp(bank_option,"1"))) && common_layout_supported(c,bindings,count);
    if(mode==9 || mode==10)p->common=2;
    if(mode==10)p->gather=1;
    p->resource_capacity=p->common?COMMON_ROWS:table?128:1;
    if (table && mode!=9 && mode!=10) for (uint32_t i=0;i<count;i++) if (bindings[i].layout.descriptorCount!=1) {
        vk_rt_material_destroy(p);return NULL;
    }
    uint64_t compiled_words;uint32_t *compiled=NULL;
    if(mode==9 || mode==10) {
        if(words>SIZE_MAX/4 || !words){vk_rt_material_destroy(p);return NULL;}
        compiled=malloc((size_t)words*4);if(!compiled){vk_rt_material_destroy(p);return NULL;}
        memcpy(compiled,fragment,(size_t)words*4);compiled_words=words;
    }
    if(mode==0 || mode==1 || mode==3) {
        if(words>SIZE_MAX/4 || vertex_count>SIZE_MAX/4){vk_rt_material_destroy(p);return NULL;}
        p->native_fragment=malloc((size_t)words*4);
        if(vertex_words)p->native_vertex=malloc((size_t)vertex_count*4);
        if(!p->native_fragment || (vertex_words && !p->native_vertex)){vk_rt_material_destroy(p);return NULL;}
        memcpy(p->native_fragment,fragment,(size_t)words*4);p->native_fragment_words=words;
        if(vertex_words){memcpy(p->native_vertex,vertex_words,(size_t)vertex_count*4);p->native_vertex_words=vertex_count;}
    }
    const char *fused=getenv("XCX_RT_FUSED_GATHER");
    if(mode==8 && !(fused && !strcmp(fused,"0"))) {
        compiled=rt_material_colour_gather_patch(fragment,words,&compiled_words,&p->material_interface,reason,p->resource_capacity);
        p->gather=compiled!=NULL;
    }
    if(!compiled) compiled=mode==8?
        rt_material_colour_table_rows_patch(fragment,words,&compiled_words,&p->material_interface,reason,p->resource_capacity):table?
        rt_material_traversal_table_patch(fragment,words,vertex_words,vertex_count,&compiled_words,&p->material_interface,&p->vertex_interface,reason):mode==4?
        rt_vertex_preparation_patch(fragment,words,&compiled_words,&p->vertex_interface,reason):p->pair?
        rt_material_traversal_pair_patch(fragment,words,vertex_words,vertex_count,&compiled_words,&p->material_interface,&p->vertex_interface,reason):vertex?
        rt_vertex_shader_patch(fragment,words,&compiled_words,&p->vertex_interface,reason):traversal?
        rt_material_traversal_patch(fragment,words,&compiled_words,&p->material_interface,reason):
        rt_material_shader_patch(fragment,words,&compiled_words,&p->material_interface,reason);
    if (!compiled) { vk_rt_material_destroy(p);return NULL; }
    VkRtMaterialBinding common_bindings[COMMON_BINDINGS];
    if(p->common && mode!=9 && mode!=10) {
        uint32_t next[COMMON_TYPES]={0};
        RtResourceRebind *map=calloc(count?count:1,sizeof *map);
        p->native_slots=calloc(count?count:1,sizeof *p->native_slots);p->native_count=count;
        if(!map || !p->native_slots){free(map);free(compiled);vk_rt_material_destroy(p);return NULL;}
        for(uint32_t i=0;i<count;i++) {
            uint32_t type=bindings[i].layout.descriptorType,slot=type*COMMON_SLOTS+next[type]++;
            p->native_slots[i]=slot;map[i]=(RtResourceRebind){bindings[i].set,bindings[i].layout.binding,0,slot};
        }
        int rebound=rt_resource_table_rebind(compiled,compiled_words,map,count);
        if(!rebound){free(map);free(compiled);vk_rt_material_destroy(p);return NULL;}
        const char *flat=getenv("XCX_RT_FLAT_RESOURCES");
        if(!(flat && !strcmp(flat,"0"))) {
            for(uint32_t i=0;i<count;i++)map[i]=(RtResourceRebind){0,p->native_slots[i],0,bindings[i].layout.descriptorType};
            uint64_t flattened_words;uint32_t *flattened=rt_resource_table_flatten(compiled,compiled_words,map,count,COMMON_BINDINGS,&flattened_words,reason);
            if(flattened){free(compiled);compiled=flattened;compiled_words=flattened_words;p->common=2;}
        }
        free(map);
        if(p->common==2) {
            for(uint32_t i=0;i<COMMON_TYPES;i++)common_bindings[i]=(VkRtMaterialBinding){0,{i,(VkDescriptorType)i,COMMON_SLOTS,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
            common_bindings[COMMON_TYPES]=(VkRtMaterialBinding){1,{0,VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
            count=p->count=COMMON_TYPES+1;
        } else {
            for(uint32_t i=0;i<COMMON_BINDINGS;i++)common_bindings[i]=(VkRtMaterialBinding){0,{i,(VkDescriptorType)(i/COMMON_SLOTS),1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
            count=p->count=COMMON_BINDINGS;
        }
        bindings=common_bindings;
    }
    p->shader_key=14695981039346656037ull;
    for (uint64_t i=0;i<words*4;i++) p->shader_key=(p->shader_key^((const uint8_t*)fragment)[i])*1099511628211ull;
    p->bindings=calloc(count?count:1,sizeof *bindings);
    VkDescriptorSetLayoutBinding *layout=calloc(count>5?count:5,sizeof *layout);
    if (!p->bindings || !layout) goto fail;
    if (count) memcpy(p->bindings,bindings,count*sizeof *bindings);
    if (table) for (uint32_t i=0;i<count;i++) if(!(p->common==2 && p->bindings[i].set==1))p->bindings[i].layout.descriptorCount*=p->resource_capacity;
    bindings=p->bindings;
    uint32_t totals[11]={0};totals[VK_DESCRIPTOR_TYPE_STORAGE_BUFFER]=3;
    if (traversal) totals[VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC]=1;
    for (uint32_t i=0;i<count;i++) {
        const VkRtMaterialBinding *b=bindings+i;
        if (b->set>=p->set_count || b->set==2 || b->layout.descriptorType>10 || !b->layout.descriptorCount || b->layout.pImmutableSamplers ||
            b->layout.descriptorCount>UINT32_MAX-totals[b->layout.descriptorType]) goto fail;
        for (uint32_t j=0;j<i;j++) if (bindings[j].set==b->set && bindings[j].layout.binding==b->layout.binding) goto fail;
        totals[b->layout.descriptorType]+=b->layout.descriptorCount;
    }
    for (unsigned i=0;i<11;i++) if (totals[i]) p->sizes[p->size_count++]=(VkDescriptorPoolSize){i,totals[i]};
    if (traversal) p->sizes[p->size_count++]=(VkDescriptorPoolSize){VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,1};
    for (unsigned set=0;set<p->set_count;set++) {
        uint32_t n=0;
        if (set==2) {
            for (unsigned i=0;i<(traversal?4u:3u);i++) layout[n++]=(VkDescriptorSetLayoutBinding){i,i==3?VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC:VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL};
            if (traversal) layout[n++]=(VkDescriptorSetLayoutBinding){4,VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL};
        }
        else for (uint32_t i=0;i<count;i++) if (bindings[i].set==set) { layout[n]=bindings[i].layout;layout[n++].stageFlags=VK_SHADER_STAGE_COMPUTE_BIT; }
        VkDescriptorBindingFlags partial[COMMON_BINDINGS];
        for(uint32_t i=0;i<n && p->common;i++)partial[i]=set==2?0:VK_DESCRIPTOR_BINDING_PARTIALLY_BOUND_BIT;
        VkDescriptorSetLayoutBindingFlagsCreateInfo flags={.sType=VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_BINDING_FLAGS_CREATE_INFO,
            .bindingCount=n,.pBindingFlags=partial};
        VkDescriptorSetLayoutCreateInfo si={.sType=VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
            .pNext=p->common?&flags:NULL,.bindingCount=n,.pBindings=layout};
        if (vkCreateDescriptorSetLayout(c->device,&si,NULL,p->sets+set)!=VK_SUCCESS) goto fail;
    }
    VkPushConstantRange range={VK_SHADER_STAGE_COMPUTE_BIT,0,8};
    VkPipelineLayoutCreateInfo li={.sType=VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,.setLayoutCount=p->set_count,.pSetLayouts=p->sets,
        .pushConstantRangeCount=1,.pPushConstantRanges=&range};
    if (vkCreatePipelineLayout(c->device,&li,NULL,&p->layout)!=VK_SUCCESS) goto fail;
    // Optional scoped GPU-assisted validation, interpreted by the validation
    // layer. Normal pipeline creation and shader bytes are unchanged.
    char shader_name[17];snprintf(shader_name,sizeof shader_name,"%016llx",(unsigned long long)p->shader_key);
    const char *validate=getenv("XCX_RT_VALIDATE_MATERIAL");
    VkValidationFeatureEnableEXT gpu_validation=VK_VALIDATION_FEATURE_ENABLE_GPU_ASSISTED_EXT;
    VkValidationFeaturesEXT validation={.sType=VK_STRUCTURE_TYPE_VALIDATION_FEATURES_EXT,
        .enabledValidationFeatureCount=1,.pEnabledValidationFeatures=&gpu_validation};
    VkShaderModuleCreateInfo mi={.sType=VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .pNext=(mode==0 || mode==8) && validate && (!strcmp(validate,"all") || !strcmp(validate,shader_name))?&validation:NULL,
        .codeSize=(size_t)compiled_words*4,.pCode=compiled};
    VkShaderModule module;if (vkCreateShaderModule(c->device,&mi,NULL,&module)!=VK_SUCCESS) goto fail;
    VkPipelineCreateFlags2CreateInfoKHR generated_flags={.sType=VK_STRUCTURE_TYPE_PIPELINE_CREATE_FLAGS_2_CREATE_INFO_KHR,
        .flags=VK_PIPELINE_CREATE_2_INDIRECT_BINDABLE_BIT_EXT};
    VkSpecializationMapEntry input_entry={1480800257,0,sizeof(uint32_t)};
    VkSpecializationInfo input_specialization={.mapEntryCount=1,.pMapEntries=&input_entry,
        .dataSize=sizeof(uint32_t),.pData=&p->material_interface.input_mask};
    VkComputePipelineCreateInfo pi={.sType=VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,
        .pNext=mode==8 && c->has_rt_generated_commands?&generated_flags:NULL,.layout=p->layout,
        .stage={.sType=VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,.stage=VK_SHADER_STAGE_COMPUTE_BIT,.module=module,.pName="main",.pSpecializationInfo=p->gather?&input_specialization:NULL}};
    VkComputePipelineIndirectBufferInfoNV indirect={.sType=VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_INDIRECT_BUFFER_INFO_NV};
    if(mode==8 && c->has_rt_nv_generated_commands) {
        pi.pNext=NULL;pi.flags=VK_PIPELINE_CREATE_INDIRECT_BINDABLE_BIT_NV;
        VkMemoryRequirements2 req={.sType=VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2};
        PFN_vkGetPipelineIndirectMemoryRequirementsNV query=(PFN_vkGetPipelineIndirectMemoryRequirementsNV)vkGetDeviceProcAddr(c->device,"vkGetPipelineIndirectMemoryRequirementsNV");
        query(c->device,&pi,&req);
        VkBufferCreateInfo buffer={.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,.size=req.memoryRequirements.size,
            .usage=VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT|VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT};
        VmaAllocationCreateInfo allocation={.usage=VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,.memoryTypeBits=req.memoryRequirements.memoryTypeBits};
        if(vmaCreateBufferWithAlignment(c->vma,&buffer,&allocation,req.memoryRequirements.alignment,&p->nv_metadata,&p->nv_allocation,NULL)!=VK_SUCCESS) {
            vkDestroyShaderModule(c->device,module,NULL);goto fail;
        }
        VkBufferDeviceAddressInfo address={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=p->nv_metadata};
        indirect.deviceAddress=vkGetBufferDeviceAddress(c->device,&address);indirect.size=req.memoryRequirements.size;pi.pNext=&indirect;
    }
    VkResult r=vk_pipeline_external_compute(c->device,&pi,&p->pipeline);
    vkDestroyShaderModule(c->device,module,NULL);if (r!=VK_SUCCESS) goto fail;
    if(p->nv_metadata) {
        VkPipelineIndirectDeviceAddressInfoNV address={.sType=VK_STRUCTURE_TYPE_PIPELINE_INDIRECT_DEVICE_ADDRESS_INFO_NV,
            .pipelineBindPoint=VK_PIPELINE_BIND_POINT_COMPUTE,.pipeline=p->pipeline};
        p->nv_address=((PFN_vkGetPipelineIndirectDeviceAddressNV)vkGetDeviceProcAddr(c->device,"vkGetPipelineIndirectDeviceAddressNV"))(c->device,&address);
        if(!p->nv_address)goto fail;
    }
    free(compiled);free(layout);
    if (mode==0 || mode==1 || mode==3) {
        uint32_t table_reason=RT_MATERIAL_SHADER_INVALID;
        p->table=create(c,fragment,words,bindings,count,&table_reason,mode==0?8:mode+4,vertex_words,vertex_count);
        if (!p->table) rt_log("rt resource table: exact legacy evaluator retained for shader=%016llx reason=%u",(unsigned long long)p->shader_key,table_reason);
    }
    return p;
fail: free(compiled);free(layout);vk_rt_material_destroy(p);return NULL;
}
VkRtMaterial *vk_rt_material_create(VkCtx *c,const uint32_t *fragment,uint64_t words,
    const VkRtMaterialBinding *bindings,uint32_t count,uint32_t *reason) {
    return create(c,fragment,words,bindings,count,reason,0,NULL,0);
}
VkRtMaterial *vk_rt_vertex_create(VkCtx *c,const uint32_t *vertex,uint64_t words,
    const VkRtMaterialBinding *bindings,uint32_t count,uint32_t *reason) {
    return create(c,vertex,words,bindings,count,reason,2,NULL,0);
}
VkRtMaterial *vk_rt_preparation_create(VkCtx *c,const uint32_t *vertex,uint64_t words,
    const VkRtMaterialBinding *bindings,uint32_t count,uint32_t *reason) {
    return create(c,vertex,words,bindings,count,reason,4,NULL,0);
}
VkRtMaterial *vk_rt_material_pair_create(VkCtx *c,const uint32_t *fragment,uint64_t words,
    const uint32_t *vertex,uint64_t vertex_words,const VkRtMaterialBinding *bindings,uint32_t count,uint32_t *reason) {
    return create(c,fragment,words,bindings,count,reason,3,vertex,vertex_words);
}
// An opaque hit bank needs original programs and binding metadata, not a
// standalone traversal pipeline for every VS/FS pair. No Vulkan object is
// created here. The shared bank validates/links these programs before use.
VkRtMaterial *vk_rt_material_pair_source_create(VkCtx *c,const uint32_t *fragment,uint64_t words,
    const uint32_t *vertex,uint64_t vertex_words,const VkRtMaterialBinding *bindings,uint32_t count,uint32_t *reason) {
    if(reason)*reason=RT_MATERIAL_SHADER_INVALID;
    if(!c || !fragment || !vertex || (count && !bindings) || !words || !vertex_words || words>SIZE_MAX/4 || vertex_words>SIZE_MAX/4 ||
        !common_layout_supported(c,bindings,count))return NULL;
    VkRtMaterial *p=calloc(1,sizeof *p);if(!p)return NULL;
    p->c=c;p->pair=1;p->set_count=5;p->count=count;
    p->table=calloc(1,sizeof *p->table);p->bindings=calloc(count?count:1,sizeof *p->bindings);
    p->native_fragment=malloc((size_t)words*4);p->native_vertex=malloc((size_t)vertex_words*4);
    if(!p->table || !p->bindings || !p->native_fragment || !p->native_vertex)goto source_fail;
    p->table->c=c;p->table->common=2;p->table->resource_capacity=COMMON_ROWS;p->table->native_count=count;
    // flat_table_snapshot may use this source as its first row. It needs the
    // same typed descriptor metadata as a compiled table, even though there
    // are no Vulkan descriptor layouts or executable pipelines here.
    p->table->count=COMMON_TYPES+1;
    p->table->bindings=calloc(p->table->count,sizeof *p->table->bindings);
    p->table->native_slots=calloc(count?count:1,sizeof *p->table->native_slots);
    if(!p->table->native_slots || !p->table->bindings)goto source_fail;
    for(uint32_t i=0;i<COMMON_TYPES;i++)p->table->bindings[i]=(VkRtMaterialBinding){0,{i,(VkDescriptorType)i,COMMON_SLOTS*COMMON_ROWS,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
    p->table->bindings[COMMON_TYPES]=(VkRtMaterialBinding){1,{0,VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
    uint32_t next[COMMON_TYPES]={0};
    for(uint32_t i=0;i<count;i++) {
        uint32_t type=bindings[i].layout.descriptorType;
        if(type>=COMMON_TYPES || bindings[i].layout.descriptorCount!=1 || next[type]>=COMMON_SLOTS)goto source_fail;
        p->table->native_slots[i]=type*COMMON_SLOTS+next[type]++;
    }
    memcpy(p->bindings,bindings,(size_t)count*sizeof *bindings);
    memcpy(p->native_fragment,fragment,(size_t)words*4);p->native_fragment_words=words;
    memcpy(p->native_vertex,vertex,(size_t)vertex_words*4);p->native_vertex_words=vertex_words;
    uint64_t library_words=0;
    uint32_t *library=rt_material_shader_library(fragment,words,&library_words,&p->material_interface,reason);
    if(!library)goto source_fail;free(library);
    library=rt_vertex_shader_library(vertex,vertex_words,&library_words,&p->vertex_interface,reason);
    if(!library)goto source_fail;free(library);
    p->shader_key=14695981039346656037ull;
    for(uint64_t i=0;i<words*4;i++)p->shader_key=(p->shader_key^((const uint8_t*)fragment)[i])*1099511628211ull;
    for(uint64_t i=0;i<vertex_words*4;i++)p->shader_key=(p->shader_key^((const uint8_t*)vertex)[i])*1099511628211ull;
    if(reason)*reason=RT_MATERIAL_SHADER_OK;
    return p;
source_fail:
    vk_rt_material_destroy(p);return NULL;
}
int vk_rt_material_pair_snapshot(VkRtMaterial *pipeline,const VkRtMaterialSnapshot *fragment,
    const VkRtMaterialSnapshot *vertex,VkRtMaterialSnapshot *out) {
    if (!pipeline || !pipeline->pair || !fragment || !vertex || !out ||
        fragment->count>UINT32_MAX-vertex->count || fragment->count+vertex->count!=pipeline->count) return 0;
    memset(out,0,sizeof *out);out->count=pipeline->count;out->pipeline=pipeline;
    out->writes=calloc(out->count?out->count:1,sizeof *out->writes);
    if (!out->writes) { memset(out,0,sizeof *out);return 0; }
    for (uint32_t i=0;i<fragment->count;i++) out->writes[i]=fragment->writes[i];
    for (uint32_t i=0;i<vertex->count;i++) {
        out->writes[fragment->count+i]=vertex->writes[i];out->writes[fragment->count+i].set+=3;
    }
    // Descriptor payloads are borrowed from the two submission-owned snapshots.
    return 1;
}
const RtVertexInterface *vk_rt_vertex_interface(const VkRtMaterial *p) { return p && p->vertex?&p->vertex_interface:NULL; }
int vk_rt_material_prepare_traversal(VkRtMaterial *p,const uint32_t *fragment,uint64_t words,uint32_t *reason) {
    if (!p || p->traversal || p->vertex) return 0;
    if (!p->alpha) p->alpha=create(p->c,fragment,words,p->bindings,p->count,reason,1,NULL,0);
    return p->alpha!=NULL;
}
VkRtMaterial *vk_rt_material_traversal(const VkRtMaterial *p) { return p?p->alpha:NULL; }
int vk_rt_material_has_native_vertex(const VkRtMaterial *p) { return p && p->native_vertex!=NULL; }
int vk_rt_material_bank_kind(const VkRtMaterial *p) { return p?(p->traversal?2:1):0; }
VkRtMaterial *vk_rt_material_existing_colour_view(const VkRtMaterial *p) {
    return p?__atomic_load_n(&p->colour_view,__ATOMIC_ACQUIRE):NULL;
}
VkRtMaterial *vk_rt_material_colour_pair_view(VkRtMaterial *p) {
    if(!p || !p->pair || !p->native_vertex || !p->table || p->table->common!=2)return NULL;
    VkRtMaterial *view=__atomic_load_n(&p->colour_view,__ATOMIC_ACQUIRE);
    if(view)return view;
    view=calloc(1,sizeof *view);if(!view)return NULL;
    // Only the worker linker and resource-table snapshotter consume this alias.
    // No standalone pipeline or descriptor ownership is transferred. Its native
    // VS/FS programs link into a colour bank instead of a traversal bank.
    view->c=p->c;view->bindings=p->bindings;view->count=p->count;view->table=p->table;
    view->pair=1;view->set_count=p->set_count;view->resource_capacity=p->resource_capacity;
    view->shader_key=p->shader_key;view->material_interface=p->material_interface;view->vertex_interface=p->vertex_interface;
    view->native_fragment=p->native_fragment;view->native_fragment_words=p->native_fragment_words;
    view->native_vertex=p->native_vertex;view->native_vertex_words=p->native_vertex_words;
    VkRtMaterial *expected=NULL;
    if(!__atomic_compare_exchange_n(&p->colour_view,&expected,view,0,__ATOMIC_RELEASE,__ATOMIC_ACQUIRE)){free(view);view=expected;}
    return view;
}
int vk_rt_material_bank_compatible(const VkRtMaterial *p) {
    int compatible=p && !p->vertex && p->native_fragment && p->table && p->table->common==2 &&
        p->table->native_count==p->count;
    if(p && !compatible && !__atomic_exchange_n(&((VkRtMaterial*)p)->bank_unsupported_reported,1,__ATOMIC_RELAXED))
        rt_log("rt unified material eligibility: shader=%016llx traversal=%d source=%d table=%d common=%d bindings=%u/%u; exact evaluator retained",
            (unsigned long long)p->shader_key,p->traversal,p->native_fragment!=NULL,p->table!=NULL,p->table?p->table->common:0,
            p->count,p->table?p->table->native_count:0);
    return compatible;
}
uint32_t vk_rt_material_bank_index(const VkRtMaterial *bank,const VkRtMaterial *program) {
    uintptr_t slot=bank?(uintptr_t)nvn_hm_get(&bank->bank_indices,&program):0;
    return slot?(uint32_t)(slot-1):UINT32_MAX;
}
// Job membership is pointer-sorted for fast superset reuse. Shader linking must
// not inherit that order: allocation/discovery timing changes across launches,
// otherwise identical banks miss the persistent driver pipeline cache.
static int material_bank_compare(const void *left,const void *right) {
    const VkRtMaterial *a=*(VkRtMaterial *const *)left,*b=*(VkRtMaterial *const *)right;
#define BANK_COMPARE(x,y) do { if((x)!=(y))return (x)<(y)?-1:1; } while(0)
    BANK_COMPARE(a->shader_key,b->shader_key);
    BANK_COMPARE(a->native_fragment_words,b->native_fragment_words);
    int cmp=memcmp(a->native_fragment,b->native_fragment,(size_t)a->native_fragment_words*sizeof(uint32_t));
    if(cmp)return cmp;
    BANK_COMPARE(a->native_vertex_words,b->native_vertex_words);
    if(a->native_vertex_words) {
        cmp=memcmp(a->native_vertex,b->native_vertex,(size_t)a->native_vertex_words*sizeof(uint32_t));
        if(cmp)return cmp;
    }
    BANK_COMPARE(a->count,b->count);
    for(uint32_t i=0;i<a->count;i++) {
        BANK_COMPARE(a->bindings[i].set,b->bindings[i].set);
        BANK_COMPARE(a->bindings[i].layout.binding,b->bindings[i].layout.binding);
        BANK_COMPARE(a->table->native_slots[i],b->table->native_slots[i]);
    }
#undef BANK_COMPARE
    // Equal patch inputs are interchangeable; never use an address tie-breaker.
    return 0;
}
VkRtMaterial *vk_rt_material_bank_create(VkCtx *c,VkRtMaterial *const *programs,uint32_t count,uint32_t *reason) {
    if(!c || !programs || !count || count>32760)return NULL;
    RtMaterialBankProgram *sources=calloc(count,sizeof *sources);
    RtResourceRebind **maps=calloc(count,sizeof *maps);VkRtMaterial *result=NULL;uint32_t *compiled=NULL;
    VkRtMaterial **ordered=malloc((size_t)count*sizeof *ordered);
    if(!sources || !maps || !ordered)goto bank_done;
    for(uint32_t i=0;i<count;i++) {
        VkRtMaterial *p=programs[i];
        if(!vk_rt_material_bank_compatible(p) || p->c!=c || p->traversal!=programs[0]->traversal ||
            (p->native_vertex_words && !p->native_vertex))goto bank_done;
        ordered[i]=p;
    }
    qsort(ordered,count,sizeof *ordered,material_bank_compare);
    programs=ordered;
    for(uint32_t i=0;i<count;i++) {
        VkRtMaterial *p=programs[i];
        maps[i]=calloc(p->count?p->count:1,sizeof **maps);if(!maps[i])goto bank_done;
        for(uint32_t j=0;j<p->count;j++)maps[i][j]=(RtResourceRebind){p->bindings[j].set,p->bindings[j].layout.binding,0,p->table->native_slots[j]};
        sources[i]=(RtMaterialBankProgram){p->native_fragment,p->native_vertex,p->native_fragment_words,p->native_vertex_words,maps[i],p->count};
    }
    RtResourceRebind flat[COMMON_BINDINGS];
    for(uint32_t i=0;i<COMMON_BINDINGS;i++)flat[i]=(RtResourceRebind){0,i,0,i/COMMON_SLOTS};
    uint64_t link_started=plat_now_ms();
    uint64_t words;compiled=(programs[0]->traversal?rt_material_traversal_bank_patch:rt_material_colour_bank_patch)(sources,count,flat,COMMON_BINDINGS,COMMON_BINDINGS,&words,reason);
    if(!compiled)goto bank_done;
    uint64_t identity=14695981039346656037ull;
    for(uint64_t i=0;i<words*sizeof *compiled;i++)identity=(identity^((const uint8_t*)compiled)[i])*1099511628211ull;
    rt_log("rt unified material bank: canonical shader=%016llx programs=%u words=%llu kind=%s",
        (unsigned long long)identity,count,(unsigned long long)words,programs[0]->traversal?"traversal":"colour");
    VkRtMaterialBinding bindings[COMMON_TYPES+1];
    for(uint32_t i=0;i<COMMON_TYPES;i++)bindings[i]=(VkRtMaterialBinding){0,{i,(VkDescriptorType)i,COMMON_SLOTS,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
    bindings[COMMON_TYPES]=(VkRtMaterialBinding){1,{0,VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,1,VK_SHADER_STAGE_COMPUTE_BIT,NULL}};
    uint64_t pipeline_started=plat_now_ms();
    result=create(c,compiled,words,bindings,COMMON_TYPES+1,reason,programs[0]->traversal?9:10,NULL,0);
    rt_log("rt unified material bank: programs=%u our link %llu ms, pipeline creation %llu ms",count,(unsigned long long)(pipeline_started-link_started),(unsigned long long)(plat_now_ms()-pipeline_started));
    if(!result)goto bank_done;
    // Index by program identity once before publication. Reverse insertion
    // preserves the first matching slot even if two rows name the same program.
    nvn_hm_init(&result->bank_indices,sizeof *programs);
    if (!vk_rt_map_reserve(&result->bank_indices,count)) { vk_rt_material_destroy(result);result=NULL;goto bank_done; }
    for (uint32_t i=count;i;i--) nvn_hm_put(&result->bank_indices,&programs[i-1],(void*)(uintptr_t)i);
    result->bank_count=count;
    // Only used to decide whether a stored forward-lighting pass has any work.
    // Per-hit semantics and input locations still come from original geometry.
    for(uint32_t i=0;i<count;i++) {
        if(programs[i]->material_interface.shadow_input)result->material_interface.shadow_input=1;
        if(programs[i]->material_interface.local_input)result->material_interface.local_input=1;
    }
bank_done:
    if(maps)for(uint32_t i=0;i<count;i++)free(maps[i]);free(maps);free(sources);free(compiled);free(ordered);return result;
}
const RtMaterialInterface *vk_rt_material_interface(const VkRtMaterial *p) { return p && !p->vertex?&p->material_interface:NULL; }
void vk_rt_material_set_intrinsic_forward(VkRtMaterial *p,int proven) {
    if (p && p->pair) { p->material_interface.intrinsic_forward=proven!=0;
        if (p->table) p->table->material_interface=p->material_interface; }
}
void vk_rt_material_set_shadow_input(VkRtMaterial *p,uint32_t location) {
    if (!p || !p->pair || !location || location>32) return;
    p->material_interface.shadow_input=location;
    p->material_interface.input_mask&=~(1u<<(location-1));
    memset(p->material_interface.input_type[location-1],0xff,sizeof p->material_interface.input_type[0]);
    if (p->table) p->table->material_interface=p->material_interface;
}
void vk_rt_material_set_local_interface(VkRtMaterial *p,uint32_t input,uint32_t output) {
    if (!p || !p->pair || !input || input>32 || !output || output>8) return;
    p->material_interface.local_input=input;p->material_interface.surface_output=output;
    p->material_interface.input_mask&=~(1u<<(input-1));
    memset(p->material_interface.input_type[input-1],0xff,sizeof p->material_interface.input_type[0]);
    p->material_interface.output_mask&=~(1u<<(output-1));
    if (p->table) p->table->material_interface=p->material_interface;
}
void vk_rt_material_set_view_input(VkRtMaterial *p,uint32_t input) {
    if (!p || !p->pair || !input || input>32) return;
    p->material_interface.view_input=input;p->material_interface.input_mask&=~(1u<<(input-1));
    memset(p->material_interface.input_type[input-1],0xff,sizeof p->material_interface.input_type[0]);
    if (p->table) p->table->material_interface=p->material_interface;
}
int vk_rt_material_snapshot_arrays(VkRtMaterialSnapshot *s,size_t writes,size_t descriptors) {
    if (!writes) writes=1;if (!descriptors) descriptors=1;
    size_t a=writes*sizeof *s->writes,b=descriptors*sizeof *s->descriptors,c=descriptors*sizeof *s->native_buffers,
        d=descriptors*sizeof *s->native_addresses;
    a=(a+15)&~(size_t)15;b=(b+15)&~(size_t)15;c=(c+15)&~(size_t)15;d=(d+15)&~(size_t)15;
    uint8_t *block=calloc(1,a+b+c+d+descriptors*2);if (!block) return 0;
    s->block=block;s->writes=(void*)block;s->descriptors=(void*)(block+a);s->native_buffers=(void*)(block+a+b);
    s->native_addresses=(void*)(block+a+b+c);s->private_buffers=block+a+b+c+d;s->writable_buffers=block+a+b+c+d+descriptors;return 1;
}
void vk_rt_material_snapshot_free(VkRtMaterialSnapshot *snapshot) {
    if (!snapshot) return;
    if (snapshot->block) { free(snapshot->block);snapshot->writes=NULL;snapshot->descriptors=NULL;snapshot->native_buffers=NULL;snapshot->private_buffers=NULL;snapshot->native_addresses=NULL;snapshot->writable_buffers=NULL; }
    free(snapshot->writes);free(snapshot->descriptors);free(snapshot->native_buffers);free(snapshot->private_buffers);
    if(snapshot->table_resources) {
        struct VkRtMaterialTableResources *r=snapshot->table_resources;
        if(r->buffer)vmaDestroyBuffer(r->c->vma,r->buffer,r->allocation);
        free(r);
    }
    free(snapshot->native_addresses);free(snapshot->writable_buffers);vk_rt_prepared_free(snapshot->prepared);memset(snapshot,0,sizeof *snapshot);
}
uint32_t vk_rt_material_table_capacity(const VkRtMaterial *p) { return p && p->table?p->table->resource_capacity:0; }
VkRtMaterial *vk_rt_material_table_pipeline(const VkRtMaterial *p) { return p?p->table:NULL; }
int vk_rt_material_table_compatible(const VkRtMaterial *a,const VkRtMaterial *b) {
    if(a && b && a->table && b->table && a->table->common && a->table->common==b->table->common)return 1;
    if (!a || !b || !a->table || !b->table || a->vertex || b->vertex || a->traversal || b->traversal ||
        a->count!=b->count || a->set_count!=b->set_count || a->table->resource_capacity!=b->table->resource_capacity) return 0;
    for (uint32_t i=0;i<a->count;i++) {
        const VkRtMaterialBinding *x=a->bindings+i,*y=b->bindings+i;
        if (x->set!=y->set || x->layout.binding!=y->layout.binding || x->layout.descriptorType!=y->layout.descriptorType ||
            x->layout.descriptorCount!=y->layout.descriptorCount || x->layout.pImmutableSamplers || y->layout.pImmutableSamplers) return 0;
    }
    return 1;
}
// first_row: the table's rows are numbered from it (the rows before it stay unused), so the rows of several
// tables of one frame can share one numbering.
static int flat_table_snapshot(VkRtMaterial *base,const VkRtMaterialSnapshot *const *rows,uint32_t count,uint32_t first_row,VkRtMaterialSnapshot *out) {
    VkRtMaterial *p=base?base->table:NULL;
    // Rows index a storage buffer, not the descriptor arrays. Many rows can
    // share the same descriptors. Keep their independent device limits.
    uint64_t bytes=((uint64_t)count+first_row)*COMMON_BINDINGS*4;
    if(!p || !p->c || !rows || !out || !count || bytes>SIZE_MAX ||
        bytes>p->c->props.limits.maxStorageBufferRange)return 0;
    uint32_t totals[COMMON_TYPES]={0},offsets[COMMON_TYPES],total=0;
    for(uint32_t row=0;row<count;row++) {
        const VkRtMaterialSnapshot *s=rows[row];
        if(!s || !s->pipeline || !s->pipeline->table || s->pipeline->table->common!=2 ||
            s->count!=s->pipeline->table->native_count || (s->count && !s->writes))return 0;
        for(uint32_t i=0;i<s->count;i++) {
            uint32_t type=s->pipeline->bindings[i].layout.descriptorType;
            if(type>=COMMON_TYPES || totals[type]==UINT32_MAX)return 0;
            totals[type]++;
        }
    }
    for(uint32_t type=0;type<COMMON_TYPES;type++) {
        offsets[type]=total;if(totals[type]>UINT32_MAX-total)return 0;total+=totals[type];
    }
    typedef struct { uint64_t hash;uint32_t type,index; } ResourceSlot;
    uint32_t hash_capacity=1;
    while(hash_capacity<(uint64_t)total*2+1) {if(hash_capacity>UINT32_MAX/2)return 0;hash_capacity*=2;}
    // Scratch of the one thread that builds tables (the drawing thread), kept between calls: fresh zeroed blocks
    // of this size came from the system each time (measured 2 % of the thread's time).
    static _Thread_local ResourceSlot *hash_scratch;static _Thread_local uint32_t *index_scratch;
    static _Thread_local size_t hash_room,index_room;
    size_t index_count=((size_t)count+first_row)*COMMON_BINDINGS;
    if (hash_capacity>hash_room) { free(hash_scratch);hash_scratch=malloc(hash_capacity*sizeof *hash_scratch);hash_room=hash_scratch?hash_capacity:0; }
    if (index_count>index_room) { free(index_scratch);index_scratch=malloc(index_count*sizeof *index_scratch);index_room=index_scratch?index_count:0; }
    ResourceSlot *hash=hash_scratch;uint32_t *indices=index_scratch;
    if (hash) memset(hash,0,hash_capacity*sizeof *hash);
    if (indices) memset(indices,0,index_count*sizeof *indices);
    memset(out,0,sizeof *out);out->pipeline=p;out->count=p->count;
    out->writes=calloc(p->count,sizeof *out->writes);
    out->descriptors=calloc((size_t)total+1,sizeof *out->descriptors);
    out->table_resources=calloc(1,sizeof *out->table_resources);
    if(!hash || !indices || !out->writes || !out->descriptors || !out->table_resources)goto fail_flat_table;
    for(uint32_t type=0;type<COMMON_TYPES;type++) {
        VkRtMaterialWrite *w=out->writes+type;w->set=0;w->write.dstBinding=type;w->write.descriptorType=(VkDescriptorType)type;
        void *data=out->descriptors+offsets[type];
        if(type==VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER || type==VK_DESCRIPTOR_TYPE_STORAGE_BUFFER)w->write.pBufferInfo=data;
        else if(type==VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER || type==VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER)w->write.pTexelBufferView=data;
        else w->write.pImageInfo=data;
    }
    for(uint32_t row=0;row<count;row++) {
        const VkRtMaterialSnapshot *s=rows[row];VkRtMaterial *original=s->pipeline;
        for(uint32_t i=0;i<s->count;i++) {
            const VkRtMaterialBinding *b=original->bindings+i;const VkRtMaterialWrite *v=s->writes+i;
            uint32_t type=b->layout.descriptorType,slot=original->table->native_slots[i];
            if(slot>=COMMON_BINDINGS || v->set!=b->set || v->write.dstBinding!=b->layout.binding || v->write.descriptorType!=type ||
                v->write.descriptorCount!=1 || v->write.dstArrayElement || v->write.pNext)goto fail_flat_table;
            const void *payload;size_t stride;
            if(type==VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER || type==VK_DESCRIPTOR_TYPE_STORAGE_BUFFER){payload=v->write.pBufferInfo;stride=sizeof(VkDescriptorBufferInfo);}
            else if(type==VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER || type==VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER){payload=v->write.pTexelBufferView;stride=sizeof(VkBufferView);}
            else {payload=v->write.pImageInfo;stride=sizeof(VkDescriptorImageInfo);}
            if(!payload)goto fail_flat_table;
            // Byte-exact resource identity retains image view, sampler, buffer
            // range and offset. Distinct native snapshots never alias by name.
            uint64_t key=14695981039346656037ull^type;
            { size_t j=0;for(;j+8<=stride;j+=8){uint64_t w;memcpy(&w,(const uint8_t*)payload+j,8);key=(key^w)*0x9E3779B97F4A7C15ull;key^=key>>29;}
              for(;j<stride;j++)key=(key^((const uint8_t*)payload)[j])*1099511628211ull; }
            if(!key)key=1;
            uint32_t at=(uint32_t)key&(hash_capacity-1);
            uint8_t *data=(uint8_t*)(out->descriptors+offsets[type]);
            while(hash[at].hash && (hash[at].hash!=key || hash[at].type!=type ||
                memcmp(data+(size_t)hash[at].index*stride,payload,stride)))at=(at+1)&(hash_capacity-1);
            if(!hash[at].hash) {
                uint32_t index=out->writes[type].write.descriptorCount++;
                if(index>=p->bindings[type].layout.descriptorCount)goto fail_flat_table;
                memcpy(data+(size_t)index*stride,payload,stride);hash[at]=(ResourceSlot){key,type,index};
            }
            indices[((size_t)row+first_row)*COMMON_BINDINGS+slot]=hash[at].index;
        }
    }
    struct VkRtMaterialTableResources *r=out->table_resources;r->c=p->c;
    VkBufferCreateInfo info={.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,.size=bytes,.usage=VK_BUFFER_USAGE_STORAGE_BUFFER_BIT};
    VmaAllocationCreateInfo allocation={.usage=VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
        .flags=VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT|VMA_ALLOCATION_CREATE_MAPPED_BIT};VmaAllocationInfo mapped;
    if(vmaCreateBuffer(p->c->vma,&info,&allocation,&r->buffer,&r->allocation,&mapped)!=VK_SUCCESS)goto fail_flat_table;
    memcpy(mapped.pMappedData,indices,(size_t)bytes);
    if(vmaFlushAllocation(p->c->vma,r->allocation,0,bytes)!=VK_SUCCESS)goto fail_flat_table;
    out->descriptors[total].buffer=(VkDescriptorBufferInfo){r->buffer,0,bytes};
    out->writes[COMMON_TYPES]=(VkRtMaterialWrite){1,{.dstBinding=0,.descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,.pBufferInfo=&out->descriptors[total].buffer}};
    return 1;
fail_flat_table:vk_rt_material_snapshot_free(out);return 0;
}
int vk_rt_material_bank_snapshot(VkRtMaterial *bank,const VkRtMaterialSnapshot *const *rows,uint32_t count,uint32_t first_row,VkRtMaterialSnapshot *out) {
    if(!bank || !bank->bank_count || !rows || !count || !out ||
        (bank->traversal && count>bank->resource_capacity))return 0;
    for(uint32_t i=0;i<count;i++)if(!rows[i] || vk_rt_material_bank_index(bank,rows[i]->pipeline)==UINT32_MAX)return 0;
    if(!flat_table_snapshot(rows[0]->pipeline,rows,count,first_row,out))return 0;
    // Every member and the bank use byte-identical typed descriptor layouts.
    // The snapshot retains its own resource index buffer through the fence.
    out->pipeline=bank;return 1;
}
static int common_table_snapshot(VkRtMaterial *base,const VkRtMaterialSnapshot *const *rows,uint32_t count,VkRtMaterialSnapshot *out) {
    VkRtMaterial *p=base->table;
    if(!rows || !out || !count || count>p->resource_capacity)return 0;
    memset(out,0,sizeof *out);out->pipeline=p;out->count=p->count;
    out->writes=calloc(p->count,sizeof *out->writes);
    out->descriptors=calloc((size_t)p->count*p->resource_capacity,sizeof *out->descriptors);
    if(!out->writes || !out->descriptors)goto fail_common;
    for(uint32_t slot=0;slot<p->count;slot++) {
        VkRtMaterialWrite *w=out->writes+slot;w->set=0;w->write.dstBinding=slot;
        w->write.descriptorType=p->bindings[slot].layout.descriptorType;
    }
    // Scatter only the descriptors each native program actually owns. Filling
    // a sparse page must not scan every unused binding for every source row.
    for(uint32_t row=0;row<count;row++) {
        const VkRtMaterialSnapshot *source=rows[row];
        if(!source || !source->pipeline || !source->pipeline->table || !source->pipeline->table->common ||
            source->count!=source->pipeline->table->native_count || (source->count && !source->writes))goto fail_common;
        VkRtMaterial *original=source->pipeline;
        for(uint32_t i=0;i<source->count;i++) {
        uint32_t slot=original->table->native_slots[i];if(slot>=p->count)goto fail_common;
        VkRtMaterialWrite *w=out->writes+slot;
        uint8_t *data=(uint8_t*)(out->descriptors+(size_t)slot*p->resource_capacity);
        unsigned type=w->write.descriptorType;
        if(type==VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER || type==VK_DESCRIPTOR_TYPE_STORAGE_BUFFER)w->write.pBufferInfo=(const void*)data;
        else if(type==VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER || type==VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER)w->write.pTexelBufferView=(const void*)data;
        else w->write.pImageInfo=(const void*)data;
        size_t stride=0;
        // Find a real descriptor for unused rows. Entirely unused bindings stay
        // partially unbound; no null handle is sent to vkUpdateDescriptorSets.
                const VkRtMaterialWrite *v=source->writes+i;
                const VkRtMaterialBinding *b=original->bindings+i;
                if(v->set!=b->set || v->write.dstBinding!=b->layout.binding || v->write.descriptorType!=type ||
                    v->write.descriptorCount!=1 || v->write.dstArrayElement || v->write.pNext)goto fail_common;
                const void *payload;
                if(type==VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER || type==VK_DESCRIPTOR_TYPE_STORAGE_BUFFER){payload=v->write.pBufferInfo;stride=sizeof(VkDescriptorBufferInfo);}
                else if(type==VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER || type==VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER){payload=v->write.pTexelBufferView;stride=sizeof(VkBufferView);}
                else {payload=v->write.pImageInfo;stride=sizeof(VkDescriptorImageInfo);}
                if(!payload)goto fail_common;
                if(!w->write.descriptorCount)for(uint32_t r=0;r<p->resource_capacity;r++)memcpy(data+(size_t)r*stride,payload,stride);
                memcpy(data+(size_t)row*stride,payload,stride);
                w->write.descriptorCount=p->resource_capacity;
        }
    }
    return 1;
fail_common:vk_rt_material_snapshot_free(out);return 0;
}
int vk_rt_material_table_snapshot(VkRtMaterial *base,const VkRtMaterialSnapshot *const *rows,uint32_t count,VkRtMaterialSnapshot *out) {
    // Individual native table kernels still have a fixed row ABI. Only the
    // runtime-mapped colour bank supports the independently sized row buffer.
    if(!base || !base->table || count>base->table->resource_capacity)return 0;
    if(base && base->table && base->table->common==2)return flat_table_snapshot(base,rows,count,0,out);
    if(base && base->table && base->table->common)return common_table_snapshot(base,rows,count,out);
    if (!base || !base->table || !rows || !out || !count || !rows[0] || rows[0]->count!=base->count || (base->count && !rows[0]->writes) || count>base->table->resource_capacity) return 0;
    VkRtMaterial *p=base->table;memset(out,0,sizeof *out);out->pipeline=p;out->count=p->count;
    uint64_t descriptors=(uint64_t)p->count*p->resource_capacity;
    if (descriptors>SIZE_MAX/sizeof(VkDescSlot)) return 0;
    out->writes=calloc(p->count?p->count:1,sizeof *out->writes);
    out->descriptors=calloc(descriptors?descriptors:1,sizeof *out->descriptors);
    if (!out->writes || !out->descriptors) goto fail_table;
    for (uint32_t binding=0;binding<p->count;binding++) {
        const VkRtMaterialWrite *first=rows[0]->writes+binding;
        VkRtMaterialWrite *write=out->writes+binding;*write=*first;
        write->write.descriptorCount=p->resource_capacity;
        uint8_t *data=(uint8_t*)(out->descriptors+(uint64_t)binding*p->resource_capacity);
        VkDescriptorType type=p->bindings[binding].layout.descriptorType;
        size_t stride=0;
        if (type==VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER || type==VK_DESCRIPTOR_TYPE_STORAGE_BUFFER) {
            stride=sizeof(VkDescriptorBufferInfo);write->write.pBufferInfo=(const VkDescriptorBufferInfo*)data;
        } else if (type==VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER || type==VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER) {
            stride=sizeof(VkBufferView);write->write.pTexelBufferView=(const VkBufferView*)data;
        } else if (type<=VK_DESCRIPTOR_TYPE_STORAGE_IMAGE) {
            stride=sizeof(VkDescriptorImageInfo);write->write.pImageInfo=(const VkDescriptorImageInfo*)data;
        } else goto fail_table;
        // Unused descriptors alias a valid row, never an uninitialized handle.
        // Dispatch mapping only selects the actual rows in this page.
        for (uint32_t row=0;row<p->resource_capacity;row++) {
            const VkRtMaterialSnapshot *source=rows[row<count?row:0];
            if (!source || source->count!=base->count || !source->writes) goto fail_table;
            const VkRtMaterialWrite *v=source->writes+binding;
            if (v->set!=p->bindings[binding].set || v->write.dstBinding!=p->bindings[binding].layout.binding ||
                v->write.descriptorType!=type || v->write.descriptorCount!=1 || v->write.dstArrayElement || v->write.pNext) goto fail_table;
            const void *payload=(type==VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER || type==VK_DESCRIPTOR_TYPE_STORAGE_BUFFER)?(const void*)v->write.pBufferInfo:
                (type==VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER || type==VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER)?(const void*)v->write.pTexelBufferView:(const void*)v->write.pImageInfo;
            if (!payload) goto fail_table;memcpy(data+(size_t)row*stride,payload,stride);
        }
    }
    return 1;
fail_table:
    vk_rt_material_snapshot_free(out);return 0;
}
static int record(VkRtMaterial *p,VkCommandBuffer cb,uint64_t fence,const VkRtMaterialWrite *writes,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,uint32_t hits,
    const VkDescriptorBufferInfo *commands,uint32_t batch,const VkDescriptorBufferInfo *parameters,VkAccelerationStructureKHR scene,int independent) {
    int packed=independent&2,bind_only=independent&4;independent&=1;
    if (packed && (!p || !commands || p->vertex || p->traversal)) return 0;
    if (!p || !cb || count!=p->count || (count && !writes) || !input || !output || !hits || (p->vertex && parameters) ||
        (!parameters && hits>p->c->props.limits.maxComputeWorkGroupCount[0]) || count>UINT32_MAX-5 || p->traversal!=(parameters!=NULL)) return 0;
    if (parameters && (!scene || !parameters->buffer || parameters->offset%p->c->props.limits.minStorageBufferOffsetAlignment ||
        parameters->offset>UINT32_MAX || parameters->range<sizeof(RtMaterialTraversalParameters) || parameters->range>p->c->props.limits.maxStorageBufferRange)) return 0;
    // The immutable block is shared; its per-dispatch offset is dynamic and
    // must not allocate a new descriptor pool for every parameter snapshot.
    uint32_t parameter_offset=parameters?(uint32_t)parameters->offset:0;
    VkDescriptorBufferInfo parameter_base;
    if (parameters) { parameter_base=*parameters;parameter_base.offset=0;parameters=&parameter_base; }
    uint32_t slots=hits;
    if (parameters) {
        // Native traversal uses per-workgroup shared records. The two legacy
        // descriptor slots are placeholders, not a per-ray scratch capacity.
        uint64_t limit=(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*8;
        if (!limit) return 0;
        if (slots>limit) slots=(uint32_t)limit;
    }
    // Traversal owns scratch-slot indexing. Its indirect header contains ray
    // counts, not material-prefix offsets; never expose it as the colour queue.
    const VkDescriptorBufferInfo *buffers[]={input,output,commands && !parameters?commands:input};
    for (unsigned i=0;i<2;i++) if (!buffers[i]->buffer || buffers[i]->offset%p->c->props.limits.minStorageBufferOffsetAlignment ||
        buffers[i]->range>p->c->props.limits.maxStorageBufferRange ||
        buffers[i]->range<(parameters?16:p->gather?(i?(uint64_t)slots*sizeof(RtMaterialOutput):sizeof(RtMaterialColourContext)):
            (uint64_t)slots*(p->vertex?(i?sizeof(RtVertexOutput):sizeof(RtVertexInput)):
            4*(i?sizeof(RtMaterialOutput):sizeof(RtMaterialInput))))) return 0;
    if (commands && (!commands->buffer || commands->offset%(parameters?4:p->c->props.limits.minStorageBufferOffsetAlignment) ||
        commands->range>p->c->props.limits.maxStorageBufferRange || commands->range<(uint64_t)(batch+1ull)*sizeof(RtMaterialBatch))) return 0;
    MaterialDescriptors *d=NULL;int reused=0;
    __atomic_add_fetch(&material_requests,1,__ATOMIC_RELAXED);
    if (fence && (commands || parameters)) {
        plat_mutex_lock(&p->lock);
        for (d=p->active;d;d=d->active_next) if (d->fence==fence && d->source==writes &&
            !memcmp(d->buffers,input,sizeof *input) && !memcmp(d->buffers+1,output,sizeof *output) &&
            !memcmp(d->buffers+2,buffers[2],sizeof *buffers[2]) && d->scene==scene &&
            (!parameters || !memcmp(&d->parameters,parameters,sizeof *parameters))) { reused=1;break; }
        plat_mutex_unlock(&p->lock);
        if (!reused && p->common) {
            plat_mutex_lock(&shared_descriptor_lock);
            for (d=shared_descriptors;d;d=d->shared_next) if (d->fence==fence && d->source==writes &&
                !memcmp(d->buffers,input,sizeof *input) && !memcmp(d->buffers+1,output,sizeof *output) &&
                !memcmp(d->buffers+2,buffers[2],sizeof *buffers[2]) && d->scene==scene &&
                (!parameters || !memcmp(&d->parameters,parameters,sizeof *parameters)) &&
                shared_descriptor_layout(p,d->owner)) { reused=1;break; }
            plat_mutex_unlock(&shared_descriptor_lock);
        }
    }
    if (reused) __atomic_add_fetch(&material_reuses,1,__ATOMIC_RELAXED);
    if (!reused) {
    // Every original resource has exactly one complete write. Partially stale
    // descriptor sets are not reused for a later object's material.
    for (uint32_t i=0;i<count;i++) {
        const VkRtMaterialWrite *a=writes+i;const VkRtMaterialBinding *b=p->bindings+i;
        if (a->set!=b->set || a->write.dstBinding!=b->layout.binding || a->write.dstArrayElement || a->write.pNext ||
            (a->write.descriptorCount!=b->layout.descriptorCount && !(p->common && !a->write.descriptorCount) &&
                !(p->common==2 && a->set==0 && a->write.descriptorCount<=b->layout.descriptorCount)) || a->write.descriptorType!=b->layout.descriptorType) return 0;
    }
    plat_mutex_lock(&p->lock);d=p->available;if (d) p->available=d->next;plat_mutex_unlock(&p->lock);
    if (d) { if (vkResetDescriptorPool(p->c->device,d->pool,0)!=VK_SUCCESS) { release(d);return 0; } }
    else {
        d=calloc(1,sizeof *d);if (!d) return 0;d->owner=p;
        VkDescriptorPoolCreateInfo ci={.sType=VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,.maxSets=p->set_count,
            .poolSizeCount=p->size_count,.pPoolSizes=p->sizes};
        if (vkCreateDescriptorPool(p->c->device,&ci,NULL,&d->pool)!=VK_SUCCESS) { free(d);return 0; }
        __atomic_add_fetch(&material_pools,1,__ATOMIC_RELAXED);
    }
    VkDescriptorSet *sets=d->sets;
    // The resource sets: those of an earlier frame when the writes name the same objects, else written now and kept.
    uint64_t dbg_t0=kern_now_ns(),dbg_descriptors=0;
    // A common layout reserves up to 8 * 16 * 4096 descriptors per pool.
    // These bindless tables change with the scene. Keeping six extra copies
    // per program duplicates the full allocation even for a few live rows.
    // Reuse identical sets within this submission as above, then write the
    // current resources directly into the fence-recycled pool below.
    uint64_t hash=p->common?0:14695981039346656037ull,epoch=__atomic_load_n(&vk_descriptor_object_epoch,__ATOMIC_RELAXED);
    for (uint32_t i=0;i<count;i++) {
        const VkWriteDescriptorSet *x=&writes[i].write;
        if (p->common) { dbg_descriptors+=x->descriptorCount;continue; }
        const uint8_t *bytes=NULL;size_t size=0;
        if (x->descriptorCount && x->pImageInfo) { bytes=(const uint8_t*)x->pImageInfo;size=(size_t)x->descriptorCount*sizeof *x->pImageInfo; }
        else if (x->descriptorCount && x->pBufferInfo) { bytes=(const uint8_t*)x->pBufferInfo;size=(size_t)x->descriptorCount*sizeof *x->pBufferInfo; }
        else if (x->descriptorCount) { hash=0;break; } // a write of another sort: not kept
        for (size_t j=0;j<size;j++) hash=(hash^bytes[j])*1099511628211ull;
        dbg_descriptors+=x->descriptorCount;
        hash=(hash^x->dstBinding^((uint64_t)writes[i].set<<32)^((uint64_t)x->descriptorCount<<40))*1099511628211ull;
    }
    uint64_t dbg_t1=kern_now_ns();
    static uint64_t use_serial;KeptSets *kept=NULL;int written_now=0;
    if (hash && fence && p->set_count>2 && p->set_count<=5) {
        plat_mutex_lock(&p->lock);
        if (!p->kept) p->kept=calloc(KEPT_SETS,sizeof *p->kept);
        if (p->kept) {
            KeptSets *oldest=p->kept;
            for (unsigned i=0;i<KEPT_SETS;i++) {
                if (p->kept[i].pool && p->kept[i].hash==hash && p->kept[i].epoch==epoch) { kept=p->kept+i;break; }
                if (p->kept[i].used<oldest->used) oldest=p->kept+i;
            }
            if (!kept) {
                // The place of the least recently used content. Its pool goes when this submission completes:
                // the frames that still bind its sets were submitted before.
                if (oldest->pool) {
                    struct { VkDevice device;VkDescriptorPool pool; } *gone=malloc(sizeof *gone);
                    if (gone) { gone->device=p->c->device;gone->pool=oldest->pool;vk_completion_add(fence,destroy_kept_pool,gone); }
                    oldest->pool=VK_NULL_HANDLE;
                }
                VkDescriptorPoolCreateInfo ci={.sType=VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,.maxSets=p->set_count,
                    .poolSizeCount=p->size_count,.pPoolSizes=p->sizes};
                VkDescriptorSetAllocateInfo all={.sType=VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,.descriptorSetCount=p->set_count,.pSetLayouts=p->sets};
                if (vkCreateDescriptorPool(p->c->device,&ci,NULL,&oldest->pool)==VK_SUCCESS) {
                    all.descriptorPool=oldest->pool;
                    if (vkAllocateDescriptorSets(p->c->device,&all,oldest->sets)==VK_SUCCESS) { kept=oldest;kept->hash=hash;kept->epoch=epoch;written_now=1; }
                    else { vkDestroyDescriptorPool(p->c->device,oldest->pool,NULL);oldest->pool=VK_NULL_HANDLE; }
                } else oldest->pool=VK_NULL_HANDLE;
            }
            if (kept) kept->used=++use_serial;
        }
        if (kept) {
            VkDescriptorSet resource_sets[5];memcpy(resource_sets,kept->sets,sizeof resource_sets);
            if (written_now) {
                VkWriteDescriptorSet *w=calloc((size_t)count+1,sizeof *w);uint32_t n=0;
                if (w) for (uint32_t i=0;i<count;i++) if (writes[i].write.descriptorCount && writes[i].set!=2) { w[n]=writes[i].write;w[n].sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;w[n++].dstSet=resource_sets[writes[i].set]; }
                if (w) vkUpdateDescriptorSets(p->c->device,n,w,0,NULL);
                else { kept->hash=0;kept=NULL; }
                free(w);
            }
        }
        plat_mutex_unlock(&p->lock);
    }
    for (uint32_t i=0;kept && i<count;i++) if (writes[i].write.descriptorCount && writes[i].set==2) kept=NULL; // never seen; the whole path then
    {
        static uint64_t records,from_earlier;
        uint64_t n=__atomic_add_fetch(&records,1,__ATOMIC_RELAXED),k=__atomic_add_fetch(&from_earlier,kept && !written_now,__ATOMIC_RELAXED);
        if (!(n&8191)) rt_log("rt material descriptors: %llu resource sets bound, %llu kept from an earlier frame",(unsigned long long)n,(unsigned long long)k);
        static uint64_t dbg_hash_ns,dbg_keep_ns,dbg_count,dbg_miss,dbg_desc;
        dbg_hash_ns+=dbg_t1-dbg_t0;dbg_keep_ns+=kern_now_ns()-dbg_t1;dbg_count++;dbg_miss+=written_now || !kept;dbg_desc+=dbg_descriptors;
        if (!(n&1023)) { rt_log("rt material descriptors timing: %llu records, %.1f us hashing and %.1f us keeping a record, %.0f descriptors a record, %llu written anew",
            (unsigned long long)dbg_count,dbg_hash_ns/1e3/dbg_count,dbg_keep_ns/1e3/dbg_count,(double)dbg_desc/dbg_count,(unsigned long long)dbg_miss);
            dbg_hash_ns=dbg_keep_ns=dbg_count=dbg_miss=dbg_desc=0; }
    }
    VkDescriptorSetAllocateInfo ai={.sType=VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
        .descriptorPool=d->pool,.descriptorSetCount=kept?1:p->set_count,.pSetLayouts=kept?p->sets+2:p->sets};
    if (vkAllocateDescriptorSets(p->c->device,&ai,kept?sets+2:sets)!=VK_SUCCESS) { release(d);return 0; }
    if (kept) for (unsigned i=0;i<p->set_count;i++) if (i!=2) sets[i]=kept->sets[i];
    VkWriteDescriptorSet *w=calloc((size_t)count+5,sizeof *w);if (!w) { release(d);return 0; }
    uint32_t written=0;
    if (!kept) for (uint32_t i=0;i<count;i++) if(writes[i].write.descriptorCount) { w[written]=writes[i].write;w[written].sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET;w[written++].dstSet=sets[writes[i].set]; }
    for (unsigned i=0;i<3;i++) w[written+i]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
        .dstSet=sets[2],.dstBinding=i,.descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,.pBufferInfo=buffers[i]};
    VkWriteDescriptorSetAccelerationStructureKHR acceleration={.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR,
        .accelerationStructureCount=1,.pAccelerationStructures=&scene};
    if (parameters) {
        w[written+3]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstSet=sets[2],.dstBinding=3,
            .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC,.pBufferInfo=parameters};
        w[written+4]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.pNext=&acceleration,.dstSet=sets[2],.dstBinding=4,
            .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR};
    }
    vkUpdateDescriptorSets(p->c->device,written+(parameters?5:3),w,0,NULL);free(w);
    d->source=writes;d->fence=fence;for (unsigned i=0;i<3;i++) d->buffers[i]=*buffers[i];
    d->scene=scene;if (parameters) d->parameters=*parameters;
    }
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT|VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT,
        .dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT|VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    if (!independent) vkCmdPipelineBarrier2(cb,&dep);vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->pipeline);
    vkCmdBindDescriptorSets(cb,VK_PIPELINE_BIND_POINT_COMPUTE,p->layout,0,p->set_count,d->sets,parameters?1:0,parameters?&parameter_offset:NULL);
    uint32_t push[]={batch,commands!=NULL && !parameters};vkCmdPushConstants(cb,p->layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof push,push);
    const char *nonempty=getenv("XCX_RT_NONEMPTY_DISPATCH");
    if (bind_only) { /* GPU command stream supplies push constants and dispatch. */ }
    else if (commands) vkCmdDispatchIndirect(cb,commands->buffer,commands->offset+(uint64_t)batch*sizeof(RtMaterialBatch)+
        (packed || p->vertex_group>1 || (!p->vertex && !p->traversal && nonempty && !strcmp(nonempty,"1"))?commands->range:0));
    else vkCmdDispatch(cb,p->traversal?(slots/8+(slots%8!=0)):p->vertex_group>1?(slots+p->vertex_group-1)/p->vertex_group:slots,1,1);
    memory.srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;memory.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT;
    if (!independent) vkCmdPipelineBarrier2(cb,&dep);
    if (!reused) {
        if (fence) {
            plat_mutex_lock(&p->lock);d->active_next=p->active;p->active=d;plat_mutex_unlock(&p->lock);
            if (p->common) {
                plat_mutex_lock(&shared_descriptor_lock);d->shared_next=shared_descriptors;shared_descriptors=d;
                plat_mutex_unlock(&shared_descriptor_lock);
            }
            vk_completion_add(fence,recycle,d);
        } else { d->next=p->retained;p->retained=d; }
    }
    return 1;
}
int vk_rt_material_record(VkRtMaterial *p,VkCommandBuffer cb,uint64_t fence,const VkRtMaterialWrite *writes,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,uint32_t hits) {
    return record(p,cb,fence,writes,count,input,output,hits,NULL,0,NULL,VK_NULL_HANDLE,0);
}
int vk_rt_material_batch_record(VkRtMaterial *p,VkCommandBuffer cb,uint64_t fence,const VkRtMaterialWrite *writes,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,uint32_t batch,uint32_t capacity) {
    if (!commands) return 0;return record(p,cb,fence,writes,count,input,output,capacity,commands,batch,NULL,VK_NULL_HANDLE,0);
}
int vk_rt_material_packed_batch_record(VkRtMaterial *p,VkCommandBuffer cb,uint64_t fence,const VkRtMaterialWrite *writes,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,uint32_t batch,uint32_t capacity) {
    if (!commands || !p) return 0;return record(p,cb,fence,writes,count,input,output,capacity,commands,batch,NULL,VK_NULL_HANDLE,2);
}
int vk_rt_material_traversal_record(VkRtMaterial *p,VkCommandBuffer cb,uint64_t fence,const VkRtMaterialWrite *writes,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *parameters,
    VkAccelerationStructureKHR scene,uint32_t rays) {
    if (!parameters) return 0;return record(p,cb,fence,writes,count,input,output,rays,NULL,0,parameters,scene,0);
}
int vk_rt_material_traversal_indirect_record(VkRtMaterial *p,VkCommandBuffer cb,uint64_t fence,const VkRtMaterialWrite *writes,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *parameters,
    VkAccelerationStructureKHR scene,uint32_t rays,const VkDescriptorBufferInfo *commands) {
    if (!parameters || !commands) return 0;
    return record(p,cb,fence,writes,count,input,output,rays,commands,0,parameters,scene,0);
}

int vk_rt_material_traversal_scheduled_record(VkRtMaterial *p,VkCommandBuffer cb,uint64_t fence,const VkRtMaterialWrite *writes,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *parameters,
    VkAccelerationStructureKHR scene,uint32_t rays,const VkDescriptorBufferInfo *commands) {
    if (!fence || !parameters || !commands) return 0;
    return record(p,cb,fence,writes,count,input,output,rays,commands,0,parameters,scene,1);
}

typedef struct { VkDevice device;VkCommandPool pool; } MaterialSequence;
static void release_sequence(void *arg) {
    MaterialSequence *s=arg;vkDestroyCommandPool(s->device,s->pool,NULL);free(s);
}
static int sequence_record(VkCtx *c,uint64_t fence,const VkRtMaterialSnapshot *const *materials,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,
    uint32_t capacity,VkCommandBuffer *result,int trace,int packed,const VkDescriptorBufferInfo *table_commands,const VkDescriptorBufferInfo *gather_input) {
    if (!c || !fence || !materials || !count || !commands || !result) return 0;
    static uint32_t trace_serial;
    const char *serial=getenv("XCX_RT_SERIAL_MATERIALS");
    // The unordered path loses the device during real material evaluation on
    // the target GPU. Keep batches ordered; an explicit diagnostic opt-out
    // permits comparison without changing any material or sample count.
    int ordered=trace || !serial || strcmp(serial,"0");
    const char *predicate_option=getenv("XCX_RT_PREDICATED_MATERIALS");
    int predicated=c->has_conditional_rendering && predicate_option && !strcmp(predicate_option,"1");
    PFN_vkCmdBeginConditionalRenderingEXT predicate_begin=NULL;
    PFN_vkCmdEndConditionalRenderingEXT predicate_end=NULL;
    if (predicated) {
        predicate_begin=(PFN_vkCmdBeginConditionalRenderingEXT)vkGetDeviceProcAddr(c->device,"vkCmdBeginConditionalRenderingEXT");
        predicate_end=(PFN_vkCmdEndConditionalRenderingEXT)vkGetDeviceProcAddr(c->device,"vkCmdEndConditionalRenderingEXT");
        if (!predicate_begin || !predicate_end) return 0;
    }
    uint32_t trace_id=trace?++trace_serial:0;
    if (trace) rt_log("rt material sequence: id=%u submission=%llu batches=%u",trace_id&255u,(unsigned long long)fence,count);
    *result=VK_NULL_HANDLE;MaterialSequence *s=calloc(1,sizeof *s);if (!s) return 0;s->device=c->device;
    VkCommandPoolCreateInfo pool={.sType=VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,.queueFamilyIndex=c->gfx_family};
    if (vkCreateCommandPool(c->device,&pool,NULL,&s->pool)!=VK_SUCCESS) { free(s);return 0; }
    VkCommandBuffer cb;VkCommandBufferAllocateInfo allocation={.sType=VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool=s->pool,.level=VK_COMMAND_BUFFER_LEVEL_SECONDARY,.commandBufferCount=1};
    VkCommandBufferInheritanceInfo inheritance={.sType=VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO};
    VkCommandBufferBeginInfo begin={.sType=VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags=VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT,.pInheritanceInfo=&inheritance};
    if (vkAllocateCommandBuffers(c->device,&allocation,&cb)!=VK_SUCCESS || vkBeginCommandBuffer(cb,&begin)!=VK_SUCCESS) goto fail;
    // Queue prefix sums assign disjoint input/output intervals to each batch.
    // Native shader translation rejects resource side effects. Synchronize the
    // whole set of independent batches, not every (usually empty) dispatch.
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT|VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT,
        .dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT|VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT};
    VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    if (predicated) {
        memory.dstStageMask|=VK_PIPELINE_STAGE_2_CONDITIONAL_RENDERING_BIT_EXT;
        memory.dstAccessMask|=VK_ACCESS_2_CONDITIONAL_RENDERING_READ_BIT_EXT;
    }
    vkCmdPipelineBarrier2(cb,&dependency);
    for (uint32_t i=0;i<count;i++) {
        const VkRtMaterialSnapshot *m=materials[i];if (!m || !m->pipeline) continue;
        const VkDescriptorBufferInfo *selected_commands=table_commands && m->pipeline->resource_capacity>1?table_commands:commands;
        if (predicated) {
            VkConditionalRenderingBeginInfoEXT predicate={.sType=VK_STRUCTURE_TYPE_CONDITIONAL_RENDERING_BEGIN_INFO_EXT,
                .buffer=selected_commands->buffer,.offset=selected_commands->offset+(VkDeviceSize)i*sizeof(RtMaterialBatch)};
            predicate_begin(cb,&predicate);
        }
        if (trace) {
            rt_log("rt material trace: sequence=%u batch=%u shader-fnv1a=%016llx vertex=%d",trace_id&255u,i,(unsigned long long)m->pipeline->shader_key,m->pipeline->vertex);
            rec_crumb(cb,VK_CRUMB_RT_MATERIAL,((uint64_t)(trace_id&255u)<<20)|((uint64_t)(i&0x7ffffu)*2));
        }
        // Diagnostic traces serialize batches so a later pipeline cannot run
        // ahead of the last completed marker. Normal sequences stay parallel.
        if (m->pipeline->traversal || m->pipeline->pair ||
            !record(m->pipeline,cb,fence,m->writes,m->count,m->pipeline->gather?gather_input:input,output,capacity,selected_commands,i,NULL,VK_NULL_HANDLE,!ordered|(packed?2:0))) goto fail;
        if (predicated) predicate_end(cb);
        if (trace) rec_crumb(cb,VK_CRUMB_RT_MATERIAL,((uint64_t)(trace_id&255u)<<20)|((uint64_t)(i&0x7ffffu)*2+1));
    }
    memory.srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT;memory.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT;
    vkCmdPipelineBarrier2(cb,&dependency);
    if (vkEndCommandBuffer(cb)!=VK_SUCCESS) goto fail;
    vk_completion_add(fence,release_sequence,s);*result=cb;return 1;
fail:
    release_sequence(s);return 0;
}
int vk_rt_material_sequence_record(VkCtx *c,uint64_t fence,const VkRtMaterialSnapshot *const *materials,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,
    uint32_t capacity,VkCommandBuffer *result) {
    const char *trace=getenv("XCX_RT_TRACE_ALL");
    return sequence_record(c,fence,materials,count,input,output,commands,capacity,result,trace && !strcmp(trace,"1"),0,NULL,NULL);
}
int vk_rt_material_packed_sequence_record(VkCtx *c,uint64_t fence,const VkRtMaterialSnapshot *const *materials,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,
    uint32_t capacity,VkCommandBuffer *result) {
    const char *trace=getenv("XCX_RT_TRACE_ALL");
    return sequence_record(c,fence,materials,count,input,output,commands,capacity,result,trace && !strcmp(trace,"1"),1,NULL,NULL);
}
int vk_rt_material_sequence_traced_record(VkCtx *c,uint64_t fence,const VkRtMaterialSnapshot *const *materials,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,
    uint32_t capacity,VkCommandBuffer *result) {
    return sequence_record(c,fence,materials,count,input,output,commands,capacity,result,1,0,NULL,NULL);
}

int vk_rt_material_table_sequence_record(VkCtx *c,uint64_t fence,const VkRtMaterialSnapshot *const *materials,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,
    const VkDescriptorBufferInfo *table_commands,uint32_t capacity,VkCommandBuffer *result) {
    return sequence_record(c,fence,materials,count,input,output,commands,capacity,result,0,1,table_commands,NULL);
}

typedef struct { VkBuffer buffer;VmaAllocation allocation;VkDeviceAddress address; } GeneratedBuffer;
struct VkRtGeneratedMaterialPlan {
    VkCtx *c;RtGeneratedCommands *groups;uint32_t count,capacity,legacy_count;
    uint32_t *starts,*leaders,*legacy;uint32_t job_stride;
    uint64_t *scratch_offsets;
    const VkRtMaterialSnapshot *const *materials;
    VkDescriptorBufferInfo input,output,commands,table_commands,gather_input;
    uint64_t fence,scratch_bytes;uint32_t material_count;int indirect_control,nv_initialized;
    GeneratedBuffer metadata,jobs,scratch;
};
static void release_generated_sequence(void *arg) {
    VkRtGeneratedMaterialPlan *s=arg;
    if (s->groups) for (uint32_t i=0;i<s->count;i++) rt_generated_destroy(s->groups+i);
    free(s->groups);free(s->starts);free(s->leaders);free(s->legacy);free(s->scratch_offsets);
    GeneratedBuffer *buffers[]={&s->metadata,&s->jobs,&s->scratch};
    for (unsigned i=0;i<3;i++) if (buffers[i]->buffer) vmaDestroyBuffer(s->c->vma,buffers[i]->buffer,buffers[i]->allocation);
    free(s);
}
static int generated_buffer(VkCtx *c,GeneratedBuffer *out,uint64_t bytes,uint64_t alignment,uint32_t types,
    VkBufferUsageFlags2KHR usage,const void *data) {
    VkBufferUsageFlags2CreateInfoKHR flags={.sType=VK_STRUCTURE_TYPE_BUFFER_USAGE_FLAGS_2_CREATE_INFO_KHR,
        .usage=usage|VK_BUFFER_USAGE_2_SHADER_DEVICE_ADDRESS_BIT_KHR};
    VkBufferCreateInfo info={.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,.pNext=&flags,.size=bytes?bytes:16};
    VmaAllocationCreateInfo allocation={.usage=VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,.memoryTypeBits=types,
        .flags=data?VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT|VMA_ALLOCATION_CREATE_MAPPED_BIT:0};
    VmaAllocationInfo mapped;
    if (vmaCreateBufferWithAlignment(c->vma,&info,&allocation,alignment?alignment:16,&out->buffer,&out->allocation,&mapped)!=VK_SUCCESS) return 0;
    if (data) {
        memcpy(mapped.pMappedData,data,bytes);
        if (vmaFlushAllocation(c->vma,out->allocation,0,bytes)!=VK_SUCCESS) return 0;
    }
    VkBufferDeviceAddressInfo address={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=out->buffer};
    out->address=vkGetBufferDeviceAddress(c->device,&address);return out->address!=0;
}
// Each native pipeline belongs to one live execution set. Late programs can
// temporarily form separate sets. After their last submitted use completes,
// consolidate compatible sets without a GPU wait or overlapping registrations.
static int generated_compatible(const VkRtMaterial *a,const VkRtMaterial *b) {
    if (a->count!=b->count || a->set_count!=b->set_count || a->resource_capacity!=b->resource_capacity || a->gather!=b->gather) return 0;
    for(uint32_t i=0;i<a->count;i++) {
        const VkRtMaterialBinding *x=a->bindings+i,*y=b->bindings+i;
        if(x->set!=y->set || x->layout.binding!=y->layout.binding || x->layout.descriptorType!=y->layout.descriptorType ||
            x->layout.descriptorCount!=y->layout.descriptorCount || x->layout.stageFlags!=y->layout.stageFlags ||
            x->layout.pImmutableSamplers || y->layout.pImmutableSamplers)return 0;
    }
    return 1;
}
static void program_bank_lock(void *arg){plat_mutex_lock(arg);}
static void program_bank_unlock(void *arg){plat_mutex_unlock(arg);}
void vk_rt_material_prepare_programs(VkRtMaterial *p) {
    if(!p)return;
    vk_rt_material_prepare_programs(p->table);vk_rt_material_prepare_programs(p->alpha);
    const char *option=getenv("XCX_RT_GROWING_PROGRAM_BANK");
    if(p->c->has_rt_nv_generated_commands || !p->common || !p->c->has_rt_generated_commands || p->generated_cache || (option && !strcmp(option,"0")))return;
    GeneratedProgramCache *cache=program_banks;
    for(;cache;cache=cache->next)if(cache->members[0]->c==p->c && cache->count<cache->bank->capacity &&
        generated_compatible(cache->members[0],p))break;
    uint32_t index=0;
    if(cache) {
        plat_mutex_lock(&cache->publish_lock);
        VkResult result=rt_generated_bank_append(cache->bank,p->pipeline,&index);
        plat_mutex_unlock(&cache->publish_lock);
        if(result!=VK_SUCCESS)return;
        cache->members[index]=p;cache->pipelines[index]=p->pipeline;cache->count++;
        __atomic_add_fetch(&cache->references,1,__ATOMIC_RELAXED);
    } else {
        uint32_t capacity=p->c->rt_generated_max_programs;
        // Resource-page dimension, not a shader limit: overflow opens another
        // bank and retains every exact program. No whole-scene max-detail cap.
        if(capacity>COMMON_ROWS)capacity=COMMON_ROWS;
        if(!capacity)return;
        cache=calloc(1,sizeof *cache);if(!cache)return;
        cache->bank=calloc(1,sizeof *cache->bank);
        cache->members=calloc(capacity,sizeof *cache->members);
        cache->pipelines=calloc(capacity,sizeof *cache->pipelines);
        if(!cache->bank || !cache->members || !cache->pipelines ||
            rt_generated_bank_create(cache->bank,p->c->device,p->layout,p->pipeline,capacity)!=VK_SUCCESS) {
            free(cache->bank);free(cache->members);free(cache->pipelines);free(cache);return;
        }
        cache->owner=cache->bank->commands;cache->members[0]=p;cache->pipelines[0]=p->pipeline;
        cache->references=2;cache->count=1; // Published material plus worker-list anchor.
        cache->next=program_banks;program_banks=cache;
        rt_log("rt material program bank: reserved %u distinct slots off render thread, common=%d fused=%d",capacity,p->common,p->gather);
    }
    // Cache lock in the worker publishes this initialized pair to the renderer.
    p->generated_cache=cache;p->generated_index=index;
}
void vk_rt_material_program_banks_shutdown(void) {
    // Worker has joined and all cached material objects have been destroyed;
    // bank anchors keep initial/native/placeholder pipeline handles alive until
    // this point, after all GPU submissions and recorder work have completed.
    while(program_banks) {
        GeneratedProgramCache *next=program_banks->next;
        release_generated_programs(program_banks);program_banks=next;
    }
}
static int consolidate_generated_programs(VkCtx *c,const VkRtMaterialSnapshot *const *materials,
    const uint32_t *groups,uint32_t count) {
    uint32_t capacity=c->rt_generated_max_programs;if(!capacity)return 0;
    VkRtMaterial **members=malloc((size_t)capacity*sizeof *members);
    GeneratedProgramCache **old=malloc((size_t)count*sizeof *old);
    if(!members || !old){free(members);free(old);return 0;}
    uint64_t done=vk_sync_fence_done();
    for(uint32_t first=0;first<count;first++) {
        if(groups[first]==UINT32_MAX || !materials[first] || !materials[first]->pipeline)continue;
        VkRtMaterial *base=materials[first]->pipeline;
        if(base->generated_cache && (base->generated_cache->bank || base->generated_cache->last_fence>done))continue;
        uint32_t n=0,old_count=0;
        for(uint32_t i=first;i<count;i++) {
            if(groups[i]==UINT32_MAX || !materials[i])continue;
            VkRtMaterial *p=materials[i]->pipeline;
            if(!p || !generated_compatible(base,p))continue;
            GeneratedProgramCache *cache=p->generated_cache;
            if(cache) {
                if(cache->bank || cache->last_fence>done)continue;
                uint32_t j=0;while(j<old_count && old[j]!=cache)j++;
                if(j<old_count || cache->references>capacity-n)continue;
                old[old_count++]=cache;
                for(j=0;j<cache->count;j++)if(cache->members[j])members[n++]=cache->members[j];
            } else {
                uint32_t j=0;while(j<n && members[j]!=p)j++;
                if(j==n && n<capacity)members[n++]=p;
            }
        }
        // One existing set alone needs no replacement; entirely new programs
        // are handled by the ordinary constructor below.
        if(!old_count || (old_count==1 && n==old[0]->references))continue;
        GeneratedProgramCache *next=calloc(1,sizeof *next);
        if(!next)goto fail;
        next->pipelines=malloc((size_t)n*sizeof *next->pipelines);
        next->members=malloc((size_t)n*sizeof *next->members);
        if(!next->pipelines || !next->members){free(next->pipelines);free(next->members);free(next);goto fail;}
        for(uint32_t i=0;i<n;i++){next->pipelines[i]=members[i]->pipeline;next->members[i]=members[i];}
        // Destroy the old registrations BEFORE creating their replacement.
        // Re-registering a pipeline in simultaneous sets failed the device test.
        // No pending command can reference these sets (last_fence <= done).
        for(uint32_t i=0;i<old_count;i++) {
            GeneratedProgramCache *cache=old[i];rt_generated_destroy(&cache->owner);
            for(uint32_t j=0;j<cache->count;j++) {
                if(cache->members[j])cache->members[j]->generated_cache=NULL;
                else vkDestroyPipeline(c->device,cache->pipelines[j],NULL);
            }
            free(cache->members);free(cache->pipelines);free(cache);
        }
        if(rt_generated_create(&next->owner,c->device,base->layout,next->pipelines,n,1)!=VK_SUCCESS) {
            // Every surviving pipeline still owns its original shader handle.
            // The caller can use the exact indirect path and retry next frame.
            free(next->pipelines);free(next->members);free(next);goto fail;
        }
        next->references=next->count=n;
        for(uint32_t i=0;i<n;i++){members[i]->generated_cache=next;members[i]->generated_index=i;}
    }
    free(members);free(old);return 1;
fail:free(members);free(old);return 0;
}
static int prepare_generated_programs(VkCtx *c,const VkRtMaterialSnapshot *const *materials,
    const uint32_t *groups,uint32_t count) {
    if(c->has_rt_nv_generated_commands)return 1;
    if(!consolidate_generated_programs(c,materials,groups,count))return 0;
    VkRtMaterial **members=malloc((size_t)count*sizeof *members);
    VkPipeline *pipelines=malloc((size_t)count*sizeof *pipelines);
    if(!members || !pipelines){free(members);free(pipelines);return 0;}
    for(uint32_t first=0;first<count;first++) {
        if(groups[first]==UINT32_MAX || !materials[first])continue;
        VkRtMaterial *base=materials[first]->pipeline;
        if(!base || base->generated_cache)continue;
        uint32_t n=0;
        for(uint32_t i=first;i<count && n<c->rt_generated_max_programs;i++) {
            if(groups[i]==UINT32_MAX || !materials[i])continue;
            VkRtMaterial *p=materials[i]->pipeline;
            if(!p || p->generated_cache || !generated_compatible(base,p))continue;
            uint32_t j=0;while(j<n && members[j]!=p)j++;
            if(j<n)continue;
            members[n]=p;pipelines[n++]=p->pipeline;
        }
        GeneratedProgramCache *cache=calloc(1,sizeof *cache);
        if(!n || !cache){free(cache);free(members);free(pipelines);return 0;}
        cache->pipelines=malloc((size_t)n*sizeof *cache->pipelines);
        cache->members=malloc((size_t)n*sizeof *cache->members);
        if(!cache->pipelines || !cache->members || rt_generated_create(&cache->owner,c->device,base->layout,pipelines,n,1)!=VK_SUCCESS) {
            free(cache->members);free(cache->pipelines);free(cache);free(members);free(pipelines);return 0;
        }
        memcpy(cache->pipelines,pipelines,(size_t)n*sizeof *pipelines);
        memcpy(cache->members,members,(size_t)n*sizeof *members);
        cache->references=cache->count=n;
        for(uint32_t i=0;i<n;i++){members[i]->generated_cache=cache;members[i]->generated_index=i;}
    }
    free(members);free(pipelines);return 1;
}
// The pipeline and its push layout already outlive recorded work. Keep one
// immutable NV token layout on the same owner. The submission borrows it,
// never another frame's stream buffers, scratch memory or dispatch count.
static VkResult nv_material_commands(VkRtMaterial *p,RtGeneratedCommands *commands,uint32_t count) {
    RtGeneratedCommands *owner=&p->nv_template;
    plat_mutex_lock(&p->lock);
    VkResult result=VK_SUCCESS;
    if (!owner->nv_layout) result=rt_generated_create_nv(owner,p->c->device,p->layout,count);
    if (result==VK_SUCCESS) {
        *commands=*owner;commands->nv_destroy=NULL;
        if (commands->capacity!=count) rt_generated_resize_nv(commands,count);
    }
    plat_mutex_unlock(&p->lock);
    return result;
}
int vk_rt_material_generated_prepare(VkCtx *c,uint64_t fence,
    const VkRtMaterialSnapshot *const *materials,uint32_t count,const uint32_t *groups,uint32_t group_count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,const VkDescriptorBufferInfo *table_commands,
    uint32_t capacity,VkRtGeneratedMaterialJobs *jobs) {
    if (!c || !c->has_rt_generated_commands || !fence || !materials || !count || count>UINT32_MAX/4 ||
        !groups || !group_count || group_count>count || !input || !output || !commands || !table_commands || !jobs) return 0;
    memset(jobs,0,sizeof *jobs);
    if(!prepare_generated_programs(c,materials,groups,count))return 0;
    // Reserve sets for this submission before any later pass can consolidate
    // them. Failed preparation conservatively retains this fence reservation.
    for(uint32_t i=0;i<count;i++)if(groups[i]!=UINT32_MAX && materials[i] && materials[i]->pipeline) {
        GeneratedProgramCache *cache=materials[i]->pipeline->generated_cache;
        if(cache && cache->last_fence<fence)cache->last_fence=fence;
    }
    VkRtGeneratedMaterialPlan *s=calloc(1,sizeof *s);if (!s) return 0;s->c=c;
    s->job_stride=c->has_rt_nv_generated_commands?sizeof(RtGeneratedJobNV):sizeof(RtGeneratedJob);
    s->materials=materials;s->capacity=capacity;s->fence=fence;s->material_count=count;
    const char *control=getenv("XCX_RT_GENERATED_INDIRECT_CONTROL");
    s->indirect_control=control && !strcmp(control,"1");
    s->input=*input;s->output=*output;s->commands=*commands;s->table_commands=*table_commands;
    s->groups=calloc(count,sizeof *s->groups);
    s->starts=calloc(count,sizeof *s->starts);s->leaders=calloc(count,sizeof *s->leaders);s->legacy=malloc((size_t)count*4);
    s->scratch_offsets=calloc(count,sizeof *s->scratch_offsets);
    uint32_t *metadata=malloc((size_t)count*16),*assigned=malloc((size_t)count*4);
    if (!s->groups || !metadata || !assigned || !s->starts || !s->leaders || !s->legacy || !s->scratch_offsets) goto fail;
    for (uint32_t i=0;i<count*4u;i++) metadata[i]=UINT32_MAX;
    for(uint32_t i=0;i<count;i++) {
        assigned[i]=UINT32_MAX;
        if(groups[i]==UINT32_MAX)continue;
        const VkRtMaterialSnapshot *m=materials[i];
        if(!m || !m->pipeline || m->pipeline->resource_capacity<2 || (c->has_rt_nv_generated_commands?!m->pipeline->nv_address:!m->pipeline->generated_cache))goto fail;
        uint32_t g=0;
        while(g<s->count) {
            uint32_t leader=s->leaders[g];
            if(groups[leader]==groups[i] && (c->has_rt_nv_generated_commands?generated_compatible(materials[leader]->pipeline,m->pipeline):materials[leader]->pipeline->generated_cache==m->pipeline->generated_cache))break;
            g++;
        }
        if(g==s->count)s->leaders[s->count++]=i;
        assigned[i]=g;
    }
    uint32_t total=0,types=UINT32_MAX;uint64_t scratch_bytes=0,scratch_alignment=16;
    for (uint32_t group=0;group<s->count;group++) {
        uint32_t n=0;s->starts[group]=total;
        VkRtMaterial *first=materials[s->leaders[group]]->pipeline;
        for (uint32_t i=0;i<count;i++) if (assigned[i]==group) {
            VkRtMaterial *p=materials[i]->pipeline;
            metadata[i*4]=group;metadata[i*4+1]=total;metadata[i*4+2]=c->has_rt_nv_generated_commands?(uint32_t)p->nv_address:p->generated_index;metadata[i*4+3]=c->has_rt_nv_generated_commands?(uint32_t)(p->nv_address>>32):0;n++;
        }
        if (!n || n>c->rt_generated_max_sequences) goto fail;
        GeneratedProgramCache *cache=first->generated_cache;
        VkResult created;
        if(c->has_rt_nv_generated_commands)created=nv_material_commands(first,s->groups+group,n);
        else {
            if(cache->bank)plat_mutex_lock(&cache->publish_lock);
            created=rt_generated_create_shared(s->groups+group,c->device,first->layout,cache->owner.programs,n);
            if(cache->bank)plat_mutex_unlock(&cache->publish_lock);
            if(cache->bank) {
                s->groups[group].host_sync=&cache->publish_lock;
                s->groups[group].host_lock=program_bank_lock;s->groups[group].host_unlock=program_bank_unlock;
            }
        }
        if(created!=VK_SUCCESS)goto fail;
        total+=n;const VkMemoryRequirements *memory=&s->groups[group].scratch;
        uint64_t alignment=memory->alignment?memory->alignment:16;
        uint64_t size=memory->size?memory->size:16;
        if (scratch_bytes>UINT64_MAX-(alignment-1)) goto fail;
        uint64_t offset=(scratch_bytes+alignment-1)&~(alignment-1);
        if (size>UINT64_MAX-offset) goto fail;
        s->scratch_offsets[group]=offset;scratch_bytes=offset+size;
        const char *parallel=getenv("XCX_RT_PARALLEL_GENERATED_GROUPS");
        s->groups[group].external_sync=!(parallel && !strcmp(parallel,"0"));
        if (scratch_alignment<memory->alignment) scratch_alignment=memory->alignment;
        types&=memory->memoryTypeBits;
    }
    if (!s->count || !types || !generated_buffer(c,&s->metadata,(uint64_t)count*16,16,0,VK_BUFFER_USAGE_2_STORAGE_BUFFER_BIT_KHR,metadata) ||
        !generated_buffer(c,&s->jobs,(uint64_t)s->count*16+(uint64_t)total*s->job_stride,16,0,
            VK_BUFFER_USAGE_2_STORAGE_BUFFER_BIT_KHR|VK_BUFFER_USAGE_2_INDIRECT_BUFFER_BIT_KHR,NULL) ||
        !generated_buffer(c,&s->scratch,scratch_bytes,scratch_alignment,types,c->has_rt_nv_generated_commands?VK_BUFFER_USAGE_2_INDIRECT_BUFFER_BIT_KHR:VK_BUFFER_USAGE_2_PREPROCESS_BUFFER_BIT_EXT,NULL)) goto fail;
    for (uint32_t i=0;i<count;i++) if (groups[i]==UINT32_MAX && materials[i] && materials[i]->pipeline) {
        s->legacy[s->legacy_count++]=i;
    }
    if(c->has_rt_nv_generated_commands)for(uint32_t g=0;g<s->count;g++) {
        s->groups[g].nv_jobs=s->jobs.buffer;s->groups[g].nv_jobs_base=s->jobs.address;
        s->groups[g].nv_scratch=s->scratch.buffer;s->groups[g].nv_scratch_base=s->scratch.address;
    }
    s->scratch_bytes=scratch_bytes;
    const char *audit=getenv("XCX_RT_GENERATED_AUDIT");
    if (audit && !strcmp(audit,"1")) {
        rt_log("rt generated buffers: fence=%llu metadata=%llx+%llu jobs=%llx+%llu scratch=%llx+%llu groups=%u programs=%u indirect-control=%d",
            (unsigned long long)fence,(unsigned long long)s->metadata.address,(unsigned long long)count*16,
            (unsigned long long)s->jobs.address,(unsigned long long)s->count*16+(unsigned long long)total*s->job_stride,
            (unsigned long long)s->scratch.address,(unsigned long long)scratch_bytes,s->count,total,s->indirect_control);
    }
    *jobs=(VkRtGeneratedMaterialJobs){s->metadata.address,s->jobs.address,s->count,s};
    vk_completion_add(fence,release_generated_sequence,s);
    free(metadata);free(assigned);return 1;
fail:
    free(metadata);free(assigned);release_generated_sequence(s);return 0;
}
int vk_rt_material_generated_record(VkRtGeneratedMaterialPlan *s,VkCommandBuffer cb) {
    if(!s || !cb)return 0;
    if (s->indirect_control) {
        // Keep the identical cross-program resource pages and GPU work lists;
        // change only how their exact native programs are dispatched.
        for(uint32_t i=0;i<s->material_count;i++) {
            const VkRtMaterialSnapshot *m=s->materials[i];if(!m || !m->pipeline)continue;
            const VkDescriptorBufferInfo *commands=m->pipeline->resource_capacity>1?&s->table_commands:&s->commands;
            if(!record(m->pipeline,cb,s->fence,m->writes,m->count,m->pipeline->gather?&s->gather_input:&s->input,&s->output,s->capacity,commands,i,NULL,VK_NULL_HANDLE,2))return 0;
        }
        return 1;
    }
    if(s->c->has_rt_nv_generated_commands && !s->nv_initialized) {
        PFN_vkCmdUpdatePipelineIndirectBufferNV update=(PFN_vkCmdUpdatePipelineIndirectBufferNV)vkGetDeviceProcAddr(s->c->device,"vkCmdUpdatePipelineIndirectBufferNV");
        for(uint32_t i=0;i<s->material_count;i++)if(s->materials[i] && s->materials[i]->pipeline) {
            VkRtMaterial *p=s->materials[i]->pipeline;
            if(p->nv_address && !p->nv_initialized) {
                // Ordered on the renderer's command stream, once before any use.
                // Pipeline metadata and handle share the cached material lifetime.
                rec_pipeline_indirect_nv(update,cb,p->pipeline);p->nv_initialized=1;
            }
        }
    }
    s->nv_initialized=1;
    // Program queues own disjoint output quads, resource tables are read-only,
    // and every page owns a separate preprocessing slice. Only the surrounding
    // producer/consumer stages need a dependency; pages can execute together.
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT};
    VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(cb,&dependency);
    for(uint32_t group=0;group<s->count;group++) {
        uint32_t i=s->leaders[group];const VkRtMaterialSnapshot *m=s->materials[i];
        if(!record(m->pipeline,cb,s->fence,m->writes,m->count,m->pipeline->gather?&s->gather_input:&s->input,&s->output,s->capacity,&s->table_commands,i,NULL,VK_NULL_HANDLE,1|2|4))return 0;
        // VUID-vkCmdExecuteGeneratedCommandsEXT-indirectCommandsLayout-11053:
        // bind the cohort's initial shader state, even for another page leader.
        if(!s->c->has_rt_nv_generated_commands)vkCmdBindPipeline(cb,VK_PIPELINE_BIND_POINT_COMPUTE,m->pipeline->generated_cache->pipelines[0]);
        const char *audit=getenv("XCX_RT_GENERATED_AUDIT");
        if(audit && !strcmp(audit,"1"))rec_crumb(cb,VK_CRUMB_RT_MATERIAL,(uint64_t)group*2);
        rec_generated_commands(s->groups+group,cb,s->jobs.address+(uint64_t)s->count*16+(uint64_t)s->starts[group]*s->job_stride,
            s->jobs.address+(uint64_t)group*16,s->scratch.address+s->scratch_offsets[group],s->groups[group].scratch.size);
        if(audit && !strcmp(audit,"1"))rec_crumb(cb,VK_CRUMB_RT_MATERIAL,(uint64_t)group*2+1);
    }
    vkCmdPipelineBarrier2(cb,&dependency);
    for(uint32_t j=0;j<s->legacy_count;j++) {
        uint32_t i=s->legacy[j];const VkRtMaterialSnapshot *m=s->materials[i];
        const VkDescriptorBufferInfo *commands=m->pipeline->resource_capacity>1?&s->table_commands:&s->commands;
        if(!record(m->pipeline,cb,s->fence,m->writes,m->count,m->pipeline->gather?&s->gather_input:&s->input,&s->output,s->capacity,commands,i,NULL,VK_NULL_HANDLE,2))return 0;
    }
    return 1;
}

int vk_rt_material_is_gather(const VkRtMaterial *p) { return p && p->gather; }
void vk_rt_material_generated_gather(VkRtGeneratedMaterialPlan *p,const VkDescriptorBufferInfo *input) {
    if(p && input)p->gather_input=*input;
}
int vk_rt_material_gather_sequence_record(VkCtx *c,uint64_t fence,const VkRtMaterialSnapshot *const *materials,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,
    const VkDescriptorBufferInfo *table_commands,const VkDescriptorBufferInfo *gather_input,uint32_t capacity,VkCommandBuffer *result) {
    return sequence_record(c,fence,materials,count,input,output,commands,capacity,result,0,1,table_commands,gather_input);
}
