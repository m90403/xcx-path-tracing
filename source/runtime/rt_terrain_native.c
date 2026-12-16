// Read-only terrain residency bridge. Camera draw lists and the distance fade
// byte are deliberately not identities or lifetimes for the ray scene.
#include "graphics_quality.h"
#include "rt_scene_state.h"
#include "rt_prop_cache.h"
#include "host.h"
#include "cfg.h"
#include "platform/platform.h"
#include <stdlib.h>
#include <string.h>
#include <fenv.h>

typedef struct TerrainOwner {
    struct TerrainOwner *next;
    uint64_t address,source,generation;
} TerrainOwner;
static TerrainOwner *owners;
static uint64_t serial;
static PlatMutex lock=PLAT_MUTEX_INIT;
static int read_at(uint64_t a,void *p,size_t n) {
    return a>=0x10000 && a<RT_ADDRESS_LIMIT && n<=RT_ADDRESS_LIMIT-a && plat_mem_read(a,p,n);
}
static uint64_t pointer(uint64_t a) { uint64_t p=0;read_at(a,&p,8);return p; }
static int bit(uint64_t a,uint32_t i,int *value) {
    uint32_t w;
    if (!read_at(a+4ull*(i>>5),&w,4)) return 0;
    *value=(w>>(i&31))&1;return 1;
}
void rt_terrain_native(Cpu *c,int event) {
    // The common cache loader is nonblocking and the normal build has no path.
    const RtPropCache *cache=rt_prop_cache_get();
    int hybrid=cfg_bool("XCX_RT_HYBRID");
    if (!cache && !hybrid) return;
    uint64_t address=event?c->x[19]:c->x[0];
    plat_mutex_lock(&lock);
    TerrainOwner **slot=&owners;
    while (*slot && (*slot)->address!=address) slot=&(*slot)->next;
    if (!event) {
        rt_scene_remove(address);
        if (*slot) { TerrainOwner *old=*slot;*slot=old->next;free(old); }
        plat_mutex_unlock(&lock);return;
    }
    fenv_t environment;fegetenv(&environment);
    unsigned char signature[32];uint32_t source_group,model_count,vertex_groups;
    uint32_t cache_group,expected;uint16_t part,view_part,scene_id;int16_t resident_count;
    uint64_t source=pointer(address+0x20),table=pointer(address+0x50);
    uint64_t engine=pointer(address+0x68),manager=c->x[22],record=pointer(address+0x18);
    uint64_t resource=pointer(address+0x170);unsigned char ready=0;
    int ok=source && engine && read_at(resource+0x1c,&ready,1) && (ready&2) &&
        read_at(table,signature,32) && read_at(address+0x80,&source_group,4) &&
        !(source_group&0x80000000u) && read_at(table+4,&vertex_groups,4) &&
        read_at(table+12,&model_count,4) && read_at(address+0x16e,&resident_count,2) &&
        resident_count>0 && vertex_groups<=(uint32_t)resident_count &&
        read_at(record+0x26,&part,2) && read_at(manager+0x970,&view_part,2) &&
        read_at(record+0x24,&scene_id,2);
    uint64_t hash=0xcbf29ce484222325ull;
    if (ok) for (unsigned i=0;i<32;i++) hash=(hash^signature[i])*0x100000001b3ull;
    if (ok && (!cache || !rt_prop_cache_group(cache,source_group|0x80000000u,hash,&cache_group,&expected) || expected!=model_count)) {
        if (hybrid) cache_group=UINT32_MAX;
        else ok=0;
    }
    if (!ok) { rt_scene_remove(address);goto done; }
    if (!*slot) { *slot=calloc(1,sizeof **slot);if (!*slot) goto done;(*slot)->address=address; }
    if ((*slot)->source!=source || !(*slot)->generation) {
        (*slot)->source=source;(*slot)->generation=++serial;
    }
    size_t bytes;
    if (__builtin_mul_overflow((size_t)model_count,108u,&bytes)) { rt_scene_remove(address);goto done; }
    unsigned char *records=calloc(bytes?bytes:1,1),*switches=calloc(model_count?model_count:1,2);
    uint32_t *model_ids=malloc((size_t)model_count*sizeof *model_ids);
    ok=records && switches && model_ids;
    int world_excluded=0;
    // 0x9f2ad8: map record scene switch, independent of frustum/radius.
    if (ok && scene_id) ok=bit(pointer(manager+0x968),scene_id,&world_excluded);
    uint64_t mapping=pointer(address+0x58),resident=pointer(address+0x78);
    uint64_t loaded=pointer(address+0xe8),models=pointer(engine+0x178);
    uint64_t scene_bits=pointer(address+0x110);
    uint32_t model_offset=0,native_models=0;
    ok=ok && read_at(source+12,&model_offset,4) &&
        read_at(source+model_offset+28,&native_models,4) && native_models==model_count;
    for (uint32_t i=0;ok && i<model_count;i++) {
        model_ids[i]=i;
        uint16_t group;unsigned char flags;int active=0,excluded=world_excluded;
        ok=read_at(mapping+2ull*i,&group,2) && group<(uint32_t)resident_count &&
            bit(loaded,group,&active) && read_at(models+68ull*i+8,&flags,1);
        // 0x9f3e40..0x9f3e60: model scene-switch exclusion, not visibility.
        if (ok && (flags&16)) {
            uint16_t id;int off;
            ok=read_at(models+68ull*i+0x2e,&id,2) && bit(scene_bits,id,&off);
            if (ok) excluded|=off;
        }
        if (ok && active) {
            uint64_t stream=pointer(resident+24ull*group),vertices=pointer(resident+24ull*group+8);
            unsigned char state=0;
            ok=stream && vertices && read_at(stream+0x1c,&state,1);
            active=ok && (state&2);
        }
        unsigned char *p=records+108ull*i;float one=1;
        for (unsigned k=0;k<4;k++) memcpy(p+k*20,&one,4);
        memcpy(p+92,&i,4);switches[2ull*i]=(unsigned char)!!excluded;
        switches[2ull*i+1]=(unsigned char)!active;
    }
    if (!ok || !rt_scene_publish_animated_models(address,(*slot)->generation,cache_group,part,view_part,
        model_count,model_count,records,switches,model_ids,model_count,NULL,NULL,NULL,0,engine,1))
        rt_scene_remove(address);
    free(records);free(switches);free(model_ids);
done:
    fesetenv(&environment);plat_mutex_unlock(&lock);
}
