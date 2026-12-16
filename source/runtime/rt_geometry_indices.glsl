// Optional uint32 triangle-list indexing shared by ray differentials, material
// interpolation and area emitters. Zero indices preserves expanded captures.
layout(buffer_reference,std430,buffer_reference_align=4) readonly buffer RtIndexWords { uint values[]; };
bool rt_triangle_indices(uint64_t indices,uint index_count,uint vertices,uint first,out uvec3 triangle) {
    uint count=indices!=0ul?index_count:vertices;
    if (count<3 || first>count-3 || (indices&3ul)!=0ul) return false;
    triangle=uvec3(first,first+1,first+2);
    if (indices!=0ul) {
        RtIndexWords data=RtIndexWords(indices);
        triangle=uvec3(data.values[first],data.values[first+1],data.values[first+2]);
    }
    return all(lessThan(triangle,uvec3(vertices)));
}
