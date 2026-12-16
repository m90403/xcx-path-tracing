#pragma once
#include <stdint.h>
// A logical native range, independent of the original double-buffered address.
typedef struct {
    uint64_t owner,generation,offset,size;
    uint32_t ring,rings;
} RtNativeBufferRef;
struct Cpu;
void rt_native_buffer_begin(struct Cpu *cpu,unsigned rings);
void rt_native_buffer_end(void);
void rt_native_buffer_invalidate(struct Cpu *cpu);
int rt_native_buffer_reference(uint64_t address,uint64_t size,RtNativeBufferRef *reference);
int rt_native_buffer_identify(uint64_t owner,unsigned rings,uint64_t address,uint64_t size,RtNativeBufferRef *reference);
int rt_native_buffer_owner(uint64_t owner,RtNativeBufferRef *reference);
// Explicit ring selection avoids reading the next CPU frame's global state
// while replaying an older submission. Does not extend native allocation life.
int rt_native_buffer_resolve(const RtNativeBufferRef *reference,unsigned ring,uint64_t *address);
void rt_native_buffer_clear(void);
typedef struct RtNativeBufferSnapshot RtNativeBufferSnapshot;
RtNativeBufferSnapshot *rt_native_buffer_acquire(void);
void rt_native_buffer_release(RtNativeBufferSnapshot *snapshot);
const RtNativeBufferSnapshot *rt_native_buffer_replaying(void);
const RtNativeBufferSnapshot *rt_native_buffer_replay_set(const RtNativeBufferSnapshot *snapshot);
// Resolve from the immutable registry and frame ring captured at submission.
int rt_native_buffer_snapshot_resolve(const RtNativeBufferSnapshot *snapshot,
    const RtNativeBufferRef *reference,uint64_t *address);
