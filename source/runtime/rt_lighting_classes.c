#include "rt_lighting_classes.h"
#include "nvn_api.h"
#include <stdlib.h>
#include <string.h>

typedef struct Entry {
    struct Entry *next;uint64_t serial;view_t view;uint32_t values[256];
    RtLightingDraw order[8];unsigned count;int uncertain;
} Entry;
struct RtLightingClassScan { Entry *entries;RtLightingClassify classify;void *user; };
static view_t depth_view(const p_set_rt *targets) {
    view_t view={0};if (targets->has_dview) view=targets->dview;return view;
}
static int compare(unsigned operation,unsigned reference,unsigned value) {
    switch (operation) {
    case 1:return 0;case 2:return reference<value;case 3:return reference==value;
    case 4:return reference<=value;case 5:return reference>value;case 6:return reference!=value;
    case 7:return reference>=value;case 8:return 1;default:return 0;
    }
}
uint32_t rt_lighting_stencil_write(ds_st depth,const uint32_t reference[2],const uint32_t write_mask[2]) {
    uint32_t result=0;if (!depth.st) return 0;
    unsigned operations[2]={depth.zpass_f,depth.zpass_b};
    for (unsigned face=0;face<2;face++) {
        unsigned op=operations[face],mask=write_mask[face]&255;
        if (op!=2 && op!=3) continue; // ZERO / REPLACE establish values independent of old stencil.
        unsigned value=op==3?(reference[face]&mask):0;
        result|=(value|(mask<<8))<<(face*16);
    }
    return result;
}
unsigned rt_lighting_class_resolve(const uint32_t classes[256],uint32_t stencil,unsigned front) {
    if (!classes) return 0;
    unsigned word=(stencil>>(front?0:16))&65535,value=word&255,mask=word>>8,result=0;
    for (unsigned i=0;i<256;i++) if ((i&mask)==value) {
        unsigned candidate=classes[i];
        if (!(candidate&RT_LIGHT_CLASS_VALID) || (candidate&RT_LIGHT_CLASS_CONFLICT) || (result && result!=candidate)) return 0;
        result=candidate;
    }
    return result;
}
static int observe(RtLightingClassScan *scan,const RtLightingScanState *state,int uncertain) {
    const ds_st *d=&state->depth;
    if (state->disabled || state->discard || state->targets.n!=2 || !state->targets.depth ||
        !d->st || d->dw || d->sf_f!=d->sf_b || state->reference[0]!=state->reference[1] || state->mask[0]!=state->mask[1] ||
        (state->write_mask[0] && (d->fail_f!=1 || d->zfail_f!=1 || d->zpass_f!=1)) ||
        (state->write_mask[1] && (d->fail_b!=1 || d->zfail_b!=1 || d->zpass_b!=1))) return 1;
    unsigned kind=scan->classify(scan->user,state);if (!(kind&RT_LIGHT_CLASS_VALID)) return 1;
    view_t view=depth_view(&state->targets);uint64_t serial=state->targets.depth->serial;
    Entry *entry=scan->entries;
    while (entry && (entry->serial!=serial || memcmp(&entry->view,&view,sizeof view))) entry=entry->next;
    if (!entry) {
        entry=calloc(1,sizeof *entry);if (!entry) return 0;
        entry->serial=serial;entry->view=view;entry->next=scan->entries;scan->entries=entry;
    }
    // An indirect or conditional draw cannot guarantee a later resolve. Only
    // distinct equality tests can be served by one merged lighting dispatch.
    if (uncertain || state->conditional || d->sf_f!=3 || !state->program || entry->count>=8)
        entry->uncertain=1;
    else entry->order[entry->count++]=(RtLightingDraw){state->program->serial,state->mask[0],state->reference[0]};
    if (state->conditional) return 1;
    unsigned mask=state->mask[0]&255,reference=state->reference[0]&mask;
    for (unsigned i=0;i<256;i++) if (compare(d->sf_f,reference,i&mask)) {
        unsigned old=entry->values[i];entry->values[i]=!old || old==kind?kind:RT_LIGHT_CLASS_CONFLICT;
    }
    return 1;
}
static int walk(RtLightingClassScan *scan,RtLightingScanState *state,const op_hdr *h,unsigned depth) {
    int recipe=0;
    for (;;) {
        if (!h || h->size<sizeof *h || (h->size&7) || h->op>=OP_COUNT_) return 0;
        const void *p=nvn_op_payload(h);
        if (h->op==OP_RT_RECIPE_BEGIN) { if (recipe) return 0;recipe=1; }
        else if (h->op==OP_RT_RECIPE_END) { if (!recipe) return 0;recipe=0; }
        else if (recipe) { if (h->op==OP_END) return 0; }
        else switch (h->op) {
        case OP_END:return 1;
        case OP_JUMP:h=(const op_hdr*)(uintptr_t)((const p_jump*)p)->target;continue;
        case OP_CALL:
            if (depth>=8 || !walk(scan,state,nvn_op_first(((const p_jump*)p)->target),depth+1)) return 0;
            break;
        case OP_BIND_PROGRAM:state->program=((const p_bind_program*)p)->prog;break;
        case OP_SET_RT:state->targets=*(const p_set_rt*)p;break;
        case OP_BIND_STATE:{ const p_bind_state *b=p;if (b->kind==5) memcpy(&state->depth,b->bytes,sizeof state->depth);break; }
        case OP_STENCIL:{
            const p_stencil *s=p;
            for (unsigned i=0;i<2;i++) if (s->face&(1<<i)) {
                if (!s->which) state->mask[i]=s->value_mask;
                else if (s->which==1) state->write_mask[i]=s->mask;
                else state->reference[i]=s->ref;
            }
            break;
        }
        case OP_BIND_TEX:case OP_BIND_IMG:{ const p_bind_handles *b=p;int capacity=h->op==OP_BIND_TEX?128:32;
            if (b->stage==1 && b->first>=0 && b->n>=0 && b->n<=32 && b->first<=capacity-b->n)
                memcpy((h->op==OP_BIND_TEX?state->textures:state->images)+b->first,b->h,(size_t)b->n*8);
            break;
        }
        case OP_RENDER_ENABLE:state->disabled=!((const p_flag*)p)->value;state->conditional=0;break;
        case OP_RENDER_COND:state->conditional=1;break;
        case OP_RASTER_DISCARD:state->discard=((const p_flag*)p)->value!=0;break;
        case OP_DRAW:case OP_DRAW_IDX:case OP_DRAW_IDX_IND:
            if (!observe(scan,state,h->op==OP_DRAW_IDX_IND ||
                (h->op==OP_DRAW && ((const p_draw*)p)->count<=0) ||
                (h->op==OP_DRAW_IDX && ((const p_draw_idx*)p)->count<=0))) return 0;
            break;
        default:break;
        }
        h=nvn_op_next(h);
    }
}
RtLightingClassScan *rt_lighting_classes_scan(const RtLightingScanState *initial,const uint64_t *handles,int count,
    RtLightingClassify classify,void *user) {
    if (!initial || !classify || count<0 || (count && !handles)) return NULL;
    RtLightingClassScan *scan=calloc(1,sizeof *scan);if (!scan) return NULL;
    scan->classify=classify;scan->user=user;RtLightingScanState state=*initial;
    for (int i=0;i<count;i++) if (!handles[i] || !walk(scan,&state,nvn_op_first(handles[i]),0)) {
        rt_lighting_classes_free(scan);return NULL;
    }
    return scan;
}
static const Entry *find_entry(const RtLightingClassScan *scan,const p_set_rt *targets) {
    if (!scan || !targets || !targets->depth) return NULL;view_t view=depth_view(targets);
    for (const Entry *e=scan->entries;e;e=e->next)
        if (e->serial==targets->depth->serial && !memcmp(&e->view,&view,sizeof view)) return e;
    return NULL;
}
const uint32_t *rt_lighting_classes_find(const RtLightingClassScan *scan,const p_set_rt *targets) {
    const Entry *e=find_entry(scan,targets);return e?e->values:NULL;
}
int rt_lighting_order_matches(const RtLightingClassScan *scan,const p_set_rt *targets,
    const RtLightingDraw *expected,unsigned count) {
    const Entry *e=find_entry(scan,targets);
    return e && !e->uncertain && expected && count>=2 && count==e->count &&
        !memcmp(expected,e->order,count*sizeof *expected);
}
void rt_lighting_classes_free(RtLightingClassScan *scan) {
    if (!scan) return;while (scan->entries) { Entry *e=scan->entries;scan->entries=e->next;free(e); }free(scan);
}
