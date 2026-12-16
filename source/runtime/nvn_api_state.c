// NVN state operations, moved unchanged from nvn_api_obj.c.
// Adapted from MacNativeGames games/totk/third_party/d2r_gfx/gfx/nvn/hle_nvn.c
// @ b75be8cf (MIT, Copyright (c) 2026 jhaizhou; origin d2r-mobile).
#include "nvn_api.h"
#include "nvn_state_eval.h"
#include <string.h>

// ---------- State objects: packed in place (nvn_obj.h)
#define ST(T, c) ((T *)arg_p(c, 0))
NVN_API(nvnBlendStateSetDefaults) {
    *ST(blend_st, c) = (blend_st){0, NVN_BLEND_FUNC_ONE, NVN_BLEND_FUNC_ZERO, NVN_BLEND_FUNC_ONE, NVN_BLEND_FUNC_ZERO,
                                  NVN_BLEND_EQUATION_ADD, NVN_BLEND_EQUATION_ADD};
}
NVN_API(nvnBlendStateSetBlendTarget) { ST(blend_st, c)->target = (uint32_t)arg_x(c, 1); }
NVN_API(nvnBlendStateSetBlendFunc) {
    blend_st *o = ST(blend_st, c);
    o->src_rgb = (uint32_t)arg_x(c, 1);
    o->dst_rgb = (uint32_t)arg_x(c, 2);
    o->src_a = (uint32_t)arg_x(c, 3);
    o->dst_a = (uint32_t)arg_x(c, 4);
}
NVN_API(nvnBlendStateSetBlendEquation) {
    blend_st *o = ST(blend_st, c);
    o->eq_rgb = (uint32_t)arg_x(c, 1);
    o->eq_a = (uint32_t)arg_x(c, 2);
}
NVN_API(nvnColorStateSetDefaults) { *ST(color_st, c) = (color_st){0, NVN_LOGIC_OP_COPY, NVN_ALPHA_FUNC_ALWAYS}; }
// void nvnColorStateSetBlendEnable(NVNcolorState *s, int index, NVNboolean enable)
NVN_API(nvnColorStateSetBlendEnable) {
    color_st *o = ST(color_st, c);
    int i = (int)arg_x(c, 1);
    if (i < 0 || i > 7) return;
    o->blend_en = nvn_arg_bool(c, 2) ? (o->blend_en | 1u << i) : (o->blend_en & ~(1u << i));
}
NVN_API(nvnChannelMaskStateSetDefaults) { ST(chmask_st, c)->mask = 0xffffffffu; }
// void nvnChannelMaskStateSetChannelMask(NVNchannelMaskState *s, int index, NVNboolean r, g, b, a)
NVN_API(nvnChannelMaskStateSetChannelMask) {
    int i = (int)arg_x(c, 1);
    if (i < 0 || i > 7) return;
    uint32_t m = (nvn_arg_bool(c, 2) ? 1u : 0) | (nvn_arg_bool(c, 3) ? 2u : 0) | (nvn_arg_bool(c, 4) ? 4u : 0) |
                 (nvn_arg_bool(c, 5) ? 8u : 0);
    chmask_st *o = ST(chmask_st, c);
    o->mask = (o->mask & ~(0xfu << (4 * i))) | m << (4 * i);
}
NVN_API(nvnMultisampleStateSetDefaults) {
    memset(arg_p(c, 0), 0, sizeof(ms_st));
    ST(ms_st, c)->enable = 1;
}
NVN_API(nvnMultisampleStateSetMultisampleEnable) { ST(ms_st, c)->enable = nvn_arg_bool(c, 1) != 0; }
NVN_API(nvnMultisampleStateSetSamples) { ST(ms_st, c)->samples = (uint8_t)arg_x(c, 1); }
NVN_API(nvnMultisampleStateSetAlphaToCoverageEnable) { ST(ms_st, c)->a2c = nvn_arg_bool(c, 1) != 0; }
NVN_API(nvnMultisampleStateSetSampleLocationsEnable) { ST(ms_st, c)->sl_en = nvn_arg_bool(c, 1) != 0; }
// void nvnMultisampleStateSetSampleLocations(NVNmultisampleState *s, int start, int n, const float *v): programmable
// sample positions are not replayed
NVN_API(nvnMultisampleStateSetSampleLocations) { (void)c; }
NVN_API(nvnPolygonStateSetDefaults) {
    *ST(poly_st, c) = (poly_st){NVN_FACE_NONE, NVN_FRONT_FACE_CCW, NVN_POLYGON_MODE_FILL, 0};
}
NVN_API(nvnPolygonStateSetCullFace) { ST(poly_st, c)->cull = (uint32_t)arg_x(c, 1); }
NVN_API(nvnPolygonStateSetFrontFace) { ST(poly_st, c)->front = (uint32_t)arg_x(c, 1); }
NVN_API(nvnPolygonStateSetPolygonMode) { ST(poly_st, c)->mode = (uint32_t)arg_x(c, 1); }
NVN_API(nvnPolygonStateSetPolygonOffsetEnables) { ST(poly_st, c)->offset_en = (uint32_t)arg_x(c, 1); }
NVN_API(nvnDepthStencilStateSetDefaults) {
    *ST(ds_st, c) = (ds_st){0, 1, NVN_DEPTH_FUNC_LESS, 0, NVN_STENCIL_FUNC_ALWAYS, NVN_STENCIL_FUNC_ALWAYS,
                            NVN_STENCIL_OP_KEEP, NVN_STENCIL_OP_KEEP, NVN_STENCIL_OP_KEEP,
                            NVN_STENCIL_OP_KEEP, NVN_STENCIL_OP_KEEP, NVN_STENCIL_OP_KEEP};
}
NVN_API(nvnDepthStencilStateSetDepthTestEnable) { ST(ds_st, c)->dt = nvn_arg_bool(c, 1) != 0; }
NVN_API(nvnDepthStencilStateSetDepthWriteEnable) { ST(ds_st, c)->dw = nvn_arg_bool(c, 1) != 0; }
NVN_API(nvnDepthStencilStateSetDepthFunc) { ST(ds_st, c)->df = (uint32_t)arg_x(c, 1); }
NVN_API(nvnDepthStencilStateSetStencilTestEnable) { ST(ds_st, c)->st = nvn_arg_bool(c, 1) != 0; }
// void nvnDepthStencilStateSetStencilFunc(NVNdepthStencilState *s, NVNface face, NVNstencilFunc func)
NVN_API(nvnDepthStencilStateSetStencilFunc) {
    ds_st *o = ST(ds_st, c);
    uint32_t face = (uint32_t)arg_x(c, 1), fn = (uint32_t)arg_x(c, 2);
    if (face & NVN_FACE_FRONT) o->sf_f = fn;
    if (face & NVN_FACE_BACK) o->sf_b = fn;
}
// void nvnDepthStencilStateSetStencilOp(NVNdepthStencilState *s, NVNface face, NVNstencilOp fail, zfail, zpass)
NVN_API(nvnDepthStencilStateSetStencilOp) {
    ds_st *o = ST(ds_st, c);
    uint32_t face = (uint32_t)arg_x(c, 1), fail = (uint32_t)arg_x(c, 2), zfail = (uint32_t)arg_x(c, 3),
             zpass = (uint32_t)arg_x(c, 4);
    if (face & NVN_FACE_FRONT) { o->fail_f = fail; o->zfail_f = zfail; o->zpass_f = zpass; }
    if (face & NVN_FACE_BACK) { o->fail_b = fail; o->zfail_b = zfail; o->zpass_b = zpass; }
}
NVN_API(nvnVertexAttribStateSetDefaults) { *ST(va_st, c) = (va_st){0, 0, 0}; }
// void nvnVertexAttribStateSetFormat(NVNvertexAttribState *s, NVNformat format, ptrdiff_t offset)
NVN_API(nvnVertexAttribStateSetFormat) {
    int64_t off = (int64_t)arg_x(c, 2);
    if (off < 0 || off >= (1 << 19)) rt_fatal("nvn: vertex attribute offset %lld outside the packed range", (long long)off);
    va_st *o = ST(va_st, c);
    o->fmt = (uint32_t)arg_x(c, 1);
    o->offset = (uint32_t)off;
}
NVN_API(nvnVertexAttribStateSetStreamIndex) { ST(va_st, c)->stream = (uint32_t)arg_x(c, 1); }
NVN_API(nvnVertexStreamStateSetDefaults) { *ST(vs_st, c) = (vs_st){0, 0}; }
NVN_API(nvnVertexStreamStateSetStride) { ST(vs_st, c)->stride = (uint32_t)arg_x(c, 1); }
NVN_API(nvnVertexStreamStateSetDivisor) { ST(vs_st, c)->divisor = (uint32_t)arg_x(c, 1); }


