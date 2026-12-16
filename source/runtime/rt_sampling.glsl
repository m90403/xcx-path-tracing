// Deterministic equal-area samples. No frame/pixel hash: camera motion must not
// reseed the lighting. The caller supplies a basis fixed in world coordinates.
vec2 rt_disk(uint index, uint count) {
    float radius=sqrt((float(index)+0.5)/float(count));
    float angle=float(index)*2.399963229728653;
    return radius*vec2(cos(angle),sin(angle));
}
vec3 rt_hemisphere(uint index,uint count,vec3 normal,vec3 u,vec3 v) {
    vec2 disk=rt_disk(index,count);
    return normalize(u*disk.x+v*disk.y+normal*sqrt(max(0.0,1.0-dot(disk,disk))));
}
