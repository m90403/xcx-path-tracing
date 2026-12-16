#include "rt_material_gather.h"
#include <string.h>
int rt_material_link(RtMaterialGeometry *g,const RtVertexCaptureLayout *v,const RtMaterialInterface *f) {
    if (!g || !v || !f || !v->stride || v->stride%4) return 0;
    memset(g->offsets,0xff,sizeof g->offsets);memset(g->modes,0xff,sizeof g->modes);g->stride=v->stride;
    g->flags=(g->flags&~(63u<<26))|((f->shadow_input&63u)<<26);
    g->flags=(g->flags&~((63u<<8)|(15u<<16)))|((f->local_input&63u)<<8)|((f->surface_output&15u)<<16);
    g->flags=(g->flags&~(63u<<20))|((f->view_input&63u)<<20);
    for (unsigned location=0;location<32;location++) for (unsigned component=0;component<4;component++) {
        uint32_t type=f->input_type[location][component];if (type==UINT32_MAX) continue;
        uint32_t offset=v->offset[location][component],mode=f->interpolation[location][component];
        if (type>2 || offset==UINT32_MAX || offset%4 || offset>v->stride-4 || v->type[location][component]!=type ||
            mode&~3u || (type && !(mode&1))) return 0;
        g->offsets[location][component]=offset;g->modes[location][component]=mode|(type<<8);
    }
    return 1;
}

int rt_material_vertex_link(RtMaterialGeometry *g,const RtVertexInterface *v,const RtMaterialInterface *f) {
    if (!v) return 0;
    RtVertexCaptureLayout layout={.stride=sizeof(RtVertexOutput)};
    memset(layout.offset,0xff,sizeof layout.offset);memset(layout.type,0xff,sizeof layout.type);
    for (unsigned i=0;i<32;i++) for (unsigned k=0;k<4;k++) if (v->output_type[i][k]!=UINT32_MAX) {
        layout.offset[i][k]=i*16+k*4;layout.type[i][k]=v->output_type[i][k];
    }
    return rt_material_link(g,&layout,f);
}

uint32_t rt_material_compact_vertex_layout(RtMaterialGeometry *g) {
    uint32_t mask=0,offset=0;
    for(unsigned location=0;location<32;location++) {
        int used=0;for(unsigned c=0;c<4;c++)used|=g->modes[location][c]!=UINT32_MAX;
        if(!used)continue;mask|=1u<<location;
        for(unsigned c=0;c<4;c++)if(g->modes[location][c]!=UINT32_MAX)g->offsets[location][c]=offset+c*4;
        offset+=16;
    }
    g->stride=offset?offset:16;return mask;
}
