#include "nla_lod.h"
#include "graphics_quality.h"
#include "cfg.h"
#include "host.h"
#include "nvn_api.h"
#include "platform/platform.h"
#include <stdio.h>
#include <string.h>
#include <stdatomic.h>
#include <math.h>
#include <fenv.h>
#include <stdlib.h>

static atomic_flag lock=ATOMIC_FLAG_INIT;
static FILE *out;
static int initialized;
static int read_at(uint64_t address,void *out,size_t size) {
    return address>=0x10000 && address<RT_ADDRESS_LIMIT && size<=RT_ADDRESS_LIMIT-address && plat_mem_read(address,out,size);
}
static uint64_t pointer(uint64_t address) {
    uint64_t value=0; read_at(address,&value,sizeof value); return value;
}
void rt_nla_lod_observe(Cpu *c,int event) {
    // No game memory or Cpu state is modified. Serialize the optional diagnostic file.
    if (atomic_flag_test_and_set_explicit(&lock,memory_order_acquire)) return;
    if (!initialized) {
        initialized=1;
        const char *path=cfg_get("XCX_NLA_LOD_OBSERVE");
        if (path && *path) out=fopen(path,"wb");
    }
    if (!out) { atomic_flag_clear_explicit(&lock,memory_order_release); return; }
    fenv_t environment; fegetenv(&environment);
    uint64_t owner=c->x[21], table=pointer(owner+0x38);
    unsigned char signature[32];
    if (!read_at(table,signature,sizeof signature)) goto done;
    uint64_t hash=0xcbf29ce484222325ull;
    for (unsigned i=0;i<sizeof signature;i++) hash=(hash^signature[i])*0x100000001b3ull;
    // First LOD record fingerprints identify the three original NLA prop streams.
    // Other maps are not observed, and an unrecognized revision is left alone.
    int stream=hash==0x5febde375ff02fcfull?0:hash==0xa4bf01787bbf7ad5ull?1:hash==0x55e549c4ff28ef56ull?2:-1;
    if (stream<0) goto done;
    uint32_t index=(uint32_t)c->x[19];
    uint64_t instance=c->x[22]+(uint64_t)index*108;
    uint64_t camera=pointer(c->x[29]-0x48);
    float position[3], eye[3], distance_limit=0;
    uint32_t prop=0,model=UINT32_MAX;
    if (!read_at(instance+0x40,position,sizeof position) || !read_at(camera+0x300,eye,sizeof eye) ||
        !read_at(instance+0x5c,&prop,sizeof prop)) goto done;
    if (!read_at(c->x[20],&model,4) || !read_at(c->x[20]-4,&distance_limit,4)) goto done;
    if (!((stream==0 && (prop==15 || prop==18 || prop==19 || prop==20 || prop==21 || prop==23)) || (stream==1 && (prop==0 || prop==18 || prop==19 || prop==20)))) goto done;
    uint64_t frame=__atomic_load_n(&gfx_counters.frames,__ATOMIC_RELAXED);
    // A bounded observer cache affects only logging, never native selection.
    static struct { uint64_t owner,frame; uint32_t index,model; } cache[8192];
    unsigned slot=(unsigned)((owner>>4)^(index*3+event))%8192;
    if (cache[slot].owner==owner && cache[slot].index==index && cache[slot].model==model && frame-cache[slot].frame<120) goto done;
    cache[slot].owner=owner;cache[slot].index=index;cache[slot].model=model;cache[slot].frame=frame;
    float dx=eye[0]-position[0],dy=eye[1]-position[1],dz=eye[2]-position[2];
    fprintf(out,"{\"frame\":%llu,\"event\":%d,\"stream\":%d,\"instance\":%u,\"prop\":%u,\"model\":%u,\"lod\":%u,\"range\":%.9g,\"distance\":%.9g,\"position\":[%.9g,%.9g,%.9g],\"camera\":[%.9g,%.9g,%.9g]}\n",
        (unsigned long long)frame,event,stream,index,prop,model,(unsigned)c->x[28],distance_limit,
        sqrtf(dx*dx+dy*dy+dz*dz),position[0],position[1],position[2],eye[0],eye[1],eye[2]);
    fflush(out);
done:
    fesetenv(&environment);
    atomic_flag_clear_explicit(&lock,memory_order_release);
}

// Applied after the native range load, before its settings offset and comparison.
// Both streamed-prop distance selectors receive the same range. Model residency,
// frustum tests, draw lists, lower-detail levels and final visibility stay native.
void rt_nla_lod_range(Cpu *c,int secondary) {
    if (rt_quality_value(QUALITY_PROP_LOD)) {
        rt_quality_prop_range(c,8);
        return;
    }
    static _Thread_local int configured;
    static _Thread_local float scale;
    if (!configured) {
        fenv_t initial_environment; fegetenv(&initial_environment);
        const char *text=cfg_get("XCX_NLA_BUILDING_LOD_SCALE");
        char *end=NULL;
        scale=text?strtof(text,&end):1.0f;
        if (!text || end==text || *end || !isfinite(scale) || scale<1.0f) scale=1.0f;
        configured=1;
        fesetenv(&initial_environment);
    }
    if (scale==1.0f) return;
    fenv_t environment; fegetenv(&environment);
    uint64_t table=pointer(c->x[21]+0x38),record=c->x[secondary?19:20]-32;
    if (record<table || (record-table)%36) goto finish;
    // Cache only within the current rendered frame. A reloaded stream cannot
    // inherit a classification from a previous frame at a reused address.
    static _Thread_local struct { uint64_t table,frame; int stream; } tables[8];
    uint64_t frame=__atomic_load_n(&gfx_counters.frames,__ATOMIC_RELAXED);
    unsigned slot=(unsigned)(table>>4)%8;
    if (tables[slot].table!=table || tables[slot].frame!=frame) {
        unsigned char signature[32];
        if (!read_at(table,signature,sizeof signature)) goto finish;
        uint64_t hash=0xcbf29ce484222325ull;
        for (unsigned i=0;i<sizeof signature;i++) hash=(hash^signature[i])*0x100000001b3ull;
        tables[slot].table=table; tables[slot].frame=frame;
        tables[slot].stream=hash==0x5febde375ff02fcfull?0:hash==0xa4bf01787bbf7ad5ull?1:-1;
    }
    unsigned index=(unsigned)((record-table)/36);
    int stream=tables[slot].stream;
    // First levels of the identified administrative towers, not all map props.
    int tower=(stream==0 && (index==31 || index==39 || index==42 || index==45 || index==48 || index==53)) ||
              (stream==1 && (index==0 || index==49 || index==51 || index==53));
    if (tower) {
        float range,next;
        memcpy(&range,&c->v[8],sizeof range);
        if (read_at(record+36+28,&next,sizeof next) && range>0.0f && next>range) {
            float extended=fminf(range*scale,next);
            memcpy(&c->v[8],&extended,sizeof extended);
        }
    }
finish:
    fesetenv(&environment);
}
