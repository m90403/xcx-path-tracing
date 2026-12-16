// Immutable SPIR-V facts, computed before a shader is published to render threads.
#pragma once
#include <stdint.h>

static inline uint64_t shader_spirv_hash(const uint32_t *words, uint64_t count) {
    const uint8_t *bytes = (const uint8_t *)words;
    uint64_t h = UINT64_C(0xcbf29ce484222325);
    for (uint64_t i = 0; i < count * 4; ++i) h = (h ^ bytes[i]) * UINT64_C(0x100000001b3);
    return h;
}

static inline int shader_spirv_discards(const uint32_t *words, uint64_t count) {
    if (count < 5) return 1;
    for (uint64_t i = 5; i < count;) {
        uint32_t length = words[i] >> 16, op = words[i] & 65535;
        if (!length || length > count - i) return 1;
        // OpKill, OpTerminateInvocation, OpDemoteToHelperInvocation.
        if (op == 252 || op == 4416 || op == 5380) return 1;
        i += length;
    }
    return 0;
}
