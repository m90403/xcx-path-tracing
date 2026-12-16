#include "graphics_quality.h"
#include "cfg.h"
#include "nvn_api.h"
#include "host.h"
#include "platform/platform.h"
#include <float.h>
#include <fenv.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

int rt_quality_boot_defer(const Cpu *c) {
    // main+271ce8 queues main+272900, which constructs this manager before
    // processing begins. The draw callback main+9716dc can run while that job
    // is pending. There is no command storage to consume before publication.
    // Defer only this void callback's initial null-manager window. Do not
    // invent a manager, run its constructor twice or mask later destruction.
    if (c->x[30]!=UINT64_C(0x70009716e0)) return 0;
    static unsigned ready,deferred;
    if (__atomic_load_n(&ready,__ATOMIC_ACQUIRE)) return 0;
    uint64_t manager=0;memcpy(&manager,(const void*)(uintptr_t)UINT64_C(0x70020d3d70),sizeof manager);
    if (manager) {
        if (!__atomic_exchange_n(&ready,1,__ATOMIC_ACQ_REL)) {
            unsigned n=__atomic_load_n(&deferred,__ATOMIC_RELAXED);
            if (n) { fenv_t environment;fegetenv(&environment);
                rt_log("rt boot manager: native constructor published; resuming reader after %u deferred callbacks",n);
                fesetenv(&environment); }
        }
        return 0;
    }
    if (!__atomic_fetch_add(&deferred,1,__ATOMIC_RELAXED)) {
        fenv_t environment;fegetenv(&environment);
        rt_log("rt boot manager: deferring initial reader until native constructor publishes command storage");
        fesetenv(&environment);
    }
    return 1;
}

void rt_quality_boot_observe(Cpu *c,unsigned event) {
    static _Thread_local int initialized,enabled;
    if (!initialized) { const char *s=getenv("XCX_RT_BOOT_TRACE");enabled=s && !strcmp(s,"1");initialized=1; }
    if (!enabled) return;
    uint64_t manager=0;memcpy(&manager,(const void*)(uintptr_t)UINT64_C(0x70020d3d70),sizeof manager);
    static unsigned reads;unsigned n=event?0:__atomic_add_fetch(&reads,1,__ATOMIC_RELAXED);
    if (event || !manager || n<=8) { fenv_t environment;fegetenv(&environment);
        rt_log("rt boot manager: event=%u thread=%u uptime=%.3f manager=%llx object=%llx caller=%llx cpu=%p",
        event,plat_thread_id(),(double)plat_process_uptime_ns()/1e9,(unsigned long long)manager,
        (unsigned long long)c->x[0],(unsigned long long)c->x[30],(void*)c);
        fesetenv(&environment);
    }
}

// Negative means maximum, zero means native. No quality multiplier ceiling.
// FLT_MAX is a representation limit, not an artistic distance limit.
float rt_quality_value(unsigned setting) {
    static const char *const keys[QUALITY_SETTING_COUNT] = {
        "XCX_QUALITY_PROP_DISTANCE", "XCX_QUALITY_PROP_LOD", "XCX_QUALITY_MAP_STREAM",
        "XCX_QUALITY_TEXTURE_MIPS", "XCX_QUALITY_TEXTURE_ANISO", "XCX_QUALITY_RT_DISTANCE",
        "XCX_QUALITY_POPULATION_DISTANCE"
    };
    static _Thread_local unsigned ready;
    static _Thread_local float values[QUALITY_SETTING_COUNT];
    if (setting >= QUALITY_SETTING_COUNT) return 0;
    if (!(ready & (1u << setting))) {
        fenv_t env; fegetenv(&env);
        const char *s = cfg_get(keys[setting]);
        float v = 0;
        if (s && (!strcmp(s,"maximum") || !strcmp(s,"unlimited") || !strcmp(s,"highest") || !strcmp(s,"finest"))) v = -1;
        else if (s && strcmp(s,"native")) {
            char *end;
            double n = strtod(s,&end);
            if (end != s && !*end && isfinite(n) && n >= 1 && n <= FLT_MAX) v = (float)n;
        }
        values[setting] = v;
        ready |= 1u << setting;
        fesetenv(&env);
    }
    return values[setting];
}
int rt_quality_unlimited(unsigned setting) { return rt_quality_value(setting) < 0; }

