#include "rt_resource_table.h"
#include <stdlib.h>
#include <string.h>

typedef struct { uint32_t *p;size_t n,capacity;int failed; } Words;
typedef struct {
    uint32_t type,element,storage,kind,set,binding,array,pointer;
    int global,block,resource,derived;
} Id;
static void append(Words *w,const uint32_t *p,size_t n) {
    if (w->failed || n>SIZE_MAX/4-w->n) { w->failed=1;return; }
    size_t size=w->n+n;
    if (size>w->capacity) {
        size_t capacity=size>SIZE_MAX/8?size:size*2;
        void *next=realloc(w->p,capacity*4);if (!next) { w->failed=1;return; }
        w->p=next;w->capacity=capacity;
    }
    memcpy(w->p+w->n,p,n*4);w->n=size;
}
static void emit(Words *w,uint32_t op,const uint32_t *a,size_t n) {
    if (n>=65535) { w->failed=1;return; }
    uint32_t head=((uint32_t)n+1)*65536+op;append(w,&head,1);append(w,a,n);
}
#define E(w,op,...) do { const uint32_t a_[]={__VA_ARGS__};emit(w,op,a_,sizeof a_/4); } while (0)
static void nonuniform(Words *w,uint32_t id) { E(w,71,id,5300); }

uint64_t rt_material_specialize_uint(uint32_t *w,uint64_t n,uint32_t spec_id,uint32_t value) {
    if(!w || n<5 || n>SIZE_MAX/4 || w[0]!=0x07230203)return 0;
    uint32_t target=0,type=0;uint64_t decoration=0,constant=0;
    for(uint64_t i=5;i<n;) {
        uint32_t size=w[i]>>16,op=w[i]&65535;if(!size || size>n-i)return 0;
        if(op==71 && size==4 && w[i+2]==1 && w[i+3]==spec_id) {
            if(target)return 0;target=w[i+1];decoration=i;
        }
        i+=size;
    }
    if(!target || target>=w[3])return 0;
    for(uint64_t i=5;i<n;i+=w[i]>>16)if((w[i]&65535)==50 && (w[i]>>16)==4 && w[i+2]==target) {
        type=w[i+1];constant=i;break;
    }
    if(!constant)return 0;
    int valid=0;
    for(uint64_t i=5;i<n;i+=w[i]>>16)if((w[i]&65535)==21 && (w[i]>>16)==4 && w[i+1]==type && w[i+2]==32 && !w[i+3])valid=1;
    if(!valid)return 0;
    w[constant]=(4u<<16)|43;w[constant+3]=value;
    memmove(w+decoration,w+decoration+4,(size_t)(n-decoration-4)*4);return n-4;
}

int rt_resource_table_rebind(uint32_t *w,uint64_t n,const RtResourceRebind *map,uint32_t mappings) {
    if (!w || n<5 || n>SIZE_MAX/4 || w[0]!=0x07230203 || !w[3] || (mappings && !map)) return 0;
    uint32_t bound=w[3];size_t bytes=(size_t)bound*12;
    if(bytes/12!=bound)return 0;
    uint32_t *ids=malloc(bytes);if(!ids)return 0;
    uint32_t *sets=ids,*bindings=ids+bound,*targets=ids+2*bound;
    for(uint32_t i=0;i<bound;i++)sets[i]=bindings[i]=targets[i]=UINT32_MAX;
    for(uint32_t i=0;i<mappings;i++) {
        if(map[i].set==2 || map[i].new_set==2)goto fail_rebind;
        for(uint32_t j=0;j<i;j++)if((map[i].set==map[j].set && map[i].binding==map[j].binding) ||
            (map[i].new_set==map[j].new_set && map[i].new_binding==map[j].new_binding))goto fail_rebind;
    }
    for(uint64_t i=5;i<n;) {
        uint32_t size=w[i]>>16,op=w[i]&65535;if(!size || size>n-i)goto fail_rebind;
        if(op==71 && size==4) {
            uint32_t id=w[i+1];if(id>=bound)goto fail_rebind;
            if(w[i+2]==34)sets[id]=w[i+3];
            if(w[i+2]==33)bindings[id]=w[i+3];
        }
        i+=size;
    }
    for(uint32_t id=1;id<bound;id++)if(sets[id]!=UINT32_MAX && sets[id]!=2) {
        for(uint32_t j=0;j<mappings;j++)if(map[j].set==sets[id] && map[j].binding==bindings[id]){targets[id]=j;break;}
        if(targets[id]==UINT32_MAX)goto fail_rebind;
    }
    for(uint64_t i=5;i<n;i+=w[i]>>16)if((w[i]&65535)==71 && (w[i]>>16)==4) {
        uint32_t j=targets[w[i+1]];if(j==UINT32_MAX)continue;
        if(w[i+2]==34)w[i+3]=map[j].new_set;
        if(w[i+2]==33)w[i+3]=map[j].new_binding;
    }
    free(ids);return 1;
fail_rebind:free(ids);return 0;
}

