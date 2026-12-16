#include "rt_hybrid_scene.h"
#include <math.h>

static int finite4(const float v[4]) {
    return isfinite(v[0]) && isfinite(v[1]) && isfinite(v[2]) && isfinite(v[3]);
}
int rt_hybrid_material_valid(const RtHybridMaterial *m,uint32_t texture_count) {
    if (!m || !finite4(m->diffuse) || !finite4(m->specular) || !finite4(m->emission) ||
        !finite4(m->uv_row0) || !finite4(m->uv_row1)) return 0;
    if (m->specular[3]<0 || m->diffuse[3]<0 || m->diffuse[3]>1 || m->emission[3]<0 || m->emission[3]>1) return 0;
    for (unsigned k=0;k<3;k++) if (m->diffuse[k]<0 || m->specular[k]<0 || m->emission[k]<0) return 0;
    for (unsigned k=0;k<4;k++) if (m->textures[k]!=RT_NO_TEXTURE && m->textures[k]>=texture_count) return 0;
    if (m->options[1]!=RT_NO_TEXTURE && m->options[1]>=texture_count) return 0;
    return !(m->options[0]&~(RT_MATERIAL_VALID|RT_ALPHA_TEST|RT_TWO_SIDED));
}
int rt_hybrid_geometry_valid(const RtHybridVertex *v,size_t nv,const uint32_t *indices,size_t ni,
                             const RtHybridMesh *meshes,size_t nm,size_t material_count) {
    if ((nv && !v) || (ni && !indices) || (nm && !meshes) || nv>UINT32_MAX || ni>UINT32_MAX) return 0;
    for (size_t i=0;i<nv;i++) {
        if (!finite4(v[i].position) || v[i].position[3]!=1 || !finite4(v[i].normal) ||
            !finite4(v[i].tangent) || !finite4(v[i].uv) || !finite4(v[i].color)) return 0;
        double n=0;for (unsigned k=0;k<3;k++) n+=(double)v[i].normal[k]*v[i].normal[k];
        if (!(n>0)) return 0;
    }
    for (size_t i=0;i<nm;i++) {
        const RtHybridMesh *m=meshes+i;
        if (m->material>=material_count || m->vertex>=nv || m->index>ni || m->triangles>(ni-m->index)/3) return 0;
        for (size_t j=0;j<(size_t)m->triangles*3;j++) if (indices[m->index+j]>=nv-m->vertex) return 0;
    }
    return 1;
}
