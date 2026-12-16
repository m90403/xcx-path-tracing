#pragma once
#include "vk.h"
#include "rt_hybrid_scene.h"
#include "rt_material_gather.h"
#include "rt_ray_queue.h"
#include "rt_native_bounce.h"
#include "rt_visibility.h"
#include "rt_native_emission.h"
#include "rt_vertex_fetch.h"
typedef struct VkRtHybrid VkRtHybrid;

// Create/prewarm outside draw replay. Destroy only after all uses have completed.
VkRtHybrid *vk_rt_hybrid_create(VkCtx *context,uint32_t texture_capacity);
void vk_rt_hybrid_destroy(VkRtHybrid *pipeline);
// Live descriptor pools, descriptor requests and immutable-set cache hits.
void vk_rt_hybrid_descriptor_stats(VkRtHybrid *pipeline,uint64_t stats[3]);
typedef struct {
    VkAccelerationStructureKHR scene;
    // vertices, indices, meshes, materials, lights, emitters, receivers, results.
    // Ranges are exact array byte lengths; an empty array binds a dummy range
    // smaller than its element stride. Results cover every receiver.
    VkDescriptorBufferInfo buffers[8];
    const VkDescriptorImageInfo *textures;
    uint32_t texture_count,receiver_count;
} VkRtHybridBindings;
// Called after ending the raster pass and draining its command recorder.
// Descriptors are immutable per submission and retired at completion_fence.
// Caller retains buffers/images/AS/pipeline to that fence. No GPU waits or
// shader compilation occur here. Subsequent composition is ordered by a barrier.
// Fence zero is for an independently submitted offline command buffer: its sets
// stay alive until destroy, which the caller must place after GPU completion.
int vk_rt_hybrid_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
                        const VkRtHybridBindings *bindings,const RtHybridSettings *settings);
typedef struct {
    // depth, normal, albedo, specular, ambient, environment, sun mask, AO,
    // current HDR colour, storage output (may be the same image, per-pixel).
    VkDescriptorImageInfo images[10];
    VkDescriptorImageInfo bloom[2]; // sampled native auxiliary, storage output
    VkDescriptorImageInfo flags; // native material lighting flags
    VkDescriptorBufferInfo coverage; // optional native stencil/scissor snapshot
    float bloom_weights[3]; // original final-lighting luminance coefficients
    VkDescriptorBufferInfo receivers,results;
    VkDescriptorBufferInfo pixel_map; // optional exact covered-pixel list
    VkAccelerationStructureKHR panel_scene;
    VkDescriptorBufferInfo panels; // one light per projected patch, rebuilt before the first receiver tile
    VkDescriptorBufferInfo work; // optional GPU {ceil(live/64),1,1,live} command
} VkRtHybridNativeBindings;
// Record receiver decoding (compose=0), then transport, then replacement of
// the corresponding native lighting terms (compose=1). Tiling bounds SSBO
// ranges to the device limit without lowering the native rendering resolution.
int vk_rt_hybrid_native_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkRtHybridNativeBindings *bindings,const RtHybridNativeParameters *parameters,int compose);
int vk_rt_hybrid_guides_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkRtHybridNativeBindings *bindings,const RtHybridNativeParameters *parameters,
    const VkDescriptorImageInfo views[3],const VkImage images[3],int state);
int vk_rt_hybrid_bloom_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkRtHybridNativeBindings *bindings,const RtHybridNativeParameters *parameters);
int vk_rt_hybrid_emission_record(VkRtHybrid *pipeline,VkCommandBuffer cb,const RtNativeEmissionParameters *parameters);
int vk_rt_hybrid_vertex_fetch_record(VkRtHybrid *pipeline,VkCommandBuffer cb,const RtVertexFetchParameters *parameters);
int vk_rt_hybrid_vertex_segments_record(VkRtHybrid *pipeline,VkCommandBuffer cb,const RtVertexFetchParameters *parameters);
int vk_rt_hybrid_hit_vertices_record(VkRtHybrid *pipeline,VkCommandBuffer cb,const RtHitVertexParameters *parameters);
int vk_rt_hybrid_gather_vertices_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkDescriptorBufferInfo buffers[3],uint32_t hits,uint64_t vertex_outputs);
// work is a GPU-written {ceil(valid_hits/16),1,1,valid_hits} command.
// Its count must not exceed hits; the sorted prefix contains every consumer.
int vk_rt_hybrid_gather_compact_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkDescriptorBufferInfo buffers[3],uint32_t hits,uint64_t vertex_outputs,
    const VkDescriptorBufferInfo *work,uint64_t work_address);
// Original post-deformation varyings -> native fragment inputs, four derivative
// lanes per hit. Geometry, hits and inputs have the exact public ABI above.
int vk_rt_hybrid_gather_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkDescriptorBufferInfo buffers[3],uint32_t hits);
// Queue construction uses GPU counts/prefixes and indirect material commands.
// Caller owns BDA arrays sized from the exact counts through completion_fence.
int vk_rt_hybrid_queue_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    VkAccelerationStructureKHR scene,const RtRayQueueParameters *parameters);
int vk_rt_hybrid_rays_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkRtHybridNativeBindings *bindings,const RtNativeRayParameters *parameters);
int vk_rt_hybrid_direct_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkRtHybridNativeBindings *bindings,const RtNativeRayParameters *parameters);
int vk_rt_hybrid_accumulate_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkRtHybridNativeBindings *bindings,const RtNativeRayParameters *parameters);
int vk_rt_hybrid_bounce_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    VkAccelerationStructureKHR scene,const VkDescriptorImageInfo *environment,const RtNativeBounceParameters *parameters);
// Native sun/AO ray generation and final visibility composition. Images are
// packed depth, normal and the native output mask; parameters live to the fence.
int vk_rt_hybrid_visibility_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkDescriptorImageInfo images[3],const VkDescriptorBufferInfo *parameters,uint32_t effect,uint32_t count);

// GPU-produced exception work preserves exact native transparency without a
// CPU count readback. A non-null scene selects the fused opaque scan; work
// selects indirect legacy fallback and is mutually exclusive with scene.
int vk_rt_hybrid_visibility_work_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkDescriptorImageInfo images[3],const VkDescriptorBufferInfo *parameters,uint32_t effect,uint32_t count,
    VkAccelerationStructureKHR scene,const VkDescriptorBufferInfo *work);
int vk_rt_hybrid_queue_work_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    VkAccelerationStructureKHR scene,const RtRayQueueParameters *parameters,const VkDescriptorBufferInfo *work);

int vk_rt_hybrid_sky_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkDescriptorImageInfo images[2],const RtSkyCaptureParameters *parameters);
int vk_rt_hybrid_bounce_work_record(VkRtHybrid *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    VkAccelerationStructureKHR scene,const VkDescriptorImageInfo *environment,const RtNativeBounceParameters *parameters,
    const VkDescriptorBufferInfo *work);
int vk_rt_hybrid_emission_work_record(VkRtHybrid *pipeline,VkCommandBuffer cb,const RtNativeEmissionParameters *parameters,
    const VkDescriptorBufferInfo *work);
