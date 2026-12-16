#extension GL_EXT_buffer_reference2 : require
#extension GL_EXT_shader_explicit_arithmetic_types_int64 : require
#ifdef RT_VISIBILITY_OPAQUE
#extension GL_EXT_ray_query : require
#include "rt_ray_draw.glsl"
layout(binding=4) uniform accelerationStructureEXT scene;
#endif
#include "rt_sampling.glsl"
#include "rt_world_space.glsl"
#include "rt_material_geometry.glsl"
#include "rt_material_layers.glsl"
#include "rt_material_transmission.glsl"
layout(local_size_x=64) in;
struct Ray { vec4 origin,direction,dx_origin,dx_direction,dy_origin,dy_direction;uvec4 identity; };
struct Hit { vec4 barycentrics[4];uvec4 identity; };
struct Result { Hit hit;vec4 position,normal;uvec4 state; };
layout(buffer_reference,std430,buffer_reference_align=16) buffer Rays { Ray values[]; };
layout(buffer_reference,std430,buffer_reference_align=16) readonly buffer Hits { Result values[]; };
layout(buffer_reference,std430,buffer_reference_align=4) buffer Accumulation { float values[]; };
layout(buffer_reference,std430,buffer_reference_align=8) buffer PixelMap { uint enabled,count;uint indices[]; };
layout(buffer_reference,std430,buffer_reference_align=16) buffer VisibilityWork { uvec4 command[]; };
struct PairedState { vec4 dynamicTransmission;uvec4 metadata;vec4 accumulated; };
layout(buffer_reference,std430,buffer_reference_align=16) buffer PairedVisibility { PairedState values[]; };
layout(binding=0) uniform sampler2D packedDepth;
layout(binding=1) uniform sampler2D packedNormal;
#ifdef RT_VISIBILITY_AO
layout(binding=2,rg8) uniform image2D outputMask;
#else
layout(binding=2,rgba8) uniform image2D outputMask;
#endif
layout(binding=3,std430) readonly buffer Parameters {
    uint64_t rays,hits,accum;uint count,first;
    vec4 projection,depthDecode,sun,quality,worldRow0,worldRow1,worldRow2;
    uint width,height,sampleIndex,samples,effect,stage,fallback,pad;
    uint64_t layers,geometry;uint layer_capacity,geometry_count;uint64_t pixel_map,paired;
    uint64_t work;uint tile_capacity,channels;
    uint64_t instances,draws;uint instance_count,draw_count;
} p;
// Flag 0x100 batches a complete Full-sun disk in adjacent ray slots.
// Opaque scan ranks and tile capacities stay in pixels. Indirect work counts rays.
uint sunLanes() { return (p.channels&0x100u)!=0u?8u:1u; }
void accumulateVisibility(uint index,ivec2 pixel,uint channel,float sampleVisibility) {
    float previous=0;
    if (p.sampleIndex!=0) previous=p.paired!=0ul?PairedVisibility(p.paired).values[index].accumulated[channel]:Accumulation(p.accum).values[index];
    float visible=sampleVisibility<0 || previous<0?-1:previous+sampleVisibility;
    if (p.paired!=0ul) PairedVisibility(p.paired).values[index].accumulated[channel]=visible;
    else Accumulation(p.accum).values[index]=visible;
    if (p.sampleIndex+1!=p.samples || visible<0) return;
    visible/=float(p.samples);
#ifdef RT_VISIBILITY_AO
    visible=mix(1,visible,p.quality.z);
#else
    visible=visible*p.quality.z+p.quality.w;
#endif
    vec4 old=imageLoad(outputMask,pixel);
    old[channel]=p.fallback>=2u?mix(visible,old[channel],float(p.fallback-2u)*0.01):
            p.fallback!=0?min(old[channel],visible):visible;
    imageStore(outputMask,pixel,old);
}
vec3 position(vec2 at,vec2 size,float z) {
    vec2 ndc=(at+0.5-p.projection.zw)/size*2-1;ndc.y=-ndc.y;
    return rt_world_position(vec3(ndc*p.projection.xy*(-z),z),p.worldRow0,p.worldRow1,p.worldRow2);
}
#ifndef RT_VISIBILITY_AO
// Legacy Hybrid only. A surface that faces away from the sun gets no sunlight from the game's shading unless
// it is wrap lit (skin, hair), and there the wrap term stands for light passing through the body: the ray starts
// depthDecode.w metres out (0.3; XCX_RT_WRAP_SHADOW_START, 0 off), past the character's own head, so that a face
// turned from the sun keeps the light the original gives it. Anything farther away still shadows it.
// In Full replacement a small normal offset follows the reconstructed depth precision and
// pixel size. It applies equally to static and animated occluders, even
// where the neck and shirt use different material classes.
vec3 sunOrigin(ivec2 at,ivec2 size,float z,vec3 origin) {
    if (p.depthDecode.w>=0) return origin;
    vec2 xy=texelFetch(packedNormal,at,0).rg;
    vec3 n=normalize(rt_world_direction(normalize(vec3(xy,sqrt(abs(1-dot(xy,xy))))),p.worldRow0,p.worldRow1,p.worldRow2));
    vec3 l=normalize(p.sun.xyz);
    float pixel=-2*z*abs(p.projection.y)/float(size.y);
    float bias=clamp(pixel*0.55,0.0015,0.04);
    // Distant foliage and rock impostors shade with world up, but use
    // camera-facing geometry. Moving up can put the receiver BEHIND
    // its own card. Distinguish flat rows on these cards from the
    // sloping depth of ordinary ground. Compare the stored xy directly
    // since reconstructing z from a half near 1 loses precision.
    if (all(lessThan(abs(xy-p.worldRow1.xy),vec2(0.0005))) && p.worldRow1.y>0) {
        // Allow two units of packed depth error (1/2048 m per unit).
        // Across a row both kinds of card have constant depth. Between
        // rows test the actual displacement against the two possible
        // planes, rejecting level ground even at steep camera angles.
        const float eps=0.001;
        bool row=false,screen=false,upright=false;
        vec3 up=p.worldRow1.xyz;
        vec3 vertical=vec3(0,0,1)-up*up.z;
        vec2 ndc=(vec2(at)+0.5-p.projection.zw)/vec2(size)*2-1;
        ndc.y=-ndc.y;
        for (int i=-1;i<=1;i+=2) {
            int x=at.x+i,y=at.y+i;
            if (x>=0 && x<size.x)
                row=row || abs(dot(texelFetch(packedDepth,ivec2(x,at.y),0).rgb,p.depthDecode.xyz)-z)<eps;
            if (y<0 || y>=size.y) continue;
            float other=dot(texelFetch(packedDepth,ivec2(at.x,y),0).rgb,p.depthDecode.xyz);
            if (!(other< -0.01)) continue;
            vec3 stepView=vec3(ndc*p.projection.xy*(z-other),other-z);
            stepView.y+=2*float(i)*other*p.projection.y/float(size.y);
            if (abs(dot(up,stepView))<eps) continue;
            screen=screen || abs(stepView.z)<eps;
            upright=upright || abs(dot(vertical,stepView))<eps;
        }
        if (row && (screen || upright)) {
            vec3 plane=vec3(p.worldRow0.z,p.worldRow1.z,p.worldRow2.z);
            if (!screen) plane=normalize(vec3(plane.x,0,plane.z));
            return origin+plane*(dot(plane,l)<0?-bias:bias);
        }
    }
    return origin+bias*((any(isnan(n)) || dot(n,l)<=0)?l:n);
}
float sunRayStart(ivec2 at) {
    if (!(p.depthDecode.w>0.001)) return 0.001;
    vec2 xy=texelFetch(packedNormal,at,0).rg;
    vec3 surface=normalize(rt_world_direction(normalize(vec3(xy,sqrt(abs(1-dot(xy,xy))))),p.worldRow0,p.worldRow1,p.worldRow2));
    float away=clamp(-dot(surface,normalize(p.sun.xyz))*5,0,1);
    return isnan(away)?0.001:mix(0.001,p.depthDecode.w,away);
}
// Where a sun ray starts for the moving casters (characters, creatures; the mask's own channel). Their coarse
// meshes shade with smooth normals: near the day-night line of a cheek or a sleeve the flat triangles shadow each
// other in hard blocks that crawl as the body turns, and nose and brow cut black shapes into a face that the
// original's shadow map leaves evenly lit. The ray starts 0.1 m out on a surface turned to the sun, rising to
// depthDecode.w where it is turned away: a character keeps the shadows of its limbs and of other characters and
// loses those of its own surface detail.
float sunMovingStart(ivec2 at) {
    if (!(p.depthDecode.w>0.001)) return 0.001;
    vec2 xy=texelFetch(packedNormal,at,0).rg;
    vec3 surface=normalize(rt_world_direction(normalize(vec3(xy,sqrt(abs(1-dot(xy,xy))))),p.worldRow0,p.worldRow1,p.worldRow2));
    float away=clamp(1-dot(surface,normalize(p.sun.xyz))*2,0,1);
    return isnan(away)?0.001:mix(min(0.1,p.depthDecode.w),p.depthDecode.w,away);
}
#endif
#ifdef RT_VISIBILITY_OPAQUE
// Only hardware-opaque answers are final here. Any unresolved nonopaque
// intersection routes the whole pixel through the original native evaluator.
// An opaque blocker dominates cutout/transmission, irrespective of query order.
float opaqueVisibility(vec3 origin,vec3 direction,uint mask,float start) {
    rayQueryEXT query;
    rayQueryInitializeEXT(query,scene,gl_RayFlagsTerminateOnFirstHitEXT,mask,
        origin,start,direction,p.quality.x);
    bool exceptional=false;
    uint casterFilter=mask==32u?1u:mask==16u?2u:0u;
    while(rayQueryProceedEXT(query)) {
        if(rayQueryGetIntersectionTypeEXT(query,false)!=gl_RayQueryCandidateIntersectionTriangleEXT)continue;
        Instance instance;Draw draw;uint first;
        uint instanceId=rayQueryGetIntersectionInstanceIdEXT(query,false),triangle=rayQueryGetIntersectionPrimitiveIndexEXT(query,false);
        if(!rtRayDrawLookup(p.instances,p.draws,p.instance_count,p.draw_count,instanceId,triangle,instance,draw,first)) {
            // Unknown metadata keeps the original complete native fallback.
            exceptional=true;continue;
        }
        if(!rtRayDrawIncluded(draw,casterFilter))continue;
        if(rtRayDrawCutout(draw,first)) { if(p.depthDecode.w<0 || !rtRayDrawOwnCutout(draw,rayQueryGetIntersectionTEXT(query,false)))exceptional=true; }
        else rayQueryConfirmIntersectionEXT(query);
    }
    if(rayQueryGetIntersectionTypeEXT(query,true)==gl_RayQueryCommittedIntersectionTriangleEXT)return 0;
    return exceptional?-1:1;
}
void fusedVisibility(uint pixelIndex,ivec2 pixel) {
    ivec2 full=textureSize(packedDepth,0);
    ivec2 at=min(ivec2((vec2(pixel)+0.5)*vec2(full)/vec2(p.width,p.height)),full-1);
    float z=dot(texelFetch(packedDepth,at,0).rgb,p.depthDecode.xyz);
    if(!(z< -0.01) || isnan(z) || isinf(z))return;
#ifndef RT_VISIBILITY_AO
    if(z< -p.quality.x)return;
#endif
    vec3 origin=position(vec2(at),vec2(full),z),normal;
#ifdef RT_VISIBILITY_AO
    vec2 xy=texelFetch(packedNormal,at,0).rg;
    normal=normalize(rt_world_direction(normalize(vec3(xy,sqrt(abs(1-dot(xy,xy))))),p.worldRow0,p.worldRow1,p.worldRow2));
#else
    normal=normalize(p.sun.xyz);
#endif
    vec3 axis=abs(normal.z)<0.95?vec3(0,0,1):vec3(1,0,0);
    vec3 u=normalize(cross(axis,normal)),v=cross(normal,u);
    origin+=normal*p.quality.y;
#ifdef RT_VISIBILITY_AO
    float start=0.001,movingStart=0.001;
#else
    origin=sunOrigin(at,full,z,origin);
    float start=sunRayStart(at),movingStart=sunMovingStart(at);
#endif
    vec3 sum=vec3(0);bool exceptional=any(isnan(origin)) || any(isinf(origin)) || !(p.quality.x>0.001);
    // Full sun uses the same segment for moving and static casters. A clean
    // miss against their union proves both channels fully visible for THIS
    // direction. Keep every disk sample, even in apparently open space.
    bool probePair=false;
#ifndef RT_VISIBILITY_AO
    probePair=(p.channels&7u)==7u && p.depthDecode.w<0 && p.samples>=2u && movingStart==start;
#endif
    for(uint sampleIndex=0u;sampleIndex<p.samples && !exceptional;sampleIndex++) {
#ifdef RT_VISIBILITY_AO
        vec3 direction=rt_hemisphere(sampleIndex,p.samples,normal,u,v);
#else
        vec2 disk=p.samples>1?rt_disk(sampleIndex,p.samples)*p.sun.w:vec2(0);
        vec3 direction=normalize(normal+u*disk.x+v*disk.y);
#endif
        if(any(isnan(direction)) || any(isinf(direction)))return;
        vec3 visibility=vec3(1);
        if((p.channels&7u)==7u) {
            // Share this query site with the ordinary moving-caster search.
            // A negative union result means the entire segment had no
            // committed blocker and at least one unresolved caster. Its own
            // channel must fall back, so send the whole pixel straight to
            // the native evaluator. A committed blocker still needs the split.
            float first=opaqueVisibility(origin,direction,probePair?48u:32u,movingStart);
            if(probePair) {
                if(first==1.0) { sum+=visibility;continue; }
                if(first<0.0) { exceptional=true;break; }
                probePair=false;
                first=opaqueVisibility(origin,direction,32u,movingStart);
            }
            // Even a static blocker cannot resolve the moving channel.
            if(first<0.0) { exceptional=true;break; }
            visibility.y=first;
            visibility.z=opaqueVisibility(origin,direction,16u,start);
            visibility.x=visibility.y*visibility.z;
            exceptional=visibility.z<0;
        } else for(uint channel=0u;channel<3u;channel++) {
            if((p.channels&(1u<<channel))==0u)continue;
            visibility[channel]=opaqueVisibility(origin,direction,channel==1u?32u:channel==2u?16u:48u,channel==1u?movingStart:start);
            exceptional=exceptional || visibility[channel]<0;
        }
        sum+=visibility;
    }
    if(exceptional) {
        // Pack exceptions across the whole image, not separate sparse screen
        // regions. Original pixel IDs preserve depth/normal/sample evaluation.
        uint rank=atomicAdd(PixelMap(p.pixel_map).count,1u);
        uint tile=rank/p.tile_capacity,slot=rank%p.tile_capacity;
        VisibilityWork jobs=VisibilityWork(p.work);
        PixelMap(p.pixel_map).indices[rank]=pixelIndex;
        uint end=(slot+1u)*sunLanes();
        atomicMax(jobs.command[tile].w,end);
        atomicMax(jobs.command[tile].x,(end+63u)/64u);
        return;
    }
    vec4 old=imageLoad(outputMask,pixel);
    for(uint channel=0u;channel<3u;channel++) {
        if((p.channels&(1u<<channel))==0u)continue;
        float visible=sum[channel]/float(p.samples);
#ifdef RT_VISIBILITY_AO
        visible=mix(1,visible,p.quality.z);
#else
        visible=visible*p.quality.z+p.quality.w;
#endif
        old[channel]=p.fallback>=2u?mix(visible,old[channel],float(p.fallback-2u)*0.01):
            p.fallback!=0?min(old[channel],visible):visible;
    }
    imageStore(outputMask,pixel,old);
}
#endif
void main() {
    uint index=gl_GlobalInvocationID.x;if (index>=p.count) return;
    if(p.work!=0ul && p.stage!=3u && index>=VisibilityWork(p.work).command[0].w)return;
    uint lanes=p.stage==3u?1u:sunLanes();
    uint pixelIndex=p.first+index/lanes;
    if (p.pixel_map!=0ul && p.stage!=2u && p.stage!=3u) pixelIndex=PixelMap(p.pixel_map).indices[pixelIndex];
    ivec2 pixel=ivec2(pixelIndex%p.width,pixelIndex/p.width);
#ifdef RT_VISIBILITY_OPAQUE
    if(p.stage==3u) {
        // In the full scan, keep each workgroup on one 8x8 patch. Use
        // the original row-major ID for depth, sample and fallback work.
        if (((p.width|p.height)&7u)==0u && p.first==0u && p.count==p.width*p.height) {
            uint across=p.width>>3,block=pixelIndex>>6;
            uvec2 at=uvec2((block%across)*8u+(pixelIndex&7u),(block/across)*8u+((pixelIndex>>3)&7u));
            pixel=ivec2(at);pixelIndex=at.y*p.width+at.x;
        }
        fusedVisibility(pixelIndex,pixel);return;
    }
#endif
    if (p.stage==1) {
#ifndef RT_VISIBILITY_AO
        if (lanes>1u && p.pad==2u) {
            // Each invocation owns one pixel. Process paired transmissions
            // in the same order as eight sequential channel-1/channel-2 passes.
            uint first=index*lanes;
            if (first>=p.count || first>=VisibilityWork(p.work).command[0].w) return;
            uint id=PixelMap(p.pixel_map).indices[p.first+index];
            ivec2 dst=ivec2(id%p.width,id/p.width);
            vec3 sum=vec3(0);
            const vec3 luma=vec3(0.2126,0.7152,0.0722);
            for (uint i=0u;i<lanes;++i) {
                uint slot=first+i;
                if (Rays(p.rays).values[slot].identity.y==0u) return;
                bool blocked=Hits(p.hits).values[slot].state.x!=0u;
                vec3 stat=blocked?vec3(0):rtLayerTransmissionRGB(p.layers,p.layer_capacity,slot,p.geometry,p.geometry_count,3.402823466e38);
                PairedState moving=PairedVisibility(p.paired).values[slot];
                uint count=p.layers==0ul?0u:rtLayers(p.layers,slot,p.layer_capacity).header.x;
                bool partial=any(lessThan(stat,vec3(0))) || any(lessThan(moving.dynamicTransmission.rgb,vec3(0))) ||
                    count+moving.metadata.x>(p.layer_capacity&0x7fffffffu);
                float both=blocked || moving.dynamicTransmission.w!=0?0:partial?-1:dot(stat*moving.dynamicTransmission.rgb,luma);
                vec3 add=vec3(both,dot(moving.dynamicTransmission.rgb,luma),dot(stat,luma));
                sum=mix(sum+add,vec3(-1),lessThan(min(sum,add),vec3(0)));
            }
            vec4 old=imageLoad(outputMask,dst);
            for(uint c=0u;c<3u;++c) if (sum[c]>=0) {
                float visible=sum[c]/float(p.samples)*p.quality.z+p.quality.w;
                old[c]=p.fallback>=2u?mix(visible,old[c],float(p.fallback-2u)*0.01):
                    p.fallback!=0?min(old[c],visible):visible;
            }
            imageStore(outputMask,dst,old);
            return;
        }
#endif
        if (Rays(p.rays).values[index].identity.y==0) return;
        bool opaque=Hits(p.hits).values[index].state.x!=0;
        vec3 transmission=opaque?vec3(0):rtLayerTransmissionRGB(p.layers,p.layer_capacity,index,p.geometry,p.geometry_count,3.402823466e38);
        float sampleVisibility=dot(transmission,vec3(0.2126,0.7152,0.0722));
#ifdef RT_VISIBILITY_AO
        uint channel=0;
#else
        uint channel=p.pad;
        if (p.paired!=0ul) {
            PairedVisibility state=PairedVisibility(p.paired);
            uint count=p.layers==0ul?0u:rtLayers(p.layers,index,p.layer_capacity).header.x;
            if (channel==1u) {
                state.values[index].dynamicTransmission=vec4(transmission,opaque?1:0);
                state.values[index].metadata=uvec4(count,0,0,0);
                if (lanes>1u) return;
            } else if (channel==2u) {
                vec4 dynamic=state.values[index].dynamicTransmission;
                uint combinedCount=count+state.values[index].metadata.x;
                bool incomplete=any(lessThan(transmission,vec3(0))) || any(lessThan(dynamic.rgb,vec3(0))) || combinedCount>(p.layer_capacity&0x7fffffffu);
                // Combine RGB per sample before taking luminance or averaging.
                // An opaque blocker dominates incomplete forward-layer data,
                // exactly as the independent all-caster visibility query does.
                float combined=opaque || dynamic.w!=0?0:incomplete?-1:dot(transmission*dynamic.rgb,vec3(0.2126,0.7152,0.0722));
                accumulateVisibility(index,pixel,0u,combined);
            }
        }
#endif
        accumulateVisibility(index,pixel,channel,sampleVisibility);
        return;
    }
    Ray ray;ray.origin=ray.direction=ray.dx_origin=ray.dx_direction=ray.dy_origin=ray.dy_direction=vec4(0);
    ray.identity=uvec4(pixelIndex,0,0,0);
    if (p.stage!=2u) Rays(p.rays).values[index]=ray;
    ivec2 full=textureSize(packedDepth,0);
    ivec2 at=min(ivec2((vec2(pixel)+0.5)*vec2(full)/vec2(p.width,p.height)),full-1);
    float z=dot(texelFetch(packedDepth,at,0).rgb,p.depthDecode.xyz);
    if (!(z< -0.01) || isnan(z) || isinf(z)) return;
#ifndef RT_VISIBILITY_AO
    if (z< -p.quality.x) return;
#endif
    if (p.stage==2u) {
        PixelMap list=PixelMap(p.pixel_map);uint slot=atomicAdd(list.count,1u);
        list.indices[slot]=pixelIndex;return;
    }
    vec3 origin=position(vec2(at),vec2(full),z),normal,direction;
#ifdef RT_VISIBILITY_AO
    vec2 xy=texelFetch(packedNormal,at,0).rg;
    normal=normalize(rt_world_direction(normalize(vec3(xy,sqrt(abs(1-dot(xy,xy))))),p.worldRow0,p.worldRow1,p.worldRow2));
    vec3 axis=abs(normal.z)<0.95?vec3(0,0,1):vec3(1,0,0);
    vec3 u=normalize(cross(axis,normal)),v=cross(normal,u);
    direction=rt_hemisphere(p.sampleIndex,p.samples,normal,u,v);
#else
    normal=normalize(p.sun.xyz);
    vec3 axis=abs(normal.z)<0.95?vec3(0,0,1):vec3(1,0,0);
    vec3 u=normalize(cross(axis,normal)),v=cross(normal,u);
    vec2 disk=p.samples>1?rt_disk(p.sampleIndex+index%lanes,p.samples)*p.sun.w:vec2(0);
    direction=normalize(normal+u*disk.x+v*disk.y);
#endif
    if (any(isnan(direction)) || any(isinf(direction))) return;
#ifdef RT_VISIBILITY_AO
    ray.origin=vec4(origin+normal*p.quality.y,p.quality.x);ray.direction=vec4(direction,0.001);
#else
    vec3 offset=sunOrigin(at,full,z,origin)-origin;
    ray.origin=vec4(origin+offset+normal*p.quality.y,p.quality.x);ray.direction=vec4(direction,sunRayStart(at));
#endif
    // Same receiver plane for the derivative footprint; no unrelated adjacent
    // surface can change the selected occluder's material derivatives.
    vec2 step=vec2(full)/vec2(p.width,p.height);
    ray.dx_origin=vec4(position(vec2(at)+vec2(step.x,0),vec2(full),z)+normal*p.quality.y,p.quality.x);
    ray.dy_origin=vec4(position(vec2(at)+vec2(0,step.y),vec2(full),z)+normal*p.quality.y,p.quality.x);
    ray.dx_direction=ray.dy_direction=ray.direction;
#ifndef RT_VISIBILITY_AO
    ray.dx_origin.xyz+=offset;ray.dy_origin.xyz+=offset;
    // No artificial hair-card exclusion on a full-lighting visibility ray.
    if (p.depthDecode.w<0) ray.dy_origin.w=-1;
    ray.dy_direction.w=sunMovingStart(at); // rt_ray_queue.comp: the start against the moving casters
#endif
    ray.identity.y=1;Rays(p.rays).values[index]=ray;
}
