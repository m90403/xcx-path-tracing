#pragma once
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// Two presented frames of immutable native uniform bytes. Keys identify the
// original logical allocation and slice, independent of its physical ring.
// Camera/pose values are never compared to guess which object owned a buffer.
typedef struct RtUniformHistoryChunk {
    struct RtUniformHistoryChunk *next;
    size_t used,capacity;
    unsigned char data[];
} RtUniformHistoryChunk;
typedef struct RtUniformHistoryEntry {
    struct RtUniformHistoryEntry *next;
    uint64_t owner,generation,offset,size;
    int ambiguous;
    unsigned char data[];
} RtUniformHistoryEntry;
typedef struct {
    RtUniformHistoryEntry *buckets[1024];
    RtUniformHistoryChunk *chunks;
    uint64_t bytes;
} RtUniformHistoryBank;
typedef struct { RtUniformHistoryBank banks[2];unsigned current; } RtUniformHistory;

static void rt_uniform_history_clear_bank(RtUniformHistoryBank *b) {
    memset(b->buckets,0,sizeof b->buckets);b->bytes=0;
    RtUniformHistoryChunk **p=&b->chunks;
    while(*p){RtUniformHistoryChunk *c=*p;if(!c->used){*p=c->next;free(c);}else{c->used=0;p=&c->next;}}

}
static void rt_uniform_history_frame(RtUniformHistory *h,int reset) {
    h->current^=1;rt_uniform_history_clear_bank(h->banks+h->current);
    if(reset)rt_uniform_history_clear_bank(h->banks+(h->current^1));
}
static void rt_uniform_history_destroy(RtUniformHistory *h) {
    for(unsigned i=0;i<2;i++)while(h->banks[i].chunks){RtUniformHistoryChunk *c=h->banks[i].chunks;h->banks[i].chunks=c->next;free(c);}
    memset(h,0,sizeof *h);
}
static RtUniformHistoryEntry **rt_uniform_history_slot(RtUniformHistoryBank *b,uint64_t owner,uint64_t generation,uint64_t offset,uint64_t size) {
    uint64_t hash=((owner*0x9e3779b97f4a7c15ull)^generation^offset^(size<<17))*0xff51afd7ed558ccdull;
    RtUniformHistoryEntry **p=b->buckets+((hash>>40)&1023);
    while(*p && ((*p)->owner!=owner || (*p)->generation!=generation || (*p)->offset!=offset || (*p)->size!=size))p=&(*p)->next;
    return p;
}
static RtUniformHistoryEntry *rt_uniform_history_alloc(RtUniformHistoryBank *b,uint64_t size) {
    if(size>SIZE_MAX-sizeof(RtUniformHistoryEntry)-7)return NULL;
    size_t bytes=(sizeof(RtUniformHistoryEntry)+(size_t)size+7)&~(size_t)7;
    RtUniformHistoryChunk **p=&b->chunks;
    while(*p && bytes>(*p)->capacity-(*p)->used)p=&(*p)->next;
    if(!*p){size_t capacity=bytes<65536?65536:bytes;if(capacity>SIZE_MAX-sizeof(RtUniformHistoryChunk))return NULL;
        *p=malloc(sizeof(RtUniformHistoryChunk)+capacity);if(!*p)return NULL;
        **p=(RtUniformHistoryChunk){.capacity=capacity};}
    RtUniformHistoryChunk *c=*p;RtUniformHistoryEntry *e=(void*)(c->data+c->used);c->used+=bytes;b->bytes+=bytes;return e;
}
// Record the actual current submission's bytes and return the previous frame's
// matching slice. A reused allocation generation, missing frame, size change or
// conflicting values for one logical slice rejects history, never a neighbor.
static const void *rt_uniform_history_record(RtUniformHistory *h,uint64_t owner,uint64_t generation,uint64_t offset,uint64_t size,const void *bytes) {
    if(!owner || !generation || !size || !bytes || offset>UINT64_MAX-size)return NULL;
    RtUniformHistoryBank *current=h->banks+h->current;
    RtUniformHistoryEntry **slot=rt_uniform_history_slot(current,owner,generation,offset,size),*entry=*slot;
    if(entry){if(memcmp(entry->data,bytes,(size_t)size))entry->ambiguous=1;}
    else{
        entry=rt_uniform_history_alloc(current,size);if(!entry)return NULL;
        *entry=(RtUniformHistoryEntry){.owner=owner,.generation=generation,.offset=offset,.size=size};
        memcpy(entry->data,bytes,(size_t)size);*slot=entry;
    }
    RtUniformHistoryEntry *previous=*rt_uniform_history_slot(h->banks+(h->current^1),owner,generation,offset,size);
    return !entry->ambiguous && previous && !previous->ambiguous?previous->data:NULL;
}
