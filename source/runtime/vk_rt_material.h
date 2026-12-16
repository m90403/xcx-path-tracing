#pragma once
#include "rt_vertex_fetch.h"
#include "vk.h"
#include "rt_material_shader.h"
#include "rt_vertex_shader.h"
#include "rt_native_buffer.h"
typedef struct VkRtMaterial VkRtMaterial;
typedef struct VkRtGeneratedMaterialPlan VkRtGeneratedMaterialPlan;
typedef struct { VkDeviceAddress metadata,jobs;uint32_t groups;VkRtGeneratedMaterialPlan *plan; } VkRtGeneratedMaterialJobs;
int vk_rt_material_table_compatible(const VkRtMaterial *a,const VkRtMaterial *b);
VkRtMaterial *vk_rt_material_table_pipeline(const VkRtMaterial *pipeline);
typedef struct { uint32_t set;VkDescriptorSetLayoutBinding layout; } VkRtMaterialBinding;
typedef struct { uint32_t set;VkWriteDescriptorSet write; } VkRtMaterialWrite;
typedef struct {
    VkRtMaterial *pipeline;VkRtMaterialWrite *writes;VkDescSlot *descriptors;uint32_t count;
    RtNativeBufferRef *native_buffers; // parallel to descriptors; zero for non-native resources
    uint8_t *private_buffers; // owned bytes: retain identity for pose updates, never refresh from native bytes
    uint64_t *native_addresses; // draw-time alias identity only; never dereferenced
    uint8_t *writable_buffers; // private preparation destinations, never immutable-copy aliases
    struct VkRtPrepared *prepared; // submission-owned alias table; only the vertex snapshot owns it
    struct VkRtMaterialTableResources *table_resources; // owned only by a resource-table snapshot, never its borrowed views
    void *block; // when set, the six arrays above are parts of this one allocation (vk_rt_material_snapshot_arrays)
} VkRtMaterialSnapshot;
// Zeroed writes and per-descriptor arrays of a draw's snapshot in one allocation: a frame makes thousands.
int vk_rt_material_snapshot_arrays(VkRtMaterialSnapshot *snapshot,size_t writes,size_t descriptors);
int vk_rt_material_generated_prepare(VkCtx *context,uint64_t fence,
    const VkRtMaterialSnapshot *const *materials,uint32_t count,const uint32_t *groups,uint32_t group_count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,const VkDescriptorBufferInfo *table_commands,
    uint32_t capacity,VkRtGeneratedMaterialJobs *jobs);
// The caller's primary, one-time-submit buffer; recording follows the normal
// recorder packets so bindings, compute producers and DGC cannot be reordered.
int vk_rt_material_generated_record(VkRtGeneratedMaterialPlan *plan,VkCommandBuffer primary);
void vk_rt_material_snapshot_free(VkRtMaterialSnapshot *snapshot);
// Group exact immutable descriptors, preserving independent geometry/varyings.
// Outputs have count slots; missing pipelines receive UINT32_MAX. No GPU work.
int vk_rt_material_group(const VkRtMaterialSnapshot *const *draws,uint32_t count,
    const VkRtMaterialSnapshot **batches,uint32_t *indices,uint32_t *batch_count);
struct VkExec;
struct VkRtResources;
int vk_exec_material_snapshot(struct VkExec *execution,const GfxShader *fragment,VkRtMaterial *pipeline,
    struct VkRtResources *resources,VkRtMaterialSnapshot *snapshot);
int vk_exec_preparation_snapshot(struct VkExec *execution,const GfxShader *vertex,VkRtMaterial *pipeline,
    struct VkRtResources *resources,VkRtMaterialSnapshot *snapshot);
void vk_exec_material_copy_group(int on); // copies until off share equal source ranges (vk_exec_draw.c)
// Copy a material into independently owned resources. With refresh_native,
// update logical native buffers from this submission, not the producer's next
// frame. Missing/destroyed generations fail explicitly rather than freeze data.
int vk_exec_material_copy(struct VkExec *execution,const VkRtMaterialSnapshot *source,
    const struct VkRtResources *source_resources,struct VkRtResources *resources,
    int refresh_native,VkRtMaterialSnapshot *snapshot);
