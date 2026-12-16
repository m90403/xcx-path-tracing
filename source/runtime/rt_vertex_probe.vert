#version 450
layout(location=0) out vec2 uv;
layout(location=1,component=2) flat out int material_id;
void main() {
    float value=float(gl_VertexIndex+gl_InstanceIndex*3);
    gl_Position=vec4(value,value+1,value+2,1);
    uv=vec2(value*0.25,value*-0.5);
    material_id=-100-gl_VertexIndex-gl_InstanceIndex*3;
}
