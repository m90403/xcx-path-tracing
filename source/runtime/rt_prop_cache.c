#include "rt_prop_cache.h"
#include "cfg.h"
#include "host.h"
#include "platform/platform.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

_Static_assert(sizeof(RtPropHeader)==80,"ray prop header layout");
_Static_assert(sizeof(RtPropGroup)==32,"ray prop group layout");
_Static_assert(sizeof(RtPropBinding)==16,"ray prop binding layout");
_Static_assert(sizeof(RtPropMesh)==32,"ray prop mesh layout");

static int range(size_t size,uint64_t offset,uint64_t count,size_t stride,size_t alignment) {
    return offset<=size && !(offset%alignment) && count<=(size-offset)/stride;
}
int rt_prop_cache_validate(const void *data,size_t size) {
    if (!data || size<sizeof(RtPropHeader) || (uintptr_t)data%8) return 0;
    const unsigned char *bytes=data;
    const RtPropHeader *h=data;
    if (h->magic!=0x31504f5250545258ull || (h->version<1 || h->version>4) || h->bytes!=size ||
        !h->group_count || !h->mesh_count || h->mesh_count>UINT32_MAX ||
        !range(size,h->groups,h->group_count,sizeof(RtPropGroup),8) ||
        !range(size,h->meshes,h->mesh_count,sizeof(RtPropMesh),8) ||
        !range(size,h->vertices,h->vertex_count,16,4) ||
        !range(size,h->indices,h->index_count,4,4)) return 0;
    const RtPropGroup *groups=(const void*)(bytes+h->groups);
    for (uint32_t i=0;i<h->group_count;i++) {
        const RtPropGroup *g=groups+i;
        if (!g->fingerprint || (h->version==1?g->source_group!=0:g->source_group>UINT32_MAX) ||
            !range(size,g->props,g->prop_count,sizeof(RtPropBinding),8)) return 0;
        for (uint32_t j=0;j<i;j++) if (h->version==1 ? groups[j].fingerprint==g->fingerprint : groups[j].source_group==g->source_group) return 0;
        const RtPropBinding *props=(const void*)(bytes+g->props);
        for (uint32_t p=0;p<g->prop_count;p++) {
            const RtPropBinding *b=props+p;
            if (b->reserved || !range(size,b->meshes,b->count,4,4)) return 0;
            const uint32_t *ids=(const void*)(bytes+b->meshes);
            for (uint32_t k=0;k<b->count;k++) if (ids[k]>=h->mesh_count) return 0;
        }
    }
    const float *vertices=(const void*)(bytes+h->vertices);
    for (uint64_t i=0;i<h->vertex_count;i++) {
        for (unsigned j=0;j<3;j++) if (!isfinite(vertices[i*4+j])) return 0;
        if (vertices[i*4+3]!=1) return 0;
    }
    const uint32_t *indices=(const void*)(bytes+h->indices);
    const RtPropMesh *meshes=(const void*)(bytes+h->meshes);
    for (uint64_t i=0;i<h->mesh_count;i++) {
        const RtPropMesh *m=meshes+i;
        if (!m->vertex_count || !m->index_count || m->index_count%3 || (h->version<3 && m->native_mesh) ||
            ((m->native_mesh&RT_PROP_MESH_CUTOUT) && (h->version<4 || !(m->native_mesh&RT_PROP_MESH_ORDINAL))) ||
            m->vertex>h->vertex_count || m->vertex_count>h->vertex_count-m->vertex ||
            m->index>h->index_count || m->index_count>h->index_count-m->index) return 0;
        for (uint32_t k=0;k<m->index_count;k++) if (indices[m->index+k]>=m->vertex_count) return 0;
    }
    return 1;
}

int rt_prop_cache_group(const RtPropCache *cache,uint32_t source_group,uint64_t fingerprint,uint32_t *group,uint32_t *instances) {
    if (!cache || !cache->data || !group || !instances) return 0;
    const RtPropHeader *h=(const void*)cache->data;
    const RtPropGroup *groups=(const void*)(cache->data+h->groups);
    for (uint32_t i=0;i<h->group_count;i++) {
        uint64_t original=h->version==1?i:groups[i].source_group;
        if (original==source_group && groups[i].fingerprint==fingerprint) {
            *group=i;*instances=groups[i].instance_count;return 1;
        }
    }
    return 0;
}

static RtPropCache cache;
static int state;
static PlatThread *worker;
static PlatMutex cache_lock=PLAT_MUTEX_INIT;

static void load(void *arg) {
    char *path=arg;
    uint64_t size=0;
    unsigned char *data=plat_file_read(path,&size);
    if (!data || !rt_prop_cache_validate(data,(size_t)size)) {
        rt_log("rt prop cache: failed validation; persistent geometry remains unavailable");
        free(data);__atomic_store_n(&state,-1,__ATOMIC_RELEASE);
    } else {
        cache=(RtPropCache){data,(size_t)size};
        const RtPropHeader *h=(const void*)data;
        rt_log("rt prop cache: prepared %u groups, %llu meshes, %.1f MiB off the render thread",
            h->group_count,(unsigned long long)h->mesh_count,(double)size/(1024*1024));
        __atomic_store_n(&state,2,__ATOMIC_RELEASE);
    }
    free(path);
}
const RtPropCache *rt_prop_cache_get(void) {
    int value=__atomic_load_n(&state,__ATOMIC_ACQUIRE);
    if (!value) {
        plat_mutex_lock(&cache_lock);
        if (!__atomic_load_n(&state,__ATOMIC_RELAXED)) {
            const char *setting=cfg_get("XCX_RT_PROP_CACHE");
            if (!setting || !*setting) __atomic_store_n(&state,-1,__ATOMIC_RELEASE);
            else {
                char *path=strdup(setting);
                __atomic_store_n(&state,1,__ATOMIC_RELEASE);
                worker=path?plat_thread_new(load,path,"ray prop cache"):NULL;
                if (!worker) { free(path);__atomic_store_n(&state,-1,__ATOMIC_RELEASE); }
            }
        }
        plat_mutex_unlock(&cache_lock);
        value=__atomic_load_n(&state,__ATOMIC_ACQUIRE);
    }
    return value==2?&cache:NULL;
}
void rt_prop_cache_shutdown(void) {
    plat_mutex_lock(&cache_lock);
    if (worker) { plat_thread_join(worker);worker=NULL; }
    __atomic_store_n(&state,-1,__ATOMIC_RELEASE);
    free(cache.data);memset(&cache,0,sizeof cache);
    plat_mutex_unlock(&cache_lock);
}
