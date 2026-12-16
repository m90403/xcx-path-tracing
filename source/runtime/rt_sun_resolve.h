// Native sun-mask shader contracts. Hashes identify translated SPIR-V, not
// program addresses. Both variants use the same inverse-projection vertex shader
// and c3[0..28]; the extra dynamic-caster map changes the tail of the block.
#pragma once
#include <stdint.h>
#include <string.h>

typedef struct {
    unsigned bytes, remap, bit;
} RtSunResolveLayout;

static inline RtSunResolveLayout rt_sun_resolve_layout(uint64_t hash) {
    switch (hash) {
    case UINT64_C(0x7fa2a9da5f9d40ed): return (RtSunResolveLayout){39*16,37,1};
    case UINT64_C(0xb61ae7220c09abd0): return (RtSunResolveLayout){30*16,29,2};
    default: return (RtSunResolveLayout){0};
    }
}

// Canonical layout for the existing RT compute shaders. Read only this variant's
// declared prefix, never 624 bytes from the shorter native block. Clear the tail
// so switching variants cannot reuse a previous frame's sun parameters.
static inline int rt_sun_resolve_decode(float out[39][4], const void *in,
                                        uint64_t available, RtSunResolveLayout layout) {
    if (!in || !layout.bytes || available < layout.bytes) return 0;
    memset(out,0,39*16);
    memcpy(out,in,layout.bytes);
    if (layout.remap!=37) memcpy(out[37],out[layout.remap],16);
    return 1;
}
