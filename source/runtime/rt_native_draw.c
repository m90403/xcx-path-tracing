#include "rt_native_draw.h"
#include "rt_scene_state.h"
#include "rt_native_buffer.h"
#include "rt_bone_palette.h"
#include "cpu.h"
#include "host.h"
#include "cfg.h"
#include "platform/platform.h"
#include <string.h>
#include <stdlib.h>
#include <fenv.h>

static _Thread_local RtNativeDraw current;
static _Thread_local Cpu current_input;
const RtNativeDraw *rt_native_draw_current(void) { return current.valid?&current:NULL; }
const Cpu *rt_native_draw_input(void) { return current.valid?&current_input:NULL; }
void rt_native_draw_end(void) { memset(&current,0,sizeof current); }
static int read_at(uint64_t address,void *data,size_t bytes) {
    return address>=0x10000 && address<RT_ADDRESS_LIMIT && bytes<=RT_ADDRESS_LIMIT-address && plat_mem_read(address,data,bytes);
}
void rt_native_draw_begin(Cpu *cpu,int alternate) {
    rt_native_draw_end();
    if (!cpu || !rt_scene_observer_enabled() || !cfg_bool("XCX_RT_HYBRID")) return;
    // Native 0x9adb00 / 0x9adcd8 both call 0x98f1c0 with this mesh and
    // the original instance-stream offset/count. Their batch registers differ.
    uint64_t owner=cpu->x[20],context=cpu->x[0],batch=cpu->x[alternate?21:23],mesh=cpu->x[1];
    RtNativeDraw value={.owner=owner,.instance_offset=(uint32_t)cpu->x[2],.instances=(uint32_t)cpu->x[4],.pass=(uint32_t)alternate};
    if (!rt_scene_identity(owner,&value.generation,&value.group)) return;
    uint64_t engine=0,models=0,base=0,owner_engine=0;uint16_t model;uint32_t record[3];
    if (!read_at(context+0x10,&engine,8) || !read_at(owner+0x58,&owner_engine,8) || engine!=owner_engine ||
        !read_at(batch+0xc,&model,2) || !read_at(engine+0x178,&models,8) ||
        !read_at(models+68ull*model,record,sizeof record) || !read_at(engine+0x18,&base,8)) return;
    if (base>UINT64_MAX-record[0]) return;base+=record[0];
    if (mesh<base || (mesh-base)%64 || (mesh-base)/64>=record[1] ||
        !read_at(mesh+0x14,&value.material,4) || !read_at(engine+0xc0,&value.vertex_object,8)) return;
    value.engine=engine;value.model=model;value.model_flags=record[2];
    if (record[2]&4) {
        // 0x98f598 binds this pool slice; the native batch stores its index at
        // +0x12. The buffer object begins at pool+0x38 (0x9e5f80).
        // Keep the batch identity even when this mesh does not bind a palette:
        // private discovery can visit another animated mesh in the same model.
        // Evaluation replaces only an actual binding to this owner and slice.
        uint64_t render=0,uploads=0,pool=0,slices=0;uint16_t index=0;uint32_t allocated=0,slice[2];
        if (read_at(context+8,&render,8) && read_at(render+0x98,&uploads,8) &&
            read_at(uploads+0x40,&pool,8) && read_at(batch+0x12,&index,2) &&
            (int16_t)index>=0 && read_at(pool+8,&allocated,4) && index<allocated &&
            read_at(pool+0x30,&slices,8) && read_at(slices+8ull*index,slice,sizeof slice)) {
            value.animation_buffer=pool+0x38;value.animation_offset=slice[0];
        }
    }
    uint32_t mesh_flags=0;
    if (read_at(mesh,&mesh_flags,4) && (mesh_flags&4)) {
        uint64_t pool=0,slices=0;uint16_t first=0,channel=0;uint32_t allocated=0,slice[2];
        uint64_t render=0,uploads=0;
        if (read_at(context+8,&render,8) && read_at(render+0x98,&uploads,8) &&
            read_at(uploads+0x40,&pool,8) && read_at(pool+8,&allocated,4) &&
            read_at(batch+0x10,&first,2) && read_at(mesh+0x1e,&channel,2) &&
            (uint32_t)first+channel<allocated && read_at(pool+0x30,&slices,8) &&
            read_at(slices+8ull*((uint32_t)first+channel),slice,sizeof slice)) {
            value.auxiliary_buffer=pool+0x38;value.auxiliary_offset=slice[0];value.auxiliary_channel=channel;
        } else return;
    }
    value.mesh=(uint32_t)((mesh-base)/64);value.valid=1;current=value;current_input=*cpu;
}

