#pragma once
#include "nvn_hmap.h"

// Reserve an empty RT table in one allocation pair, avoiding repeated growth
// and reinsertion during frame recording. Keep nvn_hmap's 3/4 load limit.
static inline int vk_rt_map_reserve(nvn_hmap *m,uint32_t entries) {
    if (!entries || m->cap) return 1;
    uint32_t cap=64;
    if (entries>UINT32_MAX/4) return 0;
    while (entries>cap-cap/4) cap*=2;
    uint8_t *keys=malloc((size_t)cap*m->klen);
    void **vals=calloc(cap,sizeof *vals);
    if (!keys || !vals) { free(keys);free(vals);return 0; }
    m->keys=keys;m->vals=vals;m->cap=cap;
    return 1;
}