static int read_guest(uint64_t address,void *out,size_t size) {
    return address>=0x10000 && address<RT_ADDRESS_LIMIT && size<=RT_ADDRESS_LIMIT-address && plat_mem_read(address,out,size);
}
int rt_quality_first_resident(uint64_t owner,uint64_t record) {
    if (!rt_quality_unlimited(QUALITY_PROP_LOD)) return 0;
    uint32_t model, bits, count; uint64_t resident, data;
    if (!read_guest(record+32,&model,4) || !read_guest(owner+0xc0,&resident,8)) return 0;
    if (model & 0x80000000u) {
        if (!read_guest(owner+0x20,&data,8) || !read_guest(data+0x2c,&count,4)) return 0;
        uint64_t index=(uint64_t)(model & 0x7fffffffu)+count;
        if (index>UINT32_MAX) return 0;
        model=(uint32_t)index;
    }
    if (!read_guest(resident+(uint64_t)(model>>5)*4,&bits,4)) return 0;
    return (bits>>(model&31))&1;
}

static float extend(float native, float value) {
    // Native code squares ranges and uses them in fade arithmetic. Keep the
    // result finite with headroom for additions and subsequent multiplication.
    const float finite_range = sqrtf(FLT_MAX) / 16;
    if (!isfinite(native) || native < 0 || !value) return native;
    if (value < 0) return finite_range;
    return (float)fmin((double)native * value,finite_range);
}
void rt_quality_prop_range(Cpu *c, unsigned reg) {
    float value = rt_quality_value(QUALITY_PROP_LOD);
    if (!value || reg >= 32) return;
    fenv_t env; fegetenv(&env);
    float native; memcpy(&native,&c->v[reg],4);
    float range = extend(native,value);
    memcpy(&c->v[reg],&range,4);
    fesetenv(&env);
}
void rt_quality_map_stream(Cpu *c, int paired) {
    float value = rt_quality_value(QUALITY_MAP_STREAM);
    if (!value) return;
    fenv_t env; fegetenv(&env);
    // Native 0x9f50b0 computes the enter/leave margins before consulting its
    // stream residency bitsets. Extend both margins, preserving hysteresis.
    for (unsigned reg=8;reg<(paired?12u:10u);reg+=2) {
        float enter,leave; memcpy(&enter,&c->v[reg],4); memcpy(&leave,&c->v[reg+1],4);
        if (!isfinite(enter) || !isfinite(leave) || enter<0 || leave<enter) continue;
        float e=extend(enter,value), l=e+(leave-enter);
        memcpy(&c->v[reg],&e,4); memcpy(&c->v[reg+1],&l,4);
    }
    fesetenv(&env);
}
float rt_quality_ray_distance(void) {
    float v=rt_quality_value(QUALITY_RT_DISTANCE);
    return v<0 ? FLT_MAX : v>0 ? v : 10000.0f;
}

void rt_quality_population_range(Cpu *c, unsigned reg, int squared, int vehicle_only, unsigned site) {
    float scale=rt_quality_value(QUALITY_POPULATION_DISTANCE);
    if (scale<=1 || reg>=32) return;
    // The shared pop-gimmick evaluator also handles enemies. Only the original
    // traffic class opts into these sites: the VehiclePopList container's
    // 0x140-byte records (0x395724). Adjacent classes are not traffic evidence.
    if (vehicle_only) {
        uint64_t table;
        if (!read_guest(c->x[19], &table, sizeof table) ||
            table!=0x7001c4eec0ull) return;
    }
    fenv_t env; fegetenv(&env);
    float native; memcpy(&native, &c->v[reg], sizeof native);
    double result=(double)native*scale*(squared ? scale : 1.0);
    if (isfinite(native) && native>0 && result<=FLT_MAX) {
        float value=(float)result;
        memcpy(&c->v[reg], &value, sizeof value);
        // One diagnostic per hook/thread; no per-frame logging on the play path.
        static _Thread_local unsigned logged;
        if (site<32 && !(logged&(1u<<site))) {
            rt_log("quality: population site %u %s range %.9g -> %.9g (distance %.6gx)",
                   site, squared ? "squared" : "linear", native, value, scale);
            logged|=1u<<site;
        }
    }
    fesetenv(&env);
}