uint32_t *rt_resource_table_patch(const uint32_t *w,uint64_t n,uint32_t selector,
    uint64_t *output_count,uint32_t *reason) {
    uint32_t why=RT_RESOURCE_TABLE_INVALID;
    Words body={0},decorations={0},out={0};Id *ids=NULL;
    if (reason) *reason=why;
    if (!w || !output_count || n<5 || n>SIZE_MAX/4 || w[0]!=0x07230203 ||
        !w[3] || selector>=w[3] || w[3]>UINT32_MAX/8 || n>UINT32_MAX/8) return NULL;
    uint32_t bound=w[3],next=bound,u=0;int function=0,resources=0;
    ids=calloc(bound,sizeof *ids);if (!ids) { why=RT_RESOURCE_TABLE_MEMORY;goto fail; }
    for (uint32_t i=0;i<bound;i++) ids[i].set=ids[i].binding=UINT32_MAX;
    for (uint64_t i=5;i<n;) {
        uint32_t size=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if (!size || size>n-i) goto fail;
        if (op==54) function=1;
        if (op==21 && size==4 && a[1]==32 && a[2]==0) u=a[0];
        if (op>=19 && op<=39 && size>=2 && a[0]<bound) {
            ids[a[0]].kind=op;
            if (op==32 && size==4) { ids[a[0]].storage=a[1];ids[a[0]].element=a[2]; }
            if (op==27 && size==3) ids[a[0]].element=a[1];
        }
        if (op==59 && size>=4 && a[1]<bound) {
            ids[a[1]].type=a[0];ids[a[1]].storage=a[2];ids[a[1]].global=!function;
        }
        if (op==71 && size>=3 && a[0]<bound) {
            if (size==4 && a[1]==34) ids[a[0]].set=a[2];
            if (size==4 && a[1]==33) ids[a[0]].binding=a[2];
            if (a[1]==3) ids[a[0]].block=1;
        }
        i+=size;
    }
    if (!u || !ids[selector].global || ids[selector].storage!=6 || ids[selector].type>=bound ||
        ids[ids[selector].type].element!=u) goto fail;
    uint8_t caps[8]={0};
    for (uint32_t i=1;i<bound;i++) {
        Id *v=ids+i;
        if (!v->global || v->set==2 || v->set==UINT32_MAX || v->binding==UINT32_MAX) continue;
        if (v->type>=bound || ids[v->type].kind!=32) goto fail;
        uint32_t element=ids[v->type].element;if (element>=bound) goto fail;
        if (ids[element].kind==28 || ids[element].kind==29) { why=RT_RESOURCE_TABLE_ARRAY;goto fail; }
        if (v->storage==2) caps[ids[element].block?3:1]=1;
        else if (v->storage==12) caps[3]=1;
        else if (v->storage==0) {
            // Samplers and sampled images need sampled-image indexing. Storage
            // image capability is classified from OpTypeImage below.
            if (ids[element].kind!=25 && ids[element].kind!=26 && ids[element].kind!=27) goto fail;
            caps[2]=1;
        } else goto fail;
        v->resource=1;v->derived=1;v->array=next++;v->pointer=next++;resources++;
    }
    // Image capabilities distinguish sampled/storage and texel-buffer arrays.
    for (uint64_t i=5;i<n;i+=w[i]>>16) {
        const uint32_t *a=w+i+1;uint32_t op=w[i]&65535,size=w[i]>>16;
        if (op!=25 || size<9) continue;
        for (uint32_t j=1;j<bound;j++) if (ids[j].resource && ids[j].storage==0) {
            uint32_t t=ids[ids[j].type].element;if (ids[t].kind==27) t=ids[t].element;
            if (t!=a[0]) continue;
            if (a[2]==5) caps[a[6]==2?7:6]=1;
            else caps[a[6]==2?4:2]=1;
        }
    }
    for (uint64_t i=5;i<n;i+=w[i]>>16) {
        uint32_t size=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if (op==59 && size>=4 && a[1]<bound && ids[a[1]].resource) {
            Id *v=ids+a[1];E(&body,29,v->array,ids[v->type].element);
            E(&body,32,v->pointer,v->storage,v->array);
            E(&body,59,v->pointer,a[1],a[2]);continue;
        }
        // Resource roots can be loaded directly (images), or used as the base
        // of native buffer access chains. Select the array element first, then
        // retain the original instruction and every original field/index.
        uint32_t operand=UINT32_MAX;
        if ((op==61 || op==65 || op==66 || op==68 || op==83) && size>=4) operand=2;
        if (operand!=UINT32_MAX && a[operand]<bound && ids[a[operand]].resource) {
            uint32_t root=a[operand],index=next++,selected=next++;
            E(&body,61,u,index,selector);E(&body,65,ids[root].type,selected,root,index);
            nonuniform(&decorations,index);nonuniform(&decorations,selected);
            size_t at=body.n;append(&body,w+i,size);
            if (body.failed) { why=RT_RESOURCE_TABLE_MEMORY;goto fail; }
            body.p[at+1+operand]=selected;
            if (size>=3 && a[1]<bound) { ids[a[1]].derived=1;nonuniform(&decorations,a[1]); }
            continue;
        }
        if (operand!=UINT32_MAX && a[operand]<bound && ids[a[operand]].derived && a[1]<bound) {
            ids[a[1]].derived=1;nonuniform(&decorations,a[1]);
        }
        if (((op==86 && size==5 && ((a[2]<bound && ids[a[2]].derived) || (a[3]<bound && ids[a[3]].derived))) ||
             (op==100 && size==4 && a[2]<bound && ids[a[2]].derived)) && a[1]<bound) {
            ids[a[1]].derived=1;nonuniform(&decorations,a[1]);
        }
        append(&body,w+i,size);
    }
    append(&out,w,5);int capabilities=0,extension=0,decos=0;
    for (size_t i=0;i<body.n;i+=body.p[i]>>16) {
        uint32_t op=body.p[i]&65535,size=body.p[i]>>16;
        if (resources && !capabilities && op!=17) {
            E(&out,17,5301);E(&out,17,5302);
            for (unsigned c=1;c<8;c++) if (caps[c]) E(&out,17,5305+c);
            capabilities=1;
        }
        if (resources && !extension && op!=17 && op!=10) {
            const char name[]="SPV_EXT_descriptor_indexing";uint32_t data[8]={0};memcpy(data,name,sizeof name);
            emit(&out,10,data,(sizeof name+3)/4);extension=1;
        }
        if (!decos && op>=19 && op<=39) { append(&out,decorations.p,decorations.n);decos=1; }
        append(&out,body.p+i,size);
    }
    if (body.failed || out.failed || decorations.failed) { why=RT_RESOURCE_TABLE_MEMORY;goto fail; }
    out.p[3]=next;*output_count=out.n;if (reason) *reason=RT_RESOURCE_TABLE_OK;
    free(ids);free(body.p);free(decorations.p);return out.p;
fail:
    free(ids);free(body.p);free(decorations.p);free(out.p);if (reason) *reason=why;return NULL;
}

