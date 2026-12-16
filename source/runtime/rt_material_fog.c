#include "rt_material_fog.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>

typedef struct {
    uint32_t at,type,element,components,width,storage,location,component,binding,set,stride;
} FogId;
typedef struct { const uint32_t *w;size_t count;uint32_t bound,glsl,labels,first_branch,last_label;int linear_survivor;FogId *ids;uint8_t *memo; } Graph;
typedef struct { uint32_t id,lane; } Value;
typedef struct { uint32_t root,type,offset; } Pointer;
static const uint32_t *instruction(const Graph *g,uint32_t id) {
    return id && id<g->bound && g->ids[id].at?g->w+g->ids[id].at:NULL;
}
// Alpha-test branches have one surviving path. Recognise that precise shape,
// rather than treating arbitrary multi-block programs as straight-line code.
// A discarded block contains no stores and cannot change a surviving value.
static int linear_survivor(const uint32_t *w,size_t n,uint32_t bound,uint32_t stage) {
    uint32_t *labels=calloc(bound,sizeof *labels);
    uint8_t *discard=calloc(bound,1);
    if (!labels || !discard) { free(labels);free(discard);return 0; }
    uint32_t blocks=0,current=0,functions=0;int valid=1,only_discard=0;
    for (size_t i=5;i<n;i+=w[i]>>16) {
        const uint32_t *p=w+i;unsigned op=p[0]&65535,len=p[0]>>16;
        if (op==54) functions++;
        if (op==248 && len==2) {
            if (p[1]>=bound || blocks>=bound) { valid=0;break; }
            labels[blocks++]=p[1];current=p[1];only_discard=1;
        } else if (current && (op==252 || op==4416)) {
            if (only_discard && stage==4) discard[current]=1;
        } else if (current && op==5380) {
            if (only_discard && stage==4) discard[current]=2;
        } else if (current && discard[current] && op!=249 && op!=8 && op!=317 && op!=56) {
            valid=0;break;
        } else if (op!=8 && op!=317 && op!=56) only_discard=0; // debug line markers
    }
    if (functions!=1 || !blocks || discard[labels[0]]) valid=0;
    uint32_t block=0,merge=0,next=0;int terminated=1;current=0;
    for (size_t i=5;valid && i<n;i+=w[i]>>16) {
        const uint32_t *p=w+i;unsigned op=p[0]&65535,len=p[0]>>16;
        if (op==248) {
            if (!terminated) { valid=0;break; }
            current=p[1];merge=0;terminated=discard[current]==1;
            while (block<blocks && labels[block]!=current) block++;
            uint32_t following=block+1;
            while (following<blocks && discard[labels[following]]) following++;
            next=following<blocks?labels[following]:0;
        } else if (!current) continue;
        else if (discard[current]) {
            if (op==249) { valid=len==2 && next && p[1]==next;terminated=1; }
            continue;
        }
        else if (op==247 && len==3) merge=p[1];
        else if (op==249 && len==2) { valid=next && p[1]==next;terminated=1; }
        else if (op==250 && len>=4) {
            if (p[2]>=bound || p[3]>=bound) { valid=0;break; }
            valid=next && merge==next &&
                ((p[2]==next && discard[p[3]]) || (p[3]==next && discard[p[2]]));
            terminated=1;
        } else if (op==253) { valid=next==0;terminated=1; }
        else if (op==246 || op==251 || op==252 || op==254 || op==255 || op==4416) valid=0;
    }
    free(labels);free(discard);return valid && terminated;
}
static int graph(Graph *g,const uint32_t *w,size_t n,uint32_t stage) {
    memset(g,0,sizeof *g);
    size_t bytes;
    if (!w || n<5 || w[0]!=0x07230203 || !w[3] || n>UINT32_MAX ||
        __builtin_mul_overflow((size_t)w[3],sizeof(FogId)+4,&bytes)) return 0;
    g->w=w;g->count=n;g->bound=w[3];g->ids=calloc(g->bound,sizeof *g->ids+4);if (!g->ids) return 0;
    g->first_branch=(uint32_t)n;
    g->memo=(uint8_t*)(g->ids+g->bound);
    for (uint32_t i=0;i<g->bound;i++) g->ids[i].location=g->ids[i].binding=UINT32_MAX;
    unsigned entries=0;
    for (size_t i=5;i<n;) {
        uint32_t len=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if (!len || len>n-i) goto fail;
        if ((op==248 && len!=2) || (op==54 && len!=5) || (op==247 && len!=3) ||
            (op==249 && len!=2) || (op==250 && len!=4 && len!=6) ||
            ((op==252 || op==253 || op==4416 || op==5380) && len!=1)) goto fail;
        if (op==15) { if (len<4 || a[0]!=stage) goto fail;entries++; }
        if (op==248) { g->labels++;g->last_label=(uint32_t)i; }
        if ((op==249 || op==250 || op==251) && g->first_branch==n) g->first_branch=(uint32_t)i;
        if (op==11 && len>=6 && memcmp(a+1,"GLSL.std.450",13)==0) g->glsl=a[0];
        uint32_t id=0;
        if (op>=19 && op<=33 && len>=2) id=a[0];
        else if ((op==12 || (op>=41 && op<=52) || op==55 || op==57 || op==59 || op==61 ||
            (op>=65 && op<=70) || (op>=77 && op<=84) || (op>=86 && op<=98) ||
            (op>=100 && op<=107) || (op>=109 && op<=215) || op==245) && len>=3) {
            id=a[1];if (id>=g->bound || a[0]>=g->bound) goto fail;g->ids[id].type=a[0];
        }
        if (id) { if (id>=g->bound) goto fail;g->ids[id].at=(uint32_t)i; }
        if (op==20 && id) g->ids[id].components=1;
        if ((op==21 || op==22) && len>=3 && id) { g->ids[id].components=1;g->ids[id].width=a[1]; }
        if (op==23 && len==4 && id) { g->ids[id].element=a[1];g->ids[id].components=a[2]; }
        if ((op==28 || op==29) && len>=3 && id) g->ids[id].element=a[1];
        if (op==30 && len==3 && id) g->ids[id].element=a[1]; // one-member native uniform block
        if (op==32 && len==4 && id) { g->ids[id].element=a[2];g->ids[id].storage=a[1]; }
        if (op==59 && len>=4 && id) g->ids[id].storage=a[2];
        if (op==71 && len==4 && a[0]<g->bound) {
            if (a[1]==30) g->ids[a[0]].location=a[2];
            if (a[1]==31) g->ids[a[0]].component=a[2];
            if (a[1]==33) g->ids[a[0]].binding=a[2];
            if (a[1]==34) g->ids[a[0]].set=a[2];
            if (a[1]==6) g->ids[a[0]].stride=a[2];
        }
        i+=len;
    }
    if (entries!=1) goto fail;
    g->linear_survivor=linear_survivor(w,n,g->bound,stage);
    return 1;
fail: free(g->ids);g->ids=NULL;return 0;
}
static int literal(const Graph *g,uint32_t id,uint32_t *value) {
    const uint32_t *p=instruction(g,id);
    if (!p || (p[0]&65535)!=43 || (p[0]>>16)!=4) return 0;
    *value=p[3];return 1;
}
static int pointer(const Graph *g,uint32_t id,Pointer *out,unsigned depth) {
    const uint32_t *p=instruction(g,id);if (!p || depth>256) return 0;
    unsigned op=p[0]&65535,len=p[0]>>16;
    if (op==59 && g->ids[id].type<g->bound) {
        *out=(Pointer){id,g->ids[g->ids[id].type].element,0};return out->type<g->bound;
    }
    if ((op!=65 && op!=66) || len<5 || !pointer(g,p[3],out,depth+1)) return 0;
    for (unsigned i=4;i<len;i++) {
        uint32_t at;const uint32_t *type=instruction(g,out->type);
        if (!type || !literal(g,p[i],&at)) return 0;
        unsigned kind=type[0]&65535;uint64_t offset=out->offset;
        if (kind==30 && (type[0]>>16)==3 && !at) {
            // The native block must explicitly place its sole array at zero.
            int zero=0;
            for (size_t k=5;k<g->count;k+=g->w[k]>>16) {
                const uint32_t *d=g->w+k;
                if ((d[0]&65535)==72 && (d[0]>>16)==5 && d[1]==out->type && d[2]==0 && d[3]==35 && d[4]==0) zero=1;
            }
            if (!zero) return 0;
        } else if ((kind==28 || kind==29) && g->ids[out->type].stride) offset+=(uint64_t)at*g->ids[out->type].stride;
        else if (kind==23 && at<g->ids[out->type].components) offset+=(uint64_t)at*4;
        else return 0;
        out->type=g->ids[out->type].element;
        if (out->type>=g->bound || offset>UINT32_MAX) return 0;
        out->offset=(uint32_t)offset;
    }
    return 1;
}
static unsigned components(const Graph *g,uint32_t id) {
    return id<g->bound && g->ids[id].type<g->bound?g->ids[g->ids[id].type].components:0;
}
static Value simplify(const Graph *g,Value v) {
    for (unsigned step=0;step<256;step++) {
        const uint32_t *p=instruction(g,v.id);if (!p) return (Value){0,0};
        unsigned op=p[0]&65535,len=p[0]>>16;
        if (op==61 && len>=4) {
            Pointer ptr;
            if (!pointer(g,p[3],&ptr,0) || g->ids[ptr.root].storage!=7 || ptr.offset%4) return v;
            Value replacement={0,0};unsigned lane=ptr.offset/4+v.lane;
            uint32_t load_block=0,current_block=0;
            if (!g->linear_survivor) for (size_t i=5;i<g->ids[v.id].at;i+=g->w[i]>>16)
                if ((g->w[i]&65535)==248) load_block=(uint32_t)i;
            for (size_t i=5;i<g->ids[v.id].at;i+=g->w[i]>>16) {
                const uint32_t *s=g->w+i;Pointer dst;
                if ((s[0]&65535)==248) current_block=(uint32_t)i;
                if ((s[0]&65535)!=62 || (s[0]>>16)!=3 || !pointer(g,s[1],&dst,0) || dst.root!=ptr.root || dst.offset%4) continue;
                unsigned start=dst.offset/4,n=components(g,s[2]);
                if (lane>=start && lane-start<n) {
                    // Entry-block and same-block stores dominate this load.
                    // Other assignments invalidate an earlier candidate until
                    // a later dominating store overwrites it.
                    replacement=!g->linear_survivor && i>=g->first_branch && current_block!=load_block?
                        (Value){0,0}:(Value){s[2],lane-start};
                }
            }
            if (!replacement.id) return v;
            v=replacement;
        }
        else if (op==83 && len==4) v.id=p[3];
        else if (op==81 && len==5 && v.lane==0) { v.id=p[3];v.lane=p[4]; }
        else if (op==82 && len==6 && components(g,p[3])==1 && p[5]<components(g,p[4])) {
            if (v.lane==p[5]) { v.id=p[3];v.lane=0; } else v.id=p[4];
        }
        else if (op==80 && len>=4) {
            unsigned k;
            for (k=3;k<len;k++) {
                unsigned n=components(g,p[k]);if (!n) return (Value){0,0};
                if (v.lane<n) { v.id=p[k];break; }v.lane-=n;
            }
            if (k==len) return (Value){0,0};
        } else if (op==79 && len>=6 && v.lane<len-5) {
            uint32_t at=p[5+v.lane],n=components(g,p[3]);
            if (!n || at==UINT32_MAX) return (Value){0,0};
            v.id=at<n?p[3]:p[4];v.lane=at<n?at:at-n;
        } else return v;
    }
    return (Value){0,0};
}
static int input(const Graph *g,Value v,uint32_t *location,uint32_t *lane) {
    v=simplify(g,v);const uint32_t *p=instruction(g,v.id);Pointer ptr;
    if (!p || (p[0]&65535)!=61 || (p[0]>>16)<4 || !pointer(g,p[3],&ptr,0) ||
        g->ids[ptr.root].storage!=1 || g->ids[ptr.root].location>=32 || ptr.offset%4) return 0;
    *location=g->ids[ptr.root].location;*lane=g->ids[ptr.root].component+ptr.offset/4+v.lane;
    return *lane<4;
}
static int depends(const Graph *g,Value v,const RtMaterialFogRange *ranges,size_t count,unsigned depth);
static int depends_impl(const Graph *g,Value v,const RtMaterialFogRange *ranges,size_t count,unsigned depth) {
    if (depth>256) return 0;v=simplify(g,v);
    const uint32_t *p=instruction(g,v.id);if (!p) return 0;
    unsigned op=p[0]&65535,len=p[0]>>16;
    if (op==61 && len>=4) {
        Pointer ptr;if (!pointer(g,p[3],&ptr,0) || g->ids[ptr.root].storage!=2 || g->ids[ptr.root].set!=0) return 0;
        uint64_t byte=(uint64_t)ptr.offset+v.lane*4;
        for (size_t i=0;i<count;i++) if (ranges[i].slot==g->ids[ptr.root].binding &&
            byte>=ranges[i].begin && byte+4<=ranges[i].end) return 1;
        return 0;
    }
    unsigned first;
    if (op==12 && len>=6 && p[3]==g->glsl) first=5;
    else if (op>=109 && op<=215) first=3;
    else return 0;
    for (unsigned i=first;i<len;i++) {
        unsigned n=components(g,p[i]);
        if (n==1) { if (depends(g,(Value){p[i],0},ranges,count,depth+1)) return 1; }
        else if (components(g,v.id)>1 && v.lane<n) {
            if (depends(g,(Value){p[i],v.lane},ranges,count,depth+1)) return 1;
        } else for (unsigned j=0;j<n && j<4;j++) if (depends(g,(Value){p[i],j},ranges,count,depth+1)) return 1;
    }
    return 0;
}
static int depends(const Graph *g,Value v,const RtMaterialFogRange *ranges,size_t count,unsigned depth) {
    v=simplify(g,v);if (!v.id || v.lane>=4 || depth>256) return 0;
    uint8_t *memo=g->memo+4ull*v.id+v.lane;
    if (*memo) return *memo==2;
    *memo=3;int result=depends_impl(g,v,ranges,count,depth);*memo=result?2:1;return result;
}
uint32_t rt_vertex_fog_locations(const uint32_t *words,size_t count,const RtMaterialFogRange *ranges,size_t n) {
    Graph g;if (!ranges || !n || !graph(&g,words,count,0)) return 0;
    // Only a single basic block establishes last-store dominance here. A
    // conditional/looping shader needs a separate control-flow proof.
    if (g.labels!=1) { free(g.ids);return 0; }
    uint8_t seen[32]={0},bad[32]={0};
    for (size_t i=5;i<count;i+=words[i]>>16) {
        const uint32_t *p=words+i;Pointer ptr;
        if ((p[0]&65535)!=62 || (p[0]>>16)!=3 || !pointer(&g,p[1],&ptr,0) || g.ids[ptr.root].storage!=3) continue;
        unsigned loc=g.ids[ptr.root].location,first=g.ids[ptr.root].component+ptr.offset/4,k=components(&g,p[2]);
        if (loc>=32 || ptr.offset%4 || first>=4 || !k || k>4-first) continue;
        for (unsigned j=0;j<k;j++) {
            seen[loc]|=1u<<(first+j);
            if (!depends(&g,(Value){p[2],j},ranges,n,0)) bad[loc]|=1u<<(first+j);
            else bad[loc]&=~(1u<<(first+j));
        }
    }
    uint32_t mask=0;for (unsigned i=0;i<32;i++) if (seen[i]==15 && !bad[i]) mask|=1u<<i;
    free(g.ids);return mask;
}
static int equal(const Graph *g,Value a,Value b) {
    a=simplify(g,a);b=simplify(g,b);return a.id && a.id==b.id && a.lane==b.lane;
}
static int negative(const Graph *g,Value a,Value b) {
    a=simplify(g,a);const uint32_t *p=instruction(g,a.id);
    return p && (p[0]&65535)==127 && (p[0]>>16)==4 && equal(g,(Value){p[3],a.lane},b);
}
static uint32_t unfog(const Graph *g,Value value,uint32_t mask,unsigned channel) {
    value=simplify(g,value);const uint32_t *p=instruction(g,value.id);
    if (!p || (p[0]&65535)!=12 || (p[0]>>16)!=8 || p[3]!=g->glsl || p[4]!=50 || components(g,value.id)!=1) return 0;
    uint32_t loc,alpha;
    if (!input(g,(Value){p[6],0},&loc,&alpha) || alpha!=3 || !(mask&(1u<<loc))) return 0;
    Value base={p[7],0},delta=simplify(g,(Value){p[5],0});const uint32_t *d=instruction(g,delta.id);
    if (!d || (d[0]>>16)!=5) return 0;
    Value color={0,0};
    if ((d[0]&65535)==131 && equal(g,(Value){d[4],0},base)) color=(Value){d[3],0};
    if ((d[0]&65535)==129) {
        if (negative(g,(Value){d[3],0},base)) color=(Value){d[4],0};
        else if (negative(g,(Value){d[4],0},base)) color=(Value){d[3],0};
    }
    uint32_t location,lane;
    if (!input(g,color,&location,&lane) || location!=loc || lane!=channel) return 0;
    return base.id;
}
uint32_t *rt_material_remove_primary_fog(const uint32_t *words,size_t count,uint32_t mask,size_t *output_count) {
    Graph g;if (!mask || !output_count || !graph(&g,words,count,4)) return NULL;
    if (!g.linear_survivor) { free(g.ids);return NULL; }
    uint32_t *result=count<=SIZE_MAX/4?malloc(count*4):NULL;if (!result) { free(g.ids);return NULL; }
    memcpy(result,words,count*4);unsigned seen=0;int failed=0;size_t stores[3]={0};
    for (size_t i=5;i<count;i+=words[i]>>16) {
        const uint32_t *p=words+i;Pointer ptr;
        if ((p[0]&65535)!=62 || (p[0]>>16)!=3 || !pointer(&g,p[1],&ptr,0) || g.ids[ptr.root].storage!=3 || g.ids[ptr.root].location!=0) continue;
        unsigned first=g.ids[ptr.root].component+ptr.offset/4,k=components(&g,p[2]);
        if (first==3 && k==1) continue;
        // Scalar final stores permit an exact rewrite without changing any
        // intermediate shared with alpha. Earlier vector initialization is
        // harmless when every RGB lane is subsequently overwritten.
        if (ptr.offset%4 || first>=4 || !k || k>4-first) { failed=1;break; }
        for (unsigned j=0;j<k && first+j<3;j++) { stores[first+j]=k==1?i:0;seen|=1u<<(first+j); }
    }
    if (!failed && seen==7) for (unsigned j=0;j<3;j++) {
        size_t at=stores[j];if (!at) { failed=1;break; }
        uint32_t value=words[at+2],base=unfog(&g,(Value){value,0},mask,j);
        if (!base || g.ids[base].type!=g.ids[value].type) { failed=1;break; }
        result[at+2]=base;
    }
    free(g.ids);
    if (failed || seen!=7) { free(result);return NULL; }
    *output_count=count;return result;
}

