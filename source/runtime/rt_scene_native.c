// Read-only native prop lifetime observer. It never changes native visibility,
// LOD selection, streaming, game memory or CPU registers. Diagnostic output is
// opt-in; the immutable snapshots will establish the live ray-scene boundary.
#include "graphics_quality.h"
#include "cfg.h"
#include "host.h"
#include "nvn_api.h"
#include "platform/platform.h"
#include "rt_scene_state.h"
#include "rt_prop_cache.h"
#include "rt_native_models.h"
#include "rt_prop_animation.h"
#include "rt_prop_auxiliary.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fenv.h>

typedef struct AnimationModel {
    struct AnimationModel *next;
    uint32_t model;
    RtPropAnimation *animation;
} AnimationModel;
typedef struct Owner {
    struct Owner *next;
    uint64_t address, serial, source, hash, frame;
    unsigned group;
    AnimationModel *animations;
} Owner;
static void clear_animations(Owner *owner) {
    while (owner->animations) {
        AnimationModel *a=owner->animations;owner->animations=a->next;
        rt_prop_animation_free(a->animation);free(a);
    }
}
static PlatMutex mutex=PLAT_MUTEX_INIT;
static Owner *owners;
static uint64_t sequence;
static const char *prefix;
static FILE *events;
static int configured,enabled;
int rt_scene_observer_enabled(void) {
    return __atomic_load_n(&configured,__ATOMIC_ACQUIRE) && enabled;
}