typedef struct { uint64_t begin,end;uint32_t model,flags; } TerrainRange;
static _Thread_local struct {
    uint64_t owner,generation,engine,models,base;
    uint32_t count,used,kind;
    TerrainRange *ranges;
} terrain;
static int compare_range(const void *a,const void *b) {
    const TerrainRange *x=a,*y=b;return (x->begin>y->begin)-(x->begin<y->begin);
}
static void native_model_draw(Cpu *cpu,int object) {
    rt_native_draw_end();
    if (!cpu || !rt_scene_observer_enabled() || !cfg_bool("XCX_RT_HYBRID")) return;
    // All eight submissions in 0x9ab82c..0x9abc14 retain the terrain owner
    // in x21, after 0x9f483c selects its resident vertex group. Unlike props,
    // these draws do not have a packed per-instance matrix stream.
    RtNativeDraw value={.owner=cpu->x[object?0:21],.instances=1,
        .kind=object?RT_NATIVE_DRAW_OBJECT:RT_NATIVE_DRAW_TERRAIN};
    if (!rt_scene_identity(value.owner,&value.generation,&value.group)) return;
    if (object) { uint16_t pass;if (!read_at(value.owner+0x10e,&pass,2)) return;value.pass=pass; }
    uint64_t engine=0,owner_engine=0,models=0,base=0,mesh=cpu->x[1];uint32_t count=0;
    if (!read_at(cpu->x[0]+0x10,&engine,8) || !read_at(value.owner+(object?0x10:0x68),&owner_engine,8) ||
        engine!=owner_engine || !read_at(engine+0x178,&models,8) || !read_at(engine+0x180,&count,4) ||
        !read_at(engine+0x18,&base,8) || !count || models>=RT_ADDRESS_LIMIT ||
        (uint64_t)count*68>RT_ADDRESS_LIMIT-models) return;
    // Index each contiguous native owner once, rather than scanning every
    // model for every mesh draw. Reload generations invalidate pointer reuse.
    if (terrain.owner!=value.owner || terrain.generation!=value.generation || terrain.engine!=engine ||
        terrain.models!=models || terrain.base!=base || terrain.count!=count || terrain.kind!=value.kind) {
        size_t bytes;if (__builtin_mul_overflow((size_t)count,sizeof(TerrainRange),&bytes)) return;
        TerrainRange *ranges=malloc(bytes);if (!ranges) return;uint32_t used=0;
        for (uint32_t i=0;i<count;i++) {
            uint32_t record[3];
            if (!read_at(models+68ull*i,record,sizeof record) || base>=RT_ADDRESS_LIMIT ||
                record[0]>RT_ADDRESS_LIMIT-base || (uint64_t)record[1]*64>RT_ADDRESS_LIMIT-base-record[0]) {
                free(ranges);return;
            }
            if (record[1]) ranges[used++]=(TerrainRange){base+record[0],base+record[0]+64ull*record[1],i,record[2]};
        }
        qsort(ranges,used,sizeof *ranges,compare_range);
        // A shared/overlapping range has no unique native model identity.
        for (uint32_t i=1;i<used;i++) if (ranges[i-1].end>ranges[i].begin) { free(ranges);return; }
        free(terrain.ranges);terrain.ranges=ranges;terrain.owner=value.owner;terrain.generation=value.generation;
        terrain.engine=engine;terrain.models=models;terrain.base=base;terrain.count=count;terrain.used=used;terrain.kind=value.kind;
    }
    uint32_t lo=0,hi=terrain.used;
    while (lo<hi) { uint32_t mid=lo+(hi-lo)/2;if (terrain.ranges[mid].begin<=mesh) lo=mid+1;else hi=mid; }
    if (!lo) return;const TerrainRange *range=terrain.ranges+lo-1;
    if (mesh>=range->end || (mesh-range->begin)%64 || !read_at(mesh+0x14,&value.material,4) ||
        !read_at(engine+0xc0,&value.vertex_object,8)) return;
    value.engine=engine;value.model=range->model;value.model_flags=range->flags;
    if (object) {
        uint64_t container=0,buffers=0;int32_t count=0;
        // 0xa00f20 indexes 56-byte native buffer owners. Entry zero is the
        // object's own transform; alternate entries use per-part transforms.
        if (read_at(engine+0x90,&container,8) && read_at(container,&buffers,8) &&
            read_at(container+8,&count,4) && count>0 && cpu->x[2]<(uint32_t)count)
            value.transform_buffer=buffers+56*cpu->x[2];
    }
    value.mesh=(uint32_t)((mesh-range->begin)/64);value.valid=1;current=value;current_input=*cpu;
}
void rt_native_draw_terrain(Cpu *cpu) { native_model_draw(cpu,0); }
void rt_native_draw_object(Cpu *cpu) { native_model_draw(cpu,1); }
void rt_native_object_lifetime(Cpu *cpu,int initialized) {
    if (!cpu || !cfg_bool("XCX_RT_HYBRID")) return;
    // 0x99b5b8 constructs the native render object. Both completed exits retain
    // it in x19. 0x99c40c releases its geometry, bones and material resources.
    // Lifetime is unrelated to its camera-dependent raster draw list.
    uint64_t owner=cpu->x[initialized?19:0];
    rt_scene_remove(owner);
    if (initialized) {
        static uint64_t serial;uint64_t generation=__atomic_add_fetch(&serial,1,__ATOMIC_RELAXED);
        rt_scene_publish(owner,generation,UINT32_MAX,0,0,0,NULL,NULL);
    }
}
static int object_meshes(uint64_t owner,RtSceneMesh **out,uint32_t *count) {
    *out=NULL;*count=0;
    uint64_t heads=0,nodes=0,engine=0,header=0,models=0,base=0,parts=0,container=0,buffers=0;
    uint32_t model_count=0,node_count=0,part_count=0;
    int32_t buffer_count=0;float root[16],opacity;uint32_t object_flags=0;
    if (!read_at(owner+0x1a8,&heads,8)) return 0;
    if (!heads) return 1; // Construction has not populated native draw lists.
    if (!read_at(owner+0x1b0,&nodes,8) || !read_at(owner+0x10,&engine,8) ||
        !read_at(engine+0x20,&header,8) || !read_at(header+0x5c,&node_count,4) ||
        !read_at(header+0x74,&part_count,4) || !read_at(owner+0x148,&parts,8) ||
        !read_at(engine+0x178,&models,8) || !read_at(engine+0x180,&model_count,4) ||
        !read_at(engine+0x18,&base,8) || !read_at(owner+0x90,root,sizeof root) ||
        !read_at(owner+0x100,&opacity,4) || !read_at(owner+0x114,&object_flags,4) ||
        !read_at(engine+0x90,&container,8) || !read_at(container,&buffers,8) ||
        !read_at(container+8,&buffer_count,4) || buffer_count<=0) return 0;
    // The original root opacity can come from the model's common fade record.
    if ((object_flags&0x40) && opacity==1) {
        uint64_t fade;uint16_t active;
        if (!read_at(engine+0x148,&fade,8) || !read_at(fade+0x22,&active,2)) return 0;
        if (active && !read_at(fade+0x24,&opacity,4)) return 0;
    }
    // Native 0x99b890 allocates header+0x5c eight-byte nodes, followed by
    // nine list heads per model. 0x99f0ac walks those lists independently of
    // the camera test in 0x9a0570. Preserve membership and alternate parts.
    size_t bytes;if (__builtin_mul_overflow((size_t)node_count,8u,&bytes)) return 0;
    uint32_t *links=malloc(bytes?bytes:1);uint8_t *visited=calloc(node_count?node_count:1,1);
    if (!links || !visited || (bytes && !read_at(nodes,links,bytes))) { free(links);free(visited);return 0; }
    size_t capacity=0;int ok=0;
    for (uint32_t model=0;model<model_count;model++) {
        uint32_t record[2];uint64_t lists[9];
        if (!read_at(models+68ull*model,record,sizeof record) || !read_at(heads+72ull*model,lists,sizeof lists)) goto done;
        for (uint32_t pass=0;pass<9;pass++) {
            memset(visited,0,node_count);uint64_t node=lists[pass];
            while (node) {
                if (node<nodes || (node-nodes)%8 || (node-nodes)/8>=node_count) goto done;
                uint32_t id=(uint32_t)((node-nodes)/8);if (visited[id]) goto done;visited[id]=1;
                uint32_t mesh=links[2ull*id],next=links[2ull*id+1],transform=0;
                float world[16],alpha=opacity;memcpy(world,root,sizeof world);
                if (mesh>=record[1] || next>node_count) goto done;
                uint64_t address=base+record[0]+64ull*mesh;uint32_t flags;
                if (address<base || !read_at(address,&flags,4)) goto done;
                if ((flags&0x100) && parts) {
                    uint16_t part;uint32_t state;
                    if (!read_at(address+0x22,&part,2) || part>=part_count ||
                        !read_at(parts+176ull*part+0xa0,&state,4)) goto done;
                    if (state&1) {
                        int16_t index;uint64_t matrix;
                        if (!read_at(parts+176ull*part+0xac,&index,2) || index<0 || index>=buffer_count ||
                            !read_at(parts+176ull*part+0xa8,&alpha,4) ||
                            !read_at(parts+176ull*part+0x10,&matrix,8) || !read_at(matrix,world,sizeof world)) goto done;
                        transform=(uint32_t)index;
                    }
                }
                node=next?nodes+8ull*(next-1):0;
                if (alpha<=0) continue; // The native part upload/draw skips invisible parts.
                if (*count==capacity) {
                    size_t size=capacity?capacity*2:32;
                    if (size>UINT32_MAX || size>SIZE_MAX/sizeof(RtSceneMesh)) goto done;
                    void *grown=realloc(*out,size*sizeof(RtSceneMesh));if (!grown) goto done;*out=grown;capacity=size;
                }
                RtSceneMesh *selected=*out+(*count)++;
                *selected=(RtSceneMesh){.model=model,.mesh=mesh,.pass=pass,.transform=transform,
                    .transform_buffer=buffers+56ull*transform,.opacity=alpha};
                memcpy(selected->world,world,sizeof world);
            }
        }
    }
    ok=1;
done:
    free(links);free(visited);if (!ok) { free(*out);*out=NULL;*count=0; }return ok;
}
static int object_pose(uint64_t owner,uint64_t generation,const float world[16],const RtSceneMesh *meshes,uint32_t mesh_count) {
    int16_t bones=0;
    if (!read_at(owner+0x68,&bones,2) || bones<0) return 0;
    if (!bones) return rt_scene_publish_object_meshes(owner,generation,world,NULL,0,meshes,mesh_count);
    uint64_t engine=0,header=0,base=0,lists=0,remap=0,binds=0,poses=0,container=0,buffers=0;
    int32_t ring=-1,palettes=0,skeleton=0,buffer_count=0;
    if (!read_at(owner+0x10,&engine,8) || !read_at(engine+0x20,&header,8) ||
        !read_at(header+0x24,&palettes,4) || palettes<0 || !read_at(header+0x54,&skeleton,4) || skeleton<=0 ||
        !read_at(0x70027681f0ull,&ring,4) || ring<0 || ring>1 ||
        !read_at(owner+0x78+8ull*(unsigned)ring,&poses,8) || !read_at(owner+0x70,&remap,8) ||
        !read_at(owner+0x130,&binds,8) || !read_at(owner+0x38,&lists,8) ||
        !read_at(engine+0x18,&base,8) || !read_at(engine+0x98,&container,8) ||
        !read_at(container,&buffers,8) || !read_at(container+8,&buffer_count,4) || buffer_count<palettes) return 0;
    size_t bytes;if (__builtin_mul_overflow((size_t)palettes,sizeof(RtSceneBuffer),&bytes)) return 0;
    RtSceneBuffer *copies=calloc(1,bytes);if (palettes && !copies) return 0;
    uint32_t used=0;int ok=0;
    for (int32_t i=0;i<palettes;i++) {
        uint32_t list[2];RtNativeBufferRef ref;
        if (!read_at(lists+8ull*(unsigned)i,list,sizeof list) || list[1]>INT32_MAX ||
            !rt_native_buffer_owner(buffers+56ull*(unsigned)i,&ref) ||
            (uint64_t)list[1]*48>ref.size ||
            __builtin_mul_overflow((size_t)list[1],(size_t)48,&bytes)) goto done;
        if (!list[1]) continue;
        float *data=malloc(bytes);if (!data) goto done;
        copies[used++]=(RtSceneBuffer){ref.owner,ref.generation,bytes,data};
        for (uint32_t j=0;j<list[1];j++) {
            uint16_t bone,binding;float pose[16],bind[16];
            if (base>UINT64_MAX-list[0]-2ull*j ||
                !read_at(base+list[0]+2ull*j,&bone,2) || bone>=(unsigned)bones ||
                !read_at(remap+2ull*bone,&binding,2) || binding>=(unsigned)skeleton ||
                !read_at(poses+64ull*bone,pose,sizeof pose) ||
                !read_at(binds+184ull*binding+0x38,bind,sizeof bind) ||
                !rt_bone_palette_matrix(data+12ull*j,pose,bind)) goto done;
        }
    }
    ok=rt_scene_publish_object_meshes(owner,generation,world,copies,used,meshes,mesh_count);
done:
    for (uint32_t i=0;i<used;i++) free((void*)copies[i].data);
    free(copies);return ok;
}
void rt_native_object_update(Cpu *cpu) {
    if (!cpu || !cfg_bool("XCX_RT_HYBRID")) return;
    uint64_t owner=cpu->x[19],generation;uint32_t group;
    if (!rt_scene_identity(owner,&generation,&group) || group!=UINT32_MAX) return;
    fenv_t environment;fegetenv(&environment);
    // 0x99ca00 completes the native object's current affine transform; the
    // alternate 0x99cdbc path resets resource/pose state before its exit too.
    // 0x99e4c0 consumes +0x90/+0xa0/+0xb0/+0xc0 as its columns.
    // Copy it into the queued scene snapshot, never read a moving native object
    // later on the Vulkan replay thread.
    float world[16];RtSceneMesh *meshes=NULL;uint32_t count=0;
    if (!read_at(owner+0x90,world,64) || !object_meshes(owner,&meshes,&count) || !object_pose(owner,generation,world,meshes,count))
        rt_scene_publish(owner,generation,group,0,0,0,NULL,NULL);
    free(meshes);
    fesetenv(&environment);
}