// Fills the attributes of a caller-owned fetch description from the exact
// raster VkFormat and bound GPU buffers. Draw/index fields remain caller-owned.
// No native CPU pointer substitutes for the buffer resolved by the renderer.
int vk_exec_vertex_inputs_snapshot(struct VkExec *execution,struct VkRtResources *resources,RtVertexFetch *fetch);
// Immediate fetch only: consume before another native command can write or
// release these ranges. Uses the same mirrored GPU storage as rasterization;
// retain the compact fetched attributes, never these borrowed addresses.
int vk_exec_vertex_inputs_borrow(struct VkExec *execution,RtVertexFetch *fetch);
int vk_exec_vertex_indices_borrow(uint64_t address,uint64_t bytes,RtVertexFetch *fetch);
// Records native GPU ranges, not physical Vulkan device addresses. These must
// be resolved again against the live owner generation before GPU consumption.
int vk_exec_vertex_sources(const struct VkExec *execution,RtVertexFetch *fetch);
// Raster preparation resolves shaders in a local pipeline state. Its selected
// shader must be supplied explicitly; execution->pipe.vs may be absent/stale.
int vk_exec_vertex_sources_shader(const struct VkExec *execution,const GfxShader *vertex,RtVertexFetch *fetch);
int vk_exec_vertex_sources_resolve(const RtVertexFetch *source,RtVertexFetch *fetch);
// Compile on a worker before use. Native set/binding numbers are preserved;
// the caller supplies original reflection, not the combined raster remapping.
VkRtMaterial *vk_rt_material_create(VkCtx *context,const uint32_t *fragment,uint64_t words,
    const VkRtMaterialBinding *bindings,uint32_t count,uint32_t *reason);
// Same immutable descriptors and fence retirement, with one original vertex
// invocation per thread (64 threads/group). Record with RtVertexInput / RtVertexOutput buffers.
VkRtMaterial *vk_rt_vertex_create(VkCtx *context,const uint32_t *vertex,uint64_t words,
    const VkRtMaterialBinding *bindings,uint32_t count,uint32_t *reason);
// Only for isolated preparation. Writable descriptors must refer to private
// allocations, never a native pool or an immutable material snapshot.
VkRtMaterial *vk_rt_preparation_create(VkCtx *context,const uint32_t *vertex,uint64_t words,
    const VkRtMaterialBinding *bindings,uint32_t count,uint32_t *reason);
const RtVertexInterface *vk_rt_vertex_interface(const VkRtMaterial *pipeline);
const RtMaterialInterface *vk_rt_material_interface(const VkRtMaterial *pipeline);
// Worker-only, before publishing the compiled pipeline to the render thread.
void vk_rt_material_set_intrinsic_forward(VkRtMaterial *pipeline,int proven);
void vk_rt_material_set_shadow_input(VkRtMaterial *pipeline,uint32_t one_based_location);
void vk_rt_material_set_local_interface(VkRtMaterial *pipeline,uint32_t input,uint32_t output);
void vk_rt_material_set_view_input(VkRtMaterial *pipeline,uint32_t input);
int vk_rt_material_prepare_traversal(VkRtMaterial *pipeline,const uint32_t *fragment,uint64_t words,uint32_t *reason);
VkRtMaterial *vk_rt_material_traversal(const VkRtMaterial *pipeline);
// Worker-owned immutable bank of exact native traversal functions. Requests
// never compile on the render thread; unavailable banks retain exact old work.
VkRtMaterial *vk_rt_material_bank_create(VkCtx *context,VkRtMaterial *const *programs,uint32_t count,uint32_t *reason);
int vk_rt_material_bank_compatible(const VkRtMaterial *pipeline);
// Borrowed linker/snapshot alias; never dispatch or destroy independently.
VkRtMaterial *vk_rt_material_colour_pair_view(VkRtMaterial *paired);
int vk_rt_material_bank_kind(const VkRtMaterial *pipeline);
// Borrow an existing view without creating one when saving the shader cache.
VkRtMaterial *vk_rt_material_existing_colour_view(const VkRtMaterial *pipeline);
uint32_t vk_rt_material_bank_index(const VkRtMaterial *bank,const VkRtMaterial *program);
int vk_rt_material_bank_snapshot(VkRtMaterial *bank,const VkRtMaterialSnapshot *const *rows,uint32_t count,uint32_t first_row,VkRtMaterialSnapshot *out);
VkRtMaterial *vk_rt_material_bank_request(VkRtMaterial *const *programs,uint32_t count,int *state);
// Borrow a ready bank covering the largest subset of these sorted programs
// while the requested complete bank compiles. Uncovered rows stay separate.
VkRtMaterial *vk_rt_material_bank_available(VkRtMaterial *const *programs,uint32_t count);
// Immutable descriptors per submission. Caller retains sampled images, uniform
// snapshots and queue buffers until completion_fence; no compilation or waits.
int vk_rt_material_record(VkRtMaterial *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkRtMaterialWrite *writes,uint32_t count,const VkDescriptorBufferInfo *input,
    const VkDescriptorBufferInfo *output,uint32_t hits);
