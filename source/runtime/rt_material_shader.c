#include "rt_material_shader.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
typedef struct { uint32_t *w;size_t n,capacity;int failed; } Words;
typedef struct {
    uint32_t type,element,components,width,kind,storage,location,component,builtin,interpolation,global,kill_target,kill,phi;
    uint32_t zero,literal,literal_known,root,offset;
} Id;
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
static void string_op(Words *b,uint32_t op,const char *s) {
    uint32_t data[32]={0};size_t n=strlen(s)+1;if (n>sizeof data) { b->failed=1;return; }
    memcpy(data,s,n);emit(b,op,data,(n+3)/4);
}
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
static void output_zero(const uint32_t *w,uint64_t n,Id *ids,RtMaterialInterface *face) {
    uint32_t bound=w[3];
    for (uint32_t i=0;i<8;i++) face->output_zero[i]=15;
    // Only literal, component selection and bit-preserving operations prove
    // zero. Textures, uniforms, arithmetic and unresolved aliases stay unknown.
    // This is an all-writes proof, not a sample of one material or frame.
    for (uint64_t i=5;i<n;i+=w[i]>>16) {
        uint32_t len=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        // These instructions have Result Type / Result ID operands. Do not
        // interpret decorations or control-flow operands as type declarations.
        if ((op==12 || (op>=41 && op<=52) || op==55 || op==57 || op==59 || op==61 ||
             (op>=65 && op<=70) || (op>=77 && op<=84) || (op>=86 && op<=98) ||
             (op>=100 && op<=107) || (op>=109 && op<=215) || op==245) &&
            len>=3 && a[0]<bound && a[1]<bound) ids[a[1]].type=a[0];
        if (op==59 && len>=4 && a[1]<bound && a[2]==3) ids[a[1]].root=a[1];
        if (op==43 && len==4 && a[1]<bound) {
            ids[a[1]].literal=a[2];ids[a[1]].literal_known=1;ids[a[1]].zero=a[2]==0;
        }
        if ((op==46 || op==42) && len==3 && a[1]<bound) ids[a[1]].zero=15;
        if ((op==44 || op==80) && len>=4 && a[1]<bound) {
            uint32_t mask=0,at=0;
            for (uint32_t k=2;k<len-1;k++) {
                if (a[k]>=bound || ids[a[k]].type>=bound) { mask=0;break; }
                uint32_t count=ids[ids[a[k]].type].components;
                if (!count || count>4 || at>4-count) { mask=0;break; }
                mask|=(ids[a[k]].zero&((1u<<count)-1))<<at;at+=count;
            }
            ids[a[1]].zero=mask;
        }
        if ((op==83 || op==124) && len==4 && a[1]<bound && a[2]<bound) {
            uint32_t source=ids[a[2]].type,dest=a[0];
            if (source<bound && dest<bound && ids[source].components==ids[dest].components)
                ids[a[1]].zero=ids[a[2]].zero;
            if (op==83) {
                ids[a[1]].root=ids[a[2]].root;ids[a[1]].offset=ids[a[2]].offset;
                ids[a[1]].literal=ids[a[2]].literal;ids[a[1]].literal_known=ids[a[2]].literal_known;
            }
        }
        if (op==81 && len==5 && a[1]<bound && a[2]<bound && a[3]<4)
            ids[a[1]].zero=(ids[a[2]].zero>>a[3])&1;
        if (op==82 && len==6 && a[1]<bound && a[2]<bound && a[3]<bound && a[4]<4)
            ids[a[1]].zero=(ids[a[3]].zero&~(1u<<a[4]))|((ids[a[2]].zero&1)<<a[4]);
        if (op==79 && len>=6 && len<=9 && a[1]<bound && a[2]<bound && a[3]<bound && ids[a[2]].type<bound) {
            uint32_t first=ids[ids[a[2]].type].components,mask=0;
            if (first && first<=4) for (uint32_t k=4;k<len-1;k++) {
                uint32_t at=a[k],source=at<first?a[2]:a[3];if (at>=first) at-=first;
                if (at<4 && ((ids[source].zero>>at)&1)) mask|=1u<<(k-4);
            }
            ids[a[1]].zero=mask;
        }
        if ((op==65 || op==66) && len==5 && a[1]<bound && a[2]<bound && a[3]<bound &&
            ids[a[2]].root && ids[a[3]].literal_known && ids[a[3]].literal<4 && ids[a[2]].offset<4-ids[a[3]].literal) {
            ids[a[1]].root=ids[a[2]].root;ids[a[1]].offset=ids[a[2]].offset+ids[a[3]].literal;
        }
    }
    for (uint64_t i=5;i<n;i+=w[i]>>16) {
        uint32_t len=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if ((op!=62 && op!=63 && op!=64) || len<3 || a[0]>=bound) continue;
        uint32_t pointer=ids[a[0]].type;
        if (!pointer || pointer>=bound) {
            memset(face->output_zero,0,sizeof face->output_zero);return;
        }
        if (ids[pointer].storage!=3) continue;
        uint32_t root=ids[a[0]].root,type=ids[pointer].element;
        if (!root || root>=bound || type>=bound || ids[root].location>=8 || !ids[type].components ||
            ids[type].components>4 || ids[root].component+ids[a[0]].offset>4-ids[type].components) {
            memset(face->output_zero,0,sizeof face->output_zero);return;
        }
        uint32_t written=(1u<<ids[type].components)-1,zero=op==62 && a[1]<bound?ids[a[1]].zero:0;
        face->output_zero[ids[root].location]&=~((written&~zero)<<(ids[root].component+ids[a[0]].offset));
    }
}
static uint32_t *material_patch(const uint32_t *w,uint64_t n,uint64_t *out,RtMaterialInterface *face,uint32_t *reason,int packed,uint32_t *table_selector,uint32_t table_rows) {
    // Linked traversal evaluates eight quads inside one workgroup. Its native
    // inputs/outputs are shared scratch, not device-memory material queues.
    int shared_io=!packed;
    uint32_t why=RT_MATERIAL_SHADER_INVALID;
    Words declarations={0},decorations={0},body={0},result={0};Id *ids=NULL;
    if (reason) *reason=why;
    if (!w || !out || !face || n<5 || w[0]!=0x07230203 || !w[3] || w[3]>UINT32_MAX-16384 ||
        (uint64_t)w[3]>SIZE_MAX/sizeof(Id) || n>SIZE_MAX/4) return NULL;
    memset(face,0,sizeof *face);memset(face->input_type,0xff,sizeof face->input_type);
    ids=calloc(w[3],sizeof *ids);if (!ids) { why=RT_MATERIAL_SHADER_MEMORY;goto fail; }
    for (uint32_t i=0;i<w[3];i++) ids[i].location=ids[i].builtin=UINT32_MAX;
    uint32_t entry=0,void_type=0,bool_type=0,function_type=0,current_label=0,selection_merge=0;int in_function=0;
    for (uint64_t i=5;i<n;) {
        uint32_t len=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if (!len || len>n-i) goto fail;
        if (op==15) { if (len<4 || a[0]!=4 || entry) goto fail;entry=a[1]; }
        if (op==54) in_function=1;
        if (op==248 && len==2) { current_label=a[0];selection_merge=0; }
        if (op==247 && len==3) selection_merge=a[0];
        if (op==250 && len>=4 && selection_merge) {
            if (a[1]==selection_merge && a[2]<w[3]) ids[a[2]].kill_target=selection_merge;
            if (a[2]==selection_merge && a[1]<w[3]) ids[a[1]].kill_target=selection_merge;
        }
        if (op==245 && current_label<w[3]) ids[current_label].phi=1;
        if (op==252 || op==4416) {
            if (!current_label || current_label>=w[3] || !ids[current_label].kill_target) { why=RT_MATERIAL_SHADER_CONTROL_FLOW;goto fail; }
            ids[current_label].kill=1;
        }
        if (op==19 && len==2) void_type=a[0];
        if (op==20 && len==2) bool_type=a[0];
        if (op==33 && len==3 && a[1]==void_type) function_type=a[0];
        if ((op==21 || op==22) && len>=(op==21?4u:3u) && a[0]<w[3]) {
            ids[a[0]].width=a[1];ids[a[0]].components=1;ids[a[0]].kind=op==22?0:a[2]?1:2;
        }
        if (op==23 && len==4 && a[0]<w[3]) { ids[a[0]].element=a[1];ids[a[0]].components=a[2]; }
        if (op==32 && len==4 && a[0]<w[3]) { ids[a[0]].storage=a[1];ids[a[0]].element=a[2]; }
        if (op==59 && len>=4 && a[1]<w[3]) { ids[a[1]].type=a[0];ids[a[1]].storage=a[2];ids[a[1]].global=!in_function; }
        if ((op==65 || op==66 || op==67 || op==70 || op==83) && len>=4 && a[1]<w[3]) ids[a[1]].type=a[0];
        if ((op==62 || op==63 || op==64) && len>=3 && a[0]<w[3]) {
            uint32_t pointer=ids[a[0]].type;
            if (pointer && pointer<w[3] && (ids[pointer].storage==2 || ids[pointer].storage==12 || ids[pointer].storage==5349)) {
                why=RT_MATERIAL_SHADER_SIDE_EFFECT;goto fail;
            }
        }
        if (op==71 && len>=3 && a[0]<w[3]) {
            if (len==4 && a[1]==30) ids[a[0]].location=a[2];
            if (len==4 && a[1]==31) ids[a[0]].component=a[2];
            if (len==4 && a[1]==11) ids[a[0]].builtin=a[2];
            if (a[1]==14) ids[a[0]].interpolation|=1;
            if (a[1]==13) ids[a[0]].interpolation|=2;
            if (a[1]==34 && len==4 && a[2]>=2) { why=RT_MATERIAL_SHADER_IO;goto fail; }
        }
        // Material evaluation must not repeat writes into the game's resources.
        if (op==99 || (op>=227 && op<=242) || op==5364 || op==5365) { why=RT_MATERIAL_SHADER_SIDE_EFFECT;goto fail; }
        i+=len;
    }
    if (!entry || !void_type || !function_type) goto fail;
    for (uint32_t id=1;id<w[3];id++) if (ids[id].kill &&
        (ids[id].kill_target>=w[3] || ids[ids[id].kill_target].phi)) { why=RT_MATERIAL_SHADER_CONTROL_FLOW;goto fail; }
    why=RT_MATERIAL_SHADER_IO;
    for (uint32_t i=1;i<w[3];i++) if (ids[i].global && (ids[i].storage==1 || ids[i].storage==3)) {
        Id *v=ids+i;if (v->type>=w[3] || ids[v->type].element>=w[3]) goto fail;
        Id *t=ids+ids[v->type].element;uint32_t scalar=t->components==1?ids[v->type].element:t->element;
        if (scalar>=w[3]) goto fail;
        if (v->builtin!=UINT32_MAX) {
            if (v->storage!=1 || !((v->builtin==15 && t->components==4 && ids[scalar].width==32 && !ids[scalar].kind) ||
                ((v->builtin==17 || v->builtin==23) && ids[v->type].element==bool_type))) goto fail;
        } else {
            if (!t->components || t->components>4 || ids[scalar].width!=32 || v->component>4-t->components ||
                v->location>=(v->storage==1?32u:8u)) goto fail;
            if (v->storage==1) {
                for (unsigned k=0;k<t->components;k++) {
                    if (face->input_type[v->location][v->component+k]!=UINT32_MAX) goto fail;
                    face->input_type[v->location][v->component+k]=ids[scalar].kind;
                    face->interpolation[v->location][v->component+k]=v->interpolation;
                }
                face->input_mask|=1u<<v->location;
            } else face->output_mask|=1u<<v->location;
        }
    }
    output_zero(w,n,ids,face);
    uint32_t next=w[3],u=scalar_type(ids,w[3],2),v4,v3;
    if (!u) { u=fresh(&next);E(&declarations,21,u,32,0); }
    if (!bool_type) { bool_type=fresh(&next);E(&declarations,20,bool_type); }
    v4=vector_type(ids,w[3],u,4);if (!v4) { v4=fresh(&next);E(&declarations,23,v4,u,4); }
    v3=vector_type(ids,w[3],u,3);if (!v3) { v3=fresh(&next);E(&declarations,23,v3,u,3); }
    uint32_t constants[34];for (unsigned i=0;i<34;i++) { constants[i]=fresh(&next);E(&declarations,43,u,constants[i],i); }
    uint32_t c34=fresh(&next);E(&declarations,43,u,c34,34);
    uint32_t zeros=fresh(&next);E(&declarations,46,v4,zeros);
    uint32_t input=fresh(&next),output=fresh(&next),group=fresh(&next),local=fresh(&next),wrapper=fresh(&next);
    uint32_t killed=fresh(&next),private_uint=fresh(&next);
    E(&declarations,32,private_uint,6,u);E(&declarations,59,private_uint,killed,6);
    uint32_t resource=0;
    if (table_selector) { resource=fresh(&next);E(&declarations,59,private_uint,resource,6);*table_selector=resource; }
    uint32_t helper=0;
    for (uint32_t i=1;i<w[3];i++) if (ids[i].global && ids[i].storage==1 && ids[i].builtin==23) helper=i;
    if (!helper) {
        uint32_t pointer=fresh(&next);helper=fresh(&next);
        E(&declarations,32,pointer,6,bool_type);E(&declarations,59,pointer,helper,6);
    }
    uint32_t true_constant=fresh(&next);E(&declarations,41,bool_type,true_constant);
    for (unsigned k=0;k<2;k++) {
        uint32_t array=fresh(&next),runtime=fresh(&next),structure=fresh(&next),pointer=fresh(&next);
        E(&declarations,28,array,v4,k?constants[9]:c34);
        if (shared_io) E(&declarations,28,runtime,array,constants[32]);
        else E(&declarations,29,runtime,array);
        E(&declarations,30,structure,runtime);E(&declarations,32,pointer,shared_io?4:12,structure);
        E(&declarations,59,pointer,k?output:input,shared_io?4:12);
        if (!shared_io) {
            E(&decorations,71,array,6,16);E(&decorations,71,runtime,6,k?144:544);
            E(&decorations,71,structure,2);E(&decorations,72,structure,0,35,0);
        }
        E(&decorations,71,k?output:input,34,2);E(&decorations,71,k?output:input,33,k);
        E(&decorations,71,k?output:input,k?25:24); // NonReadable / NonWritable
    }
    uint32_t batches=fresh(&next),push=fresh(&next),commands_array=fresh(&next),commands_struct=fresh(&next),commands_pointer=fresh(&next);
    E(&declarations,29,commands_array,u);E(&declarations,30,commands_struct,commands_array);
    E(&declarations,32,commands_pointer,12,commands_struct);E(&declarations,59,commands_pointer,batches,12);
    E(&decorations,71,commands_array,6,4);E(&decorations,71,commands_struct,2);E(&decorations,72,commands_struct,0,35,0);
    E(&decorations,71,batches,34,2);E(&decorations,71,batches,33,2);E(&decorations,71,batches,24);
    uint32_t push_struct=fresh(&next),push_pointer=fresh(&next),push_uint=fresh(&next);
    E(&declarations,30,push_struct,u,u);E(&declarations,32,push_pointer,9,push_struct);E(&declarations,32,push_uint,9,u);
    E(&declarations,59,push_pointer,push,9);E(&decorations,71,push_struct,2);
    E(&decorations,72,push_struct,0,35,0);E(&decorations,72,push_struct,1,35,4);
    uint32_t ptr_input3=fresh(&next),ptr_input1=fresh(&next),ptr_uint=fresh(&next),ptr_vec=fresh(&next);
    E(&declarations,32,ptr_input3,1,v3);E(&declarations,59,ptr_input3,group,1);
    E(&declarations,32,ptr_input1,1,u);E(&declarations,59,ptr_input1,local,1);
    E(&declarations,32,ptr_uint,12,u);E(&declarations,32,ptr_vec,shared_io?4:12,v4);
    uint32_t ptr_io_uint=ptr_uint;
    if (shared_io) { ptr_io_uint=fresh(&next);E(&declarations,32,ptr_io_uint,4,u); }
    E(&decorations,71,group,11,26);E(&decorations,71,local,11,29);
    E(&body,54,void_type,wrapper,0,function_type);uint32_t label=fresh(&next);E(&body,248,label);
    E(&body,62,killed,constants[0]);
    uint32_t g=fresh(&next),gx=fresh(&next),lane=fresh(&next),base=fresh(&next),index=fresh(&next);
    E(&body,61,v3,g,group);
    if (packed) {
        // A 16x2 group contains eight independent 2x2 derivative quads. Each
        // quad has the same logical hit and lane order as the 2x2 library.
        uint32_t group_x=fresh(&next),linear=fresh(&next),row=fresh(&next),row_base=fresh(&next),x=fresh(&next);
        uint32_t quad=fresh(&next),quad_x=fresh(&next),lane_x=fresh(&next),lane_y=fresh(&next),group_base=fresh(&next);
        E(&body,81,u,group_x,g,0);E(&body,61,u,linear,local);
        E(&body,134,u,row,linear,constants[16]);E(&body,132,u,row_base,row,constants[16]);
        E(&body,130,u,x,linear,row_base);E(&body,134,u,quad,x,constants[2]);
        E(&body,132,u,quad_x,quad,constants[2]);E(&body,130,u,lane_x,x,quad_x);
        E(&body,132,u,lane_y,row,constants[2]);E(&body,128,u,lane,lane_x,lane_y);
        E(&body,132,u,group_base,group_x,constants[8]);E(&body,128,u,gx,group_base,quad);
    } else { E(&body,81,u,gx,g,0);E(&body,61,u,lane,local); }
    uint32_t selected=fresh(&next),hit=fresh(&next),command_count=fresh(&next);
    if (shared_io) {
        E(&body,83,u,selected,constants[0]);
    } else {
    uint32_t batch_ptr=fresh(&next),batch=fresh(&next),mode_ptr=fresh(&next),mode=fresh(&next),enabled=fresh(&next);
    E(&body,65,push_uint,batch_ptr,push,constants[0]);E(&body,61,u,batch,batch_ptr);
    E(&body,65,push_uint,mode_ptr,push,constants[1]);E(&body,61,u,mode,mode_ptr);E(&body,171,bool_type,enabled,mode,constants[0]);
    // Indirect counts and prefixes are GPU-produced. Validate before reading
    // commands, multiplying a hit index, or touching either runtime array.
    uint32_t batch_count=fresh(&next),batch_valid=fresh(&next),direct=fresh(&next),command_valid=fresh(&next);
    E(&body,68,u,command_count,batches,0);E(&body,134,u,batch_count,command_count,constants[4]);
    E(&body,176,bool_type,batch_valid,batch,batch_count);E(&body,168,bool_type,direct,enabled);
    E(&body,166,bool_type,command_valid,direct,batch_valid);require_condition(&body,&next,command_valid);
    uint32_t command=fresh(&next),first_word=fresh(&next),first_ptr=fresh(&next),first=fresh(&next);
    uint32_t indirect_label=fresh(&next),direct_label=fresh(&next),join=fresh(&next);
    E(&body,247,join,0);E(&body,250,enabled,indirect_label,direct_label);E(&body,248,indirect_label);
    E(&body,132,u,command,batch,constants[4]);E(&body,128,u,first_word,command,constants[3]);
    E(&body,65,ptr_uint,first_ptr,batches,constants[0],first_word);E(&body,61,u,first,first_ptr);
    uint32_t count_ptr=fresh(&next),count=fresh(&next),within_batch=fresh(&next),invocation_valid=fresh(&next);
    E(&body,65,ptr_uint,count_ptr,batches,constants[0],command);E(&body,61,u,count,count_ptr);
    E(&body,176,bool_type,within_batch,gx,count);
    E(&body,249,join);E(&body,248,direct_label);E(&body,249,join);E(&body,248,join);
    E(&body,245,u,selected,first,indirect_label,constants[0],direct_label);
    E(&body,245,bool_type,invocation_valid,within_batch,indirect_label,true_constant,direct_label);
    require_condition(&body,&next,invocation_valid);
    }
    for (unsigned k=0;k<2;k++) {
        uint32_t length=fresh(&next),capacity=fresh(&next),prefix_valid=fresh(&next),remaining=fresh(&next),hit_valid=fresh(&next);
        if (shared_io) E(&body,83,u,length,constants[32]); else E(&body,68,u,length,k?output:input,0);
        E(&body,134,u,capacity,length,constants[4]);
        E(&body,178,bool_type,prefix_valid,selected,capacity);require_condition(&body,&next,prefix_valid);
        E(&body,130,u,remaining,capacity,selected);E(&body,176,bool_type,hit_valid,gx,remaining);
        require_condition(&body,&next,hit_valid);
    }
    E(&body,128,u,hit,gx,selected);
    if (table_selector) {
        // Commands end with capacity pairs (original sorted hit, resource row).
        // Remap whole derivative quads; native inputs and outputs keep their
        // original indices so no gather, animation or resolve convention changes.
        uint32_t length=fresh(&next),capacity=fresh(&next),job_words=fresh(&next),fits=fresh(&next);
        uint32_t start=fresh(&next),pair=fresh(&next),word=fresh(&next),row_word=fresh(&next);
        uint32_t ptr=fresh(&next),row_ptr=fresh(&next),mapped=fresh(&next),row=fresh(&next);
        E(&body,68,u,length,input,0);E(&body,134,u,capacity,length,constants[4]);
        E(&body,132,u,job_words,capacity,constants[2]);E(&body,178,bool_type,fits,job_words,command_count);
        require_condition(&body,&next,fits);
        E(&body,130,u,start,command_count,job_words);E(&body,132,u,pair,hit,constants[2]);
        E(&body,128,u,word,start,pair);E(&body,128,u,row_word,word,constants[1]);
        E(&body,65,ptr_uint,ptr,batches,constants[0],word);E(&body,61,u,mapped,ptr);
        E(&body,65,ptr_uint,row_ptr,batches,constants[0],row_word);E(&body,61,u,row,row_ptr);
        uint32_t row_limit=fresh(&next),row_valid=fresh(&next);
        E(&declarations,43,u,row_limit,table_rows);E(&body,176,bool_type,row_valid,row,row_limit);
        require_condition(&body,&next,row_valid);
        for (unsigned k=0;k<2;k++) {
            uint32_t len=fresh(&next),cap=fresh(&next),valid=fresh(&next);
            E(&body,68,u,len,k?output:input,0);E(&body,134,u,cap,len,constants[4]);
            E(&body,176,bool_type,valid,mapped,cap);require_condition(&body,&next,valid);
        }
        E(&body,62,resource,row);hit=mapped;
    }
    E(&body,132,u,base,hit,constants[4]);E(&body,128,u,index,base,lane);
    for (unsigned k=0;k<9;k++) { uint32_t ptr=fresh(&next);E(&body,65,ptr_vec,ptr,output,constants[0],index,constants[k]);E(&body,62,ptr,zeros); }
    // A rejected center hit has no fragment invocation to evaluate. All four
    // lanes take this branch together so derivative quads remain intact.
    uint32_t center_ptr=fresh(&next),center_bits=fresh(&next),center_valid=fresh(&next);
    E(&body,65,ptr_io_uint,center_ptr,input,constants[0],base,constants[33],constants[1]);
    E(&body,61,u,center_bits,center_ptr);E(&body,171,bool_type,center_valid,center_bits,constants[0]);
    require_condition(&body,&next,center_valid);
    // An invalid extrapolated helper uses the valid center's inputs, never
    // an empty record. Keep its original invalid flag in the result.
    uint32_t lane_ptr=fresh(&next),lane_bits=fresh(&next),lane_valid=fresh(&next),read_index=fresh(&next);
    E(&body,65,ptr_io_uint,lane_ptr,input,constants[0],index,constants[33],constants[1]);
    E(&body,61,u,lane_bits,lane_ptr);E(&body,171,bool_type,lane_valid,lane_bits,constants[0]);
    E(&body,169,u,read_index,lane_valid,index,base);
    uint32_t invalid_helper=fresh(&next);E(&body,168,bool_type,invalid_helper,lane_valid);
    if (helper>=w[3]) {
        uint32_t ptr=fresh(&next),bits=fresh(&next),value=fresh(&next),combined=fresh(&next);
        E(&body,65,ptr_io_uint,ptr,input,constants[0],index,constants[33],constants[3]);
        E(&body,61,u,bits,ptr);E(&body,171,bool_type,value,bits,constants[0]);
        E(&body,166,bool_type,combined,value,invalid_helper);E(&body,62,helper,combined);
    }
    for (uint32_t i=1;i<w[3];i++) if (ids[i].global && (ids[i].storage==1 || ids[i].storage==3)) {
        Id *v=ids+i;uint32_t type=ids[v->type].element;Id *t=ids+type;
        if (v->storage==3) { uint32_t zero=fresh(&next);E(&declarations,46,type,zero);E(&body,62,i,zero);continue; }
        if (v->builtin==17 || v->builtin==23) {
            uint32_t ptr=fresh(&next),bits=fresh(&next),value=fresh(&next);
            E(&body,65,ptr_io_uint,ptr,input,constants[0],v->builtin==17?read_index:index,constants[33],constants[v->builtin==17?0:3]);
            E(&body,61,u,bits,ptr);E(&body,171,bool_type,value,bits,constants[0]);
            if (v->builtin==23) { uint32_t combined=fresh(&next);E(&body,166,bool_type,combined,value,invalid_helper);value=combined; }
            E(&body,62,i,value);continue;
        }
        uint32_t components[4];uint32_t scalar=t->components==1?type:t->element;
        for (unsigned k=0;k<t->components;k++) {
            uint32_t ptr=fresh(&next),bits=fresh(&next);
            E(&body,65,ptr_io_uint,ptr,input,constants[0],read_index,constants[v->builtin==15?32:v->location],constants[v->component+k]);
            E(&body,61,u,bits,ptr);components[k]=bits;
            if (scalar!=u) { components[k]=fresh(&next);E(&body,124,scalar,components[k],bits); }
        }
        uint32_t value=components[0];
        if (t->components>1) {
            value=fresh(&next);uint32_t args[6]={type,value};memcpy(args+2,components,t->components*4);emit(&body,80,args,2+t->components);
        }
        E(&body,62,i,value);
    }
    uint32_t called=fresh(&next);E(&body,57,void_type,called,entry);
    for (uint32_t i=1;i<w[3];i++) if (ids[i].global && ids[i].storage==3) {
        Id *v=ids+i;uint32_t type=ids[v->type].element;Id *t=ids+type;
        uint32_t value=fresh(&next);E(&body,61,type,value,i);
        for (unsigned k=0;k<t->components;k++) {
            uint32_t scalar=t->components==1?type:t->element,component=value;
            if (t->components>1) { component=fresh(&next);E(&body,81,scalar,component,value,k); }
            if (scalar!=u) { uint32_t bits=fresh(&next);E(&body,124,u,bits,component);component=bits; }
            uint32_t ptr=fresh(&next);E(&body,65,ptr_io_uint,ptr,output,constants[0],index,constants[v->location],constants[v->component+k]);E(&body,62,ptr,component);
        }
    }
    {
        uint32_t flag=fresh(&next),accepted=fresh(&next),value=fresh(&next),ptr=fresh(&next);
        E(&body,61,u,flag,killed);E(&body,170,bool_type,accepted,flag,constants[0]);
        uint32_t valid_ptr=fresh(&next),valid_bits=fresh(&next),valid=fresh(&next),both=fresh(&next);
        E(&body,65,ptr_io_uint,valid_ptr,input,constants[0],index,constants[33],constants[1]);
        E(&body,61,u,valid_bits,valid_ptr);E(&body,171,bool_type,valid,valid_bits,constants[0]);
        E(&body,167,bool_type,both,accepted,valid);E(&body,169,u,value,both,constants[1],constants[0]);
        E(&body,65,ptr_io_uint,ptr,output,constants[0],index,constants[8],constants[0]);E(&body,62,ptr,value);
    }
    emit(&body,253,NULL,0);emit(&body,56,NULL,0);
    append(&result,w,5);int cap=0,ext=0,deco=0,types=0;
    for (uint64_t i=5;i<n;) {
        uint32_t len=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if (!cap && op!=17) { E(&result,17,5288);cap=1; }
        if (!ext && op!=17 && op!=10) { string_op(&result,10,"SPV_NV_compute_shader_derivatives");ext=1; }
        if (!deco && op>=19 && op<=39) { append(&result,decorations.w,decorations.n);deco=1; }
        if (!types && op==54) { append(&result,declarations.w,declarations.n);types=1; }
        if (op==15) {
            Words args={0};uint32_t head[]={5,wrapper,0x6e69616d,0};append(&args,head,4);
            if (w[1]>=0x00010400) {
                for (uint32_t id=1;id<w[3];id++) if (ids[id].global) append(&args,&id,1);
                uint32_t resources[]={input,output,killed,batches,push};append(&args,resources,5);
                if (helper>=w[3]) append(&args,&helper,1);
                if (resource) append(&args,&resource,1);
            }
            uint32_t added[]={group,local};append(&args,added,2);emit(&result,15,args.w,args.n);free(args.w);
            E(&result,16,wrapper,17,packed?16:2,2,1);E(&result,16,wrapper,5289);
        } else if (op==16 && a[0]==entry) {
            // Only floating-point controls survive the change of execution model.
            if (len==4 && a[1]>=4459 && a[1]<=4463) E(&result,16,wrapper,a[1],a[2]);
        } else if (op==71 && a[0]<w[3] && ids[a[0]].global && (ids[a[0]].storage==1 || ids[a[0]].storage==3) &&
                   (a[1]==11 || (a[1]>=13 && a[1]<=18) || a[1]==30 || a[1]==31)) {
            // Raster interface becomes wrapper-initialized private variables.
        } else if (op==252 || op==4416) {
            // A structured alpha guard becomes a discarded helper lane. Keep
            // executing after its merge so surviving lanes retain derivatives.
            E(&result,62,killed,constants[1]);E(&result,62,helper,true_constant);E(&result,249,ids[current_label].kill_target);
        } else if (op==5380) {
            E(&result,62,killed,constants[1]);E(&result,62,helper,true_constant);
        } else if (op==5381) {
            E(&result,61,a[0],a[1],helper);
        } else if (op==17 && (a[0]==35 || a[0]==5363 || a[0]==5372 || a[0]==5378 || a[0]==5379)) {
        } else if (op==10 && !strcmp((const char*)a,"SPV_EXT_fragment_shader_interlock")) {
        } else {
            size_t at=result.n;append(&result,w+i,len);
            if (op==32 && (a[1]==1 || a[1]==3)) result.w[at+2]=6;
            if (op==59 && (a[2]==1 || a[2]==3)) result.w[at+3]=6;
        }
        if (op==248) current_label=a[0];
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

uint32_t *rt_material_shader_patch(const uint32_t *w,uint64_t n,uint64_t *out,RtMaterialInterface *face,uint32_t *reason) {
    return material_patch(w,n,out,face,reason,1,NULL,128);
}
static void export_symbol(Words *out,uint32_t id,const char *name) {
    uint32_t args[20]={id,41};size_t bytes=strlen(name)+1,words=(bytes+3)/4;
    if (words>17) { out->failed=1;return; }
    memcpy(args+2,name,bytes);args[2+words]=0; // LinkageType Export
    emit(out,71,args,3+words);
}
uint32_t *rt_material_shader_library(const uint32_t *words,uint64_t count,uint64_t *patched_count,
                                    RtMaterialInterface *face,uint32_t *reason) {
    uint64_t n;uint32_t *w=material_patch(words,count,&n,face,reason,0,NULL,128);
    if (!w) return NULL;
    uint32_t *sets=calloc(w[3],4),*bindings=calloc(w[3],4),entry=0,group=0,local=0;
    Words result={0};
    if (!sets || !bindings) goto fail_library;
    for (uint64_t i=5;i<n;i+=w[i]>>16) {
        uint32_t len=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if (op==15) entry=a[1];
        if (op==71 && len==4 && a[0]<w[3]) {
            if (a[1]==34) sets[a[0]]=a[2]+1;
            if (a[1]==33) bindings[a[0]]=a[2]+1;
            if (a[1]==11 && a[2]==26) group=a[0];
            if (a[1]==11 && a[2]==29) local=a[0];
        }
    }
    if (!entry || !group || !local) goto fail_library;
    append(&result,w,5);E(&result,17,5); // Linkage, removed by the final link.
    int exported=0;
    for (uint64_t i=5;i<n;i+=w[i]>>16) {
        uint32_t len=w[i]>>16,op=w[i]&65535;const uint32_t *a=w+i+1;
        if (!exported && op>=19 && op<=39) {
            export_symbol(&result,entry,"rt_evaluate");
            export_symbol(&result,group,"rt_group");export_symbol(&result,local,"rt_local");
            for (uint32_t id=1;id<w[3];id++) if (sets[id]==3 && bindings[id]>=1 && bindings[id]<=2)
                export_symbol(&result,id,bindings[id]==1?"rt_inputs":"rt_outputs");
            exported=1;
        }
        // The linker transfers floating-point controls to its compute entry.
        // Keep them in this intermediate library until that transfer occurs.
        if (op==15 || (op==16 && a[0]==entry && !(len==4 && a[1]>=4459 && a[1]<=4463))) continue;
        if (op==71 && len==4 && (a[0]==group || a[0]==local) && a[1]==11) continue;
        // Traversal writes its own inputs and reads the native outputs. These
        // aliases share the exported variables, not duplicate descriptor slots.
        if (op==71 && a[0]<w[3] && sets[a[0]]==3 && bindings[a[0]]>=1 && bindings[a[0]]<=2 &&
            (a[1]==24 || a[1]==25 || a[1]==33 || a[1]==34)) continue;
        if (op==32 && len==4 && a[1]==1) E(&result,32,a[0],6,a[2]);
        else if (op==59 && len==4 && (a[1]==group || a[1]==local)) E(&result,59,a[0],a[1],6);
        else if (op==14) E(&result,14,5348,a[1]); // PhysicalStorageBuffer64, same as the traversal module.
        else append(&result,w+i,len);
    }
    if (!exported || result.failed) goto fail_library;
    *patched_count=result.n;free(sets);free(bindings);free(w);return result.w;
fail_library:
    free(sets);free(bindings);free(w);free(result.w);
    if (reason) *reason=RT_MATERIAL_SHADER_MEMORY;return NULL;
}

uint32_t *rt_material_shader_table_base(const uint32_t *w,uint64_t n,uint64_t *out,
    RtMaterialInterface *face,uint32_t *reason,uint32_t *selector,uint32_t rows) {
    if (!rows) return NULL;
    return material_patch(w,n,out,face,reason,1,selector,rows);
}
