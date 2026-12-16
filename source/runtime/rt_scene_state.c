#include "rt_scene_state.h"
#include "platform/platform.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "nvn_hmap.h"

typedef struct Entry { struct Entry *next; RtSceneChunk *chunk; } Entry;
static Entry *entries;
static nvn_hmap entry_by_owner={.klen=8};   // owner -> Entry, beside the ordered list (under lock)
static uint64_t revision;
static uint64_t identity_epoch=1;   // moves when an owner appears, leaves or changes generation
uint64_t rt_scene_identity_epoch(void) { return __atomic_load_n(&identity_epoch,__ATOMIC_ACQUIRE); }
static void identity_changed(void) { __atomic_add_fetch(&identity_epoch,1,__ATOMIC_ACQ_REL); }
static Entry *entry_of(uint64_t owner) { return nvn_hm_get(&entry_by_owner,&owner); }
static PlatMutex lock=PLAT_MUTEX_INIT;
static _Thread_local const RtSceneSnapshot *replaying;
typedef struct LightGroup {
    struct LightGroup *next;
    uint64_t manager;
    uint32_t view,capacity,active;
    RtSceneLightGroup data;
    nvn_hmap owners;
} LightGroup;
static LightGroup *light_groups;
static void free_light_group(LightGroup *g) {
    free(g->data.lights);free(g->owners.keys);free(g->owners.vals);free(g);
}
void rt_scene_lights_forget(uint64_t manager) {
    plat_mutex_lock(&lock);LightGroup **slot=&light_groups;
    while (*slot) {
        LightGroup *g=*slot;
        if (g->manager==manager) { *slot=g->next;free_light_group(g); }else slot=&g->next;
    }
    plat_mutex_unlock(&lock);
}

void rt_scene_lights_remove(uint64_t manager) {
    plat_mutex_lock(&lock);
    for (LightGroup *g=light_groups;g;g=g->next) if (g->manager==manager) {
        g->active=0;g->data.count=0;nvn_hm_clear(&g->owners,NULL);
    }
    plat_mutex_unlock(&lock);
}
void rt_scene_lights_begin(uint64_t manager,uint32_t view,const float matrix[16]) {
    plat_mutex_lock(&lock);
    LightGroup *g=light_groups;
    while (g && (g->manager!=manager || g->view!=view)) g=g->next;
    if (!g) {
        g=calloc(1,sizeof *g);
        if (g) { g->manager=manager;g->view=view;g->next=light_groups;light_groups=g;nvn_hm_init(&g->owners,8); }
    }
    if (g) {
        g->active=1;g->data.count=0;g->data.complete=matrix!=NULL;
        if (matrix) memcpy(g->data.view,matrix,64);else memset(g->data.view,0,64);
        nvn_hm_clear(&g->owners,NULL);
    }
    plat_mutex_unlock(&lock);
}
void rt_scene_light_publish(uint64_t manager,uint32_t view,uint64_t owner,const RtHybridLight *light) {
    plat_mutex_lock(&lock);
    for (LightGroup *g=light_groups;g;g=g->next) if (g->active && g->manager==manager && g->view==view) {
        if (!light) { g->data.complete=0;break; }
        uintptr_t index=(uintptr_t)nvn_hm_get(&g->owners,&owner);
        if (!index) {
            if (g->data.count==g->capacity) {
                size_t capacity=g->capacity?(size_t)g->capacity*2:32;
                void *grown=capacity<=UINT32_MAX && capacity<=SIZE_MAX/sizeof *light?
                    realloc(g->data.lights,capacity*sizeof *light):NULL;
                if (!grown) { g->data.complete=0;break; }
                g->data.lights=grown;g->capacity=(uint32_t)capacity;
            }
            index=++g->data.count;nvn_hm_put(&g->owners,&owner,(void*)index);
        }
        g->data.lights[index-1]=*light;break;
    }
    plat_mutex_unlock(&lock);
}

