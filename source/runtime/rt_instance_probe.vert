#version 450
layout(location=0) in vec3 position;
layout(location=3) in vec4 row_x;
layout(location=4) in vec4 row_y;
layout(location=5) in vec4 row_z;
layout(location=6) in float opacity;
layout(location=0) out vec3 view_position;
layout(location=1) flat out uint instance_id;
layout(location=2) out float alpha;
void main() {
    vec4 p=vec4(position,1);
    view_position=vec3(dot(row_x,p),dot(row_y,p),dot(row_z,p));
    instance_id=uint(gl_InstanceIndex);alpha=opacity;
    gl_Position=vec4(view_position,1);
}
