#include "vk_rt_mesh.h"
#include "vk_rt_resources.h"
#include "vk_exec.h"
#include "nvn_hmap.h"
#include "rt_native_geometry.h"
#include "vk_rt_preparation.h"
#include <stdlib.h>
#include <string.h>

typedef struct { uint64_t owner,generation;uint32_t model,mesh,pass,pad; } Key;
typedef struct { uint64_t engine;uint32_t model,mesh,pass,kind; } SharedKey;
typedef struct VkRtMeshBindings { uint32_t references; } VkRtMeshBindings;
// memo: the answers of vk_rt_mesh_cache_for_chunk since the last change of
// the cache. A frame asks for every placed mesh several times, after its
// captures; the two tables behind it are far larger than this one.
// Some record is taken again in place on every frame, which changes no answer but the newest of the records that
// share an engine mesh: those answers name the Shared entry, kept current by each capture. Everything else is
// checked against structure (records added, removed or given another engine object).
typedef struct Shared { VkRtMeshRecord *record;struct Shared *next; } Shared;
typedef struct { uint64_t owner,generation,engine,structure;uint32_t model,mesh,pass,kind;const VkRtMeshRecord *record;const Shared *shared; } ChunkMemo;
#define CHUNK_MEMO 8192u
struct VkRtMeshCache { nvn_hmap meshes,engines,shared,owners;VkRtMeshRecord *head;int index_dirty,owners_dirty;uint64_t structure;ChunkMemo *memo;Shared *entries; };
static void entries_free(VkRtMeshCache *c) { while (c->entries) { Shared *next=c->entries->next;free(c->entries);c->entries=next; } }
static Key key_of(const RtNativeDraw *d) { return (Key){d->owner,d->generation,d->model,d->mesh,d->pass,0}; }
VkRtMeshCache *vk_rt_mesh_cache_create(void) {
    VkRtMeshCache *c=calloc(1,sizeof *c);if (c) {
        nvn_hm_init(&c->meshes,sizeof(Key));nvn_hm_init(&c->engines,sizeof(uint64_t));nvn_hm_init(&c->shared,sizeof(SharedKey));nvn_hm_init(&c->owners,sizeof(uint64_t));
    }return c;
}
const VkRtMeshRecord *vk_rt_mesh_cache_first(const VkRtMeshCache *cache) { return cache?cache->head:NULL; }
static void shared_index(VkRtMeshCache *cache) {
    if (!cache->index_dirty) return;
    nvn_hm_clear(&cache->engines,NULL);nvn_hm_clear(&cache->shared,NULL);entries_free(cache);
    for (VkRtMeshRecord *m=cache->head;m;m=m->next) {
        const RtNativeDraw *id=&m->identity;m->engine_next=NULL;
        // Character/object bindings include per-owner state beyond a placement.
        if (!id->engine || id->kind==RT_NATIVE_DRAW_OBJECT) continue;
        m->engine_next=nvn_hm_get(&cache->engines,&id->engine);nvn_hm_put(&cache->engines,&id->engine,m);
        SharedKey key={id->engine,id->model,id->mesh,id->pass,id->kind};
        Shared *old=nvn_hm_get(&cache->shared,&key);
        if (old) { if (old->record->frame<m->frame) old->record=m; }
        else if ((old=malloc(sizeof *old))) { *old=(Shared){m,cache->entries};cache->entries=old;nvn_hm_put(&cache->shared,&key,old); }
    }
    cache->index_dirty=0;
}
// A record of this frame is in the cache: added (or given another engine object), or taken again in place.
static void captured(VkRtMeshCache *c,VkRtMeshRecord *m,int structural) {
    if (structural) { c->structure++;c->index_dirty=1;return; }
    const RtNativeDraw *id=&m->identity;
    if (c->index_dirty || !id->engine || id->kind==RT_NATIVE_DRAW_OBJECT) return;
    SharedKey key={id->engine,id->model,id->mesh,id->pass,id->kind};Shared *s=nvn_hm_get(&c->shared,&key);
    if (s && s->record->frame<=m->frame) s->record=m;
}
const VkRtMeshRecord *vk_rt_mesh_cache_first_engine(VkRtMeshCache *cache,uint64_t engine) {
    if (!cache || !engine) return NULL;shared_index(cache);return nvn_hm_get(&cache->engines,&engine);
}
// The records of one owner, linked by owner_next.
const VkRtMeshRecord *vk_rt_mesh_cache_first_owner(VkRtMeshCache *cache,uint64_t owner) {
    if (!cache) return NULL;
    if (cache->owners_dirty) {
        nvn_hm_clear(&cache->owners,NULL);
        for (VkRtMeshRecord *m=cache->head;m;m=m->next) { m->owner_next=nvn_hm_get(&cache->owners,&m->identity.owner);nvn_hm_put(&cache->owners,&m->identity.owner,m); }
        cache->owners_dirty=0;
    }
    return nvn_hm_get(&cache->owners,&owner);
}
const VkRtMeshRecord *vk_rt_mesh_cache_for_chunk(VkRtMeshCache *cache,const RtSceneChunk *chunk,
    uint32_t model,uint32_t mesh,uint32_t pass) {
    if (!cache || !chunk) return NULL;
    if (!cache->memo) { cache->memo=calloc(CHUNK_MEMO,sizeof *cache->memo);cache->structure++; }
    ChunkMemo *memo=NULL;
    if (cache->memo) {
        uint64_t h=(chunk->owner^chunk->generation*0x9e3779b97f4a7c15ull^chunk->engine)+((uint64_t)model<<32|mesh)*0xff51afd7ed558ccdull+pass;
        h^=h>>29;h*=0xc4ceb9fe1a85ec53ull;h^=h>>32;
        memo=cache->memo+(h&(CHUNK_MEMO-1));
        if (memo->structure==cache->structure && memo->owner==chunk->owner && memo->generation==chunk->generation && memo->engine==chunk->engine &&
            memo->model==model && memo->mesh==mesh && memo->pass==pass && memo->kind==chunk->native_kind) return memo->shared?memo->shared->record:memo->record;
        *memo=(ChunkMemo){chunk->owner,chunk->generation,chunk->engine,cache->structure,model,mesh,pass,chunk->native_kind,NULL,NULL};
    }
    const VkRtMeshRecord *own=vk_rt_mesh_cache_find(cache,chunk->owner,chunk->generation,model,mesh,pass);
    if (own && (!chunk->engine || (own->identity.engine==chunk->engine && own->identity.kind==chunk->native_kind))) {
        if (memo) memo->record=own;
        return own;
    }
    if (!chunk->engine || chunk->native_kind==RT_NATIVE_DRAW_OBJECT) return NULL;
    shared_index(cache);SharedKey key={chunk->engine,model,mesh,pass,chunk->native_kind};
    const Shared *found=nvn_hm_get(&cache->shared,&key);
    if (memo) memo->shared=found;
    return found?found->record:NULL;
}
static void release(VkRtMeshRecord *m,uint64_t fence) {
    if (m->bindings && --m->bindings->references) return;
    free(m->bindings);m->bindings=NULL;
    vk_rt_preparation_release(m->preparation,fence);m->preparation=NULL;
    vk_rt_material_snapshot_free(&m->vertex);vk_rt_material_snapshot_free(&m->fragment);
    if (fence) vk_rt_resources_retire(m->resources,fence);else vk_rt_resources_destroy(m->resources);
    m->resources=NULL;
}
// The same vertex data: everything but what belongs to the one draw (its number
// within the frame, its first instance and where its per-instance streams lie
// this frame). A record kept from an older frame has those of that frame, as
// the record of a mesh that is no longer drawn always had.
static int same_source(const RtVertexFetch *a,const RtVertexFetch *b) {
    RtVertexFetch x=*a,y=*b;x.draw=y.draw=0;x.first_instance=y.first_instance=0;
    for (unsigned i=0;i<32;i++) if (x.attributes[i].instance && y.attributes[i].instance==x.attributes[i].instance) {
        x.attributes[i].address=y.attributes[i].address=0;x.attributes[i].bytes=y.attributes[i].bytes=0;
        x.attributes[i].offset=y.attributes[i].offset=0;
    }
    return !memcmp(&x,&y,sizeof x);
}
int vk_rt_mesh_cache_capture(VkRtMeshCache *c,VkExec *ex,const RtNativeDraw *identity,
    const RtVertexFetch *source,uint32_t primitive,uint32_t restart,uint32_t restart_index,uint64_t frame,
    const GfxShader *vertex,const GfxShader *fragment,const VkRtMaterialSnapshot *material,
    const VkRtResources *material_resources) {
    if (!c || !ex || !identity || !identity->valid || !identity->generation || !source || !source->vertices ||
        !vertex || !fragment || (material && !material_resources)) return 0;
    uint32_t outputs=gfx_shader_outputs(fragment,NULL);
    int forward=(outputs&1) && !(outputs&~3u);
    if (forward || gfx_shader_discards(fragment)) vk_rt_material_pair_cache_request(fragment,vertex,NULL,NULL);
    Key key=key_of(identity);VkRtMeshRecord *previous=nvn_hm_get(&c->meshes,&key);
    if (previous && previous->frame==frame && (!previous->derived || ex->native_recipe) &&
        !(ex->native_preparation && !previous->preparation)) return 1;
    // The record is what the mesh is evaluated from while the frame does not
    // draw it. Taking it again on every frame it is drawn was a third of the
    // render thread at a busy place; a record of the same program and vertex
    // data is kept for some frames (a different number for each mesh, so that
    // they are not all taken again on one frame). XCX_RT_RECIPE_FRAMES=1: every frame.
    static int keep=-1;
    if (keep<0) { const char *v=getenv("XCX_RT_RECIPE_FRAMES");keep=v?atoi(v):8;if (keep<1) keep=1; }
    if (keep>1 && previous && previous->frame<frame) {
        // Which condition takes the record again, counted for XCX_RT_RECIPE_PROBE=1.
        static uint32_t why[12];static int probe=-1;
        if (probe<0) { const char *v=getenv("XCX_RT_RECIPE_PROBE");probe=v && !strcmp(v,"1"); }
        unsigned reason=0;
        if (frame-previous->frame>=(uint64_t)keep+(identity->mesh*7u+identity->model*13u)%(uint32_t)keep) reason=1;
        else if (previous->vertex_shader!=vertex || previous->fragment_shader!=fragment) reason=2;
        else if (previous->primitive!=primitive || previous->restart!=restart || previous->restart_index!=restart_index) reason=3;
        else if (previous->derived!=(ex->native_recipe!=0)) reason=4;
        else if (previous->forward!=forward) reason=5;
        else if (!same_source(&previous->source,source)) reason=6;
        else if (ex->native_preparation) reason=7;
        else if (previous->lighting_stencil!=rt_lighting_stencil_write(ex->pipe.ds,ex->st_ref,ex->st_wmask)) reason=8;
        if (probe) {
            why[reason]++;static uint64_t reported;
            if (frame>=reported+600) {
                reported=frame;
                rt_log("rt recipe: frame=%llu kept %u; taken again: age %u program %u primitive %u derived %u forward %u source %u preparation %u stencil %u",
                    (unsigned long long)frame,why[0],why[1],why[2],why[3],why[4],why[5],why[6],why[7],why[8]);
                memset(why,0,sizeof why);
            }
        }
        if (!reason) return 1;
    }
    int state;uint32_t reason;VkRtMaterial *pipeline=vk_rt_vertex_cache_request(vertex,&state,&reason);
    if (state<0) return 0;
    VkRtMaterial *fragment_pipeline=vk_rt_material_cache_request(fragment,&state,&reason);
    if (state<0) return 0;
    VkRtMeshRecord next={.identity=*identity,.source=*source,.primitive=primitive,.restart=restart,
        .restart_index=restart_index,.frame=frame,.vertex_shader=vertex,.fragment_shader=fragment,.derived=ex->native_recipe!=0,.forward=forward};
    next.lighting_stencil=rt_lighting_stencil_write(ex->pipe.ds,ex->st_ref,ex->st_wmask);
    next.polygon_cull=ex->pipe.poly.cull;next.polygon_ccw=ex->pipe.poly.front==NVN_FRONT_FACE_CCW;
    next.blend=rt_material_blend_capture(ex->pipe.blend[0],ex->pipe.color,ex->pipe.chmask,0,ex->blend_color);
    next.bindings=calloc(1,sizeof *next.bindings);if (!next.bindings) return 0;next.bindings->references=1;
    next.resources=vk_rt_resources_create_compact(vk_ctx());
    if (!next.resources || !vk_exec_material_snapshot(ex,vertex,pipeline,next.resources,&next.vertex) ||
        !(material && material->pipeline?
          vk_exec_material_copy(ex,material,material_resources,next.resources,0,&next.fragment):
          vk_exec_material_snapshot(ex,fragment,fragment_pipeline,next.resources,&next.fragment))) {
        release(&next,ex->fence);return 0;
    }
    next.preparation=vk_rt_preparation_retain(ex->native_preparation?ex->native_preparation:previous?previous->preparation:NULL);
    VkRtMeshRecord *record=previous?previous:malloc(sizeof *record);int structural=!previous;
    if (!record) { release(&next,ex->fence);return 0; }
    if (previous) {
        next.next=previous->next;next.owner_next=previous->owner_next;next.engine_next=previous->engine_next;
        structural=previous->identity.engine!=identity->engine || previous->identity.kind!=identity->kind;
        release(previous,ex->fence);
    } else { next.next=c->head;c->head=record;nvn_hm_put(&c->meshes,&key,record);c->owners_dirty=1; }
    *record=next;captured(c,record,structural);return 1;
}
void vk_rt_mesh_cache_siblings(VkRtMeshCache *cache,VkExec *ex,const VkRtMeshRecord *original,const RtNativeGeometryBatch *batch) {
    if (!cache || !ex || !original || !original->bindings || !batch || batch->count<2 ||
        original->identity.kind!=RT_NATIVE_DRAW_PROP || (original->identity.model_flags&4)) return;
    const RtNativeGeometry *source=batch->geometry;
    const RtVertexFetch *fetch=&original->source;
    if (source->model!=original->identity.model || source->mesh!=original->identity.mesh || source->index_type>2 ||
        source->count!=fetch->vertices || source->primitive!=original->primitive ||
        source->index_address!=fetch->indices || (1u<<source->index_type)!=fetch->index_size ||
        fetch->base_vertex || fetch->first) return;
    // The native routine replaces stream zero. Additional vertex streams
    // must not be silently rebased to it; only per-instance streams are separate.
    unsigned attributes=0;
    for (unsigned i=0;i<32;i++) if ((fetch->mask&(1u<<i)) && (fetch->attributes[i].format&63) && !fetch->attributes[i].instance) {
        const RtVertexAttribute *a=fetch->attributes+i;
        if (a->address!=source->vertex_address || a->bytes!=source->vertex_bytes || a->stride!=source->stride) return;
        attributes++;
    }
    if (!attributes) return;
    for (uint32_t i=1;i<batch->count;i++) {
        const RtNativeGeometry *g=batch->geometry+i;
        if (g->index_type>2 || !g->count || !g->vertex_address || !g->index_address || !g->stride || !g->vertex_bytes ||
            g->primitive<4 || g->primitive>6) continue;
        VkRtMeshRecord next=*original;
        next.identity.model=g->model;next.identity.mesh=g->mesh;
        Key key=key_of(&next.identity);VkRtMeshRecord *old=nvn_hm_get(&cache->meshes,&key);
        if (old && old->frame==original->frame) continue;
        VkRtMeshRecord *record=old?old:malloc(sizeof *record);int structural=!old;if (!record) continue;
        next.source.indices=g->index_address;next.source.index_bytes=(uint64_t)g->count*(1u<<g->index_type);
        next.source.count=next.source.vertices=g->count;next.source.index_size=1u<<g->index_type;
        next.source.topology=next.source.source_vertices=0;next.source.segments=next.source.segment_bytes=0;
        next.primitive=g->primitive;next.derived=1;
        for (unsigned k=0;k<32;k++) if ((next.source.mask&(1u<<k)) && (next.source.attributes[k].format&63) && !next.source.attributes[k].instance) {
            next.source.attributes[k].address=g->vertex_address;next.source.attributes[k].bytes=g->vertex_bytes;next.source.attributes[k].stride=g->stride;
        }
        next.bindings->references++;
        if (old) {
            next.next=old->next;next.owner_next=old->owner_next;next.engine_next=old->engine_next;
            structural=old->identity.engine!=next.identity.engine || old->identity.kind!=next.identity.kind;
            release(old,ex->fence);
        } else { next.next=cache->head;cache->head=record;nvn_hm_put(&cache->meshes,&key,record);cache->owners_dirty=1; }
        *record=next;captured(cache,record,structural);
    }
}
void vk_rt_mesh_cache_prune(VkRtMeshCache *c,const RtSceneSnapshot *scene,uint64_t fence) {
    if (!c) return;
    // One owner lookup per record, instead of searching every scene chunk for
    // every mesh. Generation changes distinguish an address reused on reload.
    nvn_hmap owners;nvn_hm_init(&owners,sizeof(uint64_t));
    if (scene) for (uint32_t i=0;i<scene->count;i++) nvn_hm_put(&owners,&scene->chunks[i]->owner,scene->chunks[i]);
    VkRtMeshRecord **slot=&c->head;
    while (*slot) {
        VkRtMeshRecord *record=*slot;const RtSceneChunk *owner=nvn_hm_get(&owners,&record->identity.owner);
        if (owner && owner->generation==record->identity.generation && (!owner->engine ||
            (owner->engine==record->identity.engine && owner->native_kind==record->identity.kind))) { slot=&record->next;continue; }
        Key key=key_of(&record->identity);nvn_hm_del(&c->meshes,&key);*slot=record->next;
        release(record,fence);free(record);c->index_dirty=1;c->structure++;c->owners_dirty=1;
    }
    free(owners.keys);free(owners.vals);
}
const VkRtMeshRecord *vk_rt_mesh_cache_find(const VkRtMeshCache *c,uint64_t owner,uint64_t generation,
    uint32_t model,uint32_t mesh,uint32_t pass) {
    if (!c) return NULL;Key key={owner,generation,model,mesh,pass,0};return nvn_hm_get(&c->meshes,&key);
}
int vk_rt_mesh_refresh(const VkRtMeshRecord *mesh,VkExec *ex,VkRtResources *resources,
    VkRtMaterialSnapshot *vertex,VkRtMaterialSnapshot *fragment) {
    if (!mesh || !vertex || !fragment) return 0;
    VkRtMaterialSnapshot vs=mesh->vertex,fs=mesh->fragment;
    vs.pipeline=vk_rt_vertex_cache_request(mesh->vertex_shader,NULL,NULL);
    fs.pipeline=vk_rt_material_cache_request(mesh->fragment_shader,NULL,NULL);
    if (!vs.pipeline || !fs.pipeline) return 0;
    if (!vk_exec_material_copy(ex,&vs,mesh->resources,resources,1,vertex) ||
        !vk_exec_material_copy(ex,&fs,mesh->resources,resources,1,fragment)) {
        vk_rt_material_snapshot_free(vertex);vk_rt_material_snapshot_free(fragment);return 0;
    }
    return 1;
}
void vk_rt_mesh_cache_destroy(VkRtMeshCache *c) {
    if (!c) return;
    while (c->head) { VkRtMeshRecord *next=c->head->next;release(c->head,0);free(c->head);c->head=next; }
    free(c->meshes.keys);free(c->meshes.vals);free(c->engines.keys);free(c->engines.vals);
    free(c->shared.keys);free(c->shared.vals);free(c->owners.keys);free(c->owners.vals);free(c->memo);entries_free(c);free(c);
}
