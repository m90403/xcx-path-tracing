#version 450
layout(set=0,binding=1) uniform sampler2D material_texture;
layout(set=0,binding=2,std140) uniform Material { vec4 factor; } material;
layout(set=0,binding=3,rgba8) readonly uniform image2D material_image;
layout(location=0) out vec4 result;
layout(location=1) out vec4 storage_result;
void main() {
    result=texture(material_texture,vec2(0.25,0.5))*material.factor;
    storage_result=imageLoad(material_image,ivec2(0))*material.factor;
}
