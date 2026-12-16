#include "rt_prop_animation.h"
#include "host.h"
#include "platform/platform.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <fenv.h>

struct RtPropAnimation {
    unsigned char record[44];
    unsigned char *data;
    size_t used,capacity,nodes,palette;
};
static int read_at(uint64_t address,void *out,size_t bytes) {
    return address>=0x10000 && address<RT_ADDRESS_LIMIT && bytes<=RT_ADDRESS_LIMIT-address && plat_mem_read(address,out,bytes);
}
static uint32_t u32(const void *p) { uint32_t v;memcpy(&v,p,4);return v; }
static uint16_t u16(const void *p) { uint16_t v;memcpy(&v,p,2);return v; }
static int append(RtPropAnimation *a,uint64_t address,size_t bytes,uint32_t *offset) {
    // Native record offsets are unsigned 32-bit byte offsets, not host pointers.
    size_t first=(a->used+15)&~(size_t)15;
    if (first>UINT32_MAX || bytes>UINT32_MAX-first) return 0;
    size_t need=first+bytes;
    if (need>a->capacity) {
        size_t capacity=a->capacity?a->capacity:256;
        while (capacity<need) { if (capacity>SIZE_MAX/2) { capacity=need;break; } capacity*=2; }
        void *data=realloc(a->data,capacity);if (!data) return 0;
        a->data=data;a->capacity=capacity;
    }
    memset(a->data+a->used,0,first-a->used);
    if (bytes && !read_at(address,a->data+first,bytes)) return 0;
    a->used=need;*offset=(uint32_t)first;return 1;
}
void rt_prop_animation_free(RtPropAnimation *a) { if (a) { free(a->data);free(a); } }
size_t rt_prop_animation_bytes(const RtPropAnimation *a) { return a?16+a->palette*48:0; }
RtPropAnimation *rt_prop_animation_copy(uint64_t engine,uint32_t model) {
    uint64_t models=0,animation=0,records=0,base=0;uint32_t count=0;unsigned char model_record[68];
    if (!read_at(engine+0x180,&count,4) || model>=count ||
        !read_at(engine+0x178,&models,8) || !read_at(models+68ull*model,model_record,sizeof model_record) ||
        !(u32(model_record+8)&4) || !read_at(engine+0x140,&animation,8) ||
        !read_at(animation+0x18,&records,8) || !read_at(animation,&base,8) ||
        models>=RT_ADDRESS_LIMIT || records>=RT_ADDRESS_LIMIT || base>=RT_ADDRESS_LIMIT) return NULL;
    RtPropAnimation *a=calloc(1,sizeof *a);if (!a) return NULL;
    // 0x9f8c94 selects the animation record. 0x98d9c0 evaluates nodes in
    // order, then emits the selected nodes as three transposed affine rows.
    if (!read_at(records+44ull*u16(model_record+0x2c),a->record,sizeof a->record)) goto fail;
    int32_t nodes=(int32_t)u32(a->record+4),palette=(int32_t)u32(a->record+12);
    if (nodes<=0 || palette<=0 || (size_t)palette>(SIZE_MAX-16)/48 || (size_t)nodes>SIZE_MAX/124) goto fail;
    a->nodes=(size_t)nodes;a->palette=(size_t)palette;
    uint32_t node_offset,map_offset;
    if (!append(a,base+u32(a->record+8),a->nodes*124,&node_offset) ||
        !append(a,base+u32(a->record+16),a->palette*4,&map_offset)) goto fail;
    memcpy(a->record+8,&node_offset,4);memcpy(a->record+16,&map_offset,4);
    for (size_t i=0;i<a->palette;i++) if (u32(a->data+map_offset+4*i)>=a->nodes) goto fail;
    for (size_t i=0;i<a->nodes;i++) {
        size_t at=node_offset+124*i;int16_t parent=(int16_t)u16(a->data+at+0x70);
        // The original accesses an already computed matrix, or -1 for a root.
        if (parent < -1 || (parent>=0 && (size_t)parent>=i)) goto fail;
        int32_t tracks=(int32_t)u32(a->data+at+0x78);if (tracks<0 || (size_t)tracks>SIZE_MAX/20) goto fail;
        uint32_t track_offset;
        if (!tracks) continue;
        if (!append(a,base+u32(a->data+at+0x74),(size_t)tracks*20,&track_offset)) goto fail;
        memcpy(a->data+at+0x74,&track_offset,4);
        for (int32_t j=0;j<tracks;j++) {
            size_t t=track_offset+20ull*(uint32_t)j;int32_t keys=(int32_t)u32(a->data+t+16);
            // Nine native callbacks write translation, rotation and scale.
            // Every curve reads at least its first or final 16-byte key.
            if (u16(a->data+t)>=9 || keys<=0 || (size_t)keys>SIZE_MAX/16) goto fail;
            uint32_t key_offset;
            if (!append(a,base+u32(a->data+t+12),(size_t)keys*16,&key_offset)) goto fail;
            memcpy(a->data+t+12,&key_offset,4);
        }
    }
    return a;
fail: rt_prop_animation_free(a);return NULL;
}
int rt_prop_animation_evaluate(const RtPropAnimation *a,const Cpu *cpu,float time,void *output,size_t bytes) {
    if (!a || !cpu || !output || !isfinite(time) || bytes<rt_prop_animation_bytes(a) || a->nodes>SIZE_MAX/64) return 0;
    void *scratch=calloc(a->nodes,64);if (!scratch) return 0;
    // The evaluator's own frame is 224 bytes; its only calls are the nine
    // leaf component setters and sinf/cosf. A private host-backed guest stack
    // avoids overwriting the interrupted native function's locals.
    _Alignas(16) unsigned char stack[4096]={0},context[24]={0},engine[0x148]={0},animation[32]={0},state[16]={0};
    uint64_t pointer=(uint64_t)(uintptr_t)engine;memcpy(context+16,&pointer,8);
    pointer=(uint64_t)(uintptr_t)animation;memcpy(engine+0x140,&pointer,8);
    pointer=(uint64_t)(uintptr_t)a->data;memcpy(animation,&pointer,8);memcpy(state+8,&time,4);
    Cpu call=*cpu;call.sp=(uint64_t)(uintptr_t)(stack+sizeof stack);
    fenv_t environment;fegetenv(&environment);
    memset(output,0,rt_prop_animation_bytes(a));float count=(float)a->palette;memcpy(output,&count,4);
    rt_call(&call,0x700098d9c0ull,5,(uint64_t)(uintptr_t)context,(uint64_t)(uintptr_t)state,
        (uint64_t)(uintptr_t)scratch,(uint64_t)(uintptr_t)((unsigned char*)output+16),(uint64_t)(uintptr_t)a->record);
    fesetenv(&environment);free(scratch);
    const float *values=output;for (size_t i=0;i<rt_prop_animation_bytes(a)/4;i++) if (!isfinite(values[i])) return 0;
    return 1;
}
