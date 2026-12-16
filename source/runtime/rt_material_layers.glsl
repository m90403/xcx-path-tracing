// One private list per ray. Material dispatches append without depending on
// hardware intersection order; composition sorts by distance afterwards.
#include "rt_material_blend.glsl"
struct RtMaterialLayer { uvec4 identity;vec4 colour,secondary,normal_shadow,surface,local_light; };
layout(buffer_reference,std430,buffer_reference_align=16) buffer RtMaterialLayers {
    uvec4 header;RtMaterialLayer values[];
};
// Shadow rays need the product of native blend transmission, not stored colours.
// Keep the same layer count/overflow contract while removing quadratic storage.
layout(buffer_reference,std430,buffer_reference_align=16) buffer RtShadowTransmission {
    uvec4 header;vec4 value;
};
uint64_t rtLayerStride(uint capacity) { return (capacity&0x80000000u)!=0u?32ul:16ul+uint64_t(capacity)*96ul; }
RtMaterialLayers rtLayers(uint64_t address,uint ray,uint capacity) {
    return RtMaterialLayers(address+uint64_t(ray)*rtLayerStride(capacity));
}
bool rtLayerBefore(RtMaterialLayer a,RtMaterialLayer b) {
    float x=uintBitsToFloat(a.identity.x),y=uintBitsToFloat(b.identity.x);
    if (x!=y) return x>y; // back to front
    if (a.identity.y!=b.identity.y) return a.identity.y<b.identity.y;
    if (a.identity.z!=b.identity.z) return a.identity.z<b.identity.z;
    return a.identity.w<b.identity.w;
}
void rtLayerAppend(RtMaterialLayers layers,uint capacity,RtMaterialLayer value) {
    uint index=layers.header.x;
    if (index>=capacity) { layers.header.y=1u;return; }
    layers.values[index]=value;layers.header.x=index+1u;
}
void rtLayerSort(RtMaterialLayers layers) {
    // Insertion sort is linear for the common already ordered/single-layer ray.
    for (uint i=1u;i<layers.header.x;i++) {
        RtMaterialLayer value=layers.values[i];uint j=i;
        while (j>0u && rtLayerBefore(value,layers.values[j-1u])) {
            layers.values[j]=layers.values[j-1u];j--;
        }
        layers.values[j]=value;
    }
}
