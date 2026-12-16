#version 450
// A stale screen-light sentinel must be replaced even when no local lights
// reach the secondary surface. Export a deliberately non-geometric normal.
layout(location=30) in vec4 localLight;
layout(location=0) out vec4 colour;
layout(location=7) out vec4 surface;
void main() {
    float ready=localLight.w<0.0?0.125:1.0;
    colour=vec4(vec3(0.25,0.5,1.0)*ready+max(localLight.rgb,vec3(0.0)),0.5);
    surface=vec4(0.0,0.6,0.8,0.7);
}
