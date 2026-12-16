#version 450
layout(location=0) in vec4 weights;
layout(location=1) in uvec4 joints;
layout(set=0,binding=1,std140) uniform Palette { vec4 bones[8]; } palette;
layout(set=0,binding=2,std430) buffer Destination { vec4 value[]; } destination;
void main() {
    uint index=uint(gl_VertexIndex);
    destination.value[index]=palette.bones[joints.x]*weights.x+palette.bones[joints.y]*weights.y;
    gl_Position=vec4(0,0,0,1);
    gl_PointSize=1;
}
