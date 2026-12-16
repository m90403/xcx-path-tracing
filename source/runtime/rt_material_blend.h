#pragma once
#include "nvn_obj.h"
#include <stdint.h>
#include <string.h>
// Explicit GPU encoding, independent of the compiler's native bitfield layout.
// RGB/alpha factors occupy seven bits each. Equations occupy three bits each;
// bit 6 enables blending, bits 8..11 select writable colour components.
typedef struct { uint32_t factors,control;float constant[4]; } RtMaterialBlend;
// Additive source radiance must be independent of the incident background.
// Multiplicative/destination-dependent materials are not area emitters.
static inline int rt_material_blend_additive(uint32_t factors,uint32_t control) {
    if (!(control&64u) || !(control&(7u<<8)) || (control&7u)!=NVN_BLEND_EQUATION_ADD ||
        ((factors>>7)&127u)!=NVN_BLEND_FUNC_ONE) return 0;
    switch (factors&127u) {
    case 2:case 3:case 4:case 5:case 6:case 16:case 17:case 18:case 19:case 97:case 98:case 99:case 100:return 1;
    default:return 0;
    }
}
static inline RtMaterialBlend rt_material_blend_capture(blend_st blend,color_st color,
    chmask_st mask,unsigned target,const float constant[4]) {
    RtMaterialBlend value={0};
    if (target>=8) return value;
    value.factors=(uint32_t)blend.src_rgb|((uint32_t)blend.dst_rgb<<7)|
        ((uint32_t)blend.src_a<<14)|((uint32_t)blend.dst_a<<21);
    value.control=(uint32_t)blend.eq_rgb|((uint32_t)blend.eq_a<<3)|
        (((color.blend_en>>target)&1u)<<6)|(((mask.mask>>(target*4))&15u)<<8);
    memcpy(value.constant,constant,sizeof value.constant);return value;
}
