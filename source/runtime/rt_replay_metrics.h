#ifndef RT_REPLAY_METRICS_H
#define RT_REPLAY_METRICS_H
#include <stdint.h>

// Mutually exclusive elapsed CPU intervals on the serialized replay thread.
// These are waits/API wall times, not CPU utilization or GPU busy counters.
enum {
    RT_REPLAY_PENDING, RT_REPLAY_PIXEL_READBACK, RT_REPLAY_BATCH_READBACK,
    RT_REPLAY_QUEUE_LOCK, RT_REPLAY_SUBMIT, RT_REPLAY_METRICS
};
typedef struct {
    uint64_t ns[RT_REPLAY_METRICS], calls[RT_REPLAY_METRICS], parts;
} RtReplayMetrics;
static inline void rt_replay_metrics_add(RtReplayMetrics *m, unsigned kind,
                                         uint64_t start, uint64_t end) {
    if (!start || kind >= RT_REPLAY_METRICS || end < start) return;
    m->ns[kind] += end - start;
    m->calls[kind]++;
}
#endif
