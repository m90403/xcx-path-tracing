#pragma once
#include "rt_hybrid_scene.h"
#include "rt_ray_queue.h"
typedef struct {
    RtHybridNativeParameters native;
    uint64_t rays;
    uint32_t sample,effect; // 0 reflection, 1 diffuse bounce
} RtNativeRayParameters;
typedef struct { uint64_t lights,rays,hits,pad; } RtNativeDirectData;
_Static_assert(sizeof(RtNativeDirectData)==32,"native direct data ABI");
typedef struct {
    uint64_t receivers,rays,hits,materials,results,lights;
    float world[3][4],material[4];
    uint32_t count,samples,effect,light_count;
    uint64_t work;uint32_t work_scale,work_reserved;
    uint64_t sky; // rt_sky_map.glsl; 0: the game's environment texture answers a miss (the hybrid renderer)
} RtNativeBounceParameters;
typedef struct { float world[3][4],projection[4];uint64_t sky;uint32_t grid[2],offset[2]; } RtSkyCaptureParameters;
_Static_assert(sizeof(RtSkyCaptureParameters)==88,"sky capture ABI");
// effect 3 generates a secondary-hit shadow ray into results; effect 4 writes
// its visibility after count RtHybridResult records. In these two stages,
// samples is the one-based light index. Integer bits in material[3] select that
// visibility array (1), separate diffuse emissive sampling (2), and secondary
// lighting classes (4: a 16-byte geometry address/count header precedes lights).
// This is
// independent of the primary AO parameter.
// Bit16 selects dense center-only material records (helpers remain evaluated).
// Effects 5/6 generate and resolve flattened forward-layer sun rays. materials
// points to the primary layer lists, samples is the one-based disk sample and
// light_count is the disk sample count. Effect 5 takes the sun in material;
// effect 6 takes the original shadow remap in world[0/1][3].
// Effects 7/8 generate/resolve native point/spot lights for forward layers,
// using the original exported normal/gloss. samples is the light index plus
// one; effect 8 receives the original secondary rays in receivers. Effect 9
// clears the layer local-light accumulators, including scenes without locals.
_Static_assert(sizeof(RtNativeRayParameters)==128,"native ray generation ABI");
_Static_assert(sizeof(RtNativeBounceParameters)==152,"native bounce ABI");