typedef struct UnlitProof {
    Graph graph;
    const RtMaterialAllowedResource *resources;
    size_t resource_count;
    struct UnlitProof *vertex;
    Value outputs[32][4];
    int all_paths; // dependency union, never a last-store/dominance assumption
    const uint8_t *satisfied; // component dependencies replaced by proven private inputs
} UnlitProof;
static int unlit_outputs(UnlitProof *p) {
    const Graph *g=&p->graph;
    if (!g->linear_survivor) return 0;
    for (size_t i=5;i<g->count;i+=g->w[i]>>16) {
        const uint32_t *s=g->w+i;Pointer dst;
        if ((s[0]&65535)!=62 || (s[0]>>16)!=3 || !pointer(g,s[1],&dst,0) || g->ids[dst.root].storage!=3) continue;
        unsigned location=g->ids[dst.root].location,first=g->ids[dst.root].component+dst.offset/4,n=components(g,s[2]);
        if (location>=32) continue; // Position and other builtins are not material varyings.
        if (dst.offset%4 || first>=4 || !n || n>4-first) return 0;
        for (unsigned lane=0;lane<n;lane++) p->outputs[location][first+lane]=(Value){s[2],lane};
    }
    return 1;
}
static int unlit_value(UnlitProof *p,Value value,unsigned depth);
static int unlit_all(UnlitProof *p,uint32_t id,unsigned depth) {
    unsigned count=components(&p->graph,id);
    // Image/sampler values have no numeric components; their load is checked
    // directly against the original named surface-texture binding.
    if (!count) return unlit_value(p,(Value){id,0},depth+1);
    if (count>4) return 0;
    for (unsigned lane=0;lane<count;lane++) if (!unlit_value(p,(Value){id,lane},depth+1)) return 0;
    return 1;
}
static int unlit_impl(UnlitProof *proof,Value v,unsigned depth) {
    Graph *g=&proof->graph;const uint32_t *p=instruction(g,v.id);if (!p) return 0;
    unsigned op=p[0]&65535,len=p[0]>>16;
    if (op==41 || op==42 || op==43 || op==46) return 1;
    if (op==44) {
        for (unsigned i=3;i<len;i++) if (!unlit_all(proof,p[i],depth)) return 0;
        return 1;
    }
    if (op==61 && len>=4) {
        Pointer ptr;if (!pointer(g,p[3],&ptr,0)) return 0;
        FogId root=g->ids[ptr.root];
        if (root.storage==7 && proof->all_paths) {
            unsigned lane=ptr.offset/4+v.lane;int found=0;
            if (ptr.offset%4) return 0;
            for (size_t i=5;i<g->count;i+=g->w[i]>>16) {
                const uint32_t *s=g->w+i;Pointer dst;
                if ((s[0]&65535)!=62 || (s[0]>>16)!=3) continue;
                if (!pointer(g,s[1],&dst,0)) return 0;
                if (dst.root!=ptr.root) continue;
                unsigned first=dst.offset/4,n=components(g,s[2]);
                if (dst.offset%4 || !n) return 0;
                if (lane>=first && lane-first<n) {
                    found=1;if (!unlit_value(proof,(Value){s[2],lane-first},depth+1)) return 0;
                }
            }
            return found;
        }
        if (root.storage==1) {
            unsigned lane=root.component+ptr.offset/4+v.lane;
            if (root.location>=32 || ptr.offset%4 || lane>=4) return 0;
            return !proof->vertex || unlit_value(proof->vertex,proof->vertex->outputs[root.location][lane],depth+1);
        }
        if (root.set!=0 || (root.storage!=0 && root.storage!=2)) return 0;
        uint32_t kind=root.storage==0?1:0;
        uint64_t offset=(uint64_t)ptr.offset+4ull*v.lane;
        for (size_t i=0;i<proof->resource_count;i++) {
            const RtMaterialAllowedResource *r=proof->resources+i;
            if (r->kind==kind && r->slot==root.binding &&
                (kind?ptr.offset==0:offset>=r->begin && offset+4<=r->end)) return 1;
        }
        return 0;
    }
    if (op==245 && proof->all_paths && len>=5 && (len&1u)) {
        for (unsigned i=3;i<len;i+=2)
            if (!unlit_value(proof,(Value){p[i],v.lane},depth+1)) return 0;
        return 1;
    }
    if (op==86 && len==5) return unlit_all(proof,p[3],depth) && unlit_all(proof,p[4],depth);
    if ((op==87 || op==88) && len>=5) {
        if (!unlit_all(proof,p[3],depth) || !unlit_all(proof,p[4],depth)) return 0;
        // The optional image-operands word is a literal mask. The following
        // IDs (LOD, derivatives or offsets) must also have material-only inputs.
        for (unsigned i=6;i<len;i++) if (!unlit_all(proof,p[i],depth)) return 0;
        return 1;
    }
    unsigned first;
    if (op==12 && len>=6 && p[3]==g->glsl) first=5;
    else if (op>=109 && op<=215) first=3;
    else return 0;
    for (unsigned i=first;i<len;i++) if (!unlit_all(proof,p[i],depth)) return 0;
    return first<len;
}
static int unlit_value(UnlitProof *proof,Value value,unsigned depth) {
    if (depth>256) return 0;
    value=simplify(&proof->graph,value);
    if (!value.id || value.lane>=4) return 0;
    if (proof->satisfied && (proof->satisfied[value.id]&(1u<<value.lane))) return 1;
    uint8_t *memo=proof->graph.memo+4ull*value.id+value.lane;
    if (*memo) return *memo==2;
    *memo=3;int result=unlit_impl(proof,value,depth);*memo=result?2:1;return result;
}
static int unlit_control(UnlitProof *proof) {
    const Graph *g=&proof->graph;
    // Emission eligibility includes whether the fragment exists. A discard
    // driven by a camera/light value is not intrinsic material emission.
    for (size_t i=5;i<g->count;i+=g->w[i]>>16) {
        const uint32_t *p=g->w+i;
        if (((p[0]&65535)==250 || (p[0]&65535)==251) && !unlit_all(proof,p[1],0)) return 0;
    }
    return 1;
}
int rt_material_proves_unlit(const uint32_t *vertex,size_t vertex_count,
    const RtMaterialAllowedResource *vertex_resources,size_t vertex_resource_count,
    const uint32_t *fragment,size_t fragment_count,
    const RtMaterialAllowedResource *fragment_resources,size_t fragment_resource_count) {
    UnlitProof vs={.resources=vertex_resources,.resource_count=vertex_resource_count},
        fs={.resources=fragment_resources,.resource_count=fragment_resource_count,.vertex=&vs};
    int valid=0;
    if (!graph(&vs.graph,vertex,vertex_count,0)) return 0;
    if (!graph(&fs.graph,fragment,fragment_count,4)) { free(vs.graph.ids);return 0; }
    if (unlit_outputs(&vs) && unlit_outputs(&fs)) {
        valid=unlit_control(&vs) && unlit_control(&fs);
        for (unsigned lane=0;lane<4;lane++) if (!unlit_value(&fs,fs.outputs[0][lane],0)) valid=0;
        int secondary=0;for (unsigned lane=0;lane<4;lane++) secondary|=fs.outputs[1][lane].id!=0;
        if (secondary) for (unsigned lane=0;lane<4;lane++) if (!unlit_value(&fs,fs.outputs[1][lane],0)) valid=0;
    }
    free(vs.graph.ids);free(fs.graph.ids);return valid;
}

