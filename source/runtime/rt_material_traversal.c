#include <stdint.h>
#include "rt_material_colour_128_spv.h"
#include "rt_material_colour_4096_spv.h"
#include "rt_resource_table.h"
#include "rt_material_traversal_table_spv.h"
#include "rt_material_traversal_vertex_table_spv.h"
#include "rt_material_traversal.h"
#include "rt_material_traversal_spv.h"
#include "rt_material_traversal_vertex_spv.h"
#include "rt_material_bank_spv.h"
#include "rt_material_colour_bank_spv.h"
#include "rt_material_colour_bank_vertex_spv.h"
#include "rt_material_bank_vertex_spv.h"
#include "platform/platform.h"
#include "host.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef uint32_t *(*LinkFn)(const uint32_t*,size_t,const uint32_t*,size_t,size_t*,char*,size_t);
typedef uint32_t *(*LinkPairFn)(const uint32_t*,size_t,const uint32_t*,size_t,const uint32_t*,size_t,size_t*,char*,size_t);
typedef uint32_t *(*LinkBankFn)(const uint32_t*,size_t,const uint32_t *const*,const size_t*,
    const uint32_t *const*,const size_t*,const uint32_t*,uint32_t,size_t*,char*,size_t);
typedef void (*FreeFn)(void*);
static PlatMutex loader_lock;
static LinkFn link_module;
static LinkPairFn link_pair;
static LinkBankFn link_bank;
static FreeFn free_module;
static int tried;
static int load_linker(void) {
    plat_mutex_lock(&loader_lock);
    if (!tried) {
        tried=1;char path[4096];
        if (plat_exe_path(path,sizeof path)) {
            char *end=strrchr(path,'/'),*back=strrchr(path,'\\');if (back && (!end || back>end)) end=back;
            if (end && (size_t)(end-path)+32<sizeof path) {
                strcpy(end+1,"xcx_rt_link.dll");void *library=plat_lib_open(path);
                if (library) {
                    link_module=(LinkFn)plat_lib_sym(library,"xcx_rt_link");
                    link_pair=(LinkPairFn)plat_lib_sym(library,"xcx_rt_link_pair");
                    link_bank=(LinkBankFn)plat_lib_sym(library,"xcx_rt_link_bank");
                    free_module=(FreeFn)plat_lib_sym(library,"xcx_rt_link_free");
                }
            }
        }
        if (!link_module || !free_module) rt_log("rt materials: native traversal linker unavailable beside executable");
    }
    int ready=link_module && free_module;plat_mutex_unlock(&loader_lock);return ready;
}

