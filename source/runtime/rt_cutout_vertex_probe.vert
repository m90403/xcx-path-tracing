#version 450
// Original analytic shader for candidate-local vertex/material traversal.
layout(location=0) in vec4 position;
layout(location=1) in vec2 input_uv;
layout(location=2) in int input_material;
layout(set=0,binding=1,std140) uniform Mapping { vec4 scale_bias; } mapping;
layout(location=0) out vec2 uv;
layout(location=1,component=2) flat out int material_id;
void main() {
    gl_Position=position;
    uv=input_uv*mapping.scale_bias.xy+mapping.scale_bias.zw;
    material_id=input_material;
}
