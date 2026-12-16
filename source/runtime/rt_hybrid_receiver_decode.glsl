#include "rt_hybrid_native.glsl"
#include "rt_replacement.glsl"
#ifdef RT_WRITE_GUIDES
// Write all three Ray Reconstruction guides while decoding the receiver.
// The diffuse guide uses outputLighting (binding 9). The guide pipeline uses
// the two panel bindings for specular and world-space normal with roughness.
layout(binding=15,rgba16f) writeonly uniform image2D guideSpecular;
layout(binding=16,rgba16f) writeonly uniform image2D guideNormalRoughness;
#endif
layout(local_size_x=64) in;
void main() {
    uint index=gl_GlobalInvocationID.x;ivec2 pixel;
    if (!rtNativePixel(index,pixel)) return;
    RtReceiver receiver=RtReceiver(vec4(0),vec4(0),vec4(0),vec4(0),vec4(0));
    if (!rtNativeCovered(pixel)) { receivers[index]=receiver;return; }
    vec4 depth=texelFetch(packedDepth,pixel,0);float distance=rtNativeDistance(depth);
    if (distance>0.01 && !isnan(distance) && !isinf(distance)) {
        vec3 viewPosition=rtNativePosition(pixel,distance),normal=rtNativeNormal(pixel);
        receiver.position=vec4(rt_world_position(viewPosition,p.worldRow0,p.worldRow1,p.worldRow2),1);
        bool halfVector=(rtFlags()&16u)!=0u;
        receiver.normal=vec4(normalize(rt_world_direction(normal,p.worldRow0,p.worldRow1,p.worldRow2)),halfVector?1:0);
        receiver.view=vec4(normalize(rt_world_direction(-viewPosition,p.worldRow0,p.worldRow1,p.worldRow2)),
            uintBitsToFloat(uint(pixel.y)*p.tile.z+uint(pixel.x)));
        vec4 albedo=texelFetch(nativeAlbedo,pixel,0),specular=texelFetch(nativeSpecular,pixel,0);
        // The original albedo alpha is an emission weight, not transparency.
        vec3 linearAlbedo=rtNativeLinear(albedo.rgb);
        receiver.diffuse=vec4(linearAlbedo*(1-albedo.a),1);
        float gloss=clamp(max(depth.a,p.material.z),0,1);
        // A wrap-lit surface (skin, hair: flag bits 24 == 16, as rt_native_direct.comp reads them) keeps its wrap
        // factor in the specular alpha, where every other surface keeps the strength of its environment
        // reflection. Read as that strength it made faces mirror the low sun: red, blooming heads at sunset.
        bool wrapped=rtWrapped(pixel);
        float environment=(rtFlags()&8u)!=0u?1-albedo.a:wrapped?0:specular.a;
        receiver.specular=vec4(rtNativeSpecular(specular)*environment,halfVector?exp2(gloss*12):gloss*100);
        if (ptFull()) {
            // The environment multiplier and the native specular lift belong
            // to the old lighting equation. Use the unlifted material for F0.
            vec3 f0=clamp(rtNativeLinear(specular.rgb),0,1);
            float metal=wrapped?0:smoothstep(0.045,0.4,max(f0.r,max(f0.g,f0.b)));
            f0=ptReflectance(f0,receiver.specular.w,halfVector);
            f0=clamp(f0*mix(1.0,coverage.surface.z,metal),0,1);
            receiver.specular.rgb=f0;
            receiver.diffuse.rgb*=1-f0;
            // The two reflection controls also cover the view-dependent
            // direct glints on metal. Keep the authored diffuse response,
            // including its energy split, and the independent water pass.
            if (coverage.surface.x==0 && coverage.compare.w==0)
                receiver.specular.rgb*=1-metal;
            float rough=coverage.surface.y;
            receiver.specular.w=clamp((receiver.specular.w+2)/(rough*rough)-2,0,8192);
        } else if (ptTuned() && !wrapped) {
            // The game uses a specular workflow. Bright specular reflectance
            // identifies metal-like materials, there is no metalness texture.
            float metal=smoothstep(0.045,0.40,max(receiver.specular.r,max(receiver.specular.g,receiver.specular.b)));
            receiver.specular.rgb*=mix(1.0,coverage.surface.z,metal);
            float rough=coverage.surface.y;
            receiver.specular.w=clamp((receiver.specular.w+2)/(rough*rough)-2,0,8192);
        }
#ifdef RT_WRITE_GUIDES
        // A surface that emits (the albedo alpha is its emission weight, rt_hybrid_receivers.comp) shows its albedo
        // as light. With the receiver's diffuse colour alone, which leaves that share out, Ray Reconstruction read a
        // lit panel as light without a texture and its brightness wavered from frame to frame (a Skell's light
        // panels: 2 % a frame, spread by the bloom; steady without Ray Reconstruction).
        imageStore(outputLighting,pixel,vec4(clamp(max(receiver.diffuse.rgb,linearAlbedo*albedo.a),vec3(0),vec3(1)),1));
        imageStore(guideSpecular,pixel,vec4(clamp(receiver.specular.rgb,vec3(0),vec3(1)),1));
        // The game's highlight exponent n as a GGX roughness: alpha^2=2/(n+2).
        float n=max(receiver.specular.w,1.0);
        imageStore(guideNormalRoughness,pixel,vec4(receiver.normal.xyz,clamp(pow(2.0/(n+2.0),0.25),0.02,1.0)));
#endif
    }
    receivers[index]=receiver;
}
