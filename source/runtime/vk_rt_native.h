#pragma once
#include "vk_rt_hybrid.h"
#include "vk_rt_material.h"
typedef struct VkRtNative VkRtNative;
VkRtNative *vk_rt_native_create(VkCtx *context);
void vk_rt_native_destroy(VkRtNative *renderer);
VkRtHybrid *vk_rt_native_vertex_pipeline(VkRtNative *renderer);
// data: the draw's micromap data; instance and first_triangle name the draw's first instance in the ray scene;
// batch is the draw's material batch; first_cell and cells select the micro-triangles of this dispatch.
typedef struct VkRtNativeBake { uint64_t data,first_cell;uint32_t instance,first_triangle,level,samples,cells,batch; } VkRtNativeBake;
typedef struct {
    VkAccelerationStructureKHR scene;
    uint32_t hardware_opacity; // TLAS has proven opaque flags and static/dynamic masks
    const RtRayInstance *instances;uint32_t instance_count;
    uint64_t table_token; // nonzero: names instances and draws that stay as they are while this token is in use
    const RtRayDraw *draws;uint32_t draw_count;
    // The first resident_rows instances and draws are a part of the scene that stays between frames. Tables with
    // the same resident_serial and the next resident_generation differ there only in the listed rows.
    uint32_t resident_rows,resident_changed_count;const uint32_t *resident_changed;
    uint64_t resident_serial,resident_generation;
    // CPU-only, non-null when the plain resident rows have no positions.
    // Sorted current material rows, distinct from the GPU upload delta.
    const uint32_t *resident_material;uint32_t resident_material_count;
    const RtMaterialGeometry *geometry;uint32_t geometry_count;
    const VkRtMaterialSnapshot *const *materials;uint32_t material_count;
    // Optional original vertex stages, paired with material batches.
    const VkRtMaterialSnapshot *const *vertex_materials;
    const VkRtMaterialSnapshot *const *fused_materials; // Source-only colour bank rows; never traversal dispatch.
    // Compile prospective capture pairs before switching away from full XFB.
    VkRtMaterial *const *warm_colour_programs;uint32_t warm_colour_count;
    // Optional combined original VS/FS traversal for persistent cutouts.
    const VkRtMaterialSnapshot *const *traversal_materials;
    const RtHybridLight *lights;uint32_t light_count;
    float origin[3]; // the camera's position in the game's world: the tracer's world space is centred on it
    uint32_t sequence; // path mode: added to every sample index so each frame draws new random numbers; 0 keeps fixed sets

    VkRtHybridNativeBindings native;
    RtHybridNativeParameters parameters;
    uint32_t reflection_samples,diffuse_samples,emission_samples;
    uint32_t lighting_classes; // geometry.reserved: front/back native class bytes
    uint32_t layer_capacity; // per-ray transparent storage; overflow preserves the native term
    uint64_t sky; // address of the world-space sky map (rt_sky_map.glsl), 0 without one
    float sun[4]; // original world-space shadow-map light direction and angular radius tangent
    float sun_remap[2];
    uint32_t sun_samples;
    // Submit a finished tile through the existing renderer queue, retaining
    // the submission fence and all resources. Returns the next primary CB.
    // Opacity bakes of cut-out draws (rt_material_traversal.comp, bake mode), recorded once a frame after the
    // first cut-out traversal. *bake_recorded counts the jobs whose dispatch was recorded, in order.
    const struct VkRtNativeBake *bakes;uint32_t bake_count;uint32_t *bake_recorded;
    VkCommandBuffer (*submit_tile)(void *context);
    void *submit_context;
} VkRtNativeFrame;
// End the raster pass and drain its recorder first. All draw-resource snapshots
// and captured BDA geometry remain live through this submission's fence.
int vk_rt_native_record(VkRtNative *renderer,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *frame);
int vk_rt_native_visibility(VkRtNative *renderer,VkCommandBuffer cb,uint64_t fence,const VkRtNativeFrame *frame,
    const VkDescriptorImageInfo images[3],const RtVisibilityParameters *parameters);
struct VkExec;struct RtNativeLightingMerge;
// Resolve actual original texture handles and immutable lighting constants.
// Called after ending the native lighting pass, before another draw rebinds it.
int vk_exec_native_lighting(struct VkExec *execution,const GfxShader *fragment,
    VkSampler sampler,struct VkRtResources *resources,VkRtHybridNativeBindings *bindings,
    RtHybridNativeParameters *parameters,RtHybridLight lights[2],struct RtNativeLightingMerge *merge);
uint32_t vk_exec_native_local_lights(struct VkExec *execution,const GfxShader *fragment,
    const float world[3][4],RtHybridLight lights[4],VkDescriptorImageInfo *flags);
