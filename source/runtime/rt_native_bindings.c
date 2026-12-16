#include "rt_native_bindings.h"
#include "nvn_api.h"
#include "nvn_state_eval.h"
#include "host.h"
#include <stdlib.h>
#include <string.h>

struct RtNativeBindings {
    RtNativeEvalRead read;
    RtNativeBindingName name;
    RtNativeBindingReference reference;
    void *user;
    RtNativeEval *eval;
    unsigned char *commands;
    size_t bytes,capacity;
    uint64_t command_buffer,fault;
    uint64_t native_owner;
    unsigned native_rings;
    struct { p_bind_buf range;RtNativeBufferRef reference;unsigned active,inline_bytes; } buffers[2][6][18];
    NVNbufferRange vertices[16];
    const RtNativeBindingPatch *patches;size_t patch_count;
};
static int source(void *user,uint64_t address,void *data,size_t bytes) {
    RtNativeBindings *b=user;return b->read(b->user,address,data,bytes);
}
static void *emit(RtNativeBindings *b,uint32_t op,size_t payload) {
    if (payload>UINT32_MAX-15) return NULL;
    size_t bytes=(payload+sizeof(op_hdr)+7)&~(size_t)7;
    if (bytes>SIZE_MAX-b->bytes) return NULL;
    size_t total=b->bytes+bytes;
    if (total>b->capacity) {
        size_t capacity=b->capacity?b->capacity:4096;
        while (capacity<total) { if (capacity>SIZE_MAX/2) { capacity=total;break; }capacity*=2; }
        void *next=realloc(b->commands,capacity);if (!next) return NULL;
        b->commands=next;b->capacity=capacity;
    }
    op_hdr *header=(void*)(b->commands+b->bytes);memset(header,0,bytes);
    *header=(op_hdr){op,(uint32_t)bytes};b->bytes=total;return header+1;
}
#define OUT(op,type,value) do { type *out=emit(b,op,sizeof(type));if (!out) return -1;*out=(value);return 1; } while(0)
#define IS(s) (!strcmp(name,s))
static int copy(RtNativeBindings *b,uint64_t address,void *data,size_t bytes) {
    return rt_native_eval_read(b->eval,address,data,bytes);
}
static int draw_buffers(RtNativeBindings *b) {
    // Take bytes at each draw, not at the end of a native setup sequence: the
    // original can reuse one work buffer for several distinct material draws.
    for (unsigned i=0;i<16;i++) if (b->vertices[i].size &&
        rt_native_eval_modified(b->eval,b->vertices[i].address,b->vertices[i].size)) return 0;
    for (unsigned kind=0;kind<2;kind++) for (unsigned stage=0;stage<6;stage++) for (unsigned slot=0;slot<18;slot++) {
        typeof(b->buffers[0][0][0]) *bound=&b->buffers[kind][stage][slot];
        if (!bound->active || !bound->range.size) continue;
        const p_bind_buf *range=&bound->range;
        if (rt_native_eval_modified(b->eval,range->addr,range->size)) {
            if (range->size>UINT32_MAX-sizeof(p_rt_bind_bytes)-15) return 0;
            p_rt_bind_bytes *out=emit(b,OP_RT_BIND_BYTES,sizeof *out+(size_t)range->size);
            if (!out || !copy(b,range->addr,out->data,(size_t)range->size)) return 0;
            out->binding=*range;out->storage=kind;out->reference=bound->reference;bound->inline_bytes=1;
        } else if (bound->inline_bytes) {
            RtNativeBufferRef *ref=emit(b,OP_RT_BUFFER_ID,sizeof *ref);if (!ref) return 0;*ref=bound->reference;
            p_bind_buf *out=emit(b,kind?OP_BIND_SSBO:OP_BIND_UBO,sizeof *out);if (!out) return 0;*out=*range;
            bound->inline_bytes=0;
        }
    }
    return 1;
}
static int call(void *user,RtNativeEval *eval,Cpu *c,uint64_t function) {
    RtNativeBindings *b=user;
    if (function>=RT_NATIVE_EVAL_BUFFER_EVENT-2) {
        b->native_rings=(unsigned)(RT_NATIVE_EVAL_BUFFER_EVENT-function);
        b->native_owner=b->native_rings?c->x[0]:0;return 1;
    }
    const char *name=b->name(b->user,function);
    if (!name) return 0;
    if (!strncmp(name,"nvn:",4)) name+=4;
    size_t state_bytes=nvn_state_eval_bytes(name);
    if (state_bytes) {
        _Alignas(16) unsigned char state[24];
        if (state_bytes>sizeof state || !copy(b,c->x[0],state,state_bytes) ||
            !nvn_state_eval_apply(name,c,state) || !rt_native_eval_write(eval,c->x[0],state,state_bytes)) return -1;
        return 1;
    }
    if (strncmp(name,"nvnCommandBuffer",16)) return -1;
    if (!b->command_buffer) b->command_buffer=c->x[0];
    if (b->command_buffer!=c->x[0]) return -1;
    int stage=(int)c->x[1],first=(int)c->x[2];
    if (IS("nvnCommandBufferBindProgram")) {
        OUT(OP_BIND_PROGRAM,p_bind_program,((p_bind_program){(const prog_t*)(uintptr_t)c->x[1],(int)c->x[2]}));
    }
    static const struct { const char *name;size_t bytes; } states[]={
        {"nvnCommandBufferBindBlendState",sizeof(blend_st)}, {"nvnCommandBufferBindColorState",sizeof(color_st)},
        {"nvnCommandBufferBindChannelMaskState",sizeof(chmask_st)}, {"nvnCommandBufferBindMultisampleState",sizeof(ms_st)},
        {"nvnCommandBufferBindPolygonState",sizeof(poly_st)}, {"nvnCommandBufferBindDepthStencilState",sizeof(ds_st)}
    };
    for (unsigned i=0;i<sizeof states/sizeof *states;i++) if (IS(states[i].name)) {
        p_bind_state *out=emit(b,OP_BIND_STATE,sizeof *out);if (!out) return -1;out->kind=i;
        return copy(b,c->x[1],out->bytes,states[i].bytes)?1:-1;
    }
    if (IS("nvnCommandBufferBindVertexAttribState") || IS("nvnCommandBufferBindVertexStreamState")) {
        int n=(int)c->x[1];if (n<0 || n>16) return -1;
        if (IS("nvnCommandBufferBindVertexAttribState")) {
            p_bind_vattr *out=emit(b,OP_BIND_VATTR,offsetof(p_bind_vattr,st)+4u*n);if (!out) return -1;out->n=n;
            return copy(b,c->x[2],out->st,4u*n)?1:-1;
        }
        p_bind_vstream *out=emit(b,OP_BIND_VSTREAM,offsetof(p_bind_vstream,st)+sizeof(vs_st)*n);
        if (!out) return -1;out->n=n;return copy(b,c->x[2],out->st,sizeof(vs_st)*n)?1:-1;
    }
    if (IS("nvnCommandBufferBindVertexBuffer") || IS("nvnCommandBufferBindVertexBuffers")) {
        int index=(int)c->x[1],single=IS("nvnCommandBufferBindVertexBuffer"),n=single?1:(int)c->x[2];
        if (index<0 || n<0 || index>16 || n>16-index) return -1;
        p_bind_vbuf *out=emit(b,OP_BIND_VBUF,offsetof(p_bind_vbuf,r)+sizeof(NVNbufferRange)*n);
        if (!out) return -1;out->first=index;out->n=n;
        if (single) out->r[0]=(NVNbufferRange){c->x[2],c->x[3]};
        else if (!copy(b,c->x[3],out->r,sizeof(NVNbufferRange)*n)) return -1;
        memcpy(b->vertices+index,out->r,sizeof(NVNbufferRange)*n);
        return 1;
    }
    static const struct { const char *name;unsigned op;int array,deferred; } buffers[]={
        {"nvnCommandBufferBindUniformBuffer",OP_BIND_UBO,0}, {"nvnCommandBufferBindUniformBuffers",OP_BIND_UBO,1},
        {"nvnCommandBufferBindUniformBuffersDeferred",OP_BIND_UBO,1}, {"nvnCommandBufferBindStorageBuffer",OP_BIND_SSBO,0},
        {"nvnCommandBufferBindStorageBuffers",OP_BIND_SSBO,1}, {"nvnCommandBufferBindStorageBuffersDeferred",OP_BIND_SSBO,1},
        {"nvnCommandBufferBindTexture",OP_BIND_TEX}, {"nvnCommandBufferBindTextures",OP_BIND_TEX,1},
        {"nvnCommandBufferBindTexturesDeferred",OP_BIND_TEX,1,1}, {"nvnCommandBufferBindImage",OP_BIND_IMG},
        {"nvnCommandBufferBindImages",OP_BIND_IMG,1}, {"nvnCommandBufferBindImagesDeferred",OP_BIND_IMG,1,1},
        {"nvnCommandBufferBindSeparateTexture",OP_BIND_TEX}, {"nvnCommandBufferBindSeparateTextures",OP_BIND_TEX,1},
        {"nvnCommandBufferBindSeparateTexturesDeferred",OP_BIND_TEX,1,1}, {"nvnCommandBufferBindSeparateSampler",OP_BIND_SAMP},
        {"nvnCommandBufferBindSeparateSamplers",OP_BIND_SAMP,1}, {"nvnCommandBufferBindSeparateSamplersDeferred",OP_BIND_SAMP,1,1}
    };
    for (unsigned i=0;i<sizeof buffers/sizeof *buffers;i++) if (IS(buffers[i].name)) {
        int n=buffers[i].array?(int)c->x[3]:1;unsigned op=buffers[i].op;
        int limit=op==OP_BIND_UBO?18:op==OP_BIND_SSBO?16:op==OP_BIND_IMG?32:128;
        if (stage<0 || stage>=6 || first<0 || n<0 || first>limit || n>limit-first ||
            ((op==OP_BIND_TEX || op==OP_BIND_IMG || op==OP_BIND_SAMP) && n>32)) return -1;
        if (op==OP_BIND_UBO || op==OP_BIND_SSBO) {
            for (int j=0;j<n;j++) {
                NVNbufferRange range={c->x[3],c->x[4]};
                if (buffers[i].array && !copy(b,c->x[4]+sizeof range*j,&range,sizeof range)) return -1;
                RtNativeBufferRef reference={0};
                if (b->native_rings && b->reference) {
                    if (rt_native_eval_modified(eval,b->native_owner,b->native_rings==2?56:40)) return -1;
                    if (b->reference(b->user,b->native_owner,b->native_rings,range.address,range.size,&reference)) {
                        RtNativeBufferRef *out=emit(b,OP_RT_BUFFER_ID,sizeof *out);if (!out) return -1;*out=reference;
                    }
                }
                p_bind_buf *out=emit(b,op,sizeof *out);if (!out) return -1;
                *out=(p_bind_buf){stage,first+j,range.address,range.size};
                b->buffers[op==OP_BIND_SSBO][stage][first+j]=(typeof(b->buffers[0][0][0])){*out,reference,1,0};
            }
        } else {
            p_bind_handles *out=emit(b,op,offsetof(p_bind_handles,h)+8u*n);if (!out) return -1;
            out->stage=stage;out->first=first;out->n=n;out->src=buffers[i].deferred?c->x[4]:0;
            if (buffers[i].array) { if (!copy(b,c->x[4],out->h,8u*n)) return -1; }
            else out->h[0]=c->x[3];
        }
        return 1;
    }
    if (IS("nvnCommandBufferSetRasterizerDiscard")) OUT(OP_RASTER_DISCARD,p_flag,((p_flag){(c->x[1]&255)!=0}));
    if (IS("nvnCommandBufferBarrier")) OUT(OP_BARRIER,p_barrier,((p_barrier){(int)c->x[1]}));
    if (IS("nvnCommandBufferSetPrimitiveRestart")) OUT(OP_PRIM_RESTART,p_prim_restart,((p_prim_restart){(c->x[1]&255)!=0,(uint32_t)c->x[2]}));
    if (IS("nvnCommandBufferSetStencilValueMask")) OUT(OP_STENCIL,p_stencil,((p_stencil){stage,first,0,0,0}));
    if (IS("nvnCommandBufferSetStencilMask")) OUT(OP_STENCIL,p_stencil,((p_stencil){stage,0,first,0,1}));
    if (IS("nvnCommandBufferSetStencilRef")) OUT(OP_STENCIL,p_stencil,((p_stencil){stage,0,0,first,2}));
    if (IS("nvnCommandBufferSetPolygonOffsetClamp")) OUT(OP_POLY_OFFSET,p_poly_offset,((p_poly_offset){arg_s(c,0),arg_s(c,1),arg_s(c,2)}));
    if (IS("nvnCommandBufferDrawElements") || IS("nvnCommandBufferDrawElementsBaseVertex") || IS("nvnCommandBufferDrawElementsInstanced")) {
        int instanced=IS("nvnCommandBufferDrawElementsInstanced"),base=instanced || IS("nvnCommandBufferDrawElementsBaseVertex");
        if (first<0 || c->x[3]>2 || rt_native_eval_modified(eval,c->x[4],(uint64_t)first<<c->x[3]) || !draw_buffers(b)) return -1;
        OUT(OP_DRAW_IDX,p_draw_idx,((p_draw_idx){stage,first,(int)c->x[3],base?(int)c->x[5]:0,
            instanced?(int)c->x[6]:0,instanced?(int)c->x[7]:1,c->x[4]}));
    }
    if (IS("nvnCommandBufferDrawArrays") || IS("nvnCommandBufferDrawArraysInstanced")) {
        int instanced=IS("nvnCommandBufferDrawArraysInstanced");
        if (!draw_buffers(b)) return -1;
        OUT(OP_DRAW,p_draw,((p_draw){stage,first,(int)c->x[3],instanced?(int)c->x[4]:0,instanced?(int)c->x[5]:1}));
    }
    return -1; // No unrecognized command can touch the live backend.
}
RtNativeBindings *rt_native_bindings_create(RtNativeEvalRead read,RtNativeBindingName name,void *user) {
    if (!read || !name) return NULL;RtNativeBindings *b=calloc(1,sizeof *b);
    if (b) { b->read=read;b->name=name;b->user=user; }return b;
}
void rt_native_bindings_destroy(RtNativeBindings *b) {
    if (b) { rt_native_eval_destroy(b->eval);free(b->commands);free(b); }
}
void rt_native_bindings_set_reference(RtNativeBindings *b,RtNativeBindingReference reference) {
    if (b) b->reference=reference;
}
void rt_native_bindings_set_patches(RtNativeBindings *b,const RtNativeBindingPatch *patches,size_t count) {
    if (b) { b->patches=patches;b->patch_count=count; }
}
int rt_native_bindings_capture(RtNativeBindings *b,const Cpu *input,uint64_t function,uint64_t context,uint64_t vertex) {
    RtNativeBindingStep step={input,function};return rt_native_bindings_capture_steps(b,&step,1,context,vertex);
}
int rt_native_bindings_capture_steps(RtNativeBindings *b,const RtNativeBindingStep *steps,size_t count,uint64_t context,uint64_t vertex) {
    if (!b || !steps || !count) return 0;
    for (size_t i=0;i<count;i++) if (!steps[i].input) return 0;
    rt_native_eval_destroy(b->eval);b->eval=rt_native_eval_create(source,call,b);
    b->bytes=0;b->fault=0;b->command_buffer=0;b->native_rings=0;b->native_owner=0;if (!b->eval) return 0;
    memset(b->buffers,0,sizeof b->buffers);memset(b->vertices,0,sizeof b->vertices);
    Cpu args=*steps[0].input,out;
    if (b->patch_count && !b->patches) goto invalid;
    for (size_t i=0;i<b->patch_count;i++) {
        const RtNativeBindingPatch *p=b->patches+i;
        if (!p->data || !rt_native_eval_write(b->eval,p->address,p->data,p->bytes)) { b->fault=p->address;goto invalid; }
    }
    if (context) { args.x[0]=context;if (!rt_native_eval_run(b->eval,&args,0x70009bd230ull,&out)) goto failure; }
    if (vertex) { args.x[0]=vertex;if (!rt_native_eval_run(b->eval,&args,0x7000a015f0ull,&out)) goto failure; }
    for (size_t i=0;i<count;i++) if (!rt_native_eval_run(b->eval,steps[i].input,steps[i].function,&out)) goto failure;
    for (size_t at=0;at<b->bytes;) {
        op_hdr *header=(void*)(b->commands+at);void *payload=header+1;
        uint64_t address=0,bytes=0;
        if (header->op==OP_BIND_PROGRAM) { address=(uintptr_t)((p_bind_program*)payload)->prog;bytes=sizeof(prog_t); }
        if (bytes && rt_native_eval_modified(b->eval,address,bytes)) { b->fault=address;goto invalid; }
        if (header->op==OP_BIND_TEX || header->op==OP_BIND_IMG || header->op==OP_BIND_SAMP) {
            p_bind_handles *r=payload;
            // Private temporary handle arrays have no lifetime after this
            // transaction. Preserve their final values as immediate records.
            if (r->src && rt_native_eval_modified(b->eval,r->src,8ull*r->n)) {
                if (!copy(b,r->src,r->h,8u*r->n)) { b->fault=r->src;goto invalid; }r->src=0;
            }
        }
        at+=header->size;
    }
    return 1;
failure:
    b->fault=rt_native_eval_fault(b->eval);
invalid:
    b->bytes=0;return 0;
}
const void *rt_native_bindings_commands(const RtNativeBindings *b,size_t *bytes) {
    if (bytes) *bytes=b?b->bytes:0;return b?b->commands:NULL;
}
uint64_t rt_native_bindings_fault(const RtNativeBindings *b) { return b?b->fault:0; }
