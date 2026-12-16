// Row-major inverse view shared with the TLAS instance transform. Keeping the
// translation out of direction/normal transforms is essential during flight.
vec3 rt_world_position(vec3 view,vec4 row0,vec4 row1,vec4 row2) {
    vec4 point=vec4(view,1.0);
    return vec3(dot(row0,point),dot(row1,point),dot(row2,point));
}
vec3 rt_world_direction(vec3 view,vec4 row0,vec4 row1,vec4 row2) {
    return vec3(dot(row0.xyz,view),dot(row1.xyz,view),dot(row2.xyz,view));
}
