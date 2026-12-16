#version 450
// Extension to the original water fragment programs. The build tool maps
// originalWater to its completed HDR output before alpha blending.
layout(location=0) out vec4 colour;
layout(location=11) in vec4 originalWater;
layout(location=9) in vec4 clip;
layout(location=4) in vec4 flow;
layout(binding=1) uniform sampler2D waves;
layout(binding=2) uniform sampler2D opaqueDepth;
layout(binding=4) uniform sampler2D opaqueLight;
layout(binding=9,std140) uniform Camera { vec4 cam[4096]; };
layout(binding=10,std140) uniform Water { vec4 water[4096]; };

// Harbor depth contains the water plane itself. Reject hits within one
// projected texel of it, including where the ray starts near a screen edge.
#ifdef WATER_PLANE_DEPTH
#define WATER_CLEARANCE(z,scale) (0.002+(z)/(abs(scale)*textureSize(opaqueDepth,0).y))
#else
#define WATER_CLEARANCE(z,scale) (-0.01)
#endif

float sceneDepth(vec2 uv) {
    vec3 d=texelFetch(opaqueDepth,ivec2(uv*textureSize(opaqueDepth,0)),0).rgb;
    return dot(d,vec3(0.12451171875,31.875,8160));
}
void main() {
    vec4 base=originalWater;
    colour=base;
    if (!(clip.w>0.05 && clip.z>0.05)) return;
    vec2 uv=clip.xy/clip.w*vec2(0.5,-0.5)+0.5;
    vec2 projection=vec2(cam[3].x,-cam[4].y)*0.5;
    vec3 eye=vec3((uv-0.5)/projection,-1);
    vec3 up=normalize(water[0].xyz);
    float facing=-dot(normalize(eye),up);
    if (!(facing>0.002)) return;
    // Use the surface's wind-driven coordinates. Low-pass the normal before
    // tracing so distant silhouettes stay legible at grazing angles.
    vec2 ripple=(textureLod(waves,flow.xy,2).rg+textureLod(waves,flow.zw,2).rg-1.0);
    float waveScale=0.035;
#ifdef STRONG_NEAR
    // Reduce displacement of compact reflected details at steep angles.
    waveScale*=1.0-0.62*smoothstep(0.12,0.52,facing);
#endif
    vec3 n=normalize(up+vec3(ripple.x,0,ripple.y)*waveScale);
    vec3 ray=reflect(normalize(eye),n);
    // t = travel / new view depth. UV and reciprocal depth are both
    // linear in t, even for a reflection travelling toward the camera.
    vec2 slope=projection*(ray.xy+ray.z*eye.xy);
    vec2 edge=(step(vec2(0),slope)-uv)/(slope+vec2(1e-8));
    float end=min(edge.x,edge.y);
    if (ray.z<0) end=min(end,-0.9999/ray.z);
    if (!(end>0) || dot(slope,slope)<1e-10) return;
    float prev=0;
    bool behind=false;
    // Start near the contact point and increase the stride with distance.
    for (int i=1;i<=56;i++) {
        float u=float(i)/56.0;
        float t=end*(0.22*u+0.78*u*u)*0.9999;
        vec2 q=uv+slope*t;
        if (any(lessThanEqual(q,vec2(0))) || any(greaterThanEqual(q,vec2(1)))) break;
        float z=clip.z/(1+ray.z*t);
        float hit=sceneDepth(q);
        bool nowBehind=hit>0.01 && hit<z;
        // Only refine front-to-back crossings, not every step through a
        // rejected foreground silhouette.
        if (nowBehind && !behind) {
            float lo=prev,hi=t;
            for (int b=0;b<6;b++) {
                float mid=(lo+hi)*0.5;
                float d=sceneDepth(uv+slope*mid);
                if (d>0.01 && d<clip.z/(1+ray.z*mid)) hi=mid;
                else lo=mid;
            }
            q=uv+slope*hi;
            hit=sceneDepth(q);
            z=clip.z/(1+ray.z*hi);
            // Reject foreground silhouettes and geometry under the surface.
            float error=z-hit;
            float thickness=max(0.07,z*0.027);
            vec3 p=vec3((q-0.5)/projection,-1)*hit;
            if (error>=0 && error<thickness && dot(p-eye*clip.z,up)>WATER_CLEARANCE(hit,projection.y)) {
                vec3 reflected=textureLod(opaqueLight,q,0).rgb;
                vec2 border=min(q,1-q);
                float confidence=smoothstep(0,0.018,min(border.x,border.y))*(1-smoothstep(thickness*0.5,thickness,error));
                float fresnel=0.0204+0.9796*pow(1-clamp(facing,0,1),5);
                // Preserve the original direct sun, foam and refraction on misses.
#ifdef STRONG_NEAR
                // Art-directed alternative to the dielectric response. At
                // steep angles favour the resolved return over transmission.
                // At grazing angles keep the same limit. Do not add light.
                fresnel=mix(fresnel,1.0,0.28);
#endif
                colour.rgb=mix(base.rgb,reflected,fresnel*confidence);
                break;
            }
        }
        behind=nowBehind;
        prev=t;
    }
}
