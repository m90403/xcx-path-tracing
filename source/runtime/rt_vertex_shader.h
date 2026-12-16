#pragma once
#include "rt_material_shader.h"
#include <stdint.h>

// Attribute bits have already undergone the original vertex-format conversion.
// Indices retain Vulkan's values, including signed baseVertex and vertexIndex.
// draw[0] is DrawIndex; a nonzero draw[3] rejects an out-of-bounds fetch without
// executing native instructions. Rejected outputs are zero, including clip w.
typedef struct { uint32_t attributes[32][4],indices[4],draw[4]; } RtVertexInput;
typedef struct { uint32_t attributes[32][4];float position[4]; } RtVertexOutput;
typedef struct { uint32_t input_mask,output_mask,input_type[32][4],output_type[32][4]; } RtVertexInterface;
_Static_assert(sizeof(RtVertexInput)==544,"vertex input ABI");
_Static_assert(sizeof(RtVertexOutput)==528,"vertex output ABI");

// Executes 64 independent original vertex invocations per workgroup. Original instructions,
// skinning, texture reads and resource bindings are preserved. IO alone becomes
// private state filled/drained by the wrapper (set 2, input 0 and output 1).
// Writable external resources are rejected: a second evaluation may not repeat
// an original shader's side effects. Reasons share RT_MATERIAL_SHADER_* values.
uint32_t *rt_vertex_shader_patch(const uint32_t *words,uint64_t count,uint64_t *patched_count,
    RtVertexInterface *interface,uint32_t *reason);
// Linkable original vertex evaluation with private, per-invocation IO arrays.
// Original resource sets 0/1 move to 3/4 to coexist with the fragment stage.
uint32_t *rt_vertex_shader_library(const uint32_t *words,uint64_t count,uint64_t *patched_count,
    RtVertexInterface *interface,uint32_t *reason);
// Separate preparation dispatch only: descriptor storage-buffer writes are
// allowed, with every writable binding redirected to caller-owned storage.
// Never use this entry point for repeated ray-hit material evaluation.
// Physical pointer writes, images and atomics remain unsupported.
uint32_t *rt_vertex_preparation_patch(const uint32_t *words,uint64_t count,uint64_t *patched_count,
    RtVertexInterface *interface,uint32_t *reason);
