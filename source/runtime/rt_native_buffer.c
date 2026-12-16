#include "rt_native_buffer.h"
#include "cpu.h"
#include "host.h"
#include "cfg.h"
#include "platform/platform.h"
#include <stdlib.h>
#include <string.h>

typedef struct Entry {
    struct Entry *next;
    uint64_t owner,generation,address[2],size;
    unsigned rings;
} Entry;
static Entry *entries[1024]; // Hash buckets, not an allocation/count limit.
static uint64_t generation;
static uint64_t revision;
typedef struct {
    uint64_t owner,generation,address[2],size;
    unsigned rings;
} Record;
typedef struct {
    uint32_t references;
    uint64_t revision;
    size_t count;
    Record records[];
} Registry;
struct RtNativeBufferSnapshot { Registry *registry;unsigned ring; };
static Registry *published;
static _Thread_local const RtNativeBufferSnapshot *replaying;
static PlatMutex lock=PLAT_MUTEX_INIT;
static _Thread_local struct { RtNativeBufferRef ref;uint64_t address; } scope;
static Entry **find(uint64_t owner) {
    Entry **p=&entries[((owner>>4)^(owner>>17))%1024];
    while (*p && (*p)->owner!=owner) p=&(*p)->next;
    return p;
}
static int read_at(uint64_t address,void *data,size_t bytes) {
    return address>=0x10000 && address<RT_ADDRESS_LIMIT && bytes<=RT_ADDRESS_LIMIT-address && plat_mem_read(address,data,bytes);
}
void rt_native_buffer_end(void) { memset(&scope,0,sizeof scope); }
void rt_native_buffer_invalidate(Cpu *cpu) {
    if (!cpu) return;
    uint64_t owner=cpu->x[0];
    if (scope.ref.owner==owner) rt_native_buffer_end();
    plat_mutex_lock(&lock);Entry **p=find(owner);
    if (*p) { Entry *old=*p;*p=old->next;free(old);revision++; }
    plat_mutex_unlock(&lock);
}
void rt_native_buffer_begin(Cpu *cpu,unsigned rings) {
    rt_native_buffer_end();
    if (!cpu || (rings!=1 && rings!=2) || !cfg_bool("XCX_RT_HYBRID")) return;
    // Original 0x95cd50..0x95d0e0 use 56-byte double-buffer objects;
    // 0x95d2f0..0x95d560 use 40-byte single-buffer objects.
    uint64_t owner=cpu->x[0],address[2]={0};int32_t size=0,ring=0;
    if (!read_at(owner+(rings==2?0x10:8),&size,4) || size<=0 ||
        !read_at(owner+(rings==2?0x18:0x10),address,rings*8) ||
        (rings==2 && !read_at(0x70027679d0ull,&ring,4)) || ring<0 || (unsigned)ring>=rings) return;
    for (unsigned i=0;i<rings;i++) if (!address[i] || address[i]>UINT64_MAX-(uint32_t)size) return;
    plat_mutex_lock(&lock);Entry **p=find(owner),*e=*p;
    if (!e) { e=calloc(1,sizeof *e);if (e) *p=e; }
    if (e) {
        if (!e->generation || e->rings!=rings || e->size!=(uint32_t)size || memcmp(e->address,address,sizeof address)) {
            e->owner=owner;e->generation=++generation;e->rings=rings;e->size=(uint32_t)size;memcpy(e->address,address,sizeof address);
            revision++;
        }
        scope.ref=(RtNativeBufferRef){owner,e->generation,0,(uint32_t)size,(unsigned)ring,rings};scope.address=address[ring];
    }
    plat_mutex_unlock(&lock);
}
int rt_native_buffer_reference(uint64_t address,uint64_t size,RtNativeBufferRef *reference) {
    if (!reference) return 0;memset(reference,0,sizeof *reference);
    if (!scope.ref.generation || !size || address<scope.address || address-scope.address>scope.ref.size ||
        size>scope.ref.size-(address-scope.address)) return 0;
    *reference=scope.ref;reference->offset=address-scope.address;reference->size=size;return 1;
}
int rt_native_buffer_identify(uint64_t owner,unsigned rings,uint64_t address,uint64_t size,RtNativeBufferRef *reference) {
    // The private binder may observe another buffer while an ordinary native
    // binding scope is active on this same producer thread. Preserve that scope.
    __typeof__(scope) saved=scope;Cpu cpu={0};cpu.x[0]=owner;
    rt_native_buffer_begin(&cpu,rings);int ok=rt_native_buffer_reference(address,size,reference);scope=saved;return ok;
}
int rt_native_buffer_owner(uint64_t owner,RtNativeBufferRef *reference) {
    if (!reference) return 0;memset(reference,0,sizeof *reference);
    plat_mutex_lock(&lock);Entry *e=*find(owner);
    if (e) *reference=(RtNativeBufferRef){e->owner,e->generation,0,e->size,0,e->rings};
    plat_mutex_unlock(&lock);return reference->generation!=0;
}
int rt_native_buffer_resolve(const RtNativeBufferRef *reference,unsigned ring,uint64_t *address) {
    if (!reference || !reference->generation || !address) return 0;
    int ok=0;plat_mutex_lock(&lock);Entry *e=*find(reference->owner);
    if (e && e->generation==reference->generation && e->rings==reference->rings &&
        ring<e->rings && reference->offset<=e->size && reference->size<=e->size-reference->offset) {
        *address=e->address[ring]+reference->offset;ok=1;
    }
    plat_mutex_unlock(&lock);return ok;
}
void rt_native_buffer_clear(void) {
    rt_native_buffer_end();plat_mutex_lock(&lock);
    for (unsigned i=0;i<1024;i++) while (entries[i]) { Entry *e=entries[i];entries[i]=e->next;free(e); }
    revision++;
    if (published && __atomic_sub_fetch(&published->references,1,__ATOMIC_ACQ_REL)==0) free(published);
    published=NULL;
    // Keep the monotonic generation: old queued references stay invalid.
    plat_mutex_unlock(&lock);
}
static int compare_record(const void *a,const void *b) {
    uint64_t x=((const Record*)a)->owner,y=((const Record*)b)->owner;return (x>y)-(x<y);
}
RtNativeBufferSnapshot *rt_native_buffer_acquire(void) {
    int32_t ring=-1;
    if (!cfg_bool("XCX_RT_HYBRID") || !read_at(0x70027679d0ull,&ring,4) || ring<0 || ring>1) return NULL;
    RtNativeBufferSnapshot *snapshot=malloc(sizeof *snapshot);if (!snapshot) return NULL;
    plat_mutex_lock(&lock);
    if (!published || published->revision!=revision) {
        size_t count=0,bytes;
        for (unsigned i=0;i<1024;i++) for (Entry *e=entries[i];e;e=e->next) count++;
        if (__builtin_mul_overflow(count,sizeof(Record),&bytes) || __builtin_add_overflow(bytes,sizeof(Registry),&bytes)) goto fail;
        Registry *next=malloc(bytes);if (!next) goto fail;
        next->references=1;next->revision=revision;next->count=count;size_t at=0;
        for (unsigned i=0;i<1024;i++) for (Entry *e=entries[i];e;e=e->next)
            next->records[at++]=(Record){e->owner,e->generation,{e->address[0],e->address[1]},e->size,e->rings};
        qsort(next->records,count,sizeof(Record),compare_record);
        if (published && __atomic_sub_fetch(&published->references,1,__ATOMIC_ACQ_REL)==0) free(published);
        published=next;
    }
    __atomic_add_fetch(&published->references,1,__ATOMIC_RELAXED);
    snapshot->registry=published;snapshot->ring=(unsigned)ring;plat_mutex_unlock(&lock);return snapshot;
fail: plat_mutex_unlock(&lock);free(snapshot);return NULL;
}
void rt_native_buffer_release(RtNativeBufferSnapshot *snapshot) {
    if (!snapshot) return;
    if (__atomic_sub_fetch(&snapshot->registry->references,1,__ATOMIC_ACQ_REL)==0) free(snapshot->registry);
    free(snapshot);
}
const RtNativeBufferSnapshot *rt_native_buffer_replaying(void) { return replaying; }
const RtNativeBufferSnapshot *rt_native_buffer_replay_set(const RtNativeBufferSnapshot *snapshot) {
    const RtNativeBufferSnapshot *old=replaying;replaying=snapshot;return old;
}
int rt_native_buffer_snapshot_resolve(const RtNativeBufferSnapshot *snapshot,const RtNativeBufferRef *reference,uint64_t *address) {
    if (!snapshot || !reference || !reference->generation || !address) return 0;
    const Registry *registry=snapshot->registry;Record key={.owner=reference->owner};
    const Record *record=bsearch(&key,registry->records,registry->count,sizeof(Record),compare_record);
    if (!record || record->generation!=reference->generation || record->rings!=reference->rings ||
        reference->offset>record->size || reference->size>record->size-reference->offset) return 0;
    unsigned ring=record->rings==1?0:snapshot->ring;
    *address=record->address[ring]+reference->offset;return 1;
}
