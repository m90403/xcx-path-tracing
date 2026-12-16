#pragma once
#include "vk_exec.h"
#include "rt_vertex_fetch.h"

// Opt-in renderer investigation; no native game or multiplayer state is changed.

// Close character meshes split into depth-only and depth-equal material
// passes. Grass does too, but there the depth shader supplies the cutout.
// Taking the second pass alone for those cards would cast solid rectangles.
static inline int vk_rt_sun_depth_candidate(const VkExec *ex,const VkPipeState *s) {
    return s->ds.dw || (ex->native_draw.valid && ex->native_draw.kind==RT_NATIVE_DRAW_OBJECT &&
        s->ds.dt && s->ds.df==NVN_DEPTH_FUNC_EQUAL);
}
static inline int vk_rt_sun_material_outputs(uint32_t outputs) {
    return (outputs&0x1e)==0x1e;
}

void vk_rt_sun_observe(VkExec *ex, const VkPipeState *state, int32_t count);
uint32_t *vk_rt_sun_patch(const uint32_t *words, uint64_t count, uint64_t *patched_count,const RtVertexCaptureLayout *capture);
void vk_rt_sun_unavailable(const VkExec *ex);
uint64_t vk_rt_sun_view_buffer(VkExec *ex);
void vk_rt_sun_present_view(VkExec *ex);
int vk_rt_sun_sky_wanted(void);
void vk_rt_sun_sky(VkExec *ex);
void vk_rt_sun_prepare(VkExec *ex, const VkPipeState *state);
void vk_rt_sun_reserve(VkExec *ex, int prim, uint32_t count, uint32_t instances);
void vk_rt_sun_capture(VkExec *ex, int prim, uint32_t count, uint32_t instances, uint64_t draw_key);
void vk_rt_sun_mesh_source(VkExec *ex,int prim,const RtVertexFetch *source);
int vk_rt_sun_recipe(VkExec *ex,int prim,const RtVertexFetch *source,const GfxShader *vertex,const GfxShader *fragment);
int vk_rt_sun_forward_target(const VkExec *ex);
void vk_rt_sun_after_draw(VkExec *ex);
void vk_rt_sun_shutdown(void);
