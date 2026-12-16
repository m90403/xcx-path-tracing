#include "rt_native_geometry.h"
#include "rt_scene_state.h"
#include "rt_native_recipe.h"
#include "host.h"
#include "platform/platform.h"
#include "nvn_hmap.h"
#include <stdlib.h>
#include <string.h>

typedef struct Mesh {
    uint32_t model,mesh,flags,words[16];
    uint64_t address,model_address;
    struct Mesh *next;
} Mesh;
typedef struct { uint32_t flags,words[16]; } Signature;
typedef struct DiscoveryCursor {
    struct DiscoveryCursor *next;
    uint32_t kind,pass,mask,turn;
    size_t mesh;
    uint64_t owner;
} DiscoveryCursor;
static DiscoveryCursor *discovery_cursor(DiscoveryCursor **list,uint32_t kind,uint32_t pass,uint32_t mask) {
    for (DiscoveryCursor *c=*list;c;c=c->next)
        if (c->kind==kind && c->pass==pass && c->mask==mask) return c;
    DiscoveryCursor *c=calloc(1,sizeof *c);if (!c) return NULL;
    c->kind=kind;c->pass=pass;c->mask=mask;c->next=*list;*list=c;return c;
}
static void free_cursors(DiscoveryCursor **list) {
    while (*list) { DiscoveryCursor *next=(*list)->next;free(*list);*list=next; }
}
static _Thread_local DiscoveryCursor *owner_cursors;
int rt_native_discovery_independent(const RtNativeDraw *draw,uint32_t pass_mask) {
    if (!draw) return 0;
    DiscoveryCursor *c=discovery_cursor(&owner_cursors,draw->kind,draw->pass,pass_mask);
    return c?(int)(++c->turn&1):0;
}
static Signature signature(const Mesh *m) {
    Signature s={.flags=m->flags};memcpy(s.words,m->words,sizeof s.words);s.words[2]=s.words[3]=0;return s;
}
typedef struct Catalog {
    struct Catalog *next;
    uint64_t owner,generation,engine,models,base;
    uint32_t model_count;
    size_t count;
    size_t cursor;
    DiscoveryCursor *cursors;
    Mesh *meshes;
    nvn_hmap identities,signatures;
} Catalog;
static _Thread_local Catalog *catalogs;
typedef struct { uint64_t owner,generation,engine; } CatalogKey;
static _Thread_local nvn_hmap catalog_index;   // CatalogKey -> Catalog
static _Thread_local uint64_t catalog_epoch;
static int read_at(uint64_t address,void *out,size_t bytes) {
    return address>=0x10000 && address<RT_ADDRESS_LIMIT && bytes<=RT_ADDRESS_LIMIT-address && plat_mem_read(address,out,bytes);
}
static void dispose(Catalog *c) {
    CatalogKey key={c->owner,c->generation,c->engine};
    if (catalog_index.klen && nvn_hm_get(&catalog_index,&key)==c) nvn_hm_del(&catalog_index,&key);
    rt_native_recipe_forget(c->owner,c->generation);
    free_cursors(&c->cursors);
    free(c->identities.keys);free(c->identities.vals);free(c->signatures.keys);free(c->signatures.vals);free(c->meshes);free(c);
}
void rt_native_geometry_clear(void) {
    while (catalogs) { Catalog *next=catalogs->next;dispose(catalogs);catalogs=next; }
    free_cursors(&owner_cursors);
}
static Catalog *catalog(const RtNativeDraw *draw) {
    // Retire the catalogs of departed owners only when the scene's identities moved, not on every draw.
    uint64_t epoch=rt_scene_identity_epoch();
    if (epoch!=catalog_epoch) {
        for (Catalog **slot=&catalogs;*slot;) {
            Catalog *c=*slot;uint64_t generation;uint32_t group;
            if (!rt_scene_identity(c->owner,&generation,&group) || generation!=c->generation) {
                *slot=c->next;dispose(c);
            } else slot=&c->next;
        }
        catalog_epoch=epoch;
    }
    if (!catalog_index.klen) nvn_hm_init(&catalog_index,sizeof(CatalogKey));
    CatalogKey key={draw->owner,draw->generation,draw->engine};
    Catalog *known=nvn_hm_get(&catalog_index,&key);
    if (known) {
        uint64_t models=0,base=0;uint32_t count=0;
        if (read_at(draw->engine+0x178,&models,8) && read_at(draw->engine+0x180,&count,4) &&
            read_at(draw->engine+0x18,&base,8) && models==known->models && base==known->base && count==known->model_count) return known;
        Catalog **slot=&catalogs;while (*slot!=known) slot=&(*slot)->next;
        *slot=known->next;dispose(known);
    }
    Catalog *c=calloc(1,sizeof *c);if (!c) return NULL;
    nvn_hm_init(&c->identities,8);nvn_hm_init(&c->signatures,sizeof(Signature));
    c->owner=draw->owner;c->generation=draw->generation;c->engine=draw->engine;
    if (!read_at(draw->engine+0x178,&c->models,8) || !read_at(draw->engine+0x180,&c->model_count,4) ||
        !read_at(draw->engine+0x18,&c->base,8)) goto fail;
    size_t capacity=0;
    for (uint32_t model=0;model<c->model_count;model++) {
        uint32_t record[3];
        if (!read_at(c->models+68ull*model,record,sizeof record) || c->base>=RT_ADDRESS_LIMIT ||
            record[0]>RT_ADDRESS_LIMIT-c->base || (uint64_t)record[1]*64>RT_ADDRESS_LIMIT-c->base-record[0]) goto fail;
        size_t needed;
        if (__builtin_add_overflow(c->count,(size_t)record[1],&needed) || needed>SIZE_MAX/sizeof(Mesh)) goto fail;
        if (needed>capacity) {
            void *grown=realloc(c->meshes,needed*sizeof(Mesh));if (!grown) goto fail;
            c->meshes=grown;capacity=needed;
        }
        for (uint32_t mesh=0;mesh<record[1];mesh++) {
            Mesh *m=c->meshes+c->count++;m->model=model;m->mesh=mesh;m->flags=record[2];
            m->address=c->base+record[0]+64ull*mesh;m->model_address=c->models+68ull*model;
            if (!read_at(m->address,m->words,sizeof m->words)) goto fail;
        }
    }
    for (size_t i=0;i<c->count;i++) {
        Mesh *m=c->meshes+i;Signature s=signature(m);uint32_t id[2]={m->model,m->mesh};
        nvn_hm_put(&c->identities,id,m);m->next=nvn_hm_get(&c->signatures,&s);nvn_hm_put(&c->signatures,&s,m);
    }
    c->next=catalogs;catalogs=c;nvn_hm_put(&catalog_index,&key,c);return c;
fail:dispose(c);return NULL;
}
static int geometry(const RtNativeDraw *draw,const Mesh *mesh,RtNativeGeometry *out) {
    uint64_t vertices,indices;int32_t vertex_count,index_count;
    uint32_t current[16],flags;
    if (!read_at(mesh->address,current,sizeof current) || memcmp(current,mesh->words,sizeof current) ||
        !read_at(mesh->model_address+8,&flags,4) || flags!=mesh->flags) return 0;
    // 0xa01610 -> 0x960b80: 40-byte vertex binding at vertex_object+0x50.
    // 0xa016d0 -> 0x9624b4: 40-byte indexed draw at vertex_object+0x58.
    // Counts at +0x38/+0x3c are established by 0xa00fe0..0xa012c8.
    if (!read_at(draw->vertex_object+0x38,&vertex_count,4) || vertex_count<0 || mesh->words[2]>=(unsigned)vertex_count ||
        !read_at(draw->vertex_object+0x3c,&index_count,4) || index_count<0 || mesh->words[3]>=(unsigned)index_count ||
        !read_at(draw->vertex_object+0x50,&vertices,8) || !read_at(draw->vertex_object+0x58,&indices,8)) return 0;
    uint32_t vb[10],ib[10];
    if (!read_at(vertices+40ull*mesh->words[2],vb,sizeof vb) || !read_at(indices+40ull*mesh->words[3],ib,sizeof ib)) return 0;
    *out=(RtNativeGeometry){.model=mesh->model,.mesh=mesh->mesh,.vertex_bytes=vb[0],.stride=vb[1],
        .count=ib[0],.index_type=ib[1],.primitive=ib[2]};
    memcpy(&out->vertex_address,vb+8,8);memcpy(&out->index_address,ib+8,8);
    return out->vertex_address && out->index_address && out->vertex_bytes && out->stride &&
        out->count && out->index_type<=2 && out->primitive>=4 && out->primitive<=6;
}
RtNativeGeometryBatch *rt_native_geometry_siblings(const RtNativeDraw *draw) {
    // Object skinning and animated-prop palette selection require their own
    // per-mesh bindings. Terrain switches its vertex object per resident group.
    if (!draw || !draw->valid || draw->kind!=RT_NATIVE_DRAW_PROP || (draw->model_flags&4)) return NULL;
    Catalog *c=catalog(draw);if (!c) return NULL;
    uint32_t id[2]={draw->model,draw->mesh};const Mesh *original=nvn_hm_get(&c->identities,id);
    if (!original) return NULL;
    Signature s=signature(original);const Mesh *first=nvn_hm_get(&c->signatures,&s);size_t count=0;
    for (const Mesh *m=first;m;m=m->next) count++;
    if (count<2 || count>(UINT32_MAX-16)/sizeof(RtNativeGeometry) || count>(SIZE_MAX-sizeof(RtNativeGeometryBatch))/sizeof(RtNativeGeometry)) return NULL;
    RtNativeGeometryBatch *batch=calloc(1,sizeof *batch+count*sizeof(RtNativeGeometry));if (!batch) return NULL;
    if (!geometry(draw,original,batch->geometry)) { free(batch);return NULL; }
    batch->count=1;
    for (const Mesh *m=first;m;m=m->next) if (m!=original &&
        geometry(draw,m,batch->geometry+batch->count)) batch->count++;
    if (batch->count<2) { free(batch);return NULL; }
    return batch;
}
int rt_native_geometry_candidate(const RtNativeDraw *draw,RtNativeDraw *candidate,uint64_t *mesh_address) {
    if (!draw || !draw->valid || !candidate || !mesh_address || draw->kind!=RT_NATIVE_DRAW_PROP) return 0;
    Catalog *c=catalog(draw);if (!c || !c->count) return 0;
    // One cursor step per opportunity, not a full rescan of a completed group
    // on every draw. All resident meshes eventually receive an opportunity.
    const Mesh *m=c->meshes+c->cursor++;if (c->cursor==c->count) c->cursor=0;
    RtNativeGeometry info;
    // 0x98f1c0 retains the original instance batch and its native palette slice.
    // Animated models have distinct batch palettes; only their own meshes can
    // use this context. Static models have no such per-model palette binding.
    if ((draw->model_flags&4) && (m->model!=draw->model ||
        ((m->words[0]&(1u<<17)) && !draw->animation_buffer))) return 0;
    if (m->flags!=draw->model_flags || (m->model==draw->model && m->mesh==draw->mesh) || !geometry(draw,m,&info)) return 0;
    *candidate=*draw;candidate->model=m->model;candidate->mesh=m->mesh;candidate->material=m->words[5];
    *mesh_address=m->address;return 1;
}
int rt_native_object_candidate(const RtNativeDraw *draw,RtNativeDraw *candidate,uint64_t *model_address,RtSceneMesh *selected) {
    if (!draw || !draw->valid || draw->kind!=RT_NATIVE_DRAW_OBJECT || !candidate || !model_address || !selected) return 0;
    Catalog *c=catalog(draw);if (!c) return 0;
    DiscoveryCursor *cursor=discovery_cursor(&c->cursors,draw->kind,draw->pass,0);
    if (!cursor || !rt_scene_object_mesh_next(draw->owner,draw->generation,&cursor->mesh,selected) ||
        selected->pass!=draw->pass || selected->opacity<=0) return 0;
    uint32_t key[2]={selected->model,selected->mesh};const Mesh *m=nvn_hm_get(&c->identities,key);
    RtNativeGeometry info;if (!m || !geometry(draw,m,&info)) return 0;
    *candidate=*draw;candidate->model=m->model;candidate->mesh=m->mesh;candidate->material=m->words[5];
    candidate->model_flags=m->flags;candidate->transform_buffer=selected->transform_buffer;
    *model_address=m->model_address;return 1;
}
static int prop_vertex(RtNativeDraw *draw,uint64_t context,uint32_t group) {
    uint64_t vertex=draw->owner+0x68;
    if (group!=UINT16_MAX) {
        uint64_t map=0,table=0;uint16_t index=0;
        if (!read_at(context+0x580,&map,8) || !read_at(map+2ull*group,&index,2) ||
            !read_at(context+0x288,&table,8) || table<16) return 0;
        vertex=table+48ull*index-16;
    }
    return read_at(vertex,&draw->vertex_object,8);
}
static int prop_palette(RtNativeDraw *draw,uint64_t context,uint32_t index,RtNativePropSetup *setup) {
    uint64_t render=0,uploads=0,pool=0,slices=0,control=0;uint32_t allocated=0,slice[2];
    if (index>INT16_MAX || !read_at(context+8,&render,8) ||
        !read_at(render+0x98,&uploads,8) || !read_at(uploads+0x40,&pool,8) ||
        !read_at(pool+8,&allocated,4) || index>=allocated ||
        !read_at(pool+0x30,&slices,8) || !read_at(slices+8ull*index,slice,sizeof slice) ||
        !read_at(draw->engine+0x140,&control,8) || !control) return 0;
    draw->animation_buffer=pool+0x38;draw->animation_offset=slice[0];
    setup->palette_control=control+0x20;setup->palette_index=index;return 1;
}
static int prop_auxiliary(RtNativeDraw *draw,uint64_t context,const Mesh *mesh,uint32_t first) {
    draw->auxiliary_buffer=draw->auxiliary_offset=0;draw->auxiliary_channel=0;
    if (!(mesh->words[0]&4)) return 1;
    uint32_t channel=mesh->words[7]>>16,index=first+channel;
    uint64_t render=0,uploads=0,pool=0,slices=0;uint32_t allocated=0,slice[2];
    if (!read_at(context+8,&render,8) || !read_at(render+0x98,&uploads,8) ||
        !read_at(uploads+0x40,&pool,8) || !read_at(pool+8,&allocated,4) || index>=allocated ||
        !read_at(pool+0x30,&slices,8) || !read_at(slices+8ull*index,slice,sizeof slice)) return 0;
    draw->auxiliary_buffer=pool+0x38;draw->auxiliary_offset=slice[0];draw->auxiliary_channel=channel;
    return 1;
}
static int prop_resident_recipe(const RtNativeDraw *source,RtNativeDraw *target,const Mesh *mesh,
    uint64_t context,RtNativePropSetup *setup) {
    // 0x9f86b0 emits one 52-byte record per ordinary prop. Its category-one,
    // fully opaque case has total=1, primary=1, faded=0, outgoing=0. Request
    // that same original material setup independently of camera list membership.
    // The referenced source record only supplies a valid upload binding: every
    // instance attribute is replaced with the target placement in mesh eval.
    // Animated props use a valid native binding slot only as a descriptor
    // recipe. Before any shader runs, prepare_dynamic_mesh replaces that slot
    // with this placement's owned original-animation result. No borrowed pose
    // enters the BLAS. Auxiliary records use the same owned replacement rule.
    uint64_t resident=0,data=0;uint32_t bits=0,offset=0,group=0;
    if (!source->instances ||
        !read_at(target->owner+0xc0,&resident,8) ||
        !read_at(resident+4ull*(mesh->model>>5),&bits,4) || !(bits&(1u<<(mesh->model&31))) ||
        !read_at(target->owner+0x20,&data,8) || !read_at(data+0x28,&offset,4) ||
        !read_at(data+offset+4ull*mesh->model,&group,4) || group>UINT16_MAX ||
        !prop_vertex(target,context,group)) return 0;
    RtNativeGeometry info;if (!geometry(target,mesh,&info)) return 0;
    *setup=(RtNativePropSetup){.args={source->instance_offset,52,1,1,0,0}};
    target->animation_buffer=target->animation_offset=target->transform_buffer=0;
    if ((mesh->flags&4) && !prop_palette(target,context,0,setup)) return 0;
    // Do not alias the skeletal placeholder: each producer owns its binding.
    setup->stack[0]=(mesh->flags&4)?1:0;
    if (!prop_auxiliary(target,context,mesh,setup->stack[0])) return 0;
    target->model=mesh->model;target->mesh=mesh->mesh;target->material=mesh->words[5];target->model_flags=mesh->flags;
    target->instance_offset=source->instance_offset;target->instances=1;
    return 1;
}
int rt_native_prop_candidate(const RtNativeDraw *draw,uint64_t context,uint32_t pass_mask,int independent,
    RtNativeDraw *candidate,uint64_t *mesh_address,RtNativePropSetup *setup) {
    if (!draw || !draw->valid || draw->kind!=RT_NATIVE_DRAW_PROP || !candidate || !mesh_address || !setup) return 0;
    RtNativeDraw other=*draw;
    if (independent) {
        DiscoveryCursor *cursor=discovery_cursor(&owner_cursors,draw->kind,draw->pass,pass_mask);
        if (!cursor || !rt_scene_owner_next(RT_NATIVE_DRAW_PROP,&cursor->owner,&other.generation,&other.engine,&other.group)) return 0;
        other.owner=cursor->owner;
    }
    uint64_t engine=0,batches=0;int32_t count=0;
    if (!read_at(other.owner+0x58,&engine,8) || engine!=other.engine ||
        !read_at(other.owner+0x144,&count,4) || count<0 ||
        !read_at(other.owner+0x198,&batches,8)) return 0;
    Catalog *c=catalog(&other);if (!c || !c->count) return 0;
    DiscoveryCursor *cursor=discovery_cursor(&c->cursors,draw->kind|(independent?0x80000000u:0),draw->pass,pass_mask);
    if (!cursor) return 0;
    if (cursor->mesh>=c->count) cursor->mesh=0;
    const Mesh *m=c->meshes+cursor->mesh++;
    if (!(m->words[1]&pass_mask)) return 0;
    // 0x9fb99c exposes 32-byte native instance batches. Match their model
    // before selecting a vertex group or animation slice: neither belongs
    // to a different model merely because it uses the same material.
    for (int32_t i=0;i<count;i++) {
        uint16_t batch[16];
        if (!read_at(batches+32ull*(uint32_t)i,batch,sizeof batch)) return 0;
        if (batch[6]!=m->model || !batch[0]) continue;
        if (!prop_vertex(&other,context,batch[7])) return 0;
        RtNativeGeometry info;if (!geometry(&other,m,&info)) continue;
        RtNativePropSetup next={0};memcpy(next.args,batch+10,4);
        next.args[1]=52;next.args[2]=batch[0];next.args[3]=batch[1];
        next.args[4]=batch[2];next.args[5]=batch[3];next.stack[0]=batch[8];
        next.stack[2]=(batch[4]&1)?2:1;
        if (draw->pass) {
            if (batch[3]>batch[0] || batch[3]>batch[2]) continue;
            next.args[2]-=batch[3];next.args[4]-=batch[3];next.args[5]=0;next.stack[2]=0;
        } else if (m->words[0]&(1u<<17)) {
            next.args[3]=next.args[2];next.args[4]=next.args[5]=next.stack[2]=0;
        }
        if (!next.args[2]) continue;
        other.animation_buffer=other.animation_offset=0;
        if (m->flags&4) {
            if (!prop_palette(&other,context,batch[9],&next)) continue;
        }
        if (!prop_auxiliary(&other,context,m,batch[8])) continue;
        other.model=m->model;other.mesh=m->mesh;other.material=m->words[5];other.model_flags=m->flags;
        other.instance_offset=next.args[0];other.instances=next.args[2];other.transform_buffer=0;
        *candidate=other;*mesh_address=m->address;*setup=next;return 1;
    }
    if (!prop_resident_recipe(draw,&other,m,context,setup)) return 0;
    *candidate=other;*mesh_address=m->address;return 1;
}
int rt_native_unseen_object_candidate(const RtNativeDraw *draw,RtNativeDraw *candidate,uint64_t *model_address,RtSceneMesh *selected) {
    if (!draw || !draw->valid || draw->kind!=RT_NATIVE_DRAW_OBJECT) return 0;
    DiscoveryCursor *stream=discovery_cursor(&owner_cursors,draw->kind,draw->pass,0);
    if (!stream) return 0;
    uint64_t generation,renderer,other_renderer;
    if (!rt_scene_object_next(&stream->owner,&generation) || stream->owner==draw->owner ||
        !read_at(draw->owner+8,&renderer,8) || !renderer ||
        !read_at(stream->owner+8,&other_renderer,8) || renderer!=other_renderer) return 0;
    // Rebuild the entire native material context from the resident owner. No
    // source object's transforms, palette or resource bindings are inherited.
    RtNativeDraw other={.owner=stream->owner,.generation=generation,.kind=RT_NATIVE_DRAW_OBJECT,
        .group=UINT32_MAX,.instances=1,.valid=1,.pass=draw->pass};
    if (!read_at(other.owner+0x10,&other.engine,8) ||
        !read_at(other.engine+0xc0,&other.vertex_object,8)) return 0;
    return rt_native_object_candidate(&other,candidate,model_address,selected);
}
int rt_native_terrain_candidate(const RtNativeDraw *draw,RtNativeDraw *candidate,uint64_t *mesh_address,uint16_t *group) {
    if (!draw || !draw->valid || draw->kind!=RT_NATIVE_DRAW_TERRAIN || !candidate || !mesh_address || !group) return 0;
    Catalog *c=catalog(draw);if (!c || !c->count) return 0;
    if (c->cursor>=c->count) c->cursor=0;const Mesh *m=c->meshes+c->cursor++;
    RtScenePlacement placement;uint64_t mapping=0,resident=0,loaded=0,resource=0;int16_t groups=0;
    uint32_t bits=0;uint8_t ready=0;
    if (!rt_scene_placement_at(draw->owner,draw->generation,m->model,&placement) || placement.model!=m->model ||
        placement.excluded[0] || placement.excluded[1] ||
        !read_at(draw->owner+0x58,&mapping,8) || !read_at(draw->owner+0x78,&resident,8) ||
        !read_at(draw->owner+0xe8,&loaded,8) || !read_at(draw->owner+0x16e,&groups,2) || groups<=0 ||
        !read_at(mapping+2ull*m->model,group,2) || *group>=(unsigned)groups ||
        !read_at(loaded+4ull*(*group>>5),&bits,4) || !(bits&(1u<<(*group&31))) ||
        !read_at(resident+24ull*(*group),&resource,8) || !read_at(resource+0x1c,&ready,1) || !(ready&2)) return 0;
    *candidate=*draw;
    if (!read_at(resident+24ull*(*group)+8,&candidate->vertex_object,8)) return 0;
    RtNativeGeometry info;if (!geometry(candidate,m,&info)) return 0;
    candidate->model=m->model;candidate->mesh=m->mesh;candidate->material=m->words[5];candidate->model_flags=m->flags;
    *mesh_address=m->address;return 1;
}
int rt_native_unseen_terrain_candidate(const RtNativeDraw *draw,RtNativeDraw *candidate,uint64_t *mesh_address,uint16_t *group) {
    if (!draw || !draw->valid || draw->kind!=RT_NATIVE_DRAW_TERRAIN) return 0;
    static _Thread_local uint64_t cursor;
    RtNativeDraw other={.kind=RT_NATIVE_DRAW_TERRAIN,.instances=1,.valid=1};
    if (!rt_scene_owner_next(RT_NATIVE_DRAW_TERRAIN,&cursor,&other.generation,&other.engine,&other.group) || cursor==draw->owner) return 0;
    other.owner=cursor;
    uint64_t engine=0;
    if (!read_at(cursor+0x68,&engine,8) || engine!=other.engine) return 0;
    return rt_native_terrain_candidate(&other,candidate,mesh_address,group);
}
