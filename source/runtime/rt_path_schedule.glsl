// Consistent across ray generation, emissive sampling and history. The
// exclusive upper bound is 3 with emitters or 2 without them. A first kind
// of 1 excludes reflections, even when using a single rotating path.
uint rtPathKind(uint linear,uint sampleIndex,uint endKind,uint halfWidth,uint firstKind) {
    uint frame=(sampleIndex-1u)*0x0e8b2f51u;
    if (halfWidth!=0u) frame=(frame+(((linear%halfWidth)+(linear/halfWidth))&1u))>>1;
    return firstKind+(hash(linear^0x51ed270bu)+frame)%max(1u,endKind-firstKind);
}