uint32_t *rt_resource_table_flatten(const uint32_t *w,uint64_t n,
    const RtResourceRebind *map,uint32_t mappings,uint32_t stride,
    uint64_t *output_count,uint32_t *reason) {
    Words body={0},declarations={0},decorations={0},out={0};Id *ids=NULL;
    if(reason)*reason=RT_RESOURCE_TABLE_INVALID;
    if(!w || n<5 || n>SIZE_MAX/4 || w[0]!=0x07230203 || !w[3] || !output_count || !stride ||
        w[3]>UINT32_MAX/16 || n>UINT32_MAX/16 || (mappings && !map))return NULL;
    uint32_t bound=w[3],next=bound,u=0;
    ids=calloc(bound,sizeof *ids);if(!ids)goto fail_flat;
    for(uint32_t i=0;i<bound;i++)ids[i].set=ids[i].binding=UINT32_MAX;
    for(uint64_t i=5;i<n;) {
        uint32_t size=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if(!size || size>n-i)goto fail_flat;
        if(op==21 && size==4 && a[1]==32 && !a[2])u=a[0];
        if(op==71 && size==4 && a[0]<bound) {
            if(a[1]==34)ids[a[0]].set=a[2];
            if(a[1]==33)ids[a[0]].binding=a[2];
        }
        i+=size;
    }
    if(!u)goto fail_flat;
    for(uint32_t i=0;i<mappings;i++)if(map[i].set!=0 || map[i].new_set!=0 || map[i].binding>=stride)goto fail_flat;
    uint32_t array=next++,structure=next++,pointer=next++,scalar_pointer=next++,table=next++,zero=next++,pitch=next++;
    E(&decorations,71,array,6,4);E(&decorations,71,structure,2);E(&decorations,72,structure,0,35,0);
    E(&decorations,71,table,34,1);E(&decorations,71,table,33,0);E(&decorations,71,table,24);
    E(&declarations,29,array,u);E(&declarations,30,structure,array);
    E(&declarations,32,pointer,12,structure);E(&declarations,32,scalar_pointer,12,u);
    E(&declarations,59,pointer,table,12);E(&declarations,43,u,zero,0);E(&declarations,43,u,pitch,stride);
    for(uint32_t id=1;id<bound;id++)if(ids[id].set!=UINT32_MAX && ids[id].set!=2) {
        if(ids[id].set!=0)goto fail_flat;
        uint32_t j=0;while(j<mappings && map[j].binding!=ids[id].binding)j++;
        if(j==mappings)goto fail_flat;
        ids[id].resource=1;ids[id].element=map[j].new_binding;ids[id].array=next++;
        E(&declarations,43,u,ids[id].array,ids[id].binding);
    }
    for(uint64_t i=5;i<n;i+=w[i]>>16) {
        uint32_t size=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if(op==71 && size==4 && a[0]<bound && ids[a[0]].resource && a[1]==33) {
            E(&body,71,a[0],33,ids[a[0]].element);continue;
        }
        if((op==65 || op==66) && size>=5 && a[2]<bound && ids[a[2]].resource) {
            uint32_t mul=next++,offset=next++,location=next++,index=next++;
            E(&body,132,u,mul,a[3],pitch);E(&body,128,u,offset,mul,ids[a[2]].array);
            E(&body,65,scalar_pointer,location,table,zero,offset);E(&body,61,u,index,location);
            nonuniform(&decorations,index);
            size_t at=body.n;append(&body,w+i,size);if(body.failed)goto fail_flat;
            body.p[at+4]=index;continue;
        }
        // Vulkan 1.2+ modules list every used global in the entry interface.
        if(op==15 && w[1]>=0x00010400) {
            uint32_t head=(size+1u)*65536u+op;append(&body,&head,1);append(&body,a,size-1);append(&body,&table,1);continue;
        }
        append(&body,w+i,size);
    }
    append(&out,w,5);int dec=0,decl=0;
    for(size_t i=0;i<body.n;i+=body.p[i]>>16) {
        uint32_t size=body.p[i]>>16,op=body.p[i]&65535;
        if(!dec && op>=19 && op<=39){append(&out,decorations.p,decorations.n);dec=1;}
        if(!decl && op==54){append(&out,declarations.p,declarations.n);decl=1;}
        append(&out,body.p+i,size);
    }
    if(!dec || !decl || out.failed || body.failed || decorations.failed || declarations.failed)goto fail_flat;
    out.p[3]=next;*output_count=out.n;if(reason)*reason=RT_RESOURCE_TABLE_OK;
    free(ids);free(body.p);free(declarations.p);free(decorations.p);return out.p;
fail_flat:free(ids);free(body.p);free(declarations.p);free(decorations.p);free(out.p);return NULL;
}

