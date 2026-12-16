#pragma once
#include <stdint.h>
typedef struct { uint32_t identity[4];float colour[4],secondary[4],normal_shadow[4],surface[4],local_light[4]; } RtMaterialLayer;
typedef struct { uint32_t count,overflow,reserved[2]; } RtMaterialLayerHeader;
_Static_assert(sizeof(RtMaterialLayer)==96,"native transparent layer ABI");
_Static_assert(sizeof(RtMaterialLayerHeader)==16,"native transparent layer header ABI");
static inline uint64_t rt_material_layer_stride(uint32_t capacity) {
    if (capacity & 0x80000000u) return 32; // shadow-only transmission accumulator
    return sizeof(RtMaterialLayerHeader)+(uint64_t)capacity*sizeof(RtMaterialLayer);
}
