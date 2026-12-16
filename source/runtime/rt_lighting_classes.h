#pragma once
#include "nvn_obj.h"

enum { RT_LIGHT_CLASS_VALID=1,RT_LIGHT_CLASS_HALF_VECTOR=2,RT_LIGHT_CLASS_SPECIAL=4,RT_LIGHT_CLASS_CONFLICT=128 };
typedef struct {
    const prog_t *program;
    p_set_rt targets;
    ds_st depth;
    uint32_t reference[2],mask[2],write_mask[2];
    uint64_t textures[128],images[32];
    int disabled,conditional,discard;
} RtLightingScanState;
typedef struct RtLightingClassScan RtLightingClassScan;
// Ordered live draws for compatibility with a proposed merged lighting pass.
typedef struct { uint64_t program;uint32_t mask,reference; } RtLightingDraw;
typedef unsigned (*RtLightingClassify)(void *user,const RtLightingScanState *state);
RtLightingClassScan *rt_lighting_classes_scan(const RtLightingScanState *initial,const uint64_t *handles,int count,
    RtLightingClassify classify,void *user);
const uint32_t *rt_lighting_classes_find(const RtLightingClassScan *scan,const p_set_rt *targets);
int rt_lighting_order_matches(const RtLightingClassScan *scan,const p_set_rt *targets,
    const RtLightingDraw *expected,unsigned count);
void rt_lighting_classes_free(RtLightingClassScan *scan);
// Two faces, each encoded as known value (8 bits), known mask (8 bits).
uint32_t rt_lighting_stencil_write(ds_st depth,const uint32_t reference[2],const uint32_t write_mask[2]);
unsigned rt_lighting_class_resolve(const uint32_t classes[256],uint32_t stencil,unsigned front);
