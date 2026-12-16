#pragma once
#include <stdint.h>
// A candidate draw retains every triangle, including textured emission that
// may be zero at the centre. The native fragment program evaluates the sampled
// point; no guessed material name or centre-only emissive classification.
typedef struct {
    uint64_t positions;
    uint32_t stride,triangles,geometry,first_triangle,pad[2];
    uint64_t indices;uint32_t vertices,index_count;
    // pad[0]: bit 0 model transform, bit 1 intrinsic forward emitter.
    // pad[1]: exact TLAS instance, including repeated copies of one mesh.
    float model[3][4];
} RtNativeEmitter;
typedef struct {
    uint64_t emitters,receivers,rays,hits,materials,results;
    float world[3][4];
    uint32_t count,emitter_count,total_triangles,sample;
    uint32_t samples,stage,first_pixel,gamma_bits;
    uint64_t layers,geometry;
    uint32_t layer_capacity,geometry_count,reserved[2];
    // reserved[1]: materials contains one center record per hit, not four.
    uint64_t work; // optional GPU live-ray command
} RtNativeEmissionParameters;
_Static_assert(sizeof(RtNativeEmitter)==96,"native emitter ABI");
_Static_assert(sizeof(RtNativeEmissionParameters)==168,"native emission ABI");
