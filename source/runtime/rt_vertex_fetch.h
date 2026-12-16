#pragma once
#include <stdint.h>

// Independent vertex evaluation consumes the same resolved VkFormat as raster
// input, including device-specific 3-to-4 component widening. Byte ranges are
// logical bounds; backing allocations include the final aligned four-byte word.
typedef struct {
    uint64_t address,bytes;
    // instance: 0 vertex index, 1 Vulkan instance index, 2 index relative to
    // this draw's first instance (a regenerated native instance stream).
    uint32_t stride,offset,format,instance;
} RtVertexAttribute;
typedef struct {
    uint64_t indices,index_bytes;
    uint32_t count,vertices,first,base_vertex,first_instance,index_size,draw,mask;
    RtVertexAttribute attributes[32];
    // Zero keeps a direct vertex sequence. Other values use NVN triangle
    // topology (4 list, 5 strip, 6 fan) with expanded triangle-list output.
    uint32_t topology,source_vertices,restart,restart_index;
    uint64_t segments,segment_bytes;
} RtVertexFetch;
typedef struct { uint64_t source,destination;uint32_t count,first; } RtVertexFetchParameters;
typedef struct {
    uint64_t geometry,hits,inputs,commands,vertex_commands;
    uint32_t count,geometry_count,batches,reserved;
} RtHitVertexParameters;
_Static_assert(sizeof(RtHitVertexParameters)==56,"hit vertex dispatch ABI");
// Returns zero for an unsupported VkFormat. Formats are encoded without a
// Vulkan dependency so the GPU and focused tests share the wire description.
uint32_t rt_vertex_fetch_format(uint32_t vk_format);
_Static_assert(sizeof(RtVertexAttribute)==32,"vertex attribute ABI");
uint32_t rt_vertex_triangle_count(uint32_t vertices,uint32_t primitive,uint32_t restart);
_Static_assert(sizeof(RtVertexFetch)==1104,"vertex fetch ABI");
_Static_assert(sizeof(RtVertexFetchParameters)==24,"vertex fetch dispatch ABI");
