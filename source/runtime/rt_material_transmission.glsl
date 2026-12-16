layout(buffer_reference,std430,buffer_reference_align=16) readonly buffer RtTransmissionGeometry { Geometry values[]; };
// Evaluate the native blend's response to incident background light. Additive
// emission does not occlude; alpha and multiplicative surfaces attenuate it.
// A negative result denotes missing/overflowed material data, not darkness.
vec3 rtLayerTransmissionRGB(uint64_t address,uint capacity,uint index,uint64_t geometry,uint geometryCount,float maximum) {
    if (address==0ul) return vec3(1);
    if ((capacity&0x80000000u)!=0u) {
        RtShadowTransmission shadow=RtShadowTransmission(address+uint64_t(index)*32ul);
        if (shadow.header.y!=0u || shadow.header.x>(capacity&0x7fffffffu)) return vec3(-1);
        return shadow.header.x==0u?vec3(1):shadow.value.rgb;
    }
    RtMaterialLayers layers=rtLayers(address,index,capacity);
    if (layers.header.y!=0u || layers.header.x>capacity) return vec3(-1);
    vec3 transmission=vec3(1);
    for (uint i=0u;i<layers.header.x;i++) {
        RtMaterialLayer layer=layers.values[i];
        if (uintBitsToFloat(layer.identity.x)>=maximum) continue;
        if (layer.identity.y>=geometryCount) return vec3(-1);
        Geometry material=RtTransmissionGeometry(geometry).values[layer.identity.y];
        vec4 black=rtBlend(material.blend,material.blend_constant,layer.colour,vec4(0,0,0,1),layer.secondary);
        vec4 white=rtBlend(material.blend,material.blend_constant,layer.colour,vec4(1),layer.secondary);
        vec3 value=white.rgb-black.rgb;
        if (any(isnan(value)) || any(isinf(value))) return vec3(-1);
        transmission*=clamp(value,0,1);
    }
    return transmission;
}
float rtLayerTransmission(uint64_t address,uint capacity,uint index,uint64_t geometry,uint geometryCount) {
    return dot(rtLayerTransmissionRGB(address,capacity,index,geometry,geometryCount,3.402823466e38),vec3(0.2126,0.7152,0.0722));
}