const RtSceneSnapshot *rt_scene_replaying(void) { return replaying; }
const RtSceneSnapshot *rt_scene_replay_set(const RtSceneSnapshot *snapshot) {
    const RtSceneSnapshot *old=replaying;replaying=snapshot;return old;
}

static void drop(RtSceneChunk *chunk) {
    if (__atomic_sub_fetch(&chunk->references,1,__ATOMIC_ACQ_REL)==0) {
        for (uint32_t i=0;i<chunk->buffer_count;i++) free((void*)chunk->buffers[i].data);
        for (uint32_t i=0;i<chunk->animation_count;i++) free((void*)chunk->animations[i].data);
        free(chunk->animations);free(chunk->buffers);free(chunk->meshes);free(chunk);
    }
}

// A holder beside the snapshots: the ray scene keeps the chunks it was built from while a newer snapshot waits.
void rt_scene_chunk_retain(const RtSceneChunk *chunk) { if (chunk) __atomic_add_fetch(&((RtSceneChunk*)chunk)->references,1,__ATOMIC_ACQ_REL); }
void rt_scene_chunk_release(const RtSceneChunk *chunk) { if (chunk) drop((RtSceneChunk*)chunk); }

static int same(const RtSceneChunk *a,const RtSceneChunk *b) {
    if (a->animation_count!=b->animation_count) return 0;
    for (uint32_t i=0;i<a->animation_count;i++) {
        const RtSceneAnimation *x=a->animations+i,*y=b->animations+i;
        if (x->instance!=y->instance || x->model!=y->model || x->kind!=y->kind || x->size!=y->size || memcmp(x->data,y->data,x->size)) return 0;
    }
    if (a->mesh_count!=b->mesh_count || (a->mesh_count && memcmp(a->meshes,b->meshes,(size_t)a->mesh_count*sizeof *a->meshes))) return 0;
    if (a->buffer_count!=b->buffer_count) return 0;
    for (uint32_t i=0;i<a->buffer_count;i++) {
        const RtSceneBuffer *x=a->buffers+i,*y=b->buffers+i;
        if (x->owner!=y->owner || x->generation!=y->generation || x->size!=y->size || memcmp(x->data,y->data,x->size)) return 0;
    }
    return a->owner==b->owner && a->generation==b->generation && a->group==b->group &&
        a->engine==b->engine && a->native_kind==b->native_kind &&
        a->count==b->count && a->base_count==b->base_count && a->part==b->part && a->view_part==b->view_part &&
        !memcmp(a->placements,b->placements,(size_t)a->count*sizeof *a->placements);
}

static int publish(RtSceneChunk *chunk) {
    plat_mutex_lock(&lock);
    Entry *entry=entry_of(chunk->owner);
    if (entry && same(entry->chunk,chunk)) { plat_mutex_unlock(&lock);drop(chunk);return 1; }
    if (!entry) {
        entry=calloc(1,sizeof *entry);
        if (!entry) { plat_mutex_unlock(&lock);drop(chunk);return 0; }
        Entry **slot=&entries;while (*slot) slot=&(*slot)->next;
        *slot=entry;nvn_hm_put(&entry_by_owner,&chunk->owner,entry);identity_changed();
    } else {
        if (entry->chunk->generation!=chunk->generation) identity_changed();
        drop(entry->chunk);
    }
    static uint64_t serial;chunk->serial=++serial;
    entry->chunk=chunk;revision++;
    plat_mutex_unlock(&lock);return 1;
}

