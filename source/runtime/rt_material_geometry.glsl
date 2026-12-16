struct Geometry {
    uint64_t clip;uint64_t varyings;
    uint stride;uint vertices;uint provoking;uint flags;
    uvec4 offsets[32];uvec4 modes[32];
    vec4 viewport_scale;vec4 viewport_bias;
    uint64_t indices;uint index_count,reserved;
    uint64_t vertex_source;uvec2 blend;vec4 blend_constant;
};