// GPU-generated batches use a shared hit array. Each command is RtMaterialBatch;
// counts and offsets must come from the bounded queue builder. No CPU readback.
int vk_rt_material_batch_record(VkRtMaterial *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkRtMaterialWrite *writes,uint32_t count,const VkDescriptorBufferInfo *input,
    const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,uint32_t batch,uint32_t capacity);
// Colour-only packed commands immediately follow the true batch table at
// commands.offset + commands.range. The descriptor still exposes true counts
// and prefixes; indirect dispatch consumes ceil(hit count / 8) groups.
int vk_rt_material_packed_batch_record(VkRtMaterial *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkRtMaterialWrite *writes,uint32_t count,const VkDescriptorBufferInfo *input,
    const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,uint32_t batch,uint32_t capacity);
int vk_rt_material_packed_sequence_record(VkCtx *context,uint64_t completion_fence,
    const VkRtMaterialSnapshot *const *materials,uint32_t count,const VkDescriptorBufferInfo *input,
    const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,uint32_t capacity,VkCommandBuffer *result);
// One immutable, fence-owned secondary command buffer for all indirect batches.
// Execute repeatedly only with these buffers/snapshots; queue counts stay on GPU.
// Caller must rebind pipeline/descriptors after vkCmdExecuteCommands.
int vk_rt_material_sequence_record(VkCtx *context,uint64_t completion_fence,
    const VkRtMaterialSnapshot *const *materials,uint32_t count,const VkDescriptorBufferInfo *input,
    const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,uint32_t capacity,VkCommandBuffer *result);
// Expensive per-batch markers: use only for one explicitly selected dispatch.
int vk_rt_material_sequence_traced_record(VkCtx *context,uint64_t completion_fence,
    const VkRtMaterialSnapshot *const *materials,uint32_t count,const VkDescriptorBufferInfo *input,
    const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,uint32_t capacity,VkCommandBuffer *result);
int vk_rt_material_traversal_indirect_record(VkRtMaterial *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkRtMaterialWrite *writes,uint32_t count,const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,
    const VkDescriptorBufferInfo *parameters,VkAccelerationStructureKHR scene,uint32_t rays,const VkDescriptorBufferInfo *commands);
int vk_rt_material_traversal_record(VkRtMaterial *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkRtMaterialWrite *writes,uint32_t count,const VkDescriptorBufferInfo *input,
    const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *parameters,VkAccelerationStructureKHR scene,uint32_t rays);
// The caller owns dependencies, including result/layer read-modify-writes
// between batches. Parameters must remain immutable through completion.
int vk_rt_material_traversal_scheduled_record(VkRtMaterial *pipeline,VkCommandBuffer cb,uint64_t completion_fence,
    const VkRtMaterialWrite *writes,uint32_t count,const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,
    const VkDescriptorBufferInfo *parameters,VkAccelerationStructureKHR scene,uint32_t rays,const VkDescriptorBufferInfo *commands);
