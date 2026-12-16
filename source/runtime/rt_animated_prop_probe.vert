#version 450
layout(location=0) in vec3 position;
layout(location=3) in vec4 row_x;
layout(location=4) in vec4 row_y;
layout(location=5) in vec4 row_z;
layout(set=0,binding=0,std140) uniform Pose { vec4 header; vec4 rows[6]; } pose;
layout(location=0) out vec3 view_position;
layout(location=1) flat out uint instance_id;
void main() {
    uint first=uint(pose.header.x)*3*uint(gl_InstanceIndex);
    vec4 p=vec4(position,1);
    p=vec4(dot(pose.rows[first],p),dot(pose.rows[first+1],p),dot(pose.rows[first+2],p),1);
    view_position=vec3(dot(row_x,p),dot(row_y,p),dot(row_z,p));
    instance_id=uint(gl_InstanceIndex);
    gl_Position=vec4(view_position,1);
}
