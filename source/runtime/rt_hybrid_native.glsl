#include "rt_hybrid_types.glsl"
#include "rt_world_space.glsl"
// Inputs are the original final-lighting pass's actual texture bindings. They
// must share its dimensions, projection, jitter and immutable uniform snapshot.
layout(binding=0) uniform sampler2D packedDepth;
layout(binding=1) uniform sampler2D packedNormal;
layout(binding=2) uniform sampler2D nativeAlbedo;
layout(binding=3) uniform sampler2D nativeSpecular;
layout(binding=4) uniform sampler2D nativeAmbient;
layout(binding=5) uniform sampler2D nativeEnvironment;
layout(binding=6) uniform sampler2D nativeShadow;
layout(binding=7) uniform sampler2D nativeAO;
layout(binding=8) uniform sampler2D nativeLighting;
layout(binding=9) writeonly uniform image2D outputLighting;
layout(std430,binding=10) buffer Receivers { RtReceiver receivers[]; };
layout(std430,binding=11) buffer Results { RtLighting results[]; };
layout(std430,binding=12) readonly buffer Coverage {
    uvec4 test; // flags, native compare operation, value mask, reference
    ivec4 bounds;
    vec4 ambient;
    // Merged lighting classes (test.x bit 32, their number in bits 8 to 11): x stencil reference, y the class's
    // flags (bits 4, 8, 16). The pass then covers every listed class and each pixel takes its own class's flags
    // and ambient terms (rtSelectClass).
    uvec4 classes[8];
    vec4 classAmbient[8];
    vec4 lighting; // native replacement, bounce gain, extra ambient, emission
    vec4 surface;  // reflection gain, roughness, metal response, reflection length
    vec4 effects;  // light spill, grade, filter, contact samples
    vec4 sun;      // world sun and disc tangent, zero at night
    vec4 compare,sources,key,direction;
    vec4 fogRows[5];
    uvec4 diagnostic;
    uint stencil[];
} coverage;
uint rtClassFlags=0xffffffffu;vec4 rtClassAmbient=vec4(0);
bool ptTuned() { return (coverage.test.x&4096u)!=0u; }
bool ptFull() { return ptTuned() && coverage.compare.x>0; }
int ptView() { return ptTuned()?int(coverage.compare.y):0; }
uint rtFlags() { return rtClassFlags==0xffffffffu?coverage.test.x:rtClassFlags; }
vec4 rtAmbient() { return rtClassFlags==0xffffffffu?coverage.ambient:rtClassAmbient; }
layout(binding=13) uniform sampler2D nativeFlags;
// The local light pass that publishes the flag texture may be absent in
// daylight. Its descriptor then aliases packedNormal. In Full the deferred
// lighting class already identifies the native wrap program per pixel.
bool rtWrapped(ivec2 pixel) {
    if (ptFull()) return (rtFlags()&8u)!=0u;
    return (floatBitsToUint(texelFetch(nativeFlags,pixel,0).x)&24u)==16u;
}
// Optional compact list of the exact pixels accepted by this lighting draw.
// Zero keeps linear indexing; one uses the push-constant tile start. Values
// >=2 supply first+2 so one immutable command sequence can process every tile.
layout(std430,binding=14) buffer PixelMap { uint enabled,count;uint values[]; } pixelMap;
layout(push_constant) uniform Parameters {
    vec4 worldRow0,worldRow1,worldRow2;
    vec4 projection; // inverse projection XY, current raster jitter in pixels
    vec4 material; // native gamma, specular lift, minimum gloss, AO shadow modulation
    vec4 fog; // start distance, reciprocal range, exponent, strength
    uvec4 tile; // first linear pixel, count, full width, full height
#ifdef RT_NATIVE_RAYS
    uint64_t rays;uint sampleIndex;uint effect;
#endif
} p;
int rtPixelClass(ivec2 pixel,uint width) {
    uint linear=uint(pixel.y)*width+uint(pixel.x),word=linear/4u;
    if (word>=coverage.stencil.length()) return -1;
    uint value=(coverage.stencil[word]>>(8u*(linear&3u)))&255u&coverage.test.z,n=(coverage.test.x>>8)&15u;
    for (uint i=0u;i<n && i<8u;i++) if ((coverage.classes[i].x&coverage.test.z)==value) return int(i);
    return -1;
}
void rtSelectClass(ivec2 pixel,uint width) {
    rtClassFlags=coverage.test.x;rtClassAmbient=coverage.ambient;
    if ((coverage.test.x&32u)==0u) return;
    int c=rtPixelClass(pixel,width);
    if (c>=0) { rtClassFlags=(coverage.test.x&~28u)|(coverage.classes[c].y&28u);rtClassAmbient=coverage.classAmbient[c]; }
}
bool rtNativePixel(uint index,out ivec2 pixel) {
    if (index>=p.tile.y || index>=receivers.length() || p.tile.z==0) return false;
    uint first=pixelMap.enabled>=2u?pixelMap.enabled-2u:p.tile.x;
    if(index>0xffffffffu-first)return false;
    uint linear=first+index;
    if (pixelMap.enabled!=0u) {
        // Half-rate path tracing keeps a second list behind the first, of the
        // pixels that are not traced this frame: entries [full,full+n) with n
        // in the word after both lists (rt_hybrid_compact.comp).
        uint full=p.tile.z*p.tile.w,limit=pixelMap.count;
        if (linear>=full) {
            if (2u*full>=pixelMap.values.length()) return false;
            limit=full+pixelMap.values[2u*full];
        }
        if (linear>=limit || linear>=pixelMap.values.length()) return false;
        linear=pixelMap.values[linear];
    }
    pixel=ivec2(linear%p.tile.z,linear/p.tile.z);
    if (uint(pixel.y)>=p.tile.w) return false;
    rtSelectClass(pixel,p.tile.z);return true;
}
bool rtNativeCovered(ivec2 pixel) {
    if ((coverage.test.x&2u)!=0u && (any(lessThan(pixel,coverage.bounds.xy)) ||
        any(greaterThanEqual(pixel,coverage.bounds.zw)))) return false;
    if ((coverage.test.x&1u)==0u) return true;
    if ((coverage.test.x&32u)!=0u) return rtPixelClass(pixel,p.tile.z)>=0;
    uint linear=uint(pixel.y)*p.tile.z+uint(pixel.x),word=linear/4u;
    if (word>=coverage.stencil.length()) return false;
    uint value=(coverage.stencil[word]>>(8u*(linear&3u)))&255u;
    uint a=coverage.test.w&coverage.test.z,b=value&coverage.test.z;
    switch (coverage.test.y) {
    case 1u:return false;
    case 2u:return a<b;
    case 3u:return a==b;
    case 4u:return a<=b;
    case 5u:return a>b;
    case 6u:return a!=b;
    case 7u:return a>=b;
    case 8u:return true;
    }
    return false;
}
float rtNativeDiffuseWeight(float emission,vec2 uv) {
    vec3 shadowChannels=textureLod(nativeShadow,uv,0).rgb;
    float shadow=(rtFlags()&8u)!=0u?clamp(shadowChannels.g+0.5,0,1)*shadowChannels.b:shadowChannels.r;
    vec2 ao=textureLod(nativeAO,uv,0).rg;
    float weight=(1-emission)*((rtFlags()&8u)!=0u?1:(ao.r+shadow*p.material.w*(1-ao.r)));
    if ((rtFlags()&4u)!=0u) {
        float transition=clamp((shadow-0.5)*2,0,1);
        weight*=max(min(1-ao.g*rtAmbient().x*(1+transition*(rtAmbient().y-1)),1),rtAmbient().z);
    }
    return weight;
}
float rtNativeDistance(vec4 packed) { return dot(packed.rgb,vec3(0.12451171875,31.875,8160)); }
vec3 rtNativeNormal(ivec2 pixel) {
    vec2 xy=texelFetch(packedNormal,pixel,0).rg;
    return normalize(vec3(xy,sqrt(abs(1-dot(xy,xy)))));
}
vec3 rtNativePosition(ivec2 pixel,float distance) {
    vec2 ndc=(vec2(pixel)+0.5-p.projection.zw)/vec2(p.tile.zw)*2-1;ndc.y=-ndc.y;
    return vec3(ndc*p.projection.xy*distance,-distance);
}
vec3 rtNativeLinear(vec3 value) { return pow(abs(value),vec3(p.material.x)); }
vec3 rtNativeSpecular(vec4 value) {
    vec3 specular=rtNativeLinear(value.rgb);
    if ((rtFlags()&8u)!=0u) return specular;
    return specular+clamp(dot(specular,vec3(10)),0,1)*p.material.y;
}
