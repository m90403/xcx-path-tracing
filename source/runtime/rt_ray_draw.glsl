#ifndef RT_RAY_DRAW_GLSL
#define RT_RAY_DRAW_GLSL
// One classification contract for ordinary traversal and fused visibility.
// These records retain native draw order and the exact replacement/channel bits.
struct Instance { uint64_t positions;uint vertices,first_draw,draws,stride;uvec2 pad;uint64_t indices;uint index_count,flags;vec4 model[3]; };
struct Draw { uint first_vertex,vertices,material,batch;uvec4 flags; };
layout(buffer_reference,std430,buffer_reference_align=8) readonly buffer Instances { Instance values[]; };
layout(buffer_reference,std430,buffer_reference_align=16) readonly buffer Draws { Draw values[]; };
bool rtRayDrawLookup(uint64_t instanceAddress,uint64_t drawAddress,uint instanceCount,uint drawCount,
    uint instanceId,uint triangle,out Instance instance,out Draw draw,out uint first) {
    if(instanceAddress==0ul || drawAddress==0ul || instanceId>=instanceCount || triangle>0xffffffffu/3u)return false;
    instance=Instances(instanceAddress).values[instanceId];first=triangle*3u;
    if(instance.first_draw>drawCount || instance.draws>drawCount-instance.first_draw)return false;
    uint low=instance.first_draw,high=low+instance.draws;Draws draws=Draws(drawAddress);
    while(low<high){uint middle=low+(high-low)/2u;if(draws.values[middle].first_vertex<=first)low=middle+1u;else high=middle;}
    if(low==instance.first_draw)return false;
    draw=draws.values[low-1u];return true;
}
bool rtRayDrawCutout(Draw draw,uint first) {
    return draw.vertices>=3u && first-draw.first_vertex<=draw.vertices-3u && (draw.flags.x&1u)!=0u;
}
// A shadow ray passes the cut-out cards of a moving object (flag 4: characters, creatures) that lie within 0.3 m
// of its start. Those are a character's own hair, lashes and feathers: each card threw the hard shadow of its
// alpha outline on the face a few centimetres behind it, black bands and blocks that the original's shadow map
// is far too coarse to hold. Farther away (the ground, another character) the same cards shadow as before.
bool rtRayDrawOwnCutout(Draw draw,float distance) { return (draw.flags.x&5u)==5u && distance<0.3; }
bool rtRayDrawIncluded(Draw draw,uint casterFilter) {
    return (draw.flags.x&8u)==0u && (casterFilter==0u || ((draw.flags.x&4u)!=0u)==(casterFilter==1u));
}
#endif
