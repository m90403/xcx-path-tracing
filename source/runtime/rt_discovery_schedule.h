#pragma once
#include <stdint.h>

typedef struct {
    uint64_t frame,opportunities,start,next,spent;
    int initialized,exhausted;
} RtDiscoverySchedule;

// Retain the configured time budget, but rotate the admitted window through
// the producer's draw order. Restarting at draw zero each frame permanently
// starves later passes when the budget is smaller than one discovery sweep.
static inline int rt_discovery_admit(RtDiscoverySchedule *s,uint64_t frame,uint64_t budget) {
    if (!s->initialized || s->frame!=frame) {
        s->start=s->exhausted && s->next<s->opportunities?s->next:0;
        s->opportunities=s->next=s->spent=0;s->exhausted=0;
        s->frame=frame;s->initialized=1;
    }
    uint64_t index=s->opportunities++;
    if (!budget) { s->next=index+1;return 1; }
    if (index<s->start) return 0;
    if (s->spent>=budget) { s->exhausted=1;return 0; }
    s->next=index+1;return 1;
}
static inline void rt_discovery_charge(RtDiscoverySchedule *s,uint64_t elapsed) {
    s->spent=UINT64_MAX-s->spent<elapsed?UINT64_MAX:s->spent+elapsed;
}
