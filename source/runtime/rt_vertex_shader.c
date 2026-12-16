#include "rt_vertex_shader.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
typedef struct { uint32_t *w;size_t n,capacity;int failed; } Words;
typedef struct { uint32_t type,element,components,width,kind,storage,location,component,builtin,interpolation,global,kill_target,kill,phi,root,buffer_block; } Id;
static void append(Words *b,const uint32_t *p,size_t n) {
    if (!n) return;
    if (b->failed || n>SIZE_MAX/4-b->n) { b->failed=1;return; }
    if (b->n+n>b->capacity) {
        size_t capacity=b->capacity?b->capacity:256;
        while (capacity<b->n+n) { if (capacity>SIZE_MAX/8) { capacity=b->n+n;break; }capacity*=2; }
        uint32_t *w=realloc(b->w,capacity*4);if (!w) { b->failed=1;return; }b->w=w;b->capacity=capacity;
    }
    memcpy(b->w+b->n,p,n*4);b->n+=n;
}
static void emit(Words *b,uint32_t op,const uint32_t *args,size_t n) {
    uint32_t first=(uint32_t)((n+1)<<16)|op;append(b,&first,1);append(b,args,n);
}
#define E(b,op,...) do { const uint32_t args_[]={__VA_ARGS__};emit(b,op,args_,sizeof args_/4); } while (0)
static uint32_t fresh(uint32_t *next) { if (*next==UINT32_MAX) return 0;return (*next)++; }
static void require_condition(Words *body,uint32_t *next,uint32_t condition) {
    uint32_t resume=fresh(next),stop=fresh(next);
    E(body,247,resume,0);E(body,250,condition,resume,stop);
    E(body,248,stop);emit(body,253,NULL,0);E(body,248,resume);
}
static uint32_t scalar_type(Id *ids,uint32_t bound,uint32_t kind) {
    for (uint32_t i=1;i<bound;i++) if (ids[i].width==32 && ids[i].components==1 && ids[i].kind==kind) return i;
    return 0;
}
static uint32_t vector_type(Id *ids,uint32_t bound,uint32_t element,uint32_t count) {
    for (uint32_t i=1;i<bound;i++) if (ids[i].element==element && ids[i].components==count) return i;
    return 0;
}
static void export_symbol(Words *out,uint32_t id,const char *name) {
    uint32_t args[20]={id,41};size_t bytes=strlen(name)+1,words=(bytes+3)/4;
    if (words>17) { out->failed=1;return; }
    memcpy(args+2,name,bytes);args[2+words]=0;emit(out,71,args,3+words);
}
static uint32_t *patch(const uint32_t *w,uint64_t n,uint64_t *out,RtVertexInterface *face,uint32_t *reason,int library,int preparation) {
    Words declarations={0},decorations={0},body={0},result={0};Id *ids=NULL;
    uint32_t why=RT_MATERIAL_SHADER_INVALID,entry=0,void_type=0,function_type=0,boolean=0;
    uint32_t block=0,member=0,position=0,position_type=0;int in_function=0;
    if (reason) *reason=why;
    if (!w || !out || !face || n<5 || w[0]!=0x07230203 || !w[3] || w[3]>UINT32_MAX-16384 ||
        (uint64_t)w[3]>SIZE_MAX/sizeof(Id) || n>SIZE_MAX/4) return NULL;
    memset(face,0,sizeof *face);memset(face->input_type,0xff,sizeof face->input_type);memset(face->output_type,0xff,sizeof face->output_type);
    ids=calloc(w[3],sizeof *ids);if (!ids) { why=RT_MATERIAL_SHADER_MEMORY;goto fail; }
    for (uint32_t i=0;i<w[3];i++) ids[i].location=ids[i].builtin=UINT32_MAX;
    for (uint64_t i=5;i<n;) {
        uint32_t len=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if (!len || len>n-i) goto fail;
        if (op==15) { if (len<4 || a[0]!=0 || entry) goto fail;entry=a[1]; }
        if (op==54) in_function=1;
        if (op==19 && len==2) void_type=a[0];
        if (op==20 && len==2) boolean=a[0];
        if (op==33 && len==3 && a[1]==void_type) function_type=a[0];
        if ((op==21 || op==22) && len>=(op==21?4u:3u) && a[0]<w[3]) {
            ids[a[0]].width=a[1];ids[a[0]].components=1;ids[a[0]].kind=op==22?0:a[2]?1:2;
        }
        if (op==23 && len==4 && a[0]<w[3]) { ids[a[0]].element=a[1];ids[a[0]].components=a[2]; }
        if (op==32 && len==4 && a[0]<w[3]) { ids[a[0]].storage=a[1];ids[a[0]].element=a[2]; }
        if (op==59 && len>=4 && a[1]<w[3]) { ids[a[1]].type=a[0];ids[a[1]].storage=a[2];ids[a[1]].global=!in_function;ids[a[1]].root=a[1]; }
        // Track pointer-producing instructions even when their alias cannot be
        // proven. A selected, returned or loaded pointer is not a local store.
        if ((op==55 || op==57 || op==61 || (op>=120 && op<=124) || op==169 || op==245) && len>=3 && a[1]<w[3])
            ids[a[1]].type=a[0];
        if ((op==65 || op==66 || op==67 || op==70 || op==83) && len>=4 && a[1]<w[3] && a[2]<w[3]) {
            ids[a[1]].type=a[0];ids[a[1]].root=ids[a[2]].root;
        }
        if ((op==62 || op==63 || op==64) && len>=3 && a[0]<w[3]) {
            uint32_t pointer=ids[a[0]].type;
            uint32_t root=ids[a[0]].root,root_type=root<w[3]?ids[root].type:0;
            uint32_t structure=root_type<w[3]?ids[root_type].element:0;
            int owned=preparation && root && root<w[3] && ids[root].global &&
                (ids[root].storage==12 || (ids[root].storage==2 && structure<w[3] && ids[structure].buffer_block));
            if (pointer && pointer<w[3] && (((ids[pointer].storage==2 || ids[pointer].storage==12) && !owned) || ids[pointer].storage==5349)) {
                why=RT_MATERIAL_SHADER_SIDE_EFFECT;goto fail;
            }
        }
        if (op==71 && len>=3 && a[0]<w[3]) {
            if (a[1]==3) ids[a[0]].buffer_block=1;
            if (len==4 && a[1]==30) ids[a[0]].location=a[2];
            if (len==4 && a[1]==31) ids[a[0]].component=a[2];
            if (len==4 && a[1]==11) ids[a[0]].builtin=a[2];
            if (a[1]==34 && len==4 && a[2]>=2) { why=RT_MATERIAL_SHADER_IO;goto fail; }
            if (a[1]==36 || a[1]==37) { why=RT_MATERIAL_SHADER_IO;goto fail; }
        }
        if (op==72 && len==5 && a[2]==11 && a[3]==0) { if (block) goto fail;block=a[0];member=a[1]; }
        if (op==99 || (op>=227 && op<=242) || op==5364 || op==5365) { why=RT_MATERIAL_SHADER_SIDE_EFFECT;goto fail; }
        i+=len;
    }
    if (!entry || !void_type || !function_type) goto fail;
    why=RT_MATERIAL_SHADER_IO;
    for (uint64_t i=5;i<n;i+=w[i]>>16) if ((w[i]&65535)==30 && w[i+1]==block) {
        uint32_t len=w[i]>>16;if (member>=len-2) goto fail;position_type=w[i+2+member];
    }
    for (uint32_t i=1;i<w[3];i++) if (ids[i].global && (ids[i].storage==1 || ids[i].storage==3)) {
        Id *v=ids+i;if (v->type>=w[3] || ids[v->type].element>=w[3]) goto fail;
        uint32_t type=ids[v->type].element;
        if (v->storage==3 && block && type==block) { if (position) goto fail;position=i;continue; }
        Id *t=ids+type;uint32_t scalar=t->components==1?type:t->element;
        if (scalar>=w[3] || ids[scalar].width!=32) goto fail;
        if (v->builtin!=UINT32_MAX) {
            // Point size is raster output only. Preparation kernels use point
            // draws for one invocation per record; compute never consumes it.
            if (v->storage==3 && v->builtin==1 && t->components==1 && !ids[scalar].kind) continue;
            if (v->storage==3 && v->builtin==0 && t->components==4 && !ids[scalar].kind) {
                if (position) goto fail;position=i;position_type=type;continue;
            }
            if (v->storage!=1 || t->components!=1 || !ids[scalar].kind ||
                !(v->builtin==5 || v->builtin==6 || v->builtin==42 || v->builtin==43 ||
                  v->builtin==4424 || v->builtin==4425 || v->builtin==4426)) goto fail;
        } else {
            if (!t->components || t->components>4 || v->component>4-t->components || v->location>=32) goto fail;
            uint32_t (*types)[4]=v->storage==1?face->input_type:face->output_type;
            for (unsigned k=0;k<t->components;k++) {
                if (types[v->location][v->component+k]!=UINT32_MAX) goto fail;
                types[v->location][v->component+k]=ids[scalar].kind;
            }
            if (v->storage==1) face->input_mask|=1u<<v->location;else face->output_mask|=1u<<v->location;
        }
    }
    if (!position || !position_type || position_type>=w[3] || ids[position_type].components!=4 ||
        ids[position_type].element>=w[3] || ids[ids[position_type].element].width!=32 || ids[ids[position_type].element].kind || member>=34) goto fail;
    uint32_t next=w[3],u=scalar_type(ids,w[3],2),v4,v3;
    if (!u) { u=fresh(&next);E(&declarations,21,u,32,0); }
    v4=vector_type(ids,w[3],u,4);if (!v4) { v4=fresh(&next);E(&declarations,23,v4,u,4); }
    v3=vector_type(ids,w[3],u,3);if (!v3) { v3=fresh(&next);E(&declarations,23,v3,u,3); }
    uint32_t constants[35];for (unsigned i=0;i<35;i++) { constants[i]=fresh(&next);E(&declarations,43,u,constants[i],i); }
    uint32_t input=fresh(&next),output=fresh(&next),group=fresh(&next),wrapper=fresh(&next),zeros=fresh(&next);
    E(&declarations,46,v4,zeros);
    for (unsigned k=0;k<2;k++) {
        uint32_t array=fresh(&next),runtime=fresh(&next),structure=fresh(&next),pointer=fresh(&next);
        E(&declarations,28,array,v4,constants[k?33:34]);
        if (library) {
            E(&declarations,32,pointer,6,array);E(&declarations,59,pointer,k?output:input,6);
            export_symbol(&decorations,k?output:input,k?"rt_vertex_outputs":"rt_vertex_inputs");
            continue;
        }
        E(&declarations,29,runtime,array);
        E(&declarations,30,structure,runtime);E(&declarations,32,pointer,12,structure);
        E(&declarations,59,pointer,k?output:input,12);
        E(&decorations,71,array,6,16);E(&decorations,71,runtime,6,k?528:544);
        E(&decorations,71,structure,2);E(&decorations,72,structure,0,35,0);
        E(&decorations,71,k?output:input,34,2);E(&decorations,71,k?output:input,33,k);
        E(&decorations,71,k?output:input,k?25:24);
    }
    uint32_t batches=fresh(&next),push=fresh(&next),commands_array=fresh(&next),commands_struct=fresh(&next),commands_pointer=fresh(&next);
    E(&declarations,29,commands_array,u);E(&declarations,30,commands_struct,commands_array);
    E(&declarations,32,commands_pointer,12,commands_struct);E(&declarations,59,commands_pointer,batches,12);
    E(&decorations,71,commands_array,6,4);E(&decorations,71,commands_struct,2);E(&decorations,72,commands_struct,0,35,0);
    E(&decorations,71,batches,34,2);E(&decorations,71,batches,33,2);E(&decorations,71,batches,24);
    uint32_t push_struct=fresh(&next),push_pointer=fresh(&next),push_uint=fresh(&next);
    if (!boolean) { boolean=fresh(&next);E(&declarations,20,boolean); }
    E(&declarations,30,push_struct,u,u);E(&declarations,32,push_pointer,9,push_struct);E(&declarations,32,push_uint,9,u);
    E(&declarations,59,push_pointer,push,9);E(&decorations,71,push_struct,2);
    E(&decorations,72,push_struct,0,35,0);E(&decorations,72,push_struct,1,35,4);
    uint32_t ptr_input=fresh(&next),ptr_uint=fresh(&next),ptr_vec=fresh(&next),ptr_position=fresh(&next);
    E(&declarations,32,ptr_input,1,v3);E(&declarations,59,ptr_input,group,1);E(&decorations,71,group,11,preparation?26:28);
    E(&declarations,32,ptr_uint,library?6:12,u);E(&declarations,32,ptr_vec,library?6:12,v4);E(&declarations,32,ptr_position,6,position_type);
    E(&body,54,void_type,wrapper,0,function_type);uint32_t label=fresh(&next);E(&body,248,label);
    uint32_t g=fresh(&next),gx=fresh(&next),index=fresh(&next);
    if (!library) {
    E(&body,61,v3,g,group);E(&body,81,u,gx,g,0);
    uint32_t batch_ptr=fresh(&next),batch=fresh(&next),mode_ptr=fresh(&next),mode=fresh(&next),enabled=fresh(&next);
    E(&body,65,push_uint,batch_ptr,push,constants[0]);E(&body,61,u,batch,batch_ptr);
    E(&body,65,push_uint,mode_ptr,push,constants[1]);E(&body,61,u,mode,mode_ptr);E(&body,171,boolean,enabled,mode,constants[0]);
    uint32_t command_count=fresh(&next),batch_count=fresh(&next),batch_valid=fresh(&next),direct_mode=fresh(&next),command_valid=fresh(&next);
    E(&body,68,u,command_count,batches,0);E(&body,134,u,batch_count,command_count,constants[4]);
    E(&body,176,boolean,batch_valid,batch,batch_count);E(&body,168,boolean,direct_mode,enabled);
    E(&body,166,boolean,command_valid,direct_mode,batch_valid);require_condition(&body,&next,command_valid);
    uint32_t indirect=fresh(&next),direct=fresh(&next),merged=fresh(&next),command=fresh(&next),first_word=fresh(&next),first_ptr=fresh(&next),first=fresh(&next),selected=fresh(&next);
    E(&body,247,merged,0);E(&body,250,enabled,indirect,direct);E(&body,248,indirect);
    E(&body,132,u,command,batch,constants[4]);E(&body,128,u,first_word,command,constants[3]);
    E(&body,65,ptr_uint,first_ptr,batches,constants[0],first_word);E(&body,61,u,first,first_ptr);
    uint32_t count_ptr=fresh(&next),count=fresh(&next),within=fresh(&next),valid_invocation=fresh(&next),true_constant=fresh(&next);
    E(&declarations,41,boolean,true_constant);
    E(&body,65,ptr_uint,count_ptr,batches,constants[0],command);E(&body,61,u,count,count_ptr);
    E(&body,176,boolean,within,gx,count);E(&body,249,merged);
    E(&body,248,direct);E(&body,249,merged);E(&body,248,merged);
    E(&body,245,u,selected,first,indirect,constants[0],direct);
    E(&body,245,boolean,valid_invocation,within,indirect,true_constant,direct);require_condition(&body,&next,valid_invocation);
    for(unsigned k=0;k<2;k++) {
        uint32_t capacity=fresh(&next),prefix_valid=fresh(&next),remaining=fresh(&next),valid=fresh(&next);
        E(&body,68,u,capacity,k?output:input,0);E(&body,178,boolean,prefix_valid,selected,capacity);
        require_condition(&body,&next,prefix_valid);E(&body,130,u,remaining,capacity,selected);
        E(&body,176,boolean,valid,gx,remaining);require_condition(&body,&next,valid);
    }
    E(&body,128,u,index,gx,selected);
    }
    for (unsigned k=0;k<33;k++) { uint32_t ptr=fresh(&next);
        if (library) E(&body,65,ptr_vec,ptr,output,constants[k]);
        else E(&body,65,ptr_vec,ptr,output,constants[0],index,constants[k]);E(&body,62,ptr,zeros); }
    uint32_t invalid_ptr=fresh(&next),invalid=fresh(&next),valid=fresh(&next);
    uint32_t evaluate=fresh(&next),finished=fresh(&next);
    if (library) E(&body,65,ptr_uint,invalid_ptr,input,constants[33],constants[3]);
    else E(&body,65,ptr_uint,invalid_ptr,input,constants[0],index,constants[33],constants[3]);
    E(&body,61,u,invalid,invalid_ptr);E(&body,170,boolean,valid,invalid,constants[0]);
    E(&body,247,finished,0);E(&body,250,valid,evaluate,finished);E(&body,248,evaluate);
    for (uint32_t i=1;i<w[3];i++) if (ids[i].global && (ids[i].storage==1 || ids[i].storage==3)) {
        Id *v=ids+i;uint32_t type=ids[v->type].element;Id *t=ids+type;
        if (v->storage==3) { uint32_t zero=fresh(&next);E(&declarations,46,type,zero);E(&body,62,i,zero);continue; }
        unsigned location=v->location,component=v->component;
        if (v->builtin!=UINT32_MAX) {
            location=v->builtin==4426?33:32;
            component=(v->builtin==6 || v->builtin==43)?1:v->builtin==4424?2:v->builtin==4425?3:0;
        }
        uint32_t components[4],scalar=t->components==1?type:t->element;
        for (unsigned k=0;k<t->components;k++) {
            uint32_t ptr=fresh(&next),bits=fresh(&next);
            if (library) E(&body,65,ptr_uint,ptr,input,constants[location],constants[component+k]);
            else E(&body,65,ptr_uint,ptr,input,constants[0],index,constants[location],constants[component+k]);E(&body,61,u,bits,ptr);
            components[k]=bits;if (scalar!=u) { components[k]=fresh(&next);E(&body,124,scalar,components[k],bits); }
        }
        uint32_t value=components[0];if (t->components>1) {
            value=fresh(&next);uint32_t args[6]={type,value};memcpy(args+2,components,t->components*4);emit(&body,80,args,2+t->components);
        }
        E(&body,62,i,value);
    }
    uint32_t called=fresh(&next);E(&body,57,void_type,called,entry);
    for (uint32_t i=1;i<w[3];i++) if (ids[i].global && ids[i].storage==3) {
        Id *v=ids+i;uint32_t type=ids[v->type].element,source=i;
        if (v->builtin==1) continue;
        if (i==position && block) { type=position_type;source=fresh(&next);E(&body,65,ptr_position,source,i,constants[member]); }
        Id *t=ids+type;uint32_t value=fresh(&next);E(&body,61,type,value,source);
        for (unsigned k=0;k<t->components;k++) {
            uint32_t scalar=t->components==1?type:t->element,component=value;
            if (t->components>1) { component=fresh(&next);E(&body,81,scalar,component,value,k); }
            if (scalar!=u) { uint32_t bits=fresh(&next);E(&body,124,u,bits,component);component=bits; }
            uint32_t ptr=fresh(&next);
            if (library) E(&body,65,ptr_uint,ptr,output,constants[i==position?32:v->location],constants[i==position?k:v->component+k]);
            else E(&body,65,ptr_uint,ptr,output,constants[0],index,constants[i==position?32:v->location],constants[i==position?k:v->component+k]);E(&body,62,ptr,component);
        }
    }
    E(&body,249,finished);E(&body,248,finished);emit(&body,253,NULL,0);emit(&body,56,NULL,0);
    append(&result,w,5);int deco=0,types=0;
    if (library) { E(&result,17,5);export_symbol(&decorations,wrapper,"rt_evaluate_vertex"); }
    for (uint64_t i=5;i<n;) {
        uint32_t len=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if (!deco && op>=19 && op<=39) { append(&result,decorations.w,decorations.n);deco=1; }
        if (!types && op==54) { append(&result,declarations.w,declarations.n);types=1; }
        if (op==15) {
            if (library) { i+=len;continue; }
            Words args={0};uint32_t head[]={5,wrapper,0x6e69616d,0};append(&args,head,4);
            if (w[1]>=0x00010400) {
                for (uint32_t id=1;id<w[3];id++) if (ids[id].global) append(&args,&id,1);
                uint32_t resources[]={input,output,batches,push};append(&args,resources,4);
            }
            append(&args,&group,1);emit(&result,15,args.w,args.n);if (args.failed) result.failed=1;free(args.w);
            E(&result,16,wrapper,17,preparation?1:64,1,1);
        } else if (op==16 && a[0]==entry) {
            if (len==4 && a[1]>=4459 && a[1]<=4463) E(&result,16,wrapper,a[1],a[2]);
        } else if (op==71 && ((a[0]<w[3] && ids[a[0]].global && (ids[a[0]].storage==1 || ids[a[0]].storage==3) &&
            (a[1]==11 || (a[1]>=13 && a[1]<=18) || a[1]==30 || a[1]==31)) || (a[0]==block && a[1]==2))) {
        } else if (op==72 && a[0]==block && (a[2]==11 || a[2]==35 || (a[2]>=13 && a[2]<=18))) {
        } else {
            size_t at=result.n;append(&result,w+i,len);
            if (library && op==14) result.w[at+1]=5348;
            if (library && op==71 && len==4 && a[1]==34) result.w[at+3]=a[2]+3;
            if (op==32 && (a[1]==1 || a[1]==3)) result.w[at+2]=6;
            if (op==59 && (a[2]==1 || a[2]==3)) result.w[at+3]=6;
        }
        i+=len;
    }
    append(&result,body.w,body.n);
    if (result.failed || body.failed || declarations.failed || decorations.failed) { why=RT_MATERIAL_SHADER_MEMORY;goto fail; }
    if (result.w[1]<0x00010300) result.w[1]=0x00010300;
    result.w[3]=next;*out=result.n;if (reason) *reason=RT_MATERIAL_SHADER_OK;
    free(ids);free(declarations.w);free(decorations.w);free(body.w);return result.w;
fail:
    free(ids);free(declarations.w);free(decorations.w);free(body.w);free(result.w);
    if (face) memset(face,0,sizeof *face);if (reason) *reason=why;return NULL;
}
uint32_t *rt_vertex_shader_patch(const uint32_t *w,uint64_t n,uint64_t *out,RtVertexInterface *face,uint32_t *reason) {
    return patch(w,n,out,face,reason,0,0);
}
uint32_t *rt_vertex_shader_library(const uint32_t *w,uint64_t n,uint64_t *out,RtVertexInterface *face,uint32_t *reason) {
    return patch(w,n,out,face,reason,1,0);
}
uint32_t *rt_vertex_preparation_patch(const uint32_t *w,uint64_t n,uint64_t *out,RtVertexInterface *face,uint32_t *reason) {
    return patch(w,n,out,face,reason,0,1);
}
