#version 450
// The original camera mask deliberately differs from ray-hit visibility.
layout(location=31) in vec4 visibility;
layout(location=0) out vec4 colour;
void main() {
    float shadow=visibility.w<0.0?0.125:visibility.x;
    colour=vec4(vec3(0.25,0.5,1.0)*shadow,0.5);
}