static int texture_binding(const Graph *g,uint32_t id,uint32_t binding) {
    const uint32_t *p=instruction(g,id);Pointer ptr;
    return p && (p[0]&65535)==61 && (p[0]>>16)>=4 && pointer(g,p[3],&ptr,0) && !ptr.offset &&
        g->ids[ptr.root].storage==0 && g->ids[ptr.root].set==0 && g->ids[ptr.root].binding==binding;
}
static int shadow_outputs_independent(UnlitProof *proof) {
    const Graph *g=&proof->graph;unsigned alpha=0,functions=0;
    for (size_t i=5;i<g->count;i+=g->w[i]>>16) {
        const uint32_t *p=g->w+i;unsigned op=p[0]&65535,len=p[0]>>16;Pointer dst;
        if (op==54) functions++;
        // Calls, loops, pointer copies and unknown stores need a separate alias
        // proof. Acyclic selections are safe with the union of every assignment.
        if (op==57 || op==63 || op==64 || op==246) return 0;
        if (op!=62) continue;
        if (len!=3 || !pointer(g,p[1],&dst,0)) return 0;
        if (g->ids[dst.root].storage!=3) continue;
        unsigned location=g->ids[dst.root].location,first=g->ids[dst.root].component+dst.offset/4,n=components(g,p[2]);
        if (location>1 || dst.offset%4 || first>=4 || !n || n>4-first) return 0;
        for (unsigned lane=0;lane<n;lane++) if (location==1 || first+lane==3) {
            if (!unlit_value(proof,(Value){p[2],lane},0)) return 0;
            if (location==0) alpha=1;
        }
    }
    return functions==1 && alpha && unlit_control(proof);
}
static uint32_t *secondary_texture(const uint32_t *words,size_t count,
    uint32_t binding,int mode,uint32_t *input_location,size_t *output_count) {
    if (!input_location || !output_count) return NULL;
    UnlitProof proof={.all_paths=1};Graph *g=&proof.graph;
    if (!graph(g,words,count,4)) return NULL;
    RtMaterialAllowedResource *allowed=calloc(g->bound,sizeof *allowed);
    uint32_t used=0,mask=0,vector=0,scalar=0,samples=0,local_count=0;
    uint8_t *local=mode>=2?calloc(g->bound,1):NULL,*satisfied=mode>=2?calloc(g->bound,1):NULL;
    int valid=allowed!=NULL;
    if (mode>=2 && (!local || !satisfied)) valid=0;
    for (uint32_t id=1;valid && id<g->bound;id++) {
        FogId info=g->ids[id];
        if (info.storage==1 && info.location<32) mask|=1u<<info.location;
        if (info.storage==3 && info.location<32 && info.location>1) valid=0;
        if (info.set || info.binding==UINT32_MAX) continue;
        if (info.storage==2) allowed[used++]=(RtMaterialAllowedResource){0,info.binding,0,UINT32_MAX};
        if (info.storage==0 && info.binding!=binding) allowed[used++]=(RtMaterialAllowedResource){1,info.binding,0,0};
    }
    proof.resources=allowed;proof.resource_count=used;
    if (valid) valid=mask!=UINT32_MAX && shadow_outputs_independent(&proof);
    for (size_t i=5;valid && i<count;i+=words[i]>>16) {
        const uint32_t *p=words+i;unsigned op=p[0]&65535,len=p[0]>>16;
        if (op<87 || op>98 || len<5 || !texture_binding(g,p[3],binding)) continue;
        if ((op!=87 && op!=88) || p[1]>=g->bound || g->ids[p[1]].components!=4) { valid=0;break; }
        uint32_t element=g->ids[p[1]].element;const uint32_t *type=instruction(g,element);
        if (!type || (type[0]&65535)!=22 || g->ids[element].width!=32 || (vector && vector!=p[1])) { valid=0;break; }
        vector=p[1];scalar=element;samples++;
        if (mode==2) satisfied[p[2]]=8; // native local highlight is the A channel
    }
    if (valid && mode>=2) {
        unsigned channels=0;
        for (size_t i=5;i<count;i+=words[i]>>16) {
            const uint32_t *p=words+i;uint32_t bits;
            if ((p[0]&65535)!=12 || (p[0]>>16)!=8 || p[3]!=g->glsl || p[4]!=50 || components(g,p[2])!=1) continue;
            Value sample=simplify(g,(Value){p[7],0});int ambient=0;
            for (unsigned swap=0;swap<2;swap++) {
                Value multiplier=simplify(g,(Value){p[swap?5:6],0}),other=simplify(g,(Value){p[swap?6:5],0});
                const uint32_t *negative=instruction(g,other.id);
                if (literal(g,multiplier.id,&bits) && (bits==0xbf000000u ||
                    (bits==0x3f000000u && negative && (negative[0]&65535)==127))) ambient=1;
            }
            const uint32_t *texture=instruction(g,sample.id);
            if (!ambient || sample.lane>=(mode==3?3u:4u) || !texture ||
                ((texture[0]&65535)!=87 && (texture[0]&65535)!=88) || !texture_binding(g,texture[3],binding)) continue;
            local[p[2]]=(uint8_t)(sample.lane+1);satisfied[p[2]]=1;channels|=1u<<sample.lane;local_count++;
        }
        // Every colour use of this light buffer must be explained by the
        // native ambient subtraction or its independent highlight channel.
        // This rejects different pre-light encodings instead of guessing them.
        proof.satisfied=satisfied;memset(g->memo,0,4ull*g->bound);
        valid=(channels&7)==7;
        for (size_t i=5;valid && i<count;i+=words[i]>>16) {
            const uint32_t *p=words+i;Pointer dst;
            if ((p[0]&65535)!=62 || !pointer(g,p[1],&dst,0) || g->ids[dst.root].storage!=3) continue;
            unsigned location=g->ids[dst.root].location,first=g->ids[dst.root].component+dst.offset/4;
            if (location!=0) continue;
            for (unsigned lane=0;valid && lane<components(g,p[2]) && first+lane<3;lane++)
                valid=unlit_value(&proof,(Value){p[2],lane},0);
        }
    }
    free(allowed);
    free(satisfied);
    uint64_t replacements=(uint64_t)samples+local_count;
    if (!valid || !samples || count>SIZE_MAX/4-64 || replacements>(SIZE_MAX/4-count-64)/40 ||
        g->bound>UINT32_MAX-16 || replacements>(UINT32_MAX-g->bound-16)/6) { free(local);free(g->ids);return NULL; }
    size_t capacity=count+64+(size_t)replacements*40;
    uint32_t *out=malloc(capacity*4);if (!out) { free(local);free(g->ids);return NULL; }
    uint32_t next=g->bound,boolean=0,bool_vector=0,pointer_type=0;
    for (uint32_t id=1;id<g->bound;id++) {
        const uint32_t *p=instruction(g,id);
        if (p && (p[0]&65535)==20) boolean=id;
        if (p && (p[0]&65535)==32 && p[2]==1 && p[3]==vector) pointer_type=id;
    }
    for (uint32_t id=1;boolean && id<g->bound;id++) {
        const uint32_t *p=instruction(g,id);
        if (p && (p[0]&65535)==23 && p[2]==boolean && p[3]==4) bool_vector=id;
    }
    int add_boolean=!boolean,add_vector=!bool_vector,add_pointer=!pointer_type;
    if (!boolean) boolean=next++;if (!bool_vector) bool_vector=next++;if (!pointer_type) pointer_type=next++;
    uint32_t input_id=next++,zero=next++;
    uint32_t location=31;while (mask&(1u<<location)) location--;
    size_t at=5;memcpy(out,words,20);int decorated=0,declared=0;
#define SHADOW_EMIT(op,...) do { const uint32_t args[]={__VA_ARGS__}; \
    out[at++]=((uint32_t)(sizeof args/4+1)<<16)|(op);memcpy(out+at,args,sizeof args);at+=sizeof args/4; } while (0)
    for (size_t i=5;i<count;i+=words[i]>>16) {
        const uint32_t *p=words+i;unsigned op=p[0]&65535,len=p[0]>>16;
        if (!decorated && op>=19 && op<=39) { SHADOW_EMIT(71,input_id,30,location);decorated=1; }
        if (!declared && op==54) {
            if (add_boolean) SHADOW_EMIT(20,boolean);
            if (add_vector) SHADOW_EMIT(23,bool_vector,boolean,4);
            if (add_pointer) SHADOW_EMIT(32,pointer_type,1,vector);
            SHADOW_EMIT(59,pointer_type,input_id,1);
            SHADOW_EMIT(43,scalar,zero,0);declared=1;
        }
        if (op==15) {
            memcpy(out+at,p,len*4);out[at]=(len+1)<<16|15;at+=len;out[at++]=input_id;
        } else if ((op==87 || op==88) && texture_binding(g,p[3],binding)) {
            uint32_t original=next++,replacement=next++,w=next++,enabled=next++,condition=next++,combined=next++;
            memcpy(out+at,p,len*4);out[at+2]=original;at+=len;
            SHADOW_EMIT(61,vector,replacement,input_id);
            SHADOW_EMIT(81,scalar,w,replacement,3);
            SHADOW_EMIT(190,boolean,enabled,w,zero);
            SHADOW_EMIT(80,bool_vector,condition,enabled,enabled,enabled,enabled);
            // R is native combined sun visibility. G/B carry distinct static
            // and dynamic masks; do not silently substitute combined into them.
            if (mode>=1) { SHADOW_EMIT(82,vector,combined,w,original,mode==1?0:3); }
            else { SHADOW_EMIT(83,vector,combined,replacement); }
            SHADOW_EMIT(169,vector,p[2],condition,combined,original);
        } else if (mode>=2 && op==12 && len>=3 && local[p[2]]) {
            uint32_t original=next++,replacement=next++,w=next++,enabled=next++,value=next++;
            memcpy(out+at,p,len*4);out[at+2]=original;at+=len;
            SHADOW_EMIT(61,vector,replacement,input_id);
            SHADOW_EMIT(81,scalar,w,replacement,3);
            SHADOW_EMIT(190,boolean,enabled,w,zero);
            SHADOW_EMIT(81,scalar,value,replacement,local[p[2]]-1);
            SHADOW_EMIT(169,scalar,p[2],enabled,value,original);
        } else { memcpy(out+at,p,len*4);at+=len; }
    }
