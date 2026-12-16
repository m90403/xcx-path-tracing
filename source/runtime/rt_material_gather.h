#pragma once
#include "rt_vertex_capture.h"
#include "rt_material_shader.h"
#include "rt_vertex_shader.h"
#include <stddef.h>
typedef struct {
    uint64_t clip,varyings;
    uint32_t stride,vertices,provoking,flags;
    uint32_t offsets[32][4],modes[32][4];
    float viewport_scale[4],viewport_bias[4];
    uint64_t indices;uint32_t index_count,reserved; // optional uint32 triangle-list indices
    uint64_t vertex_source; // optional current-frame native vertex-fetch recipe
    uint32_t blend_factors,blend_control;
    float blend_constant[4];
} RtMaterialGeometry;
typedef struct {
    float barycentrics[4][4]; // actual hit, x helper, y helper, xy helper on this primitive
    uint32_t identity[4];    // geometry record, first vertex, front face, receiver ID
} RtMaterialHit;
_Static_assert(sizeof(RtMaterialGeometry)==1136,"native material geometry ABI");
_Static_assert(offsetof(RtMaterialGeometry,viewport_scale)==1056,"native viewport offset");
_Static_assert(sizeof(RtMaterialHit)==80,"native hit quad ABI");
// Fills stride/offsets/modes and private input/output locations in flags[8:13,16:19,20:25,26:31];
// preserves addresses, viewport, draw count and the other flag bits.
int rt_material_link(RtMaterialGeometry *geometry,const RtVertexCaptureLayout *vertex,const RtMaterialInterface *fragment);

int rt_material_vertex_link(RtMaterialGeometry *geometry,const RtVertexInterface *vertex,const RtMaterialInterface *fragment);

// Compact full varying vectors actually consumed by this linked fragment stage.
// Returns a location mask; leaves interpolation modes and all draw flags intact.
uint32_t rt_material_compact_vertex_layout(RtMaterialGeometry *geometry);
