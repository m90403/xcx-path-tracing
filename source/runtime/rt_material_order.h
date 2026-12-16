#pragma once
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct { uint32_t batch,group,program,row; } RtMaterialOrder;
static int rt_material_order_compare(const void *a,const void *b) {
    const RtMaterialOrder *x=a,*y=b;
    if(x->group!=y->group)return x->group<y->group?-1:1;
    if(x->program!=y->program)return x->program<y->program?-1:1;
    if(x->row!=y->row)return x->row<y->row?-1:1;
    return x->batch<y->batch?-1:x->batch>y->batch;
}
// Extend the immutable {dispatch leader, resource row} map with a batch
// permutation and the first batch of every dispatch group. GPU counts remain
// authoritative. No hit, resource identity or output index is changed here.
static uint32_t *rt_material_order_map(const uint32_t *map,uint32_t count,
    const uint32_t *programs,uint32_t rows,uint32_t bank_leader) {
    if(!map || !count || count>UINT32_MAX/4 || !programs || !rows || bank_leader>=count ||
        (uint64_t)count*16>SIZE_MAX)return NULL;
    uint32_t *result=malloc((size_t)count*16);
    RtMaterialOrder *order=malloc((size_t)count*sizeof *order);
    if(!result || !order){free(result);free(order);return NULL;}
    memcpy(result,map,(size_t)count*8);
    for(uint32_t i=0;i<count;i++) {
        uint32_t group=map[i*2],row=map[i*2+1];
        if(group>=count || (group==bank_leader && row>=rows)) {
            free(result);free(order);return NULL;
        }
        order[i]=(RtMaterialOrder){i,group,group==bank_leader?programs[row]:0,row};
        result[count*3+i]=UINT32_MAX;
    }
    qsort(order,count,sizeof *order,rt_material_order_compare);
    for(uint32_t i=0;i<count;i++) {
        result[count*2+i]=order[i].batch;
        if(i==0 || order[i-1].group!=order[i].group)result[count*3+order[i].group]=order[i].batch;
    }
    free(order);return result;
}
