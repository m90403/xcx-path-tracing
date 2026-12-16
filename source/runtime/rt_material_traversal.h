#pragma once
#include "rt_resource_table.h"

typedef struct {
    const uint32_t *fragment,*vertex;uint64_t fragment_words,vertex_words;
    const RtResourceRebind *bindings;uint32_t binding_count;
} RtMaterialBankProgram;
// Worker-only exact native function bank. Bindings map each original resource
// to its shared typed slot before flattening; no native sampling is replaced.
uint32_t *rt_material_traversal_bank_patch(const RtMaterialBankProgram *programs,uint32_t count,
    const RtResourceRebind *flat_bindings,uint32_t flat_count,uint32_t resource_stride,
    uint64_t *compiled_words,uint32_t *reason);
uint32_t *rt_material_colour_bank_patch(const RtMaterialBankProgram *programs,uint32_t count,
    const RtResourceRebind *flat_bindings,uint32_t flat_count,uint32_t resource_stride,
    uint64_t *compiled_words,uint32_t *reason);
#include "rt_material_shader.h"
#include "rt_vertex_shader.h"
typedef struct {
    // materials: one resolved RtMaterialOutput per ray (centre lane only).
    // Native evaluation still executes complete derivative quads internally.
    uint64_t rays,instances,draws,geometry,results,materials;
    uint32_t count,instance_count,draw_count,geometry_count,batch,mask;
    uint32_t caster_filter,pad; // caster: 0 all, 1 dynamic, 2 static; pad=1 re-evaluates stored forward layers
    uint64_t layers;uint32_t layer_capacity,layer_reserved;
    float world[3][4]; // native view-to-world rotation, transposed for ray view direction
    uint64_t candidates;uint32_t candidate_words,candidate_reserved;
    uint64_t compact_rays;uint32_t compact_reserved[2]; // optional GPU candidate list
} RtMaterialTraversalParameters;
_Static_assert(sizeof(RtMaterialTraversalParameters)==176,"material traversal parameters ABI");
// Worker-only compilation. Returns ordinary malloc storage, owned by caller.
uint32_t *rt_material_traversal_patch(const uint32_t *fragment,uint64_t words,
    uint64_t *compiled_words,RtMaterialInterface *face,uint32_t *reason);
uint32_t *rt_material_traversal_pair_patch(const uint32_t *fragment,uint64_t words,
    const uint32_t *vertex,uint64_t vertex_words,uint64_t *compiled_words,
    RtMaterialInterface *face,RtVertexInterface *vertex_face,uint32_t *reason);

// Shared-program variant: resource_map in compact_reserved maps original batches
// to representative batch and descriptor slot. The original material ID remains
// in the hit result; only resource selection and traversal scheduling change.
uint32_t *rt_material_traversal_table_patch(const uint32_t *fragment,uint64_t words,
    const uint32_t *vertex,uint64_t vertex_words,uint64_t *compiled_words,
    RtMaterialInterface *face,RtVertexInterface *vertex_face,uint32_t *reason);

uint32_t *rt_material_colour_gather_patch(const uint32_t *fragment,uint64_t words,
    uint64_t *compiled_words,RtMaterialInterface *face,uint32_t *reason,uint32_t rows);
