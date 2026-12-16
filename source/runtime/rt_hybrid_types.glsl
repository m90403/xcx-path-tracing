// std430 data layout shared by transport and raster integration.
const float RT_PI=3.14159265358979323846;
const uint RT_NO_TEXTURE=0xffffffffu;
const uint RT_MATERIAL_VALID=1u, RT_ALPHA_TEST=2u, RT_TWO_SIDED=4u;
struct RtVertex { vec4 position; vec4 normal; vec4 tangent; vec4 uv; vec4 color; };
struct RtMesh { uint vertex; uint index; uint triangles; uint material; };
struct RtMaterial {
    vec4 diffuse;      // linear reflectance; w is opacity factor
    vec4 specular;     // linear specular tint; w is native gloss exponent
    vec4 emission;     // linear emitted radiance; w is native alpha cutoff
    uvec4 textures;    // diffuse, specular, emission, normal (explicit bindings)
    uvec4 options;     // flags, separate alpha texture, reserved, reserved
    vec4 uvRow0;       // native texture transform; no guessed UV scale
    vec4 uvRow1;
};
struct RtLight { vec4 position; vec4 radiance; vec4 direction; vec4 cone; };
struct RtEmitter {
    vec4 a; vec4 b; vec4 c; // camera-relative world positions
    vec4 uvA; vec4 uvB; vec4 uvC;
    vec4 colorA; vec4 colorB; vec4 colorC;
    uvec4 identity; // material, reserved
};
struct RtReceiver { vec4 position; vec4 normal; vec4 view; vec4 diffuse; vec4 specular; };
struct RtLighting { vec4 reflection; vec4 diffuseBounce; vec4 emissive; vec4 visibility; vec4 localDirect; };