int rt_scene_publish_object_meshes(uint64_t owner,uint64_t generation,const float world[16],
    const RtSceneBuffer *buffers,uint32_t count,const RtSceneMesh *meshes,uint32_t mesh_count) {
    if (!owner || !generation || !world || (count && !buffers) || (mesh_count && !meshes)) return 0;
    for (unsigned i=0;i<16;i++) if (!isfinite(world[i])) return 0;
    if (world[3]!=0 || world[7]!=0 || world[11]!=0 || world[15]!=1) return 0;
    for (uint32_t i=0;i<mesh_count;i++) {
        const float *w=meshes[i].world;
        for (unsigned j=0;j<16;j++) if (!isfinite(w[j])) return 0;
        if (w[3]!=0 || w[7]!=0 || w[11]!=0 || w[15]!=1 || !isfinite(meshes[i].opacity)) return 0;
    }
    size_t bytes;if (__builtin_mul_overflow((size_t)count,sizeof(RtSceneBuffer),&bytes)) return 0;
    RtSceneChunk *chunk=calloc(1,sizeof *chunk+sizeof(RtScenePlacement));if (!chunk) return 0;
    chunk->references=1;chunk->owner=owner;chunk->generation=generation;chunk->group=UINT32_MAX;
    chunk->count=chunk->base_count=1;chunk->placements[0].model=UINT32_MAX;
    memcpy(chunk->placements[0].world,world,64);
    if (count && !(chunk->buffers=calloc(1,bytes))) { drop(chunk);return 0; }
    for (uint32_t i=0;i<count;i++) {
        const RtSceneBuffer *b=buffers+i;void *data;
        if (!b->owner || !b->generation || !b->size || !b->data || !(data=malloc(b->size))) { drop(chunk);return 0; }
        memcpy(data,b->data,b->size);chunk->buffers[i]=*b;chunk->buffers[i].data=data;chunk->buffer_count++;
    }
    if (mesh_count) {
        if (__builtin_mul_overflow((size_t)mesh_count,sizeof(RtSceneMesh),&bytes) ||
            !(chunk->meshes=malloc(bytes))) { drop(chunk);return 0; }
        memcpy(chunk->meshes,meshes,bytes);chunk->mesh_count=mesh_count;
    }
    return publish(chunk);
}
int rt_scene_publish_object(uint64_t owner,uint64_t generation,const float world[16],
    const RtSceneBuffer *buffers,uint32_t count) {
    return rt_scene_publish_object_meshes(owner,generation,world,buffers,count,NULL,0);
}

int rt_scene_publish_animated_models(uint64_t owner,uint64_t generation,uint32_t group,
                     uint16_t part,uint16_t view_part,uint32_t base_count,uint32_t count,
                     const unsigned char *records,const unsigned char *switches,const uint32_t *models,uint32_t model_count,const uint32_t *model_flags,const uint16_t *auxiliary_channels,
                     const RtSceneAnimation *animations,uint32_t animation_count,uint64_t engine,uint32_t native_kind) {
    size_t bytes;
    if (!owner || !generation || base_count>count || (count && (!records || !switches)) || (animation_count && !animations) ||
        __builtin_mul_overflow((size_t)count,sizeof(RtScenePlacement),&bytes) ||
        __builtin_add_overflow(bytes,sizeof(RtSceneChunk),&bytes)) return 0;
    RtSceneChunk *chunk=calloc(1,bytes);
    if (!chunk) return 0;
    chunk->references=1;chunk->owner=owner;chunk->generation=generation;
    chunk->engine=engine;chunk->native_kind=native_kind;
    chunk->group=group;chunk->part=part;chunk->view_part=view_part;chunk->count=count;chunk->base_count=base_count;
    for (uint32_t i=0;i<count;i++) {
        RtScenePlacement *p=chunk->placements+i;
        memcpy(p->world,records+(size_t)i*108,sizeof p->world);
        memcpy(&p->prop,records+(size_t)i*108+92,4);
        p->model=models && p->prop<model_count?models[p->prop]:UINT32_MAX;
        p->model_flags=model_flags && p->prop<model_count?model_flags[p->prop]:0;
        p->auxiliary_channels=auxiliary_channels && p->prop<model_count?auxiliary_channels[p->prop]:0;
        p->instance=i;memcpy(p->excluded,switches+(size_t)i*2,2);
        for (unsigned k=0;k<16;k++) if (!isfinite(p->world[k])) { free(chunk);return 0; }
        // The native records used by this path are affine, not projections.
        if (p->world[3]!=0 || p->world[7]!=0 || p->world[11]!=0 || p->world[15]!=1 ||
            p->excluded[0]>1 || p->excluded[1]>1) { free(chunk);return 0; }
    }
    if (animation_count) {
        if (__builtin_mul_overflow((size_t)animation_count,sizeof(RtSceneAnimation),&bytes) ||
            !(chunk->animations=calloc(1,bytes))) { drop(chunk);return 0; }
        for (uint32_t i=0;i<animation_count;i++) {
            const RtSceneAnimation *a=animations+i;void *data;
            if (a->instance>=count || a->model!=chunk->placements[a->instance].model || !a->data ||
                a->size<16 || !(data=malloc(a->size))) { drop(chunk);return 0; }
            memcpy(data,a->data,a->size);chunk->animations[i]=*a;chunk->animations[i].data=data;chunk->animation_count++;
        }
    }
    return publish(chunk);
}