// The linked bank of the remembered member list (vk_rt_material_cache.c) is the same module at every launch,
// and linking it took 32 s for 607 programs. One module of each kind is kept beside the pipeline cache under
// a hash of everything it is made from; the largest bank wins the place.
const char *vk_pipeline_cache_file(void);
static uint64_t bank_hash_bytes(uint64_t h,const void *data,size_t bytes) {
    const uint8_t *p=data;for(size_t i=0;i<bytes;i++)h=(h^p[i])*1099511628211ull;return h;
}
static int bank_spirv_path(char *path,size_t size,int colour) {
    const char *cache=vk_pipeline_cache_file();
    return cache && *cache && (size_t)snprintf(path,size,"%s.rt-bank-spirv-%s",cache,colour?"colour":"traversal")<size;
}
typedef struct { char magic[8];uint64_t hash,words,programs; } BankSpirvHeader;
// One place for the largest bank was not enough: the remembered member list is the largest bank that became
// ready, the kept module was the largest bank that was linked, and after a launch that ended between the
// two they named different banks, so every launch linked for 30 s again. Each linked bank now has its own
// file under its hash; the newest BANK_MODULES of a kind are kept, listed newest first in an index file.
// Large banks have a list of their own. In one list some minutes of 64-program banks displaced the bank of 878
// programs, and from then on every launch linked and compiled it again (minutes) with most materials waiting.
#define BANK_MODULES 32
#define BANK_LARGE_MODULES 8
#define BANK_LARGE 128
static PlatMutex module_lock; // the index files: the bank thread and the join thread both write them
static int bank_module_path(char *path,size_t size,int colour,uint64_t hash) {
    const char *cache=vk_pipeline_cache_file();
    return cache && *cache && (size_t)snprintf(path,size,"%s.rt-bank-spirv-%s-%016llx",cache,colour?"colour":"traversal",(unsigned long long)hash)<size;
}
static void bank_module_used(int colour,uint64_t hash,uint32_t programs) {
    const char *cache=vk_pipeline_cache_file();if(!cache || !*cache)return;
    plat_mutex_lock(&module_lock);
    for(int large=0;large<2;large++) {
        char path[4096];
        if((size_t)snprintf(path,sizeof path,"%s.rt-bank-spirv-%s-index%s",cache,colour?"colour":"traversal",large?"-large":"")>=sizeof path)continue;
        int mine=large==(programs>BANK_LARGE);uint64_t limit=large?BANK_LARGE_MODULES:BANK_MODULES;
        uint64_t list[BANK_MODULES+1]={hash},n=mine?1:0,size=0;uint8_t *file=plat_file_read(path,&size);
        // The list this module does not belong to only loses its name (lists made before there were two).
        int named=0;
        if(file && size%8==0) for(uint64_t i=0;i<size/8;i++) {
            uint64_t h;memcpy(&h,file+i*8,8);if(h==hash){named=1;continue;}
            if(n<limit)list[n++]=h;
            else { char old[4096];if(bank_module_path(old,sizeof old,colour,h))plat_file_delete(old); }
        }
        free(file);
        if(mine || named)plat_file_write_atomic(path,list,(size_t)n*8);
    }
    plat_mutex_unlock(&module_lock);
}
static uint32_t *bank_patch(const RtMaterialBankProgram *programs,uint32_t count,
    const RtResourceRebind *flat_bindings,uint32_t flat_count,uint32_t resource_stride,
    uint64_t *compiled_words,uint32_t *reason,int colour) {
    if(reason)*reason=RT_MATERIAL_SHADER_INVALID;
    if(!programs || !count || count>32760 || !compiled_words || !flat_bindings || !flat_count ||
        !resource_stride || !load_linker() || !link_bank)return NULL;
    uint64_t hash=14695981039346656037ull;uint32_t version=1;
    {
        const char *fast=getenv("XCX_RT_LINK_FAST");uint32_t facts[]={version,count,flat_count,resource_stride,(uint32_t)colour,!(fast && fast[0]=='0')};
        hash=bank_hash_bytes(hash,facts,sizeof facts);
        hash=bank_hash_bytes(hash,rt_material_colour_bank_spv,sizeof rt_material_colour_bank_spv);
        hash=bank_hash_bytes(hash,rt_material_colour_bank_vertex_spv,sizeof rt_material_colour_bank_vertex_spv);
        hash=bank_hash_bytes(hash,rt_material_bank_spv,sizeof rt_material_bank_spv);
        hash=bank_hash_bytes(hash,rt_material_bank_vertex_spv,sizeof rt_material_bank_vertex_spv);
        hash=bank_hash_bytes(hash,flat_bindings,(size_t)flat_count*sizeof *flat_bindings);
        for(uint32_t i=0;i<count;i++) {
            const RtMaterialBankProgram *p=programs+i;uint64_t sizes[]={p->fragment_words,p->vertex?p->vertex_words:0,p->binding_count};
            hash=bank_hash_bytes(hash,sizes,sizeof sizes);
            hash=bank_hash_bytes(hash,p->fragment,(size_t)p->fragment_words*4);
            if(p->vertex)hash=bank_hash_bytes(hash,p->vertex,(size_t)p->vertex_words*4);
            hash=bank_hash_bytes(hash,p->bindings,(size_t)p->binding_count*sizeof *p->bindings);
        }
    }
    char spirv_path[4096];int have_path=bank_module_path(spirv_path,sizeof spirv_path,colour,hash);
    for(int legacy=0;have_path && legacy<2;legacy++) {
        if(legacy && !bank_spirv_path(spirv_path,sizeof spirv_path,colour))break;
        uint64_t size=0;uint8_t *file=plat_file_read(spirv_path,&size);BankSpirvHeader header;
        if(file && size>=sizeof header) {
            memcpy(&header,file,sizeof header);
            if(!memcmp(header.magic,"RTBSPV01",8)) {
                if(header.hash==hash && header.words && header.words==(size-sizeof header)/4 && (size-sizeof header)%4==0) {
                    uint32_t *kept=malloc((size_t)header.words*4);
                    if(kept) {
                        memcpy(kept,file+sizeof header,(size_t)header.words*4);free(file);
                        *compiled_words=header.words;if(reason)*reason=RT_MATERIAL_SHADER_OK;
                        rt_log("rt unified material bank: linked module of %u programs taken from %s",count,spirv_path);
                        if(!legacy)bank_module_used(colour,hash,count);
                        return kept;
                    }
                }
            }
        }
        free(file);
    }
    uint32_t **fs=calloc(count,sizeof *fs),**vs=calloc(count,sizeof *vs),*masks=calloc(count,4),*result=NULL;
    size_t *nf=calloc(count,sizeof *nf),*nv=calloc(count,sizeof *nv);int paired=0;
    if(!fs || !vs || !masks || !nf || !nv)goto done_bank;
    for(uint32_t i=0;i<count;i++) {
        const RtMaterialBankProgram *p=programs+i;RtMaterialInterface face;RtVertexInterface vertex_face;uint64_t n;
        fs[i]=rt_material_shader_library(p->fragment,p->fragment_words,&n,&face,reason);
        if(!fs[i])goto done_bank;
        uint32_t *next=rt_resource_table_library(fs[i],n,1,&n,reason);free(fs[i]);fs[i]=next;
        if(!fs[i] || !rt_resource_table_rebind(fs[i],n,p->bindings,p->binding_count))goto done_bank;
        nf[i]=(size_t)n;masks[i]=face.input_mask;
        if(p->vertex) {
            paired=1;vs[i]=rt_vertex_shader_library(p->vertex,p->vertex_words,&n,&vertex_face,reason);
            if(!vs[i])goto done_bank;
            next=rt_resource_table_library(vs[i],n,0,&n,reason);free(vs[i]);vs[i]=next;
            if(!vs[i] || !rt_resource_table_rebind(vs[i],n,p->bindings,p->binding_count))goto done_bank;
            nv[i]=(size_t)n;
        }
    }
    const uint32_t *kernel=colour?rt_material_colour_bank_spv:paired?rt_material_bank_vertex_spv:rt_material_bank_spv;
    size_t kernel_words=colour?sizeof rt_material_colour_bank_spv/4:paired?sizeof rt_material_bank_vertex_spv/4:sizeof rt_material_bank_spv/4;
    if(colour && paired){kernel=rt_material_colour_bank_vertex_spv;kernel_words=sizeof rt_material_colour_bank_vertex_spv/4;}
    size_t linked_words=0;char error[1024];
    uint32_t *linked=link_bank(kernel,kernel_words,(const uint32_t *const*)fs,nf,
        paired?(const uint32_t *const*)vs:NULL,paired?nv:NULL,masks,count,&linked_words,error,sizeof error);
    if(!linked) {
        rt_log("rt materials: unified native bank link failed: %s",error);
        if(reason)*reason=RT_MATERIAL_SHADER_CONTROL_FLOW;goto done_bank;
    }
    result=rt_resource_table_flatten(linked,linked_words,flat_bindings,flat_count,resource_stride,compiled_words,reason);
    free_module(linked);
    have_path=bank_module_path(spirv_path,sizeof spirv_path,colour,hash);
    if(result && have_path && *compiled_words<=(SIZE_MAX-sizeof(BankSpirvHeader))/4) {
        BankSpirvHeader header={.hash=hash,.words=*compiled_words,.programs=count};memcpy(header.magic,"RTBSPV01",8);
        size_t bytes=sizeof header+(size_t)*compiled_words*4;uint8_t *file=malloc(bytes);
        if(file) {
            memcpy(file,&header,sizeof header);memcpy(file+sizeof header,result,(size_t)*compiled_words*4);
            if(!plat_file_write_atomic(spirv_path,file,bytes))rt_log("rt unified material bank: cannot write %s",spirv_path);
            else bank_module_used(colour,hash,count);
            free(file);
        }
    }
done_bank:
    for(uint32_t i=0;i<count;i++){if(fs)free(fs[i]);if(vs)free(vs[i]);}
    free(fs);free(vs);free(nf);free(nv);free(masks);return result;
}
uint32_t *rt_material_traversal_bank_patch(const RtMaterialBankProgram *programs,uint32_t count,
    const RtResourceRebind *flat_bindings,uint32_t flat_count,uint32_t resource_stride,
    uint64_t *compiled_words,uint32_t *reason) {
    return bank_patch(programs,count,flat_bindings,flat_count,resource_stride,compiled_words,reason,0);
}
uint32_t *rt_material_colour_bank_patch(const RtMaterialBankProgram *programs,uint32_t count,
    const RtResourceRebind *flat_bindings,uint32_t flat_count,uint32_t resource_stride,
    uint64_t *compiled_words,uint32_t *reason) {
    return bank_patch(programs,count,flat_bindings,flat_count,resource_stride,compiled_words,reason,1);
}
static uint32_t *pair_patch(const uint32_t *fragment,uint64_t words,
    const uint32_t *vertex,uint64_t vertex_words,uint64_t *compiled_words,
    RtMaterialInterface *face,RtVertexInterface *vertex_face,uint32_t *reason,int table) {
    if (!compiled_words || !face || !vertex_face) return NULL;
    if (!load_linker() || !link_pair) { if (reason) *reason=RT_MATERIAL_SHADER_IO;return NULL; }
    uint64_t fs_count,vs_count;
    uint32_t *fs=rt_material_shader_library(fragment,words,&fs_count,face,reason);
    if (!fs) return NULL;
    uint32_t *vs=rt_vertex_shader_library(vertex,vertex_words,&vs_count,vertex_face,reason);
    if (!vs) { free(fs);return NULL; }
    if (table) {
        uint32_t *next=rt_resource_table_library(fs,fs_count,1,&fs_count,reason);free(fs);fs=next;
        next=rt_resource_table_library(vs,vs_count,0,&vs_count,reason);free(vs);vs=next;
        if (!fs || !vs) { free(fs);free(vs);return NULL; }
    }
    size_t count=0;char error[1024];
    const uint32_t *kernel=table?rt_material_traversal_vertex_table_spv:rt_material_traversal_vertex_spv;
    size_t kernel_words=table?sizeof rt_material_traversal_vertex_table_spv/4:sizeof rt_material_traversal_vertex_spv/4;
    uint32_t *linked=link_pair(kernel,kernel_words,
        fs,(size_t)fs_count,vs,(size_t)vs_count,&count,error,sizeof error);free(fs);free(vs);
    if (!linked) {
        rt_log("rt materials: native vertex/material traversal link failed: %s",error);
        if (reason) *reason=RT_MATERIAL_SHADER_CONTROL_FLOW;return NULL;
    }
    uint32_t *result=count<=SIZE_MAX/4?malloc(count*4):NULL;
    if (result) { memcpy(result,linked,count*4);*compiled_words=count; }
    free_module(linked);if (reason) *reason=result?RT_MATERIAL_SHADER_OK:RT_MATERIAL_SHADER_MEMORY;return result;
}
static uint32_t *fragment_patch(const uint32_t *fragment,uint64_t words,
    uint64_t *compiled_words,RtMaterialInterface *face,uint32_t *reason,int table) {
    if (!compiled_words || !face) return NULL;
    if (!load_linker()) { if (reason) *reason=RT_MATERIAL_SHADER_IO;return NULL; }
    uint64_t library_words;uint32_t *library=rt_material_shader_library(fragment,words,&library_words,face,reason);
    if (!library) return NULL;
    if (table) {
        uint32_t *next=rt_resource_table_library(library,library_words,1,&library_words,reason);free(library);library=next;
        if (!library) return NULL;
    }
    size_t count=0;char error[1024];
    const uint32_t *kernel=table?rt_material_traversal_table_spv:rt_material_traversal_spv;
    size_t kernel_words=table?sizeof rt_material_traversal_table_spv/4:sizeof rt_material_traversal_spv/4;
    uint32_t *linked=link_module(kernel,kernel_words,
        library,(size_t)library_words,&count,error,sizeof error);free(library);
    if (!linked) {
        rt_log("rt materials: native traversal link failed: %s",error);
        if (reason) *reason=RT_MATERIAL_SHADER_CONTROL_FLOW;return NULL;
    }
    uint32_t *result=count<=SIZE_MAX/4?malloc(count*4):NULL;
    if (result) { memcpy(result,linked,count*4);*compiled_words=count; }
    free_module(linked);if (reason) *reason=result?RT_MATERIAL_SHADER_OK:RT_MATERIAL_SHADER_MEMORY;return result;
}

