#pragma once
// Integral storage (percent or hundredths of a degree for fractional sliders).
// key, min, max, Performance, Balanced, Quality. Also used by cfg.c and the menu.
// Preserve the v1 field order for named presets made before replacement lighting.
#define PT_FIELDS_V1(X) \
    X(ENABLE,0,1,1,1,1) \
    X(GI,0,100,100,100,100) \
    X(INDIRECT,0,400,120,135,145) \
    X(AMBIENT,0,200,0,0,0) \
    X(EMIT,0,800,350,350,350) \
    X(SPILL,0,800,350,350,350) \
    X(GRADE,0,150,100,100,100) \
    X(DEPTH,1,2,1,2,2) \
    X(REFLECT,0,500,0,0,0) \
    X(ROUGH,25,200,100,90,80) \
    X(METAL,0,300,100,125,145) \
    X(RANGE,0,3000,0,0,0) \
    X(CUTOUT,0,1,0,1,1) \
    X(SUN,0,3,0,1,2) \
    X(SOFT,0,300,25,35,45) \
    X(DIST,10,10000,10000,10000,10000) \
    X(CONTACT,0,3,0,1,2) \
    X(SAMPLES,0,3,0,0,1) \
    X(RATE,0,4,0,1,2) \
    X(FAR_START,1,500,25,80,80) \
    X(HISTORY,0,3,2,2,1) \
    X(FILTER,0,2,2,2,2) \
    X(RR,0,1,0,1,1) \
    X(PROBE,0,1,0,0,0)

#define PT_FIELDS_V2(X) \
    X(MODE,0,1,1,1,1) \
    X(VIEW,0,6,0,0,0) \
    X(AO,0,100,0,0,0) \
    X(CUBE,0,100,0,0,0) \
    X(KEY,0,200,100,100,100) \
    X(LOCAL,0,200,100,100,100) \
    X(NATIVE,0,100,0,0,0) \
    X(SHADOW,0,100,0,0,0) \
    X(SKY,0,2,0,0,0)

#define PT_FIELDS_V3(X) X(WATER,0,2,2,2,2)
#define PT_FIELDS_V4(X) X(ROLLOFF,0,1,1,1,1)
#define PT_FIELDS(X) PT_FIELDS_V1(X) PT_FIELDS_V2(X) PT_FIELDS_V3(X) PT_FIELDS_V4(X)

typedef struct {
#define PT_MEMBER(key,lo,hi,p,b,q) int key;
    PT_FIELDS(PT_MEMBER)
#undef PT_MEMBER
} PtOptions;
#ifdef __cplusplus
static_assert(sizeof(PtOptions)==35*sizeof(int));
#else
_Static_assert(sizeof(PtOptions)==35*sizeof(int),"path settings ABI");
#endif
typedef struct {
    PtOptions v;
    int ui,night; // global presentation setting, independent of saved lighting presets
    float nightWeight;
    unsigned generation;
    float sun[4];
} PtFrame;
// Written/read only on the replay thread, frozen between frame boundaries.
extern PtFrame pt;
float pt_scene_clock(void);
// 30 ticks per game minute. Fade inside the night window only.
static inline float pt_night_weight(float ticks) {
    if (!(ticks>=0 && ticks<43200)) return 0;
    float minutes=ticks/30.0f;
    float edge=minutes<300 ? 300-minutes : minutes-1140;
    if (edge<=0) return 0;
    if (edge>=20) return 1;
    float t=edge/20;
    return t*t*(3-2*t);
}
void pt_frame_begin(void);
void pt_dlss_status(unsigned mode);
unsigned pt_status(void);
void pt_traced(void);
void pt_rate(int half);
void pt_edit(int editing);
