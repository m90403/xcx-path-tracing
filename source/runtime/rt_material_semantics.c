#include "rt_material_fog.h"
#include <string.h>
#if __has_include("rt_material_semantics_generated.h")
#include "rt_material_semantics_generated.h"
#else
static const size_t rt_native_fog_program_count=0;
static const RtMaterialFogProgram rt_native_fog_programs[1]={0};
static const RtMaterialFogRange rt_native_fog_ranges[1]={0};
static const size_t rt_native_unlit_program_count=0;
static const RtMaterialFogProgram rt_native_unlit_programs[1]={0};
static const RtMaterialAllowedResource rt_native_unlit_resources[1]={0};
#endif
const RtMaterialFogRange *rt_material_fog_ranges(const uint8_t identity[32],size_t *count) {
    if (count) *count=0;
    if (!identity || !count) return NULL;
    size_t begin=0,end=rt_native_fog_program_count;
    while (begin<end) {
        size_t mid=begin+(end-begin)/2;
        int cmp=memcmp(identity,rt_native_fog_programs[mid].identity,32);
        if (!cmp) { *count=rt_native_fog_programs[mid].count;return rt_native_fog_ranges+rt_native_fog_programs[mid].first; }
        if (cmp<0) end=mid;else begin=mid+1;
    }
    return NULL;
}
const RtMaterialAllowedResource *rt_material_unlit_resources(const uint8_t identity[32],size_t *count) {
    if (count) *count=0;
    if (!identity || !count) return NULL;
    size_t begin=0,end=rt_native_unlit_program_count;
    while (begin<end) {
        size_t mid=begin+(end-begin)/2;
        int cmp=memcmp(identity,rt_native_unlit_programs[mid].identity,32);
        if (!cmp) { *count=rt_native_unlit_programs[mid].count;return rt_native_unlit_resources+rt_native_unlit_programs[mid].first; }
        if (cmp<0) end=mid;else begin=mid+1;
    }
    return NULL;
}