typedef struct { const char *name;size_t bytes;GuestFn apply; } StateCall;
static const StateCall calls[]={
    {"nvnBlendStateSetDefaults",sizeof(blend_st),nvn_impl_nvnBlendStateSetDefaults},
    {"nvnBlendStateSetBlendTarget",sizeof(blend_st),nvn_impl_nvnBlendStateSetBlendTarget},
    {"nvnBlendStateSetBlendFunc",sizeof(blend_st),nvn_impl_nvnBlendStateSetBlendFunc},
    {"nvnBlendStateSetBlendEquation",sizeof(blend_st),nvn_impl_nvnBlendStateSetBlendEquation},
    {"nvnColorStateSetDefaults",sizeof(color_st),nvn_impl_nvnColorStateSetDefaults},
    {"nvnColorStateSetBlendEnable",sizeof(color_st),nvn_impl_nvnColorStateSetBlendEnable},
    {"nvnChannelMaskStateSetDefaults",sizeof(chmask_st),nvn_impl_nvnChannelMaskStateSetDefaults},
    {"nvnChannelMaskStateSetChannelMask",sizeof(chmask_st),nvn_impl_nvnChannelMaskStateSetChannelMask},
    {"nvnMultisampleStateSetDefaults",sizeof(ms_st),nvn_impl_nvnMultisampleStateSetDefaults},
    {"nvnMultisampleStateSetMultisampleEnable",sizeof(ms_st),nvn_impl_nvnMultisampleStateSetMultisampleEnable},
    {"nvnMultisampleStateSetSamples",sizeof(ms_st),nvn_impl_nvnMultisampleStateSetSamples},
    {"nvnMultisampleStateSetAlphaToCoverageEnable",sizeof(ms_st),nvn_impl_nvnMultisampleStateSetAlphaToCoverageEnable},
    {"nvnMultisampleStateSetSampleLocationsEnable",sizeof(ms_st),nvn_impl_nvnMultisampleStateSetSampleLocationsEnable},
    {"nvnMultisampleStateSetSampleLocations",sizeof(ms_st),nvn_impl_nvnMultisampleStateSetSampleLocations},
    {"nvnPolygonStateSetDefaults",sizeof(poly_st),nvn_impl_nvnPolygonStateSetDefaults},
    {"nvnPolygonStateSetCullFace",sizeof(poly_st),nvn_impl_nvnPolygonStateSetCullFace},
    {"nvnPolygonStateSetFrontFace",sizeof(poly_st),nvn_impl_nvnPolygonStateSetFrontFace},
    {"nvnPolygonStateSetPolygonMode",sizeof(poly_st),nvn_impl_nvnPolygonStateSetPolygonMode},
    {"nvnPolygonStateSetPolygonOffsetEnables",sizeof(poly_st),nvn_impl_nvnPolygonStateSetPolygonOffsetEnables},
    {"nvnDepthStencilStateSetDefaults",sizeof(ds_st),nvn_impl_nvnDepthStencilStateSetDefaults},
    {"nvnDepthStencilStateSetDepthTestEnable",sizeof(ds_st),nvn_impl_nvnDepthStencilStateSetDepthTestEnable},
    {"nvnDepthStencilStateSetDepthWriteEnable",sizeof(ds_st),nvn_impl_nvnDepthStencilStateSetDepthWriteEnable},
    {"nvnDepthStencilStateSetDepthFunc",sizeof(ds_st),nvn_impl_nvnDepthStencilStateSetDepthFunc},
    {"nvnDepthStencilStateSetStencilTestEnable",sizeof(ds_st),nvn_impl_nvnDepthStencilStateSetStencilTestEnable},
    {"nvnDepthStencilStateSetStencilFunc",sizeof(ds_st),nvn_impl_nvnDepthStencilStateSetStencilFunc},
    {"nvnDepthStencilStateSetStencilOp",sizeof(ds_st),nvn_impl_nvnDepthStencilStateSetStencilOp},
    {"nvnVertexAttribStateSetDefaults",sizeof(va_st),nvn_impl_nvnVertexAttribStateSetDefaults},
    {"nvnVertexAttribStateSetFormat",sizeof(va_st),nvn_impl_nvnVertexAttribStateSetFormat},
    {"nvnVertexAttribStateSetStreamIndex",sizeof(va_st),nvn_impl_nvnVertexAttribStateSetStreamIndex},
    {"nvnVertexStreamStateSetDefaults",sizeof(vs_st),nvn_impl_nvnVertexStreamStateSetDefaults},
    {"nvnVertexStreamStateSetStride",sizeof(vs_st),nvn_impl_nvnVertexStreamStateSetStride},
    {"nvnVertexStreamStateSetDivisor",sizeof(vs_st),nvn_impl_nvnVertexStreamStateSetDivisor},
};
static const StateCall *find_call(const char *name) {
    if (name) for (size_t i=0;i<sizeof calls/sizeof *calls;i++)
        if (!strcmp(name,calls[i].name)) return calls+i;
    return NULL;
}
size_t nvn_state_eval_bytes(const char *name) {
    const StateCall *entry=find_call(name);return entry?entry->bytes:0;
}
int nvn_state_eval_apply(const char *name,const Cpu *input,void *state) {
    const StateCall *entry=find_call(name);if (!entry || !input || !state) return 0;
    // The ordinary API diagnoses an unrepresentable packed offset fatally.
    // A discovery candidate fails locally instead; no live state is changed.
    if (!strcmp(name,"nvnVertexAttribStateSetFormat") && input->x[2]>=(1u<<19)) return 0;
    Cpu cpu=*input;cpu.x[0]=(uintptr_t)state;entry->apply(&cpu);return 1;
}
