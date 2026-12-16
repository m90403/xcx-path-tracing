#pragma once
#include <stddef.h>
#include <stdint.h>

// std430 ABI shared with rt_hybrid_scene.glsl. Geometry is object-local;
// TLAS transforms and receiver/light/emitter positions share a camera origin.
enum { RT_MATERIAL_VALID=1, RT_ALPHA_TEST=2, RT_TWO_SIDED=4 };
#define RT_NO_TEXTURE UINT32_MAX
typedef struct { float position[4],normal[4],tangent[4],uv[4],color[4]; } RtHybridVertex;
typedef struct { uint32_t vertex,index,triangles,material; } RtHybridMesh;
typedef struct {
    float diffuse[4],specular[4],emission[4];
    uint32_t textures[4],options[4];
    float uv_row0[4],uv_row1[4];
} RtHybridMaterial;
typedef struct { float position[4],radiance[4],direction[4],cone[4]; } RtHybridLight;
typedef struct {
    float a[4],b[4],c[4],uv_a[4],uv_b[4],uv_c[4],color_a[4],color_b[4],color_c[4];
    uint32_t identity[4];
} RtHybridEmitter;
typedef struct { float position[4],normal[4],view[4],diffuse[4],specular[4]; } RtHybridReceiver;
typedef struct { float reflection[4],diffuse_bounce[4],emissive[4],visibility[4],local_direct[4]; } RtHybridResult;
typedef struct {
    uint32_t samples[4]; float rays[4],environment[4];
    uint32_t occlusion[4]; // sun samples, AO samples, directional light index, reserved
    float coverage[4]; // AO radius, AO strength, sun angular-radius tangent, reserved
} RtHybridSettings;
typedef struct {
    float world[3][4],projection[4],material[4],fog[4];
    uint32_t tile[4];
} RtHybridNativeParameters;
_Static_assert(sizeof(RtHybridNativeParameters)==112,"native pixel shader ABI");
_Static_assert(sizeof(RtHybridVertex)==80,"vertex shader ABI");
_Static_assert(sizeof(RtHybridMesh)==16,"mesh shader ABI");
_Static_assert(sizeof(RtHybridMaterial)==112,"material shader ABI");
_Static_assert(offsetof(RtHybridMaterial,uv_row0)==80,"material shader offset");
_Static_assert(sizeof(RtHybridLight)==64,"light shader ABI");
_Static_assert(sizeof(RtHybridEmitter)==160,"emitter shader ABI");
_Static_assert(sizeof(RtHybridReceiver)==80,"receiver shader ABI");
_Static_assert(sizeof(RtHybridResult)==80,"result shader ABI");
_Static_assert(sizeof(RtHybridSettings)==80,"settings shader ABI");

// Validate immutable imported geometry/material data before submitting it. The
// flags describe supported native semantics, not a license to guess missing
// textures. Unknown materials remain explicitly invalid until adapted.
int rt_hybrid_material_valid(const RtHybridMaterial *m,uint32_t texture_count);
int rt_hybrid_geometry_valid(const RtHybridVertex *v,size_t nv,const uint32_t *indices,size_t ni,
                             const RtHybridMesh *meshes,size_t nm,size_t material_count);