static int read_at(uint64_t address,void *out,size_t size) {
    return address>=0x10000 && address<RT_ADDRESS_LIMIT && size<=RT_ADDRESS_LIMIT-address && plat_mem_read(address,out,size);
}
static uint64_t ptr(uint64_t address) {
    uint64_t value=0;read_at(address,&value,sizeof value);return value;
}
static uint64_t hash_bytes(const void *data,size_t size) {
    uint64_t hash=0xcbf29ce484222325ull;
    for (size_t i=0;i<size;i++) hash=(hash^((const unsigned char*)data)[i])*0x100000001b3ull;
    return hash;
}
// Change detection over whole record arrays, every view of every frame: four 64-bit lanes. Never compared with a
// stored identity; stream() keeps the FNV value the prop cache was built with.
static uint64_t hash_wide(const void *data,size_t size) {
    const unsigned char *p=data;const uint64_t k=0x9e3779b185ebca87ull,m=0xc2b2ae3d27d4eb4full;
    uint64_t h[4]={k+m,m,size,k^size};
    for (;size>=32;size-=32,p+=32) for (int i=0;i<4;i++) {
        uint64_t w;memcpy(&w,p+8*i,8);h[i]+=w*m;h[i]=(h[i]<<31|h[i]>>33)*k;
    }
    uint64_t r=(h[0]<<1|h[0]>>63)+(h[1]<<7|h[1]>>57)+(h[2]<<12|h[2]>>52)+(h[3]<<18|h[3]>>46);
    for (;size;size-=size<8?size:8,p+=8) { uint64_t w=0;memcpy(&w,p,size<8?size:8);r=(r^w*m)*k;r^=r>>29; }
    r^=r>>33;r*=m;return r^r>>29;
}
// The buffers one observation reads the prop table into, kept (the mutex is held): 3.5 MB of fresh pages a call before.
static void *scratch(unsigned which,size_t bytes) {
    static struct { void *data;size_t size; } kept[2];
    if (bytes>kept[which].size || !kept[which].data) {
        size_t size=bytes+bytes/4+4096;void *data=malloc(size);if (!data) return NULL;
        free(kept[which].data);kept[which].data=data;kept[which].size=size;
    }
    return kept[which].data;
}
static int collect_animations(Owner *owner,Cpu *cpu,uint64_t group,uint32_t count,uint32_t offset,
    const unsigned char *records,const uint32_t *models,uint32_t model_count,
    RtSceneAnimation **result,uint32_t *used,uint32_t *capacity) {
    uint32_t n=0;uint64_t states=0,runtime=0;
    if (!models || !model_count) return 1;
    if (!read_at(group+0x88,&n,4)) return 0;
    if (!n) return 1;
    if (!read_at(group+0x58,&states,8) || !read_at(group+0x50,&runtime,8)) return 0;
    uint64_t engine=ptr(owner->address+0x58);
    // Native 0x9feb60..0x9feb94 associates each 16-byte animation state with
    // one 40-byte runtime instance. Enumerate these, not camera draw lists.
    for (uint32_t i=0;i<n;i++) {
        uint64_t state=states+16ull*i,record=ptr(state),bound=0;uint32_t instance=0,prop=0;
        float time;
        if (!read_at(record,&instance,4) || instance>=count ||
            !read_at(runtime+40ull*instance+0x20,&bound,8) || bound!=state || !read_at(state+8,&time,4)) continue;
        memcpy(&prop,records+108ull*instance+92,4);if (prop>=model_count || models[prop]==UINT32_MAX) continue;
        uint32_t model=models[prop];AnimationModel *entry=owner->animations;
        while (entry && entry->model!=model) entry=entry->next;
        if (!entry) {
            RtPropAnimation *animation=rt_prop_animation_copy(engine,model);if (!animation) continue;
            entry=calloc(1,sizeof *entry);if (!entry) { rt_prop_animation_free(animation);return 0; }
            entry->model=model;entry->animation=animation;entry->next=owner->animations;owner->animations=entry;
        }
        size_t bytes=rt_prop_animation_bytes(entry->animation);void *data=malloc(bytes);
        if (!data) return 0;
        if (!rt_prop_animation_evaluate(entry->animation,cpu,time,data,bytes)) { free(data);continue; }
        if (*used==*capacity) {
            uint64_t next_capacity=*capacity?(uint64_t)*capacity*2:16;
            if (next_capacity>UINT32_MAX) next_capacity=UINT32_MAX;
            if (next_capacity<=*capacity || next_capacity>SIZE_MAX/sizeof **result) { free(data);return 0; }
            RtSceneAnimation *next=realloc(*result,(size_t)next_capacity*sizeof **result);
            if (!next) { free(data);return 0; }
            *result=next;*capacity=(uint32_t)next_capacity;
        }
        (*result)[(*used)++]=(RtSceneAnimation){offset+instance,model,bytes,data};
    }
    return 1;
}
static int stream(uint64_t owner,uint32_t *group,uint32_t *expected) {
    unsigned char bytes[32];
    if (!read_at(ptr(owner+0x38),bytes,sizeof bytes)) return 0;
    uint64_t hash=hash_bytes(bytes,sizeof bytes);
    const RtPropCache *cache=rt_prop_cache_get();
    if (cache) {
        uint32_t source_group;
        if (read_at(owner+0x70,&source_group,sizeof source_group) &&
            rt_prop_cache_group(cache,source_group,hash,group,expected)) return 1;
    }
    // Native ownership, models and resident placements do not depend on an
    // exported NLA cache. Unknown groups remain available to native mesh
    // recipes, but never index the unrelated static-cache group array.
    if (cfg_bool("XCX_RT_HYBRID")) {
        *group=UINT32_MAX;*expected=UINT32_MAX;return 1;
    }
    // Preserve diagnostic-only operation without an asset cache. These are the
    // three archived identities already matched to live native records.
    *expected=hash==0x5febde375ff02fcfull?186:hash==0xa4bf01787bbf7ad5ull?2358:2379;
    if (hash==0x5febde375ff02fcfull) *group=0;
    else if (hash==0xa4bf01787bbf7ad5ull) *group=1;
    else if (hash==0x55e549c4ff28ef56ull) *group=2;
    else return 0;
    return 1;
}
static int auxiliary_read(void *user,uint64_t address,void *data,size_t bytes) {
    (void)user;return read_at(address,data,bytes);
}
static int collect_auxiliary(Owner *owner,Cpu *cpu,uint64_t group,uint32_t count,uint32_t offset,
    const unsigned char *records,const uint32_t *models,uint32_t model_count,
    RtSceneAnimation **result,uint32_t *used,uint32_t *capacity) {
    if (!models || !model_count) return 1;
    uint64_t engine=ptr(owner->address+0x58),table=ptr(engine+0x178),runtime=ptr(group+0x50);
    uint8_t flags=0;
    // 0x96fd74 returns this renderer; 0x9f9360 reads its +0x883 byte.
    if (!count) return 1;
    if (!table || !read_at(ptr(UINT64_C(0x70027681e0))+0x883,&flags,1)) return 0;
    for (uint32_t i=0;i<count;i++) {
        uint32_t prop;memcpy(&prop,records+108ull*i+92,4);
        if (prop>=model_count || models[prop]==UINT32_MAX) continue;
        uint64_t model=table+68ull*models[prop];int16_t channels=0;
        if (!read_at(model+0x28,&channels,2)) return 0;
        if (channels<=0) continue;
        if (!runtime) return 0;
        unsigned char output[160];uint32_t produced=0;uint64_t fault=0;
        if (!rt_prop_auxiliary_evaluate(cpu,auxiliary_read,NULL,cpu->x[26],engine,model,
            runtime+40ull*i,flags,output,sizeof output,&produced,&fault)) continue;
        size_t bytes=16u*produced;void *data=malloc(bytes);if (!data) return 0;
        memcpy(data,output,bytes);
        if (*used==*capacity) {
            uint64_t n=*capacity?(uint64_t)*capacity*2:16;
            if (n>UINT32_MAX) n=UINT32_MAX;
            if (n<=*capacity || n>SIZE_MAX/sizeof **result) { free(data);return 0; }
            void *next=realloc(*result,(size_t)n*sizeof **result);
            if (!next) { free(data);return 0; }
            *result=next;*capacity=(uint32_t)n;
        }
        (*result)[(*used)++]=(RtSceneAnimation){offset+i,models[prop],bytes,data,1};
    }
    return 1;
}
// A streamed group has its own animation switch context. Scene switches belong
// to the owner. These are the original activation inputs, not camera culling.
static int collect_group(uint64_t address,uint64_t instance_group,uint32_t count,
                         unsigned char *records,unsigned char *switches,unsigned *rejected) {
    if (!count) return 1;
    if (!read_at(ptr(instance_group+8),records,(size_t)count*108)) return 0;
    uint32_t scene_bits[2048],animation_bits[2048];
    unsigned max_scene=0,max_animation=0;
    for (uint32_t i=0;i<count;i++) {
        uint16_t id,animation;
        memcpy(&id,records+(size_t)i*108+0x62,2);
        memcpy(&animation,records+(size_t)i*108+0x66,2);
        if (id>max_scene) max_scene=id;
        if (animation>max_animation) max_animation=animation;
    }
    if (max_scene && !read_at(ptr(address+0x40),scene_bits,((max_scene>>5)+1)*4)) return 0;
    if (max_animation && !read_at(ptr(ptr(instance_group+0x48)+0x18),animation_bits,(((max_animation-1)>>5)+1)*4)) return 0;
    unsigned char special=0;float centre[4]={0};
    if (!read_at(ptr(0x70027681e0ull)+0x99b,&special,1)) return 0;
    if (special) {
        if (!read_at(0x70017eb9b0ull,centre,sizeof centre)) return 0;
        uint32_t z=0x45c53db1;memcpy(centre+2,&z,4);
    }
    for (uint32_t i=0;i<count;i++) {
        uint16_t id,animation;
        memcpy(&id,records+(size_t)i*108+0x62,2);
        memcpy(&animation,records+(size_t)i*108+0x66,2);
        if (id) switches[2*(size_t)i]=(scene_bits[id>>5]>>(id&31))&1;
        if (animation) switches[2*(size_t)i+1]=(animation_bits[(animation-1)>>5]>>((animation-1)&31))&1;
        if (special) {
            float position[3];memcpy(position,records+(size_t)i*108+0x4c,sizeof position);
            float x=position[0]-centre[0],y=position[1]-centre[1],z=position[2]-centre[2];
            if (x*x+y*y+z*z<=40000.0f) switches[2*(size_t)i+1]=1;
        }
        *rejected+=switches[2*(size_t)i] || switches[2*(size_t)i+1];
    }
    return 1;
}
void rt_scene_native(Cpu *c,int event) {
    // Initialization uses the lock; after that disabled calls return immediately.
    if (__atomic_load_n(&configured,__ATOMIC_ACQUIRE) && !enabled) return;
    plat_mutex_lock(&mutex);
    if (!configured) {
        prefix=cfg_get("XCX_RT_SCENE_OBSERVE");
        if (prefix && !*prefix) prefix=NULL;
        if (prefix) {
            char path[1024];int n=snprintf(path,sizeof path,"%s-events.jsonl",prefix);
            if (n>0 && (size_t)n<sizeof path) events=fopen(path,"wb");
            if (!events) prefix=NULL;
        }
        const char *cache=cfg_get("XCX_RT_PROP_CACHE");
        enabled=prefix || (cache && *cache) || cfg_bool("XCX_RT_HYBRID");
        __atomic_store_n(&configured,1,__ATOMIC_RELEASE);
    }
    if (!enabled) { plat_mutex_unlock(&mutex);return; }
    fenv_t environment;fegetenv(&environment);
    uint64_t address=(event==0 || event==2)?c->x[19]:c->x[0];
    uint64_t frame=__atomic_load_n(&gfx_counters.frames,__ATOMIC_RELAXED);
    Owner **slot=&owners;while (*slot && (*slot)->address!=address) slot=&(*slot)->next;
    if (event==1 || event==3) {
        rt_scene_remove(address);
        if (*slot) {
            Owner *old=*slot;
            if (events) fprintf(events,"{\"event\":\"%s\",\"frame\":%llu,\"owner\":%llu,\"serial\":%llu,\"group\":%u}\n",
                event==1?"destroy":"reset",(unsigned long long)frame,(unsigned long long)address,(unsigned long long)old->serial,old->group);
            *slot=old->next;clear_animations(old);free(old);if (events) fflush(events);
        }
        goto done;
    }
    uint32_t expected=0,group=UINT32_MAX;if (!stream(address,&group,&expected)) {
        rt_scene_remove(address);
        if (*slot) (*slot)->hash=0;
        goto done;
    }
    uint64_t source=ptr(address+0x20);
    if (!*slot) {
        *slot=calloc(1,sizeof **slot);if (!*slot) goto done;
        (*slot)->address=address;(*slot)->serial=++sequence;(*slot)->group=(unsigned)group;
        if (events) fprintf(events,"{\"event\":\"register\",\"frame\":%llu,\"owner\":%llu,\"serial\":%llu,\"group\":%d,\"site\":%d}\n",
            (unsigned long long)frame,(unsigned long long)address,(unsigned long long)(*slot)->serial,group,event);
    }
    Owner *owner=*slot;
    if (owner->source && (owner->source!=source || owner->group!=(unsigned)group)) {
        rt_scene_remove(address);
        clear_animations(owner);
        owner->serial=++sequence;owner->hash=0;
        if (events) fprintf(events,"{\"event\":\"reload\",\"frame\":%llu,\"owner\":%llu,\"serial\":%llu,\"group\":%d}\n",
            (unsigned long long)frame,(unsigned long long)address,(unsigned long long)owner->serial,group);
    }
    owner->source=source;owner->group=(unsigned)group;
    if (event!=2) { if (events) fflush(events);goto done; }
    // Native 0x9f7fdc compares owner->map record part with the render context
    // part before 0x9fa110's traversal. Observe both; do not infer activation.
    uint16_t part=0,view_part=0;
    uint64_t group_table=ptr(address+0x118),table=ptr(address+0x28);
    uint32_t groups=0,extra_capacity=0,base_count=0,count=0;
    if (!read_at(ptr(address+0x18)+0x26,&part,2) || !read_at(c->x[26]+0x970,&view_part,2) ||
        !read_at(address+0x138,&groups,4) || !read_at(source+0x3c,&extra_capacity,4) ||
        !groups || (uint64_t)groups>(uint64_t)extra_capacity+1) {
        rt_scene_remove(address);owner->hash=0;goto done;
    }
    // 0x9f7130 allocates source->extraCount+1 native groups. 0x9f9e00
    // appends resident placement chunks; 0x9fa0b0 removes unloaded chunks.
    // Follow that list directly, including groups outside the camera frustum.
    size_t list_bytes;
    if (__builtin_mul_overflow((size_t)groups,sizeof(uint64_t),&list_bytes)) {
        rt_scene_remove(address);owner->hash=0;goto done;
    }
    uint64_t *native_groups=malloc(list_bytes);
    uint32_t *counts=calloc(groups,sizeof *counts);
    int ok=native_groups && counts && read_at(group_table,native_groups,list_bytes);
    for (uint32_t g=0;ok && g<groups;g++) {
        ok=read_at(native_groups[g]+0x84,counts+g,4) && counts[g]<=UINT32_MAX-count;
        if (ok) count+=counts[g];
    }
    if (ok) { base_count=counts[0];ok=expected==UINT32_MAX || base_count==expected; }
    size_t bytes=0,switch_bytes=0;
    ok=ok && !__builtin_mul_overflow((size_t)count,108u,&bytes) &&
        !__builtin_mul_overflow((size_t)count,2u,&switch_bytes);
    unsigned char *records=ok?scratch(0,bytes):NULL;
    unsigned char *switches=ok?scratch(1,switch_bytes):NULL;
    ok=ok && records && switches;
    if (ok) memset(switches,0,switch_bytes);
    static uint64_t seen_frame,seen_calls,seen_repeats,seen_records,seen_owner[64];static unsigned seen_n;
    if (seen_frame!=frame) {
        if (frame/600!=seen_frame/600) {
            rt_log("rt prop table: %llu observations, %llu of an owner already read in the frame, %llu records, in the last frames up to %llu",
                (unsigned long long)seen_calls,(unsigned long long)seen_repeats,(unsigned long long)seen_records,(unsigned long long)frame);
            seen_calls=seen_repeats=seen_records=0;
        }
        seen_frame=frame;seen_n=0;
    }
    unsigned seen_at=0;while (seen_at<seen_n && seen_owner[seen_at]!=address) seen_at++;
    seen_calls++;seen_records+=count;if (seen_at<seen_n) seen_repeats++;else if (seen_n<64) seen_owner[seen_n++]=address;
    unsigned rejected=0;uint32_t offset=0;
    for (uint32_t g=0;ok && g<groups;g++) {
        ok=collect_group(address,native_groups[g],counts[g],records+(size_t)offset*108,
                         switches+(size_t)offset*2,&rejected);
        offset+=counts[g];
    }
    uint64_t data=ok?ptr(native_groups[0]+8):0;
    uint32_t model_count=0;uint32_t *models=ok && cfg_bool("XCX_RT_HYBRID")?rt_native_prop_models(address,&model_count):NULL;
    uint32_t *model_flags=models?rt_native_prop_flags(address,models,model_count):NULL;
    uint16_t *auxiliary_channels=models?rt_native_prop_auxiliary(address,models,model_count):NULL;
    if (models && model_count && (!model_flags || !auxiliary_channels)) ok=0;
    RtSceneAnimation *animations=NULL;uint32_t animation_count=0,animation_capacity=0;offset=0;
    for (uint32_t g=0;ok && g<groups;g++) {
        ok=collect_animations(owner,c,native_groups[g],counts[g],offset,records+108ull*offset,
            models,model_count,&animations,&animation_count,&animation_capacity);
        if (ok) ok=collect_auxiliary(owner,c,native_groups[g],counts[g],offset,records+108ull*offset,
            models,model_count,&animations,&animation_count,&animation_capacity);
        offset+=counts[g];
    }
    free(native_groups);free(counts);
    uint64_t engine=ptr(address+0x58);
    uint64_t hash=ok ? hash_wide(records,bytes)^hash_wide(switches,switch_bytes)^((uint64_t)part<<32)^view_part^base_count^engine : 0;
    if (models) hash^=hash_wide(models,(size_t)model_count*4);
    if (model_flags) hash=(hash^hash_wide(model_flags,(size_t)model_count*4))*0x100000001b3ull;
    if (auxiliary_channels) hash=(hash^hash_wide(auxiliary_channels,(size_t)model_count*2))*0x100000001b3ull;
    for (uint32_t i=0;i<animation_count;i++) hash=(hash^hash_wide(animations[i].data,animations[i].size)^animations[i].instance^((uint64_t)animations[i].kind<<32))*0x100000001b3ull;
    if (!ok) { rt_scene_remove(address);owner->hash=0; }
    if (ok && hash!=owner->hash && !rt_scene_publish_animated_models(address,owner->serial,(uint32_t)group,part,view_part,base_count,count,records,switches,models,model_count,model_flags,auxiliary_channels,animations,animation_count,engine,0)) {
        rt_scene_remove(address);owner->hash=0;ok=0;
        if (events) {
            fprintf(events,"{\"event\":\"snapshot_failed\",\"group\":%d,\"frame\":%llu}\n",group,(unsigned long long)frame);
            fflush(events);
        }
    }
    if (events && ok && (hash!=owner->hash || frame-owner->frame>=120)) {
        fprintf(events,"{\"event\":\"observe\",\"frame\":%llu,\"owner\":%llu,\"serial\":%llu,\"group\":%d,\"part\":%u,\"view_part\":%u,\"count\":%u,\"extra_groups\":%u,\"switch_rejected\":%u,\"hash\":\"%016llx\",\"changed\":%s}\n",
            (unsigned long long)frame,(unsigned long long)address,(unsigned long long)owner->serial,group,part,view_part,count,groups?groups-1:0,rejected,
            (unsigned long long)hash,hash!=owner->hash?"true":"false");
        if (hash!=owner->hash) {
            char path[1024];int n=snprintf(path,sizeof path,"%s-%llu-%llu.bin",prefix,(unsigned long long)owner->serial,(unsigned long long)frame);
            FILE *out=n>0 && (size_t)n<sizeof path?fopen(path,"wb"):NULL;
            if (out) {
                // Version 2 includes all resident groups; base count and group count follow.
                const uint64_t header[]={0x32504f5250545258ull,address,owner->serial,frame,(uint64_t)group,count,part,view_part,source,table,data,base_count,groups};
                fwrite(header,sizeof header,1,out);fwrite(records,bytes,1,out);fwrite(switches,switch_bytes,1,out);fclose(out);
            }
        }
        owner->frame=frame;fflush(events);
    }
    if (ok) owner->hash=hash;
    for (uint32_t i=0;i<animation_count;i++) free((void*)animations[i].data);
    free(animations);free(models);free(model_flags);free(auxiliary_channels);
done:
    fesetenv(&environment);
    plat_mutex_unlock(&mutex);
}
