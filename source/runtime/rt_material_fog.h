#pragma once
#include <stddef.h>
#include <stdint.h>

typedef struct { uint32_t slot,begin,end; } RtMaterialFogRange;
typedef struct { uint8_t identity[32];uint32_t first,count; } RtMaterialFogProgram;
typedef struct { uint32_t kind,slot,begin,end; } RtMaterialAllowedResource; // 0 material UBO, 1 surface texture, 2 shadow, 3 local light, 4 light direction, 5 gloss, 6 projection
const RtMaterialAllowedResource *rt_material_unlit_resources(const uint8_t identity[32],size_t *count);
// The identity hashes native stage/code/constants, independently of translator.
const RtMaterialFogRange *rt_material_fog_ranges(const uint8_t identity[32],size_t *count);
// Bindings here are translated UBO bindings, not original constant-buffer slots.
// Only complete float4 outputs whose components depend on a proven native fog
// uniform range qualify. Fragment matching additionally proves the final mix.
uint32_t rt_vertex_fog_locations(const uint32_t *words,size_t count,
    const RtMaterialFogRange *bindings,size_t ranges);
// Remove only proven final RGB fog blends. Alpha and other output targets are
// retained. NULL means no proven rewrite (including unsupported graph shapes).
uint32_t *rt_material_remove_primary_fog(const uint32_t *words,size_t count,
    uint32_t fog_locations,size_t *output_count);
// Prove that forward RGB and alpha depend only on original material constants,
// surface textures and vertex attributes. Any camera/light/unknown dependency
// rejects the proof, including alpha-test control dependencies. Only a single
// surviving control-flow path is accepted. Slots are translated bindings.
int rt_material_proves_unlit(const uint32_t *vertex,size_t vertex_count,
    const RtMaterialAllowedResource *vertex_resources,size_t vertex_resource_count,
    const uint32_t *fragment,size_t fragment_count,
    const RtMaterialAllowedResource *fragment_resources,size_t fragment_resource_count);
// Add a free input location for ray-hit visibility. A negative W retains the
// original sample; nonnegative W replaces combined visibility in R. G/B/A
// retain their original meanings. Alpha and
// discard decisions must be proven independent of this screen-shadow texture.
uint32_t *rt_material_secondary_shadow(const uint32_t *words,size_t count,
    uint32_t shadow_binding,uint32_t *input_location,size_t *output_count);
// Recover the actual forward normal from its dot with named gLgtPreDir and
// gMatSpec.w from the original uniform. Export these in a free target, and
// replace texLgt only when alpha/control/blend factors are independent of it.
// A NULL gloss supports diffuse-only shaders after additionally proving every
// colour output independent of the local highlight channel.
// NULL leaves the original shader intact when the semantic proof is incomplete.
uint32_t *rt_material_secondary_local(const uint32_t *words,size_t count,
    uint32_t texture_binding,const RtMaterialFogRange *direction,const RtMaterialFogRange *gloss,
    uint32_t *input_location,uint32_t *output_location,size_t *output_count);
// The projection-proven eye vector is a distinct candidate from a surface normal.
uint32_t *rt_material_secondary_local_with_view(const uint32_t *words,size_t count,
    uint32_t texture_binding,const RtMaterialFogRange *direction,const RtMaterialFogRange *gloss,uint32_t view_locations,
    uint32_t *input_location,uint32_t *output_location,size_t *output_count);
// Find view-space position varyings from their role as the input to the named
// original projection matrix. Only unambiguous XYZ outputs qualify.
uint32_t rt_vertex_view_locations(const uint32_t *words,size_t count,const RtMaterialFogRange *projection);
// Replace normalization of those position varyings with the secondary ray's
// view-space direction. Raw positions, projection and other vectors stay native.
uint32_t *rt_material_secondary_view(const uint32_t *words,size_t count,uint32_t view_locations,
    uint32_t *input_location,size_t *output_count);
// Correct implicit tangent-Z anisotropic highlights only when the named gloss
// drives that lobe and alpha, texture coordinates and the exported shading
// normal are independent of the substituted projection. Reuse an existing
// private view input when supplied (one-based); otherwise allocate one.
uint32_t *rt_material_secondary_anisotropy(const uint32_t *words,size_t count,const RtMaterialFogRange *gloss,
    uint32_t surface_output,uint32_t existing_view_input,uint32_t *view_input,size_t *output_count);
