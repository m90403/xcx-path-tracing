// First-stage ray-traced sun investigation. Observe the data that the original draws
// actually bind. Do not guess position attributes, light directions, or material opacity.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "cfg.h"
#include "host.h"
#include "vk_rt_sun.h"

static uint64_t survey_shader_hash(const GfxShader *shader) {
    static struct { const GfxShader *shader; uint64_t hash; } cache[2048];
    static unsigned used;
    if (!shader) return 0;
    for (unsigned i=0;i<used;i++) if (cache[i].shader==shader) return cache[i].hash;
    uint64_t words=0, hash=0xcbf29ce484222325ull;
    const unsigned char *bytes=(const unsigned char *)gfx_shader_spirv(shader,&words);
    for (uint64_t i=0;i<words*4;i++) hash=(hash^bytes[i])*0x100000001b3ull;
    if (used<2048) cache[used].shader=shader,cache[used++].hash=hash;
    return hash;
}

void vk_rt_sun_observe(VkExec *ex, const VkPipeState *state, int32_t count) {
    static int initialized;
    static uint64_t wanted, end, step=1;
    static FILE *out;
    if (!initialized) {
        initialized = 1;
        const char *frame = cfg_get("XCX_RT_SURVEY_FRAME");
        const char *path = cfg_get("XCX_RT_SURVEY_PATH");
        if (frame && path && *path) {
            wanted = strtoull(frame, NULL, 10);
            const char *last=cfg_get("XCX_RT_SURVEY_END"), *interval=cfg_get("XCX_RT_SURVEY_STEP");
            end=last?strtoull(last,NULL,10):wanted;
            if (end<wanted) end=wanted;
            if (interval) step=strtoull(interval,NULL,10);
            if (!step) step=1;
            if (wanted) out = fopen(path, "wb");
            if (wanted && !out) rt_log("rt sun: cannot open survey %s", path);
        }
    }
    if (!out) return;
    uint64_t frame = __atomic_load_n(&gfx_counters.frames, __ATOMIC_RELAXED) + 1;
    if (frame > end) { fclose(out); out = NULL; return; }
    if (frame < wanted || (frame-wanted)%step) return;
    // Original shader identities remain comparable when ray tracing is toggled.
    // Only successfully submitted raster draws are observed, regardless of RT state.
    fprintf(out,"{\"depth_func\":%u,\"outputs\":%u,\"object\":%d,",
        (unsigned)state->ds.df,state->fs?gfx_shader_outputs(state->fs,NULL):0,
        ex->native_draw.valid && ex->native_draw.kind==RT_NATIVE_DRAW_OBJECT);
    fprintf(out,"\"vs\":\"%016llx\",\"fs\":\"%016llx\",",
        (unsigned long long)survey_shader_hash(state->vs),(unsigned long long)survey_shader_hash(state->fs));
    fprintf(out,"\"frame\":%llu,\"pass\":%u,\"program\":%llu,\"count\":%d,\"primitive\":%u,\"colors\":%u,\"depth_format\":%d,\"width\":%u,\"height\":%u,\"depth_test\":%u,\"depth_write\":%u,\"attributes\":[",
        (unsigned long long)frame, ex->pass_serial, (unsigned long long)ex->prog->serial, count,
        state->prim,ex->pass_ncolor,(int)ex->depth.format,ex->pass_w,ex->pass_h,state->ds.dt,state->ds.dw);
    GfxShaderIo io[32];
    uint32_t inputs = gfx_shader_inputs(state->vs,io);
    int sep=0;
    for (unsigned i=0;i<16;i++) if (inputs & (1u<<i)) {
        va_st a;
        memcpy(&a,&state->vattr[i],sizeof a);
        unsigned stream=a.stream & 15;
        fprintf(out,"%s{\"location\":%u,\"format\":%u,\"offset\":%u,\"stream\":%u,\"stride\":%u,\"divisor\":%u,\"address\":%llu,\"size\":%llu}",
            sep++?",":"",i,a.fmt,a.offset,stream,state->vstream[stream].stride,state->vstream[stream].divisor,
            (unsigned long long)ex->vbuf[stream].address,(unsigned long long)ex->vbuf[stream].size);
    }
    fprintf(out,"],\"uniforms\":[");
    sep=0;
    for (int stage=0;stage<2;stage++) {
        const GfxShader *shader=stage?state->fs:state->vs;
        if (!shader) continue;
        const GfxShaderRes *res;
        int n=gfx_shader_resources(shader,GFX_RES_UBO,&res);
        for (int i=0;i<n;i++) {
            int bank=res[i].slot;
            if (bank<3 || bank>=21) continue;
            const p_bind_buf *b=&ex->ubo[stage?1:0][bank-3]; // NVN stages: VS=0, FS=1 (translator FS=4).
            // Snapshot bytes are immutable at replay time; never race a guest writer.
            unsigned bytes=b->size<256?(unsigned)b->size:256;
            const uint8_t *data=bytes?vk_usnap_bytes(b->addr,bytes):NULL;
            fprintf(out,"%s{\"stage\":%d,\"bank\":%d,\"address\":%llu,\"size\":%llu,\"snapshot\":%s,\"words\":[",
                sep++?",":"",stage,bank,(unsigned long long)b->addr,(unsigned long long)b->size,data?"true":"false");
            if (data) for (unsigned j=0;j<bytes/4;j++) {
                uint32_t word; memcpy(&word,data+4*j,4);
                fprintf(out,"%s%u",j?",":"",word);
            }
            fprintf(out,"]}");
        }
    }
    fprintf(out,"]}\n");
}
