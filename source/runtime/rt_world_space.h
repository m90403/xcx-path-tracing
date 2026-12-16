#pragma once
#include <math.h>
#include <string.h>

// The native camera stores three row-major affine inverse-view rows. Rays and
// TLAS instances use this same snapshot with a common camera-relative origin.
// A rigid transform preserves ray distances, normal lengths and origin biases.
static inline int rt_world_camera_valid(const float camera[14][4]) {
    const float (*inverse)[4]=camera+11;
    for (unsigned r=0;r<3;r++) {
        for (unsigned c=0;c<4;c++)
            if (!isfinite(inverse[r][c]) || !isfinite(camera[r][c])) return 0;
        for (unsigned c=0;c<3;c++) {
            float product=0,orthogonal=0;
            for (unsigned k=0;k<3;k++) {
                product+=camera[r][k]*inverse[k][c];
                orthogonal+=inverse[r][k]*inverse[c][k];
            }
            // Float matrix construction introduces round-off, not camera scale.
            if (fabsf(product-(r==c))>2e-4f || fabsf(orthogonal-(r==c))>2e-4f) return 0;
        }
        float translation=camera[r][3], magnitude=fabsf(translation);
        for (unsigned k=0;k<3;k++) {
            float term=camera[r][k]*inverse[k][3];
            translation+=term; magnitude+=fabsf(term);
        }
        if (fabsf(translation)>1e-5f*(1+magnitude)) return 0;
    }
    return 1;
}

static inline void rt_world_transform(float out[3][4],const float camera[14][4]) {
    memcpy(out,camera+11,12*sizeof(float));
    // Keep world orientation, but do not add large world coordinates to short
    // shadow/AO rays. Persistent objects must subtract this same camera origin
    // from their world translation before entering the TLAS. Dynamic BLASes
    // already contain camera-relative view vertices, so need rotation only.
    out[0][3]=out[1][3]=out[2][3]=0;
}

static inline int rt_world_placement(float out[3][4],const float world[16],const float camera[14][4]) {
    for (unsigned r=0;r<3;r++) {
        for (unsigned c=0;c<3;c++) out[r][c]=world[c*4+r];
        out[r][3]=(float)((double)world[12+r]-(double)camera[11+r][3]);
        for (unsigned c=0;c<4;c++) if (!isfinite(out[r][c])) return 0;
    }
    return 1;
}

// Native 0x9f88dc..0x9f8a30 packs an ordinary prop as three model-view
// rows plus opacity. Subtract the common origin before rotation, in double
// precision, as the original does; never rebase an already rounded view vertex.
// Flag 0x4 additionally uses the owned native animation palette. Flag 0x8
// uses this transform before its camera-proximity fade: secondary rays retain
// the resident placement rather than the raster-only hiding transform.
static inline int rt_world_instance(float out[13],const float world[16],const float camera[14][4],float opacity) {
    if (!rt_world_camera_valid(camera) || !isfinite(opacity)) return 0;
    for (unsigned r=0;r<3;r++) {
        for (unsigned c=0;c<3;c++) {
            double value=0;for (unsigned k=0;k<3;k++) value+=(double)camera[r][k]*world[c*4+k];
            out[r*4+c]=(float)value;if (!isfinite(out[r*4+c])) return 0;
        }
        double value=0;for (unsigned k=0;k<3;k++)
            value+=(double)camera[r][k]*((double)world[12+k]-(double)camera[11+k][3]);
        out[r*4+3]=(float)value;if (!isfinite(out[r*4+3])) return 0;
    }
    out[12]=opacity;return 1;
}

// Original object constants produced by 0x99e4c0: clip rows, world rows,
// view rows, opacity/relative position, and translation-free clip rows.
// Preserve opacity at 0xa0; it belongs to the native material/visibility state.
static inline int rt_world_object_uniform(float out[60],const float world[16],const float camera[14][4]) {
    float view[13],next[60];
    if (!rt_world_instance(view,world,camera,1)) return 0;
    memcpy(next,out,sizeof next);
    for (unsigned r=0;r<3;r++) for (unsigned c=0;c<4;c++) {
        next[16+r*4+c]=world[c*4+r];next[28+r*4+c]=view[r*4+c];
    }
    for (unsigned r=0;r<3;r++) next[41+r]=(float)((double)world[12+r]-(double)camera[11+r][3]);
    for (unsigned r=0;r<4;r++) for (unsigned c=0;c<4;c++) {
        double clip=0,rotation=0;
        for (unsigned k=0;k<4;k++) {
            float v=k==3?(c==3?1:0):view[k*4+c];
            float basis=k==3?(c==3?1:0):(c==3?0:view[k*4+c]);
            clip+=(double)camera[3+r][k]*v;rotation+=(double)camera[3+r][k]*basis;
        }
        next[r*4+c]=(float)clip;next[44+r*4+c]=(float)rotation;
    }
    for (unsigned i=0;i<60;i++) if (!isfinite(next[i])) return 0;
    memcpy(out,next,sizeof next);return 1;
}
