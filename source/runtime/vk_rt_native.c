#include "vk_rt_native.h"
#include "rt_material_traversal.h"
#include "rt_material_layers.h"
#include "rt_material_blend.h"
#include "rt_compute_chain.h"
#include "rt_material_order.h"
#include "host.h"
#include "platform/platform.h"
#include <stdlib.h>
#include <string.h>
#include "cfg.h"
#include "pt_options.h"
// Every getenv below names a start-up switch by a string literal.
#define getenv cfg_env
// vk_dlss.c: the Ray Reconstruction guide images for a scene of this size, 0 when it is off.
int vk_dlss_rr_guides(uint32_t w,uint32_t h,VkDescriptorImageInfo views[3],VkImage images[3],int *state);
// XCX_RT_BLOOM=0 leaves the game's own bloom brightness (diagnostic).
static int bloom_on(void) { static int on=-1;if (on<0) { const char *v=getenv("XCX_RT_BLOOM");on=!v || strcmp(v,"0"); } return on; }
static int path_debug(void) { const char *v=getenv("XCX_RT_PATH_DEBUG");return v && !strcmp(v,"1"); }
static int path_filter(void) { if (pt.ui) return pt.v.FILTER!=0; const char *v=getenv("XCX_RT_PATH_FILTER");return !v || strcmp(v,"0"); }
typedef struct NativeScratch {
    VkCtx *c;VkBuffer buffer;VmaAllocation allocation;uint64_t bytes;uint32_t refs;
} NativeScratch;
typedef struct {
    VkCtx *c;VkBuffer buffer;VmaAllocation allocation;VkDeviceAddress address;uint64_t bytes;
    NativeScratch *scratch;
    // Only CPU-authored, shader-read-only metadata may retain an exact copy.
    uint8_t *shadow;uint64_t shadow_valid;
    // The scene tables of one frame are uploaded by every pass that traces
    // them. token names the tables this buffer already holds in full.
    uint64_t token,token_bytes;
    // The resident rows this buffer holds (VkRtNativeFrame resident_serial, resident_generation, resident_rows).
    uint64_t resident_serial,resident_generation;uint32_t resident_rows;
} NativeBuffer;
typedef struct NativeParameters NativeParameters;
struct NativeParameters {
    NativeParameters *next;VkRtNative *owner;VkBuffer buffer;VmaAllocation allocation;
    uint8_t *mapped;uint64_t fence;uint32_t used,bytes;
};
enum { INSTANCES,DRAWS,GEOMETRY,BATCHES,LIGHTS,RECEIVERS,RESULTS,RAYS,HITS,SORTED,INPUTS,OUTPUTS,FINAL_MATERIALS,TRAVERSAL,VISIBILITY,ACCUMULATION,SHADOW_RAYS,SHADOW_HITS,EMITTERS,VERTEX_INPUTS,VERTEX_OUTPUTS,VERTEX_BATCHES,DIRECT,LAYERS,SHADOW_LAYERS,CANDIDATES,SHADOW_CANDIDATES,BATCH_READBACK,PIXEL_MAP,PIXEL_COUNT,COMPACT_RAYS,SHADOW_COMPACT_RAYS,RESOURCE_MAP,PAIRED_VISIBILITY,COLOUR_COMMANDS,COLOUR_MAP,GATHER_CONTEXT,VISIBILITY_WORK,COLOUR_PROGRAMS,VERTEX_CACHE,HISTORY_A,HISTORY_B,HISTORY_HEADER,PANEL_LIGHTS,NATIVE_BUFFERS };
static const unsigned temporary_buffers[]={RECEIVERS,RESULTS,RAYS,HITS,SORTED,INPUTS,OUTPUTS,FINAL_MATERIALS,
    ACCUMULATION,SHADOW_RAYS,SHADOW_HITS,VERTEX_INPUTS,VERTEX_OUTPUTS,LAYERS,SHADOW_LAYERS,CANDIDATES,SHADOW_CANDIDATES,COMPACT_RAYS,SHADOW_COMPACT_RAYS,PAIRED_VISIBILITY,COLOUR_COMMANDS};
enum { TEMPORARY_BUFFERS=sizeof temporary_buffers/sizeof *temporary_buffers };
typedef struct { VkRtMaterialSnapshot *materials;uint32_t count; } TraversalTables;
typedef struct TraversalSequence TraversalSequence;
struct TraversalSequence {
    TraversalSequence *next;VkDevice device;VkCommandPool pool;VkCommandBuffer commands;
    RtMaterialTraversalParameters parameters;VkDescriptorBufferInfo input,output;
    VkAccelerationStructureKHR scene;int forward_only;
};
struct VkRtNative {
    VkCtx *c;VkRtHybrid *hybrid;NativeBuffer buffers[NATIVE_BUFFERS];uint32_t capacity;
    VmaPool working_pools[VK_MAX_MEMORY_TYPES];
    VkMemoryPriorityAllocateInfoEXT working_priority;
    NativeScratch *scratch;
    int unified_traversal,tile_recording;
    uint64_t bake_fence;
    // Accepted pixel count of each lighting draw of the previous frame, plus one
    // (zero: unknown), by the draw's position in its frame. See predicted_pixels.
    uint32_t accepted[8],accepted_sequence,accepted_draw;
    RtNativeEmitter *emitters;uint32_t emitter_capacity;
    uint8_t *forward_emitters;uint32_t forward_capacity,forward_count;
    uint8_t *traversal_batches;uint32_t traversal_capacity;
    uint8_t *active_batches;uint32_t active_capacity;
    NativeParameters *parameters;PlatMutex parameter_lock;
    TraversalTables *tables;uint32_t *resource_map,*candidate_slots;uint32_t table_capacity;
    TraversalSequence *traversal_sequences; // borrowed until this draw's completion fence
    // Path-traced lighting history (rt_native_accumulate.comp): two screen
    // sized record buffers that swap every frame, and the camera each was
    // written with. history_valid says the other buffer holds last frame.
    uint32_t history_sequence,history_current,history_tag,history_options;
    int history_valid;uint64_t history_pixels,history_address[2];
    float history_world[2][3][4],history_projection[2][4];
    float history_origin[2][3];
};
static void parameters_complete(void *arg) {
    NativeParameters *a=arg;plat_mutex_lock(&a->owner->parameter_lock);
    a->fence=0;a->used=0;plat_mutex_unlock(&a->owner->parameter_lock);
}
// Each dispatch gets immutable bytes. A block can only be recycled after the
// original NVN completion fence, including every partial submission, retires.
// Separate noncoherent atoms allow later CPU writes while earlier parts run.
static int snapshot_bytes(VkRtNative *p,uint64_t fence,const void *data,uint32_t bytes,VkDescriptorBufferInfo *out,
    int tag_emitters,uint32_t first) {
    if (!fence || !data || !bytes || !out) return 0;
    uint64_t align=p->c->props.limits.minStorageBufferOffsetAlignment;
    if (align<p->c->props.limits.nonCoherentAtomSize) align=p->c->props.limits.nonCoherentAtomSize;
    if (align<4) align=4;
    uint64_t stride=((uint64_t)bytes+align-1)/align*align;
    if (stride>UINT32_MAX) return 0;
    plat_mutex_lock(&p->parameter_lock);
    NativeParameters *a=p->parameters,*available=NULL;
    for (;a;a=a->next) {
        if (a->fence==fence && stride<=a->bytes-a->used) break;
        if (!a->fence && stride<=a->bytes) available=a;
    }
    int fresh=0;
    if (!a) { a=available;fresh=1; }
    if (!a) {
        a=calloc(1,sizeof *a);if (!a) goto fail;
        a->owner=p;a->bytes=stride>(4u<<20)?(uint32_t)stride:(4u<<20);
        VkBufferCreateInfo ci={.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,.size=a->bytes,.usage=VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_SRC_BIT};
        VmaAllocationCreateInfo ai={.usage=VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
            .flags=VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT|VMA_ALLOCATION_CREATE_MAPPED_BIT};
        VmaAllocationInfo info;
        if (vmaCreateBuffer(p->c->vma,&ci,&ai,&a->buffer,&a->allocation,&info)!=VK_SUCCESS) { free(a);goto fail; }
        a->mapped=info.pMappedData;a->next=p->parameters;p->parameters=a;
    }
    a->fence=fence;
    *out=(VkDescriptorBufferInfo){a->buffer,a->used,bytes};
    memcpy(a->mapped+a->used,data,bytes);
    if (tag_emitters) {
        // Read from system memory only. A mapped upload can be write-combined.
        const RtMaterialGeometry *source=data;
        for (uint32_t i=0;i<bytes/sizeof *source;i++) {
            uint32_t flags=source[i].flags&~32u;
            if (first+i<p->forward_count && p->forward_emitters[first+i]) flags|=32u;
            if (flags!=source[i].flags)
                memcpy(a->mapped+a->used+i*sizeof *source+offsetof(RtMaterialGeometry,flags),&flags,sizeof flags);
        }
    }
    VkResult flushed=vmaFlushAllocation(p->c->vma,a->allocation,a->used,bytes);
    a->used+=(uint32_t)stride;
    plat_mutex_unlock(&p->parameter_lock);
    if (fresh) vk_completion_add(fence,parameters_complete,a);
    return flushed==VK_SUCCESS;
fail:
    plat_mutex_unlock(&p->parameter_lock);return 0;
}
static int parameter_snapshot(VkRtNative *p,uint64_t fence,const void *data,uint32_t bytes,VkDescriptorBufferInfo *out) {
    return snapshot_bytes(p,fence,data,bytes,out,0,0);
}
VkRtHybrid *vk_rt_native_vertex_pipeline(VkRtNative *renderer) { return renderer?renderer->hybrid:NULL; }
static void release_scratch(NativeScratch *scratch) {
    if(scratch && !__atomic_sub_fetch(&scratch->refs,1,__ATOMIC_ACQ_REL)) {
        vmaDestroyBuffer(scratch->c->vma,scratch->buffer,scratch->allocation);free(scratch);
    }
}
static void release_buffer(NativeBuffer *b) {
    if(b->buffer) {
        if(b->scratch)vkDestroyBuffer(b->c->device,b->buffer,NULL);
        else vmaDestroyBuffer(b->c->vma,b->buffer,b->allocation);
    }
    release_scratch(b->scratch);free(b->shadow);
}
static void destroy_buffer(void *arg) {
    release_buffer(arg);free(arg);
}
static VmaPool working_pool(VkRtNative *p,const VkBufferCreateInfo *buffer) {
    const char *option=getenv("XCX_RT_BUFFER_PRIORITY");
    if(!p->c->has_memory_priority || (option && !strcmp(option,"0")))return NULL;
    VmaAllocationCreateInfo allocation={.usage=VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
        .requiredFlags=VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT};
    uint32_t type;
    if(vmaFindMemoryTypeIndexForBufferInfo(p->c->vma,buffer,&allocation,&type)!=VK_SUCCESS || type>=VK_MAX_MEMORY_TYPES)return NULL;
    if(!p->working_pools[type]) {
        // Only the small, repeatedly accessed RT working set uses these pools.
        // Keep the allocation chain alive with the pool. Ordinary VMA pools
        // retain their existing priorities and all geometry stays allocated.
        if(!p->working_priority.sType)p->working_priority=(VkMemoryPriorityAllocateInfoEXT){.sType=VK_STRUCTURE_TYPE_MEMORY_PRIORITY_ALLOCATE_INFO_EXT,.priority=1.0f};
        VmaPoolCreateInfo info={.memoryTypeIndex=type,.pMemoryAllocateNext=&p->working_priority};
        if(vmaCreatePool(p->c->vma,&info,p->working_pools+type)!=VK_SUCCESS)return NULL;
        rt_log("rt native working memory: device-local pool type=%u priority=1; ordinary allocations unchanged",type);
    }
    return p->working_pools[type];
}
static int reserve(VkRtNative *p,unsigned index,uint64_t bytes,uint64_t fence) {
    if (!bytes) bytes=16;NativeBuffer *b=p->buffers+index;if (b->bytes>=bytes) return 1;
    NativeBuffer next={.c=p->c,.bytes=bytes};
    VkBufferCreateInfo ci={.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,.size=bytes,
        .usage=VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT|VK_BUFFER_USAGE_TRANSFER_SRC_BIT|
        ((index==COLOUR_COMMANDS || index==BATCHES || index==VERTEX_BATCHES || index==COMPACT_RAYS || index==SHADOW_COMPACT_RAYS || index==VISIBILITY_WORK || index==PIXEL_MAP)?VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT:0)};
    VmaAllocationCreateInfo ai={.usage=VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
    if ((index==COLOUR_COMMANDS || index==BATCHES || index==VERTEX_BATCHES || index==VISIBILITY_WORK) && p->c->has_conditional_rendering)
        ci.usage|=VK_BUFFER_USAGE_CONDITIONAL_RENDERING_BIT_EXT;
    if (index==BATCH_READBACK || index==PIXEL_COUNT) { ai.usage=VMA_MEMORY_USAGE_AUTO_PREFER_HOST;ai.flags=VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT; }
    else ai.pool=working_pool(p,&ci);
    VkResult allocated=vmaCreateBuffer(p->c->vma,&ci,&ai,&next.buffer,&next.allocation,NULL);
    if(allocated!=VK_SUCCESS && ai.pool) {
        // A placement preference must not remove work or turn an effect off.
        rt_log("rt native working memory: priority allocation failed (%d), retaining ordinary allocation path",allocated);
        ai.pool=NULL;allocated=vmaCreateBuffer(p->c->vma,&ci,&ai,&next.buffer,&next.allocation,NULL);
    }
    if(allocated!=VK_SUCCESS)return 0;
    const char *placement=getenv("XCX_RT_BUFFER_PLACEMENT");
    if(placement && !strcmp(placement,"1")) {
        VmaAllocationInfo info;vmaGetAllocationInfo(p->c->vma,next.allocation,&info);
        VkMemoryType type=p->c->mem_props.memoryTypes[info.memoryType];
        rt_log("rt native buffer placement: slot=%u bytes=%llu type=%u heap=%u flags=0x%x device-local=%u",
            index,(unsigned long long)bytes,info.memoryType,type.heapIndex,type.propertyFlags,
            (type.propertyFlags&VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)!=0);
    }
    // These arrays are never GPU-written. Allocation failure keeps the exact
    // uncached upload path. A replacement GPU allocation always starts invalid.
    // Visibility and each lighting class share the same instance array. Compare
    // its actual bytes too: animated transforms, addresses and scene membership
    // still upload when changed, without copying the entire scene per effect.
    if ((index==INSTANCES || index==DRAWS || index==GEOMETRY) && bytes<=SIZE_MAX) next.shadow=malloc((size_t)bytes);
    VkBufferDeviceAddressInfo address={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=next.buffer};
    next.address=vkGetBufferDeviceAddress(p->c->device,&address);
    if (b->buffer) {
        NativeBuffer *old=malloc(sizeof *old);if (!old) { vmaDestroyBuffer(p->c->vma,next.buffer,next.allocation);free(next.shadow);return 0; }
        *old=*b;if (fence) vk_completion_add(fence,destroy_buffer,old);else destroy_buffer(old);
    }
    *b=next;return 1;
}
typedef struct { NativeBuffer views[TEMPORARY_BUFFERS]; } NativeScratchViews;
static void destroy_scratch_views(void *arg) {
    NativeScratchViews *views=arg;
    for(unsigned i=0;i<TEMPORARY_BUFFERS;i++)release_buffer(views->views+i);
    free(views);
}
static int reserve_scratch(VkRtNative *p,const uint64_t bytes[NATIVE_BUFFERS],uint64_t fence) {
    // Sequential passes share physical storage, not simultaneous ray roles.
    // Distinct VkBuffer views keep existing descriptors and BDA offsets exact.
    if(!p->scratch) {
        VkPhysicalDeviceVulkan13Features v13={.sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES};
        VkPhysicalDeviceFeatures2 features={.sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2,.pNext=&v13};
        vkGetPhysicalDeviceFeatures2(p->c->phys,&features);
        // Device creation enables the reported Vulkan 1.3 feature chain.
        if(!v13.maintenance4)return 0;
    }
    VkBufferUsageFlags usage=VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT|
        VK_BUFFER_USAGE_TRANSFER_SRC_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT|VK_BUFFER_USAGE_INDIRECT_BUFFER_BIT;
    if(p->c->has_conditional_rendering)usage|=VK_BUFFER_USAGE_CONDITIONAL_RENDERING_BIT_EXT;
    VkBufferCreateInfo ci={.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,.usage=usage};
    uint64_t offsets[TEMPORARY_BUFFERS],total=0;uint32_t memory_types=UINT32_MAX;
    for(unsigned i=0;i<TEMPORARY_BUFFERS;i++) {
        uint64_t n=bytes[temporary_buffers[i]];ci.size=n?n:16;
        VkDeviceBufferMemoryRequirements query={.sType=VK_STRUCTURE_TYPE_DEVICE_BUFFER_MEMORY_REQUIREMENTS,.pCreateInfo=&ci};
        VkMemoryRequirements2 result={.sType=VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2};
        vkGetDeviceBufferMemoryRequirements(p->c->device,&query,&result);
        VkMemoryRequirements r=result.memoryRequirements;
        if(!r.alignment || total>UINT64_MAX-(r.alignment-1))return 0;
        total=(total+r.alignment-1)/r.alignment*r.alignment;offsets[i]=total;
        if(total>UINT64_MAX-r.size)return 0;total+=r.size;memory_types&=r.memoryTypeBits;
    }
    if(!memory_types)return 0;
    NativeScratch *arena=p->scratch;int fresh=!arena || arena->bytes<total;
    if(fresh) {
        const uint64_t quantum=16ull*1024*1024;
        if(total<256ull*1024*1024)total=256ull*1024*1024;
        if(total>UINT64_MAX-(quantum-1))return 0;
        arena=calloc(1,sizeof *arena);if(!arena)return 0;
        arena->c=p->c;arena->refs=1;arena->bytes=(total+quantum-1)/quantum*quantum;ci.size=arena->bytes;
        VmaAllocationCreateInfo allocation={.usage=VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
            .flags=VMA_ALLOCATION_CREATE_CAN_ALIAS_BIT,.memoryTypeBits=memory_types};
        allocation.pool=working_pool(p,&ci);
        VkResult status=vmaCreateBuffer(p->c->vma,&ci,&allocation,&arena->buffer,&arena->allocation,NULL);
        if(status!=VK_SUCCESS && allocation.pool){allocation.pool=NULL;status=vmaCreateBuffer(p->c->vma,&ci,&allocation,&arena->buffer,&arena->allocation,NULL);}
        if(status!=VK_SUCCESS){free(arena);return 0;}
    }
    VmaAllocationInfo info;vmaGetAllocationInfo(p->c->vma,arena->allocation,&info);
    if(!(memory_types&(1u<<info.memoryType))){if(fresh)release_scratch(arena);return 0;}
    NativeScratchViews *old=calloc(1,sizeof *old),*next=calloc(1,sizeof *next);
    if(!old || !next){free(old);free(next);if(fresh)release_scratch(arena);return 0;}
    for(unsigned i=0;i<TEMPORARY_BUFFERS;i++) {
        NativeBuffer *view=next->views+i;uint64_t n=bytes[temporary_buffers[i]];ci.size=n?n:16;
        view->c=p->c;view->bytes=ci.size;
        if(vmaCreateAliasingBuffer2(p->c->vma,arena->allocation,offsets[i],&ci,&view->buffer)!=VK_SUCCESS) {
            destroy_scratch_views(next);free(old);if(fresh)release_scratch(arena);return 0;
        }
        __atomic_add_fetch(&arena->refs,1,__ATOMIC_RELAXED);view->scratch=arena;
        VkBufferDeviceAddressInfo address={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=view->buffer};
        view->address=vkGetBufferDeviceAddress(p->c->device,&address);
    }
    for(unsigned i=0;i<TEMPORARY_BUFFERS;i++) {
        unsigned index=temporary_buffers[i];old->views[i]=p->buffers[index];p->buffers[index]=next->views[i];
    }
    free(next);
    if(fresh) {
        NativeScratch *previous=p->scratch;p->scratch=arena;release_scratch(previous);
        rt_log("rt native shared scratch: %.1f MiB physical storage, %u nonoverlapping role views; all work retained",arena->bytes/1048576.0,TEMPORARY_BUFFERS);
    }
    if(fence)vk_completion_add(fence,destroy_scratch_views,old);else destroy_scratch_views(old);
    return 1;
}
static int reserve_frame_buffers(VkRtNative *p,VkCommandBuffer cb,const uint64_t bytes[NATIVE_BUFFERS],uint64_t fence) {
    for(unsigned i=0;i<NATIVE_BUFFERS;i++)if(bytes[i]>p->c->props.limits.maxStorageBufferRange)return 0;
    const char *option=getenv("XCX_RT_SHARED_SCRATCH");int shared=option && !strcmp(option,"1");
    if(shared && !reserve_scratch(p,bytes,fence)) {
        rt_log("rt native shared scratch: allocation unavailable; retaining complete ordinary buffer path");shared=0;
    }
    for(unsigned i=0;i<NATIVE_BUFFERS;i++) {
        int temporary=0;for(unsigned j=0;j<TEMPORARY_BUFFERS;j++)temporary|=i==temporary_buffers[j];
        if((!shared || !temporary) && !reserve(p,i,bytes[i],fence))return 0;
    }
    // A memory barrier, rather than buffer barriers tied to old handles, orders
    // all previous reads/writes before any aliased range changes purpose.
    if(shared) {
        VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
            .srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.srcAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT,
            .dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT};
        VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};vkCmdPipelineBarrier2(cb,&dep);
    }
    return 1;
}
static void upload_begin(VkCommandBuffer cb) {
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.srcAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,.dstAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(cb,&dep);
}
// A metadata array is written in disjoint chunks. Order the previous use once,
// then enqueue every chunk without serializing unrelated GPU work per chunk.
// Diagnostic totals for XCX_RT_STAGE_TIMINGS: metadata bytes sent to the GPU
// through the command stream against bytes the shadow copy proved unchanged.
static uint64_t upload_sent_bytes,upload_skipped_bytes;
static void upload_chunks(VkCommandBuffer cb,NativeBuffer *buffer,const void *source,uint64_t bytes,uint64_t destination) {
    // Vulkan copies these bytes into the command stream; queued frames cannot
    // observe a later CPU overwrite of a mapped metadata array.
    for (uint64_t offset=0;offset<bytes;) {
        uint64_t count=bytes-offset;if (count>65536) count=65536;
        uint64_t start=destination+offset,end=start+count;
        const uint8_t *data=(const uint8_t*)source+offset;
        if (buffer->shadow && end<=buffer->bytes) {
            if (end<=buffer->shadow_valid && !memcmp(buffer->shadow+start,data,(size_t)count)) {
                upload_skipped_bytes+=count;offset+=count;continue;
            }
            memcpy(buffer->shadow+start,data,(size_t)count);
            // Never claim an unwritten gap is initialized. Noncontiguous writes
            // remain correct; they may simply miss a later cache opportunity.
            if (start<=buffer->shadow_valid && end>buffer->shadow_valid) buffer->shadow_valid=end;
        }
        upload_sent_bytes+=count;
        vkCmdUpdateBuffer(cb,buffer->buffer,destination+offset,count,(const uint8_t*)source+offset);offset+=count;
    }
}
static void upload_at(VkCommandBuffer cb,NativeBuffer *buffer,const void *source,uint64_t bytes,uint64_t destination) {
    upload_begin(cb);upload_chunks(cb,buffer,source,bytes,destination);
}
static void upload(VkCommandBuffer cb,NativeBuffer *buffer,const void *source,uint64_t bytes) {
    upload_at(cb,buffer,source,bytes,0);
}
static int parameter_record(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,unsigned index,
    const void *data,uint32_t bytes,VkDescriptorBufferInfo *out) {
    const char *option=getenv("XCX_RT_IMMUTABLE_PARAMETERS");
    if (option && !strcmp(option,"1")) return parameter_snapshot(p,fence,data,bytes,out);
    *out=(VkDescriptorBufferInfo){p->buffers[index].buffer,0,bytes};
    upload(cb,p->buffers+index,data,bytes);return 1;
}
typedef struct { VkCtx *c;VkQueryPool pool;uint64_t fence;uint32_t count;const char *label; } NativeStageTimer;
static void finish_stage_timer(void *arg) {
    NativeStageTimer *t=arg;uint64_t ticks[8];
    if (t->count>1 && vkGetQueryPoolResults(t->c->device,t->pool,0,t->count,sizeof ticks,ticks,sizeof(uint64_t),VK_QUERY_RESULT_64_BIT)==VK_SUCCESS) {
        for (uint32_t i=1;i<t->count;i++) if (ticks[i]>=ticks[i-1])
            rt_log("rt GPU stage: submission=%llu %s step=%u %.3f ms (first tile/sample)",
                (unsigned long long)t->fence,t->label,i,(ticks[i]-ticks[i-1])*t->c->props.limits.timestampPeriod/1000000.0);
    }
    vkDestroyQueryPool(t->c->device,t->pool,NULL);free(t);
}
static void stage_stamp(NativeStageTimer *t,VkCommandBuffer cb) {
    if (t && t->count<8) vkCmdWriteTimestamp2(cb,VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,t->pool,t->count++);
}
static NativeStageTimer *stage_timer(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const char *label,int selected) {
    const char *option=getenv("XCX_RT_STAGE_TIMINGS");
    if (!selected || !fence || !option || strcmp(option,"1")) return NULL;
    NativeStageTimer *t=calloc(1,sizeof *t);if (!t) return NULL;
    t->c=p->c;t->fence=fence;t->label=label;
    VkQueryPoolCreateInfo info={.sType=VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO,.queryType=VK_QUERY_TYPE_TIMESTAMP,.queryCount=8};
    if (vkCreateQueryPool(p->c->device,&info,NULL,&t->pool)!=VK_SUCCESS) { free(t);return NULL; }
    vkCmdResetQueryPool(cb,t->pool,0,8);stage_stamp(t,cb);
    vk_completion_add(fence,finish_stage_timer,t);return t;
}
typedef struct { VkCtx *c;VkQueryPool pool;uint64_t fence;uint32_t count,capacity;const char *label; } NativeTileTimer;
static void finish_tile_timer(void *arg) {
    NativeTileTimer *t=arg;
    uint64_t *ticks=malloc((size_t)t->count*sizeof *ticks);
    if(ticks && t->count && !(t->count&1) &&
        vkGetQueryPoolResults(t->c->device,t->pool,0,t->count,(size_t)t->count*sizeof *ticks,ticks,sizeof *ticks,VK_QUERY_RESULT_64_BIT)==VK_SUCCESS) {
        double active=0,gaps=0,last=0;int valid=1;
        for(uint32_t i=0;i<t->count;i+=2) {
            if(ticks[i+1]<ticks[i] || (i && ticks[i]<ticks[i-1])){valid=0;break;}
            active+=last=(double)(ticks[i+1]-ticks[i]);
            if(i)gaps+=(double)(ticks[i]-ticks[i-1]);
        }
        if(valid)rt_log("rt GPU tile spans: submission=%llu %s tiles=%u commands=%.3f ms between=%.3f ms last=%.3f ms",
            (unsigned long long)t->fence,t->label,t->count/2,
            active*t->c->props.limits.timestampPeriod/1000000.0,gaps*t->c->props.limits.timestampPeriod/1000000.0,
            last*t->c->props.limits.timestampPeriod/1000000.0);
    }
    free(ticks);vkDestroyQueryPool(t->c->device,t->pool,NULL);free(t);
}
static NativeTileTimer *tile_timer(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const char *label,uint64_t pixels,uint32_t capacity) {
    const char *option=getenv("XCX_RT_STAGE_TIMINGS");
    if(!fence || !capacity || !pixels || !option || strcmp(option,"1"))return NULL;
    uint64_t queries=((pixels+capacity-1)/capacity)*2;
    if(queries>UINT32_MAX || queries>SIZE_MAX/sizeof(uint64_t))return NULL;
    NativeTileTimer *t=calloc(1,sizeof *t);if(!t)return NULL;
    t->c=p->c;t->fence=fence;t->label=label;t->capacity=(uint32_t)queries;
    VkQueryPoolCreateInfo info={.sType=VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO,.queryType=VK_QUERY_TYPE_TIMESTAMP,.queryCount=t->capacity};
    if(vkCreateQueryPool(p->c->device,&info,NULL,&t->pool)!=VK_SUCCESS){free(t);return NULL;}
    vkCmdResetQueryPool(cb,t->pool,0,t->capacity);vk_completion_add(fence,finish_tile_timer,t);return t;
}
static void tile_stamp(NativeTileTimer *t,VkCommandBuffer cb) {
    if(t && t->count<t->capacity)vkCmdWriteTimestamp2(cb,VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,t->pool,t->count++);
}
// Diagnostic only: inspect the actual GPU-produced batch table without running
// zero-work material dispatches. This synchronous control is not the production
// scheduling path. It preserves all nonempty batches and every ray sample.
static int read_batches(VkRtNative *p,VkCommandBuffer *cb,const VkRtNativeFrame *f,
    uint32_t rays,uint32_t *active_count) {
    if (!f->submit_tile) return 0;
    if (p->active_capacity<f->material_count) {
        void *grown=realloc(p->active_batches,f->material_count);if (!grown) return 0;
        p->active_batches=grown;p->active_capacity=f->material_count;
    }
    NativeBuffer *destination=p->buffers+BATCH_READBACK;
    VkDeviceSize bytes=(VkDeviceSize)f->material_count*sizeof(RtMaterialBatch);
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,.dstAccessMask=VK_ACCESS_2_TRANSFER_READ_BIT};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(*cb,&dep);
    VkBufferCopy copy={.size=bytes};vkCmdCopyBuffer(*cb,p->buffers[BATCHES].buffer,destination->buffer,1,&copy);
    memory.srcStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT;memory.srcAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_HOST_BIT;memory.dstAccessMask=VK_ACCESS_2_HOST_READ_BIT;
    vkCmdPipelineBarrier2(*cb,&dep);
    *cb=f->submit_tile(f->submit_context);if (!*cb) return 0;
    VkFence fence;VkFenceCreateInfo create={.sType=VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    if (vkCreateFence(p->c->device,&create,NULL,&fence)!=VK_SUCCESS) return 0;
    VkSubmitInfo2 submit={.sType=VK_STRUCTURE_TYPE_SUBMIT_INFO_2};
    uint64_t queue_start=vk_sync_replay_start();
    vk_queue_lock();vk_sync_replay_end(RT_REPLAY_QUEUE_LOCK,queue_start);
    uint64_t submit_start=vk_sync_replay_start();
    VkResult result=vkQueueSubmit2(p->c->gfx_queue,1,&submit,fence);
    vk_sync_replay_end(RT_REPLAY_SUBMIT,submit_start);vk_queue_unlock();
    if (result==VK_SUCCESS) {
        uint64_t wait_start=vk_sync_replay_start();
        result=vkWaitForFences(p->c->device,1,&fence,VK_TRUE,3000000000ull);
        vk_sync_replay_end(RT_REPLAY_BATCH_READBACK,wait_start);
    }
    if (result!=VK_SUCCESS) {
        vk_crumbs_report();vk_device_fault_report(result);
        rt_fatal("rt batch readback: GPU did not complete the bounded diagnostic (%d)",(int)result);
    }
    vkDestroyFence(p->c->device,fence,NULL);
    void *mapped=NULL;if (vmaMapMemory(p->c->vma,destination->allocation,&mapped)!=VK_SUCCESS) return 0;
    if (vmaInvalidateAllocation(p->c->vma,destination->allocation,0,bytes)!=VK_SUCCESS) {
        vmaUnmapMemory(p->c->vma,destination->allocation);return 0;
    }
    const uint32_t *words=mapped;uint32_t first=0;*active_count=0;
    for (uint32_t i=0;i<f->material_count;i++) {
        const uint32_t *batch=words+4*i;
        if (batch[1]!=1 || batch[2]!=1 || batch[3]!=first || first>rays || batch[0]>rays-first)
            rt_fatal("rt batch readback: invalid batch %u: %u,%u,%u,%u; prefix=%u rays=%u",i,batch[0],batch[1],batch[2],batch[3],first,rays);
        first+=batch[0];p->active_batches[i]=batch[0]!=0;if (batch[0]) (*active_count)++;
    }
    vmaUnmapMemory(p->c->vma,destination->allocation);
    rt_log("rt batch readback: %u/%u nonempty batches, %u/%u hits",*active_count,f->material_count,first,rays);
    return 1;
}
static int read_pixel_count(VkRtNative *p,VkCommandBuffer *cb,const VkRtNativeFrame *f,uint64_t *pixels,const char *label) {
    uint32_t header[2];
    VkBufferCopy copy={.size=8};vkCmdCopyBuffer(*cb,p->buffers[PIXEL_MAP].buffer,p->buffers[PIXEL_COUNT].buffer,1,&copy);
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,.srcAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_HOST_BIT,.dstAccessMask=VK_ACCESS_2_HOST_READ_BIT};
    VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(*cb,&dependency);
    *cb=f->submit_tile(f->submit_context);if (!*cb) return 0;
    VkFence done;VkFenceCreateInfo create={.sType=VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
    if (vkCreateFence(p->c->device,&create,NULL,&done)!=VK_SUCCESS) return 0;
    VkSubmitInfo2 submit={.sType=VK_STRUCTURE_TYPE_SUBMIT_INFO_2};
    uint64_t queue_start=vk_sync_replay_start();
    vk_queue_lock();vk_sync_replay_end(RT_REPLAY_QUEUE_LOCK,queue_start);
    uint64_t submit_start=vk_sync_replay_start();
    VkResult result=vkQueueSubmit2(p->c->gfx_queue,1,&submit,done);
    vk_sync_replay_end(RT_REPLAY_SUBMIT,submit_start);vk_queue_unlock();
    if (result==VK_SUCCESS) {
        uint64_t wait_start=vk_sync_replay_start();
        result=vkWaitForFences(p->c->device,1,&done,VK_TRUE,3000000000ull);
        vk_sync_replay_end(RT_REPLAY_PIXEL_READBACK,wait_start);
    }
    if (result!=VK_SUCCESS) { vk_crumbs_report();vk_device_fault_report(result);rt_fatal("rt pixel compaction did not complete (%d)",(int)result); }
    vkDestroyFence(p->c->device,done,NULL);
    void *mapped=NULL;
    if (vmaMapMemory(p->c->vma,p->buffers[PIXEL_COUNT].allocation,&mapped)!=VK_SUCCESS) return 0;
    result=vmaInvalidateAllocation(p->c->vma,p->buffers[PIXEL_COUNT].allocation,0,8);
    if (result==VK_SUCCESS) memcpy(header,mapped,8);
    vmaUnmapMemory(p->c->vma,p->buffers[PIXEL_COUNT].allocation);
    if (result!=VK_SUCCESS || header[0]!=1 || header[1]>*pixels) return 0;
    rt_log("rt %s compaction: %u/%llu exact covered pixels",label,header[1],(unsigned long long)*pixels);
    *pixels=header[1];return 1;
}
// Compact exact native coverage once per lighting draw. Only the small count
// crosses to the CPU; the pixel list stays on the GPU. This removes empty
// material sequences without guessing visibility from a previous frame.
typedef struct {
    VkCtx *c;VkBuffer buffer;VmaAllocation allocation;
    uint64_t fence,pixels,ticket,scheduled;uint32_t capacity;int bound_read;uint32_t *accepted;
} NativeWorkCensus;
static void finish_work_census(void *arg) {
    NativeWorkCensus *v=arg;void *mapped=NULL;
    if (vmaMapMemory(v->c->vma,v->allocation,&mapped)==VK_SUCCESS) {
        if (vmaInvalidateAllocation(v->c->vma,v->allocation,0,8)==VK_SUCCESS) {
            uint32_t words[2];memcpy(words,mapped,sizeof words);
            if (v->accepted) *v->accepted=words[0]==1 && words[1]<=v->pixels?words[1]+1:0;
            rt_log("rt GPU coverage: submission=%llu accepted=%u/%llu pixels required-tiles=%llu scheduled-tiles=%llu capacity=%u valid=%u",
                (unsigned long long)v->fence,words[1],(unsigned long long)v->pixels,
                ((unsigned long long)words[1]+v->capacity-1)/v->capacity,
                v->scheduled,v->capacity,words[0]==1 && words[1]<=v->pixels);
        }
        vmaUnmapMemory(v->c->vma,v->allocation);
    }
    vmaDestroyBuffer(v->c->vma,v->buffer,v->allocation);free(v);
}
static NativeWorkCensus *work_census(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,uint64_t pixels,uint32_t capacity) {
    const char *option=getenv("XCX_RT_TILE_CENSUS");
    const char *async=getenv("XCX_RT_ASYNC_TILE_BOUNDS");
    // A single tile already covers the worst case. Its dispatch dimensions
    // still come from the GPU. No host count can remove a later tile.
    if (!fence || !capacity || ((!option || strcmp(option,"1")) &&
        (pixels<=capacity || !async || strcmp(async,"1")))) return NULL;
    NativeWorkCensus *v=calloc(1,sizeof *v);if (!v) return NULL;
    v->c=p->c;v->fence=fence;v->pixels=pixels;v->capacity=capacity;v->scheduled=(pixels+capacity-1)/capacity;
    VkBufferCreateInfo buffer={.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,.size=8,.usage=VK_BUFFER_USAGE_TRANSFER_DST_BIT};
    VmaAllocationCreateInfo allocation={.usage=VMA_MEMORY_USAGE_AUTO_PREFER_HOST,.flags=VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT};
    if (vmaCreateBuffer(p->c->vma,&buffer,&allocation,&v->buffer,&v->allocation,NULL)!=VK_SUCCESS) {free(v);return NULL;}
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,.dstAccessMask=VK_ACCESS_2_TRANSFER_READ_BIT};
    VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(cb,&dependency);
    VkBufferCopy copy={.size=8};vkCmdCopyBuffer(cb,p->buffers[PIXEL_MAP].buffer,v->buffer,1,&copy);
    memory.srcStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT;memory.srcAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_HOST_BIT;memory.dstAccessMask=VK_ACCESS_2_HOST_READ_BIT;
    vkCmdPipelineBarrier2(cb,&dependency);
    // The immutable private copy survives until the complete frame, including
    // every partial submission and CPU scheduling decision, has retired.
    vk_completion_add(fence,finish_work_census,v);return v;
}
static void poll_tile_bound(NativeWorkCensus *v,uint64_t first,uint64_t *pixels) {
    if (!v || (!first && !v->ticket) || v->bound_read) return;
    if (!v->ticket) v->ticket=vk_sync_part_ticket();
    if (!vk_sync_part_ready(v->ticket)) return;
    void *mapped=NULL;
    if (vmaMapMemory(v->c->vma,v->allocation,&mapped)!=VK_SUCCESS) return;
    if (vmaInvalidateAllocation(v->c->vma,v->allocation,0,8)==VK_SUCCESS) {
        uint32_t words[2];memcpy(words,mapped,sizeof words);
        // Never infer from older frames, an incomplete copy or malformed data.
        if (words[0]==1 && words[1]<=v->pixels) {
            *pixels=words[1];v->bound_read=1;
            uint64_t issued=(first+v->capacity-1)/v->capacity;
            uint64_t required=(*pixels+v->capacity-1)/v->capacity;
            v->scheduled=issued>required?issued:required;
        }
    }
    vmaUnmapMemory(v->c->vma,v->allocation);
}
// half: zero, or 1 | checkerboard colour << 1 for half-rate path tracing. The
// pixels of that colour form the traced list; the others a second list behind
// it (rt_hybrid_compact.comp), whose tiles follow the traced list's
// *traced_tiles work entries.
// New menu entries preserve the original 0..2 preset indices. Distribute
// every path type over every block even when the cycle lengths share a
// factor. Phase advances on the checkerboard turns of the selected colour.
static unsigned far_groups(void) {
    return pt.ui && pt.v.RATE==3?3u:pt.ui && pt.v.RATE==4?4u:2u;
}
static unsigned far_phase(uint32_t frame,unsigned groups,unsigned kinds) {
    uint32_t turn=(frame>>1)+(frame&1u);
    if ((groups==3 && kinds==3) || (groups==4 && kinds==2)) turn+=turn/kinds;
    return turn%groups;
}
static int compact_pixels(VkRtNative *p,VkCommandBuffer *cb,uint64_t fence,const VkRtNativeFrame *f,
    VkRtHybridNativeBindings *native,uint32_t capacity,uint64_t *pixels,int gpu_work,NativeWorkCensus **census,
    uint32_t half,uint64_t *traced_tiles) {
    uint64_t list_bytes=8+*pixels*4,tiles=(*pixels+capacity-1)/capacity;
    if (half) {
        // With a quarter rate for far pixels (bits 16 up) the history-only list can hold every pixel.
        *traced_tiles=((*pixels+1)/2+capacity-1)/capacity;tiles=*traced_tiles*(half>>16?3:2);
        list_bytes=8+(*pixels*2+2)*4;
    }
    uint64_t work_offset=(list_bytes+15)&~15ull;
    uint64_t bytes=gpu_work?work_offset+tiles*16:list_bytes;
    if ((!gpu_work && !f->submit_tile) || bytes>p->c->props.limits.maxStorageBufferRange ||
        !reserve(p,PIXEL_MAP,bytes,fence) || (!gpu_work && !reserve(p,PIXEL_COUNT,16,fence))) return 0;
    native->pixel_map=(VkDescriptorBufferInfo){p->buffers[PIXEL_MAP].buffer,0,bytes};
    native->receivers=(VkDescriptorBufferInfo){p->buffers[RECEIVERS].buffer,0,(uint64_t)capacity*sizeof(RtHybridReceiver)};
    native->results=(VkDescriptorBufferInfo){p->buffers[RESULTS].buffer,0,(uint64_t)capacity*sizeof(RtHybridResult)};
    uint32_t header[2]={1,0};upload(*cb,p->buffers+PIXEL_MAP,header,sizeof header);
    if (half) { uint32_t zero=0;upload_at(*cb,p->buffers+PIXEL_MAP,&zero,sizeof zero,8+*pixels*8); }
    RtHybridNativeParameters parameters=f->parameters;parameters.tile[0]=half;parameters.tile[1]=(uint32_t)*pixels;
    // Compact does not evaluate fog. Use its local push constants for
    // the divisor and phase, leaving all 16 bits of the legacy range intact.
    parameters.fog[0]=parameters.fog[1]=0;
    if ((half>>16) && far_groups()>2) {
        unsigned groups=far_groups();
        parameters.fog[0]=(float)groups;
        parameters.fog[1]=(float)far_phase((f->sequence-1u)*0x0e8b2f51u,groups,(half>>2)&3u);
    }
    if (!vk_rt_hybrid_native_record(p->hybrid,*cb,fence,native,&parameters,5)) return 0;
    if(gpu_work) {
        parameters.tile[0]=capacity|(half?(uint32_t)*traced_tiles<<24:0);parameters.tile[1]=(uint32_t)tiles;
        if(!vk_rt_hybrid_native_record(p->hybrid,*cb,fence,native,&parameters,6))return 0;
        *census=work_census(p,*cb,fence,*pixels,capacity);
        native->work=(VkDescriptorBufferInfo){p->buffers[PIXEL_MAP].buffer,work_offset,16};
        return 1;
    }
    return read_pixel_count(p,cb,f,pixels,"pixel");
}