uint32_t *rt_material_traversal_pair_patch(const uint32_t *fragment,uint64_t words,
    const uint32_t *vertex,uint64_t vertex_words,uint64_t *compiled_words,
    RtMaterialInterface *face,RtVertexInterface *vertex_face,uint32_t *reason) {
    return pair_patch(fragment,words,vertex,vertex_words,compiled_words,face,vertex_face,reason,0);
}
uint32_t *rt_material_traversal_patch(const uint32_t *fragment,uint64_t words,
    uint64_t *compiled_words,RtMaterialInterface *face,uint32_t *reason) {
    return fragment_patch(fragment,words,compiled_words,face,reason,0);
}
uint32_t *rt_material_traversal_table_patch(const uint32_t *fragment,uint64_t words,
    const uint32_t *vertex,uint64_t vertex_words,uint64_t *compiled_words,
    RtMaterialInterface *face,RtVertexInterface *vertex_face,uint32_t *reason) {
    return vertex?pair_patch(fragment,words,vertex,vertex_words,compiled_words,face,vertex_face,reason,1):
        fragment_patch(fragment,words,compiled_words,face,reason,1);
}

uint32_t *rt_material_colour_gather_patch(const uint32_t *fragment,uint64_t words,
    uint64_t *compiled_words,RtMaterialInterface *face,uint32_t *reason,uint32_t rows) {
    if (!compiled_words || !face || (rows!=128 && rows!=4096) || !load_linker()) return NULL;
    uint64_t n;uint32_t *library=rt_material_shader_library(fragment,words,&n,face,reason);
    if (!library) return NULL;
    uint32_t *table=rt_resource_table_library(library,n,1,&n,reason);free(library);
    if (!table) return NULL;
    const uint32_t *kernel=rows==4096?rt_material_colour_4096_spv:rt_material_colour_128_spv;
    size_t kernel_words=rows==4096?sizeof rt_material_colour_4096_spv/4:sizeof rt_material_colour_128_spv/4;
    uint32_t *specialized=malloc(kernel_words*4);
    if(!specialized){free(table);return NULL;}
    memcpy(specialized,kernel,kernel_words*4);
    kernel_words=(size_t)rt_material_specialize_uint(specialized,kernel_words,1480800257,face->input_mask);
    if(!kernel_words){
        free(specialized);free(table);return NULL;
    }
    size_t count=0;char error[1024];
    uint32_t *linked=link_module(specialized,kernel_words,table,(size_t)n,&count,error,sizeof error);free(specialized);free(table);
    if (!linked) { rt_log("rt materials: fused gather link failed: %s",error);return NULL; }
    uint32_t *result=count<=SIZE_MAX/4?malloc(count*4):NULL;
    if (result) {memcpy(result,linked,count*4);*compiled_words=count;}
    free_module(linked);return result;
}
