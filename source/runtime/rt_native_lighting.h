#pragma once
#include <stdint.h>
typedef struct {
    uint32_t flags,compare,mask,reference;
    int32_t bounds[4];
    float ambient[4];
    // Merged lighting classes (flags bit 32, their number in bits 8 to 11): one pass covers the pixels of every
    // class listed. classes[i]: stencil reference, flags (bits 4, 8, 16 of that class), two spare.
    uint32_t classes[8][4];
    float class_ambient[8][4];
    float tuning[4][4];
    float comparison[4],sources[4]; // mode, view, AO, probe / sun, local, native mix, fog constant
    float key[4],direction[4],fog_rows[5][4]; // See rt_hybrid_native.glsl.
    uint64_t diagnostic,spare;
} RtNativeCoverage;
_Static_assert(sizeof(RtNativeCoverage)==528,"native coverage ABI");
// Only a draw binding the common occlusion image can resolve the preceding
// classes. Resolve the longest eligible prefix and light the rest separately.
static inline uint32_t rt_native_merge_prefix(const RtNativeCoverage *classes,uint32_t count) {
    while (count>=2 && (classes[count-1].flags&12u)==8u) count--;
    return count>=2?count:0;
}
// vk_exec_native_lighting: describe_only returns the draw's own coverage in own and records nothing; count classes
// (their own coverages) make the recorded coverage a merged one.
typedef struct RtNativeLightingMerge { int describe_only;uint32_t count;RtNativeCoverage classes[8],own; } RtNativeLightingMerge;
// Night and other sunless scenes use the day shaders without the sun-mask
// texture (tcb_C, texture slot 2): the same terms with the mask taken as one
// and without the mask's share of the ambient weight (c3[7].y). Read from the
// translated shaders of a night frame, 2026-12-09:
//   7f1e857a33abd82b = 74e81f831f4b405d, 2894bbd98134b267 = ad8a92d18e1d7eb2
//   (same uniform rows), af7d6ed1e918baa9 = a900f9591302b8af with every
//   uniform row from 6 on one row earlier (368 instead of 384 bytes).
static inline int rt_native_lighting_sunless(uint64_t shader) {
    return shader==UINT64_C(0x7f1e857a33abd82b) || shader==UINT64_C(0x2894bbd98134b267) ||
        shader==UINT64_C(0xaf7d6ed1e918baa9);
}
// Rows the uniform block of this shader lies before the day layout.
static inline unsigned rt_native_lighting_row_shift(uint64_t shader) {
    return shader==UINT64_C(0xaf7d6ed1e918baa9)?1:0;
}
static inline int rt_native_half_vector(uint64_t shader) {
    return shader==UINT64_C(0xad8a92d18e1d7eb2) || shader==UINT64_C(0x9543c746508a2bab) ||
        shader==UINT64_C(0x2894bbd98134b267);
}
static inline unsigned rt_native_lighting_kind(uint64_t shader) {
    switch (shader) {
    case UINT64_C(0x74e81f831f4b405d):
    case UINT64_C(0xad8a92d18e1d7eb2):
    case UINT64_C(0x7f1e857a33abd82b):
    case UINT64_C(0x2894bbd98134b267): return 1;
    case UINT64_C(0xad46c6dd7dbaafbb):
    case UINT64_C(0x9543c746508a2bab): return 2;
    case UINT64_C(0xa900f9591302b8af):
    case UINT64_C(0xaf7d6ed1e918baa9): return 3;
    case UINT64_C(0xd30117792c790e35): return 4;
    default:return 0;
    }
}