void vk_rt_material_destroy(VkRtMaterial *pipeline); // after every recorded use completes
void vk_rt_material_descriptor_stats(uint64_t stats[3]); // live pools, requests, reuses
// Translation/pipeline compilation run on the cache worker. Request returns
// immediately: state 0 pending, 1 ready, -1 unsupported/failed. The cache owns
// the returned pipeline until shutdown after GPU completion.
int vk_rt_material_cache_init(VkCtx *context);
VkRtMaterial *vk_rt_material_cache_request(const GfxShader *fragment,int *state,uint32_t *reason);
VkRtMaterial *vk_rt_vertex_cache_request(const GfxShader *vertex,int *state,uint32_t *reason);
VkRtMaterial *vk_rt_preparation_cache_request(const GfxShader *vertex,int *state,uint32_t *reason);
void vk_rt_material_cache_shutdown(void);

// Pair traversal evaluates the original VS before the original cutout FS.
// Binding order is FS resources, then VS resources with sets shifted by three.
VkRtMaterial *vk_rt_material_pair_create(VkCtx *context,const uint32_t *fragment,uint64_t words,
    const uint32_t *vertex,uint64_t vertex_words,const VkRtMaterialBinding *bindings,uint32_t count,uint32_t *reason);
VkRtMaterial *vk_rt_material_pair_cache_request(const GfxShader *fragment,const GfxShader *vertex,int *state,uint32_t *reason);
// Borrows descriptor payloads; both source snapshots must outlive its GPU use.
int vk_rt_material_pair_snapshot(VkRtMaterial *pipeline,const VkRtMaterialSnapshot *fragment,
    const VkRtMaterialSnapshot *vertex,VkRtMaterialSnapshot *out);

// Worker-created shared-resource traversal variant. Zero keeps the exact legacy
// evaluator for unsupported forms. A page is an execution unit, never a scene cap.
uint32_t vk_rt_material_table_capacity(const VkRtMaterial *pipeline);
int vk_rt_material_table_snapshot(VkRtMaterial *pipeline,const VkRtMaterialSnapshot *const *rows,
    uint32_t count,VkRtMaterialSnapshot *out);

int vk_rt_material_table_sequence_record(VkCtx *context,uint64_t completion_fence,
    const VkRtMaterialSnapshot *const *materials,uint32_t count,const VkDescriptorBufferInfo *input,
    const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,
    const VkDescriptorBufferInfo *table_commands,uint32_t capacity,VkCommandBuffer *result);

int vk_rt_material_is_gather(const VkRtMaterial *p);
void vk_rt_material_generated_gather(VkRtGeneratedMaterialPlan *p,const VkDescriptorBufferInfo *input);
int vk_rt_material_gather_sequence_record(VkCtx *c,uint64_t fence,const VkRtMaterialSnapshot *const *materials,uint32_t count,
    const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output,const VkDescriptorBufferInfo *commands,
    const VkDescriptorBufferInfo *table_commands,const VkDescriptorBufferInfo *gather_input,uint32_t capacity,VkCommandBuffer *result);

// Compiler-worker only, before publishing material jobs; no rendering-thread
// pipeline creation. Shutdown after worker join, material destruction and GPU idle.
void vk_rt_material_prepare_programs(VkRtMaterial *pipeline);
void vk_rt_material_program_banks_shutdown(void);

// Source-only opaque VS/FS pair, usable by shared banks, never standalone dispatch.
VkRtMaterial *vk_rt_material_pair_source_create(VkCtx *c,const uint32_t *fragment,uint64_t words,
    const uint32_t *vertex,uint64_t vertex_words,const VkRtMaterialBinding *bindings,uint32_t count,uint32_t *reason);
VkRtMaterial *vk_rt_material_pair_source_cache_request(const GfxShader *fragment,const GfxShader *vertex,int *state,uint32_t *reason);

int vk_rt_material_has_native_vertex(const VkRtMaterial *p);

int vk_exec_vertex_sources_snapshot(struct VkExec *execution,struct VkRtResources *resources,const RtVertexFetch *source,RtVertexFetch *fetch,uint64_t maximum);
void vk_exec_capture_bind(struct VkExec *execution,const VkPipeState *state,const VkPipeInfo *info,VkPipeline pipeline);
