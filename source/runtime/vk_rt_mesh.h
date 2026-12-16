#pragma once
#include "vk_rt_material.h"
#include "rt_native_draw.h"
#include "rt_scene_state.h"
#include "rt_material_blend.h"

typedef struct VkRtMeshCache VkRtMeshCache;
typedef struct VkRtMeshRecord {
    RtNativeDraw identity;
    RtVertexFetch source; // native addresses; never submit these as Vulkan addresses
    uint32_t primitive,restart,restart_index;
    uint32_t lighting_stencil,polygon_cull,polygon_ccw;
    RtMaterialBlend blend;
    uint64_t frame;
    const GfxShader *vertex_shader,*fragment_shader;
    VkRtMaterialSnapshot vertex,fragment;
    struct VkRtResources *resources;
    struct VkRtMeshBindings *bindings;
    struct VkRtPreparation *preparation;
    uint32_t derived,forward;
    struct VkRtMeshRecord *next;
    struct VkRtMeshRecord *engine_next;
    struct VkRtMeshRecord *owner_next;
} VkRtMeshRecord;

VkRtMeshCache *vk_rt_mesh_cache_create(void);
const VkRtMeshRecord *vk_rt_mesh_cache_first(const VkRtMeshCache *cache);
const VkRtMeshRecord *vk_rt_mesh_cache_first_engine(VkRtMeshCache *cache,uint64_t engine);
const VkRtMeshRecord *vk_rt_mesh_cache_first_owner(VkRtMeshCache *cache,uint64_t owner);
const VkRtMeshRecord *vk_rt_mesh_cache_for_chunk(VkRtMeshCache *cache,const RtSceneChunk *chunk,
    uint32_t model,uint32_t mesh,uint32_t pass);
// Called after the original draw, while its exact bindings are still current.
// Keeps resources independent of the captured frame; native code stays untouched.
// A pending pipeline retains its bindings on the first draw; refresh activates
// it after compilation without requiring the object to reenter the camera.
int vk_rt_mesh_cache_capture(VkRtMeshCache *cache,struct VkExec *execution,
    const RtNativeDraw *identity,const RtVertexFetch *source,uint32_t primitive,
    uint32_t restart,uint32_t restart_index,uint64_t frame,const GfxShader *vertex,
    const GfxShader *fragment,const VkRtMaterialSnapshot *material,
    const struct VkRtResources *material_resources);
struct RtNativeGeometryBatch;
void vk_rt_mesh_cache_siblings(VkRtMeshCache *cache,struct VkExec *execution,
    const VkRtMeshRecord *original,const struct RtNativeGeometryBatch *batch);
void vk_rt_mesh_cache_prune(VkRtMeshCache *cache,const RtSceneSnapshot *scene,uint64_t fence);
const VkRtMeshRecord *vk_rt_mesh_cache_find(const VkRtMeshCache *cache,uint64_t owner,
    uint64_t generation,uint32_t model,uint32_t mesh,uint32_t pass);
// Produces new submission-owned uniform snapshots. Missing generations fail;
// no stale last-seen animation or camera buffer is substituted.
int vk_rt_mesh_refresh(const VkRtMeshRecord *mesh,struct VkExec *execution,
    struct VkRtResources *resources,VkRtMaterialSnapshot *vertex,VkRtMaterialSnapshot *fragment);
// Rebase only a fresh submission-owned snapshot of the native object buffer.
// Uses queued native opacity and preserves unrelated bytes; never writes native buffers.
int vk_rt_mesh_object_uniforms(const VkRtMeshRecord *mesh,struct VkExec *execution,
    const float world[16],const float camera[14][4],float opacity,const VkRtMaterialSnapshot *snapshot);
int vk_rt_mesh_pose_uniforms(const VkRtMeshRecord *mesh,struct VkExec *execution,
    const RtSceneChunk *object,const VkRtMaterialSnapshot *snapshot);
int vk_rt_mesh_animation_uniforms(const VkRtMeshRecord *mesh,const RtSceneAnimation *animation,
    struct VkRtResources *resources,VkRtMaterialSnapshot *snapshot,int required);
int vk_rt_mesh_auxiliary_uniforms(const VkRtMeshRecord *mesh,const RtSceneAnimation *auxiliary,
    struct VkRtResources *resources,VkRtMaterialSnapshot *vertex,VkRtMaterialSnapshot *fragment);
void vk_rt_mesh_cache_destroy(VkRtMeshCache *cache); // GPU idle
struct VkRtHybrid;
// Re-evaluate one ordinary native prop in the current camera, with its own
// world placement. Input/output are caller-owned temporary compute storage;
// no complete vertex-buffer copy or CPU readback is needed.
uint64_t vk_rt_mesh_fetch_prepare(struct VkRtHybrid *pipeline,struct VkExec *execution,const VkRtMeshRecord *mesh,const float world[16],const float camera[14][4],
    float opacity,struct VkRtResources *resources,const struct VkRtPrepared *prepared);
int vk_rt_mesh_vertex_record(struct VkRtHybrid *fetch_pipeline,struct VkExec *execution,
    const VkRtMeshRecord *mesh,const VkRtMaterialSnapshot *vertex,
    const float world[16],const float camera[14][4],float opacity,
    struct VkRtResources *resources,const VkDescriptorBufferInfo *input,const VkDescriptorBufferInfo *output);
