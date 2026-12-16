#pragma once
#include <stdint.h>
#include <stddef.h>
#include "rt_hybrid_scene.h"

typedef struct {
    uint64_t owner,generation;
    size_t size;
    const void *data;
} RtSceneBuffer;
typedef struct {
    uint32_t model,mesh,pass,transform;
    uint64_t transform_buffer;
    float world[16],opacity;
} RtSceneMesh;
typedef struct {
    uint32_t instance,model;
    size_t size;
    const void *data; // native palette header and current per-instance matrices
    uint32_t kind; // 0: skeletal palette; 1: 16-byte auxiliary records by channel
} RtSceneAnimation;

typedef struct {
    float world[16]; // Native column-major affine matrix, kept in local coordinates.
    uint32_t prop, instance;
    uint32_t model; // original direct model, UINT32_MAX when not established
    uint32_t model_flags;
    uint16_t auxiliary_channels; // independent native per-instance parameter count
    uint8_t excluded[2]; // Original scene switch, and animation/world-state exclusions.
} RtScenePlacement;
static inline int rt_scene_placement_requires_evaluation(const RtScenePlacement *p) {
    return (p->model_flags&12)!=0 || p->auxiliary_channels!=0;
}

typedef struct RtSceneChunk {
    uint32_t references, group, count; // group UINT32_MAX: native owner without an exported-cache match
    uint16_t part, view_part;
    uint32_t base_count,reserved; // base archive records followed by native-resident extra groups
    uint64_t owner, generation;
    uint64_t engine; // shared native geometry/material resource identity, never dereferenced by replay
    uint32_t native_kind;
    uint32_t buffer_count;
    RtSceneBuffer *buffers; // Owned immutable pose/uniform copies, never native pointers.
    uint32_t mesh_count;
    RtSceneMesh *meshes; // Current native per-model draw-list membership.
    uint32_t animation_count;
    RtSceneAnimation *animations;
    uint64_t serial; // Unique for every published chunk; a consumer's cache of derived data is keyed on it.
    RtScenePlacement placements[];
} RtSceneChunk;

typedef struct {
    float view[16];
    uint32_t count,complete;
    RtHybridLight *lights; // World positions; rebased only by the replay camera.
} RtSceneLightGroup;
typedef struct {
    uint64_t revision;
    uint32_t count,light_group_count;
    RtSceneLightGroup *light_groups;
    RtSceneChunk *chunks[];
} RtSceneSnapshot;
void rt_scene_lights_remove(uint64_t manager);
void rt_scene_lights_forget(uint64_t manager);
void rt_scene_lights_begin(uint64_t manager,uint32_t view,const float matrix[16]);
void rt_scene_light_publish(uint64_t manager,uint32_t view,uint64_t owner,const RtHybridLight *light);

// Registry operations copy all producer memory. Published chunks never mutate;
// an acquired submission remains valid across reload, teardown and pointer reuse.
int rt_scene_publish(uint64_t owner,uint64_t generation,uint32_t group,
                     uint16_t part,uint16_t view_part,uint32_t count,
                     const unsigned char *records,const unsigned char *switches);
int rt_scene_publish_groups(uint64_t owner,uint64_t generation,uint32_t group,
                     uint16_t part,uint16_t view_part,uint32_t base_count,uint32_t count,
                     const unsigned char *records,const unsigned char *switches);
int rt_scene_publish_models(uint64_t owner,uint64_t generation,uint32_t group,
                     uint16_t part,uint16_t view_part,uint32_t base_count,uint32_t count,
                     const unsigned char *records,const unsigned char *switches,
                     const uint32_t *models,uint32_t model_count);
int rt_scene_publish_animated_models(uint64_t owner,uint64_t generation,uint32_t group,
                     uint16_t part,uint16_t view_part,uint32_t base_count,uint32_t count,
                     const unsigned char *records,const unsigned char *switches,
                     const uint32_t *models,uint32_t model_count,const uint32_t *model_flags,const uint16_t *auxiliary_channels,
                     const RtSceneAnimation *animations,uint32_t animation_count,uint64_t engine,uint32_t native_kind);
int rt_scene_publish_object(uint64_t owner,uint64_t generation,const float world[16],
    const RtSceneBuffer *buffers,uint32_t buffer_count);
int rt_scene_publish_object_meshes(uint64_t owner,uint64_t generation,const float world[16],
    const RtSceneBuffer *buffers,uint32_t buffer_count,const RtSceneMesh *meshes,uint32_t mesh_count);
void rt_scene_remove(uint64_t owner);
int rt_scene_identity(uint64_t owner,uint64_t *generation,uint32_t *group);
// Unchanged value: every earlier rt_scene_identity answer (present, generation) still holds.
uint64_t rt_scene_identity_epoch(void);
// One immutable current object-list entry. The cursor wraps at the current
// count, so membership changes do not leave discovery beyond the list end.
int rt_scene_object_mesh_next(uint64_t owner,uint64_t generation,size_t *cursor,RtSceneMesh *mesh);
int rt_scene_object_next(uint64_t *cursor,uint64_t *generation);
int rt_scene_owner_next(uint32_t kind,uint64_t *cursor,uint64_t *generation,uint64_t *engine,uint32_t *group);
int rt_scene_placement_at(uint64_t owner,uint64_t generation,uint32_t index,RtScenePlacement *placement);
RtSceneSnapshot *rt_scene_acquire(void);
void rt_scene_release(RtSceneSnapshot *snapshot);
void rt_scene_chunk_retain(const RtSceneChunk *chunk);
void rt_scene_chunk_release(const RtSceneChunk *chunk);
void rt_scene_clear(void);

// Replay-thread-local borrowed view. Its caller owns the acquired snapshot until
// replay returns; GPU commands copy the instance data into submission storage.
const RtSceneSnapshot *rt_scene_replaying(void);
const RtSceneSnapshot *rt_scene_replay_set(const RtSceneSnapshot *snapshot);
int rt_scene_observer_enabled(void);
