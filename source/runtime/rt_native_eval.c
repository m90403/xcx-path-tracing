#include "rt_native_eval.h"
#include "simd.h"
#include "nvn_hmap.h"
#include <fenv.h>
#include <setjmp.h>
#include <stdlib.h>

enum { PAGE_BYTES=4096 };
// `original` is the page as it was read, kept from its first write on: most pages are only read.
typedef struct PrivatePage { unsigned char data[PAGE_BYTES],original[PAGE_BYTES];int written;struct PrivatePage *next; } PrivatePage;
// The pages of finished evaluations, for the next one of this thread (a few pages each, hundreds of evaluations a frame).
static _Thread_local PrivatePage *spare_pages;static _Thread_local unsigned spare_count;
enum { SPARE_PAGES=64, RECENT_PAGES=16 };
static void page_release(void *p) {
    if (spare_count>=SPARE_PAGES) { free(p);return; }
    ((PrivatePage*)p)->next=spare_pages;spare_pages=p;spare_count++;
}
struct RtNativeEval {
    RtNativeEvalRead read;
    RtNativeEvalCall call;
    void *user;
    nvn_hmap pages;
    jmp_buf escape;
    uint64_t fault,current;
    struct { uint64_t key;PrivatePage *page; } recent[RECENT_PAGES];   // by page number, in front of the map
};
static _Thread_local RtNativeEval *active;
int rt_native_eval_available(void) {
#if defined(XCX_PRIVATE_RT_NATIVE_EVAL)
    return 1;
#else
    return 0;
#endif
}
RtNativeEval *rt_native_eval_create(RtNativeEvalRead read,RtNativeEvalCall call,void *user) {
    if (!read) return NULL;RtNativeEval *e=calloc(1,sizeof *e);
    if (e) { e->read=read;e->call=call;e->user=user;nvn_hm_init(&e->pages,8); }return e;
}
void rt_native_eval_destroy(RtNativeEval *e) {
    if (!e) return;nvn_hm_clear(&e->pages,page_release);free(e->pages.keys);free(e->pages.vals);free(e);
}
static PrivatePage *page(RtNativeEval *e,uint64_t address) {
    uint64_t key=address&~(uint64_t)(PAGE_BYTES-1);unsigned slot=(unsigned)(key/PAGE_BYTES)%RECENT_PAGES;
    if (e->recent[slot].page && e->recent[slot].key==key) return e->recent[slot].page;
    PrivatePage *p=nvn_hm_get(&e->pages,&key);
    if (!p) {
        if ((p=spare_pages)) { spare_pages=p->next;spare_count--; }
        else if (!(p=malloc(sizeof *p))) return NULL;
        if (!e->read(e->user,key,p->data,PAGE_BYTES)) { page_release(p);return NULL; }
        p->written=0;nvn_hm_put(&e->pages,&key,p);
    }
    e->recent[slot].key=key;e->recent[slot].page=p;return p;
}
static int transfer(RtNativeEval *e,uint64_t address,void *data,size_t bytes,int write) {
    if (!e || (bytes && !data) || bytes>UINT64_MAX-address) return 0;
    while (bytes) {
        PrivatePage *p=page(e,address);if (!p) return 0;
        size_t offset=address&(PAGE_BYTES-1),n=PAGE_BYTES-offset;if (n>bytes) n=bytes;
        if (write) {
            if (!p->written) { memcpy(p->original,p->data,PAGE_BYTES);p->written=1; }
            memcpy(p->data+offset,data,n);
        } else memcpy(data,p->data+offset,n);
        address+=n;data=(unsigned char*)data+n;bytes-=n;
    }
    return 1;
}
int rt_native_eval_read(RtNativeEval *e,uint64_t a,void *p,size_t n) { return transfer(e,a,p,n,0); }
int rt_native_eval_write(RtNativeEval *e,uint64_t a,const void *p,size_t n) { return transfer(e,a,(void*)p,n,1); }
int rt_native_eval_modified(const RtNativeEval *e,uint64_t address,uint64_t bytes) {
    if (!e || bytes>UINT64_MAX-address) return 1;
    if (!bytes) return 0;
    for (size_t i=0;i<e->pages.cap;i++) if (e->pages.vals[i]) {
        const PrivatePage *p=e->pages.vals[i];if (!p->written) continue;
        uint64_t base;memcpy(&base,e->pages.keys+i*e->pages.klen,8);
        uint64_t lo=address>base?address:base,hi=address+bytes<base+PAGE_BYTES?address+bytes:base+PAGE_BYTES;
        if (lo<hi && memcmp(p->data+(lo-base),p->original+(lo-base),(size_t)(hi-lo))) return 1;
    }
    return 0;
}
uint64_t rt_native_eval_fault(const RtNativeEval *e) { return e?e->fault:0; }
static _Noreturn void fail(uint64_t address) { active->fault=address;longjmp(active->escape,1); }
#if defined(XCX_PRIVATE_RT_NATIVE_EVAL)
static void rt_native_eval_observe(Cpu *cpu,unsigned rings) {
    if (active->call && active->call(active->user,active,cpu,RT_NATIVE_EVAL_BUFFER_EVENT-rings)<0) fail(active->current);
}
static __uint128_t load(uint64_t address,size_t bytes) {
    __uint128_t value=0;if (!rt_native_eval_read(active,address,&value,bytes)) fail(address);return value;
}
static void store(uint64_t address,__uint128_t value,size_t bytes) {
    if (!rt_native_eval_write(active,address,&value,bytes)) fail(address);
}
static uint64_t private_ldx32(Cpu *cpu,uint64_t address) {
    uint32_t value=(uint32_t)load(address,4);cpu->excl_addr=address;cpu->excl_val=value;return value;
}
static uint32_t private_stx32(Cpu *cpu,uint64_t address,uint64_t value) {
    if (cpu->excl_addr!=address) return 1;
    cpu->excl_addr=UINT64_MAX;
    if ((uint32_t)load(address,4)!=(uint32_t)cpu->excl_val) return 1;
    store(address,(uint32_t)value,4);return 0;
}
// simd.h was compiled before LD/ST are redirected below. Its structure
// load/store helpers therefore need private versions as well. Register lane
// helpers are pure; every memory access here uses the owned page store.
static inline void private_sl_sts(Cpu *c,int sz,int selem,int idx,int t,uint64_t a) {
    for (int s=0;s<selem;s++) store(a+((uint64_t)s<<sz),lget(&c->v[(t+s)&31],sz,idx),1u<<sz);
}
static inline void private_sl_lds(Cpu *c,int sz,int selem,int idx,int t,uint64_t a) {
    for (int s=0;s<selem;s++) lset(&c->v[(t+s)&31],sz,idx,(uint64_t)load(a+((uint64_t)s<<sz),1u<<sz));
}
static inline void private_sl_ldr(Cpu *c,int q,int sz,int selem,int t,uint64_t a) {
    uint64_t values[4];
    for (int s=0;s<selem;s++) values[s]=(uint64_t)load(a+((uint64_t)s<<sz),1u<<sz);
    for (int s=0;s<selem;s++) {
        u128 value=0;for (int lane=0;lane<((8<<q)>>sz);lane++) lset(&value,sz,lane,values[s]);
        c->v[(t+s)&31]=value;
    }
}
static inline void private_sl_ldm(Cpu *c,int q,int sz,int selem,int rpt,int t,uint64_t a) {
    u128 values[4]={0};
    for (int k=0;k<rpt;k++) for (int lane=0;lane<((8<<q)>>sz);lane++)
        for (int s=0;s<selem;s++,a+=1u<<sz) lset(values+k+s,sz,lane,(uint64_t)load(a,1u<<sz));
    for (int i=0;i<rpt+selem-1;i++) c->v[(t+i)&31]=values[i];
}
static inline void private_sl_stm(Cpu *c,int q,int sz,int selem,int rpt,int t,uint64_t a) {
    for (int k=0;k<rpt;k++) for (int lane=0;lane<((8<<q)>>sz);lane++)
        for (int s=0;s<selem;s++,a+=1u<<sz) store(a,lget(&c->v[(t+k+s)&31],sz,lane),1u<<sz);
}
#endif
static void rt_native_eval_dispatch(Cpu *cpu,uint64_t function);

