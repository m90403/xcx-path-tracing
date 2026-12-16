#pragma once
#include <stdint.h>
typedef struct {
    uint64_t rays,hits,accum;
    uint32_t count,first;
    float projection[4],depth_decode[4],sun[4],quality[4],world[3][4];
    uint32_t width,height,sample,samples,effect,stage,fallback,pad;
    uint64_t layers,geometry;uint32_t layer_capacity,geometry_count;
    uint64_t pixel_map; // optional {enabled,count,original pixel indices[]}
    uint64_t paired; // optional 48-byte RGB transmission/accumulation state per ray
    uint64_t work; // GPU exception-tile {groups,1,1,count}; zero selects legacy scheduling
    uint32_t tile_capacity,channels; // fused scan: bounded tile size and original channel mask
    uint64_t instances,draws; // exact native draw classification for fused traversal
    uint32_t instance_count,draw_count;
} RtVisibilityParameters;
// Host input pad: zero keeps the legacy red-only update, otherwise a bit mask
// of requested sun channels. The recorded shader receives a channel index.
_Static_assert(sizeof(RtVisibilityParameters)==256,"visibility parameter ABI");
