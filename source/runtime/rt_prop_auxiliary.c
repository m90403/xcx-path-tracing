#include "rt_prop_auxiliary.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

// Virtual addresses belong exclusively to this private evaluator. The reader
// never forwards them to the live process, even for an out-of-range access.
#define AUX_BASE UINT64_C(0xfffe000000000000)
enum { AUX_STACK=8192,AUX_NODE=8192,AUX_POOL=8256,AUX_SCRATCH=8384,AUX_SLICES=12288 };
typedef struct { RtNativeEvalRead read;void *user;unsigned char *data;size_t bytes; } Memory;
static int source(void *user,uint64_t address,void *data,size_t bytes) {
    Memory *m=user;
    if (address>=AUX_BASE) {
        uint64_t at=address-AUX_BASE;
        if (at>m->bytes || bytes>m->bytes-at) return 0;
        memcpy(data,m->data+(size_t)at,bytes);return 1;
    }
    return m->read(m->user,address,data,bytes);
}
static int call(void *user,RtNativeEval *eval,Cpu *cpu,uint64_t function) {
    (void)user;(void)eval;
    // Main-module import relocations 0x1d7b0d0 and 0x1d7b0e0 identify these
    // two pure float operations. Other calls use the original isolated code.
    if (function==UINT64_C(0x7001732200) || function==UINT64_C(0x7001732220)) {
        uint32_t bits=(uint32_t)cpu->v[0];float value;memcpy(&value,&bits,4);
        value=function==UINT64_C(0x7001732200)?sqrtf(value):acosf(value);
        memcpy(&bits,&value,4);cpu->v[0]=bits;return 1;
    }
    return 0;
}
static void put32(Memory *m,size_t at,uint32_t value) { memcpy(m->data+at,&value,4); }
static void put64(Memory *m,size_t at,uint64_t value) { memcpy(m->data+at,&value,8); }
int rt_prop_auxiliary_evaluate(const Cpu *cpu,RtNativeEvalRead read,void *user,
    uint64_t context,uint64_t engine,uint64_t model,uint64_t instance,unsigned flags,
    void *output,size_t output_bytes,uint32_t *channels,uint64_t *fault) {
    if (channels) *channels=0;if (fault) *fault=0;
    if (!cpu || !read || !output || !channels || !rt_native_eval_available()) return 0;
    int16_t count=0;uint64_t render=0,uploads=0;
    // Original 0x991500 has two ten-pointer arrays in its 0x1b0-byte frame.
    // Do not execute malformed metadata that overlaps those frame locals.
    if (!read(user,model+0x28,&count,2) || count<=0 || count>10 ||
        output_bytes<(size_t)count*16 || !read(user,context+8,&render,8) ||
        !read(user,render+0x98,&uploads,8)) return 0;
    size_t scratch=AUX_SLICES+256,parameters=scratch+(size_t)count*64;
    size_t bytes=(parameters+(size_t)count*256+4095)&~(size_t)4095;
    Memory m={read,user,calloc(1,bytes),bytes};if (!m.data) return 0;
    if (!read(user,instance,m.data+AUX_NODE,40)) { free(m.data);return 0; }
    put64(&m,AUX_NODE+0x18,0);
    put64(&m,AUX_POOL+0x30,AUX_BASE+AUX_SLICES);
    put64(&m,AUX_POOL+0x38,AUX_BASE+parameters);put64(&m,AUX_POOL+0x40,AUX_BASE+parameters);
    put32(&m,AUX_SCRATCH,(uint32_t)count);put64(&m,AUX_SCRATCH+0x10,AUX_BASE+scratch);
    RtNativeEval *eval=rt_native_eval_create(source,call,&m);int ok=0;
    uint64_t pools[]={AUX_BASE+AUX_SCRATCH,AUX_BASE+AUX_POOL};
    if (eval && rt_native_eval_write(eval,context+0x10,&engine,8) &&
        rt_native_eval_write(eval,uploads+0x38,pools,sizeof pools)) {
        Cpu input=*cpu,result;input.sp=AUX_BASE+AUX_STACK;input.x[0]=context;input.x[1]=model;
        input.x[2]=1;input.x[3]=AUX_BASE+AUX_NODE;input.x[4]=0;input.x[5]=flags;
        if (rt_native_eval_run(eval,&input,UINT64_C(0x7000991500),&result) && result.x[0]==0) {
            unsigned char records[10][16];ok=1;
            for (int i=0;i<count;i++) {
                uint32_t slice[2];
                if (!rt_native_eval_read(eval,AUX_BASE+AUX_SLICES+8u*i,slice,sizeof slice) ||
                    slice[1]!=16 || slice[0]>(uint32_t)count*256-16 ||
                    !rt_native_eval_read(eval,AUX_BASE+parameters+slice[0],records[i],16)) { ok=0;break; }
                float scalar;memcpy(&scalar,records[i],4);
                if (!isfinite(scalar)) { ok=0;break; }
            }
            if (ok) { memcpy(output,records,(size_t)count*16);*channels=(uint32_t)count; }
        }
    }
    if (!ok && fault && eval) *fault=rt_native_eval_fault(eval);
    rt_native_eval_destroy(eval);free(m.data);return ok;
}
