#pragma once
#include <stdint.h>
// Freeze one unsigned32 specialization constant before linking/optimization.
// Removes its SpecId decoration; returns the new word count, or zero on failure.
uint64_t rt_material_specialize_uint(uint32_t *words,uint64_t count,uint32_t spec_id,uint32_t value);

// Lower native scalar descriptor bindings to indexed descriptor arrays. The
// caller supplies a private uint variable set uniformly across each native
// derivative quad before entering its material function. Set 2 is the wrapper
// interface and stays unchanged. Descriptor contents/lifetimes remain owned by
// the caller. No native arithmetic, resource type or sampling operation changes.
// Existing descriptor arrays are reported unsupported, never flattened by guess.
enum { RT_RESOURCE_TABLE_OK,RT_RESOURCE_TABLE_INVALID,RT_RESOURCE_TABLE_ARRAY,
       RT_RESOURCE_TABLE_MEMORY };
typedef struct { uint32_t set,binding,new_set,new_binding; } RtResourceRebind;
// Remap declarations only, after table lowering. Every native declaration must
// be covered; set2 (the wrapper) cannot be remapped. Failure leaves words intact.
int rt_resource_table_rebind(uint32_t *words,uint64_t count,const RtResourceRebind *map,uint32_t mappings);
// Replace per-slot descriptor rows with shared typed descriptor arrays. A
// read-only uint table at set1/binding0 maps [material row * stride + old binding]
// to the resource index. Input must already have descriptor-array lowering and
// unique slot bindings in set0. Native buffer layouts and image types survive.
uint32_t *rt_resource_table_flatten(const uint32_t *words,uint64_t count,
    const RtResourceRebind *map,uint32_t mappings,uint32_t stride,
    uint64_t *output_count,uint32_t *reason);
uint32_t *rt_resource_table_patch(const uint32_t *words,uint64_t count,
    uint32_t selector,uint64_t *output_count,uint32_t *reason);
// Add a linkable per-hit selector, then lower the library's native resources.
// One fragment library defines it; a paired vertex library imports the same
// variable. The traversal kernel writes it before calling either native stage.
uint32_t *rt_resource_table_library(const uint32_t *words,uint64_t count,
    int define_selector,uint64_t *output_count,uint32_t *reason);

#include "rt_material_shader.h"
uint32_t *rt_material_colour_table_patch(const uint32_t *words,uint64_t count,uint64_t *output_count,
    RtMaterialInterface *face,uint32_t *reason);

uint32_t *rt_material_colour_table_rows_patch(const uint32_t *words,uint64_t count,uint64_t *output_count,
    RtMaterialInterface *face,uint32_t *reason,uint32_t rows);