int rt_scene_publish_models(uint64_t owner,uint64_t generation,uint32_t group,
                     uint16_t part,uint16_t view_part,uint32_t base_count,uint32_t count,
                     const unsigned char *records,const unsigned char *switches,const uint32_t *models,uint32_t model_count) {
    return rt_scene_publish_animated_models(owner,generation,group,part,view_part,base_count,count,
        records,switches,models,model_count,NULL,NULL,NULL,0,0,0);
}

int rt_scene_publish_groups(uint64_t owner,uint64_t generation,uint32_t group,
                     uint16_t part,uint16_t view_part,uint32_t base_count,uint32_t count,
                     const unsigned char *records,const unsigned char *switches) {
    return rt_scene_publish_models(owner,generation,group,part,view_part,base_count,count,records,switches,NULL,0);
}
int rt_scene_publish(uint64_t owner,uint64_t generation,uint32_t group,
                     uint16_t part,uint16_t view_part,uint32_t count,
                     const unsigned char *records,const unsigned char *switches) {
    return rt_scene_publish_groups(owner,generation,group,part,view_part,count,count,records,switches);
}

void rt_scene_remove(uint64_t owner) {
    plat_mutex_lock(&lock);
    Entry *old=nvn_hm_del(&entry_by_owner,&owner);
    if (old) {
        Entry **slot=&entries;while (*slot!=old) slot=&(*slot)->next;
        *slot=old->next;drop(old->chunk);free(old);revision++;identity_changed();
    }
    plat_mutex_unlock(&lock);
}

int rt_scene_identity(uint64_t owner,uint64_t *generation,uint32_t *group) {
    if (!generation || !group) return 0;
    int found=0;plat_mutex_lock(&lock);
    Entry *e=entry_of(owner);
    if (e) { *generation=e->chunk->generation;*group=e->chunk->group;found=1; }
    plat_mutex_unlock(&lock);return found;
}

RtSceneSnapshot *rt_scene_acquire(void) {
    plat_mutex_lock(&lock);
    size_t count=0;for (Entry *e=entries;e;e=e->next) count++;
    RtSceneSnapshot *snapshot=NULL;
    if (count<=UINT32_MAX && count<=(SIZE_MAX-sizeof *snapshot)/sizeof *snapshot->chunks)
        snapshot=malloc(sizeof *snapshot+count*sizeof *snapshot->chunks);
    if (snapshot) {
        snapshot->light_group_count=0;snapshot->light_groups=NULL;
        size_t groups=0;for (LightGroup *g=light_groups;g;g=g->next) if (g->active) groups++;
        if (groups<=UINT32_MAX && groups<=SIZE_MAX/sizeof(RtSceneLightGroup))
            snapshot->light_groups=calloc(groups,sizeof(RtSceneLightGroup));
        if (snapshot->light_groups) for (LightGroup *g=light_groups;g;g=g->next) if (g->active) {
            RtSceneLightGroup copy=g->data;copy.lights=NULL;
            if (copy.count) {
                copy.lights=malloc((size_t)copy.count*sizeof *copy.lights);
                if (!copy.lights) continue;
                memcpy(copy.lights,g->data.lights,(size_t)copy.count*sizeof *copy.lights);
            }
            snapshot->light_groups[snapshot->light_group_count++]=copy;
        }
        snapshot->revision=revision;snapshot->count=(uint32_t)count;
        uint32_t i=0;
        for (Entry *e=entries;e;e=e->next) {
            __atomic_add_fetch(&e->chunk->references,1,__ATOMIC_RELAXED);
            snapshot->chunks[i++]=e->chunk;
        }
    }
    plat_mutex_unlock(&lock);return snapshot;
}