#undef SHADOW_EMIT
    free(local);free(g->ids);
    if (!decorated || !declared || at>capacity) { free(out);return NULL; }
    out[3]=next;*output_count=at;*input_location=location;return out;
}
uint32_t *rt_material_secondary_shadow(const uint32_t *words,size_t count,
    uint32_t binding,uint32_t *input_location,size_t *output_count) {
    return secondary_texture(words,count,binding,1,input_location,output_count);
}
static int uniform_byte(const Graph *g,Value v,uint32_t *binding,uint32_t *offset) {
    v=simplify(g,v);const uint32_t *p=instruction(g,v.id);Pointer ptr;
    if (!p || (p[0]&65535)!=61 || !pointer(g,p[3],&ptr,0) || g->ids[ptr.root].storage!=2 ||
        g->ids[ptr.root].set || v.lane>3 || ptr.offset>UINT32_MAX-v.lane*4) return 0;
    *binding=g->ids[ptr.root].binding;*offset=ptr.offset+v.lane*4;return 1;
}
static int normal_product(const Graph *g,Value a,Value b,const RtMaterialFogRange *direction,
    Value normal[3],uint32_t *base,uint32_t *mask) {
    uint32_t binding,offset;
    for (unsigned swap=0;swap<2;swap++) {
        Value uniform=swap?b:a,other=swap?a:b;
        if (!uniform_byte(g,uniform,&binding,&offset) || binding!=direction->slot ||
            offset<direction->begin || offset>=direction->end || offset%4) continue;
        uint32_t row=(offset-direction->begin)/16,lane=(offset-direction->begin)%16/4;
        if (lane>=3 || (*mask && *base!=row) || (*mask&(1u<<lane))) return 0;
        *base=row;*mask|=1u<<lane;normal[lane]=simplify(g,other);return normal[lane].id!=0;
    }
    return 0;
}
static int normal_dot(const Graph *g,Value value,const RtMaterialFogRange *direction,
    Value normal[3],uint32_t *base,uint32_t *mask,unsigned depth) {
    if (depth>4) return 0;
    value=simplify(g,value);const uint32_t *p=instruction(g,value.id);if (!p) return 0;
    uint32_t op=p[0]&65535,len=p[0]>>16;
    if (op==133 && len==5)
        return normal_product(g,(Value){p[3],value.lane},(Value){p[4],value.lane},direction,normal,base,mask);
    if (op==129 && len==5)
        return normal_dot(g,(Value){p[3],value.lane},direction,normal,base,mask,depth+1) &&
            normal_dot(g,(Value){p[4],value.lane},direction,normal,base,mask,depth+1);
    if (op==12 && len==8 && p[3]==g->glsl && p[4]==50)
        return normal_product(g,(Value){p[5],value.lane},(Value){p[6],value.lane},direction,normal,base,mask) &&
            normal_dot(g,(Value){p[7],value.lane},direction,normal,base,mask,depth+1);
    if (op==148 && len==5 && components(g,p[3])==3 && components(g,p[4])==3) {
        for (unsigned lane=0;lane<3;lane++)
            if (!normal_product(g,(Value){p[3],lane},(Value){p[4],lane},direction,normal,base,mask)) return 0;
        return 1;
    }
    return 0;
}
static int value_dependency(const Graph *g,Value value,Value target,uint8_t *memo,unsigned depth,int conservative);
static int vector_product(const Graph *g,Value a,Value b,const Value x[3],const Value y[3],uint32_t *mask) {
    for (unsigned lane=0;lane<3;lane++) if (!(*mask&(1u<<lane)) &&
        ((equal(g,a,x[lane]) && equal(g,b,y[lane])) || (equal(g,b,x[lane]) && equal(g,a,y[lane])))) {
        *mask|=1u<<lane;return 1;
    }
    return 0;
}
static int vector_dot_matches(const Graph *g,Value value,const Value x[3],const Value y[3],uint32_t *mask,unsigned depth) {
    if (depth>4) return 0;value=simplify(g,value);const uint32_t *p=instruction(g,value.id);if (!p) return 0;
    uint32_t op=p[0]&65535,len=p[0]>>16;
    if (op==133 && len==5) return vector_product(g,(Value){p[3],value.lane},(Value){p[4],value.lane},x,y,mask);
    if (op==129 && len==5) return vector_dot_matches(g,(Value){p[3],value.lane},x,y,mask,depth+1) &&
        vector_dot_matches(g,(Value){p[4],value.lane},x,y,mask,depth+1);
    if (op==12 && len==8 && p[3]==g->glsl && p[4]==50) return
        vector_product(g,(Value){p[5],value.lane},(Value){p[6],value.lane},x,y,mask) &&
        vector_dot_matches(g,(Value){p[7],value.lane},x,y,mask,depth+1);
    if (op==148 && len==5 && components(g,p[3])==3 && components(g,p[4])==3) {
        for (unsigned lane=0;lane<3;lane++)
            if (!vector_product(g,(Value){p[3],lane},(Value){p[4],lane},x,y,mask)) return 0;
        return 1;
    }
    return 0;
}
static int reflected_surface_normal(const Graph *g,const Value reflected[3],Value normal[3]) {
    Value incident[3],products[3][2];
    for (unsigned lane=0;lane<3;lane++) {
        Value v=simplify(g,reflected[lane]);const uint32_t *p=instruction(g,v.id);
        if (!p || (p[0]&65535)!=12 || (p[0]>>16)!=8 || p[3]!=g->glsl || p[4]!=50) return 0;
        Value product={0};uint32_t bits;
        for (unsigned swap=0;swap<2;swap++) {
            Value scale=simplify(g,(Value){p[swap?5:6],v.lane});
            if (literal(g,scale.id,&bits) && bits==0xc0000000u) product=simplify(g,(Value){p[swap?6:5],v.lane});
        }
        const uint32_t *mul=instruction(g,product.id);
        if (!mul || (mul[0]&65535)!=133 || (mul[0]>>16)!=5) return 0;
        products[lane][0]=simplify(g,(Value){mul[3],product.lane});
        products[lane][1]=simplify(g,(Value){mul[4],product.lane});
        incident[lane]=simplify(g,(Value){p[7],v.lane});
    }
    // Prove the complete I - 2*N*dot(N,I), including the shared dot's axes.
    for (unsigned choice=0;choice<8;choice++) {
        Value dot=products[0][choice&1];int same=1;
        for (unsigned lane=0;lane<3;lane++) {
            unsigned index=(choice>>lane)&1;
            same&=equal(g,dot,products[lane][index]);normal[lane]=products[lane][1-index];
        }
        uint32_t mask=0;if (same && vector_dot_matches(g,dot,normal,incident,&mask,0) && mask==7) return 1;
    }
    return 0;
}
static int light_dependent_vector(const Graph *g,const Value vector[3],const RtMaterialFogRange *direction) {
    uint8_t *memo=calloc(g->bound,4);if (!memo) return 1;
    int dependent=0;
    for (uint32_t id=1;!dependent && id<g->bound;id++) {
        const uint32_t *p=instruction(g,id);if (!p || (p[0]&65535)!=61) continue;
        for (unsigned lane=0;!dependent && lane<components(g,id) && lane<4;lane++) {
            uint32_t binding,offset;
            if (!uniform_byte(g,(Value){id,lane},&binding,&offset) || binding!=direction->slot ||
                offset<direction->begin || offset>=direction->end) continue;
            memset(memo,0,(size_t)g->bound*4);
            for (unsigned axis=0;axis<3;axis++)
                dependent|=value_dependency(g,vector[axis],(Value){id,lane},memo,0,0);
        }
    }
    free(memo);return dependent;
}
static uint8_t view_component(const Graph *g,uint32_t id,uint32_t locations);
static uint32_t *export_forward_surface(const uint32_t *words,size_t count,
    const RtMaterialFogRange *direction,const RtMaterialFogRange *gloss,uint32_t view_locations,uint32_t *location,size_t *output_count) {
    Graph g;if (!graph(&g,words,count,4)) return NULL;
    int valid=1;Value normal[3]={{0}},spec={0};uint32_t mask=0,scalar=0,vector=0,pointer_type=0;
    for (uint32_t id=1;valid && id<g.bound;id++) {
        const uint32_t *p=instruction(&g,id);if (!p) continue;
        if (g.ids[id].storage==3 && g.ids[id].location<32) mask|=1u<<g.ids[id].location;
        if ((p[0]&65535)==22 && g.ids[id].width==32) scalar=id;
        if (components(&g,id)==1) {
            Value found[3]={{0}};uint32_t row=0,lanes=0;
            if (normal_dot(&g,(Value){id,0},direction,found,&row,&lanes,0) && lanes==7) {
                // Specular normalization also dots a light-dependent half vector
                // with the light. It cannot be the material's surface normal.
                // Only positive dependency evidence excludes that candidate;
                // unknown expressions still participate in the ambiguity check.
                if (light_dependent_vector(&g,found,direction)) continue;
                int view=1;unsigned sign=0;
                for (unsigned lane=0;lane<3;lane++) {
                    const uint32_t *axis=instruction(&g,found[lane].id);
                    unsigned component=view_component(&g,found[lane].id,view_locations);
                    if (!axis || (axis[0]&65535)!=133 || !component || (component-1)%4!=lane || (lane && (component>4)!=sign)) view=0;
                    sign=component>4;
                }
                if (view) continue;
                Value reflected_normal[3];
                if (reflected_surface_normal(&g,found,reflected_normal)) memcpy(found,reflected_normal,sizeof found);
                for (unsigned lane=0;lane<3;lane++) {
                    if (normal[lane].id && !equal(&g,normal[lane],found[lane])) valid=0;
                    normal[lane]=found[lane];
                }
            }
        }
        if (gloss && (p[0]&65535)==61) for (unsigned lane=0;lane<components(&g,id) && lane<4;lane++) {
            uint32_t binding,offset;
            if (uniform_byte(&g,(Value){id,lane},&binding,&offset) && binding==gloss->slot && offset==gloss->begin)
                spec=simplify(&g,(Value){id,lane});
        }
    }
    uint32_t target=7;while (target>1 && (mask&(1u<<target))) target--;
    if (!g.linear_survivor) {
        for (unsigned lane=0;lane<3;lane++) if (g.ids[normal[lane].id].at>=g.first_branch && g.ids[normal[lane].id].at<g.last_label) valid=0;
        if (g.ids[spec.id].at>=g.first_branch && g.ids[spec.id].at<g.last_label) valid=0;
    }
    if (!valid || !normal[0].id || !normal[1].id || !normal[2].id || (gloss && !spec.id) || !scalar || target<=1 ||
        count>SIZE_MAX/4-96 || g.bound>UINT32_MAX-16) { free(g.ids);return NULL; }
    for (uint32_t id=1;id<g.bound;id++) {
        const uint32_t *p=instruction(&g,id);
        if (p && (p[0]&65535)==23 && p[2]==scalar && p[3]==4) vector=id;
    }
    for (uint32_t id=1;vector && id<g.bound;id++) {
        const uint32_t *p=instruction(&g,id);
        if (p && (p[0]&65535)==32 && p[2]==3 && p[3]==vector) pointer_type=id;
    }
    // A linear survivor has exactly one return. Kill/demote paths do not export.
    unsigned returns=0;for (size_t i=5;i<count;i+=words[i]>>16) returns+=(words[i]&65535)==253;
    if (returns!=1) { free(g.ids);return NULL; }
    uint32_t next=g.bound;int add_vector=!vector,add_pointer=!pointer_type;
    if (!vector) vector=next++;if (!pointer_type) pointer_type=next++;
    uint32_t output=next++,no_gloss=gloss?0:next++;size_t at=5;int decorated=0,declared=0;
    uint32_t *out=malloc((count+96)*4);if (!out) { free(g.ids);return NULL; }memcpy(out,words,20);
#define SURFACE_EMIT(op,...) do { const uint32_t args[]={__VA_ARGS__}; \
    out[at++]=((uint32_t)(sizeof args/4+1)<<16)|(op);memcpy(out+at,args,sizeof args);at+=sizeof args/4; } while (0)
    for (size_t i=5;i<count;i+=words[i]>>16) {
        const uint32_t *p=words+i;uint32_t op=p[0]&65535,len=p[0]>>16;
        if (!decorated && op>=19 && op<=39) { SURFACE_EMIT(71,output,30,target);decorated=1; }
        if (!declared && op==54) {
            if (add_vector) SURFACE_EMIT(23,vector,scalar,4);
            if (add_pointer) SURFACE_EMIT(32,pointer_type,3,vector);
            if (no_gloss) SURFACE_EMIT(43,scalar,no_gloss,0);
            SURFACE_EMIT(59,pointer_type,output,3);declared=1;
        }
        if (op==253) {
            Value values[]={normal[0],normal[1],normal[2],spec};uint32_t lanes[4];
            for (unsigned lane=0;lane<4;lane++) {
                lanes[lane]=values[lane].id;
                if (lane==3 && no_gloss) { lanes[lane]=no_gloss;continue; }
                if (components(&g,values[lane].id)>1) {
                    lanes[lane]=next++;SURFACE_EMIT(81,scalar,lanes[lane],values[lane].id,values[lane].lane);
                }
            }
            uint32_t value=next++;SURFACE_EMIT(80,vector,value,lanes[0],lanes[1],lanes[2],lanes[3]);SURFACE_EMIT(62,output,value);
        }
        memcpy(out+at,p,len*4);if (op==15) { out[at]=(len+1)<<16|15;at+=len;out[at++]=output; } else at+=len;
    }