static int compact_visibility_pixels(VkRtNative *p,VkCommandBuffer *cb,uint64_t fence,const VkRtNativeFrame *f,
    const VkDescriptorImageInfo images[3],RtVisibilityParameters *visibility,uint64_t *pixels) {
    uint64_t bytes=8+*pixels*4;
    if (!f->submit_tile || bytes>p->c->props.limits.maxStorageBufferRange ||
        !reserve(p,PIXEL_MAP,bytes,fence) || !reserve(p,PIXEL_COUNT,16,fence)) return 0;
    uint32_t header[2]={1,0};upload(*cb,p->buffers+PIXEL_MAP,header,sizeof header);
    RtVisibilityParameters scan=*visibility;scan.pixel_map=p->buffers[PIXEL_MAP].address;scan.stage=2;
    // Large targets are scanned in legal dispatches. These chunks only append
    // to one GPU list; the count is read once, never for each sample or tile.
    uint64_t limit=(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*64;
    if (!limit) return 0;
    for (uint64_t first=0;first<*pixels;) {
        scan.first=(uint32_t)first;scan.count=(uint32_t)((*pixels-first)<limit?(*pixels-first):limit);
        VkDescriptorBufferInfo parameters;
        if (!parameter_record(p,*cb,fence,VISIBILITY,&scan,sizeof scan,&parameters) ||
            !vk_rt_hybrid_visibility_record(p->hybrid,*cb,fence,images,&parameters,scan.effect,scan.count)) return 0;
        first+=scan.count;
    }
    if (!read_pixel_count(p,cb,f,pixels,scan.effect?"AO":"sun")) return 0;
    visibility->pixel_map=scan.pixel_map;return 1;
}

// One frame's scene tables do not change between the passes that trace them,
// so a buffer that holds them is not compared a second time.
static int table_held(NativeBuffer *buffer,const VkRtNativeFrame *f,uint64_t bytes) {
    if (f->table_token && buffer->token==f->table_token && buffer->token_bytes==bytes) return 1;
    buffer->token=f->table_token;buffer->token_bytes=bytes;return 0;
}
// Whether the buffer holds the previous generation of this frame's resident rows, so that only the changed rows
// and the rows after the resident part have to be sent. Records what the buffer holds after this upload.
static int resident_held(NativeBuffer *buffer,const VkRtNativeFrame *f) {
    int held=f->resident_rows && buffer->resident_rows==f->resident_rows && buffer->resident_serial==f->resident_serial &&
        buffer->resident_generation+1==f->resident_generation;
    buffer->resident_rows=f->resident_rows;buffer->resident_serial=f->resident_serial;buffer->resident_generation=f->resident_generation;
    return held;
}
static void upload_draw_range(VkCommandBuffer cb,NativeBuffer *buffer,const VkRtNativeFrame *f,uint32_t begin,uint32_t end) {
    RtRayDraw chunk[2048];
    for (uint32_t first=begin;first<end;) {
        uint32_t count=end-first;if (count>2048) count=2048;
        memcpy(chunk,f->draws+first,count*sizeof *chunk);
        for (uint32_t i=0;i<count;i++) chunk[i].pad[0]=
            chunk[i].material<f->geometry_count?f->geometry[chunk[i].material].flags:0;
        upload_chunks(cb,buffer,chunk,count*sizeof *chunk,(uint64_t)first*sizeof *chunk);
        first+=count;
    }
}
extern uint64_t vk_rt_native_cpu[8];
static void upload_tables(VkCommandBuffer cb,NativeBuffer *buffer,const VkRtNativeFrame *f,int draws) {
    uint64_t start=kern_now_ns();
    uint32_t count=draws?f->draw_count:f->instance_count;size_t row=draws?sizeof(RtRayDraw):sizeof(RtRayInstance);
    if (table_held(buffer,f,(uint64_t)count*row)) return;
    upload_begin(cb);
    uint32_t first=0;
    if (resident_held(buffer,f) && f->resident_rows<=count) {
        for (uint32_t i=0;i<f->resident_changed_count;) {
            uint32_t begin=f->resident_changed[i],end=begin+1;i++;
            while (i<f->resident_changed_count && f->resident_changed[i]==end) end++,i++;
            if (end>f->resident_rows) continue;
            if (draws) upload_draw_range(cb,buffer,f,begin,end);
            else upload_chunks(cb,buffer,f->instances+begin,(uint64_t)(end-begin)*row,(uint64_t)begin*row);
        }
        first=f->resident_rows;
    }
    if (draws) upload_draw_range(cb,buffer,f,first,count);
    else upload_chunks(cb,buffer,f->instances+first,(uint64_t)(count-first)*row,(uint64_t)first*row);
    vk_rt_native_cpu[6]+=kern_now_ns()-start;
}
static void upload_instances(VkCommandBuffer cb,NativeBuffer *buffer,const VkRtNativeFrame *f,uint64_t bytes) {
    (void)bytes;upload_tables(cb,buffer,f,0);
}
static void upload_draws(VkCommandBuffer cb,NativeBuffer *buffer,const VkRtNativeFrame *f) { upload_tables(cb,buffer,f,1); }
VkRtNative *vk_rt_native_create(VkCtx *c) {
    if (!c || !c->has_rt_material_derivatives) return NULL;
    VkRtNative *p=calloc(1,sizeof *p);if (!p) return NULL;p->c=c;p->hybrid=vk_rt_hybrid_create(c,1);
    uint64_t capacity=c->props.limits.maxStorageBufferRange/(4*sizeof(RtMaterialInput));
    if (capacity>c->props.limits.maxComputeWorkGroupCount[0]) capacity=c->props.limits.maxComputeWorkGroupCount[0];
    p->capacity=(uint32_t)capacity;
    if (!p->hybrid || !p->capacity) { vk_rt_native_destroy(p);return NULL; }
    return p;
}
void vk_rt_native_destroy(VkRtNative *p) {
    if (!p) return;for (unsigned i=0;i<NATIVE_BUFFERS;i++) {
        release_buffer(p->buffers+i);
    }
    release_scratch(p->scratch);
    while (p->parameters) { NativeParameters *a=p->parameters;p->parameters=a->next;
        vmaDestroyBuffer(p->c->vma,a->buffer,a->allocation);free(a); }
    for(unsigned i=0;i<VK_MAX_MEMORY_TYPES;i++)if(p->working_pools[i])vmaDestroyPool(p->c->vma,p->working_pools[i]);
    vk_rt_hybrid_destroy(p->hybrid);free(p->emitters);free(p->forward_emitters);free(p->traversal_batches);free(p->active_batches);free(p->resource_map);free(p->candidate_slots);free(p);
}
static int collect_emitters(VkRtNative *p,const VkRtNativeFrame *f,uint32_t *count,uint32_t *triangles) {
    *count=*triangles=0;
    p->forward_count=0;
    if (!f->emission_samples || !f->diffuse_samples) return 1;
    if (p->forward_capacity<f->geometry_count) {
        void *grown=realloc(p->forward_emitters,f->geometry_count);if (!grown) return 0;
        p->forward_emitters=grown;p->forward_capacity=f->geometry_count;
    }
    memset(p->forward_emitters,0,f->geometry_count);p->forward_count=f->geometry_count;
    // Captures are expanded in view space; persistent meshes may share indexed
    // object-space geometry. Their original per-instance transform is retained.
    uint32_t prefix=f->resident_material?f->resident_rows:0;
    uint32_t active=f->resident_material?f->resident_material_count:0;
    if (prefix>f->instance_count || active>prefix) return 0;
    for (uint32_t row=0;row<f->instance_count-prefix+active;row++) {
        uint32_t i=row<active?f->resident_material[row]:prefix+(row-active);
        if (row<active && (i>=prefix || (row && i<=f->resident_material[row-1]))) return 0;
        const RtRayInstance *instance=f->instances+i;
        if (!instance->positions || !instance->vertices) continue;
        if (instance->stride<12 || instance->stride%4 || instance->first_draw>f->draw_count ||
            instance->draws>f->draw_count-instance->first_draw) return 0;
        for (uint32_t j=0;j<instance->draws;j++) {
            const RtRayDraw *draw=f->draws+instance->first_draw+j;
            if (draw->material>=f->geometry_count || draw->batch>=f->material_count ||
                (draw->flags&RT_RAY_DRAW_REPLACED) || draw->vertices<3) continue;
            const VkRtMaterialSnapshot *material=f->materials[draw->batch];
            const RtMaterialInterface *face=material?vk_rt_material_interface(material->pipeline):NULL;
            const RtMaterialGeometry *geometry=f->geometry+draw->material;
            int forward=(geometry->flags&1u)!=0;
            if (forward) {
                const VkRtMaterialSnapshot *pair=f->traversal_materials?f->traversal_materials[draw->batch]:NULL;
                VkRtMaterial *pipeline=pair?pair->pipeline:material?vk_rt_material_traversal(material->pipeline):NULL;
                face=vk_rt_material_interface(pipeline);
                if (!face || !face->intrinsic_forward || (face->output_zero[0]&7u)==7u ||
                    !rt_material_blend_additive(geometry->blend_factors,geometry->blend_control)) continue;
            } else if (!face || (face->output_mask&0x1e)!=0x1e || (draw->flags&RT_RAY_DRAW_MATERIAL_INCOMPLETE)) continue;
            // Original G-buffer albedo alpha is the emitted-light weight.
            // Exclude only programs whose every write proves it remains zero.
            if (!forward && (face->output_zero[3]&8u)) continue;
            uint32_t elements=instance->indices?instance->index_count:instance->vertices;
            if (draw->first_vertex>elements || draw->vertices>elements-draw->first_vertex ||
                draw->vertices/3>UINT32_MAX-*triangles || *count==UINT32_MAX) return 0;
            if (*count==p->emitter_capacity) {
                uint64_t next=(uint64_t)*count+256;
                if (next>UINT32_MAX || next*sizeof(*p->emitters)>p->c->props.limits.maxStorageBufferRange) next=(uint64_t)*count+1;
                if (next*sizeof(*p->emitters)>p->c->props.limits.maxStorageBufferRange) return 0;
                void *grown=realloc(p->emitters,(size_t)next*sizeof(*p->emitters));if (!grown) return 0;
                p->emitters=grown;p->emitter_capacity=(uint32_t)next;
            }
            uint64_t offset=instance->indices?0:(uint64_t)draw->first_vertex*instance->stride;
            if (offset>UINT64_MAX-instance->positions) return 0;
            uint64_t index_offset=(uint64_t)draw->first_vertex*4;
            if (instance->indices && ((instance->indices&3) || index_offset>UINT64_MAX-instance->indices)) return 0;
            RtNativeEmitter *emitter=p->emitters+(*count)++;
            *emitter=(RtNativeEmitter){.positions=instance->positions+offset,.stride=instance->stride,
                .triangles=draw->vertices/3,.geometry=draw->material,.first_triangle=*triangles,
                .indices=instance->indices?instance->indices+index_offset:0,
                .vertices=instance->indices?instance->vertices:draw->vertices,.index_count=instance->indices?draw->vertices:0,
                .pad={(instance->flags&RT_RAY_INSTANCE_MODEL)|(forward?2u:0u),i}};
            memcpy(emitter->model,instance->model,sizeof emitter->model);
            if (forward) p->forward_emitters[draw->material]=1;
            *triangles+=draw->vertices/3;
        }
    }
    return 1;
}
// Stream large tables through the existing fence-owned mapped blocks. The
// command recorder copies only VkBufferCopy, not the full multi-MiB payload.
// One physical destination is reused by visibility and lighting, in order.
static void upload_geometry(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f,int emission) {
    // Tag only the current frame's proven additive emitters. Secondary diffuse
    // transport then omits the emission estimated by the direct area sampler.
    NativeBuffer *dst=p->buffers+GEOMETRY;
    RtMaterialGeometry chunk[57];upload_begin(cb);
    const uint32_t block=(4u<<20)/sizeof *chunk;
    const char *option=getenv("XCX_RT_STAGE_GEOMETRY");
    int stream=fence && f->geometry_count>57 && !(option && !strcmp(option,"0"));
    for (uint32_t first=0;first<f->geometry_count;) {
        uint32_t count=f->geometry_count-first;
        if (stream) {
            if (count>block) count=block;
            uint32_t bytes=count*sizeof *chunk;
            VkDescriptorBufferInfo src;
            if (snapshot_bytes(p,fence,f->geometry+first,bytes,&src,emission,first)) {
                VkBufferCopy region={src.offset,(uint64_t)first*sizeof *chunk,bytes};
                vkCmdCopyBuffer(cb,src.buffer,dst->buffer,1,&region);
                dst->shadow_valid=0;upload_sent_bytes+=bytes;first+=count;continue;
            }
            stream=0;
        }
        // Fall back for this and all remaining rows, never reissue a range.
        if (count>57) count=57;
        memcpy(chunk,f->geometry+first,count*sizeof *chunk);
        if (emission) for (uint32_t i=0;i<count;i++) {
            chunk[i].flags&=~32u;
            if (first+i<p->forward_count && p->forward_emitters[first+i]) chunk[i].flags|=32u;
        }
        upload_chunks(cb,p->buffers+GEOMETRY,chunk,count*sizeof *chunk,(uint64_t)first*sizeof *chunk);first+=count;
    }
}
// API maxima describe legal individual allocations, not a useful working set.
// Reuse a bounded pool for complete screen tiles; every pixel/sample is still
// processed. Scene metadata and persistent geometry are not reduced or evicted.
static uint32_t bound_tile_working_set(uint32_t capacity,uint64_t bytes[NATIVE_BUFFERS]) {
    // XCX_RT_TILE_BUDGET_MIB: working memory of one screen tile. Every tile
    // repeats the same chain of dispatches, so few large tiles cost less GPU
    // time than many small ones when video memory allows.
    static uint64_t budget;
    if (!budget) {
        const char *option=getenv("XCX_RT_TILE_BUDGET_MIB");
        unsigned long long megabytes=option?strtoull(option,NULL,10):0;
        if (megabytes<64 || megabytes>8192) megabytes=256;
        budget=megabytes*1024*1024;
        rt_log("rt native tiles: working memory budget %llu MiB",megabytes);
    }
    uint64_t stride=0;
    for (unsigned i=0;i<TEMPORARY_BUFFERS;i++) stride+=bytes[temporary_buffers[i]]/capacity;
    if (!stride || (uint64_t)capacity*stride<=budget) return capacity;
    uint32_t next=(uint32_t)(budget/stride);if (!next) next=1;
    if (next>=64) next-=next%64;
    for (unsigned i=0;i<TEMPORARY_BUFFERS;i++) bytes[temporary_buffers[i]]=bytes[temporary_buffers[i]]/capacity*next;
    return next;
}
// The lighting draws of one submission trace the same scene tables (the
// caller shares them), so the tables derived from them are built for the first
// draw and read by the others. XCX_RT_SHARE_PASS_TABLES=0 builds them for
// every draw again.
typedef struct { uint64_t fence;const void *materials,*draws,*instances,*geometry,*vertex,*fused,*traversal,*warm;
    uint32_t counts[6]; } PassScene;
static int pass_scene_same(PassScene *last,const VkRtNativeFrame *f,uint64_t fence,uint32_t extra) {
    static int enabled=-1;
    if (enabled<0) { const char *o=getenv("XCX_RT_SHARE_PASS_TABLES");enabled=!(o && !strcmp(o,"0")); }
    PassScene now={fence,f->materials,f->draws,f->instances,f->geometry,f->vertex_materials,f->fused_materials,f->traversal_materials,
        f->warm_colour_programs,{f->material_count,f->draw_count,f->instance_count,f->geometry_count,f->warm_colour_count,extra}};
    int same=enabled && fence && !memcmp(last,&now,sizeof now);
    *last=now;return same;
}
static PassScene traversal_scene; // one state in VkRtNative, whichever pass prepared it
static int select_traversal_batches(VkRtNative *p,const VkRtNativeFrame *f) {
    p->tables=NULL;
    if (p->traversal_capacity<f->material_count) {
        void *next=realloc(p->traversal_batches,f->material_count);if (!next) return 0;
        p->traversal_batches=next;p->traversal_capacity=f->material_count;
    }
    memset(p->traversal_batches,0,f->material_count);
    for (uint32_t i=0;i<f->draw_count;i++) {
        const RtRayDraw *draw=f->draws+i;
        // Exactly the eligibility used by nextCandidate in the traversal shader.
        if (draw->batch<f->material_count && draw->material<f->geometry_count && draw->vertices>=3 &&
            (draw->flags&RT_RAY_DRAW_CUTOUT) && !(draw->flags&RT_RAY_DRAW_REPLACED))
            p->traversal_batches[draw->batch]=1;
    }
    return 1;
}
// One dense bit per eligible cutout batch, independent of opaque batch count.
static uint32_t candidate_word_count(VkRtNative *p,const VkRtNativeFrame *f) {
    uint32_t count=0;for (uint32_t i=0;i<f->material_count;i++) count+=p->traversal_batches[i]!=0;
    return count?count/32u+(count%32u!=0):1u;
}
static void upload_candidate_map(VkRtNative *p,VkCommandBuffer cb,const VkRtNativeFrame *f,unsigned buffer) {
    uint32_t count=0;for (uint32_t i=0;i<f->material_count;i++) count+=p->traversal_batches[i]!=0;
    uint32_t header[2]={f->material_count,count},chunk[1024],slot=0;
    upload_begin(cb);upload_chunks(cb,p->buffers+buffer,header,sizeof header,0);
    for (uint32_t first=0;first<f->material_count;) {
        uint32_t n=f->material_count-first;if (n>1024) n=1024;
        for (uint32_t i=0;i<n;i++) chunk[i]=p->candidate_slots?p->candidate_slots[first+i]:p->traversal_batches[first+i]?slot++:UINT32_MAX;
        upload_chunks(cb,p->buffers+buffer,chunk,n*4,8+(uint64_t)first*4);first+=n;
    }
}
static const VkRtMaterialSnapshot *traversal_material(VkRtNative *p,const VkRtNativeFrame *f,uint32_t batch,VkRtMaterial **pipeline) {
    if (!p->traversal_batches[batch]) { *pipeline=NULL;return NULL; }
    if (p->tables && p->tables->materials[batch].pipeline) {
        *pipeline=p->tables->materials[batch].pipeline;return p->tables->materials+batch;
    }
    if (f->traversal_materials && f->traversal_materials[batch]) {
        const VkRtMaterialSnapshot *material=f->traversal_materials[batch];*pipeline=material->pipeline;return material;
    }
    const VkRtMaterialSnapshot *material=f->materials[batch];
    *pipeline=material?vk_rt_material_traversal(material->pipeline):NULL;return material;
}
static void release_traversal_tables(void *arg) {
    TraversalTables *tables=arg;
    for (uint32_t i=0;i<tables->count;i++) vk_rt_material_snapshot_free(tables->materials+i);
    free(tables->materials);free(tables);
}
static int compare_bank_programs(const void *a,const void *b) {
    uintptr_t x=(uintptr_t)*(VkRtMaterial *const*)a,y=(uintptr_t)*(VkRtMaterial *const*)b;
    return x<y?-1:x>y;
}
static int prepare_unified_traversal(VkRtNative *p,const VkRtNativeFrame *f,TraversalTables *tables) {
    const char *option=getenv("XCX_RT_UNIFIED_TRAVERSAL_BANK");
    static int logged_option;
    if(!logged_option){rt_log("rt unified traversal option: %s",option?option:"unset");logged_option=1;}
    if(!option || strcmp(option,"1"))return 0;
    uint32_t count=0;for(uint32_t i=0;i<f->material_count;i++)count+=p->traversal_batches[i]!=0;
    if(!count)return 0;
    VkRtMaterialSnapshot *views=calloc(count,sizeof *views);
    const VkRtMaterialSnapshot **rows=calloc(count,sizeof *rows);
    VkRtMaterial **programs=calloc(count,sizeof *programs);uint32_t *indices=calloc(count,4);
    int ready=0;if(!views || !rows || !programs || !indices)goto unified_done;
    uint32_t at=0;
    for(uint32_t i=0;i<f->material_count;i++)if(p->traversal_batches[i]) {
        VkRtMaterial *pipeline;const VkRtMaterialSnapshot *row=traversal_material(p,f,i,&pipeline);
        // Descriptor capacity bounds one resource table, never scene coverage.
        // Larger or unsupported cohorts retain their complete exact schedule.
        if(!row || !vk_rt_material_bank_compatible(pipeline))continue;
        views[at]=*row;views[at].pipeline=pipeline;rows[at]=views+at;
        programs[at]=pipeline;indices[at++]=i;
    }
    count=at;if(!count)goto unified_done;
    for(uint32_t i=0;i<count;i++)if(count>vk_rt_material_table_capacity(programs[i]))goto unified_done;
    qsort(programs,count,sizeof *programs,compare_bank_programs);
    uint32_t unique=0;
    for(uint32_t i=0;i<count;i++)if(!unique || programs[i]!=programs[unique-1])programs[unique++]=programs[i];
    int state;VkRtMaterial *bank=vk_rt_material_bank_request(programs,unique,&state);
    if(!bank || state!=1)bank=vk_rt_material_bank_available(programs,unique);
    if(!bank)goto unified_done;
    uint32_t covered=0;
    for(uint32_t i=0;i<count;i++)if(vk_rt_material_bank_index(bank,rows[i]->pipeline)!=UINT32_MAX) {
        views[covered]=views[i];rows[covered]=views+covered;indices[covered++]=indices[i];
    }
    count=covered;
    if(!count || !vk_rt_material_bank_snapshot(bank,rows,count,0,tables->materials+indices[0]))goto unified_done;
    for(uint32_t i=0;i<count;i++)programs[i]=rows[i]->pipeline;
    qsort(programs,count,sizeof *programs,compare_bank_programs);unique=0;
    for(uint32_t i=0;i<count;i++)if(!unique || programs[i]!=programs[unique-1])programs[unique++]=programs[i];
    // Every eligible cutout shares one candidate bit/list and one GPU traversal.
    // Resource row and exact native program are still independent per draw.
    for(uint32_t row=0;row<count;row++) {
        uint32_t i=indices[row];p->resource_map[2*i]=vk_rt_material_bank_index(bank,views[row].pipeline);
        p->resource_map[2*i+1]=row|0x80000000u;p->candidate_slots[i]=0;p->traversal_batches[i]=row==0;
    }
    static uint32_t previous_count,previous_programs;
    if(previous_count!=count || previous_programs!=unique) {
        rt_log("rt unified traversal selected: %u resource rows, %u native programs, one candidate traversal",count,unique);
        previous_count=count;previous_programs=unique;
    }
    ready=1;
unified_done:
    free(views);free(rows);free(programs);free(indices);return ready;
}
static int prepare_traversal_tables(VkRtNative *p,const VkRtNativeFrame *f,uint64_t fence) {
    if (p->table_capacity<f->material_count) {
        uint32_t *map=calloc((size_t)f->material_count*2,sizeof *map),*slots=calloc(f->material_count,sizeof *slots);
        if (!map || !slots) { free(map);free(slots);return 0; }
        free(p->resource_map);free(p->candidate_slots);p->resource_map=map;p->candidate_slots=slots;p->table_capacity=f->material_count;
    }
    for (uint32_t i=0;i<f->material_count;i++) { p->resource_map[i*2]=UINT32_MAX;p->resource_map[i*2+1]=0;p->candidate_slots[i]=UINT32_MAX; }
    TraversalTables *tables=calloc(1,sizeof *tables);if (!tables) return 0;
    tables->count=f->material_count;tables->materials=calloc(tables->count,sizeof *tables->materials);
    if (!tables->materials) { free(tables);return 0; }
    int unified=prepare_unified_traversal(p,f,tables);
    uint32_t dense=unified?1:0,original=0;
    for (uint32_t i=0;i<f->material_count;i++) original+=p->traversal_batches[i]!=0;
    for (uint32_t i=0;i<f->material_count;i++) {
        if (!p->traversal_batches[i] || p->resource_map[i*2]!=UINT32_MAX) continue;
        VkRtMaterial *pipeline;const VkRtMaterialSnapshot *first=traversal_material(p,f,i,&pipeline);
        uint32_t capacity=vk_rt_material_table_capacity(pipeline);
        // An unsupported resource form keeps its exact individual evaluator.
        if (capacity<2 || !first) {
            p->resource_map[i*2]=i;p->candidate_slots[i]=dense++;continue;
        }
        const VkRtMaterialSnapshot **rows=malloc((size_t)capacity*sizeof *rows);
        uint32_t *indices=malloc((size_t)capacity*sizeof *indices),count=0;
        if (!rows || !indices) { free(rows);free(indices);release_traversal_tables(tables);return 0; }
        for (uint32_t j=i;j<f->material_count && count<capacity;j++) {
            if (!p->traversal_batches[j] || p->resource_map[j*2]!=UINT32_MAX) continue;
            VkRtMaterial *other;const VkRtMaterialSnapshot *row=traversal_material(p,f,j,&other);
            if (other==pipeline && row) { rows[count]=row;indices[count++]=j; }
        }
        if (count>1 && !vk_rt_material_table_snapshot(pipeline,rows,count,tables->materials+i)) {
            free(rows);free(indices);release_traversal_tables(tables);return 0;
        }
        for (uint32_t row=0;row<count;row++) {
            uint32_t j=indices[row];p->resource_map[j*2]=i;p->resource_map[j*2+1]=row;
            p->candidate_slots[j]=dense;if (j!=i) p->traversal_batches[j]=0;
        }
        dense++;free(rows);free(indices);
    }
    p->unified_traversal=unified && dense==1;
    p->tables=tables;vk_completion_add(fence,release_traversal_tables,tables);
    static uint32_t previous_original,previous_dense;
    if (original!=previous_original || dense!=previous_dense) {
        rt_log("rt traversal resource tables: %u resource batches in %u program pages",original,dense);
        previous_original=original;previous_dense=dense;
    }
    return 1;
}
typedef struct {
    VkRtMaterialSnapshot *owned,*views;const VkRtMaterialSnapshot **selected,**remaining_vertices;
    uint32_t *map,*groups,*programs,count,group_count,program_rows,fused_vertices,bank_leader,coherent_order;
} ColourTables;
static void release_colour_tables(void *arg) {
    ColourTables *t=arg;
    if (t->owned) for(uint32_t i=0;i<t->count;i++)vk_rt_material_snapshot_free(t->owned+i);
    free(t->owned);free(t->views);free(t->selected);free(t->remaining_vertices);free(t->map);free(t->groups);free(t->programs);free(t);
}
// One GPU-selected native function bank shares a bindless resource page.
// Queue entries retain independent geometry, resource-row and native-program IDs.
// Pending/unsupported programs continue through the exact existing evaluator.
static void prepare_unified_colour(VkRtNative *p,const VkRtNativeFrame *f,ColourTables *t) {
    (void)p;
    const char *option=getenv("XCX_RT_UNIFIED_COLOUR_BANK");
    if(!option || strcmp(option,"1"))return;
    uint32_t native_rows=0,missing_pairs=0,incompatible_pairs=0;
    if(f->warm_colour_count>UINT32_MAX-t->count)return;
    const VkRtMaterialSnapshot **rows=calloc(t->count,sizeof *rows);
    VkRtMaterial **programs=calloc((size_t)t->count+f->warm_colour_count,sizeof *programs);
    VkRtMaterialSnapshot *paired_views=calloc(t->count,sizeof *paired_views);
    uint32_t *indices=calloc(t->count,4),*mapping=calloc(t->count,4);
    if(!rows || !programs || !indices || !mapping || !paired_views)goto colour_bank_done;
    const char *paired_option=getenv("XCX_RT_FUSED_NATIVE_COLOUR");
    int paired=paired_option && !strcmp(paired_option,"1");
    uint32_t count=0;
    for(uint32_t i=0;i<t->count;i++) {
        const VkRtMaterialSnapshot *row=f->materials[i];
        if(paired && f->vertex_materials && f->vertex_materials[i]) {
            native_rows++;
            const VkRtMaterialSnapshot *source=f->fused_materials?f->fused_materials[i]:NULL;
            VkRtMaterial *view=source?source->pipeline:NULL;
            if(!source){source=f->traversal_materials?f->traversal_materials[i]:NULL;
                view=source?vk_rt_material_colour_pair_view(source->pipeline):NULL;}
            // Until the paired original programs are ready this row keeps the
            // existing separate VS/FS evaluator. Never invent missing inputs.
            if(!view){if(source)incompatible_pairs++;else missing_pairs++;continue;}
            paired_views[i]=*source;paired_views[i].pipeline=view;row=paired_views+i;
        }
        if(!row || !vk_rt_material_bank_compatible(row->pipeline))continue;
        rows[count]=row;programs[count]=row->pipeline;indices[count++]=i;
    }
    if(!count)goto colour_bank_done;
    // A flat bank's resource-row buffer is independent of its descriptor array
    // capacity. Admission below checks the actual deduplicated descriptors and
    // storage-buffer limits; the old 4096-row page size must not veto the bank.
    // The programs of this frame's rows, sorted: they are asked for before the warm ones below.
    VkRtMaterial **frame_programs=malloc((size_t)count*sizeof *frame_programs);uint32_t frame_unique=0;
    if(frame_programs) {
        memcpy(frame_programs,programs,(size_t)count*sizeof *frame_programs);
        qsort(frame_programs,count,sizeof *frame_programs,compare_bank_programs);
        for(uint32_t i=0;i<count;i++)if(!frame_unique || frame_programs[i]!=frame_programs[frame_unique-1])frame_programs[frame_unique++]=frame_programs[i];
    }
    uint32_t requested=count;
    for(uint32_t i=0;i<f->warm_colour_count;i++)if(vk_rt_material_bank_compatible(f->warm_colour_programs[i]))
        programs[requested++]=f->warm_colour_programs[i];
    qsort(programs,requested,sizeof *programs,compare_bank_programs);
    uint32_t unique=0;
    for(uint32_t i=0;i<requested;i++)if(!unique || programs[i]!=programs[unique-1])programs[unique++]=programs[i];
    // Banks are immutable and grow by addition: the ready banks that hold this frame's programs are each one
    // dispatch page, and the programs no ready bank holds are asked for as one small bank of their own.
    // (One bank of everything met so far was rebuilt whole for every new program: 58 s in the driver for
    // one program more, minutes after a 20 m walk, with every new material on the slow page path meanwhile.)
    // A row of a later bank is numbered after the rows of the earlier ones, so one program map serves all.
    uint32_t covered=0,banks=0,native_programs=0,first_leader=UINT32_MAX,remaining=unique;
    const VkRtMaterialSnapshot **bank_rows=calloc(count,sizeof *bank_rows);
    uint32_t *bank_indices=calloc(count,4);uint8_t *done=calloc(count,1);
    if(!bank_rows || !bank_indices || !done){free(bank_rows);free(bank_indices);free(done);free(frame_programs);goto colour_bank_done;}
    while(remaining && covered<count && banks<64) {
        VkRtMaterial *bank=vk_rt_material_bank_available(programs,remaining);
        if(!bank)break;
        uint32_t n=0;
        for(uint32_t i=0;i<count;i++)if(!done[i] && vk_rt_material_bank_index(bank,rows[i]->pipeline)!=UINT32_MAX) {
            bank_rows[n]=rows[i];bank_indices[n++]=i;
        }
        uint32_t kept=0;
        for(uint32_t i=0;i<remaining;i++)if(vk_rt_material_bank_index(bank,programs[i])==UINT32_MAX)programs[kept++]=programs[i];
        if(kept==remaining)break;
        native_programs+=remaining-kept;remaining=kept;
        if(!n)continue;
        uint32_t leader=indices[bank_indices[0]];
        if(!vk_rt_material_bank_snapshot(bank,bank_rows,n,covered,t->owned+leader))break;
        for(uint32_t r=0;r<n;r++) {
            uint32_t i=indices[bank_indices[r]];done[bank_indices[r]]=1;
            t->map[i*2]=leader;t->map[i*2+1]=covered+r;
            mapping[covered+r]=vk_rt_material_bank_index(bank,bank_rows[r]->pipeline);
            if(paired && f->vertex_materials && f->vertex_materials[i]) {
                t->fused_vertices++;
                if(t->remaining_vertices)t->remaining_vertices[i]=NULL;
            }
        }
        t->selected[leader]=t->owned+leader;
        if(first_leader==UINT32_MAX)first_leader=leader;
        covered+=n;banks++;
    }
    free(bank_rows);free(bank_indices);free(done);
    if(remaining) {
        // What the frame draws first; programs only met earlier (warm) once the frame waits for nothing.
        int state;uint32_t wanted=0;
        if(frame_programs) {
            uint32_t j=0;
            for(uint32_t i=0;i<remaining;i++) {
                while(j<frame_unique && (uintptr_t)frame_programs[j]<(uintptr_t)programs[i])j++;
                if(j<frame_unique && frame_programs[j]==programs[i])frame_programs[wanted++]=programs[i];
            }
        }
        if(wanted)vk_rt_material_bank_request(frame_programs,wanted,&state);
        else vk_rt_material_bank_request(programs,remaining,&state);
    }
    free(frame_programs);frame_programs=NULL;
    if(!covered)goto colour_bank_done;
    unique=native_programs;count=covered;
    t->programs=mapping;t->program_rows=count;t->bank_leader=first_leader;mapping=NULL;
    static uint32_t previous_count,previous_programs;
    if(previous_count!=count || previous_programs!=unique) {
        rt_log("rt unified colour selected: %u resource rows, %u native programs in %u banks, %u programs waiting for a bank",count,unique,banks,remaining);
        previous_count=count;previous_programs=unique;
    }
colour_bank_done:
    if(native_rows) {
        static uint32_t last_native,last_missing,last_incompatible,last_fused;
        if(native_rows!=last_native || missing_pairs!=last_missing || incompatible_pairs!=last_incompatible || t->fused_vertices!=last_fused) {
            rt_log("rt fused native availability: native=%u pair_pending=%u pair_incompatible=%u bank_covered=%u",
                native_rows,missing_pairs,incompatible_pairs,t->fused_vertices);
            last_native=native_rows;last_missing=missing_pairs;last_incompatible=incompatible_pairs;last_fused=t->fused_vertices;
        }
    }
    free(rows);free(programs);free(indices);free(mapping);free(paired_views);
}
// Empty batch slots cannot produce a material hit: their draw's material
// index is UINT32_MAX and the queue rejects it before hit publication. They
// must not prevent a complete bank of the actual evaluators using direct jobs.
static uint32_t colour_bank_direct_leader(const VkRtNativeFrame *f,const ColourTables *t) {
    if(!t || !t->program_rows || !t->map)return UINT32_MAX;
    uint32_t leader=UINT32_MAX,required=0;
    for(uint32_t i=0;i<f->material_count;i++)if(f->materials[i]) {
        uint32_t group=t->map[i*2];
        if(group>=f->material_count)return UINT32_MAX;
        if(leader==UINT32_MAX)leader=group;
        else if(leader!=group)return UINT32_MAX;
        required++;
    }
    if(required!=t->program_rows)return UINT32_MAX;
    for(uint32_t i=0;i<f->draw_count;i++) {
        const RtRayDraw *draw=f->draws+i;
        if(!(draw->flags&RT_RAY_DRAW_REPLACED) && draw->material<f->geometry_count &&
            draw->batch<f->material_count && !f->materials[draw->batch])return UINT32_MAX;
    }
    return leader;
}
static ColourTables *prepare_colour_tables(VkRtNative *p,const VkRtNativeFrame *f,uint64_t fence) {
    ColourTables *t=calloc(1,sizeof *t);if(!t)return NULL;t->count=f->material_count;
    t->owned=calloc(t->count,sizeof *t->owned);t->selected=calloc(t->count,sizeof *t->selected);
    t->map=malloc((size_t)t->count*8);
    t->views=calloc(t->count,sizeof *t->views);t->groups=malloc((size_t)t->count*4);
    if(!t->owned || !t->selected || !t->map || !t->views || !t->groups)goto fail;
    if(f->vertex_materials) {
        t->remaining_vertices=malloc((size_t)t->count*sizeof *t->remaining_vertices);
        if(!t->remaining_vertices)goto fail;
        memcpy(t->remaining_vertices,f->vertex_materials,(size_t)t->count*sizeof *t->remaining_vertices);
    }
    for(uint32_t i=0;i<t->count;i++){t->map[i*2]=UINT32_MAX;t->map[i*2+1]=0;t->groups[i]=UINT32_MAX;}
    const char *generated_option=getenv("XCX_RT_GENERATED_MATERIALS");
    int generated=p->c->has_rt_generated_commands && !(generated_option && !strcmp(generated_option,"0"));
    prepare_unified_colour(p,f,t);
    uint32_t pages=t->program_rows!=0;
    for(uint32_t i=0;i<t->count;i++) {
        if(t->map[i*2]!=UINT32_MAX)continue;
        const VkRtMaterialSnapshot *first=f->materials[i];
        uint32_t capacity=first?vk_rt_material_table_capacity(first->pipeline):0;
        if(generated && capacity>p->c->rt_generated_max_programs)capacity=p->c->rt_generated_max_programs;
        if(generated && capacity>p->c->rt_generated_max_sequences)capacity=p->c->rt_generated_max_sequences;
        t->selected[i]=first;
        if(capacity<2){t->map[i*2]=i;pages+=first!=NULL;continue;}
        const VkRtMaterialSnapshot **rows=malloc((size_t)capacity*sizeof *rows);
        uint32_t *indices=malloc((size_t)capacity*4),n=0;
        if(!rows || !indices){free(rows);free(indices);goto fail;}
        for(uint32_t j=i;j<t->count && n<capacity;j++)if(t->map[j*2]==UINT32_MAX &&
            f->materials[j] && (generated?vk_rt_material_table_compatible(first->pipeline,f->materials[j]->pipeline):f->materials[j]->pipeline==first->pipeline)){
                rows[n]=f->materials[j];indices[n++]=j;
            }
        if((generated || n>1 || vk_rt_material_is_gather(vk_rt_material_table_pipeline(first->pipeline))) && !vk_rt_material_table_snapshot(first->pipeline,rows,n,t->owned+i)){free(rows);free(indices);goto fail;}
        for(uint32_t row=0;row<n;row++){
            uint32_t leader=i;
            if(generated){
                uint32_t earlier=0;while(earlier<row && rows[earlier]->pipeline!=rows[row]->pipeline)earlier++;
                leader=indices[earlier];
                if(earlier==row){
                    t->views[leader]=t->owned[i];t->views[leader].pipeline=vk_rt_material_table_pipeline(rows[row]->pipeline);
                    t->selected[leader]=t->views+leader;t->groups[leader]=t->group_count;pages++;
                }
            }
            t->map[indices[row]*2]=leader;t->map[indices[row]*2+1]=row;
        }
        if(generated)t->group_count++;
        else {if(n>1 || t->owned[i].pipeline)t->selected[i]=t->owned+i;pages++;}
        free(rows);free(indices);
    }
    static uint32_t previous_count,previous_pages;
    if(previous_count!=t->count || previous_pages!=pages){
        rt_log("rt colour resource tables: %u resource batches in %u program pages; %u GPU-generated descriptor pages",t->count,pages,t->group_count);
        previous_count=t->count;previous_pages=pages;
    }
    const char *coherent_option=getenv("XCX_RT_COHERENT_COLOUR_QUEUE");
    if(t->program_rows && coherent_option && !strcmp(coherent_option,"1")) {
        uint32_t *ordered=rt_material_order_map(t->map,t->count,t->programs,t->program_rows,t->bank_leader);
        if(ordered){free(t->map);t->map=ordered;t->coherent_order=1;}
    }
    vk_completion_add(fence,release_colour_tables,t);return t;
fail:release_colour_tables(t);return NULL;
}
static int compare_pipeline(const void *a,const void *b) {
    uintptr_t x=*(const uintptr_t*)a,y=*(const uintptr_t*)b;return x<y?-1:x>y;
}
static void log_program_classes(VkRtNative *p,const VkRtNativeFrame *f) {
    static uint32_t previous;const char *option=getenv("XCX_RT_STAGE_TIMINGS");
    if (!option || strcmp(option,"1") || previous==f->material_count) return;
    uintptr_t *classes=malloc((size_t)f->material_count*sizeof *classes);if (!classes) return;
    uint32_t totals[2]={0},unique[2]={0};
    for (unsigned kind=0;kind<2;kind++) {
        for (uint32_t i=0;i<f->material_count;i++) {
            VkRtMaterial *pipeline=NULL;
            if (kind) traversal_material(p,f,i,&pipeline);
            else if (f->materials[i]) pipeline=f->materials[i]->pipeline;
            if (pipeline) classes[totals[kind]++]=(uintptr_t)pipeline;
        }
        qsort(classes,totals[kind],sizeof *classes,compare_pipeline);
        for (uint32_t i=0;i<totals[kind];i++) if (!i || classes[i]!=classes[i-1]) unique[kind]++;
    }
    rt_log("rt program classes: colour=%u programs/%u resource batches, traversal=%u programs/%u resource batches",
        unique[0],totals[0],unique[1],totals[1]);free(classes);previous=f->material_count;
}
static uint32_t traversal_batch_count(const VkRtNative *p,const VkRtNativeFrame *f) {
    uint32_t count=0;for (uint32_t i=0;i<f->material_count;i++) count+=p->traversal_batches[i]!=0;return count;
}
static int candidate_cache_enabled(const VkRtNative *p) {
    const char *option=getenv("XCX_RT_CACHE_CANDIDATES");
    if(option && !strcmp(option,"0"))return 0;
    if(option && !strcmp(option,"1"))return 1;
    // A complete unified bank evaluates every cutout in one query. The old
    // 784-byte cache per primary/shadow ray exists to replay intersections for
    // separate material programs. Keep it for mixed/legacy schedules, and use
    // the already validated uncached query for the unified schedule.
    return !p->unified_traversal;
}
static uint64_t candidate_list_stride(uint32_t count) { return ((uint64_t)count*4+31)&~15ull; }
// Build every material's queue together instead of scanning the full ray tile
// separately for every material. Primary and shadow lists have separate storage.
// Work commands are GPU-owned, with the same fence lifetime as their ray tiles.
static int native_work_info(VkRtNative *p,uint64_t address,VkDescriptorBufferInfo *out) {
    unsigned indices[]={PIXEL_MAP,VISIBILITY_WORK};
    for(unsigned i=0;i<2;i++) {
        NativeBuffer *buffer=p->buffers+indices[i];
        if(buffer->bytes>=16 && address>=buffer->address && address-buffer->address<=buffer->bytes-16 &&
            (address-buffer->address)%4==0) {
            *out=(VkDescriptorBufferInfo){buffer->buffer,address-buffer->address,16};return 1;
        }
    }
    return 0;
}
static PFN_vkCmdEndConditionalRenderingEXT begin_tile_predicate(VkRtNative *p,VkCommandBuffer cb) {
    const char *option=getenv("XCX_RT_PREDICATE_TILES");
    if (!p->c->has_conditional_rendering || (option && !strcmp(option,"0"))) return NULL;
    PFN_vkCmdBeginConditionalRenderingEXT begin=(PFN_vkCmdBeginConditionalRenderingEXT)vkGetDeviceProcAddr(p->c->device,"vkCmdBeginConditionalRenderingEXT");
    PFN_vkCmdEndConditionalRenderingEXT end=(PFN_vkCmdEndConditionalRenderingEXT)vkGetDeviceProcAddr(p->c->device,"vkCmdEndConditionalRenderingEXT");
    if (!begin || !end) return NULL;
    // The primary copied this tile's exact GPU count into the shared header.
    // This secondary owns the complete scope: no inherited/nested predicate.
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,.srcAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_CONDITIONAL_RENDERING_BIT_EXT,.dstAccessMask=VK_ACCESS_2_CONDITIONAL_RENDERING_READ_BIT_EXT};
    VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(cb,&dependency);
    VkConditionalRenderingBeginInfoEXT info={.sType=VK_STRUCTURE_TYPE_CONDITIONAL_RENDERING_BEGIN_INFO_EXT,
        .buffer=p->buffers[VISIBILITY_WORK].buffer,.offset=12};
    begin(cb,&info);return end;
}
static int native_bounce_record(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f,
    const RtNativeBounceParameters *parameters) {
    VkDescriptorBufferInfo command,*work=NULL;
    if(parameters->work){if(!native_work_info(p,parameters->work,&command))return 0;work=&command;}
    return vk_rt_hybrid_bounce_work_record(p->hybrid,cb,fence,f->scene,f->native.images+5,parameters,work);
}
static int native_emission_record(VkRtNative *p,VkCommandBuffer cb,const RtNativeEmissionParameters *parameters) {
    VkDescriptorBufferInfo command,*work=NULL;
    if(parameters->work){if(!native_work_info(p,parameters->work,&command))return 0;work=&command;}
    return vk_rt_hybrid_emission_work_record(p->hybrid,cb,parameters,work);
}
static int native_queue_record(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f,
    const RtRayQueueParameters *queue) {
    VkDescriptorBufferInfo indirect,*work=NULL;
    uint64_t work_address=queue->work?queue->work:(queue->candidate_reserved&RT_RAY_QUEUE_GPU_WORK)?queue->resolved_materials:0;
    if(work_address){if(!native_work_info(p,work_address,&indirect))return 0;work=&indirect;}
    RtRayQueueParameters cached=*queue;
    if(candidate_cache_enabled(p))cached.candidate_reserved|=RT_RAY_QUEUE_CACHE_CANDIDATES;
    uint32_t batches=queue->stage==0?traversal_batch_count(p,f):0;
    if (!batches) return vk_rt_hybrid_queue_work_record(p->hybrid,cb,fence,f->scene,&cached,work);
    unsigned buffer=queue->candidates==p->buffers[SHADOW_CANDIDATES].address?SHADOW_COMPACT_RAYS:COMPACT_RAYS;
    if (candidate_list_stride(queue->count)*batches>p->buffers[buffer].bytes) return 0;
    uint64_t slots=(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*8;
    if(slots>UINT32_MAX)slots=UINT32_MAX;
    if(!slots)return 0;
    // The single bank consumes a compact list directly, never per-ray mask
    // rows. Stages 0/1 can reset and populate that list in the same order as
    // their existing barriers. Direct colour already owns these two fields.
    enum { RT_RAY_QUEUE_FUSE_COMPACT=16384 };
    const char *fuse=getenv("XCX_RT_FUSE_COMPACT");
    if (fuse && !strcmp(fuse,"1") && p->unified_traversal && batches==1 &&
        cached.candidates && cached.candidate_words==1 &&
        (cached.candidate_reserved&RT_RAY_QUEUE_SPARSE_CANDIDATES) &&
        !(cached.candidate_reserved&(RT_RAY_QUEUE_DIRECT_COLOUR|RT_RAY_QUEUE_CACHE_CANDIDATES))) {
        cached.candidate_reserved|=RT_RAY_QUEUE_FUSE_COMPACT;
        cached.materials=p->buffers[buffer].address;
        cached.work_reserved=(uint32_t)slots;
        return vk_rt_hybrid_queue_work_record(p->hybrid,cb,fence,f->scene,&cached,work);
    }
    if (!vk_rt_hybrid_queue_work_record(p->hybrid,cb,fence,f->scene,&cached,work)) return 0;
    RtRayQueueParameters compact=*queue;compact.stage=7;compact.layer_reserved=batches;
    compact.candidate_reserved&=~(RT_RAY_QUEUE_DIRECT_COLOUR|RT_RAY_QUEUE_INDEXED_COLOUR);
    compact.materials=p->buffers[buffer].address;
    compact.geometry_count=(uint32_t)slots;
    return vk_rt_hybrid_queue_work_record(p->hybrid,cb,fence,f->scene,&compact,work);
}
static int compact_traversal(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f,
    VkRtMaterial *pipeline,const VkRtMaterialSnapshot *material,RtMaterialTraversalParameters *traversal,
    const VkDescriptorBufferInfo *inputs,const VkDescriptorBufferInfo *outputs,int scheduled) {
    if (traversal->batch>=f->material_count || !p->traversal_batches[traversal->batch]) return 0;
    uint32_t slot=0;for (uint32_t i=0;i<traversal->batch;i++) slot+=p->traversal_batches[i]!=0;
    unsigned buffer=traversal->candidates==p->buffers[SHADOW_CANDIDATES].address?SHADOW_COMPACT_RAYS:COMPACT_RAYS;
    uint64_t stride=candidate_list_stride(traversal->count),offset=(uint64_t)slot*stride;
    if (offset>p->buffers[buffer].bytes || stride>p->buffers[buffer].bytes-offset) return 0;
    if(candidate_cache_enabled(p))traversal->candidate_reserved|=RT_RAY_QUEUE_CACHE_CANDIDATES;
    traversal->compact_rays=p->buffers[buffer].address+offset;
    memcpy(traversal->compact_reserved,&p->buffers[RESOURCE_MAP].address,sizeof(uint64_t));
    VkDescriptorBufferInfo parameters={p->buffers[TRAVERSAL].buffer,0,sizeof *traversal},commands={p->buffers[buffer].buffer,offset,16};
    if (scheduled) {
        if (!parameter_snapshot(p,fence,traversal,sizeof *traversal,&parameters)) return 0;
        return vk_rt_material_traversal_scheduled_record(pipeline,cb,fence,material->writes,material->count,
            inputs,outputs,&parameters,f->scene,traversal->count,&commands);
    }
    if (!parameter_record(p,cb,fence,TRAVERSAL,traversal,sizeof *traversal,&parameters)) return 0;
    return vk_rt_material_traversal_indirect_record(pipeline,cb,fence,material->writes,material->count,
        inputs,outputs,&parameters,f->scene,traversal->count,&commands);
}
// Cache only the command sequence within one native lighting draw. Ray lists,
// intersections and materials are still evaluated afresh on every execution.
// Neither a camera-dependent visibility result nor a prior sample is reused.
static int traversal_batch_record(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f,
    const RtMaterialTraversalParameters *parameters,const VkDescriptorBufferInfo *inputs,
    const VkDescriptorBufferInfo *outputs,int forward_only) {
    RtMaterialTraversalParameters traversal=*parameters;
    const char *option=getenv("XCX_RT_TRAVERSAL_CHAIN");
    int scheduled=fence && !(option && !strcmp(option,"0"));
    if (scheduled) rt_compute_chain_barrier(cb,0);
    for (uint32_t batch=0;batch<f->material_count;batch++) {
        VkRtMaterial *pipeline;const VkRtMaterialSnapshot *material=traversal_material(p,f,batch,&pipeline);
        if (!pipeline) continue;
        if (forward_only) {
            const RtMaterialInterface *face=vk_rt_material_interface(pipeline);
            if (!face || (!face->shadow_input && !face->local_input)) continue;
        }
        traversal.batch=batch;
        if (!compact_traversal(p,cb,fence,f,pipeline,material,&traversal,inputs,outputs,scheduled)) return 0;
        if (scheduled) {
            // Different native programs can update the same ray and layer list.
            // Preserve their original order; immutable inputs need no transfer
            // operation or global graphics dependency between these dispatches.
            rt_compute_chain_barrier(cb,1);
        }
    }
    if (scheduled) rt_compute_chain_barrier(cb,2);
    return 1;
}
// Opacity bakes run the unified cut-out bank over micro-triangles instead of rays. Each is one direct dispatch
// behind the frame's first cut-out traversal; the candidate list's header is free to hold its command then.
static void record_bakes(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f,
    const RtMaterialTraversalParameters *base,const VkDescriptorBufferInfo *inputs,const VkDescriptorBufferInfo *outputs) {
    if (!f->bake_count || !f->bake_recorded || !fence || p->bake_fence==fence || !p->unified_traversal || p->tile_recording) return;
    p->bake_fence=fence;
    uint32_t leader=UINT32_MAX;
    for (uint32_t i=0;i<f->material_count;i++) if (p->traversal_batches[i]) { leader=i;break; }
    if (leader==UINT32_MAX) return;
    VkRtMaterial *pipeline;const VkRtMaterialSnapshot *material=traversal_material(p,f,leader,&pipeline);
    // The list of the traversal that has just run: its next user writes it again first.
    unsigned list=base->candidates==p->buffers[SHADOW_CANDIDATES].address?SHADOW_COMPACT_RAYS:COMPACT_RAYS;
    if (!pipeline || !material || p->buffers[list].bytes<16) return;
    uint64_t limit=(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0];
    for (uint32_t i=0;i<f->bake_count;i++) {
        const VkRtNativeBake *job=f->bakes+i;
        // The draw's program has to be in the bank; the shader skips it otherwise and the bake would be empty.
        if (job->batch>=f->material_count || !(p->resource_map[2*job->batch+1]&0x80000000u) || !job->cells) break;
        RtMaterialTraversalParameters t=*base;
        t.batch=leader;t.rays=job->first_cell;t.results=0;t.materials=0;t.count=job->cells;t.caster_filter=0;t.pad=0;
        t.layers=job->data;t.layer_capacity=job->instance;t.layer_reserved=job->first_triangle;
        t.mask=job->level|job->samples<<8;t.candidates=0;t.candidate_words=0;t.candidate_reserved=0x20000000u;
        t.compact_rays=0;memcpy(t.compact_reserved,&p->buffers[RESOURCE_MAP].address,sizeof(uint64_t));
        uint64_t groups=((uint64_t)job->cells+7)/8;if (groups>limit) groups=limit;
        uint32_t command[4]={(uint32_t)groups,1,1,job->cells};
        upload(cb,p->buffers+list,command,sizeof command);
        VkDescriptorBufferInfo parameters,commands={p->buffers[list].buffer,0,16};
        if (!parameter_record(p,cb,fence,TRAVERSAL,&t,sizeof t,&parameters)) break;
        rt_compute_chain_barrier(cb,0);
        if (!vk_rt_material_traversal_indirect_record(pipeline,cb,fence,material->writes,material->count,
            inputs,outputs,&parameters,f->scene,t.count,&commands)) break;
        rt_compute_chain_barrier(cb,2);
        (*f->bake_recorded)++;
    }
}
static void release_traversal_sequence(void *arg) {
    TraversalSequence *s=arg;
    vkDestroyCommandPool(s->device,s->pool,NULL);free(s);
}
static TraversalSequence *begin_tile_sequence(VkRtNative *p,uint64_t fence) {
    TraversalSequence *s=calloc(1,sizeof *s);if(!s)return NULL;
    s->device=p->c->device;
    VkCommandPoolCreateInfo pool={.sType=VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,.queueFamilyIndex=p->c->gfx_family};
    if(vkCreateCommandPool(s->device,&pool,NULL,&s->pool)!=VK_SUCCESS){free(s);return NULL;}
    VkCommandBufferAllocateInfo allocation={.sType=VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
        .commandPool=s->pool,.level=VK_COMMAND_BUFFER_LEVEL_SECONDARY,.commandBufferCount=1};
    VkCommandBufferInheritanceInfo inheritance={.sType=VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO};
    VkCommandBufferBeginInfo begin={.sType=VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags=VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT,.pInheritanceInfo=&inheritance};
    if(vkAllocateCommandBuffers(s->device,&allocation,&s->commands)!=VK_SUCCESS ||
        vkBeginCommandBuffer(s->commands,&begin)!=VK_SUCCESS){release_traversal_sequence(s);return NULL;}
    vk_completion_add(fence,release_traversal_sequence,s);return s;
}
static int traversal_sequence_matches(const TraversalSequence *s,const RtMaterialTraversalParameters *parameters,
    const VkDescriptorBufferInfo *inputs,const VkDescriptorBufferInfo *outputs,VkAccelerationStructureKHR scene,int forward_only) {
    return s->scene==scene && s->forward_only==forward_only &&
        !memcmp(&s->parameters,parameters,sizeof *parameters) &&
        s->input.buffer==inputs->buffer && s->input.offset==inputs->offset && s->input.range==inputs->range &&
        s->output.buffer==outputs->buffer && s->output.offset==outputs->offset && s->output.range==outputs->range;
}
static int traversal_sequence_record(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f,
    const RtMaterialTraversalParameters *parameters,const VkDescriptorBufferInfo *inputs,
    const VkDescriptorBufferInfo *outputs,int forward_only) {
    const char *option=getenv("XCX_RT_REUSE_TRAVERSAL_COMMANDS");
    if (p->tile_recording || !fence || (option && !strcmp(option,"0")))
        return traversal_batch_record(p,cb,fence,f,parameters,inputs,outputs,forward_only);
    RtMaterialTraversalParameters key=*parameters;
    // These fields are derived per batch by compact_traversal, not caller state.
    key.batch=0;key.compact_rays=0;memset(key.compact_reserved,0,sizeof key.compact_reserved);
    TraversalSequence *s=p->traversal_sequences;
    for (;s;s=s->next) if (traversal_sequence_matches(s,&key,inputs,outputs,f->scene,forward_only)) break;
    if (!s) {
        s=calloc(1,sizeof *s);if (!s) return 0;
        s->device=p->c->device;s->parameters=key;s->input=*inputs;s->output=*outputs;
        s->scene=f->scene;s->forward_only=forward_only;
        VkCommandPoolCreateInfo pool={.sType=VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,.queueFamilyIndex=p->c->gfx_family};
        if (vkCreateCommandPool(s->device,&pool,NULL,&s->pool)!=VK_SUCCESS) { free(s);return 0; }
        VkCommandBufferAllocateInfo allocation={.sType=VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO,
            .commandPool=s->pool,.level=VK_COMMAND_BUFFER_LEVEL_SECONDARY,.commandBufferCount=1};
        VkCommandBufferInheritanceInfo inheritance={.sType=VK_STRUCTURE_TYPE_COMMAND_BUFFER_INHERITANCE_INFO};
        VkCommandBufferBeginInfo begin={.sType=VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
            .flags=VK_COMMAND_BUFFER_USAGE_SIMULTANEOUS_USE_BIT,.pInheritanceInfo=&inheritance};
        if (vkAllocateCommandBuffers(s->device,&allocation,&s->commands)!=VK_SUCCESS ||
            vkBeginCommandBuffer(s->commands,&begin)!=VK_SUCCESS ||
            !traversal_batch_record(p,s->commands,fence,f,&key,inputs,outputs,forward_only) ||
            vkEndCommandBuffer(s->commands)!=VK_SUCCESS) { release_traversal_sequence(s);return 0; }
        // All dependencies, including the shared result writes between native
        // traversal programs, remain in this immutable secondary command buffer.
        // It can be referenced by multiple pending parts of this submission.
        s->next=p->traversal_sequences;p->traversal_sequences=s;
        vk_completion_add(fence,release_traversal_sequence,s);
    }
    vkCmdExecuteCommands(cb,1,&s->commands);return 1;
}
static int shadow_visibility(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f,
    const RtNativeBounceParameters *primary,const RtRayQueueParameters *primary_queue,
    const VkDescriptorBufferInfo *inputs,const VkDescriptorBufferInfo *outputs,int profile) {
    RtNativeBounceParameters shadow=*primary;
    RtRayQueueParameters queue=*primary_queue;
    queue.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|RT_RAY_QUEUE_VISIBILITY|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0);
    if (queue.layers) { queue.layers=p->buffers[SHADOW_LAYERS].address;queue.layer_capacity|=0x80000000u; }
    struct { uint64_t address;uint32_t capacity,reserved; } layer_header={queue.layers,queue.layer_capacity,0};
    if (queue.layers) upload(cb,p->buffers+LIGHTS,&layer_header,sizeof layer_header);
    queue.candidates=p->buffers[SHADOW_CANDIDATES].address;
    queue.rays=p->buffers[SHADOW_RAYS].address;queue.results=p->buffers[SHADOW_HITS].address;queue.stage=0;
    RtMaterialTraversalParameters traversal={.rays=queue.rays,.instances=queue.instances,.draws=queue.draws,
        .geometry=p->buffers[GEOMETRY].address,.results=queue.results,.materials=0,
        .count=queue.count,.instance_count=f->instance_count,.draw_count=f->draw_count,.geometry_count=f->geometry_count,.mask=255,
        .layers=queue.layers,.layer_capacity=queue.layer_capacity,
        .candidates=queue.candidates,.candidate_words=queue.candidate_words,.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0)};
    memcpy(traversal.world,f->parameters.world,sizeof traversal.world);
    traversal.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|RT_RAY_QUEUE_VISIBILITY|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0);
    uint32_t shadow_passes=((uint32_t)primary->material[3]&32u)?3:f->light_count;
    for (uint32_t light=0;light<shadow_passes;light++) {
        // Full replacement treats light 1 as unshadowed sky, never reading
        // its visibility slot (rt_native_bounce.comp). Leave slot IDs intact.
        if (light==1 && ((uint32_t)primary->material[3]&(1u<<19))) continue;
        static const char *const later[]={"hit-shadow-light2","hit-shadow-light3","hit-shadow-light4","hit-shadow-light5","hit-shadow-light6","hit-shadow-light7"};
        const char *label=light>=2?later[light-2<5?light-2:5]:primary->effect==0?(light?"reflection-shadow-fill":"reflection-shadow-key"):
            (light?"diffuse-shadow-fill":"diffuse-shadow-key");
        NativeStageTimer *timer=stage_timer(p,cb,fence,label,profile);
        shadow.samples=light+1;shadow.effect=3;shadow.hits=primary->hits;shadow.results=queue.rays;
        if (!native_bounce_record(p,cb,fence,f,&shadow)) return 0;
        stage_stamp(timer,cb);
        if (!native_queue_record(p,cb,fence,f,&queue)) return 0;
        stage_stamp(timer,cb);
        if (!traversal_sequence_record(p,cb,fence,f,&traversal,inputs,outputs,0)) return 0;
        stage_stamp(timer,cb);
        shadow.effect=4;shadow.hits=queue.results;shadow.results=primary->results;
        if (!native_bounce_record(p,cb,fence,f,&shadow)) return 0;
        stage_stamp(timer,cb);
    }
    if (queue.layers) { layer_header.address=primary_queue->layers;layer_header.capacity=primary_queue->layer_capacity;upload(cb,p->buffers+LIGHTS,&layer_header,sizeof layer_header); }
    return 1;
}
static int forward_layer_lighting(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f,
    int sun_enabled,int local_enabled,
    const RtNativeBounceParameters *primary,const RtRayQueueParameters *primary_queue,
    const VkDescriptorBufferInfo *inputs,const VkDescriptorBufferInfo *outputs) {
    // Flatten receiver/layer pairs on the GPU. Each native material is dispatched
    // once per sun sample, not once per possible layer. No GPU readback is used.
    RtRayQueueParameters queue=*primary_queue;
    queue.count*=queue.layer_capacity;queue.work_scale=queue.layer_capacity;queue.stage=0;
    queue.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|RT_RAY_QUEUE_VISIBILITY|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0);
    queue.layer_capacity|=0x80000000u;
    queue.candidates=p->buffers[SHADOW_CANDIDATES].address;
    queue.rays=p->buffers[SHADOW_RAYS].address;queue.results=p->buffers[SHADOW_HITS].address;
    queue.layers=p->buffers[SHADOW_LAYERS].address;
    struct { uint64_t address;uint32_t capacity,reserved; } header={primary_queue->layers,primary_queue->layer_capacity,0};
    RtNativeBounceParameters shadow=*primary;
    shadow.count=queue.count;shadow.work_scale=queue.work_scale;shadow.materials=primary_queue->layers;shadow.light_count=f->sun_samples;
    memcpy(shadow.material,f->sun,sizeof shadow.material);
    shadow.world[0][3]=f->sun_remap[0];shadow.world[1][3]=f->sun_remap[1];
    RtMaterialTraversalParameters traversal={.rays=queue.rays,.instances=queue.instances,.draws=queue.draws,
        .geometry=p->buffers[GEOMETRY].address,.results=queue.results,.materials=0,
        .count=queue.count,.instance_count=f->instance_count,.draw_count=f->draw_count,.geometry_count=f->geometry_count,
        .mask=255,.layers=queue.layers,.layer_capacity=queue.layer_capacity,
        .candidates=queue.candidates,.candidate_words=queue.candidate_words,.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0)};
    memcpy(traversal.world,f->parameters.world,sizeof traversal.world);
    for (uint32_t sample=0;sun_enabled && sample<f->sun_samples;sample++) {
        traversal.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|RT_RAY_QUEUE_VISIBILITY|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0);
        header.address=primary_queue->layers;header.capacity=primary_queue->layer_capacity;upload(cb,p->buffers+LIGHTS,&header,sizeof header);
        shadow.samples=sample+1;shadow.effect=5;shadow.rays=primary->rays;shadow.hits=primary->hits;shadow.results=queue.rays;
        if (!native_bounce_record(p,cb,fence,f,&shadow)) return 0;
        header.address=queue.layers;header.capacity=queue.layer_capacity;upload(cb,p->buffers+LIGHTS,&header,sizeof header);
        if (!native_queue_record(p,cb,fence,f,&queue)) return 0;
        if (!traversal_sequence_record(p,cb,fence,f,&traversal,inputs,outputs,0)) return 0;
        shadow.effect=6;shadow.rays=queue.rays;shadow.hits=queue.results;shadow.results=primary->results;
        if (!native_bounce_record(p,cb,fence,f,&shadow)) return 0;
    }
    header.address=primary_queue->layers;header.capacity=primary_queue->layer_capacity;upload(cb,p->buffers+LIGHTS,&header,sizeof header);
    if (local_enabled) {
    traversal.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|RT_RAY_QUEUE_VISIBILITY|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0);
    shadow.effect=9;shadow.samples=1;shadow.results=primary->results;
    if (!native_bounce_record(p,cb,fence,f,&shadow)) return 0;
    memcpy(shadow.world,primary->world,sizeof shadow.world);shadow.light_count=f->light_count;
    for (uint32_t light=0;light<f->light_count;light++) {
        if (f->lights[light].position[3]!=3 && f->lights[light].position[3]!=4) continue;
        header.address=primary_queue->layers;header.capacity=primary_queue->layer_capacity;upload(cb,p->buffers+LIGHTS,&header,sizeof header);
        shadow.samples=light+1;shadow.effect=7;shadow.rays=primary->rays;shadow.hits=primary->hits;shadow.results=queue.rays;
        if (!native_bounce_record(p,cb,fence,f,&shadow)) return 0;
        header.address=queue.layers;header.capacity=queue.layer_capacity;upload(cb,p->buffers+LIGHTS,&header,sizeof header);
        if (!native_queue_record(p,cb,fence,f,&queue)) return 0;
        if (!traversal_sequence_record(p,cb,fence,f,&traversal,inputs,outputs,0)) return 0;
        shadow.effect=8;shadow.receivers=primary->rays;shadow.rays=queue.rays;shadow.hits=queue.results;shadow.results=primary->results;
        if (!native_bounce_record(p,cb,fence,f,&shadow)) return 0;
    }
    }
    header.address=primary_queue->layers;header.capacity=primary_queue->layer_capacity;upload(cb,p->buffers+LIGHTS,&header,sizeof header);
    traversal.rays=primary_queue->rays;traversal.results=primary_queue->results;
    traversal.materials=primary_queue->resolved_materials;traversal.count=primary_queue->count;
    traversal.candidates=primary_queue->candidates;traversal.candidate_words=primary_queue->candidate_words;
    traversal.layers=primary_queue->layers;traversal.layer_capacity=primary_queue->layer_capacity;traversal.pad=1;
    traversal.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0);
    if (!traversal_sequence_record(p,cb,fence,f,&traversal,inputs,outputs,1)) return 0;
    return 1;
}
// Path-traced lighting: selects this frame's history buffer and writes the
// header rt_native_accumulate.comp reads. Every lighting draw of a frame
// covers different pixels of the same screen, so they share one buffer; the
// first draw of a frame swaps the two. The previous buffer is used only when
// it was written by the frame directly before this one. Returns the header's
// address, or 0 when the frame is not path traced or storage is unavailable.
// Path mode with a history: a pixel traces one path kind a frame (reflection,
// diffuse bounce, emitter sample) in rotation and rt_native_accumulate.comp
// keeps the others. 0: every kind every frame (XCX_RT_PATH_KINDS=0 control).
static uint32_t path_kinds(const VkRtNativeFrame *f) {
    static int enabled=-1;
    if (enabled<0) {
        const char *option=getenv("XCX_RT_PATH_KINDS"),*history=getenv("XCX_RT_PATH_HISTORY");
        enabled=!(option && !strcmp(option,"0")) && !(history && !strcmp(history,"0"));
    }
    if (pt.ui && pt.v.SAMPLES) return 0;
    if (!enabled || !f->sequence || (f->reflection_samples!=1 && !(pt.ui && !f->reflection_samples)) || f->diffuse_samples!=1) return 0;
    return f->emission_samples?3:2;
}
static uint64_t prepare_history(VkRtNative *p,VkCommandBuffer cb,const VkRtNativeFrame *f,uint64_t pixels,uint64_t fence,uint32_t kinds,uint32_t far_start) {
    const char *option=getenv("XCX_RT_PATH_HISTORY");
    if (!f->sequence || (option && !strcmp(option,"0"))) return 0;
    if (!reserve(p,HISTORY_A,pixels*32,fence) || !reserve(p,HISTORY_B,pixels*32,fence) || !reserve(p,HISTORY_HEADER,512,fence)) return 0;
    if (p->history_pixels!=pixels || p->history_address[0]!=p->buffers[HISTORY_A].address || p->history_address[1]!=p->buffers[HISTORY_B].address) {
        upload_begin(cb);
        vkCmdFillBuffer(cb,p->buffers[HISTORY_A].buffer,0,VK_WHOLE_SIZE,0);vkCmdFillBuffer(cb,p->buffers[HISTORY_B].buffer,0,VK_WHOLE_SIZE,0);
        p->history_pixels=pixels;p->history_address[0]=p->buffers[HISTORY_A].address;p->history_address[1]=p->buffers[HISTORY_B].address;
        p->history_sequence=0;p->history_valid=0;
    }
    if (pt.ui && p->history_options!=pt.generation) {
        p->history_sequence=0;p->history_valid=0;p->history_options=pt.generation;
    }
    if (p->history_sequence!=f->sequence) {
        // vk_rt_sun_gpu.c advances the sequence by this constant every frame.
        p->history_valid=p->history_sequence && (uint32_t)(p->history_sequence+2654435761u)==f->sequence;
        p->history_sequence=f->sequence;p->history_current^=1;p->history_tag=p->history_tag%127+1;
        memcpy(p->history_world[p->history_current],f->parameters.world,sizeof p->history_world[0]);
        memcpy(p->history_projection[p->history_current],f->parameters.projection,sizeof p->history_projection[0]);
        memcpy(p->history_origin[p->history_current],f->origin,sizeof p->history_origin[0]);
    }
    uint32_t current=p->history_current,previous=current^1;
    const char *frames_option=getenv("XCX_RT_PATH_HISTORY_FRAMES");
    // At half rate each term is sampled every sixth frame: a longer history keeps the sample count.
    unsigned long frames=frames_option?strtoul(frames_option,NULL,10):(kinds&512u)?48:32;if (frames<1 || frames>63) frames=32;
    if (pt.ui) { static const unsigned limits[]={8,24,48,63};frames=limits[pt.v.HISTORY]; }
    struct { uint64_t current,previous;float world[3][4],projection[4];uint32_t state[4],far_start,taps[96]; } header={
        p->history_address[current],p->history_address[previous]};
    memcpy(header.world,p->history_world[previous],sizeof header.world);
    // Receiver positions are relative to this frame's camera, last frame's rows to last frame's: the translation
    // the shader subtracts is how far the camera itself moved.
    for (unsigned i=0;i<3;i++) header.world[i][3]=p->history_origin[previous][i]-p->history_origin[current][i];
    memcpy(header.projection,p->history_projection[previous],sizeof header.projection);
    header.state[0]=p->history_valid!=0;header.state[1]=p->history_tag;header.state[2]=(p->history_tag+125)%127+1;header.state[3]=(uint32_t)frames|(kinds<<8);
    if (!f->reflection_samples) header.state[3]|=1u<<18; // path kinds start at diffuse
    header.far_start=far_start|(far_start?(far_groups()-2u)<<16:0u);
    // Fixed gather order, including the staggered inner grid at 72..95.
    // One uniform word per tap avoids a private shader array or regenerating
    // the rings and squared radii for every receiver.
    for (int i=0;i<72;i++) {
        int x,y;
        if (i<24) {
            int cell=i+(i>=12);
            x=(cell%5-2)*2;y=(cell/5-2)*2;
            int a=x,b=y;
            if (abs(y)==2 && x) a-=x>0?1:-1;
            else if (abs(x)==2 && y) b-=y>0?1:-1;
            header.taps[72+i]=(uint8_t)a|((uint8_t)b<<8)|((a*a+b*b)<<16);
        } else if (i<28) {
            x=(i==24)-(i==25);y=(i==26)-(i==27);
        } else {
            int t=(i-28)/4,along=t<5?(t-2)*2:(t-8)*3,radius=t<5?5+(t&1):9;
            x=(i&2)?-along:radius;y=(i&2)?radius:along;
            if (i&1) { x=-x;y=-y; }
        }
        header.taps[i]=(uint8_t)x|((uint8_t)y<<8)|((x*x+y*y)<<16);
    }
    _Static_assert(sizeof header<=512,"path history header");
    upload(cb,p->buffers+HISTORY_HEADER,&header,sizeof header);
    return p->buffers[HISTORY_HEADER].address;
}
static int record_receivers(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtHybridNativeBindings *native,
    const RtHybridNativeParameters *parameters) {
    VkDescriptorImageInfo views[3];VkImage images[3];int state=0;
    int guides=vk_dlss_rr_guides(parameters->tile[2],parameters->tile[3],views,images,&state);
    // Compaction already builds the panel grid. For a linear panel draw
    // its first ordinary decode also owns the grid initialization.
    if (!guides || (native->panel_scene && native->panels.buffer && !native->pixel_map.buffer && !parameters->tile[0])) {
        if (!vk_rt_hybrid_native_record(p->hybrid,cb,fence,native,parameters,0)) return 0;
        if (!guides) return 1;
    }
    return vk_rt_hybrid_guides_record(p->hybrid,cb,fence,native,parameters,views,images,state);
}
// XCX_RT_CPU_TIMINGS=1: where the render thread's time goes inside one recorded lighting pass.
uint64_t kern_now_ns(void);
static uint64_t np_time[6],np_last,np_calls;static int np_on=-1;
// Whole-call totals for the frame report of vk_rt_sun_gpu.c: record, its tile loop, visibility, calls of each.
uint64_t vk_rt_native_cpu[8];
#define NP(i) do{if(np_on>0){uint64_t n_=kern_now_ns();np_time[i]+=n_-np_last;np_last=n_;}}while(0)
static int native_record(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f);
int vk_rt_native_record(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f) {
    // XCX_RT_ONLY_CALL=n (diagnostic): only the n-th lighting draw of a submission is path traced.
    { static int only=-2;static uint64_t last;static int index;
      if (only==-2) { const char *v=getenv("XCX_RT_ONLY_CALL");only=v?atoi(v):-1; }
      if (only>=0) { if (last!=fence) { last=fence;index=0; } if (index++!=only) return 0; } }
    uint64_t start=kern_now_ns();int ok=native_record(p,cb,fence,f);
    vk_rt_native_cpu[0]+=kern_now_ns()-start;vk_rt_native_cpu[3]++;return ok;
}
static int native_record(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f) {
    if (np_on<0) { const char *v=getenv("XCX_RT_CPU_TIMINGS");np_on=v && !strcmp(v,"1"); }
    if (np_on>0) {
        if (np_calls && np_calls%600==0) {
            rt_log("rt CPU: a lighting pass: traversal tables %.3f ms, emitters %.3f, colour tables %.3f, sizing %.3f, uploads %.3f, recording and outside %.3f",
                np_time[0]/600e6,np_time[1]/600e6,np_time[2]/600e6,np_time[3]/600e6,np_time[4]/600e6,np_time[5]/600e6);
            memset(np_time,0,sizeof np_time);
        }
        np_calls++;uint64_t n_=kern_now_ns();if (np_last) np_time[5]+=n_-np_last;np_last=n_;
    }
    rec_crumb(cb,VK_CRUMB_RT,(fence<<8)|5);
    if (!p || !cb || !f || !f->scene || !f->instances || !f->instance_count || !f->draws || !f->draw_count ||
        !f->geometry || !f->geometry_count || !f->materials || !f->material_count || (f->light_count && !f->lights) ||
        (!f->reflection_samples && !f->diffuse_samples)) return 0;
    p->traversal_sequences=NULL;
    p->tile_recording=0;
    NativeStageTimer *setup_timer=stage_timer(p,cb,fence,"hybrid setup",1);
    uint64_t setup_sent=upload_sent_bytes,setup_skipped=upload_skipped_bytes;
    if (!pass_scene_same(&traversal_scene,f,fence,0) || !p->tables) {
        memset(&traversal_scene,0,sizeof traversal_scene); // a failure below must not look prepared
        if (!select_traversal_batches(p,f)) return 0;
        log_program_classes(p,f);
        if (!prepare_traversal_tables(p,f,fence)) return 0;
        NP(0);
        pass_scene_same(&traversal_scene,f,fence,0);
    }
    uint64_t pixels=(uint64_t)f->parameters.tile[2]*f->parameters.tile[3];if (!pixels || pixels>UINT32_MAX) return 0;
    uint32_t capacity=pixels<p->capacity?(uint32_t)pixels:p->capacity;
    int forward=0,forward_sun=0,forward_local=0;for (uint32_t i=0;i<f->geometry_count;i++) {
        forward|=(f->geometry[i].flags&1)!=0;
        forward_sun|=(f->geometry[i].flags&1)!=0 && ((f->geometry[i].flags>>26)&63u)!=0 && f->sun_samples>0;
        forward_local|=(f->geometry[i].flags&1)!=0 && ((f->geometry[i].flags>>8)&63u)!=0;
    }
    int forward_lighting_needed=forward_sun || forward_local;
    uint32_t layer_capacity=forward?f->layer_capacity:0;
    if (forward && !layer_capacity) return 0;
    if (forward) {
        uint64_t limit=p->c->props.limits.maxStorageBufferRange/rt_material_layer_stride(layer_capacity);
        if (capacity>limit) capacity=(uint32_t)limit;
    }
    uint32_t candidate_words=candidate_word_count(p,f),candidate_batches=traversal_batch_count(p,f);
    uint64_t candidate_header=8+(uint64_t)f->material_count*4;
    if(candidate_header+15>p->c->props.limits.maxStorageBufferRange)return 0;
    uint64_t shadow_scale=forward_lighting_needed?layer_capacity:1;
    uint64_t shadow_stride=sizeof(RtNativeRayResult);
    uint64_t candidate_stride=(uint64_t)candidate_words*4+(candidate_cache_enabled(p)?RT_CANDIDATE_CACHE_BYTES:0);
    if (candidate_stride>shadow_stride) shadow_stride=candidate_stride;
    uint64_t shadow_limit=p->c->props.limits.maxStorageBufferRange/(shadow_scale*shadow_stride);
    if (shadow_limit>(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*64/shadow_scale)
        shadow_limit=(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*64/shadow_scale;
    if (capacity>shadow_limit) capacity=(uint32_t)shadow_limit;
    if (f->vertex_materials && capacity>p->c->props.limits.maxComputeWorkGroupCount[0]/3)
        capacity=p->c->props.limits.maxComputeWorkGroupCount[0]/3;
    int alpha=0;for (uint32_t i=0;i<f->material_count;i++) {
        VkRtMaterial *pipeline;traversal_material(p,f,i,&pipeline);if (pipeline) alpha=1;
    }
    if (forward_lighting_needed && !alpha) return 0;
    uint32_t emitter_count,total_triangles;
    static PassScene emitter_scene;static uint32_t emitters_kept,triangles_kept;
    if (pass_scene_same(&emitter_scene,f,fence,(f->emission_samples?1u:0)|(f->diffuse_samples?2u:0))) {
        emitter_count=emitters_kept;total_triangles=triangles_kept;
    } else {
        memset(&emitter_scene,0,sizeof emitter_scene);
        if (!collect_emitters(p,f,&emitter_count,&total_triangles)) return 0;
        NP(1);
        emitters_kept=emitter_count;triangles_kept=total_triangles;
        pass_scene_same(&emitter_scene,f,fence,(f->emission_samples?1u:0)|(f->diffuse_samples?2u:0));
    }
    uint32_t emission_samples=emitter_count?f->emission_samples:0;
    uint64_t result_stride=sizeof(RtHybridResult)+(alpha?(uint64_t)f->light_count*sizeof(float):0);
    uint64_t result_capacity=p->c->props.limits.maxStorageBufferRange/result_stride;
    if (result_capacity<capacity) capacity=(uint32_t)result_capacity;if (!capacity) return 0;
    const char *readback_option=getenv("XCX_RT_READBACK_BATCHES");
    int readback_batches=readback_option && (!strcmp(readback_option,"1") || !strcmp(readback_option,"2") || !strcmp(readback_option,"3"));
    int readback_secondary=readback_option && !strcmp(readback_option,"3");
    int keep_empty=readback_option && (!strcmp(readback_option,"2") || readback_secondary);
    const char *primary_materials=getenv("XCX_RT_PRIMARY_MATERIALS");
    int inline_materials=(readback_batches && !readback_secondary) || (primary_materials && !strcmp(primary_materials,"1"));
    VkCommandBuffer material_sequence=VK_NULL_HANDLE,vertex_sequence=VK_NULL_HANDLE;
    ColourTables *colour_tables=NULL;VkRtGeneratedMaterialJobs generated={0};
    const char *colour_option=getenv("XCX_RT_COLOUR_TABLES"),*trace_all=getenv("XCX_RT_TRACE_ALL"),*trace_one=getenv("XCX_RT_TRACE_TILE");
    int grouped_colour=!inline_materials && !readback_batches && !(colour_option && !strcmp(colour_option,"0")) &&
        !(trace_all && !strcmp(trace_all,"1")) && !(trace_one && *trace_one);
    if(grouped_colour) {
        // The plan of GPU-generated descriptor pages belongs to one draw and is kept in this call
        // (generated), not in the tables: with it there, one program outside the bank made every
        // lighting pass of a frame build all tables again (walking: 33 to 26 fps).
        static PassScene colour_scene;static ColourTables *colour_kept;
        if(pass_scene_same(&colour_scene,f,fence,0) && colour_kept)colour_tables=colour_kept;
        else {
            memset(&colour_scene,0,sizeof colour_scene);colour_kept=NULL;
            NP(3);
            colour_tables=prepare_colour_tables(p,f,fence);if(!colour_tables)return 0;
            NP(2);
            colour_kept=colour_tables;pass_scene_same(&colour_scene,f,fence,0);
        }
    }
    VkRtNativeFrame fused_frame;
    if(colour_tables && f->vertex_materials && colour_tables->fused_vertices) {
        uint32_t required=0;
        for(uint32_t i=0;i<f->material_count;i++)required+=f->vertex_materials[i]!=NULL;
        fused_frame=*f;
        fused_frame.vertex_materials=required==colour_tables->fused_vertices?NULL:colour_tables->remaining_vertices;
        f=&fused_frame;
        static uint32_t last_required,last_fused;
        if(last_required!=required || last_fused!=colour_tables->fused_vertices) {
            rt_log("rt fused native colour coverage: fused=%u remaining=%u; only remaining rows retain separate vertex commands",
                colour_tables->fused_vertices,required-colour_tables->fused_vertices);
            last_required=required;last_fused=colour_tables->fused_vertices;
        }
        if(required==colour_tables->fused_vertices) {
            static uint32_t previous;
            if(previous!=required){rt_log("rt fused native colour: %u vertex material rows execute inside the bindless colour bank; no per-hit vertex buffers or vertex commands",required);previous=required;}
        }
    }
    int gathered=colour_tables!=NULL;
    if(colour_tables)for(uint32_t i=0;i<f->material_count;i++) {
        const VkRtMaterialSnapshot *m=colour_tables->selected[i];
        if(m && m->pipeline && !vk_rt_material_is_gather(m->pipeline))gathered=0;
    }
    // Native vertex evaluators still consume per-material sorted ranges. Use
    // direct hit publication only when every actual colour evaluator belongs
    // to one ready bank and no separate native vertex work remains.
    const char *direct_colour_option=getenv("XCX_RT_DIRECT_COLOUR_QUEUE");
    uint32_t direct_leader=colour_bank_direct_leader(f,colour_tables);
    int direct_colour=gathered && !colour_tables->coherent_order && !f->vertex_materials && direct_leader!=UINT32_MAX &&
        !(direct_colour_option && !strcmp(direct_colour_option,"0"));
    // Every evaluator takes {hit, row} pairs and writes one output at that
    // hit. Keep grouping by program, but skip the separate per-batch hit
    // prefix, scatter and final material resolve. Separate vertex commands,
    // legacy material pages and diagnostics still need the sorted layout.
    const char *indexed_option=getenv("XCX_RT_INDEXED_COLOUR");
    int indexed_colour=gathered && !f->vertex_materials && !direct_colour &&
        !(indexed_option && !strcmp(indexed_option,"0"));
    uint64_t bytes[NATIVE_BUFFERS]={
        (uint64_t)f->instance_count*sizeof(RtRayInstance),(uint64_t)f->draw_count*sizeof(RtRayDraw),
        (uint64_t)f->geometry_count*sizeof(RtMaterialGeometry),(uint64_t)f->material_count*sizeof(RtMaterialBatch),
        32+(uint64_t)f->light_count*sizeof(RtHybridLight),(uint64_t)capacity*sizeof(RtHybridReceiver),
        (uint64_t)capacity*result_stride,(uint64_t)capacity*sizeof(RtNativeRay),(uint64_t)capacity*sizeof(RtNativeRayResult),
        (uint64_t)capacity*sizeof(RtMaterialHit),(uint64_t)capacity*4*sizeof(RtMaterialInput),(uint64_t)capacity*4*sizeof(RtMaterialOutput),
        // Resolved materials retain only the centre lane; derivatives have
        // already been evaluated by the native shader's quad at this point.
        (uint64_t)capacity*sizeof(RtMaterialOutput),sizeof(RtMaterialTraversalParameters)};
    if (alpha) { bytes[SHADOW_RAYS]=bytes[RAYS];bytes[SHADOW_HITS]=bytes[HITS]; }
    bytes[CANDIDATES]=(uint64_t)capacity*(candidate_words*4ull+(candidate_cache_enabled(p)?RT_CANDIDATE_CACHE_BYTES:0));
    bytes[SHADOW_CANDIDATES]=bytes[CANDIDATES]*shadow_scale;
    bytes[EMITTERS]=(uint64_t)emitter_count*sizeof(RtNativeEmitter);
    bytes[DIRECT]=sizeof(RtNativeDirectData);
    bytes[LAYERS]=forward?(uint64_t)capacity*rt_material_layer_stride(layer_capacity):0;
    bytes[SHADOW_LAYERS]=forward?(uint64_t)capacity*rt_material_layer_stride(layer_capacity|0x80000000u):0;
    if (forward_lighting_needed) {
        bytes[SORTED]*=layer_capacity;
        bytes[SHADOW_RAYS]*=layer_capacity;bytes[SHADOW_HITS]*=layer_capacity;bytes[SHADOW_LAYERS]*=layer_capacity;
    }
    if (f->vertex_materials) {
        bytes[VERTEX_INPUTS]=(uint64_t)capacity*3*sizeof(RtVertexInput);
        bytes[VERTEX_OUTPUTS]=(uint64_t)capacity*3*sizeof(RtVertexOutput);
        bytes[VERTEX_BATCHES]=bytes[BATCHES]*2;
    }
    bytes[COMPACT_RAYS]=(uint64_t)capacity*4*candidate_batches;
    bytes[SHADOW_COMPACT_RAYS]=bytes[COMPACT_RAYS]*shadow_scale;
    bytes[COLOUR_COMMANDS]=(uint64_t)capacity*8;
    if(gathered){bytes[INPUTS]=0;bytes[OUTPUTS]/=4;}
    capacity=bound_tile_working_set(capacity,bytes);
    if(gathered)bytes[INPUTS]=16;
    // Exact, pass-local memoization: capacity changes hit rate only. Every
    // collision/pending entry executes the unchanged native shader inline.
    uint32_t vertex_cache_slots=0;
    const char *vertex_cache_option=getenv("XCX_RT_NATIVE_VERTEX_CACHE_SLOTS");
    if(gathered && colour_tables->fused_vertices && vertex_cache_option) {
        char *end;unsigned long long slots=strtoull(vertex_cache_option,&end,10);
        if(end!=vertex_cache_option && !*end && slots<=UINT32_MAX &&
            slots<=p->c->props.limits.maxStorageBufferRange/RT_VERTEX_CACHE_ENTRY_BYTES)
            vertex_cache_slots=(uint32_t)slots;
    }
    bytes[VERTEX_CACHE]=(uint64_t)vertex_cache_slots*RT_VERTEX_CACHE_ENTRY_BYTES;
    bytes[GATHER_CONTEXT]=sizeof(RtMaterialColourContext);
    bytes[COLOUR_PROGRAMS]=colour_tables?(uint64_t)colour_tables->program_rows*4:0;
    bytes[COMPACT_RAYS]=candidate_list_stride(capacity)*candidate_batches;
    bytes[SHADOW_COMPACT_RAYS]=candidate_list_stride((uint32_t)(capacity*shadow_scale))*candidate_batches;
    bytes[RESOURCE_MAP]=(uint64_t)f->material_count*8;
    bytes[CANDIDATES]+=candidate_header+(candidate_cache_enabled(p)?15:0)+4096;
    if (bytes[SHADOW_CANDIDATES]) bytes[SHADOW_CANDIDATES]+=candidate_header+(candidate_cache_enabled(p)?15:0);
    if (readback_batches) bytes[BATCH_READBACK]=bytes[BATCHES];
    const char *nonempty_option=getenv("XCX_RT_NONEMPTY_DISPATCH");
    int nonempty_dispatch=nonempty_option && !strcmp(nonempty_option,"1");
    bytes[BATCHES]=bytes[BATCHES]*2+16; // true counts, colour commands, compact gather command
    bytes[COLOUR_MAP]=(uint64_t)f->material_count*(colour_tables && colour_tables->coherent_order?16:8);
    bytes[COLOUR_COMMANDS]=(uint64_t)f->material_count*36+(uint64_t)capacity*8;
    if (bytes[GEOMETRY]>p->c->props.limits.maxStorageBufferRange || bytes[BATCHES]>p->c->props.limits.maxStorageBufferRange) return 0;
    if(!reserve_frame_buffers(p,cb,bytes,fence))return 0;
    if(vertex_cache_slots) {
        upload_begin(cb); // prior pass's readers/writers precede cache reuse
        vkCmdFillBuffer(cb,p->buffers[VERTEX_CACHE].buffer,0,bytes[VERTEX_CACHE],0);
    }
    stage_stamp(setup_timer,cb); // step 1: scratch reservation and cache clear
    VkRtHybridNativeBindings native_base=f->native;
    const char *dramatic=getenv("XCX_RT_DRAMATIC");
    if (f->sequence && (pt.ui || (dramatic && !strcmp(dramatic,"1")))) {
        // Two vec4s and one uvec4 per 24x24 patch. A new allocation follows the same fence
        // retirement rules as the persistent scene tables.
        uint64_t x=(f->parameters.tile[2]+23ull)/24,y=(f->parameters.tile[3]+23ull)/24;
        uint64_t size=x*y*48;
        if (x && y && x<=p->c->props.limits.maxComputeWorkGroupCount[0] &&
            y<=p->c->props.limits.maxComputeWorkGroupCount[1] &&
            size<=p->c->props.limits.maxStorageBufferRange && reserve(p,PANEL_LIGHTS,size,fence)) {
            native_base.panel_scene=f->scene;
            native_base.panels=(VkDescriptorBufferInfo){p->buffers[PANEL_LIGHTS].buffer,0,size};
            static int logged;
            if (!logged) { logged=1;rt_log("rt dramatic: emissive grid %ux%u with scene ray queries",(unsigned)x,(unsigned)y); }
        } else {
            static int warned;
            if (!warned) { warned=1;rt_log("rt dramatic: grid unavailable, using standard composition"); }
        }
    }
    const char *compact_option=getenv("XCX_RT_COMPACT_PIXELS");
    const char *gpu_work_option=getenv("XCX_RT_GPU_PIXEL_WORK");
    int gpu_work=!(gpu_work_option && !strcmp(gpu_work_option,"0"));
    int compact=gpu_work || (compact_option && !strcmp(compact_option,"1"));
    const char *tile_option=getenv("XCX_RT_REUSE_TILE_COMMANDS"),*stage_option=getenv("XCX_RT_STAGE_TIMINGS"),
        *split_option=getenv("XCX_RT_SPLIT_SAMPLES");
    int timed_first_tile=stage_option && !strcmp(stage_option,"1");
    int reuse_tiles=tile_option && !strcmp(tile_option,"1") && gathered && !f->vertex_materials && gpu_work && fence && !forward &&
        pixels<UINT32_MAX-1u && !(split_option && !strcmp(split_option,"1"));
    // Replayed tile commands only support full-rate tracing. In Full replacement
    // mode keep the selected checkerboard rate even when the visible materials
    // shrink a tile below half a screen. Otherwise turns can change the rate.
    const char *half_option=getenv("XCX_RT_PATH_HALF"),*history_option=getenv("XCX_RT_PATH_HISTORY");
    int checkerboard=compact && (!pt.ui || pt.v.RATE!=2) && path_kinds(f) && f->sequence && gpu_work &&
        !(half_option && !strcmp(half_option,"0")) && !(history_option && !strcmp(history_option,"0")) &&
        f->parameters.tile[2]<4096 && capacity<(1u<<24) && ((pixels+1)/2+capacity-1)/capacity<128;
    if (checkerboard && ((pt.ui && pt.v.MODE) || (pixels+1)/2<=capacity)) reuse_tiles=0;
    NativeWorkCensus *census=NULL;uint32_t half=0;uint64_t traced_tiles=0;
    const char *async_bounds=getenv("XCX_RT_ASYNC_TILE_BOUNDS");
    // The exact GPU count bounds the tile loop on the per-tile recording path
    // too: one remaining separate vertex material must not make every empty
    // tile of a lighting draw record and execute its whole command sequence.
    // XCX_RT_ASYNC_TILE_BOUNDS_ALL=0 restores the replay-only bound as control.
    const char *bounds_all=getenv("XCX_RT_ASYNC_TILE_BOUNDS_ALL");
    int poll_bounds=(reuse_tiles || (gpu_work && fence && !(bounds_all && !strcmp(bounds_all,"0")))) &&
        f->submit_tile && async_bounds && !strcmp(async_bounds,"1");
    if (compact) {
        // Half-rate path tracing: XCX_RT_PATH_HALF=0 traces every pixel every frame.
        if (checkerboard && !reuse_tiles)
            half=1u|((((f->sequence-1u)*0x0e8b2f51u)&1u)<<1);
        if (half) {
            // Far pixels at a quarter rate (rt_hybrid_compact.comp). xcx.ini rt_path_far or XCX_RT_PATH_FAR: the
            // distance in metres, 0 none; without it the quality preset decides: 2 none, 1 beyond 80 m, 0 beyond 25 m.
            static int far=-1;
            if (far<0) {
                const char *v=cfg_get("XCX_RT_PATH_FAR"),*q=cfg_get("XCX_RT_PATH_QUALITY");int quality=q && *q?atoi(q):1;
                far=v && *v?atoi(v):quality>=2?0:quality==1?80:25;if (far<0 || far>65535) far=0;
                rt_log("rt path: pixels beyond %d m are traced at a quarter rate (0: none)",far);
            }
            if (pt.ui) far=(pt.v.RATE==0 || pt.v.RATE>=3)?pt.v.FAR_START:0;
            // The far checkerboard must hold complete cycles of active paths.
            uint32_t kinds=(emission_samples?3u:2u)-(f->reflection_samples?0u:1u);
            half|=kinds<<2|((((f->sequence-1u)*0x0e8b2f51u)&0xfffu)<<4)|(uint32_t)far<<16;
        }
        if (!compact_pixels(p,&cb,fence,f,&native_base,capacity,&pixels,gpu_work,&census,half,&traced_tiles)) return 0;
        if (!pixels) return 1;
        if (poll_bounds && census && pixels>capacity) {
            cb=f->submit_tile(f->submit_context);if(!cb)return 0;
            census->ticket=vk_sync_part_ticket();
        }
    }
    stage_stamp(setup_timer,cb); // step 2: coverage scan and tile headers
    static uint32_t logged_capacity,logged_materials;static uint64_t logged_bytes;
    uint64_t work_bytes=0;for (unsigned i=0;i<NATIVE_BUFFERS;i++) work_bytes+=bytes[i];
    if (logged_capacity!=capacity || logged_materials!=f->material_count || logged_bytes!=work_bytes) {
        uint32_t traversal_count=0;for (uint32_t i=0;i<f->material_count;i++) traversal_count+=p->traversal_batches[i]!=0;
        rt_log("rt hybrid: scheduler tile=%u pixels, %llu tiles, %u/%u traversal batches, scratch=%.1f MiB, %u transparent layers (compact shadow transmission), metadata=%u geometry/%u draws",
            capacity,(unsigned long long)((pixels+capacity-1)/capacity),traversal_count,f->material_count,
            (double)work_bytes/(1024*1024),layer_capacity,f->geometry_count,f->draw_count);
        rt_log("rt hybrid schedule detail: gathered=%d vertex=%d lights=%u unified=%d candidate_cache=%d direct_colour=%d reuse_tiles=%d checkerboard=%u vertex_cache_slots=%u coherent_colour=%u indexed_colour=%d",
            gathered,f->vertex_materials!=NULL,f->light_count,p->unified_traversal,candidate_cache_enabled(p),direct_colour,reuse_tiles,half&1u,vertex_cache_slots,colour_tables?colour_tables->coherent_order:0,indexed_colour);
        logged_capacity=capacity;logged_materials=f->material_count;logged_bytes=work_bytes;
    }
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(cb,&dep);
    NP(3);
    if (bytes[INSTANCES]) upload_instances(cb,p->buffers+INSTANCES,f,bytes[INSTANCES]);
    upload_geometry(p,cb,fence,f,1);
    upload_draws(cb,p->buffers+DRAWS,f);
    upload(cb,p->buffers+RESOURCE_MAP,p->resource_map,(uint64_t)f->material_count*8);
    upload_candidate_map(p,cb,f,CANDIDATES);
    if (bytes[SHADOW_CANDIDATES]) upload_candidate_map(p,cb,f,SHADOW_CANDIDATES);
    NP(4);
    uint64_t light_header[2]={p->buffers[GEOMETRY].address,f->geometry_count};
    upload_at(cb,p->buffers+LIGHTS,light_header,sizeof light_header,16);
    struct { uint64_t address;uint32_t capacity,reserved; } layer_header={forward?p->buffers[LAYERS].address:0,layer_capacity,0};
    upload(cb,p->buffers+LIGHTS,&layer_header,sizeof layer_header);
    if (f->light_count) upload_at(cb,p->buffers+LIGHTS,f->lights,(uint64_t)f->light_count*sizeof(RtHybridLight),32);
    if (bytes[EMITTERS]) upload(cb,p->buffers+EMITTERS,p->emitters,bytes[EMITTERS]);
    stage_stamp(setup_timer,cb); // step 3: scene metadata uploads
    RtNativeDirectData direct_data={p->buffers[LIGHTS].address+32,p->buffers[RAYS].address,p->buffers[HITS].address,forward?p->buffers[LIGHTS].address:0};
    upload(cb,p->buffers+DIRECT,&direct_data,sizeof direct_data);
    // Without emitters in the scene only two path kinds rotate.
    uint32_t kinds=path_kinds(f);if (kinds==3 && !emission_samples) kinds=2;
    // XCX_RT_PATH_LIGHTS=0 traces every point and spot light for every pixel.
    const char *lights_option=getenv("XCX_RT_PATH_LIGHTS");
    int sampled_lights=kinds && !(lights_option && !strcmp(lights_option,"0"));
    if (pt.ui) pt_rate(half!=0);
    uint64_t history_header=prepare_history(p,cb,f,pixels,fence,kinds|(sampled_lights?256u:0)|(half?512u:0),half>>16);
    if (!history_header) { if (half) return 0;kinds=0,sampled_lights=0; }
    RtRayQueueParameters queue={.rays=p->buffers[RAYS].address,.instances=p->buffers[INSTANCES].address,.draws=p->buffers[DRAWS].address,
        .results=p->buffers[HITS].address,.batches=p->buffers[BATCHES].address,.hits=p->buffers[SORTED].address,
        .instance_count=f->instance_count,.draw_count=f->draw_count,.material_count=f->material_count,.geometry_count=f->geometry_count,.mask=255,
        .materials=p->buffers[OUTPUTS].address,.resolved_materials=p->buffers[FINAL_MATERIALS].address,
        .layers=forward?p->buffers[LAYERS].address:0,.layer_capacity=layer_capacity,
        .candidates=p->buffers[CANDIDATES].address,.candidate_words=candidate_words};
    RtNativeBounceParameters bounce={.receivers=p->buffers[RECEIVERS].address,.rays=p->buffers[RAYS].address,
        .hits=p->buffers[HITS].address,.materials=p->buffers[alpha?FINAL_MATERIALS:OUTPUTS].address,.results=p->buffers[RESULTS].address,
        .lights=p->buffers[LIGHTS].address+32,.light_count=f->light_count,.sky=f->sky};
    queue.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|RT_RAY_QUEUE_GATHER_COMMAND|nonempty_dispatch|RT_RAY_QUEUE_PACKED_DISPATCH|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0)|(gathered?RT_RAY_QUEUE_COMPACT_COLOUR:0);
    memcpy(bounce.world,f->parameters.world,sizeof bounce.world);memcpy(bounce.material,f->parameters.material,sizeof bounce.material);
    // Above four lights a hit samples one of lights 2.. (rt_native_bounce.comp chosenLight) instead of tracing each.
    int sampled_hit_lights=f->light_count>4 && !(getenv("XCX_RT_SAMPLED_HIT_LIGHTS") && !strcmp(getenv("XCX_RT_SAMPLED_HIT_LIGHTS"),"0"));
    bounce.material[3]=(alpha?1:0)|(emission_samples?2:0)|(f->lighting_classes?4:0)|(forward?8:0)|(alpha || gathered?16:0)|
        (sampled_hit_lights?32:0)|(native_base.panel_scene?64:0);
    // Bits 8+ store emission in percent. Integers here are exactly representable in binary32.
    if (pt.ui) bounce.material[3]=(float)((unsigned)bounce.material[3]|(pt.v.DEPTH==2?128u:0u)|
        ((unsigned)(pt.v.EMIT+1)<<8)|(pt.v.PROBE?1u<<18:0u)|(pt.v.MODE?1u<<19:0u)|((unsigned)pt.v.SKY<<20));
    RtNativeEmissionParameters emission={.emitters=p->buffers[EMITTERS].address,.receivers=bounce.receivers,
        .rays=bounce.rays,.hits=bounce.hits,.materials=bounce.materials,.results=bounce.results,
        .emitter_count=emitter_count,.total_triangles=total_triangles,.samples=emission_samples,
        .layers=queue.layers,.geometry=p->buffers[GEOMETRY].address,.layer_capacity=layer_capacity,.geometry_count=f->geometry_count};
    memcpy(emission.world,bounce.world,sizeof emission.world);memcpy(&emission.gamma_bits,bounce.material,4);
    // XCX_RT_MERGE_EMISSION=0 keeps the emitter kind in a traced pass of its own.
    const char *merge_option=getenv("XCX_RT_MERGE_EMISSION");
    int merged_emission=kinds==3 && !(merge_option && !strcmp(merge_option,"0"));
    emission.samples|=kinds<<16|(merged_emission?1u<<31:0)|(half?1u<<18|f->parameters.tile[2]<<19:0);
    emission.reserved[0]=(compact?1u:0u)|(!f->reflection_samples?2u:0u);
    emission.reserved[1]=((alpha || gathered)?1u:0u)|(native_base.panel_scene?2u:0u);
    if (pt.ui) emission.reserved[1]|=(unsigned)(pt.v.SPILL+1)<<2;
    VkDescriptorBufferInfo inputs={p->buffers[INPUTS].buffer,0,bytes[INPUTS]},outputs={p->buffers[OUTPUTS].buffer,0,bytes[OUTPUTS]},
        commands={p->buffers[BATCHES].buffer,0,(uint64_t)f->material_count*sizeof(RtMaterialBatch)};
    RtMaterialColourContext gather_context={
        p->buffers[GEOMETRY].address,p->buffers[SORTED].address,
        f->vertex_materials?p->buffers[VERTEX_OUTPUTS].address:0,capacity,f->geometry_count,gathered?1:4,
        colour_tables?colour_tables->program_rows:0,bytes[COLOUR_PROGRAMS]?p->buffers[COLOUR_PROGRAMS].address:0,
        vertex_cache_slots?p->buffers[VERTEX_CACHE].address:0,vertex_cache_slots,0};
    if(bytes[COLOUR_PROGRAMS])upload(cb,p->buffers+COLOUR_PROGRAMS,colour_tables->programs,bytes[COLOUR_PROGRAMS]);
    upload(cb,p->buffers+GATHER_CONTEXT,&gather_context,sizeof gather_context);
    VkDescriptorBufferInfo gather_input={p->buffers[GATHER_CONTEXT].buffer,0,sizeof gather_context};
    VkDescriptorBufferInfo grouped_commands={p->buffers[COLOUR_COMMANDS].buffer,0,bytes[COLOUR_COMMANDS]-(uint64_t)f->material_count*16};
    VkDescriptorBufferInfo colour_outputs=outputs;
    if (indexed_colour && alpha)
        colour_outputs=(VkDescriptorBufferInfo){p->buffers[FINAL_MATERIALS].buffer,0,bytes[FINAL_MATERIALS]};
    if(grouped_colour) {
        upload(cb,p->buffers+COLOUR_MAP,colour_tables->map,bytes[COLOUR_MAP]);
        if(!reuse_tiles && colour_tables->group_count) {
            if(!vk_rt_material_generated_prepare(p->c,fence,colour_tables->selected,f->material_count,colour_tables->groups,colour_tables->group_count,
                &inputs,&colour_outputs,&commands,&grouped_commands,capacity,&generated))return 0;
            vk_rt_material_generated_gather(generated.plan,&gather_input);
        } else if(!reuse_tiles && !vk_rt_material_gather_sequence_record(p->c,fence,colour_tables->selected,f->material_count,&inputs,&colour_outputs,&commands,&grouped_commands,&gather_input,capacity,&material_sequence))return 0;
    } else if (!inline_materials && !vk_rt_material_packed_sequence_record(p->c,fence,f->materials,f->material_count,&inputs,&outputs,&commands,capacity,&material_sequence)) return 0;
    if (f->vertex_materials) {
        VkDescriptorBufferInfo vi={p->buffers[VERTEX_INPUTS].buffer,0,bytes[VERTEX_INPUTS]},
            vo={p->buffers[VERTEX_OUTPUTS].buffer,0,bytes[VERTEX_OUTPUTS]},vc={p->buffers[VERTEX_BATCHES].buffer,0,bytes[VERTEX_BATCHES]/2};
        if (!vk_rt_material_sequence_record(p->c,fence,f->vertex_materials,f->material_count,&vi,&vo,&vc,capacity*3,&vertex_sequence)) return 0;
    }
    stage_stamp(setup_timer,cb); // step 4: parameters and material sequences
    if(setup_timer)rt_log("rt hybrid setup uploads: submission=%llu sent=%.2f MiB unchanged=%.2f MiB instances=%u draws=%u geometry=%u materials=%u",
        (unsigned long long)fence,(double)(upload_sent_bytes-setup_sent)/1048576.0,(double)(upload_skipped_bytes-setup_skipped)/1048576.0,
        f->instance_count,f->draw_count,f->geometry_count,f->material_count);
    TraversalSequence *tile_sequence=NULL;
    // The tile loop is recorded before the GPU has counted this draw's pixels,
    // and a tile without pixels still costs its barriers and skipped commands.
    // In Full mode never truncate to a previous draw's estimate. On a camera
    // turn even the first frame can need a second tile. poll_tile_bound may
    // still stop the loop as soon as this draw's GPU count is ready.
    // XCX_RT_PREDICT_TILES=0 disables prediction in the legacy path too.
    uint64_t full_pixels=pixels;
    if (half) pixels=(pixels+1)/2; // the most one checkerboard colour can hold
    if (census && gpu_work && !(pt.ui && pt.v.MODE)) {
        const char *predict=getenv("XCX_RT_PREDICT_TILES");
        if (p->accepted_sequence!=f->sequence) {p->accepted_sequence=f->sequence;p->accepted_draw=0;}
        uint32_t draw=p->accepted_draw++;
        if (draw<8 && !(predict && !strcmp(predict,"0"))) {
            uint32_t known=p->accepted[draw];census->accepted=p->accepted+draw;
            uint64_t bound=known?(uint64_t)(known-1)*5/4+16384:pixels;
            if (bound<pixels) {pixels=bound;census->scheduled=(pixels+capacity-1)/capacity;}
        }
    }
    NativeTileTimer *tile_times=tile_timer(p,cb,fence,"hybrid",pixels,capacity);
    uint64_t loop_start=kern_now_ns();
    for (uint64_t first=0;first<pixels;first+=capacity) {
        vk_rt_native_cpu[5]++;
        if (poll_bounds) {poll_tile_bound(census,first,&pixels);if(first>=pixels)break;}
        VkCommandBuffer primary=cb;
        tile_stamp(tile_times,primary);
        if(reuse_tiles) {
            // All ranges come from this draw's completed GPU coverage scan.
            // Order the previous tile's reads before changing its shared header.
            uint32_t start=(uint32_t)first+2u;upload(cb,p->buffers+PIXEL_MAP,&start,4);
            VkMemoryBarrier2 copy_memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
                .srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                .srcAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT,
                .dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                .dstAccessMask=VK_ACCESS_2_TRANSFER_READ_BIT|VK_ACCESS_2_TRANSFER_WRITE_BIT};
            VkDependencyInfo copy_dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&copy_memory};
            vkCmdPipelineBarrier2(cb,&copy_dep);
            VkBufferCopy copy={native_base.work.offset+(first/capacity)*16,0,16};
            vkCmdCopyBuffer(cb,native_base.work.buffer,p->buffers[VISIBILITY_WORK].buffer,1,&copy);
            // The timed first tile owns its query indices. Record one untimed
            // sequence for later tiles, instead of overwriting those results
            // on every replay or reverting to per-tile command recording.
            if(tile_sequence && !(timed_first_tile && first==capacity)) {
                vkCmdExecuteCommands(cb,1,&tile_sequence->commands);
                tile_stamp(tile_times,cb);
                if(f->submit_tile){cb=f->submit_tile(f->submit_context);if(!cb)return 0;}
                continue;
            }
            tile_sequence=begin_tile_sequence(p,fence);if(!tile_sequence)return 0;
            cb=tile_sequence->commands;p->tile_recording=1;
        }
        PFN_vkCmdEndConditionalRenderingEXT predicate_end=reuse_tiles?begin_tile_predicate(p,cb):NULL;
        uint64_t crumb=((first/capacity)&4095)<<16;
        rec_crumb(cb,VK_CRUMB_RT_TILE,crumb|1);
        uint32_t count=!reuse_tiles && pixels-first<capacity?(uint32_t)(pixels-first):capacity;queue.count=count;bounce.count=count;
        VkRtHybridNativeBindings native=native_base;
        if(gpu_work) {
            if(reuse_tiles) {
                native.work=(VkDescriptorBufferInfo){p->buffers[VISIBILITY_WORK].buffer,0,16};
                queue.work=bounce.work=emission.work=p->buffers[VISIBILITY_WORK].address;
            } else {
                native.work.offset+=(first/capacity)*16;
                queue.work=bounce.work=emission.work=p->buffers[PIXEL_MAP].address+native.work.offset;
            }
        }
        native.receivers=(VkDescriptorBufferInfo){p->buffers[RECEIVERS].buffer,0,(uint64_t)count*sizeof(RtHybridReceiver)};
        native.results=(VkDescriptorBufferInfo){p->buffers[RESULTS].buffer,0,(uint64_t)count*sizeof(RtHybridResult)};
        RtNativeRayParameters ray={.native=f->parameters,.rays=p->buffers[RAYS].address};ray.native.tile[0]=reuse_tiles?0:(uint32_t)first;ray.native.tile[1]=count;
        bounce.effect=2;bounce.samples=(f->reflection_samples?1:0)|(f->diffuse_samples?2:0);
        // XCX_RT_STAGE_TIMINGS, first tile: receivers, direct lights, traced
        // passes, accumulation, compose and bloom.
        NativeStageTimer *part_timer=stage_timer(p,cb,fence,"tile parts",first==0);
        if (!record_receivers(p,cb,fence,&native,&ray.native) ||
            !native_bounce_record(p,cb,fence,f,&bounce)) return 0;
        stage_stamp(part_timer,cb);
        rec_crumb(cb,VK_CRUMB_RT_TILE,crumb|2);
        // Recreate native direct point/spot contributions with material-aware
        // ray visibility before replacing the accumulated ambient light.
        RtNativeRayParameters direct=ray;direct.rays=p->buffers[DIRECT].address;
        // A sunless scene keeps the materials' own ambient term (rt_native_direct.comp),
        // which needs the sampled pass also where no point or spot light exists.
        int keep_ambient=sampled_lights && !f->sun_samples && !(pt.ui && pt.v.MODE);
        for (uint32_t light=0;light<f->light_count+(keep_ambient?1u:0u);light++) {
            if (light<f->light_count && f->lights[light].position[3]!=3 && f->lights[light].position[3]!=4) continue;
            direct.sample=light;direct.effect=0;
            // Path mode: one pass in which every pixel takes one of the
            // lights that reach it, instead of one traced pass a light.
            if (sampled_lights) {direct.sample=f->sequence;direct.effect=256u|(f->light_count<<16);}
            if (keep_ambient) direct.effect|=1024u;
            // XCX_RT_LOCAL_SHADOWS=0: point and spot lights pass through everything (diagnostic).
            { static int open=-1;if (open<0) { const char *v=getenv("XCX_RT_LOCAL_SHADOWS");open=v && !strcmp(v,"0"); } if (open) direct.effect|=512u; }
            if (!vk_rt_hybrid_direct_record(p->hybrid,cb,fence,&native,&direct) ||
                !native_queue_record(p,cb,fence,f,&queue)) return 0;
            RtMaterialTraversalParameters traversal={.rays=queue.rays,.instances=queue.instances,.draws=queue.draws,
                .geometry=p->buffers[GEOMETRY].address,.results=queue.results,.materials=queue.resolved_materials,
                .count=count,.instance_count=f->instance_count,.draw_count=f->draw_count,.geometry_count=f->geometry_count,.mask=255,
                .layers=queue.layers,.layer_capacity=queue.layer_capacity,
        .candidates=queue.candidates,.candidate_words=queue.candidate_words,.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0)};
            memcpy(traversal.world,f->parameters.world,sizeof traversal.world);
                    if (!traversal_sequence_record(p,cb,fence,f,&traversal,&inputs,&outputs,0)) return 0;
            direct.effect|=1;if (!vk_rt_hybrid_direct_record(p->hybrid,cb,fence,&native,&direct)) return 0;
            if (sampled_lights) break;
        }
        stage_stamp(part_timer,cb);
        emission.count=count;emission.first_pixel=reuse_tiles?0:(uint32_t)first;
        rec_crumb(cb,VK_CRUMB_RT_TILE,crumb|3);
        // Keep one immutable traced sequence for every sample in the selected
        // tile. A trace of sample zero cannot identify a fault in sample one.
        VkCommandBuffer selected_sequence=material_sequence;
        const char *trace_tile=getenv("XCX_RT_TRACE_TILE");static int traced;
        if (!traced && trace_tile && *trace_tile && strtoull(trace_tile,NULL,10)==first/capacity) {
            traced=1;
            rt_log("rt material trace: submission=%llu tile=%llu all reflection/diffuse/emission samples (one tile only)",
                (unsigned long long)fence,(unsigned long long)(first/capacity));
            if (!vk_rt_material_sequence_traced_record(p->c,fence,f->materials,f->material_count,
                &inputs,&outputs,&commands,capacity,&selected_sequence)) return 0;
        }
        for (unsigned effect=0;effect<3;effect++) {
            uint32_t samples=effect==2?emission_samples:effect?f->diffuse_samples:f->reflection_samples;
            // The first active kind owns the shared ray list. With reflections
            // off it starts at diffuse, so no specular rays are generated.
            if (kinds && effect==1 && f->reflection_samples) continue;
            if (!samples || (merged_emission && effect==2)) continue;
            // Path quality (xcx.ini rt_path_quality, or XCX_RT_PATH_QUALITY): 2 quality, 1 balanced (default), 0 performance.
            // Below 2 every bounce ray reads micromap outline cells by their majority (bit 17, rt_native_rays.comp);
            // at 2 a narrow reflection lobe still has each outline cell decided by the cut-out program.
            static int quality=-1;if (quality<0) { const char *v=cfg_get("XCX_RT_PATH_QUALITY");quality=v && *v?atoi(v):1;if (quality<0 || quality>2) quality=1;rt_log("rt path: quality preset %d (0 performance, 1 balanced, 2 quality)",quality); }
            ray.effect=effect|(kinds<<8)|(half?1u<<16:0)|((pt.ui?!pt.v.CUTOUT:quality<2)?1u<<17:0);bounce.effect=effect;bounce.samples=samples;
            for (uint32_t sample=0;sample<samples;sample++) {
                NativeStageTimer *timer=stage_timer(p,cb,fence,effect==0?"reflection":effect==1?"diffuse":"emission",first==0 && sample==0);
                ray.sample=sample+f->sequence;
                emission.sample=sample+f->sequence;emission.stage=0;
                if (effect==2) { if (!native_emission_record(p,cb,&emission)) return 0; }
                else if (!vk_rt_hybrid_rays_record(p->hybrid,cb,fence,&native,&ray)) return 0;
                if (merged_emission && !native_emission_record(p,cb,&emission)) return 0;
                uint64_t step=crumb|((sample&255u)<<8);
                rec_crumb(cb,VK_CRUMB_RT_TILE,step|(10+effect*8));
                RtRayQueueParameters colour_queue=queue;
                if(indexed_colour)colour_queue.candidate_reserved|=RT_RAY_QUEUE_INDEXED_COLOUR;
                if (merged_emission || effect==2) colour_queue.candidate_reserved|=RT_RAY_QUEUE_EMITTER_DISTANCE;
                if(direct_colour) {
                    colour_queue.candidate_reserved|=RT_RAY_QUEUE_DIRECT_COLOUR;
                    colour_queue.materials=p->buffers[COLOUR_COMMANDS].address;
                    colour_queue.resolved_materials=p->buffers[COLOUR_MAP].address;
                    colour_queue.layer_reserved=capacity;colour_queue.work_reserved=direct_leader;
                }
                if (!native_queue_record(p,cb,fence,f,&colour_queue)) return 0;
                stage_stamp(timer,cb);
                if (readback_batches) {
                    uint32_t active;
                    if (!read_batches(p,&cb,f,count,&active)) return 0;
                }
                rec_crumb(cb,VK_CRUMB_RT_TILE,step|(11+effect*8));
                VkDescriptorBufferInfo gather[]={{p->buffers[GEOMETRY].buffer,0,bytes[GEOMETRY]},
                    {p->buffers[SORTED].buffer,0,(uint64_t)count*sizeof(RtMaterialHit)},
                    {p->buffers[INPUTS].buffer,0,(uint64_t)count*4*sizeof(RtMaterialInput)}};
                if (f->vertex_materials) {
                    RtHitVertexParameters v={.geometry=p->buffers[GEOMETRY].address,.hits=p->buffers[SORTED].address,
                        .inputs=p->buffers[VERTEX_INPUTS].address,.commands=p->buffers[BATCHES].address,
                        .vertex_commands=p->buffers[VERTEX_BATCHES].address,.count=count,.geometry_count=f->geometry_count,.batches=f->material_count,.reserved=1};
                    if (!vk_rt_hybrid_hit_vertices_record(p->hybrid,cb,&v)) return 0;
                    vkCmdExecuteCommands(cb,1,&vertex_sequence);
                }
                VkDeviceSize gather_offset=(VkDeviceSize)f->material_count*2*sizeof(RtMaterialBatch);
                VkDescriptorBufferInfo gather_work={p->buffers[BATCHES].buffer,gather_offset,16};
                if (!gathered && !vk_rt_hybrid_gather_compact_record(p->hybrid,cb,fence,gather,count,
                    f->vertex_materials?p->buffers[VERTEX_OUTPUTS].address:0,&gather_work,
                    p->buffers[BATCHES].address+gather_offset)) return 0;
                rec_crumb(cb,VK_CRUMB_RT_TILE,step|(12+effect*8));
                stage_stamp(timer,cb);
                if(colour_tables && !direct_colour) {
                    RtRayQueueParameters jobs=queue;jobs.stage=9;
                    if(colour_tables->coherent_order)jobs.candidate_reserved|=RT_RAY_QUEUE_COHERENT_COLOUR;
                    if(p->c->has_rt_nv_generated_commands)jobs.candidate_reserved|=RT_RAY_QUEUE_NV_COMMANDS;
                    jobs.materials=p->buffers[COLOUR_COMMANDS].address;jobs.resolved_materials=p->buffers[COLOUR_MAP].address;
                    jobs.layer_reserved=capacity;
                    jobs.layers=generated.metadata;jobs.layer_capacity=generated.groups;
                    if(jobs.layers)jobs.hits=generated.jobs;
                    if(!native_queue_record(p,cb,fence,f,&jobs))return 0;
                }
                if (inline_materials) {
                    // Diagnostic control for driver command-sequence replay.
                    // Preserve every material, sample and GPU-produced range.
                    for (uint32_t batch=0;batch<f->material_count;batch++) {
                        if (readback_batches && !keep_empty && !p->active_batches[batch]) continue;
                        const VkRtMaterialSnapshot *m=f->materials[batch];
                        if (!m || !m->pipeline) continue;
                        if (!vk_rt_material_packed_batch_record(m->pipeline,cb,fence,m->writes,m->count,
                            &inputs,&outputs,&commands,batch,capacity)) return 0;
                    }
                } else if(reuse_tiles) {
                    // Record the exact ready bank and remaining program pages
                    // into this tile. The GPU selects each page's compact range;
                    // shader discovery cannot restore per-tile CPU recording.
                    for(uint32_t batch=0;batch<f->material_count;batch++) {
                        const VkRtMaterialSnapshot *m=colour_tables->selected[batch];
                        if(!m || !m->pipeline)continue;
                        if(!vk_rt_material_packed_batch_record(m->pipeline,cb,fence,m->writes,m->count,
                            &gather_input,&colour_outputs,&grouped_commands,batch,capacity))return 0;
                    }
                } else {
                    if(colour_tables && generated.plan && !selected_sequence) {
                        if(!vk_rt_material_generated_record(generated.plan,cb))return 0;
                    } else vkCmdExecuteCommands(cb,1,&selected_sequence);
                }
                rec_crumb(cb,VK_CRUMB_RT_TILE,step|(13+effect*8));
                stage_stamp(timer,cb);
                if (alpha) {
                    if (!indexed_colour) {
                        queue.stage=4;
                        if (!native_queue_record(p,cb,fence,f,&queue)) return 0;
                        queue.stage=0;
                    }
                    stage_stamp(timer,cb); // resolve done; the cut-out traversal follows
                    RtMaterialTraversalParameters traversal={.rays=queue.rays,.instances=queue.instances,.draws=queue.draws,
                        .geometry=p->buffers[GEOMETRY].address,.results=queue.results,.materials=queue.resolved_materials,
                        .count=count,.instance_count=f->instance_count,.draw_count=f->draw_count,.geometry_count=f->geometry_count,.mask=255,
                        .layers=queue.layers,.layer_capacity=layer_capacity,
                        .candidates=queue.candidates,.candidate_words=queue.candidate_words,.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0)};
                    memcpy(traversal.world,f->parameters.world,sizeof traversal.world);
                    {   // XCX_RT_BOUNCE_CANDIDATES: most cut-out candidates a bounce ray evaluates (rt_material_traversal.comp).
                        static int cap=-1;if (cap<0) { const char *v=getenv("XCX_RT_BOUNCE_CANDIDATES");cap=v?atoi(v):0;if (cap<0 || cap>255) cap=0; }
                        if (path_kinds(f)) traversal.candidate_reserved|=(uint32_t)cap<<16;
                    }
                    // Diagnostic XCX_RT_COUNTERS=1: what this traversal did, from the shader's own counters.
                    static int counting=-1;if (counting<0) { const char *v=getenv("XCX_RT_COUNTERS");counting=v && !strcmp(v,"1"); }
                    static VkBuffer count_buffer;static VmaAllocation count_allocation;static uint64_t count_frames;
                    uint64_t count_offset=(p->buffers[CANDIDATES].bytes-2048)&~63ull;
                    int count_now=counting && queue.candidates==p->buffers[CANDIDATES].address && p->buffers[CANDIDATES].bytes>=8192;
                    if (count_now && !count_buffer) {
                        VkBufferCreateInfo ci={.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,.size=256,.usage=VK_BUFFER_USAGE_TRANSFER_DST_BIT};
                        VmaAllocationCreateInfo ai={.usage=VMA_MEMORY_USAGE_AUTO_PREFER_HOST,.flags=VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT};
                        if (vmaCreateBuffer(p->c->vma,&ci,&ai,&count_buffer,&count_allocation,NULL)!=VK_SUCCESS) { count_buffer=VK_NULL_HANDLE;count_now=0; }
                    }
                    if (count_now && first!=0) { traversal.candidate_reserved|=0x08000000u;traversal.layer_reserved=(uint32_t)(count_offset/4); }
                    if (count_now && first==0) {
                        // Six lighting draws a frame share the counters: they are read (the totals up to the draw
                        // before this one) and cleared once in 60 draws.
                        static uint32_t last_frame_seen;static uint64_t frames_seen,frames_at_clear;
                        if ((uint32_t)f->sequence!=last_frame_seen) { last_frame_seen=(uint32_t)f->sequence;frames_seen++; }
                        if (!(++count_frames%60)) {
                            void *mapped;
                            if (vmaMapMemory(p->c->vma,count_allocation,&mapped)==VK_SUCCESS) {
                                vmaInvalidateAllocation(p->c->vma,count_allocation,0,256);
                                uint32_t c[64];memcpy(c,mapped,256);vmaUnmapMemory(p->c->vma,count_allocation);
                                rt_log("rt cut-out counters (every effect and sample, about %llu frames): rays %u, with a candidate %u, hardware candidates %u, dropped %u, evaluated %u, surface %u, layer %u, rejected %u, loop rounds %u; lists %u of %u rays in %u dispatches; entries %u, of them marked invalid by the first trace %u, empty range %u",
                                    (unsigned long long)(frames_seen-frames_at_clear),c[0],c[1],c[6],c[8],c[2],c[3],c[4],c[5],c[7],c[11],c[12],c[13],c[9],c[10],c[15]);
                                frames_at_clear=frames_seen;
                                char line[512];int at=0;
                                for (unsigned k=0;k<32 && at<480;k++) if (c[16+k]) at+=snprintf(line+at,sizeof line-at," last-%u:%u/%u",k,c[16+k],k<16?c[48+k]:0);
                                rt_log("rt cut-out counters: hardware candidates by instance from the end of %u (returned/evaluated):%s",f->instance_count,line);
                            }
                            VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
                                .srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,
                                .dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,.dstAccessMask=VK_ACCESS_2_TRANSFER_READ_BIT|VK_ACCESS_2_TRANSFER_WRITE_BIT};
                            VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
                            vkCmdPipelineBarrier2(cb,&dependency);
                            VkBufferCopy copy={.srcOffset=count_offset,.size=256};vkCmdCopyBuffer(cb,p->buffers[CANDIDATES].buffer,count_buffer,1,&copy);
                            vkCmdFillBuffer(cb,p->buffers[CANDIDATES].buffer,count_offset,256,0);
                        }
                        traversal.candidate_reserved|=0x08000000u;traversal.layer_reserved=(uint32_t)(count_offset/4);
                    }
                                    if (!traversal_sequence_record(p,cb,fence,f,&traversal,&inputs,&outputs,0)) return 0;
                }
                rec_crumb(cb,VK_CRUMB_RT_TILE,step|(14+effect*8));
                stage_stamp(timer,cb);
                if (effect==2) {
                    emission.stage=1;if (!native_emission_record(p,cb,&emission)) return 0;
                } else {
                    // Step 6 of the effect's timer in parts: 1 emission, 2 forward layers, 3 hit shadows, 4 the bounce's own pass.
                    NativeStageTimer *tail=stage_timer(p,cb,fence,effect==0?"reflection-tail":"diffuse-tail",first==0 && sample==0);
                    if (merged_emission) { emission.stage=1;if (!native_emission_record(p,cb,&emission)) return 0; }
                    stage_stamp(tail,cb);
                    if (forward_lighting_needed && !forward_layer_lighting(p,cb,fence,f,forward_sun,forward_local,&bounce,&queue,&inputs,&outputs)) return 0;
                    stage_stamp(tail,cb);
                    if (alpha && !shadow_visibility(p,cb,fence,f,&bounce,&queue,&inputs,&outputs,first==0 && sample==0)) return 0;
                    stage_stamp(tail,cb);
                    if (!native_bounce_record(p,cb,fence,f,&bounce)) return 0;
                    stage_stamp(tail,cb);
                }
                rec_crumb(cb,VK_CRUMB_RT_TILE,step|(15+effect*8));
                stage_stamp(timer,cb);
                const char *split_samples=getenv("XCX_RT_SPLIT_SAMPLES");
                if (f->submit_tile && split_samples && !strcmp(split_samples,"1")) {
                    cb=f->submit_tile(f->submit_context);if (!cb) return 0;
                }
            }
        }
        rec_crumb(cb,VK_CRUMB_RT_TILE,crumb|36);
        stage_stamp(part_timer,cb);
        if (history_header) {
            RtNativeRayParameters accumulate=ray;accumulate.rays=history_header;accumulate.sample=f->sequence;accumulate.effect=0;
            if (!vk_rt_hybrid_accumulate_record(p->hybrid,cb,fence,&native,&accumulate)) return 0;
            // Spatial filter of the accumulated diffuse terms (XCX_RT_PATH_FILTER=0 turns it off).
            accumulate.effect=path_debug()?4:2;
            if (path_filter() && !vk_rt_hybrid_accumulate_record(p->hybrid,cb,fence,&native,&accumulate)) return 0;
        }
        stage_stamp(part_timer,cb);
        if (!vk_rt_hybrid_native_record(p->hybrid,cb,fence,&native,&ray.native,1)) return 0;
        rec_crumb(cb,VK_CRUMB_RT_TILE,crumb|37);
        if (bloom_on() && native.bloom[0].imageView && !vk_rt_hybrid_bloom_record(p->hybrid,cb,fence,&native,&ray.native)) return 0;
        rec_crumb(cb,VK_CRUMB_RT_TILE,crumb|38);
        stage_stamp(part_timer,cb);
        if(reuse_tiles) {
            if(predicate_end)predicate_end(cb);
            if(vkEndCommandBuffer(cb)!=VK_SUCCESS)return 0;
            p->tile_recording=0;cb=primary;vkCmdExecuteCommands(cb,1,&tile_sequence->commands);
        }
        // A secondary material sequence can contain thousands of dispatches,
        // repeated for every sample. Give the queue completed tiles instead
        // of retaining the whole screen in one indivisible submission part.
        // Cross-part barriers and resource retirement use the original fence.
        // A single non-replayed tile can carry its history resolve in the
        // same submission. Keep the barrier and the final submit below.
        tile_stamp(tile_times,cb);
        if (f->submit_tile && !(half && pixels<=capacity && !reuse_tiles)) {
            cb=f->submit_tile(f->submit_context);
            if (!cb) return 0;
        }
    }
    // Half rate: the pixels not traced this frame. Receivers, the reprojected
    // history, compose and bloom only. A sparse stencil can contain mostly
    // one checkerboard colour. Its traced count cannot bound the other list.
    // With quarter-rate distance sampling either colour can be held.
    uint64_t held_pixels=(half>>16)?full_pixels:(full_pixels+1)/2;
    for (uint64_t first=0;half && first<held_pixels;first+=capacity) {
        uint32_t count=held_pixels-first<capacity?(uint32_t)(held_pixels-first):capacity;
        VkRtHybridNativeBindings native=native_base;
        native.work.offset+=(traced_tiles+first/capacity)*16;
        native.receivers=(VkDescriptorBufferInfo){p->buffers[RECEIVERS].buffer,0,(uint64_t)count*sizeof(RtHybridReceiver)};
        native.results=(VkDescriptorBufferInfo){p->buffers[RESULTS].buffer,0,(uint64_t)count*sizeof(RtHybridResult)};
        RtNativeRayParameters held={.native=f->parameters,.rays=history_header,.sample=f->sequence,.effect=1};
        held.native.tile[0]=(uint32_t)(full_pixels+first);held.native.tile[1]=count;
        // Held pixels always have rotating path history. Accumulation writes
        // every lighting field directly, so only traced tiles need a bounce clear.
        // Receivers, reprojected history, filter, compose and bloom.
        NativeStageTimer *held_timer=stage_timer(p,cb,fence,"held",first==0);
        if (!record_receivers(p,cb,fence,&native,&held.native)) return 0;
        stage_stamp(held_timer,cb);
        if (!vk_rt_hybrid_accumulate_record(p->hybrid,cb,fence,&native,&held)) return 0;
        stage_stamp(held_timer,cb);
        held.effect=path_debug()?4:2;
        if (path_filter() && !vk_rt_hybrid_accumulate_record(p->hybrid,cb,fence,&native,&held)) return 0;
        stage_stamp(held_timer,cb);
        if (!vk_rt_hybrid_native_record(p->hybrid,cb,fence,&native,&held.native,1)) return 0;
        stage_stamp(held_timer,cb);
        if (bloom_on() && native.bloom[0].imageView && !vk_rt_hybrid_bloom_record(p->hybrid,cb,fence,&native,&held.native)) return 0;
        stage_stamp(held_timer,cb);
        if (f->submit_tile && first+capacity>=held_pixels) {
            cb=f->submit_tile(f->submit_context);if (!cb) return 0;
        }
    }
    vk_rt_native_cpu[1]+=kern_now_ns()-loop_start;
    rec_crumb(cb,VK_CRUMB_RT,(fence<<8)|37);return 1;
}

