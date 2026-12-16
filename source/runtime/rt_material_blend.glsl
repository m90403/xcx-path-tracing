// Native NVN blend enums, also used by vk_pipeline.c. HDR colour is not
// clamped. The caller supplies values in the attachment's blending space.
vec4 rtBlendFactor(uint f,vec4 source,vec4 destination,vec4 source1,vec4 constantColour) {
    switch (f) {
    case 1u:return vec4(0);case 2u:return vec4(1);
    case 3u:return source;case 4u:return vec4(1)-source;
    case 5u:return vec4(source.a);case 6u:return vec4(1-source.a);
    case 7u:return vec4(destination.a);case 8u:return vec4(1-destination.a);
    case 9u:return destination;case 10u:return vec4(1)-destination;
    case 11u:return vec4(vec3(min(source.a,1-destination.a)),1);
    case 16u:return source1;case 17u:return vec4(1)-source1;
    case 18u:return vec4(source1.a);case 19u:return vec4(1-source1.a);
    case 97u:return constantColour;case 98u:return vec4(1)-constantColour;
    case 99u:return vec4(constantColour.a);case 100u:return vec4(1-constantColour.a);
    }return vec4(0);
}
float rtBlendEquation(uint equation,float source,float destination,float a,float b) {
    if (equation==4u) return min(source,destination);
    if (equation==5u) return max(source,destination);
    if (equation==2u) return source*a-destination*b;
    if (equation==3u) return destination*b-source*a;
    return source*a+destination*b;
}
vec4 rtBlend(uvec2 blend,vec4 constantColour,vec4 source,vec4 destination,vec4 source1) {
    vec4 value=source;
    if ((blend.y&64u)!=0u) {
        vec4 a=rtBlendFactor(blend.x&127u,source,destination,source1,constantColour);
        vec4 b=rtBlendFactor((blend.x>>7)&127u,source,destination,source1,constantColour);
        a.a=rtBlendFactor((blend.x>>14)&127u,source,destination,source1,constantColour).a;
        b.a=rtBlendFactor((blend.x>>21)&127u,source,destination,source1,constantColour).a;
        for (uint i=0u;i<4u;i++) value[i]=rtBlendEquation(
            (blend.y>>(i==3u?3u:0u))&7u,source[i],destination[i],a[i],b[i]);
    }
    for (uint i=0u;i<4u;i++) if ((blend.y&(256u<<i))==0u) value[i]=destination[i];
    return value;
}
