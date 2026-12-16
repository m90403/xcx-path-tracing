#pragma once
#include <stdint.h>
#include <math.h>

// Geometry.flags: bit 0 forward material, bits 1/2 native cull front/back,
// bit 3 reverse geometric facing, bit 4 explicit native facing convention.
// Vulkan framebuffer area uses the negative shoelace sum, hence its sign is
// -det(Pxyw * V) * dot(normal, ray). See Vulkan Basic Polygon Rasterization.
// Include viewport orientation; this also handles reflected camera bases.
static inline uint32_t rt_material_facing_flags(uint32_t cull,int counter_clockwise,
    const float camera[14][4],const float viewport[4]) {
    double m[3][3];const unsigned row[3]={3,4,6};
    for (unsigned r=0;r<3;r++) for (unsigned j=0;j<3;j++) {
        m[r][j]=0;
        for (unsigned k=0;k<3;k++) m[r][j]+=(double)camera[row[r]][k]*camera[k][j];
    }
    double determinant=m[0][0]*(m[1][1]*m[2][2]-m[1][2]*m[2][1])-
        m[0][1]*(m[1][0]*m[2][2]-m[1][2]*m[2][0])+
        m[0][2]*(m[1][0]*m[2][1]-m[1][1]*m[2][0]);
    double orientation=-determinant*(double)viewport[0]*viewport[1];
    if (!isfinite(orientation) || orientation==0) return 0;
    return 16u|((cull&3u)<<1)|(((orientation>0)==!!counter_clockwise)?8u:0u);
}
