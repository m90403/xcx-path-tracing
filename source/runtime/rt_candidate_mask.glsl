// Dense slots retain original material IDs through a per-pass lookup table.
// Legacy buffers contain only mask rows. Sparse buffers prepend the original
// batch count, dense slot count and one slot (or UINT_MAX) per original batch.
layout(buffer_reference,std430,buffer_reference_align=4) buffer CandidateMask { uint words[]; };
uint rtCandidateBase(uint64_t address,uint flags) {
    return (flags&16u)!=0u ? 2u+CandidateMask(address).words[0] : 0u;
}
uint rtCandidateSlot(uint64_t address,uint flags,uint batch) {
    if ((flags&16u)==0u) return batch;
    CandidateMask mask=CandidateMask(address);
    if (batch>=mask.words[0]) return 0xffffffffu;
    return mask.words[2u+batch];
}
bool rtCandidateContains(uint64_t address,uint flags,uint words,uint ray,uint batch) {
    uint slot=rtCandidateSlot(address,flags,batch);
    if (slot/32u>=words) return false;
    return (CandidateMask(address).words[rtCandidateBase(address,flags)+ray*words+slot/32u]&(1u<<(slot%32u)))!=0u;
}
void rtCandidateMark(uint64_t address,uint flags,uint words,uint ray,uint batch) {
    uint slot=rtCandidateSlot(address,flags,batch);
    if (slot/32u<words)
        CandidateMask(address).words[rtCandidateBase(address,flags)+ray*words+slot/32u]|=1u<<(slot%32u);
}

// Cache the first query's actual cutout intersections. Eight entries bound
// temporary storage, not scene coverage: overflow repeats the original query.
const uint RT_CANDIDATE_CACHE_FLAG=64u;
const uint RT_CANDIDATE_CACHE_CAPACITY=8u;
struct RtCachedCandidate { uvec4 draw,identity;vec4 hit,a,b,c; };
layout(buffer_reference,std430,buffer_reference_align=16) buffer RtCandidateCache {
    uvec4 header;RtCachedCandidate entries[8];
};
RtCandidateCache rtCandidateCache(uint64_t address,uint flags,uint words,uint count,uint ray) {
    uint64_t offset=(uint64_t(rtCandidateBase(address,flags))*4ul+uint64_t(words)*uint64_t(count)*4ul+15ul)&~15ul;
    return RtCandidateCache(address+offset+uint64_t(ray)*784ul);
}
