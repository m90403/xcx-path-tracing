#pragma once
#include <math.h>
#include <string.h>

// Native 0x9bc940 multiplies each current pose by its remapped inverse bind,
// then stores the first three rows. Preserve its fused operation order.
static inline int rt_bone_palette_matrix(float out[12],const float pose[16],const float bind[16]) {
    float result[12];
    for (unsigned row=0;row<3;row++) for (unsigned col=0;col<4;col++) {
        float value=pose[row]*bind[col*4];
        for (unsigned k=1;k<4;k++) value=fmaf(pose[k*4+row],bind[col*4+k],value);
        if (!isfinite(value)) return 0;result[row*4+col]=value;
    }
    memcpy(out,result,sizeof result);return 1;
}
