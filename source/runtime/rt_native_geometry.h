#pragma once
#include "rt_native_draw.h"
#include "rt_scene_state.h"
#include <stddef.h>

typedef struct {
    uint64_t vertex_address,index_address,vertex_bytes;
    uint32_t model,mesh,stride,count,index_type,primitive;
} RtNativeGeometry;
typedef struct RtNativeGeometryBatch {
    uint32_t count,reserved;
    RtNativeGeometry geometry[]; // first entry describes the actual native draw
} RtNativeGeometryBatch;

// Discover sibling meshes with exactly the same native material and auxiliary
// binding record. Only vertex/index selection differs. Reads native metadata on
// the producer thread; callers copy the returned batch into the command stream.
RtNativeGeometryBatch *rt_native_geometry_siblings(const RtNativeDraw *draw);
int rt_native_geometry_candidate(const RtNativeDraw *draw,RtNativeDraw *candidate,uint64_t *mesh_address);
typedef struct {
    uint32_t args[6],stack[3]; // original x2..x7 and stack offsets 0,4,8
    uint64_t palette_control;
    uint32_t palette_index;
} RtNativePropSetup;
int rt_native_prop_candidate(const RtNativeDraw *draw,uint64_t context,uint32_t pass_mask,int independent,
    RtNativeDraw *candidate,uint64_t *mesh_address,RtNativePropSetup *setup);
int rt_native_object_candidate(const RtNativeDraw *draw,RtNativeDraw *candidate,uint64_t *model_address,RtSceneMesh *selected);
int rt_native_unseen_object_candidate(const RtNativeDraw *draw,RtNativeDraw *candidate,uint64_t *model_address,RtSceneMesh *selected);
int rt_native_terrain_candidate(const RtNativeDraw *draw,RtNativeDraw *candidate,uint64_t *mesh_address,uint16_t *group);
int rt_native_unseen_terrain_candidate(const RtNativeDraw *draw,RtNativeDraw *candidate,uint64_t *mesh_address,uint16_t *group);
void rt_native_geometry_clear(void);
// Independent-owner and current-owner opportunities alternate separately for
// each native pass, so a repeating raster order cannot starve a draw family.
int rt_native_discovery_independent(const RtNativeDraw *draw,uint32_t pass_mask);