// Traffic models use projected size for detail/stream priority (0x99d808 ->
// 0x99d96c, consumed by 0x9b9be0 and 0x9e70c8). Their pop records can have
// unlimited/zero spawn ranges. Change only the temporary distance used by that
// estimate, never the camera, model bounds, actual position or frustum tests.
static uint64_t traffic_pointer(uint64_t address) {
    uint64_t value=0; read_guest(address,&value,sizeof value); return value;
}
static uint64_t traffic_engine(uint64_t record,uint32_t handle) {
    uint32_t current=0,serial=0;
    if (traffic_pointer(record)!=0x7001c4eec0ull ||
        !read_guest(record+0x128,&current,4) || current!=handle || !(handle&0x7ffff)) return 0;
    uint64_t base=traffic_pointer(0x7001d55130ull);
    if (!base) return 0;
    uint64_t slot=base+((handle>>19)&0xfff)*24ull+(handle&0x80000000u?0x1a038:0x10);
    if (!read_guest(slot+16,&serial,4) || serial!=(handle&0x7ffff)) return 0;
    uint64_t actor=traffic_pointer(slot);
    uint64_t visual=actor?traffic_pointer(actor+0x1f0):0;
    uint64_t proxy=visual?traffic_pointer(visual+0x40):0;
    uint64_t model=proxy?traffic_pointer(proxy+0xb0):0;
    return model?traffic_pointer(model+0x3e0):0;
}
void rt_quality_traffic_projection(Cpu *c) {
    float scale=rt_quality_value(QUALITY_POPULATION_DISTANCE);
    if (scale<=1) return;
    typedef struct { uint64_t record,engine; uint32_t handle; } Traffic;
    static _Thread_local Traffic *cache;
    static _Thread_local size_t count,capacity;
    static _Thread_local uint64_t frame;
    static _Thread_local int ready,logged;
    uint64_t now=__atomic_load_n(&gfx_counters.frames,__ATOMIC_RELAXED);
    if (!ready || frame!=now) {
        ready=1; frame=now; count=0;
        uint64_t manager=traffic_pointer(0x70026e27b8ull);
        uint64_t container=manager?traffic_pointer(manager+8):0;
        if (container && traffic_pointer(container)==0x7001c4f340ull) {
            uint64_t array=traffic_pointer(container+0x18);
            uint32_t n=0,allocated=0;
            if (read_guest(container+0x20,&n,4) && read_guest(container+0x24,&allocated,4) &&
                n<=allocated && array>=0x10000 && array<RT_ADDRESS_LIMIT &&
                (uint64_t)n*0x140<=RT_ADDRESS_LIMIT-array) {
                if (n>capacity) {
                    Traffic *next=realloc(cache,(size_t)n*sizeof *cache);
                    if (next) { cache=next; capacity=n; }
                }
                if (n<=capacity) for (uint32_t i=0;i<n;i++) {
                    uint64_t record=array+(uint64_t)i*0x140;
                    uint32_t handle=0;
                    if (!read_guest(record+0x128,&handle,4)) continue;
                    uint64_t engine=traffic_engine(record,handle);
                    if (engine) cache[count++]=(Traffic){record,engine,handle};
                }
            }
        }
    }
    for (size_t i=0;i<count;i++) {
        Traffic *t=&cache[i];
        if (t->engine!=c->x[19]) continue;
        // Revalidate ownership on every hit, including within one frame: a
        // destroyed model's address must not grant an unrelated model this bias.
        if (traffic_engine(t->record,t->handle)!=t->engine) return;
        fenv_t env; fegetenv(&env);
        float distance; memcpy(&distance,&c->v[0],4);
        if (isfinite(distance) && distance>0) {
            float effective=distance/scale;
            memcpy(&c->v[0],&effective,4);
            if (!logged) {
                rt_log("quality: traffic model projection distance %.9g -> %.9g (range %.6gx)",
                       distance,effective,scale);
                logged=1;
            }
        }
        fesetenv(&env);
        return;
    }
}
