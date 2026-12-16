#version 450
layout(location=0) in vec3 position;
layout(location=3) in vec4 row_x;
layout(location=4) in vec4 row_y;
layout(location=5) in vec4 row_z;
layout(set=0,binding=0,std140) uniform Parameters { vec4 value; } parameters;
layout(location=0) out vec3 view_position;
void main() {
    vec4 p=vec4(position+parameters.value.xyz,1);
    view_position=vec3(dot(row_x,p),dot(row_y,p),dot(row_z,p));
    gl_Position=vec4(view_position,1);
}
