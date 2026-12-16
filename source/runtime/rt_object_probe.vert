#version 450
layout(set=0,binding=0,std140) uniform Object { vec4 rows[15]; } object;
layout(set=0,binding=1,std140) uniform Skeleton { vec4 rows[6]; } skeleton;
layout(location=0) in vec3 position;
layout(location=0) out vec3 skinned;
void main() {
    vec4 p=vec4(position,1);
    vec3 a=vec3(dot(skeleton.rows[0],p),dot(skeleton.rows[1],p),dot(skeleton.rows[2],p));
    vec3 b=vec3(dot(skeleton.rows[3],p),dot(skeleton.rows[4],p),dot(skeleton.rows[5],p));
    skinned=mix(a,b,0.75);
    p=vec4(skinned,1);
    gl_Position=vec4(dot(object.rows[0],p),dot(object.rows[1],p),dot(object.rows[2],p),dot(object.rows[3],p));
}
