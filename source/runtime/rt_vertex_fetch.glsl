struct Attribute { uint64_t address;uint64_t bytes;uint stride;uint offset;uint format;uint instance; };
layout(buffer_reference,std430,buffer_reference_align=8) readonly buffer Fetch {
    uint64_t indices;uint64_t index_bytes;
    uint count;uint vertices;uint first;uint base_vertex;uint first_instance;uint index_size;uint draw;uint mask;
    Attribute attributes[32];
    uint topology;uint source_vertices;uint restart;uint restart_index;
    uint64_t segments;uint64_t segment_bytes;
};
layout(buffer_reference,std430,buffer_reference_align=4) readonly buffer Words { uint data[]; };
struct Input { uvec4 attributes[32];uvec4 indices;uvec4 draw; };
layout(buffer_reference,std430,buffer_reference_align=16) writeonly buffer Inputs { Input data[]; };
uint bytesAt(uint64_t address,uint64_t offset,uint bytes) {
    // Each accessed byte was bounds-checked by the caller. Word reads may touch
    // only padding within the owned allocation, never another native buffer.
    uint result=0;
    for (uint i=0;i<bytes;i++) {
        uint64_t at=offset+i;
        result|=((Words(address+(at&~3ul)).data[0]>>uint((at&3ul)*8))&255u)<<(i*8);
    }
    return result;
}
uint convert(uint bits,uint width,uint kind) {
    int signedValue=width==32?int(bits):int(bits<<(32-width))>>int(32-width);
    if (kind==4) return bits;
    if (kind==5) return uint(signedValue);
    if (kind==6) return width==32?bits:floatBitsToUint(unpackHalf2x16(bits).x);
    if (kind==2) return floatBitsToUint(float(bits));
    if (kind==3) return floatBitsToUint(float(signedValue));
    if (kind==0) return floatBitsToUint(float(bits)/float((1u<<width)-1));
    return floatBitsToUint(max(-1.0,float(signedValue)/float((1u<<(width-1))-1)));
}
uint unsignedFloat(uint bits,uint mantissa) {
    // These packed floats have a five-bit exponent and the half-float bias.
    // Moving their mantissa into a half preserves zeros, subnormals and NaNs.
    return floatBitsToUint(unpackHalf2x16(bits<<(10-mantissa)).x);
}
Input rt_fetch_vertex(Fetch f,uint id) {
    Input result;
    for (uint i=0;i<32;i++) result.attributes[i]=uvec4(0);
    result.indices=uvec4(0);result.draw=uvec4(0,0,0,1);
    if (id>=f.count || f.vertices==0) return result;
    bool valid=true;
    uint vertex=id%f.vertices,instance=id/f.vertices+f.first_instance;
    if (f.topology!=0) {
        uint triangle=vertex/3,corner=vertex%3,start=0;
        uint end=triangle+2;
        if (f.restart!=0) {
            uint64_t at=uint64_t(end)*4;
            if (f.segments==0ul || at>f.segment_bytes || 4ul>f.segment_bytes-at) valid=false;
            else start=Words(f.segments).data[end];
        }
        if (end>=f.source_vertices || start>triangle) valid=false;
        uint parity=(triangle-start)&1u;
        if (f.topology==4) {
            if ((triangle-start)%3!=0) valid=false;
            vertex=triangle+corner;
        } else if (f.topology==5) vertex=triangle+(corner==0?0:corner==1?1+parity:2-parity);
        // Rotate the fan so its Vulkan FIRST provoking vertex comes first.
        else if (f.topology==6) vertex=corner==2?start:triangle+1+corner;
        else valid=false;
    }
    uint64_t first=uint64_t(vertex)+f.first;
    uint index=uint(first);
    if (first>0xfffffffful || instance<f.first_instance) valid=false;
    if (f.index_size!=0) {
        uint64_t offset=first*f.index_size;
        if ((f.index_size!=1 && f.index_size!=2 && f.index_size!=4) || f.indices==0ul ||
            offset>f.index_bytes || f.index_size>f.index_bytes-offset) valid=false;
        else index=bytesAt(f.indices,offset,f.index_size);
    }
    int64_t adjusted=int64_t(uint64_t(index))+int64_t(int(f.base_vertex));
    if (adjusted<0l || adjusted>0xffffffffl) valid=false;
    index=uint(adjusted);
    result.indices=uvec4(index,instance,f.index_size!=0?f.base_vertex:0,f.first_instance);
    result.draw=uvec4(f.draw,0,0,0);
    for (uint location=0;location<32;location++) {
        Attribute a=f.attributes[location];uint kind=(a.format>>9)&7u;
        uvec4 value=uvec4(0,0,0,(kind==4 || kind==5)?1u:floatBitsToUint(1.0));
        if ((a.format&0x8000u)!=0) value.w=0;
        if ((f.mask&(1u<<location))!=0 && (a.format&63u)!=0) {
            uint width=a.format&63u,n=(a.format>>6)&7u;
            uint size=(a.format&0x3000u)!=0?4u:n*(width/8);
            uint attribute_index=a.instance==2?instance-f.first_instance:a.instance!=0?instance:index;
            uint64_t offset=uint64_t(attribute_index)*a.stride+a.offset;
            bool ok=valid && a.address!=0ul && offset<=a.bytes && size<=a.bytes-offset;
            if (!ok) valid=false;
            else if ((a.format&(1u<<13))!=0) {
                uint word=bytesAt(a.address,offset,4);
                value.xyz=uvec3(unsignedFloat(word&2047u,6),unsignedFloat((word>>11)&2047u,6),unsignedFloat(word>>22,5));
            } else if ((a.format&(1u<<12))!=0) {
                uint word=bytesAt(a.address,offset,4);
                for (uint k=0;k<4;k++) value[k]=convert((word>>(k*10))&(k==3?3u:1023u),k==3?2u:10u,kind);
            } else {
                for (uint k=0;k<n;k++) value[k]=convert(bytesAt(a.address,offset+k*(width/8),width/8),width,kind);
                if ((a.format&(1u<<14))!=0) value.xyz=value.zyx;
            }
        }
        result.attributes[location]=value;
    }
    // Rejected input must never execute a native shader with arbitrary bone or
    // texture indices. The vertex wrapper clears its output and skips evaluation.
    result.draw.w=valid?0u:1u;
    return result;
}
