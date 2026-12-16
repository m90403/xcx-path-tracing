#include "vk_rt_resources.h"
#include "vk_rt_reserve.h"
#include "platform/platform.h"
#include <stdlib.h>
#include <string.h>
typedef struct Chunk {
    struct Chunk *next;VkBuffer buffer;VmaAllocation allocation;uint8_t *mapped;uint64_t size,used,allocated;int device_local;
} Chunk;
typedef struct { VkBuffer buffer;uint64_t offset,range,generation; } BufferKey;
typedef struct { VkImage image;VkFormat format;VkImageViewType type;VkComponentMapping components;VkImageSubresourceRange range; } ViewKey;
// A copy's views live as long as the copy: every frame's resource set asked for the same few views of the same
// copies and created and destroyed each of them every frame.
typedef struct CachedView { struct CachedView *next;ViewKey key;VkImageView view; } CachedView;
typedef struct ImageCopy {
    struct ImageCopy *next,*previous;VkCtx *context;VkImage source,image;VmaAllocation allocation;
    uint64_t version,allocated;uint32_t refs;int device_local;CachedView *views;
} ImageCopy;
typedef struct { VkDescriptorBufferInfo descriptor; } BufferCopy;
// Allocations share the resource set's fence lifetime. Blocks keep the map's
// descriptor pointers stable even when the set grows during a busy frame.
typedef struct CopyBlock {
    struct CopyBlock *previous;
    uint32_t used,capacity;
    BufferCopy items[];
} CopyBlock;
typedef struct ImageRef { struct ImageRef *next;ImageCopy *image; } ImageRef;
typedef struct ViewRef { struct ViewRef *next;VkImageView view;ImageCopy *image;VkImageViewCreateInfo create; } ViewRef;
struct VkRtResources {
    VkCtx *context;Chunk *chunks;nvn_hmap buffers,images,views,by_view;ImageRef *image_refs;ViewRef *view_refs;
    uint64_t minimum_chunk;CopyBlock *copies;
    float support_key[3];
    VkDescriptorBufferInfo support;
};
static PlatMutex cache_lock=PLAT_MUTEX_INIT;
static nvn_hmap image_cache;
static ImageCopy *cached_images;
static Chunk *free_chunks;
static uint64_t free_chunk_bytes,buffer_bytes,buffer_device_bytes,image_bytes,image_device_bytes;
static void chunk_destroy(VkCtx *c,Chunk *chunk) {
    __atomic_sub_fetch(&buffer_bytes,chunk->allocated,__ATOMIC_RELAXED);
    if (chunk->device_local) __atomic_sub_fetch(&buffer_device_bytes,chunk->allocated,__ATOMIC_RELAXED);
    vmaDestroyBuffer(c->vma,chunk->buffer,chunk->allocation);free(chunk);
}
void vk_rt_resources_memory(uint64_t bytes[5]) {
    bytes[0]=__atomic_load_n(&buffer_bytes,__ATOMIC_RELAXED);
    bytes[1]=__atomic_load_n(&buffer_device_bytes,__ATOMIC_RELAXED);
    bytes[2]=__atomic_load_n(&image_bytes,__ATOMIC_RELAXED);
    bytes[3]=__atomic_load_n(&image_device_bytes,__ATOMIC_RELAXED);
    plat_mutex_lock(&cache_lock);bytes[4]=free_chunk_bytes;plat_mutex_unlock(&cache_lock);
}
static void image_release(ImageCopy *image) {
    if (__atomic_sub_fetch(&image->refs,1,__ATOMIC_ACQ_REL)) return;
    __atomic_sub_fetch(&image_bytes,image->allocated,__ATOMIC_RELAXED);
    if (image->device_local) __atomic_sub_fetch(&image_device_bytes,image->allocated,__ATOMIC_RELAXED);
    while (image->views) { CachedView *v=image->views;image->views=v->next;vkDestroyImageView(image->context->device,v->view,NULL);free(v); }
    vmaDestroyImage(image->context->vma,image->image,image->allocation);free(image);
}
static PlatMutex view_lock=PLAT_MUTEX_INIT;
// The caller holds a reference to the copy.
static VkImageView copy_view(ImageCopy *copy,const ViewKey *key,const VkImageViewCreateInfo *create) {
    plat_mutex_lock(&view_lock);
    CachedView *v=copy->views;while (v && memcmp(&v->key,key,sizeof *key)) v=v->next;
    VkImageView view=v?v->view:VK_NULL_HANDLE;
    if (!v) {
        VkImageViewCreateInfo ci=*create;ci.pNext=NULL;ci.image=copy->image;
        if (vkCreateImageView(copy->context->device,&ci,NULL,&view)!=VK_SUCCESS) view=VK_NULL_HANDLE;
        else if (!(v=malloc(sizeof *v))) { vkDestroyImageView(copy->context->device,view,NULL);view=VK_NULL_HANDLE; }
        else { *v=(CachedView){copy->views,*key,view};copy->views=v; }
    }
    plat_mutex_unlock(&view_lock);return view;
}
static void map_free(nvn_hmap *map) { free(map->keys);free(map->vals);memset(map,0,sizeof *map); }
VkRtResources *vk_rt_resources_create(VkCtx *context) {
    if (!context) return NULL;VkRtResources *r=calloc(1,sizeof *r);if (!r) return NULL;r->context=context;
    r->minimum_chunk=4*1024*1024;
    nvn_hm_init(&r->buffers,sizeof(BufferKey));nvn_hm_init(&r->images,sizeof(VkImage));nvn_hm_init(&r->views,sizeof(ViewKey));nvn_hm_init(&r->by_view,sizeof(VkImageView));return r;
}
VkRtResources *vk_rt_resources_create_compact(VkCtx *context) {
    VkRtResources *r=vk_rt_resources_create(context);if (r) r->minimum_chunk=16384;return r;
}
static Chunk *chunk_get(VkCtx *c,uint64_t bytes,uint64_t minimum) {
    if (bytes<minimum) bytes=minimum;
    plat_mutex_lock(&cache_lock);Chunk **slot=&free_chunks,*chunk=NULL;
    while (*slot) { if ((*slot)->size==bytes) { chunk=*slot;*slot=chunk->next;free_chunk_bytes-=chunk->allocated;break; }slot=&(*slot)->next; }
    plat_mutex_unlock(&cache_lock);
    if (chunk) { chunk->next=NULL;chunk->used=0;return chunk; }
    chunk=calloc(1,sizeof *chunk);if (!chunk) return NULL;chunk->size=bytes;
    VkBufferCreateInfo bi={.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,.size=chunk->size,
        .usage=VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT|VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT|
            VK_BUFFER_USAGE_TRANSFER_SRC_BIT|VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT};
    VmaAllocationCreateInfo ai={.usage=VMA_MEMORY_USAGE_AUTO,.flags=VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT|VMA_ALLOCATION_CREATE_MAPPED_BIT};
    VmaAllocationInfo info;
    if (vmaCreateBuffer(c->vma,&bi,&ai,&chunk->buffer,&chunk->allocation,&info)!=VK_SUCCESS) { free(chunk);return NULL; }
    chunk->allocated=info.size;chunk->device_local=(c->mem_props.memoryTypes[info.memoryType].propertyFlags&VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)!=0;
    __atomic_add_fetch(&buffer_bytes,chunk->allocated,__ATOMIC_RELAXED);
    if (chunk->device_local) __atomic_add_fetch(&buffer_device_bytes,chunk->allocated,__ATOMIC_RELAXED);
    chunk->mapped=info.pMappedData;return chunk;
}
static void transfer_barrier(VkCommandBuffer cb,int after) {
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT|VK_ACCESS_2_MEMORY_READ_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT};
    if (after) { memory.srcStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT;memory.srcAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT; }
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};vkCmdPipelineBarrier2(cb,&dep);
}
// Copies asked for inside a render pass. Recording each at once meant ending the pass and beginning it again
// for every captured draw: over a thousand restarts of the seven-target G-buffer pass a frame (measured: the
// pass took 18 ms of GPU time against 2 ms without capture). While the drawing thread defers, the copies are
// listed here in order and recorded together at the next end of a pass (vk_exec.c, barrier_to), before
// anything that reads them. Their sources are this frame's buffers and textures, which the draws themselves
// read no earlier.
typedef struct {
    int image;VkBuffer source,target;VkBufferCopy region;
    VkImage image_source,image_target;VkImageAspectFlags aspect;uint32_t levels,layers,width,height,depth;
} PendingCopy;
static PendingCopy *pending;static uint32_t pending_count,pending_capacity;
static _Thread_local int deferring,defers_here; // the list belongs to the one thread that defers (the drawing thread)
void vk_rt_resources_defer(int on) { deferring=on;defers_here=1; }
int vk_rt_resources_deferred(void) { return pending_count!=0; }
static int defer_copy(const PendingCopy *copy) {
    if (pending_count==pending_capacity) {
        uint32_t capacity=pending_capacity?pending_capacity*2:1024;
        void *grown=realloc(pending,(size_t)capacity*sizeof *pending);if (!grown) return 0;
        pending=grown;pending_capacity=capacity;
    }
    pending[pending_count++]=*copy;return 1;
}
static void transfer_barrier(VkCommandBuffer cb,int after);
static void record_image_copy(VkCommandBuffer cb,const PendingCopy *c) {
    VkImageMemoryBarrier2 barrier={.sType=VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_TOP_OF_PIPE_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,.dstAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT,
        .oldLayout=VK_IMAGE_LAYOUT_UNDEFINED,.newLayout=VK_IMAGE_LAYOUT_GENERAL,.image=c->image_target,
        .srcQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,.dstQueueFamilyIndex=VK_QUEUE_FAMILY_IGNORED,
        .subresourceRange={c->aspect,0,c->levels,0,c->layers}};
    VkDependencyInfo dep={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.imageMemoryBarrierCount=1,.pImageMemoryBarriers=&barrier};
    vkCmdPipelineBarrier2(cb,&dep);
    for (uint32_t level=0;level<c->levels;level++) for (uint32_t aspect=1;aspect<=VK_IMAGE_ASPECT_STENCIL_BIT;aspect<<=1) {
        if (!(c->aspect&aspect)) continue;
        VkImageCopy region={.srcSubresource={aspect,level,0,c->layers},.dstSubresource={aspect,level,0,c->layers},
            .extent={c->width>>level,c->height>>level,c->depth>>level}};
        if (!region.extent.width) region.extent.width=1;if (!region.extent.height) region.extent.height=1;if (!region.extent.depth) region.extent.depth=1;
        vkCmdCopyImage(cb,c->image_source,VK_IMAGE_LAYOUT_GENERAL,c->image_target,VK_IMAGE_LAYOUT_GENERAL,1,&region);
    }
}
void vk_rt_resources_flush(VkCommandBuffer cb) {
    if (!pending_count || !cb) return;
    transfer_barrier(cb,0);
    VkBuffer written[64];uint32_t written_count=0;
    for (uint32_t i=0;i<pending_count;i++) {
        const PendingCopy *c=pending+i;
        if (c->image) record_image_copy(cb,c);
        else {
            // A later copy may read what an earlier one wrote (a mesh keeps its own copy of a snapshot): the
            // writes so far are made visible first. Targets are a few arenas, so the list stays short.
            uint32_t j=0;while (j<written_count && written[j]!=c->source) j++;
            if (j<written_count || written_count==64) { transfer_barrier(cb,1);transfer_barrier(cb,0);written_count=0; }
            j=0;while (j<written_count && written[j]!=c->target) j++;
            if (j==written_count) written[written_count++]=c->target;
            // Neighbours in the list between the same two buffers go in one command.
            VkBufferCopy regions[64];uint32_t n=0;
            while (n<64 && i+n<pending_count && !c[n].image && c[n].source==c->source && c[n].target==c->target) { regions[n]=c[n].region;n++; }
            vkCmdCopyBuffer(cb,c->source,c->target,n,regions);i+=n-1;
        }
    }
    transfer_barrier(cb,1);pending_count=0;
}
int vk_rt_resources_buffer(VkRtResources *r,VkCommandBuffer cb,const VkDescriptorBufferInfo *source,
    const void *cpu,uint64_t generation,VkDescriptorBufferInfo *snapshot) {
    if (!r || !source || !snapshot || !source->buffer || !source->range || source->range>SIZE_MAX ||
        source->range>r->context->props.limits.maxStorageBufferRange || (!cpu && (!cb || source->offset%4 || source->range%4))) return 0;
    BufferKey key={source->buffer,source->offset,source->range,generation};
    BufferCopy *copy=nvn_hm_get(&r->buffers,&key);if (copy) { *snapshot=copy->descriptor;return 1; }
    uint64_t align=r->context->props.limits.minUniformBufferOffsetAlignment;
    if (align<r->context->props.limits.minStorageBufferOffsetAlignment) align=r->context->props.limits.minStorageBufferOffsetAlignment;
    if (align<4) align=4;if (source->range>UINT64_MAX-align) return 0;
    uint64_t bytes=(source->range+align-1)&~(align-1);Chunk *chunk=r->chunks;
    if (!chunk || bytes>chunk->size-chunk->used) {
        chunk=chunk_get(r->context,bytes,r->minimum_chunk);if (!chunk) return 0;chunk->next=r->chunks;r->chunks=chunk;
    }
    if (!r->copies || r->copies->used==r->copies->capacity) {
        uint32_t slots=r->minimum_chunk==16384?8:512;
        CopyBlock *block=malloc(sizeof *block+slots*sizeof *copy);
        if (!block) return 0;
        block->previous=r->copies;block->capacity=slots;block->used=0;r->copies=block;
    }
    copy=r->copies->items+r->copies->used++;
    copy->descriptor=(VkDescriptorBufferInfo){chunk->buffer,chunk->used,source->range};chunk->used+=bytes;
    if (cpu) {
        memcpy(chunk->mapped+copy->descriptor.offset,cpu,(size_t)source->range);
        vmaFlushAllocation(r->context->vma,chunk->allocation,copy->descriptor.offset,source->range);
    } else {
        VkBufferCopy region={source->offset,copy->descriptor.offset,source->range};
        PendingCopy later={.source=source->buffer,.target=chunk->buffer,.region=region};
        if (!deferring || !defer_copy(&later)) {
            vk_rt_resources_flush(cb);
            transfer_barrier(cb,0);vkCmdCopyBuffer(cb,source->buffer,chunk->buffer,1,&region);transfer_barrier(cb,1);
        }
    }
    // Visible-frame sets retain thousands of uniforms. Compact per-mesh
    // sets continue to start small. This is a capacity hint, never a limit.
    if (!r->buffers.cap && r->minimum_chunk>16384 && !vk_rt_map_reserve(&r->buffers,4096)) return 0;
    nvn_hm_put(&r->buffers,&key,copy);*snapshot=copy->descriptor;return 1;
}
int vk_rt_resources_reserve(VkRtResources *r,uint64_t bytes,VkDescriptorBufferInfo *out) {
    if (!r || !out || !bytes || bytes>SIZE_MAX || bytes>r->context->props.limits.maxStorageBufferRange) return 0;
    uint64_t alignment=r->context->props.limits.minUniformBufferOffsetAlignment;
    if (alignment<r->context->props.limits.minStorageBufferOffsetAlignment) alignment=r->context->props.limits.minStorageBufferOffsetAlignment;
    if (alignment<16) alignment=16;if (bytes>UINT64_MAX-alignment) return 0;
    uint64_t allocation=(bytes+alignment-1)&~(alignment-1);Chunk *chunk=r->chunks;
    if (!chunk || allocation>chunk->size-chunk->used) {
        chunk=chunk_get(r->context,allocation,r->minimum_chunk);if (!chunk) return 0;chunk->next=r->chunks;r->chunks=chunk;
    }
    *out=(VkDescriptorBufferInfo){chunk->buffer,chunk->used,bytes};chunk->used+=allocation;
    return 1;
}
int vk_rt_resources_support(VkRtResources *r,const float key[3],VkDescriptorBufferInfo *out) {
    if (!r || !r->support.buffer || memcmp(key,r->support_key,sizeof r->support_key)) return 0;
    *out=r->support;
    return 1;
}
void vk_rt_resources_remember_support(VkRtResources *r,const float key[3],const VkDescriptorBufferInfo *value) {
    memcpy(r->support_key,key,sizeof r->support_key);
    r->support=*value;
}
int vk_rt_resources_data(VkRtResources *r,const void *data,uint64_t bytes,VkDescriptorBufferInfo *out) {
    if (!data || !vk_rt_resources_reserve(r,bytes,out)) return 0;
    Chunk *chunk=r->chunks;
    memcpy(chunk->mapped+out->offset,data,(size_t)bytes);
    vmaFlushAllocation(r->context->vma,chunk->allocation,out->offset,bytes);return 1;
}
int vk_rt_resources_private_buffer(VkRtResources *r,VkCommandBuffer cb,const VkDescriptorBufferInfo *source,VkDescriptorBufferInfo *out) {
    if (!cb || !source || !source->buffer || !source->range || source->offset%4 || source->range%4 ||
        !vk_rt_resources_reserve(r,source->range,out)) return 0;
    VkBufferCopy region={source->offset,out->offset,source->range};
    PendingCopy later={.source=source->buffer,.target=out->buffer,.region=region};
    if (deferring && defer_copy(&later)) return 1;
    vk_rt_resources_flush(cb);
    transfer_barrier(cb,0);vkCmdCopyBuffer(cb,source->buffer,out->buffer,1,&region);transfer_barrier(cb,1);return 1;
}
static ImageCopy *copy_image(VkRtResources *r,VkCommandBuffer cb,const VkTexImage *source) {
    if (!cb || !(source->usage&VK_IMAGE_USAGE_TRANSFER_SRC_BIT) || !source->content_version) return NULL;
    plat_mutex_lock(&cache_lock);
    if (!image_cache.klen) nvn_hm_init(&image_cache,sizeof(VkImage));
    ImageCopy *old=nvn_hm_get(&image_cache,&source->image);
    if (old && old->version==source->content_version) {
        __atomic_add_fetch(&old->refs,1,__ATOMIC_RELAXED);plat_mutex_unlock(&cache_lock);return old;
    }
    plat_mutex_unlock(&cache_lock);
    ImageCopy *copy=calloc(1,sizeof *copy);if (!copy) return NULL;
    copy->context=r->context;copy->source=source->image;copy->version=source->content_version;copy->refs=1;
    VkImageCreateInfo ci={.sType=VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO,.flags=source->create_flags,.imageType=source->type,
        .format=source->format,.extent={source->width,source->height,source->depth},.mipLevels=source->levels,
        .arrayLayers=source->layers,.samples=(VkSampleCountFlagBits)source->samples,.tiling=VK_IMAGE_TILING_OPTIMAL,
        .usage=VK_IMAGE_USAGE_TRANSFER_DST_BIT|VK_IMAGE_USAGE_TRANSFER_SRC_BIT|VK_IMAGE_USAGE_SAMPLED_BIT|
            (source->usage&VK_IMAGE_USAGE_STORAGE_BIT)};
    VmaAllocationCreateInfo ai={.usage=VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
    VmaAllocationInfo allocation;
    if (vmaCreateImage(r->context->vma,&ci,&ai,&copy->image,&copy->allocation,&allocation)!=VK_SUCCESS) { free(copy);return NULL; }
    copy->allocated=allocation.size;copy->device_local=(r->context->mem_props.memoryTypes[allocation.memoryType].propertyFlags&VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT)!=0;
    __atomic_add_fetch(&image_bytes,copy->allocated,__ATOMIC_RELAXED);
    if (copy->device_local) __atomic_add_fetch(&image_device_bytes,copy->allocated,__ATOMIC_RELAXED);
    PendingCopy later={.image=1,.image_source=source->image,.image_target=copy->image,.aspect=source->aspect,
        .levels=source->levels,.layers=source->layers,.width=source->width,.height=source->height,.depth=source->depth};
    if (!deferring || !defer_copy(&later)) {
        vk_rt_resources_flush(cb);
        transfer_barrier(cb,0);record_image_copy(cb,&later);transfer_barrier(cb,1);
    }
    plat_mutex_lock(&cache_lock);
    old=nvn_hm_put(&image_cache,&source->image,copy);
    if (old) {
        if (old->previous) old->previous->next=old->next;else cached_images=old->next;
        if (old->next) old->next->previous=old->previous;
    }
    copy->next=cached_images;if (cached_images) cached_images->previous=copy;cached_images=copy;
    __atomic_add_fetch(&copy->refs,1,__ATOMIC_RELAXED);plat_mutex_unlock(&cache_lock);
    if (old) image_release(old);return copy;
}
int vk_rt_resources_image(VkRtResources *r,VkCommandBuffer cb,const VkTexImage *source,const VkImageViewCreateInfo *view,
    VkSampler sampler,VkDescriptorImageInfo *snapshot) {
    if (!r || !source || !view || !snapshot || view->image!=source->image) return 0;
    // A material frame may see multiple versions of an image. Each copy has its
    // own Vulkan handle; the frame's image table owns exactly one reference.
    ImageCopy *copy=copy_image(r,cb,source);if (!copy) return 0;
    if (!nvn_hm_get(&r->images,&copy->image)) {
        ImageRef *ref=malloc(sizeof *ref);if (!ref) { image_release(copy);return 0; }
        *ref=(ImageRef){r->image_refs,copy};r->image_refs=ref;nvn_hm_put(&r->images,&copy->image,copy);
    } else image_release(copy);
    ViewKey key={0};key.image=copy->image;key.format=view->format;key.type=view->viewType;key.components=view->components;key.range=view->subresourceRange;
    VkImageView target=(VkImageView)nvn_hm_get(&r->views,&key);
    if (!target) {
        VkImageViewCreateInfo ci=*view;ci.pNext=NULL;ci.image=copy->image;
        target=copy_view(copy,&key,&ci);if (!target) return 0;
        ViewRef *ref=malloc(sizeof *ref);if (!ref) return 0;
        *ref=(ViewRef){r->view_refs,target,copy,ci};r->view_refs=ref;nvn_hm_put(&r->views,&key,(void*)target);nvn_hm_put(&r->by_view,&target,ref);
    }
    *snapshot=(VkDescriptorImageInfo){sampler,target,VK_IMAGE_LAYOUT_GENERAL};return 1;
}
int vk_rt_resources_retain_image(VkRtResources *r,const VkRtResources *source,
    const VkDescriptorImageInfo *image,VkDescriptorImageInfo *snapshot) {
    if (!r || !source || !image || !snapshot || r->context!=source->context) return 0;
    // A view belongs to its copy, so every set that holds the copy has the same one: this set may know it already.
    if (nvn_hm_get(&r->by_view,&image->imageView)) { *snapshot=*image;return 1; }
    const ViewRef *old=nvn_hm_get(&source->by_view,&image->imageView);
    if (!old) return 0;
    ImageCopy *copy=old->image;const VkImageViewCreateInfo *ci=&old->create;
    if (!nvn_hm_get(&r->images,&copy->image)) {
        ImageRef *ref=malloc(sizeof *ref);if (!ref) return 0;
        __atomic_add_fetch(&copy->refs,1,__ATOMIC_RELAXED);
        *ref=(ImageRef){r->image_refs,copy};r->image_refs=ref;nvn_hm_put(&r->images,&copy->image,copy);
    }
    ViewKey key={0};key.image=copy->image;key.format=ci->format;key.type=ci->viewType;
    key.components=ci->components;key.range=ci->subresourceRange;
    VkImageView view=(VkImageView)nvn_hm_get(&r->views,&key);
    if (!view) {
        view=copy_view(copy,&key,ci);if (!view) return 0;
        ViewRef *ref=malloc(sizeof *ref);if (!ref) return 0;
        *ref=(ViewRef){r->view_refs,view,copy,*ci};r->view_refs=ref;nvn_hm_put(&r->views,&key,(void*)view);nvn_hm_put(&r->by_view,&view,ref);
    }
    *snapshot=*image;snapshot->imageView=view;return 1;
}
void vk_rt_resources_destroy(void *arg) {
    VkRtResources *r=arg;if (!r) return;
    // Destroyed on the drawing thread before its listed copies were recorded: they must not reach a reused arena.
    if (defers_here && pending_count) for (Chunk *chunk=r->chunks;chunk;chunk=chunk->next) {
        uint32_t kept=0;
        for (uint32_t i=0;i<pending_count;i++) if (pending[i].image || (pending[i].target!=chunk->buffer && pending[i].source!=chunk->buffer)) pending[kept++]=pending[i];
        pending_count=kept;
    }
    while (r->view_refs) { ViewRef *ref=r->view_refs;r->view_refs=ref->next;free(ref); } // the views belong to their copies
    while (r->image_refs) { ImageRef *ref=r->image_refs;r->image_refs=ref->next;image_release(ref->image);free(ref); }
    Chunk *discard=NULL;plat_mutex_lock(&cache_lock);
    while (r->chunks) {
        Chunk *chunk=r->chunks;r->chunks=chunk->next;
        // Only fence-completed, unreferenced arenas enter this cache. Its size
        // is independent of live geometry/textures and every quality setting.
        if (chunk->allocated<=64ull*1024*1024-free_chunk_bytes) {
            free_chunk_bytes+=chunk->allocated;chunk->next=free_chunks;free_chunks=chunk;
        } else { chunk->next=discard;discard=chunk; }
    }
    plat_mutex_unlock(&cache_lock);
    while (discard) { Chunk *chunk=discard;discard=chunk->next;chunk_destroy(r->context,chunk); }
    while (r->copies) { CopyBlock *block=r->copies;r->copies=block->previous;free(block); }
    map_free(&r->buffers);map_free(&r->images);map_free(&r->views);map_free(&r->by_view);free(r);
}
void vk_rt_resources_retire(VkRtResources *r,uint64_t fence) {
    if (!r) return;if (fence) vk_completion_add(fence,vk_rt_resources_destroy,r);else vk_rt_resources_destroy(r);
}
void vk_rt_resources_image_gone(VkImage image) {
    plat_mutex_lock(&cache_lock);ImageCopy *copy=nvn_hm_del(&image_cache,&image);
    if (copy) {
        if (copy->previous) copy->previous->next=copy->next;else cached_images=copy->next;
        if (copy->next) copy->next->previous=copy->previous;
    }
    plat_mutex_unlock(&cache_lock);if (copy) image_release(copy);
}
void vk_rt_resources_shutdown(void) {
    plat_mutex_lock(&cache_lock);
    while (cached_images) { ImageCopy *copy=cached_images;cached_images=copy->next;image_release(copy); }
    map_free(&image_cache);
    while (free_chunks) {
        Chunk *chunk=free_chunks;free_chunks=chunk->next;chunk_destroy(vk_ctx(),chunk);
    }
    free_chunk_bytes=0;
    plat_mutex_unlock(&cache_lock);
}
