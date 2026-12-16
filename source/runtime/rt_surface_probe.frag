#version 450
// Original analytic fixture, not a game shader: native G-buffer emission terms.
layout(location=1) out vec4 specular;
layout(location=2) out vec4 normal;
layout(location=3) out vec4 albedo;
layout(location=4) out vec4 depth;
void main() {
    if (gl_FragCoord.w<0) discard;
    specular=vec4(0);normal=vec4(0);albedo=vec4(0.25,0.5,1,0.25);depth=vec4(0,0,0,1);
}
