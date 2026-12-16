#pragma once
#include "rt_hybrid_scene.h"
#include "rt_scene_state.h"
#include <math.h>
#include <string.h>
#include <stdlib.h>

// Original pre-tile point/spot records (0xa0b630/0xa0bab0). Their source
// positions and directions are world-space; screen-space copies are separate.
static inline int rt_native_light_world(const float *record,size_t bytes,int spot,RtHybridLight *out) {
    if (!record || !out || bytes<(spot?0xd4u:0xb0u)) return 0;
    RtHybridLight next={0};const float *rgb=record+(spot?0xb0:0x90)/4;
    memcpy(next.position,record+0x70/4,12);next.position[3]=spot?4:3;
    for (unsigned i=0;i<3;i++) next.radiance[i]=rgb[i]*.5f;
    next.radiance[3]=((rgb[0]+rgb[1])+rgb[2])*0.16666699945926666259765625f*record[(spot?0xd0:0xac)/4];
    next.cone[0]=1/record[(spot?0xc0:0x9c)/4];next.cone[1]=record[(spot?0xc4:0xa0)/4];
    if (spot) {
        const float *d=record+0x90/4;float length=sqrtf(d[0]*d[0]+d[1]*d[1]+d[2]*d[2]);
        if (!(length>0)) return 0;
        for (unsigned i=0;i<3;i++) next.direction[i]=-d[i]/length;
        next.cone[2]=cosf(record[0xbc/4]*.5f);next.cone[3]=1/(1-next.cone[2]);
    }
    const float *values=(const float*)&next;
    for (unsigned i=0;i<sizeof next/sizeof(float);i++) if (!isfinite(values[i])) return 0;
    *out=next;return 1;
}
static inline int rt_native_light_view_matches(const float view[16],const float camera[14][4]) {
    for (unsigned r=0;r<3;r++) for (unsigned c=0;c<4;c++) {
        float a=view[c*4+r],b=camera[r][c];
        if (!isfinite(a) || !isfinite(b) || fabsf(a-b)>1e-5f*(1+fabsf(b))) return 0;
    }
    return 1;
}

// Match two encodings of the same submitted light, excluding the wrap-light
// parameter which is supplied by the final lighting pass. Preserve duplicate
// lights as a multiset rather than collapsing distinct coincident emitters.
static inline int rt_native_light_equivalent(const RtHybridLight *a,const RtHybridLight *b) {
    const float *x=(const float*)a,*y=(const float*)b;
    for (unsigned i=0;i<sizeof *a/sizeof(float);i++) {
        if (i==11) continue;
        if (!isfinite(x[i]) || !isfinite(y[i]) || fabsf(x[i]-y[i])>1e-5f*(1+fmaxf(fabsf(x[i]),fabsf(y[i])))) return 0;
    }
    return 1;
}
static inline RtHybridLight *rt_native_lights_gather(const RtSceneSnapshot *scene,const float camera[14][4],
    const RtHybridLight *raster,uint32_t raster_count,uint32_t *count,int *independent) {
    size_t native_count=0;int complete=1,matched=0;
    if (scene) for (uint32_t i=0;i<scene->light_group_count;i++) {
        const RtSceneLightGroup *g=scene->light_groups+i;
        if (!rt_native_light_view_matches(g->view,camera)) continue;
        matched=1;complete&=g->complete!=0;
        if (g->count>SIZE_MAX-native_count) return NULL;
        native_count+=g->count;
    }
    int supplement=!matched || !complete;
    size_t capacity=native_count+(supplement?(size_t)raster_count:0);
    if (capacity<native_count || capacity>UINT32_MAX-2 || capacity+2>SIZE_MAX/sizeof(RtHybridLight)) return NULL;
    RtHybridLight *out=calloc(capacity+2,sizeof *out);if (!out) return NULL;
    uint8_t *used=supplement && native_count?calloc(native_count,1):NULL;
    if (supplement && native_count && !used) { free(out);return NULL; }
    uint32_t at=2;
    if (scene) for (uint32_t i=0;i<scene->light_group_count;i++) {
        const RtSceneLightGroup *g=scene->light_groups+i;
        if (!rt_native_light_view_matches(g->view,camera)) continue;
        for (uint32_t j=0;j<g->count;j++,at++) {
            out[at]=g->lights[j];
            for (unsigned r=0;r<3;r++) out[at].position[r]=(float)((double)out[at].position[r]-(double)camera[11+r][3]);
        }
    }
    if (supplement) for (uint32_t i=0;i<raster_count;i++) {
        size_t j=0;
        for (;j<native_count;j++) if (!used[j] && rt_native_light_equivalent(out+2+j,raster+i)) { used[j]=1;break; }
        if (j==native_count) out[at++]=raster[i];
    }
    free(used);*count=at;*independent=matched;return out;
}

// Observed original deferred local-light programs: one/two point lights and
// one through four spotlights. Uniform arrays begin after eight common rows.
static inline uint32_t rt_native_light_layout(uint64_t shader,int *spot) {
    *spot=0;
    switch (shader) {
    case UINT64_C(0x775293251b07d3ca): return 1;
    case UINT64_C(0xe0f33fbc58fd6c26): return 2;
    case UINT64_C(0x3203a93915f97012): *spot=1;return 1;
    case UINT64_C(0xaf8762edf550a055): *spot=1;return 2;
    case UINT64_C(0x328e7dcc1f1fa64a): *spot=1;return 3;
    case UINT64_C(0xde0070ea42bf0fda): *spot=1;return 4;
    default:return 0;
    }
}
static inline uint32_t rt_native_lights_decode(uint64_t shader,const void *data,size_t bytes,
    const float world[3][4],RtHybridLight out[4]) {
    int spot;uint32_t count=rt_native_light_layout(shader,&spot);
    if (!count || !data || bytes<(8+(spot?4:3)*count)*16u) return 0;
    const float (*rows)[4]=data;RtHybridLight next[4]={0};
    for (uint32_t i=0;i<count;i++) {
        RtHybridLight *l=next+i;l->position[3]=spot?4:3;
        memcpy(l->radiance,rows[8+i],16);memcpy(l->cone,rows[8+2*count+i],16);
        if (!spot) l->cone[2]=l->cone[3]=0; // Unused padding in point-light batches.
        for (unsigned r=0;r<3;r++) for (unsigned k=0;k<3;k++) {
            l->position[r]+=world[r][k]*rows[8+count+i][k];
            if (spot) l->direction[r]+=world[r][k]*rows[8+3*count+i][k];
        }
        // Native wrap-light minimum; direction.xyz points towards the light.
        l->direction[3]=rows[7][2];
        for (unsigned k=0;k<4;k++) if (!isfinite(l->position[k]) || !isfinite(l->radiance[k]) ||
            !isfinite(l->direction[k]) || !isfinite(l->cone[k])) return 0;
    }
    memcpy(out,next,count*sizeof *out);return count;
}
