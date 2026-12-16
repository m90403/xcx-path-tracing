#pragma once
#include "rt_material_gather.h"

// Camera-relative world rays and same-surface differential rays. The helpers
// intersect the selected primitive's plane, not a different nearby object.
typedef struct {
    float origin[4],direction[4],dx_origin[4],dx_direction[4],dy_origin[4],dy_direction[4];
    uint32_t identity[4];
} RtNativeRay;
typedef struct {
    uint64_t positions;uint32_t vertices,first_draw,draws,stride,pad[2];
    uint64_t indices;uint32_t index_count,flags;
    float model[3][4]; // optional object-to-view transform for emissive sampling
} RtRayInstance;
enum { RT_RAY_INSTANCE_MODEL=1 };
// Geometry selects interpolation inputs; batch selects identical shader/resources.
// pad[0] carries the native material facing convention on GPU upload.
typedef struct { uint32_t first_vertex,vertices,material,batch,flags,pad[3]; } RtRayDraw;
enum { RT_RAY_DRAW_CUTOUT=1,RT_RAY_DRAW_MATERIAL_INCOMPLETE=2,RT_RAY_DRAW_DYNAMIC=4,RT_RAY_DRAW_REPLACED=8 };
typedef struct {
    RtMaterialHit hit;
    float position[4],normal[4];
    uint32_t state[4]; // status (0 miss, 1 known, 2 missing, 3 invalid), ordinal, sorted index, batch
} RtNativeRayResult;
_Static_assert(sizeof(RtNativeRay)==112,"native ray ABI");
_Static_assert(sizeof(RtRayInstance)==96,"ray instance ABI");
_Static_assert(sizeof(RtRayDraw)==32,"ray draw ABI");
_Static_assert(sizeof(RtNativeRayResult)==128,"ray result ABI");
// candidate_reserved flags. Visibility callers consume only occlusion and
// transparent transmission, never nearest-hit colour or sorted materials.
enum { RT_RAY_QUEUE_NONEMPTY_DISPATCH=1,RT_RAY_QUEUE_VISIBILITY=2,RT_RAY_QUEUE_HARDWARE_OPACITY=4,RT_RAY_QUEUE_PACKED_DISPATCH=8,RT_RAY_QUEUE_SPARSE_CANDIDATES=16,RT_RAY_QUEUE_GATHER_COMMAND=32,RT_RAY_QUEUE_CACHE_CANDIDATES=64,RT_RAY_QUEUE_COMPACT_COLOUR=128,RT_RAY_QUEUE_NV_COMMANDS=256,RT_RAY_QUEUE_GPU_WORK=512 };
// Complete colour bank: traversal publishes {ray slot, resource row} jobs
// directly, without per-material histograms, prefixes or hit-array sorting.
// materials = grouped commands, resolved_materials = batch-to-resource map,
// layer_reserved = allocated ray capacity, work_reserved = bank leader.
enum { RT_RAY_QUEUE_DIRECT_COLOUR=1024 };
// The map appends count batch IDs in shader order, then count group heads.
// Existing prefix/scatter stages group every shader within one shared bank.
enum { RT_RAY_QUEUE_COHERENT_COLOUR=2048 };
// In a colour queue with emitter samples, dx_origin.w is the sampled
// distance (zero for regular bounce rays).
enum { RT_RAY_QUEUE_EMITTER_DISTANCE=4096 };
// Gather-only colour queues retain the per-material ordinal histogram for the
// grouped job stream but index hits and final outputs by the original ray.
enum { RT_RAY_QUEUE_INDEXED_COLOUR=8192 };
// Extra TLAS instance bits for the native material-aware scene. Legacy passes
// retain their original low masks; mixed captured pages belong to both sets.
enum { RT_RAY_MASK_STATIC=16,RT_RAY_MASK_DYNAMIC=32,
    // Geometry the original renderer keeps out of its shadow map (the grass page): rays that carry light or
    // reflection meet it, visibility rays (sun and lamp shadows) do not. rt_ray_queue.comp, rt_material_traversal.comp.
    RT_RAY_MASK_UNSHADOWING=64 };
typedef struct {
    uint64_t rays,instances,draws,results,batches,hits;
    uint32_t count,instance_count,draw_count,material_count;
    uint32_t stage,mask,geometry_count,caster_filter; // 0 all, 1 dynamic, 2 static
    uint64_t materials,resolved_materials; // stage 4: material batch order -> ray order; GPU_WORK visibility: resolved_materials is a work command address
    // Stage 4 resolves to exactly count RtMaterialOutput records, independent
    // of the source's quad/gathered stride; only the centre lane is retained.
    // Stage 5 packs candidate rays into materials (16-byte indirect header then
    // count uint indices); layer_reserved selects batch, geometry_count caps groups.
    // Stage 7 builds all dense candidate lists in materials. layer_reserved is
    // dense batch count; each aligned list holds a header and count ray indices.
    uint64_t layers;uint32_t layer_capacity,layer_reserved;
    uint64_t candidates;uint32_t candidate_words,candidate_reserved; // conservative per-ray material mask
    uint64_t work;uint32_t work_scale,work_reserved; // optional GPU live-ray count; scale is for forward layers
} RtRayQueueParameters;
_Static_assert(sizeof(RtRayQueueParameters)==144,"ray queue parameters ABI");

// Eight cached intersections per ray; overflow retains the full-query path.
// Matches rt_candidate_mask.glsl: header plus eight 96-byte records.
enum { RT_CANDIDATE_CACHE_BYTES=784 };
