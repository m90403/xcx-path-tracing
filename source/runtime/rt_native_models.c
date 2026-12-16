#include "rt_native_models.h"
#include "host.h"
#include "platform/platform.h"
#include <stdlib.h>
#include <string.h>

static int read_at(uint64_t address,void *data,size_t bytes) {
    return address>=0x10000 && address<RT_ADDRESS_LIMIT && bytes<=RT_ADDRESS_LIMIT-address && plat_mem_read(address,data,bytes);
}
uint32_t *rt_native_prop_flags(uint64_t owner,const uint32_t *models,uint32_t count) {
    if (!models || !count || (uint64_t)count>SIZE_MAX/4) return NULL;
    uint64_t engine=0,table=0;uint32_t n=0;
    if (!read_at(owner+0x58,&engine,8) || !read_at(engine+0x178,&table,8) ||
        !read_at(engine+0x180,&n,4) || table>=RT_ADDRESS_LIMIT) return NULL;
    uint32_t *flags=calloc(count,4);if (!flags) return NULL;
    for (uint32_t i=0;i<count;i++) {
        if (models[i]==UINT32_MAX) continue;
        if (models[i]>=n || !read_at(table+68ull*models[i]+8,flags+i,4)) { free(flags);return NULL; }
    }
    return flags;
}
uint16_t *rt_native_prop_auxiliary(uint64_t owner,const uint32_t *models,uint32_t count) {
    if (!models || !count || (uint64_t)count>SIZE_MAX/2) return NULL;
    uint64_t engine=0,table=0;uint32_t n=0;
    if (!read_at(owner+0x58,&engine,8) || !read_at(engine+0x178,&table,8) ||
        !read_at(engine+0x180,&n,4) || table>=RT_ADDRESS_LIMIT) return NULL;
    uint16_t *channels=calloc(count,2);if (!channels) return NULL;
    for (uint32_t i=0;i<count;i++) {
        if (models[i]==UINT32_MAX) continue;
        int16_t native=0;
        if (models[i]>=n || !read_at(table+68ull*models[i]+0x28,&native,2)) { free(channels);return NULL; }
        // 0x991500 consumes this count independently of the skeletal flags.
        // Keep it even when the current private parameter evaluation is pending.
        channels[i]=native>0?(uint16_t)native:0;
    }
    return channels;
}
uint32_t *rt_native_prop_models(uint64_t owner,uint32_t *count) {
    if (!count) return NULL;*count=0;
    uint64_t table=0,props=0,lods=0,engine=0,resident=0;
    uint32_t header[5],model_count=0;
    // 0x9f6bb0..0x9f6bcc expands these pointers. 0x9fb220..0x9fb26c
    // selects a 36-byte LOD record and tests the original residency bit.
    if (!read_at(owner+0x28,&table,8) || !read_at(owner+0x30,&props,8) ||
        !read_at(owner+0x38,&lods,8) || !read_at(owner+0x58,&engine,8) ||
        !read_at(owner+0xc0,&resident,8) || !read_at(table,header,sizeof header) ||
        !read_at(engine+0x180,&model_count,4)) return NULL;
    size_t prop_bytes,lod_bytes,output_bytes,bit_bytes=((uint64_t)model_count+31)/32*4;
    if (__builtin_mul_overflow((size_t)header[1],8u,&prop_bytes) ||
        __builtin_mul_overflow((size_t)header[3],36u,&lod_bytes) ||
        __builtin_mul_overflow((size_t)header[1],4u,&output_bytes)) return NULL;
    uint32_t *p=malloc(prop_bytes?prop_bytes:1),*l=malloc(lod_bytes?lod_bytes:1);
    uint32_t *bits=malloc(bit_bytes?bit_bytes:1),*out=malloc(output_bytes?output_bytes:1);
    if (!p || !l || !bits || !out || (prop_bytes && !read_at(props,p,prop_bytes)) ||
        (lod_bytes && !read_at(lods,l,lod_bytes)) || (bit_bytes && !read_at(resident,bits,bit_bytes))) goto fail;
    for (uint32_t i=0;i<header[1];i++) {
        out[i]=UINT32_MAX;uint32_t first=p[2ull*i]&0x0fffffff,n=p[2ull*i+1];
        if (first>header[3] || n>header[3]-first) goto fail;
        for (uint32_t k=0;k<n;k++) {
            uint32_t model=l[9ull*(first+k)+8];
            // A high-bit entry descends the original hierarchy; interpreting
            // its low bits as a direct mesh would select unrelated geometry.
            if (model&0x80000000u) break;
            if (model>=model_count) goto fail;
            if ((bits[model>>5]>>(model&31))&1) { out[i]=model;break; }
        }
    }
    free(p);free(l);free(bits);*count=header[1];return out;
fail: free(p);free(l);free(bits);free(out);return NULL;
}