#undef SURFACE_EMIT
    free(g.ids);if (!decorated || !declared) { free(out);return NULL; }
    out[3]=next;*location=target;*output_count=at;return out;
}
uint32_t *rt_material_secondary_local(const uint32_t *words,size_t count,
    uint32_t binding,const RtMaterialFogRange *direction,const RtMaterialFogRange *gloss,
    uint32_t *input_location,uint32_t *output_location,size_t *output_count) {
    return rt_material_secondary_local_with_view(words,count,binding,direction,gloss,0,input_location,output_location,output_count);
}
uint32_t *rt_material_secondary_local_with_view(const uint32_t *words,size_t count,
    uint32_t binding,const RtMaterialFogRange *direction,const RtMaterialFogRange *gloss,uint32_t view_locations,
    uint32_t *input_location,uint32_t *output_location,size_t *output_count) {
    if (!direction || !input_location || !output_location || !output_count ||
        direction->end<=direction->begin || (direction->end-direction->begin)%16 ||
        (gloss && (gloss->end<gloss->begin || gloss->end-gloss->begin!=4))) return NULL;
    size_t patched_count=0;uint32_t input=0;
    // A missing native gloss field is supported only when every colour use is
    // proven independent of the light buffer's highlight channel (mode 3).
    uint32_t *patched=secondary_texture(words,count,binding,gloss?2:3,&input,&patched_count);if (!patched) return NULL;
    uint32_t output=0;uint32_t *result=export_forward_surface(patched,patched_count,direction,gloss,view_locations,&output,output_count);
    free(patched);if (result) { *input_location=input;*output_location=output; }return result;
}
uint32_t rt_vertex_view_locations(const uint32_t *words,size_t count,const RtMaterialFogRange *projection) {
    if (!projection || projection->end<projection->begin || projection->end-projection->begin!=64) return 0;
    UnlitProof proof={0};Graph *g=&proof.graph;if (!graph(g,words,count,0)) return 0;
    Value position[3]={{0}};uint32_t rows=0,result=0;int valid=unlit_outputs(&proof);
    for (uint32_t id=1;valid && id<g->bound;id++) if (components(g,id)==1) {
        Value found[3]={{0}};uint32_t row=0,lanes=0;
        if (!normal_dot(g,(Value){id,0},projection,found,&row,&lanes,0) || lanes!=7 || row>=4) continue;
        rows|=1u<<row;
        for (unsigned lane=0;lane<3;lane++) {
            if (position[lane].id && !equal(g,position[lane],found[lane])) valid=0;
            position[lane]=found[lane];
        }
    }
    if (valid && rows==15) for (unsigned location=0;location<32;location++) {
        int match=1;for (unsigned lane=0;lane<3;lane++) if (!equal(g,proof.outputs[location][lane],position[lane])) match=0;
        if (match) result|=1u<<location;
    }
    free(g->ids);return result;
}
static int signed_input(const Graph *g,Value v,uint32_t *location,uint32_t *lane,int *negative) {
    *negative=0;
    for (unsigned i=0;i<8;i++) {
        v=simplify(g,v);const uint32_t *p=instruction(g,v.id);if (!p) return 0;
        if ((p[0]&65535)!=127 || (p[0]>>16)!=4) return input(g,v,location,lane);
        *negative=!*negative;v.id=p[3];
    }
    return 0;
}
static int view_square(const Graph *g,Value a,Value b,uint32_t location,uint32_t *mask) {
    uint32_t loc,lane,other_loc,other_lane;int negative,other_negative;
    if (!signed_input(g,a,&loc,&lane,&negative) || !signed_input(g,b,&other_loc,&other_lane,&other_negative) ||
        loc!=other_loc || lane!=other_lane || negative!=other_negative || loc!=location || lane>=3 || (*mask&(1u<<lane))) return 0;
    *mask|=1u<<lane;return 1;
}
static int view_length(const Graph *g,Value value,uint32_t location,uint32_t *mask,unsigned depth) {
    if (depth>4) return 0;value=simplify(g,value);const uint32_t *p=instruction(g,value.id);if (!p) return 0;
    uint32_t op=p[0]&65535,len=p[0]>>16;
    if (op==133 && len==5) return view_square(g,(Value){p[3],value.lane},(Value){p[4],value.lane},location,mask);
    if (op==129 && len==5) return view_length(g,(Value){p[3],value.lane},location,mask,depth+1) &&
        view_length(g,(Value){p[4],value.lane},location,mask,depth+1);
    if (op==12 && len==8 && p[3]==g->glsl && p[4]==50)
        return view_square(g,(Value){p[5],value.lane},(Value){p[6],value.lane},location,mask) &&
            view_length(g,(Value){p[7],value.lane},location,mask,depth+1);
    if (op==148 && len==5 && components(g,p[3])==3 && components(g,p[4])==3) {
        for (unsigned lane=0;lane<3;lane++) if (!view_square(g,(Value){p[3],lane},(Value){p[4],lane},location,mask)) return 0;
        return 1;
    }
    return 0;
}
static uint8_t view_component(const Graph *g,uint32_t id,uint32_t locations) {
    const uint32_t *p=instruction(g,id);
    if (!p || components(g,id)!=1) return 0;
    unsigned first=0;
    if ((p[0]&65535)==133 && (p[0]>>16)==5) first=3;
    else if ((p[0]&65535)==12 && (p[0]>>16)==8 && p[3]==g->glsl && p[4]==50) first=5;
    if (!first) return 0;
    for (unsigned swap=0;swap<2;swap++) {
        Value component={p[first+swap],0},inverse=simplify(g,(Value){p[first+1-swap],0});
        const uint32_t *n=instruction(g,inverse.id);uint32_t location,lane,mask=0;int negative;
        int inverse_negative=0;
        if (n && (n[0]&65535)==127 && (n[0]>>16)==4) {
            inverse_negative=1;inverse=simplify(g,(Value){n[3],inverse.lane});n=instruction(g,inverse.id);
        }
        if (!n || (n[0]&65535)!=12 || (n[0]>>16)!=6 || n[3]!=g->glsl || n[4]!=32 ||
            !signed_input(g,component,&location,&lane,&negative) || lane>=3 || !(locations&(1u<<location)) ||
            !view_length(g,(Value){n[5],inverse.lane},location,&mask,0) || mask!=7) continue;
        return (uint8_t)(1+lane+((negative!=inverse_negative)?4:0));
    }
    return 0;
}
uint32_t *rt_material_secondary_view(const uint32_t *words,size_t count,uint32_t view_locations,
    uint32_t *input_location,size_t *output_count) {
    if (!view_locations || !input_location || !output_count) return NULL;
    Graph g;if (!graph(&g,words,count,4)) return NULL;
    uint8_t *rewrite=calloc(g.bound,1);uint32_t scalar=0,vector=0,boolean=0,pointer_type=0,mask=0,replacements=0;
    if (!rewrite) { free(g.ids);return NULL; }
    for (uint32_t id=1;id<g.bound;id++) {
        const uint32_t *p=instruction(&g,id);if (!p) continue;
        if (g.ids[id].storage==1 && g.ids[id].location<32) mask|=1u<<g.ids[id].location;
        if ((p[0]&65535)==22 && g.ids[id].width==32) scalar=id;
        if ((p[0]&65535)==20) boolean=id;
        rewrite[id]=view_component(&g,id,view_locations);replacements+=rewrite[id]!=0;
    }
    if (!replacements || !scalar || mask==UINT32_MAX || count>SIZE_MAX/4-64 ||
        replacements>(SIZE_MAX/4-count-64)/48 || g.bound>UINT32_MAX-16 || replacements>(UINT32_MAX-g.bound-16)/8) {
        free(rewrite);free(g.ids);return NULL;
    }
    for (uint32_t id=1;id<g.bound;id++) {
        const uint32_t *p=instruction(&g,id);if (p && (p[0]&65535)==23 && p[2]==scalar && p[3]==4) vector=id;
    }
    for (uint32_t id=1;vector && id<g.bound;id++) {
        const uint32_t *p=instruction(&g,id);if (p && (p[0]&65535)==32 && p[2]==1 && p[3]==vector) pointer_type=id;
    }
    uint32_t next=g.bound;int add_vector=!vector,add_pointer=!pointer_type,add_boolean=!boolean;
    if (!vector) vector=next++;if (!pointer_type) pointer_type=next++;if (!boolean) boolean=next++;
    uint32_t variable=next++,zero=next++,location=31;while (mask&(1u<<location)) location--;
    size_t at=5;uint32_t *out=malloc((count+64+(size_t)replacements*48)*4);int decorated=0,declared=0;
    if (!out) { free(rewrite);free(g.ids);return NULL; }memcpy(out,words,20);
#define VIEW_EMIT(op,...) do { const uint32_t args[]={__VA_ARGS__}; \
    out[at++]=((uint32_t)(sizeof args/4+1)<<16)|(op);memcpy(out+at,args,sizeof args);at+=sizeof args/4; } while (0)
    for (size_t i=5;i<count;i+=words[i]>>16) {
        const uint32_t *p=words+i;uint32_t op=p[0]&65535,len=p[0]>>16;
        if (!decorated && op>=19 && op<=39) { VIEW_EMIT(71,variable,30,location);decorated=1; }
        if (!declared && op==54) {
            if (add_boolean) VIEW_EMIT(20,boolean);
            if (add_vector) VIEW_EMIT(23,vector,scalar,4);
            if (add_pointer) VIEW_EMIT(32,pointer_type,1,vector);
            VIEW_EMIT(59,pointer_type,variable,1);VIEW_EMIT(43,scalar,zero,0);declared=1;
        }
        if (((op==133 && len==5) || (op==12 && len==8)) && rewrite[p[2]]) {
            uint32_t original=next++,value=next++,w=next++,enabled=next++,lane=next++;
            memcpy(out+at,p,len*4);out[at+2]=original;at+=len;
            VIEW_EMIT(61,vector,value,variable);VIEW_EMIT(81,scalar,w,value,3);VIEW_EMIT(186,boolean,enabled,w,zero);
            VIEW_EMIT(81,scalar,lane,value,(rewrite[p[2]]-1)&3u);
            if (rewrite[p[2]]>4) { uint32_t negated=next++;VIEW_EMIT(127,scalar,negated,lane);lane=negated; }
            if (op==12) { uint32_t sum=next++;VIEW_EMIT(129,scalar,sum,lane,p[7]);lane=sum; }
            VIEW_EMIT(169,scalar,p[2],enabled,lane,original);
        } else {
            memcpy(out+at,p,len*4);if (op==15) { out[at]=(len+1)<<16|15;at+=len;out[at++]=variable; } else at+=len;
        }
    }
