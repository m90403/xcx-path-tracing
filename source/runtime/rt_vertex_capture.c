#include "rt_vertex_capture.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
typedef struct { uint32_t scalar,components,pointee,storage,location,component,width,kind; } Id;
typedef struct { uint32_t variable,offset; } Output;
int rt_vertex_capture_filter(const RtVertexCaptureLayout *source,uint32_t locations,RtVertexCaptureLayout *out) {
    if (!source || !out) return 0;
    RtVertexCaptureLayout next={0};memset(next.offset,0xff,sizeof next.offset);
    for (uint32_t l=0;l<32;l++) if (locations&(1u<<l)) {
        for (uint32_t c=0;c<4;c++) if (source->offset[l][c]!=UINT32_MAX) {
            next.offset[l][c]=next.stride;next.type[l][c]=source->type[l][c];
            next.stride+=4;next.locations|=1u<<l;
        }
    }
    *out=next;return next.stride!=0;
}
static uint32_t *patch(const uint32_t *w,uint64_t n,uint64_t *out,RtVertexCaptureLayout *layout,uint32_t maximum,
    const RtVertexCaptureLayout *expected) {
    if (!w || !out || !layout || n<5 || w[0]!=0x07230203 || !w[3] || n>SIZE_MAX/4-1600) return NULL;
    if ((uint64_t)w[3]>SIZE_MAX/sizeof(Id)) return NULL;
    Id *ids=calloc(w[3],sizeof *ids);if (!ids) return NULL;
    uint32_t entry=0,block=0,member=0,position=0;int valid=1;
    for (uint32_t i=0;i<w[3];i++) ids[i].location=UINT32_MAX;
    for (uint64_t i=5;i<n;) {
        uint32_t len=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if (!len || len>n-i) { valid=0;break; }
        if (op==15 && len>=4) { if (a[0]!=0) { valid=0;break; }entry=a[1]; }
        if (op==16 && len>=3 && a[1]==11) { valid=0;break; }
        if (op==72 && len==5 && a[2]==11 && a[3]==0) { block=a[0];member=a[1]; }
        if (op==71 && len==4 && a[0]<w[3]) {
            if (a[1]==30) ids[a[0]].location=a[2];
            if (a[1]==31) ids[a[0]].component=a[2];
            if (a[1]==36 || a[1]==37) { valid=0;break; }
        }
        if ((op==21 || op==22) && len>=(op==21?4u:3u) && a[0]<w[3]) {
            ids[a[0]].scalar=a[0];ids[a[0]].components=1;ids[a[0]].width=a[1];
            ids[a[0]].kind=op==22?0:a[2]?1:2;
        }
        if (op==23 && len==4 && a[0]<w[3] && a[1]<w[3]) { ids[a[0]].scalar=a[1];ids[a[0]].components=a[2]; }
        if (op==32 && len==4 && a[0]<w[3]) { ids[a[0]].storage=a[1];ids[a[0]].pointee=a[2]; }
        if (op==59 && len>=4 && a[1]<w[3]) { ids[a[1]].pointee=a[0];ids[a[1]].storage=a[2]; }
        i+=len;
    }
    if (!valid || !entry || !block || block>=w[3]) goto failed;
    for (uint32_t id=1;id<w[3];id++) if (ids[id].storage==3 && ids[id].location!=UINT32_MAX &&
        (ids[id].location>=32 || ids[id].component>=4)) goto failed;
    Output outputs[128];uint32_t count=0,stride=0;
    memset(layout,0,sizeof *layout);memset(layout->offset,0xff,sizeof layout->offset);
    // Deterministic location/component order, independent of SPIR-V ID ordering.
    for (uint32_t location=0;location<32;location++) for (uint32_t component=0;component<4;component++) {
        for (uint32_t id=1;id<w[3];id++) {
            Id *variable=ids+id;
            if (variable->storage!=3 || variable->location!=location || variable->component!=component) continue;
            // Pipeline linking can synthesize extra raster outputs. They are
            // not part of the original capture allocation/decoder contract.
            if (expected && expected->offset[location][component]==UINT32_MAX) continue;
            uint32_t pointer=variable->pointee;
            if (pointer>=w[3] || ids[pointer].pointee>=w[3]) goto failed;
            Id *type=ids+ids[pointer].pointee;
            if (!type->scalar || type->scalar>=w[3] || ids[type->scalar].width!=32 || !type->components || type->components>4-component) goto failed;
            for (uint32_t k=0;k<type->components;k++) {
                if (layout->offset[location][component+k]!=UINT32_MAX) goto failed;
                layout->offset[location][component+k]=stride+k*4;
                layout->type[location][component+k]=ids[type->scalar].kind;
            }
            outputs[count++]=(Output){id,stride};stride+=type->components*4;layout->locations|=1u<<location;
        }
    }
    for (uint32_t id=1;id<w[3];id++) if (ids[id].storage==3 && ids[id].pointee<w[3] && ids[ids[id].pointee].pointee==block) position=id;
    if (!position || !stride || stride>maximum) goto failed;
    layout->stride=stride;
    if (expected && memcmp(expected,layout,sizeof *layout)) goto failed;
    uint64_t added=18+(uint64_t)count*12;
    uint32_t *p=malloc((size_t)(n+added)*4);if (!p) goto failed;
    memcpy(p,w,20);uint64_t at=5;int cap=0,mode=0,deco=0;
    for (uint64_t i=5;i<n;) {
        uint32_t len=w[i]>>16,op=w[i]&65535;
        if (!cap && op!=17) { p[at++]=(2u<<16)|17;p[at++]=53;cap=1; }
        if (!mode && op!=17 && op!=10 && op!=11 && op!=14 && op!=15 && op!=16) {
            p[at++]=(3u<<16)|16;p[at++]=entry;p[at++]=11;mode=1;
        }
        if (!deco && op>=19 && op<=39) {
            p[at++]=(4u<<16)|71;p[at++]=position;p[at++]=36;p[at++]=0;
            p[at++]=(4u<<16)|71;p[at++]=position;p[at++]=37;p[at++]=16;
            p[at++]=(5u<<16)|72;p[at++]=block;p[at++]=member;p[at++]=35;p[at++]=0;
            for (uint32_t k=0;k<count;k++) {
                p[at++]=(4u<<16)|71;p[at++]=outputs[k].variable;p[at++]=36;p[at++]=1;
                p[at++]=(4u<<16)|71;p[at++]=outputs[k].variable;p[at++]=37;p[at++]=stride;
                p[at++]=(4u<<16)|71;p[at++]=outputs[k].variable;p[at++]=35;p[at++]=outputs[k].offset;
            }
            deco=1;
        }
        memcpy(p+at,w+i,len*4);at+=len;i+=len;
    }
    free(ids);*out=at;return p;
failed:
    free(ids);memset(layout,0,sizeof *layout);return NULL;
}
uint32_t *rt_vertex_capture_patch(const uint32_t *w,uint64_t n,uint64_t *out,RtVertexCaptureLayout *layout,uint32_t maximum) {
    return patch(w,n,out,layout,maximum,NULL);
}
uint32_t *rt_vertex_capture_patch_layout(const uint32_t *w,uint64_t n,uint64_t *out,const RtVertexCaptureLayout *expected,uint32_t maximum) {
    if (!expected || !expected->stride) return NULL;
    RtVertexCaptureLayout actual;return patch(w,n,out,&actual,maximum,expected);
}