// These overrides apply only to the private generated functions below. The
// ordinary recompilation keeps its direct memory access and normal dispatch.
#undef FN_ENTER
#define FN_ENTER(a) do { active->current=(a); } while(0)
#undef LD8
#undef LD16
#undef LD32
#undef LD64
#undef LD128
#undef ST8
#undef ST16
#undef ST32
#undef ST64
#undef ST128
#define LD8(a) ((uint8_t)load((a),1))
#define LD16(a) ((uint16_t)load((a),2))
#define LD32(a) ((uint32_t)load((a),4))
#define LD64(a) ((uint64_t)load((a),8))
#define LD128(a) load((a),16)
#define ST8(a,v) store((a),(uint8_t)(v),1)
#define ST16(a,v) store((a),(uint16_t)(v),2)
#define ST32(a,v) store((a),(uint32_t)(v),4)
#define ST64(a,v) store((a),(uint64_t)(v),8)
#define ST128(a,v) store((a),(v),16)
// Acquire/release helpers also access guest memory. Private evaluation has
// one thread and must use its owned pages, never dereference a live address.
#define lda8(a) LD8(a)
#define lda16(a) LD16(a)
#define lda32(a) LD32(a)
#define lda64(a) LD64(a)
#define stl8(a,v) ST8(a,v)
#define stl16(a,v) ST16(a,v)
#define stl32(a,v) ST32(a,v)
#define stl64(a,v) ST64(a,v)
#define ldx32 private_ldx32
#define stx32 private_stx32
#define sl_sts private_sl_sts
#define sl_lds private_sl_lds
#define sl_ldr private_sl_ldr
#define sl_ldm private_sl_ldm
#define sl_stm private_sl_stm
#define rt_brk(c,i,pc) fail(pc)
#define rt_udf(c,pc) fail(pc)
#if defined(XCX_PRIVATE_RT_NATIVE_EVAL)
#include "rt_native_eval_generated.h"
#else
static const struct { uint64_t address;GuestFn function; } isolated_functions[]={{0,NULL}};
#endif
static void rt_native_eval_dispatch(Cpu *cpu,uint64_t function) {
    if (active->call) {
        int result=active->call(active->user,active,cpu,function);
        if (result>0) return;
        if (result<0) fail(function);
    }
#if defined(XCX_PRIVATE_RT_NATIVE_EVAL)
    // Original allocator mutex acquisition exchanges 1, then waits while the
    // previous value was 1. A captured held lock cannot become available in
    // this single-threaded snapshot. Abort before any exchange and retry with
    // a new snapshot; never clear a live/copied lock or call the wait services.
    if (function==UINT64_C(0x700094e360) && (uint32_t)load(cpu->x[0],4)==1u) fail(function);
#endif
    size_t low=0,high=sizeof isolated_functions/sizeof *isolated_functions;
    while (low<high) {
        size_t middle=low+(high-low)/2;uint64_t a=isolated_functions[middle].address;
        if (a<function) low=middle+1;else high=middle;
    }
    if (low==sizeof isolated_functions/sizeof *isolated_functions || isolated_functions[low].address!=function ||
        !isolated_functions[low].function) fail(function);
    isolated_functions[low].function(cpu);
}
int rt_native_eval_run(RtNativeEval *e,const Cpu *input,uint64_t function,Cpu *output) {
    if (!e || !input || !output || input==output || active) return 0;
    Cpu cpu=*input;fenv_t environment;fegetenv(&environment);e->fault=0;active=e;
    int result=0;
    if (!setjmp(e->escape)) { rt_native_eval_dispatch(&cpu,function);*output=cpu;result=1; }
    active=NULL;fesetenv(&environment);return result;
}
