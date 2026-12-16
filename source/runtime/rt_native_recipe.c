#include "rt_native_recipe.h"
#include "nvn_hmap.h"
#include "platform/platform.h"
typedef struct { uint64_t owner,generation;uint32_t model,mesh,pass,kind; } Key;
typedef struct { uint64_t frame;int pending,ready; } Record;
static nvn_hmap records={.klen=sizeof(Key)};
static PlatMutex lock=PLAT_MUTEX_INIT;
static Key key(const RtNativeDraw *id) { return (Key){id->owner,id->generation,id->model,id->mesh,id->pass,id->kind}; }
int rt_native_recipe_claim(const RtNativeDraw *id,uint64_t frame,uint32_t refresh_frames) {
    if (!id || !id->valid) return 0;Key k=key(id);plat_mutex_lock(&lock);
    Record *r=nvn_hm_get(&records,&k);
    int ok=!r || (!r->pending && (!r->ready || (refresh_frames && frame-r->frame>=refresh_frames)));
    if (ok) {
        if (!r) { r=calloc(1,sizeof *r);if (r) nvn_hm_put(&records,&k,r);else ok=0; }
        if (r) { r->pending=1;r->frame=frame; }
    }
    plat_mutex_unlock(&lock);return ok;
}
void rt_native_recipe_finish(const RtNativeDraw *id,int ready) {
    if (!id || !id->valid) return;Key k=key(id);plat_mutex_lock(&lock);
    Record *r=nvn_hm_get(&records,&k);
    if (r) { r->pending=0;r->ready=ready; }
    plat_mutex_unlock(&lock);
}
void rt_native_recipe_forget(uint64_t owner,uint64_t generation) {
    plat_mutex_lock(&lock);
    for (uint32_t i=0;i<records.cap;) {
        if (!records.vals[i]) { i++;continue; }Key k;memcpy(&k,records.keys+(size_t)i*records.klen,sizeof k);
        if (k.owner==owner && k.generation==generation) free(nvn_hm_del(&records,&k));else i++;
    }
    plat_mutex_unlock(&lock);
}
