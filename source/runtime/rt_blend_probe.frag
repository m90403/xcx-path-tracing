#version 460
#extension GL_GOOGLE_include_directive : require
#include "rt_material_blend.glsl"
layout(location=0) in vec4 source;
layout(location=1) in vec4 destination;
layout(location=2) in vec4 source1;
layout(location=3) in vec4 constantColour;
layout(location=4) flat in uvec2 blend;
layout(location=0) out vec4 colour;
void main() { colour=rtBlend(blend,constantColour,source,destination,source1); }