static int native_visibility(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f,
    const VkDescriptorImageInfo images[3],const RtVisibilityParameters *parameters);
int vk_rt_native_visibility(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f,
    const VkDescriptorImageInfo images[3],const RtVisibilityParameters *parameters) {
    uint64_t start=kern_now_ns();int ok=native_visibility(p,cb,fence,f,images,parameters);
    vk_rt_native_cpu[2]+=kern_now_ns()-start;vk_rt_native_cpu[4]++;return ok;
}
static int native_visibility(VkRtNative *p,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *f,
    const VkDescriptorImageInfo images[3],const RtVisibilityParameters *parameters) {
    if (!p || !cb || !f || !images || !parameters || !f->scene || !f->instances || !f->instance_count ||
        !f->draws || !f->draw_count || !f->geometry || !f->geometry_count || !f->materials || !f->material_count ||
        !parameters->width || !parameters->height || !parameters->samples || parameters->effect>1 ||
        parameters->pad>7 || (parameters->effect && parameters->pad)) return 0;
    p->traversal_sequences=NULL;
    if (!pass_scene_same(&traversal_scene,f,fence,0) || !p->tables) {
        memset(&traversal_scene,0,sizeof traversal_scene); // a failure below must not look prepared
        if (!select_traversal_batches(p,f)) return 0;
        log_program_classes(p,f);
        if (!prepare_traversal_tables(p,f,fence)) return 0;
        pass_scene_same(&traversal_scene,f,fence,0);
    }
    uint32_t channels=parameters->pad?parameters->pad:1;
    int paired=!parameters->effect && channels==7;
    uint64_t pixels=(uint64_t)parameters->width*parameters->height;if (pixels>UINT32_MAX) return 0;
    // Visibility has no colour-material input/output arrays. Size tiles by
    // their actual ray/result storage and device limits, not the colour path.
    uint64_t limit=p->c->props.limits.maxStorageBufferRange/sizeof(RtNativeRayResult);
    uint64_t dispatch_limit=(uint64_t)p->c->props.limits.maxComputeWorkGroupCount[0]*64;
    if(limit>dispatch_limit)limit=dispatch_limit;
    uint32_t capacity=pixels<limit?(uint32_t)pixels:(uint32_t)limit;
    int forward=0;for (uint32_t i=0;i<f->geometry_count;i++) forward|=(f->geometry[i].flags&1)!=0;
    // Sun/AO consume only accumulated transmission, never the per-layer
    // colours used by reflection composition. Reuse the native blend product
    // representation already used for secondary shadow rays. The low bits
    // retain the configured layer count and identical overflow behaviour.
    uint32_t layer_capacity=forward?(f->layer_capacity|0x80000000u):0;
    if (forward) {
        if (!f->layer_capacity || f->layer_capacity>=0x80000000u) return 0;
        uint64_t limit=p->c->props.limits.maxStorageBufferRange/rt_material_layer_stride(layer_capacity);
        if (capacity>limit) capacity=(uint32_t)limit;
    }
    uint32_t candidate_words=candidate_word_count(p,f),candidate_batches=traversal_batch_count(p,f);
    uint64_t candidate_header=8+(uint64_t)f->material_count*4;
    if(candidate_header+15>p->c->props.limits.maxStorageBufferRange)return 0;
    uint64_t candidate_limit=(p->c->props.limits.maxStorageBufferRange-candidate_header-15)/
        ((uint64_t)candidate_words*4+(candidate_cache_enabled(p)?RT_CANDIDATE_CACHE_BYTES:0));
    if (capacity>candidate_limit) capacity=(uint32_t)candidate_limit;
    if (!capacity) return 0;
    uint64_t bytes[NATIVE_BUFFERS]={0};
    bytes[CANDIDATES]=(uint64_t)capacity*(candidate_words*4ull+(candidate_cache_enabled(p)?RT_CANDIDATE_CACHE_BYTES:0));
    bytes[INSTANCES]=(uint64_t)f->instance_count*sizeof(RtRayInstance);bytes[DRAWS]=(uint64_t)f->draw_count*sizeof(RtRayDraw);
    bytes[GEOMETRY]=(uint64_t)f->geometry_count*sizeof(RtMaterialGeometry);bytes[BATCHES]=(uint64_t)f->material_count*sizeof(RtMaterialBatch);
    bytes[RAYS]=(uint64_t)capacity*sizeof(RtNativeRay);bytes[HITS]=(uint64_t)capacity*sizeof(RtNativeRayResult);
    // Native alpha still executes fully in shared memory; only its accepted
    // hit and transparent transmission are consumed by the visibility pass.
    bytes[TRAVERSAL]=sizeof(RtMaterialTraversalParameters);bytes[VISIBILITY]=sizeof(RtVisibilityParameters);
    bytes[ACCUMULATION]=(uint64_t)capacity*3*sizeof(float);
    bytes[PAIRED_VISIBILITY]=paired?(uint64_t)capacity*48:0;
    bytes[LAYERS]=forward?(uint64_t)capacity*rt_material_layer_stride(layer_capacity):0;
    bytes[COMPACT_RAYS]=(uint64_t)capacity*4*candidate_batches;
    capacity=bound_tile_working_set(capacity,bytes);
    bytes[SORTED]=bytes[INPUTS]=bytes[OUTPUTS]=16; // valid unused descriptor/address placeholders
    bytes[RESOURCE_MAP]=(uint64_t)f->material_count*8;
    bytes[CANDIDATES]+=candidate_header+(candidate_cache_enabled(p)?15:0)+4096;
    if (bytes[SHADOW_CANDIDATES]) bytes[SHADOW_CANDIDATES]+=candidate_header+(candidate_cache_enabled(p)?15:0);
    // Candidate lists are GPU-produced and consumed in the same command stream.
    // Four bytes per tile ray plus an indirect header, without CPU readback.
    bytes[COMPACT_RAYS]=candidate_list_stride(capacity)*candidate_batches;
    if(!reserve_frame_buffers(p,cb,bytes,fence))return 0;
    NativeStageTimer *upload_timer=stage_timer(p,cb,fence,"visibility uploads",1);
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(cb,&dep);
    upload_instances(cb,p->buffers+INSTANCES,f,bytes[INSTANCES]);upload_draws(cb,p->buffers+DRAWS,f);
    upload(cb,p->buffers+RESOURCE_MAP,p->resource_map,(uint64_t)f->material_count*8);
    upload_candidate_map(p,cb,f,CANDIDATES);
    if (bytes[SHADOW_CANDIDATES]) upload_candidate_map(p,cb,f,SHADOW_CANDIDATES);
    upload_geometry(p,cb,fence,f,0);
    stage_stamp(upload_timer,cb);
    RtRayQueueParameters queue={.rays=p->buffers[RAYS].address,.instances=p->buffers[INSTANCES].address,.draws=p->buffers[DRAWS].address,
        .results=p->buffers[HITS].address,.batches=p->buffers[BATCHES].address,.hits=p->buffers[SORTED].address,
        .instance_count=f->instance_count,.draw_count=f->draw_count,.material_count=f->material_count,.geometry_count=f->geometry_count,.mask=255,
        .layers=forward?p->buffers[LAYERS].address:0,.layer_capacity=layer_capacity,
        .candidates=p->buffers[CANDIDATES].address,.candidate_words=candidate_words};
    RtVisibilityParameters visibility=*parameters;
    visibility.instances=queue.instances;visibility.draws=queue.draws;
    visibility.instance_count=f->instance_count;visibility.draw_count=f->draw_count;
    const char *classification=getenv("XCX_RT_FUSED_DRAW_CLASSIFICATION");
    if(classification && !strcmp(classification,"0"))visibility.instances=visibility.draws=0;
    visibility.rays=queue.rays;visibility.hits=queue.results;visibility.accum=p->buffers[ACCUMULATION].address;
    visibility.pixel_map=0;visibility.paired=paired?p->buffers[PAIRED_VISIBILITY].address:0;
    const char *fused_option=getenv("XCX_RT_FUSED_VISIBILITY");
    int fused=f->hardware_opacity && !(fused_option && !strcmp(fused_option,"0"));
    // Group the eight disk directions of each unresolved pixel in one
    // native traversal stream per caster. Capacity remains bounded in rays,
    // while the fused queue, CPU census and tile offsets count whole pixels.
    const char *batch_option=getenv("XCX_RT_SUN_BATCH");
    uint32_t lanes=fused && paired && visibility.depth_decode[3]<0 && visibility.samples==8 &&
        capacity>=8 && !(batch_option && !strcmp(batch_option,"0"))?8u:1u;
    capacity/=lanes;
    NativeWorkCensus *visibility_census=NULL;
    const char *async_bounds=getenv("XCX_RT_ASYNC_TILE_BOUNDS");
    // Batched fallback already has exact indirect counts for every tile.
    // Keep the scan and its consumers together without a host count roundtrip.
    int poll_bounds=fused && lanes==1 && f->submit_tile && async_bounds && !strcmp(async_bounds,"1");
    if(fused) {
        NativeStageTimer *opaque_timer=stage_timer(p,cb,fence,visibility.effect?"opaque AO":"opaque sun",1);
        rec_crumb(cb,VK_CRUMB_RT,(fence<<8)|40);
        uint64_t tiles=(pixels+capacity-1)/capacity;
        if(!reserve(p,PIXEL_MAP,8+pixels*4,fence) || !reserve(p,VISIBILITY_WORK,tiles*16,fence))return 0;
        visibility.pixel_map=p->buffers[PIXEL_MAP].address;
        visibility.work=p->buffers[VISIBILITY_WORK].address;visibility.tile_capacity=capacity;visibility.channels=channels|(lanes>1?0x100u:0u);
        uint32_t header[2]={1,0};upload(cb,p->buffers+PIXEL_MAP,header,sizeof header);
        for(uint64_t tile=0;tile<tiles;tile++) {
            uint32_t job[4]={0,1,1,0};upload_at(cb,p->buffers+VISIBILITY_WORK,job,sizeof job,tile*16);
        }
        RtVisibilityParameters scan=visibility;scan.stage=3;
        for(uint64_t first=0;first<pixels;) {
            scan.first=(uint32_t)first;scan.count=(uint32_t)((pixels-first)<dispatch_limit?(pixels-first):dispatch_limit);
            VkDescriptorBufferInfo params;
            if(!parameter_record(p,cb,fence,VISIBILITY,&scan,sizeof scan,&params) ||
                !vk_rt_hybrid_visibility_work_record(p->hybrid,cb,fence,images,&params,scan.effect,scan.count,f->scene,NULL))return 0;
            first+=scan.count;
        }
        stage_stamp(opaque_timer,cb);
        if (lanes==1 || getenv("XCX_RT_TILE_CENSUS"))
            visibility_census=work_census(p,cb,fence,pixels,capacity);
        if(poll_bounds && visibility_census && pixels>capacity) {
            cb=f->submit_tile(f->submit_context);if(!cb)return 0;
            visibility_census->ticket=vk_sync_part_ticket();
        }
    }
    const char *compact_option=getenv("XCX_RT_COMPACT_VISIBILITY");
    if (!fused && compact_option && !strcmp(compact_option,"1")) {
        if (!compact_visibility_pixels(p,&cb,fence,f,images,&visibility,&pixels)) return 0;
        if (!pixels) return 1;
    }
    queue.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|RT_RAY_QUEUE_VISIBILITY|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0);
    if(fused)queue.candidate_reserved|=RT_RAY_QUEUE_GPU_WORK;
    visibility.layers=queue.layers;visibility.layer_capacity=layer_capacity;visibility.geometry=p->buffers[GEOMETRY].address;visibility.geometry_count=f->geometry_count;
    RtMaterialTraversalParameters traversal={.rays=queue.rays,.instances=queue.instances,.draws=queue.draws,.geometry=p->buffers[GEOMETRY].address,
        .results=queue.results,.materials=0,.instance_count=f->instance_count,
        .draw_count=f->draw_count,.geometry_count=f->geometry_count,.mask=255,.layers=queue.layers,.layer_capacity=layer_capacity,
                        .candidates=queue.candidates,.candidate_words=queue.candidate_words,.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0)};
    memcpy(traversal.world,f->parameters.world,sizeof traversal.world);
    VkDescriptorBufferInfo inputs={p->buffers[INPUTS].buffer,0,bytes[INPUTS]},outputs={p->buffers[OUTPUTS].buffer,0,bytes[OUTPUTS]},
        vparams={p->buffers[VISIBILITY].buffer,0,sizeof visibility};
    traversal.candidate_reserved=RT_RAY_QUEUE_SPARSE_CANDIDATES|RT_RAY_QUEUE_VISIBILITY|(f->hardware_opacity?RT_RAY_QUEUE_HARDWARE_OPACITY:0);
    if (paired) channels=6; // combined visibility comes from both per-sample RGB products
    NativeTileTimer *tile_times=tile_timer(p,cb,fence,visibility.effect?"AO fallback":"sun fallback",pixels,capacity);
    for (uint64_t first=0;first<pixels;first+=capacity) {
        if(poll_bounds){poll_tile_bound(visibility_census,first,&pixels);if(first>=pixels)break;}
        tile_stamp(tile_times,cb);
        uint32_t count=pixels-first<capacity?(uint32_t)(pixels-first):capacity;
        count*=lanes;
        visibility.first=(uint32_t)first;visibility.count=queue.count=traversal.count=count;
        VkDescriptorBufferInfo indirect,*work=NULL;
        if(fused) {
            uint64_t offset=(first/capacity)*16;
            visibility.work=queue.resolved_materials=p->buffers[VISIBILITY_WORK].address+offset;
            indirect=(VkDescriptorBufferInfo){p->buffers[VISIBILITY_WORK].buffer,offset,16};work=&indirect;
        }
        for (uint32_t sample=0;sample<visibility.samples;sample+=lanes) {
        for (uint32_t channel=0;channel<3;channel++) {
            if (!(channels&(1u<<channel))) continue;
            uint64_t visibility_crumb=(((first/capacity)&4095)<<16)|((uint64_t)(sample&255)<<8);
            rec_crumb(cb,VK_CRUMB_RT_TILE,visibility_crumb|(48+channel*4));
            visibility.pad=channel;queue.caster_filter=traversal.caster_filter=channel;
            visibility.accum=p->buffers[ACCUMULATION].address+(uint64_t)channel*capacity*sizeof(float);
            NativeStageTimer *timer=stage_timer(p,cb,fence,visibility.effect?"AO":"sun",first==0 && sample==0 && channel==(paired?1u:0u));
            visibility.sample=sample;visibility.stage=0;
            // Static and dynamic channels have identical origin, direction
            // and derivative footprint. Reuse the ray records for channel 2.
            if (!paired || channel!=2) {
                if (!parameter_record(p,cb,fence,VISIBILITY,&visibility,sizeof visibility,&vparams) ||
                    !vk_rt_hybrid_visibility_work_record(p->hybrid,cb,fence,images,&vparams,visibility.effect,count,VK_NULL_HANDLE,work)) return 0;
            }
            if (!native_queue_record(p,cb,fence,f,&queue)) return 0;
            rec_crumb(cb,VK_CRUMB_RT_TILE,visibility_crumb|(49+channel*4));
            stage_stamp(timer,cb);
            if (!traversal_sequence_record(p,cb,fence,f,&traversal,&inputs,&outputs,0)) return 0;
            stage_stamp(timer,cb); // step 2: cut-out traversal; step 3: the frame's micromap bakes
            record_bakes(p,cb,fence,f,&traversal,&inputs,&outputs);
            rec_crumb(cb,VK_CRUMB_RT_TILE,visibility_crumb|(50+channel*4));
            visibility.stage=1;
            stage_stamp(timer,cb);
            if (!parameter_record(p,cb,fence,VISIBILITY,&visibility,sizeof visibility,&vparams)) return 0;
            if (!vk_rt_hybrid_visibility_work_record(p->hybrid,cb,fence,images,&vparams,visibility.effect,count,VK_NULL_HANDLE,work)) return 0;
            rec_crumb(cb,VK_CRUMB_RT_TILE,visibility_crumb|(51+channel*4));
            stage_stamp(timer,cb);
        }
    }
        // Visibility has the same potentially large material command streams
        // as colour lighting. Submit completed tiles so queue backpressure
        // accounts for this work before a later pass requests a count readback.
        // Batched tiles split the same storage among eight directions.
        // Keep their commands in this part, including empty indirect tails.
        tile_stamp(tile_times,cb);
        if (f->submit_tile && lanes==1u) {
            cb=f->submit_tile(f->submit_context);
            if (!cb) return 0;
        }
    }
    if (lanes>1 && f->submit_tile && !f->submit_tile(f->submit_context)) return 0;
    return 1;
}
