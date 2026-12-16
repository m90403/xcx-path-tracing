// Shared secondary-ray scene contract. Material slots are semantic bindings
// supplied by the native-material adapter, never inferred from texture names.
// Ray-query candidate rules: Khronos GLSL_EXT_ray_query, revision 17.
#include "rt_hybrid_types.glsl"
layout(set=0,binding=0) uniform accelerationStructureEXT rtScene;
layout(std430,set=0,binding=1) readonly buffer RtVertices { RtVertex rtVertices[]; };
layout(std430,set=0,binding=2) readonly buffer RtIndices { uint rtIndices[]; };
layout(std430,set=0,binding=3) readonly buffer RtMeshes { RtMesh rtMeshes[]; };
layout(std430,set=0,binding=4) readonly buffer RtMaterials { RtMaterial rtMaterials[]; };
layout(std430,set=0,binding=5) readonly buffer RtLights { RtLight rtLights[]; };
layout(std430,set=0,binding=6) readonly buffer RtEmitters { RtEmitter rtEmitters[]; };
layout(set=1,binding=0) uniform sampler2D rtTextures[];

bool rtFinite(vec3 v) { return !any(isnan(v)) && !any(isinf(v)); }
vec4 rtTexture(uint id,vec2 uv,float lod,vec4 absent) {
    return id==RT_NO_TEXTURE ? absent : textureLod(rtTextures[nonuniformEXT(id)],uv,lod);
}
struct RtSurface {
    vec3 position; vec3 geometricNormal; vec3 normal;
    vec3 diffuse; vec3 specular; vec3 emission;
    float gloss; float opacity; float cutoff; uint flags;
};
bool rtSurfaceAt(rayQueryEXT ray,bool committed,float lod,out RtSurface s) {
    uint meshID=(committed ? rayQueryGetIntersectionInstanceCustomIndexEXT(ray,true) : rayQueryGetIntersectionInstanceCustomIndexEXT(ray,false));
    if (meshID>=rtMeshes.length()) return false;
    RtMesh m=rtMeshes[meshID];
    uint triangle=(committed ? rayQueryGetIntersectionPrimitiveIndexEXT(ray,true) : rayQueryGetIntersectionPrimitiveIndexEXT(ray,false));
    if (triangle>=m.triangles || m.material>=rtMaterials.length()) return false;
    uint at=m.index+triangle*3u;
    if (at<m.index || at>rtIndices.length() || rtIndices.length()-at<3) return false;
    uvec3 vi=uvec3(rtIndices[at],rtIndices[at+1],rtIndices[at+2])+m.vertex;
    if (any(lessThan(vi,uvec3(m.vertex))) || any(greaterThanEqual(vi,uvec3(rtVertices.length())))) return false;
    RtVertex a=rtVertices[vi.x],b=rtVertices[vi.y],c=rtVertices[vi.z];
    vec2 bary=(committed ? rayQueryGetIntersectionBarycentricsEXT(ray,true) : rayQueryGetIntersectionBarycentricsEXT(ray,false));
    vec3 w=vec3(1.0-bary.x-bary.y,bary);
    mat4x3 model=(committed ? rayQueryGetIntersectionObjectToWorldEXT(ray,true) : rayQueryGetIntersectionObjectToWorldEXT(ray,false));
    mat4x3 inverseModel=(committed ? rayQueryGetIntersectionWorldToObjectEXT(ray,true) : rayQueryGetIntersectionWorldToObjectEXT(ray,false));
    mat3 normalMatrix=transpose(mat3(inverseModel));
    vec3 pa=model*a.position,pb=model*b.position,pc=model*c.position;
    s.position=pa*w.x+pb*w.y+pc*w.z;
    s.geometricNormal=normalize(cross(pb-pa,pc-pa));
    s.normal=normalize(normalMatrix*(a.normal.xyz*w.x+b.normal.xyz*w.y+c.normal.xyz*w.z));
    if (!rtFinite(s.position) || !rtFinite(s.geometricNormal) || !rtFinite(s.normal)) return false;
    RtMaterial material=rtMaterials[m.material];
    s.flags=material.options.x;
    vec2 raw=a.uv.xy*w.x+b.uv.xy*w.y+c.uv.xy*w.z;
    vec2 uv=vec2(dot(material.uvRow0.xyz,vec3(raw,1)),dot(material.uvRow1.xyz,vec3(raw,1)));
    vec4 color=a.color*w.x+b.color*w.y+c.color*w.z;
    vec4 base=rtTexture(material.textures.x,uv,lod,vec4(1));
    s.diffuse=material.diffuse.rgb*base.rgb*color.rgb;
    s.opacity=material.diffuse.a*base.a*color.a;
    if (material.options.y!=RT_NO_TEXTURE)
        s.opacity=material.diffuse.a*rtTexture(material.options.y,uv,lod,vec4(1)).a*color.a;
    s.specular=material.specular.rgb*rtTexture(material.textures.y,uv,lod,vec4(1)).rgb;
    s.emission=material.emission.rgb*rtTexture(material.textures.z,uv,lod,vec4(1)).rgb;
    s.gloss=max(material.specular.w,0);s.cutoff=material.emission.w;
    if (material.textures.w!=RT_NO_TEXTURE) {
        vec4 tangent=a.tangent*w.x+b.tangent*w.y+c.tangent*w.z;
        vec3 t=normalize(mat3(model)*tangent.xyz);
        t=normalize(t-s.normal*dot(t,s.normal));
        vec3 bitangent=cross(s.normal,t)*(tangent.w<0?-1:1);
        vec3 map=rtTexture(material.textures.w,uv,lod,vec4(0.5,0.5,1,1)).xyz*2-1;
        s.normal=normalize(t*map.x+bitangent*map.y+s.normal*map.z);
    }
    if ((s.flags&RT_TWO_SIDED)!=0 && dot(s.geometricNormal,rayQueryGetWorldRayDirectionEXT(ray))>0) {
        s.geometricNormal=-s.geometricNormal;s.normal=-s.normal;
    }
    return rtFinite(s.normal) && rtFinite(s.diffuse) && rtFinite(s.specular) && rtFinite(s.emission);
}
vec2 rtUV(RtMaterial m,vec2 uv) {
    return vec2(dot(m.uvRow0.xyz,vec3(uv,1)),dot(m.uvRow1.xyz,vec3(uv,1)));
}
vec3 rtEmitterRadiance(RtMaterial m,vec2 rawUV,vec4 color,float lod) {
    vec2 uv=rtUV(m,rawUV);
    uint alpha=m.options.y==RT_NO_TEXTURE ? m.textures.x : m.options.y;
    float opacity=m.diffuse.a*rtTexture(alpha,uv,lod,vec4(1)).a*color.a;
    if ((m.options.x&RT_ALPHA_TEST)!=0 && opacity<m.emission.w) return vec3(0);
    return m.emission.rgb*rtTexture(m.textures.z,uv,lod,vec4(1)).rgb;
}
bool rtAccept(rayQueryEXT ray,float lod,inout bool complete) {
    RtSurface s;
    if (!rtSurfaceAt(ray,false,lod,s) || (s.flags&RT_MATERIAL_VALID)==0) { complete=false;return true; }
    return (s.flags&RT_ALPHA_TEST)==0 || s.opacity>=s.cutoff;
}
bool rtClosest(vec3 origin,vec3 direction,float maximum,float lod,out RtSurface s,out bool complete) {
    complete=true;if (!(maximum>0.001)) return false;rayQueryEXT ray;
    rayQueryInitializeEXT(ray,rtScene,gl_RayFlagsNoOpaqueEXT,255,origin,0.001,direction,maximum);
    while (rayQueryProceedEXT(ray))
        if (rayQueryGetIntersectionTypeEXT(ray,false)==gl_RayQueryCandidateIntersectionTriangleEXT && rtAccept(ray,lod,complete))
            rayQueryConfirmIntersectionEXT(ray);
    if (rayQueryGetIntersectionTypeEXT(ray,true)!=gl_RayQueryCommittedIntersectionTriangleEXT) return false;
    if (!rtSurfaceAt(ray,true,lod,s) || (s.flags&RT_MATERIAL_VALID)==0) complete=false;
    return true;
}
float rtVisible(vec3 origin,vec3 direction,float maximum,float lod,inout bool complete) {
    RtSurface s;bool known;
    bool hit=rtClosest(origin,direction,maximum,lod,s,known);complete=complete && known;
    return hit?0:1;
}
vec3 rtOffset(RtSurface s,vec3 direction,float bias) {
    return s.position+s.geometricNormal*(dot(s.geometricNormal,direction)<0?-bias:bias);
}
vec3 rtBRDF(RtSurface s,vec3 outgoing,vec3 incoming) {
    vec3 reflected=reflect(-incoming,s.normal);
    float lobe=pow(max(dot(reflected,outgoing),0),s.gloss)*(s.gloss+2)/(2*RT_PI);
    return s.diffuse/RT_PI+s.specular*lobe;
}
vec3 rtAreaDirect(RtSurface s,vec3 outgoing,uint samples,float bias,float lod,inout bool complete) {
    vec3 sum=vec3(0);if (samples==0) return sum;
    for (uint e=0;e<rtEmitters.length();e++) {
        RtEmitter emitter=rtEmitters[e];uint id=emitter.identity.x;
        if (id>=rtMaterials.length()) { complete=false;continue; }
        RtMaterial material=rtMaterials[id];
        if ((material.options.x&RT_MATERIAL_VALID)==0) { complete=false;continue; }
        vec3 crossEdges=cross(emitter.b.xyz-emitter.a.xyz,emitter.c.xyz-emitter.a.xyz);
        float area=0.5*length(crossEdges);if (!(area>0)) continue;
        vec3 normal=normalize(crossEdges);
        for (uint i=0;i<samples;i++) {
            float a=sqrt((float(i)+0.5)/float(samples));
            float b=fract((float(i)+0.5)*0.618033988749895);
            vec3 weights=vec3(1-a,a*(1-b),a*b);
            vec3 point=emitter.a.xyz*weights.x+emitter.b.xyz*weights.y+emitter.c.xyz*weights.z;
            vec3 delta=point-s.position;float distance=length(delta);if (!(distance>bias)) continue;
            vec3 direction=delta/distance;
            float facing=dot(normal,-direction);
            if ((material.options.x&RT_TWO_SIDED)!=0) facing=abs(facing);
            float geometry=max(dot(s.normal,direction),0)*max(facing,0)*area/(distance*distance);
            if (geometry==0) continue;
            vec2 uv=emitter.uvA.xy*weights.x+emitter.uvB.xy*weights.y+emitter.uvC.xy*weights.z;
            vec4 color=emitter.colorA*weights.x+emitter.colorB*weights.y+emitter.colorC*weights.z;
            vec3 radiance=rtEmitterRadiance(material,uv,color,lod);
            vec3 origin=rtOffset(s,direction,bias),offsetDelta=point-origin;
            float remaining=length(offsetDelta);
            float visible=rtVisible(origin,offsetDelta/remaining,max(0.001,remaining-bias),lod,complete);
            sum+=rtBRDF(s,outgoing,direction)*radiance*(geometry*visible/float(samples));
        }
    }
    return sum;
}
vec3 rtDirect(RtSurface s,vec3 outgoing,float bias,float maximum,float lod,uint emitterSamples,inout bool complete) {
    vec3 result=s.emission+rtAreaDirect(s,outgoing,emitterSamples,bias,lod,complete);
    for (uint i=0;i<rtLights.length();i++) {
        RtLight l=rtLights[i];bool directional=l.position.w==0;
        vec3 delta=directional ? -l.direction.xyz : l.position.xyz-s.position;
        float distance=length(delta);if (!(distance>0)) continue;
        vec3 direction=delta/distance;
        float cosine=max(dot(s.normal,direction),0);if (cosine==0) continue;
        float attenuation=directional ? 1 : 1/max(distance*distance,l.radiance.w*l.radiance.w);
        if (l.position.w==2) attenuation*=smoothstep(l.cone.y,l.cone.x,dot(-direction,l.direction.xyz));
        float end=directional ? maximum : max(0.001,distance-bias);
        float visible=rtVisible(rtOffset(s,direction,bias),direction,end,lod,complete);
        result+=rtBRDF(s,outgoing,direction)*l.radiance.rgb*(cosine*attenuation*visible);
    }
    return result;
}