#undef VIEW_EMIT
    free(rewrite);free(g.ids);if (!decorated || !declared) { free(out);return NULL; }
    out[3]=next;*input_location=location;*output_count=at;return out;
}
static int value_dependency(const Graph *g,Value value,Value target,uint8_t *memo,unsigned depth,int conservative) {
    if (depth>256) return conservative;value=simplify(g,value);
    if (!value.id || value.lane>=4) return conservative;
    if (equal(g,value,target)) return 1;
    uint8_t *cached=memo+4ull*value.id+value.lane;if (*cached) return *cached==3?conservative:*cached==2;
    *cached=3;const uint32_t *p=instruction(g,value.id);if (!p) return conservative;
    uint32_t op=p[0]&65535,len=p[0]>>16;unsigned first=0;int result=0;
    if (op==41 || op==42 || op==43 || op==44 || op==46) result=0;
    else if (op==61 && len>=4) {
        Pointer ptr;result=!pointer(g,p[3],&ptr,0) ||
            (g->ids[ptr.root].storage!=0 && g->ids[ptr.root].storage!=1 && g->ids[ptr.root].storage!=2);
        if (result) result=conservative;
    } else {
        if (op==12 && len>=6 && p[3]==g->glsl) first=5;
        else if (op>=109 && op<=215) first=3;
        else if ((op==87 || op==88) && len>=5) first=3;
        else result=conservative;
        for (unsigned i=first;first && i<len;i++) {
            if ((op==87 || op==88) && i==5) continue; // image operand literal mask
            unsigned n=components(g,p[i]);
            if (!n) n=1;
            for (unsigned lane=0;lane<n && lane<4;lane++)
                if (value_dependency(g,(Value){p[i],lane},target,memo,depth+1,conservative)) result=1;
        }
    }
    *cached=result?2:1;return result;
}
static int axis_source(const Graph *g,Value value,uint32_t *location,uint32_t *lane,unsigned depth) {
    if (depth>16) return 0;value=simplify(g,value);
    if (input(g,value,location,lane)) return *lane<3;
    const uint32_t *p=instruction(g,value.id);if (!p) return 0;
    if ((p[0]&65535)==127 && (p[0]>>16)==4) return axis_source(g,(Value){p[3],value.lane},location,lane,depth+1);
    uint32_t op=p[0]&65535,len=p[0]>>16;
    if ((op==133 || op==142) && len==5) for (unsigned swap=0;swap<2;swap++) {
        uint32_t factor_id=p[swap?3:4],axis_id=p[swap?4:3];
        Value factor=simplify(g,(Value){factor_id,components(g,factor_id)==1?0:value.lane});const uint32_t *f=instruction(g,factor.id);
        if (f && (f[0]&65535)==12 && (f[0]>>16)==6 && f[3]==g->glsl && f[4]==32 &&
            axis_source(g,(Value){axis_id,components(g,axis_id)==1?0:value.lane},location,lane,depth+1)) return 1;
    }
    // Shifted anisotropic tangents are component-wise combinations of the
    // original tangent and normal. Track the coordinate axis, ignoring scalar
    // texture/uniform factors, without guessing a particular varying slot.
    unsigned first=0;
    if ((op==129 || op==131 || op==133 || op==142) && len==5) first=3;
    if (op==12 && p[3]==g->glsl && ((p[4]==50 && len==8) || (p[4]==4 && len==6))) first=5;
    int found=0;uint32_t coordinate=0;
    for (unsigned i=first;first && i<len;i++) {
        uint32_t loc,component;
        if (!axis_source(g,(Value){p[i],components(g,p[i])==1?0:value.lane},&loc,&component,depth+1)) continue;
        if (found && coordinate!=component) return 0;
        coordinate=component;found=1;
    }
    if (found) { *location=UINT32_MAX;*lane=coordinate;return 1; }
    return 0;
}
static int axis_equal(const Graph *g,Value a,Value b,unsigned depth) {
    if (depth>16) return 0;a=simplify(g,a);b=simplify(g,b);
    if (equal(g,a,b)) return 1;
    uint32_t al,ac,bl,bc;
    if (input(g,a,&al,&ac) && input(g,b,&bl,&bc)) return al==bl && ac==bc;
    if (uniform_byte(g,a,&al,&ac) && uniform_byte(g,b,&bl,&bc)) return al==bl && ac==bc;
    const uint32_t *p=instruction(g,a.id),*q=instruction(g,b.id);if (!p || !q || p[0]!=q[0]) return 0;
    uint32_t op=p[0]&65535,len=p[0]>>16,first=0;
    if (op==43 && len==4) return p[3]==q[3];
    if ((op==127 && len==4) || ((op==129 || op==131 || op==133 || op==136 || op==142) && len==5)) first=3;
    if (op==12 && len>=6 && p[3]==g->glsl && q[3]==g->glsl && p[4]==q[4] &&
        (p[4]==4 || p[4]==31 || p[4]==32 || p[4]==50)) first=5;
    if (!first) return 0;
    for (uint32_t i=first;i<len;i++) if (!axis_equal(g,
        (Value){p[i],components(g,p[i])==1?0:a.lane},(Value){q[i],components(g,q[i])==1?0:b.lane},depth+1)) return 0;
    return 1;
}
static int axis_square(const Graph *g,Value a,Value b,Value axes[3],uint32_t *location,uint32_t *mask) {
    uint32_t loc,lane;
    if (!axis_equal(g,a,b,0) || !axis_source(g,a,&loc,&lane,0) || (*mask && *location!=loc) || (*mask&(1u<<lane))) return 0;
    *location=loc;*mask|=1u<<lane;axes[lane]=simplify(g,a);return 1;
}
static int axis_length(const Graph *g,Value value,Value axes[3],uint32_t *location,uint32_t *mask,unsigned depth) {
    if (depth>4) return 0;value=simplify(g,value);const uint32_t *p=instruction(g,value.id);if (!p) return 0;
    uint32_t op=p[0]&65535,len=p[0]>>16;
    if (op==133 && len==5) return axis_square(g,(Value){p[3],value.lane},(Value){p[4],value.lane},axes,location,mask);
    if (op==129 && len==5) return axis_length(g,(Value){p[3],value.lane},axes,location,mask,depth+1) &&
        axis_length(g,(Value){p[4],value.lane},axes,location,mask,depth+1);
    if (op==12 && len==8 && p[3]==g->glsl && p[4]==50)
        return axis_square(g,(Value){p[5],value.lane},(Value){p[6],value.lane},axes,location,mask) &&
            axis_length(g,(Value){p[7],value.lane},axes,location,mask,depth+1);
    if (op==148 && len==5 && components(g,p[3])==3 && components(g,p[4])==3) {
        for (unsigned lane=0;lane<3;lane++) if (!axis_square(g,(Value){p[3],lane},(Value){p[4],lane},axes,location,mask)) return 0;
        return 1;
    }
    return 0;
}
typedef struct { uint32_t id;Value axes[3],inverse; } Anisotropy;
static int normalized_z(const Graph *g,Value value,Anisotropy *out) {
    value=simplify(g,value);const uint32_t *p=instruction(g,value.id);
    if (!p || (p[0]&65535)!=133 || (p[0]>>16)!=5 || components(g,value.id)!=1) return 0;
    for (unsigned swap=0;swap<2;swap++) {
        Value inverse=simplify(g,(Value){p[swap?3:4],0});const uint32_t *n=instruction(g,inverse.id);
        uint32_t mask=0,location=0;Value axes[3]={{0}};
        if (!n || (n[0]&65535)!=12 || (n[0]>>16)!=6 || n[3]!=g->glsl || n[4]!=32 ||
            !axis_length(g,(Value){n[5],inverse.lane},axes,&location,&mask,0) || mask!=7 ||
            !axis_equal(g,(Value){p[swap?4:3],0},axes[2],0)) continue;
        *out=(Anisotropy){.id=value.id,.inverse=inverse};memcpy(out->axes,axes,sizeof axes);return 1;
    }
    return 0;
}
static int anisotropy_independent(const Graph *g,uint32_t id,uint32_t surface,uint8_t *memo) {
    Value target={id,0};unsigned normal_seen=0;
    for (size_t i=5;i<g->count;i+=g->w[i]>>16) {
        const uint32_t *p=g->w+i;uint32_t op=p[0]&65535,len=p[0]>>16;Pointer dst;
        if ((op==250 || op==251) && value_dependency(g,(Value){p[1],0},target,memo,0,1)) return 0;
        if ((op==87 || op==88) && len>=5) {
            for (unsigned j=4;j<len;j++) {
                if (j==5) continue;
                for (unsigned lane=0;lane<components(g,p[j]) && lane<4;lane++)
                    if (value_dependency(g,(Value){p[j],lane},target,memo,0,1)) return 0;
            }
        }
        if (op!=62 || len!=3 || !pointer(g,p[1],&dst,0) || g->ids[dst.root].storage!=3) continue;
        uint32_t location=g->ids[dst.root].location,first=g->ids[dst.root].component+dst.offset/4,n=components(g,p[2]);
        if (location>=8 || dst.offset%4 || first>=4 || !n || n>4-first) return 0;
        for (unsigned lane=0;lane<n;lane++) if (location!=0 || first+lane==3) {
            if (value_dependency(g,(Value){p[2],lane},target,memo,0,1)) return 0;
            if (location==surface && first+lane<3) normal_seen|=1u<<(first+lane);
        }
    }
    return normal_seen==7;
}
uint32_t *rt_material_secondary_anisotropy(const uint32_t *words,size_t count,const RtMaterialFogRange *gloss,
    uint32_t surface_output,uint32_t existing_view_input,uint32_t *view_input,size_t *output_count) {
    if (!gloss || !surface_output || surface_output>8 || existing_view_input>32 || !view_input || !output_count ||
        gloss->end<gloss->begin || gloss->end-gloss->begin!=4) return NULL;
    Graph g;if (!graph(&g,words,count,4)) return NULL;
    Anisotropy *found=calloc(g.bound,sizeof *found);uint8_t *memo=calloc(g.bound,4);
    uint32_t replacements=0,scalar=0,vector=0,boolean=0,pointer_type=0,variable=0,mask=0;
    if (!found || !memo) { free(found);free(memo);free(g.ids);return NULL; }
    for (uint32_t id=1;id<g.bound;id++) {
        const uint32_t *p=instruction(&g,id);if (!p) continue;
        if ((p[0]&65535)==22 && g.ids[id].width==32) scalar=id;
        if ((p[0]&65535)==20) boolean=id;
        if (g.ids[id].storage==1 && g.ids[id].location<32) {
            mask|=1u<<g.ids[id].location;
            if (existing_view_input && g.ids[id].location==existing_view_input-1) variable=id;
        }
        if ((p[0]&65535)!=12 || (p[0]>>16)!=6 || p[3]!=g.glsl || p[4]!=31) continue;
        Value squared=simplify(&g,(Value){p[5],0});const uint32_t *s=instruction(&g,squared.id);
        if (!s || (s[0]&65535)!=12 || (s[0]>>16)!=8 || s[3]!=g.glsl || s[4]!=50) continue;
        Value a={s[5],0},b={s[6],0},projection={0};
        if (negative(&g,a,b)) projection=simplify(&g,b);
        else if (negative(&g,b,a)) projection=simplify(&g,a);
        else continue;
        Anisotropy candidate;
        if (!normalized_z(&g,projection,&candidate) || found[candidate.id].id) continue;
        memset(memo,0,4ull*g.bound);memset(g.memo,0,4ull*g.bound);int lobe=0;
        for (uint32_t expression=1;expression<g.bound;expression++) {
            const uint32_t *e=instruction(&g,expression);
            if (e && (e[0]&65535)==12 && (e[0]>>16)==6 && e[3]==g.glsl && e[4]==29 &&
                value_dependency(&g,(Value){e[5],0},(Value){id,0},memo,0,0) &&
                depends(&g,(Value){e[5],0},gloss,1,0)) { lobe=1;break; }
        }
        if (!lobe) continue;
        memset(memo,0,4ull*g.bound);
        if (!anisotropy_independent(&g,candidate.id,surface_output-1,memo)) continue;
        found[candidate.id]=candidate;replacements++;
    }
    free(memo);
    if (!replacements || !scalar || (!existing_view_input && mask==UINT32_MAX) || (existing_view_input && !variable) ||
        count>SIZE_MAX/4-64 || replacements>(SIZE_MAX/4-count-64)/128 ||
        g.bound>UINT32_MAX-16 || replacements>(UINT32_MAX-g.bound-16)/32) { free(found);free(g.ids);return NULL; }
    for (uint32_t id=1;id<g.bound;id++) {
        const uint32_t *p=instruction(&g,id);if (p && (p[0]&65535)==23 && p[2]==scalar && p[3]==4) vector=id;
    }
    for (uint32_t id=1;vector && id<g.bound;id++) {
        const uint32_t *p=instruction(&g,id);if (p && (p[0]&65535)==32 && p[2]==1 && p[3]==vector) pointer_type=id;
    }
    if (variable && (g.ids[variable].type!=pointer_type || !pointer_type)) { free(found);free(g.ids);return NULL; }
    int add_vector=!vector,add_pointer=!pointer_type,add_boolean=!boolean,add_variable=!variable;
    uint32_t next=g.bound,location=existing_view_input?existing_view_input-1:31;
    if (add_variable) while (mask&(1u<<location)) location--;
    if (!vector) vector=next++;if (!pointer_type) pointer_type=next++;if (!boolean) boolean=next++;
    if (!variable) variable=next++;uint32_t zero=next++;
    uint32_t *out=malloc((count+64+(size_t)replacements*128)*4);size_t at=5;int decorated=0,declared=0;
    if (!out) { free(found);free(g.ids);return NULL; }memcpy(out,words,20);
#define ANISO_EMIT(op,...) do { const uint32_t args[]={__VA_ARGS__}; \
    out[at++]=((uint32_t)(sizeof args/4+1)<<16)|(op);memcpy(out+at,args,sizeof args);at+=sizeof args/4; } while (0)
    for (size_t i=5;i<count;i+=words[i]>>16) {
        const uint32_t *p=words+i;uint32_t op=p[0]&65535,len=p[0]>>16;
        if (!decorated && op>=19 && op<=39) {
            if (add_variable) ANISO_EMIT(71,variable,30,location);decorated=1;
        }
        if (!declared && op==54) {
            if (add_boolean) ANISO_EMIT(20,boolean);
            if (add_vector) ANISO_EMIT(23,vector,scalar,4);
            if (add_pointer) ANISO_EMIT(32,pointer_type,1,vector);
            if (add_variable) ANISO_EMIT(59,pointer_type,variable,1);
            ANISO_EMIT(43,scalar,zero,0);declared=1;
        }
        if (op==133 && len==5 && found[p[2]].id) {
            Anisotropy *candidate=found+p[2];uint32_t original=next++,view=next++,w=next++,enabled=next++,products[3];
            memcpy(out+at,p,len*4);out[at+2]=original;at+=len;
            ANISO_EMIT(61,vector,view,variable);ANISO_EMIT(81,scalar,w,view,3);ANISO_EMIT(186,boolean,enabled,w,zero);
            uint32_t inverse=candidate->inverse.id;
            if (components(&g,inverse)>1) { inverse=next++;ANISO_EMIT(81,scalar,inverse,candidate->inverse.id,candidate->inverse.lane); }
            for (unsigned lane=0;lane<3;lane++) {
                Value axis=candidate->axes[lane];uint32_t raw=axis.id;
                if (components(&g,raw)>1) { raw=next++;ANISO_EMIT(81,scalar,raw,axis.id,axis.lane); }
                uint32_t unit=next++,direction=next++;products[lane]=next++;
                ANISO_EMIT(133,scalar,unit,raw,inverse);ANISO_EMIT(81,scalar,direction,view,lane);
                ANISO_EMIT(133,scalar,products[lane],unit,direction);
            }
            uint32_t xy=next++,dot=next++,projection=next++;
            ANISO_EMIT(129,scalar,xy,products[0],products[1]);ANISO_EMIT(129,scalar,dot,xy,products[2]);ANISO_EMIT(127,scalar,projection,dot);
            ANISO_EMIT(169,scalar,p[2],enabled,projection,original);
        } else {
            memcpy(out+at,p,len*4);if (op==15 && add_variable) { out[at]=(len+1)<<16|15;at+=len;out[at++]=variable; } else at+=len;
        }
    }
#undef ANISO_EMIT
    free(found);free(g.ids);if (!decorated || !declared) { free(out);return NULL; }
    out[3]=next;*view_input=location+1;*output_count=at;return out;
}
