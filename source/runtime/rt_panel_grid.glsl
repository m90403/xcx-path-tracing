// One record per 24x24 patch. The low 121 bits list occupied cells
// in the 11x11 neighborhood, in row-major integration order.
struct Panel { vec4 centre; vec4 flux; uvec4 neighbors; };