uint32_t *rt_resource_table_library(const uint32_t *w,uint64_t n,int definition,
    uint64_t *output_count,uint32_t *reason) {
    if (reason) *reason=RT_RESOURCE_TABLE_INVALID;
    if (!w || !output_count || n<5 || n>SIZE_MAX/4 || w[0]!=0x07230203 || w[3]>UINT32_MAX-2) return NULL;
    uint32_t u=0;int linkage=0;
    for (uint64_t i=5;i<n;) {
        uint32_t size=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if (!size || size>n-i) return NULL;
        if (op==21 && size==4 && a[1]==32 && a[2]==0) u=a[0];
        if (op==17 && size==2 && a[0]==5) linkage=1;
        i+=size;
    }
    if (!u || !linkage) return NULL;
    uint32_t pointer=w[3],selector=pointer+1;
    Words out={0};append(&out,w,5);int decorated=0,declared=0;
    for (uint64_t i=5;i<n;i+=w[i]>>16) {
        uint32_t op=w[i]&65535,size=w[i]>>16;
        if (!decorated && op>=19 && op<=39) {
            const char name[]="rt_resource_index";uint32_t args[8]={selector,41};
            memcpy(args+2,name,sizeof name);args[7]=definition?0:1;
            emit(&out,71,args,8);decorated=1;
        }
        if (!declared && op==54) {
            E(&out,32,pointer,6,u);E(&out,59,pointer,selector,6);declared=1;
        }
        append(&out,w+i,size);
    }
    if (!decorated || !declared || out.failed) { free(out.p);return NULL; }
    out.p[3]=selector+1;
    uint32_t *result=rt_resource_table_patch(out.p,out.n,selector,output_count,reason);
    free(out.p);return result;
}

extern uint32_t *rt_material_shader_table_base(const uint32_t*,uint64_t,uint64_t*,RtMaterialInterface*,uint32_t*,uint32_t*,uint32_t);
uint32_t *rt_material_colour_table_rows_patch(const uint32_t *words,uint64_t count,uint64_t *output_count,
    RtMaterialInterface *face,uint32_t *reason,uint32_t rows) {
    uint64_t n;uint32_t selector;
    uint32_t *base=rt_material_shader_table_base(words,count,&n,face,reason,&selector,rows);
    if (!base) return NULL;
    uint32_t *result=rt_resource_table_patch(base,n,selector,output_count,reason);free(base);return result;
}

uint32_t *rt_material_colour_table_patch(const uint32_t *words,uint64_t count,uint64_t *output_count,
    RtMaterialInterface *face,uint32_t *reason) {
    return rt_material_colour_table_rows_patch(words,count,output_count,face,reason,128);
}
