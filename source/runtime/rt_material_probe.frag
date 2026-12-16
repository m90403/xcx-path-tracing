#version 450
// Original diagnostic shader: no extracted game code or data.
layout(location=0) in vec2 uv;
layout(location=1,component=2) flat in int material_id;
layout(location=0) out vec4 color;
layout(location=1) out ivec4 identity;
void main() {
    if (uv.x<0.5) discard;
    color=vec4(dFdx(uv.x*uv.x),dFdy(uv.y*uv.y),uv);
    identity=ivec4(material_id,-9,gl_FrontFacing?1:0,gl_HelperInvocation?1:0);
}
