#pragma once
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t magic;
    uint32_t version, group_count;
    uint64_t mesh_count, vertex_count, index_count;
    uint64_t groups, meshes, vertices, indices, bytes;
} RtPropHeader;
typedef struct {
    uint64_t fingerprint;
    uint32_t prop_count, instance_count;
    uint64_t props, source_group; // v1: zero; v2: original map table index
} RtPropGroup;
typedef struct { uint64_t meshes; uint32_t count,reserved; } RtPropBinding;
typedef struct {
    uint64_t vertex, index;
    uint32_t vertex_count,index_count,material,native_mesh;
} RtPropMesh; // v3 native mesh ordinal + 1; zero is not associated
// Version 4 classifies native alpha-test meshes separately. The high bit is
// not an ordinal and may never turn into an unconditional opaque caster.
#define RT_PROP_MESH_CUTOUT 0x80000000u
#define RT_PROP_MESH_ORDINAL 0x7fffffffu

typedef struct { unsigned char *data; size_t size; } RtPropCache;

// The parser accepts no native pointers or executable content. All offsets,
// element counts, positions and per-mesh indices are checked before publication.
int rt_prop_cache_validate(const void *data,size_t size);
// Native 0x9acb24..0x9acb34 indexes the 64-byte prop table with owner+0x70.
// The LOD signature alone is not unique across the original map's groups.
int rt_prop_cache_group(const RtPropCache *cache,uint32_t source_group,uint64_t lod_fingerprint,uint32_t *group,uint32_t *instances);
const RtPropCache *rt_prop_cache_get(void); // schedules CPU file loading, never waits
void rt_prop_cache_shutdown(void);
