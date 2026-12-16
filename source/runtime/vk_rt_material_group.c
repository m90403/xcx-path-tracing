#include "vk_rt_material.h"
#include <stdlib.h>

static uint64_t hash_word(uint64_t h,uint64_t v) {
    // A transient bucket key only. Mix whole handles and offsets, including
    // their high bits, then compare the full descriptors before grouping.
    h=(h^v)*0x9e3779b97f4a7c15ull;
    return h^(h>>32);
}
static int resource(const VkWriteDescriptorSet *w,uint32_t i,uint64_t values[3]) {
    values[0]=values[1]=values[2]=0;
    switch (w->descriptorType) {
    case VK_DESCRIPTOR_TYPE_SAMPLER: case VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:
    case VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE: case VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:
    case VK_DESCRIPTOR_TYPE_INPUT_ATTACHMENT:
        if (!w->pImageInfo) return 0;
        if (w->descriptorType<=VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER) values[0]=(uint64_t)(uintptr_t)w->pImageInfo[i].sampler;
        if (w->descriptorType!=VK_DESCRIPTOR_TYPE_SAMPLER) {
            values[1]=(uint64_t)(uintptr_t)w->pImageInfo[i].imageView;values[2]=w->pImageInfo[i].imageLayout;
        }
        return 1;
    case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER: case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER:
    case VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER_DYNAMIC: case VK_DESCRIPTOR_TYPE_STORAGE_BUFFER_DYNAMIC:
        if (!w->pBufferInfo) return 0;
        values[0]=(uint64_t)(uintptr_t)w->pBufferInfo[i].buffer;values[1]=w->pBufferInfo[i].offset;values[2]=w->pBufferInfo[i].range;return 1;
    case VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER: case VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER:
        if (!w->pTexelBufferView) return 0;values[0]=(uint64_t)(uintptr_t)w->pTexelBufferView[i];return 1;
    default:return 0;
    }
}
static int hash(const VkRtMaterialSnapshot *s,uint64_t *out) {
    uint64_t h=hash_word(0xcbf29ce484222325ull,(uint64_t)(uintptr_t)s->pipeline);
    if (s->count && !s->writes) return 0;
    h=hash_word(h,s->count);
    for (uint32_t i=0;i<s->count;i++) {
        const VkRtMaterialWrite *a=s->writes+i;const VkWriteDescriptorSet *w=&a->write;
        if (w->pNext || !w->descriptorCount) return 0;
        h=hash_word(h,a->set);h=hash_word(h,w->dstBinding);h=hash_word(h,w->dstArrayElement);
        h=hash_word(h,w->descriptorType);h=hash_word(h,w->descriptorCount);
        for (uint32_t j=0;j<w->descriptorCount;j++) {
            uint64_t v[3];if (!resource(w,j,v)) return 0;
            for (unsigned k=0;k<3;k++) h=hash_word(h,v[k]);
        }
    }
    *out=h;return 1;
}
static int equal(const VkRtMaterialSnapshot *a,const VkRtMaterialSnapshot *b) {
    if (a->pipeline!=b->pipeline || a->count!=b->count) return 0;
    for (uint32_t i=0;i<a->count;i++) {
        const VkWriteDescriptorSet *x=&a->writes[i].write,*y=&b->writes[i].write;
        if (a->writes[i].set!=b->writes[i].set || x->dstBinding!=y->dstBinding || x->dstArrayElement!=y->dstArrayElement ||
            x->descriptorType!=y->descriptorType || x->descriptorCount!=y->descriptorCount) return 0;
        for (uint32_t j=0;j<x->descriptorCount;j++) {
            uint64_t v[3],w[3];if (!resource(x,j,v) || !resource(y,j,w)) return 0;
            for (unsigned k=0;k<3;k++) if (v[k]!=w[k]) return 0;
        }
    }
    return 1;
}
int vk_rt_material_group(const VkRtMaterialSnapshot *const *draws,uint32_t count,
    const VkRtMaterialSnapshot **batches,uint32_t *indices,uint32_t *batch_count) {
    if (!batch_count || (count && (!draws || !batches || !indices))) return 0;
    *batch_count=0;if (!count) return 1;
    // Chained buckets have at most one node per draw; no collision can merge
    // different texture versions, samplers, offsets or shader programs.
    size_t bytes;if (__builtin_mul_overflow((size_t)count,sizeof(uint32_t),&bytes)) return 0;
    uint32_t *heads=malloc(bytes),*next=malloc(bytes);uint64_t *hashes=calloc(count,sizeof *hashes);
    if (!heads || !next || !hashes) { free(heads);free(next);free(hashes);return 0; }
    for (uint32_t i=0;i<count;i++) heads[i]=UINT32_MAX;
    int ok=1;
    for (uint32_t i=0;i<count;i++) {
        indices[i]=UINT32_MAX;const VkRtMaterialSnapshot *s=draws[i];if (!s || !s->pipeline) continue;
        uint64_t h;if (!hash(s,&h)) { ok=0;break; }
        uint32_t bucket=(uint32_t)(h%count),found=heads[bucket];
        while (found!=UINT32_MAX && (hashes[found]!=h || !equal(s,batches[found]))) found=next[found];
        if (found==UINT32_MAX) {
            found=(*batch_count)++;batches[found]=s;hashes[found]=h;next[found]=heads[bucket];heads[bucket]=found;
        }
        indices[i]=found;
    }
    free(heads);free(next);free(hashes);if (!ok) *batch_count=0;return ok;
}
