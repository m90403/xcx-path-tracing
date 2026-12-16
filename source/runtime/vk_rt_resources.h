#pragma once
#include "vk.h"
typedef struct VkRtResources VkRtResources;
VkRtResources *vk_rt_resources_create(VkCtx *context);
// Persistent per-mesh descriptors should not each reserve a frame-sized arena.
VkRtResources *vk_rt_resources_create_compact(VkCtx *context);
// Exact draw-time copies, retained until the ray material consumer completes.
// CPU bytes may come only from an immutable native submission snapshot. NULL
// records a GPU copy and requires a command buffer outside a render pass.
int vk_rt_resources_buffer(VkRtResources *resources,VkCommandBuffer cb,const VkDescriptorBufferInfo *source,
    const void *cpu_bytes,uint64_t write_generation,VkDescriptorBufferInfo *snapshot);
// Last immutable SDR support uniform, owned by the same arena as its draws.
int vk_rt_resources_support(VkRtResources *r,const float key[3],VkDescriptorBufferInfo *out);
void vk_rt_resources_remember_support(VkRtResources *r,const float key[3],const VkDescriptorBufferInfo *value);
// Append small immutable CPU metadata to this resource owner's arena.
int vk_rt_resources_data(VkRtResources *resources,const void *data,uint64_t bytes,VkDescriptorBufferInfo *snapshot);
// Reserve submission-owned storage for GPU writes; contents are undefined.
int vk_rt_resources_reserve(VkRtResources *resources,uint64_t bytes,VkDescriptorBufferInfo *snapshot);
// A writable copy never participates in immutable-copy deduplication. Repeated
// requests produce independent destinations even for the same source range.
int vk_rt_resources_private_buffer(VkRtResources *resources,VkCommandBuffer cb,
    const VkDescriptorBufferInfo *source,VkDescriptorBufferInfo *destination);
// Source images must be in GENERAL and their native writes completed before
// this copy. All mips/layers and the original view swizzle are preserved.
int vk_rt_resources_image(VkRtResources *resources,VkCommandBuffer cb,const VkTexImage *source,
    const VkImageViewCreateInfo *view,VkSampler sampler,VkDescriptorImageInfo *snapshot);
// Share only this immutable image, with a separately owned identical view.
// Does not retain the source frame's buffer arena or unrelated textures.
int vk_rt_resources_retain_image(VkRtResources *resources,const VkRtResources *source,
    const VkDescriptorImageInfo *image,VkDescriptorImageInfo *snapshot);
void vk_rt_resources_retire(VkRtResources *resources,uint64_t completion_fence);
void vk_rt_resources_destroy(void *resources); // only after GPU completion
void vk_rt_resources_image_gone(VkImage image); // releases the cache's ownership, not in-flight copies
void vk_rt_resources_shutdown(void); // after all frames retire and GPU completion
// Actual allocated bytes: buffers, device-local buffers, images,
// device-local images, idle buffer cache (already included in buffers).
void vk_rt_resources_memory(uint64_t bytes[5]);
// Copies asked for while the calling thread defers are recorded by the next flush, in order.
void vk_rt_resources_defer(int on);
int vk_rt_resources_deferred(void);
void vk_rt_resources_flush(VkCommandBuffer cb);
