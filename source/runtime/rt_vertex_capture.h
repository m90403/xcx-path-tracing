#pragma once
#include <stdint.h>
// A separate transform-feedback buffer keeps the original post-deformation
// varying bits. Offsets are per scalar component, including integer varyings.
typedef struct {
    uint32_t stride,locations;
    uint32_t offset[32][4],type[32][4]; // UINT32_MAX absent; type 0 float, 1 signed, 2 unsigned
} RtVertexCaptureLayout;
// Keep whole declared locations consumed by the paired fragment shader. Scalar
// types and component holes remain exact; only the storage offsets are packed.
int rt_vertex_capture_filter(const RtVertexCaptureLayout *source,uint32_t locations,RtVertexCaptureLayout *out);
// Returns a malloc-owned vertex module with original instructions untouched.
// Buffer 0 is the original clip position (stride 16); buffer 1 is the compact
// varying record. Reject unsupported IO layouts rather than invent attributes.
uint32_t *rt_vertex_capture_patch(const uint32_t *words,uint64_t count,uint64_t *patched_count,
                                  RtVertexCaptureLayout *layout,uint32_t max_varying_stride);
// Capture only the canonical original outputs after raster pipeline linking
// has added synthetic varyings. Reject a changed type/offset/stride contract.
uint32_t *rt_vertex_capture_patch_layout(const uint32_t *words,uint64_t count,uint64_t *patched_count,
    const RtVertexCaptureLayout *expected,uint32_t max_varying_stride);