int rt_scene_owner_next(uint32_t kind,uint64_t *cursor,uint64_t *generation,uint64_t *engine,uint32_t *group) {
    if (!cursor || !generation || !engine || !group) return 0;
    const RtSceneChunk *first=NULL,*next=NULL;plat_mutex_lock(&lock);
    for (Entry *e=entries;e;e=e->next) {
        const RtSceneChunk *c=e->chunk;
        if (c->native_kind!=kind || !c->engine || !c->count || c->part!=c->view_part) continue;
        if (!first || c->owner<first->owner) first=c;
        if (c->owner>*cursor && (!next || c->owner<next->owner)) next=c;
    }
    if (!next) next=first;
    if (next) { *cursor=next->owner;*generation=next->generation;*engine=next->engine;*group=next->group; }
    plat_mutex_unlock(&lock);return next!=NULL;
}
int rt_scene_object_next(uint64_t *cursor,uint64_t *generation) {
    if (!cursor || !generation) return 0;
    const RtSceneChunk *first=NULL,*next=NULL;plat_mutex_lock(&lock);
    for (Entry *e=entries;e;e=e->next) {
        const RtSceneChunk *c=e->chunk;if (!c->mesh_count) continue;
        if (!first || c->owner<first->owner) first=c;
        if (c->owner>*cursor && (!next || c->owner<next->owner)) next=c;
    }
    if (!next) next=first;
    if (next) { *cursor=next->owner;*generation=next->generation; }
    plat_mutex_unlock(&lock);return next!=NULL;
}
int rt_scene_object_mesh_next(uint64_t owner,uint64_t generation,size_t *cursor,RtSceneMesh *mesh) {
    if (!cursor || !mesh) return 0;
    int found=0;plat_mutex_lock(&lock);
    Entry *e=entry_of(owner);
    if (e && e->chunk->generation==generation && e->chunk->mesh_count) {
        const RtSceneChunk *c=e->chunk;
        if (*cursor>=c->mesh_count) *cursor=0;
        *mesh=c->meshes[(*cursor)++];found=1;
    }
    plat_mutex_unlock(&lock);return found;
}
int rt_scene_placement_at(uint64_t owner,uint64_t generation,uint32_t index,RtScenePlacement *placement) {
    if (!placement) return 0;
    int found=0;plat_mutex_lock(&lock);
    Entry *e=entry_of(owner);
    if (e && e->chunk->generation==generation && index<e->chunk->count) { *placement=e->chunk->placements[index];found=1; }
    plat_mutex_unlock(&lock);return found;
}

void rt_scene_release(RtSceneSnapshot *snapshot) {
    if (!snapshot) return;
    for (uint32_t i=0;i<snapshot->count;i++) drop(snapshot->chunks[i]);
    for (uint32_t i=0;i<snapshot->light_group_count;i++) free(snapshot->light_groups[i].lights);
    free(snapshot->light_groups);
    free(snapshot);
}

void rt_scene_clear(void) {
    plat_mutex_lock(&lock);
    nvn_hm_clear(&entry_by_owner,NULL);identity_changed();
    while (entries) { Entry *e=entries;entries=e->next;drop(e->chunk);free(e); }
    while (light_groups) {
        LightGroup *g=light_groups;light_groups=g->next;free_light_group(g);
    }
    revision++;
    plat_mutex_unlock(&lock);
}
