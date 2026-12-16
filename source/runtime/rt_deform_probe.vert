#version 450
layout(set=0,binding=1,std140) uniform Skeleton { mat4 bones[2];vec4 displacement; } skeleton;
layout(location=0) in vec3 position;
layout(location=2) in vec2 weights;
layout(location=4) in uvec2 joints;
layout(location=0) out vec3 world;
layout(location=1,component=2) flat out int identity;
void main() {
    vec4 skinned=(skeleton.bones[joints.x]*vec4(position,1))*weights.x+
        (skeleton.bones[joints.y]*vec4(position,1))*weights.y;
    world=skinned.xyz+skeleton.displacement.xyz*float(gl_InstanceIndex);
    identity=gl_VertexIndex-100*gl_InstanceIndex;
    gl_Position=vec4(world*2,1);
}
