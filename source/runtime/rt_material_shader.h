#pragma once
#include <stdint.h>
// Four records form one ray-hit quad: center, dx, dy and dx+dy. Callers must
// interpolate all four on the same primitive to preserve native derivatives.
typedef struct { uint32_t varying[32][4],frag_coord[4],flags[4]; } RtMaterialInput;
typedef struct { uint32_t target[8][4],flags[4]; } RtMaterialOutput;
typedef struct {
    uint64_t geometry,hits,vertex_outputs;
    uint32_t capacity,geometry_count,output_stride,reserved;
    uint64_t programs; // optional colour-bank resource-row to native-program map
    uint64_t vertex_cache; // pass-local exact native results; zero disables memoization
    uint32_t vertex_cache_slots,vertex_cache_reserved;
} RtMaterialColourContext;
_Static_assert(sizeof(RtMaterialColourContext)==64,"fused material context ABI");
enum { RT_VERTEX_CACHE_ENTRY_BYTES=560 };
// VkDispatchIndirectCommand followed by the first hit in the shared queue.
typedef struct { uint32_t count,y,z,first; } RtMaterialBatch;
typedef struct {
    uint32_t input_mask,output_mask;
    uint32_t input_type[32][4],interpolation[32][4]; // 0 float, 1 int, 2 uint; 1 flat, 2 noperspective
    uint32_t output_zero[8]; // bit per component proven zero on every output write
    uint32_t intrinsic_forward; // RGB/alpha proven independent of camera and lighting inputs
    uint32_t shadow_input; // one-based private ray visibility input location, zero if absent
    uint32_t local_input,surface_output; // one-based secondary local light input and normal/gloss output
    uint32_t view_input; // one-based secondary ray direction in native view space
} RtMaterialInterface;
enum { RT_MATERIAL_SHADER_OK,RT_MATERIAL_SHADER_INVALID,RT_MATERIAL_SHADER_IO,
       RT_MATERIAL_SHADER_SIDE_EFFECT,RT_MATERIAL_SHADER_CONTROL_FLOW,RT_MATERIAL_SHADER_MEMORY };
// Preserve native arithmetic, texture operations, descriptors and constants.
// The wrapper uses set 2 bindings 0/1/2 (inputs/outputs/batch commands) and eight
// independent 2x2 derivative quads per workgroup. The traversal library retains
// one logical quad per call. Unsupported fragment-only operations are reported.
uint32_t *rt_material_shader_patch(const uint32_t *words,uint64_t count,uint64_t *patched_count,
                                  RtMaterialInterface *material_interface,uint32_t *reason);
// Linkable version for traversal kernels. Exports rt_evaluate, rt_inputs,
// rt_outputs and the two invocation builtins; all native arithmetic is retained.
uint32_t *rt_material_shader_library(const uint32_t *words,uint64_t count,uint64_t *patched_count,
                                    RtMaterialInterface *material_interface,uint32_t *reason);
_Static_assert(sizeof(RtMaterialInput)==544,"native material input ABI");
_Static_assert(sizeof(RtMaterialOutput)==144,"native material output ABI");
