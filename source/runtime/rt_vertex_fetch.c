#include "rt_vertex_fetch.h"

uint32_t rt_vertex_triangle_count(uint32_t vertices,uint32_t primitive,uint32_t restart) {
    if (vertices<3 || primitive<4 || primitive>6) return 0;
    if (primitive==4 && !restart) return vertices/3*3;
    // Restart gaps remain degenerate triangles. No GPU readback is needed to
    // size the BLAS; invalid inputs suppress the original vertex program.
    return vertices-2<=UINT32_MAX/3?(vertices-2)*3:0;
}

// Vulkan core VkFormat numeric values are part of the public ABI. Codes below:
// width [0:5], component count [6:8], conversion [9:11], packed10 bit12,
// packed unsigned float bit13, BGRA bit14. Conversion 0..6 follows Vulkan's
// UNORM, SNORM, USCALED, SSCALED, UINT, SINT, SFLOAT ordering.
uint32_t rt_vertex_fetch_format(uint32_t f) {
    static const uint32_t byte_base[]={9,16,23,37},half_base[]={70,77,84,91};
    for (unsigned i=0;i<4;i++) {
        if (f>=byte_base[i] && f<byte_base[i]+6) return 8|((i+1)<<6)|((f-byte_base[i])<<9);
        if (f>=half_base[i] && f<half_base[i]+7) return 16|((i+1)<<6)|((f-half_base[i])<<9);
        uint32_t base=98+i*3;
        if (f>=base && f<base+3) return 32|((i+1)<<6)|((f-base+4)<<9);
    }
    if (f>=44 && f<50) return 8|(4<<6)|((f-44)<<9)|(1<<14);
    if (f>=64 && f<70) return 10|(4<<6)|((f-64)<<9)|(1<<12);
    if (f==122) return 11|(3<<6)|(1<<13);
    return 0;
}
