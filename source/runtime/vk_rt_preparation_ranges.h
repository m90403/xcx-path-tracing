#pragma once
#include "vk_rt_preparation.h"
#include <stdlib.h>

// Draw-time native addresses identify aliases only; no native memory is accessed.
typedef struct { uint64_t address;VkDescriptorBufferInfo buffer; } PreparedRange;
struct VkRtPrepared { size_t count,capacity;PreparedRange *ranges; };

static inline int find_range(const VkRtPrepared *p,uint64_t address,uint64_t bytes,VkDescriptorBufferInfo *out) {
    if (!p || !address || !bytes) return 0;
    if (bytes>UINT64_MAX-address) return -1;
    for (size_t i=0;i<p->count;i++) {
        const PreparedRange *r=p->ranges+i;
        if (address>=r->address && address-r->address<=r->buffer.range && bytes<=r->buffer.range-(address-r->address)) {
            *out=r->buffer;out->offset+=address-r->address;out->range=bytes;return 1;
        }
        if (address<r->address+r->buffer.range && r->address<address+bytes) return -1;
    }
    return 0;
}
static inline int append_range(VkRtPrepared *p,uint64_t address,const VkDescriptorBufferInfo *buffer) {
    if (!address || !buffer->range || buffer->range>UINT64_MAX-address) return 0;
    if (p->count==p->capacity) {
        size_t capacity=p->capacity?p->capacity*2:8;
        if (capacity<p->capacity || capacity>SIZE_MAX/sizeof *p->ranges) return 0;
        void *next=realloc(p->ranges,capacity*sizeof *p->ranges);if (!next) return 0;
        p->ranges=next;p->capacity=capacity;
    }
    p->ranges[p->count++]=(PreparedRange){address,*buffer};return 1;
}
static inline int bind_ranges(VkRtPrepared *p,VkRtMaterialSnapshot *s,int publish) {
    size_t at=0;
    for (uint32_t i=0;i<s->count;i++) {
        const VkWriteDescriptorSet *w=&s->writes[i].write;
        for (uint32_t k=0;k<w->descriptorCount;k++,at++) {
            if (!s->native_addresses || !s->native_addresses[at] || !w->pBufferInfo ||
                (w->descriptorType!=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER && w->descriptorType!=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER)) continue;
            int writable=s->writable_buffers && s->writable_buffers[at];
            if (publish && !writable) continue;
            VkDescriptorBufferInfo buffer;int found=find_range(p,s->native_addresses[at],w->pBufferInfo[k].range,&buffer);
            if (found<0) return 0;
            if (found) s->descriptors[at].buffer=buffer;
            else if (publish && !append_range(p,s->native_addresses[at],w->pBufferInfo+k)) return 0;
        }
    }
    return 1;
}
