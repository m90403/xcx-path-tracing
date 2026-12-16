// Experimental hardware sun visibility. Capture the original vertex stage, including
// skinning, then instance its view-space BLAS into a world-aligned, camera-relative TLAS using the
// same camera snapshot as the rays. No guest gameplay state is changed.
// Hybrid mode combines native-lifetime-selected resident geometry, original
// dynamic vertex evaluation and material-aware cutout/transparent traversal.
// The legacy sun-only mode retains its original opaque capture path.
#include <stdatomic.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "cfg.h"
#include "pt_options.h"
#include "graphics_quality.h"
#include "host.h"
#include "vk_rt_sun.h"
#include "vk_rt_material.h"
#include "vk_rt_resources.h"
#include "vk_rt_mesh.h"
#include "vk_rt_preparation.h"
#include "vk_rt_reserve.h"
#include "vk_rt_native.h"
#include "rt_material_gather.h"
#include "rt_material_facing.h"
#include "vk_dlss.h"
#include "vk_rt_sun_shaders.h"
#include "rt_sun_resolve.h"
#include "rt_world_space.h"
#include "rt_scene_state.h"
#include "rt_native_lights.h"
#include "rt_prop_cache.h"
#include "platform/platform.h"
#ifdef _WIN32
#include <windows.h>
#endif
// Every getenv below names a start-up switch by a string literal (cfg.h, cfg_env).
#define getenv cfg_env

// Allocation granularity, not total scene coverage. Pages grow on demand and are
// retained until shutdown. All active pages participate in one TLAS and ray query.
#define RT_VERTICES (4194303u)
#define RT_CUTOUT_VERTICES (1048575u)
#define RT_NVN_FS 1 // VkExec stores NVN stages, not the translator's GFX_STAGE_FS (4).
typedef struct { VkBuffer b; VmaAllocation a; VkDeviceAddress address; uint64_t bytes; } Buffer;
typedef struct VaryingPage {
    struct VaryingPage *next;
    Buffer buffer;
    uint64_t capacity,used;
} VaryingPage;
typedef struct {
    VkDeviceAddress geometry,varyings;
    RtNativeDraw native;
    uint32_t vertices,first_vertex;
    const GfxShader *vertex_shader,*fragment_shader;
    const RtVertexCaptureLayout *layout;
    VkRtMaterial *material_pipeline;
    VkRtMaterialSnapshot material_snapshot,vertex_snapshot,colour_snapshot;
    RtMaterialGeometry material_geometry;
    struct OmmEntry *omm; // leaf draw: its opacity bake
} CapturedMaterialDraw;
// Opacity micromaps for cut-out draws without native identity (leaves). One entry a mesh, baked once for the
// triangles of one instance by the cut-out program itself (vk_rt_native.c record_bakes); every baked entry lies in
// one micromap, and a leaf page's index buffer names an entry's triangles for each instance of its draws.
typedef struct { uint64_t draw_key,inputs;uint32_t count,prim,program,pad; } OmmKey;
// state: 0 seen, 1 baking (space taken), 2 baked, 3 in the micromap
typedef struct OmmEntry { uint32_t triangles,level,first,baked,state;uint64_t data,job_frame,seen; } OmmEntry;
typedef struct { uint32_t first_triangle,triangles,instances,draw;OmmEntry *entry; } OmmDraw;
enum { OMM_DATA_BYTES=128u<<20,OMM_TRIANGLES=1u<<21,OMM_JOBS=4,OMM_CELLS_A_FRAME=1u<<20,OMM_SAMPLES=4,
    OMM_KEEP_FRAMES=300 }; // a mesh no draw named for this long gives its space up when the store is full (omm_compact)
typedef struct Page {
    struct Page *next;
    Buffer clip, geometry, store, scratch;
    VkAccelerationStructureKHR blas;
    VkDeviceAddress scratch_address;
    uint32_t capacity, vertices, previous_vertices,cutout;
    uint32_t refits;   // updates of blas since it was last built
    uint32_t clip_dirty,moving_opaque,caster_mask,scenery_opaque;
    // Micromap pages by caster class (grass, scenery or moving object).
    uint32_t leaf,omm_use,omm_count,omm_capacity,omm_usages;
    OmmDraw *omm_draws;Buffer omm_index;uint64_t omm_serial,omm_hash;
    VkAccelerationStructureTrianglesOpacityMicromapEXT omm;VkMicromapUsageEXT omm_usage[13];
    uint64_t layout, previous_layout;
    uint64_t (*draw_identity)[7];
    uint32_t identity_capacity,identity_count,previous_identity_count,identity_changes[7];
} Page;
// pad identifies a native forward layer; zero denotes the opaque surface.
// Overlay and opaque passes of one mesh must not replace each other.
typedef struct { uint64_t owner,generation;uint32_t model,mesh,placement,pad; } DynamicKey;
// Match a material pass to geometry that already supplied ray coverage.
// draw_key includes the index address and base vertex for indexed draws.
typedef struct { uint64_t depth,position,draw;uint32_t count,instances; } CoverageKey;
typedef struct DynamicMesh {
    struct DynamicMesh *next;
    DynamicKey key;
    Page *page;
    int active;
    uint64_t skip_until;
    uint32_t kind;
    Buffer varying_cache;
    VkRtMaterialSnapshot vertex,fragment,traversal,colour;
    RtMaterialGeometry material;
} DynamicMesh;
typedef struct {
    Buffer instances, store, scratch;
    VkAccelerationStructureKHR as;
    VkDeviceAddress scratch_address;
    uint32_t capacity, previous_count;
    uint64_t resident_serial;
} Top;
typedef struct { Buffer store; VkAccelerationStructureKHR as; VkDeviceAddress address; } PropGpuMesh;
static struct {
    VkCtx *c;
    VmaPool traversal_pools[VK_MAX_MEMORY_TYPES];
    VkMemoryPriorityAllocateInfoEXT traversal_priority;
    PlatMutex traversal_pool_lock;
    int tried, ready, enabled, mode, capture, capturing, resolve, overflow, done;
    uint64_t frame;
    uint32_t vertices, draws, excluded, unavailable;
    uint32_t resolve_seen, resolve_missing_uniforms, unavailable_resolves, variants_seen;
    uint64_t resolve_variant;
    int coverage;
    int allow_update, prefer_fast_trace, failed;
    Page *pages, *page,*capture_pages[7];
    uint32_t page_count, active_pages, page_limit, vertex_limit;
    uint64_t scratch_alignment;
    Buffer build_scratch;
    uint64_t build_scratch_required;
    uint64_t primitive_limit;
    VaryingPage *varying_pages,*varying_page;
    CapturedMaterialDraw *material_draws;
    uint32_t material_draw_count,material_draw_capacity;
    uint64_t full_varying_bytes,retained_varying_bytes;
    uint32_t retained_capture_draws;
    // Vertices of this frame's captured draws that kept full varying capture, by the first reason
    // capture_native_inputs gave up (index in its order of checks).
    uint64_t capture_refused[10];
    // Why a draw has no material for the ray scene: 1 no varying layout, 2 layout wider than the device limit,
    // 3 no material program, 4 varyings do not link, 5 snapshot refused. Vertices per cause, a readout.
    uint64_t no_material[6];int no_material_why,no_material_state;uint32_t no_material_reason;
    uint32_t refused_outputs;uint64_t refused_by_outputs[4]; // not-eligible indices: outputs 0, 0x55, 0x15, other
    uint64_t mesh_refused[6]; // indices offered without a mesh source: cache, eligible, native draw, source, topology, vertex sources
    const GfxShader *capture_vs,*capture_fs;
    const RtVertexCaptureLayout *capture_layout;
    VkRtMaterial *capture_material;
    VkRtMaterialSnapshot capture_snapshot,capture_vertex,capture_colour;
    VkPipeState capture_state;
    int capture_native;
    VkRtMaterial **warm_capture_programs;uint32_t warm_capture_count,warm_capture_capacity;
    RtMaterialGeometry capture_geometry;
    VkRtResources *material_resources;
    uint64_t material_fence;
    VkRtMeshCache *mesh_cache;
    DynamicMesh *dynamic_meshes;
    nvn_hmap dynamic_map,replaced,depth_coverage;
    uint32_t equal_captured,equal_covered;
    int omm,omm_dirty,omm_cleared,omm_full;uint64_t omm_compacted_frame;uint64_t omm_cells_baked,omm_cells_logged;
    PFN_vkCreateMicromapEXT create_micromap;PFN_vkDestroyMicromapEXT destroy_micromap;
    PFN_vkGetMicromapBuildSizesEXT micromap_sizes;PFN_vkCmdBuildMicromapsEXT build_micromaps;
    nvn_hmap omm_entries;Buffer omm_data,omm_data_other,omm_triangles,omm_store;VkMicromapEXT omm_micromap;
    VkDeviceAddress omm_data_base,omm_triangle_base;
    VkMicromapTriangleEXT *omm_records;
    uint64_t omm_data_used,omm_serial,omm_jobs_frame;
    uint32_t omm_triangle_count,omm_uploaded,omm_levels[13],omm_job_count,omm_recorded,omm_job_triangles[OMM_JOBS];
    VkRtNativeBake omm_jobs[OMM_JOBS];OmmEntry *omm_job_entries[OMM_JOBS];
    uint32_t dynamic_count,dynamic_cutouts,dynamic_capacity;
    Buffer dynamic_input,dynamic_output;
    uint64_t dynamic_cache_bytes;
    VkDescriptorSetLayout dynamic_set,instance_set;VkPipelineLayout instance_layout;VkPipeline instance_pipeline;
    VkPipelineLayout dynamic_layout;
    VkPipeline dynamic_pipeline;
    RtVertexFetch mesh_source;
    uint32_t mesh_primitive,mesh_draw_index;
    uint64_t mesh_prune_frame,mesh_prune_revision;
    int mesh_pending,mesh_eligible;
    int hybrid_capture;
    VkRtNative *hybrid;
    const GfxShader *lighting_fragment;
    RtHybridLight *local_lights;
    VkDescriptorImageInfo local_flags;
    VkDescriptorImageInfo native_environment;
    uint32_t local_light_count,local_light_capacity;
    int hybrid_resolve;
    int sunless_resolve,sunless; // scene built at a lighting draw of a frame without a sun pass (night, interiors)
    VkImage forward_target;
    Top top;
    const RtPropCache *prop_cache;
    Buffer prop_vertices,prop_indices,prop_scratch;
    // World-space sky map of the path tracer (rt_sky_map.glsl) and what its capture needs from this frame's lighting draw.
    Buffer view;uint64_t view_frame;uint32_t view_w,view_h;
    Buffer sky;VkDescriptorImageInfo sky_depth;float sky_world[3][4],sky_projection[2];uint64_t sky_frame;
    PropGpuMesh *props;
    uint32_t prop_mesh_count,prop_instances,prop_cutouts,total_instances;
    int props_ready,props_failed,props_state;
    PlatThread *props_worker;
    VkDescriptorSetLayout convert_set, trace_set;
    VkPipelineLayout convert_layout, trace_layout;
    VkPipeline convert, trace;
    VkDescriptorSetLayout ao_set;
    VkPipelineLayout ao_layout;
    VkPipeline ao;
    int ao_enabled, ao_resolve, ao_done, scene_ready;
    int path; // rt_path: path-traced lighting instead of the fixed hybrid sample sets
    unsigned sun_samples, ao_samples;
    float sun_angle, ao_radius, ao_strength;
    VkSampler sampler;
    VkImageView depth_view;
    VkImageView normal_view;
    uint32_t width, height;
    float uniforms[39][4];
    float camera[14][4];
    FILE *probe_draws;
    int probe;
    int camera_seen, camera_mismatch, light_fixed;
    float world_sun[3];
    float resolved_sun[4];
    PFN_vkCmdBindTransformFeedbackBuffersEXT bind_xfb;
    PFN_vkCmdBeginTransformFeedbackEXT begin_xfb;
    PFN_vkCmdEndTransformFeedbackEXT end_xfb;
    PFN_vkCreateAccelerationStructureKHR create_as;
    PFN_vkDestroyAccelerationStructureKHR destroy_as;
    PFN_vkGetAccelerationStructureBuildSizesKHR sizes;
    PFN_vkGetAccelerationStructureDeviceAddressKHR address;
    PFN_vkCmdBuildAccelerationStructuresKHR build;
    PFN_vkCmdPushDescriptorSetKHR push;
} R;

// SPIR-V decorations only: keep the original instructions and all their data inputs.
// Transform feedback captures gl_Position before clipping/perspective division:
// Vulkan spec, Vertex Post-Processing / Transform Feedback.
uint32_t *vk_rt_sun_patch(const uint32_t *w, uint64_t n, uint64_t *out,const RtVertexCaptureLayout *capture) {
    if (!vk_ctx() || !vk_ctx()->has_rt_sun || n<5) return NULL;
    if (capture && cfg_bool("XCX_RT_HYBRID") && capture->stride<=vk_ctx()->rt_varying_stride) {
        uint32_t *full=rt_vertex_capture_patch_layout(w,n,out,capture,vk_ctx()->rt_varying_stride);
        if (full) return full;
        // The allocator expects this exact layout. Do not silently publish a
        // position-only shader and later decode uninitialized varying data.
        return NULL;
    }
    uint32_t entry=0, block=0, member=0, var=0, pointer=0;
    for (uint64_t i=5;i<n;) {
        uint32_t len=w[i]>>16, op=w[i]&65535;
        if (!len || i+len>n) return NULL;
        if (op==15 && len>=4 && w[i+1]==0) entry=w[i+2]; // Vertex
        if (op==72 && len==5 && w[i+3]==11 && w[i+4]==0) block=w[i+1],member=w[i+2];
        if (op==16 && len>=3 && w[i+2]==11) return NULL; // already Xfb
        i+=len;
    }
    if (!entry || !block) return NULL;
    for (uint64_t i=5;i<n;i+=w[i]>>16)
        if ((w[i]&65535)==32 && w[i+2]==3 && w[i+3]==block) pointer=w[i+1];
    for (uint64_t i=5;i<n;i+=w[i]>>16)
        if ((w[i]&65535)==59 && w[i+1]==pointer && w[i+3]==3) var=w[i+2];
    if (!var) return NULL;
    uint32_t *p=malloc((n+18)*4); if (!p) return NULL;
    memcpy(p,w,20); uint64_t k=5; int cap=0,mode=0,deco=0;
    for (uint64_t i=5;i<n;) {
        uint32_t len=w[i]>>16,op=w[i]&65535;
        if (!cap && op!=17) { p[k++]=(2u<<16)|17; p[k++]=53; cap=1; } // TransformFeedback
        if (!mode && op!=17 && op!=10 && op!=11 && op!=14 && op!=15 && op!=16) {
            p[k++]=(3u<<16)|16; p[k++]=entry; p[k++]=11; mode=1;
        }
        if (!deco && op>=19 && op<=39) {
            p[k++]=(4u<<16)|71; p[k++]=var; p[k++]=36; p[k++]=0; // XfbBuffer
            p[k++]=(4u<<16)|71; p[k++]=var; p[k++]=37; p[k++]=16; // XfbStride
            p[k++]=(5u<<16)|72; p[k++]=block; p[k++]=member; p[k++]=35; p[k++]=0; // Offset
            deco=1;
        }
        memcpy(p+k,w+i,len*4); k+=len; i+=len;
    }
    *out=k; return p;
}

static VmaPool traversal_pool(const VkBufferCreateInfo *buffer) {
    const char *option=getenv("XCX_RT_AS_PRIORITY");
    if (!R.c->has_memory_priority || !(buffer->usage&VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR) ||
        (option && !strcmp(option,"0"))) return NULL;
    VmaAllocationCreateInfo allocation={.usage=VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE,
        .requiredFlags=VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT};
    uint32_t type;
    if (vmaFindMemoryTypeIndexForBufferInfo(R.c->vma,buffer,&allocation,&type)!=VK_SUCCESS || type>=VK_MAX_MEMORY_TYPES) return NULL;
    // Prop BLAS creation runs on a worker while captured geometry is built on
    // replay. Publish each pool once, and retain its allocation chain until
    // both paths and their fence-retired resources have finished.
    plat_mutex_lock(&R.traversal_pool_lock);
    if (!R.traversal_pools[type]) {
        if (!R.traversal_priority.sType) R.traversal_priority=(VkMemoryPriorityAllocateInfoEXT){
            .sType=VK_STRUCTURE_TYPE_MEMORY_PRIORITY_ALLOCATE_INFO_EXT,.priority=1.0f};
        VmaPoolCreateInfo info={.memoryTypeIndex=type,.pMemoryAllocateNext=&R.traversal_priority};
        VmaPool fresh=NULL;
        if (vmaCreatePool(R.c->vma,&info,&fresh)==VK_SUCCESS) {
            R.traversal_pools[type]=fresh;
            rt_log("rt traversal memory: device-local pool type=%u priority=1; full BLAS/TLAS coverage retained",type);
        }
    }
    VmaPool pool=R.traversal_pools[type];
    plat_mutex_unlock(&R.traversal_pool_lock);
    return pool;
}
static int buffer(Buffer *b, VkDeviceSize size, VkBufferUsageFlags usage, const void *data) {
    VkBufferCreateInfo ci={.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,.size=size,
        .usage=usage|VK_BUFFER_USAGE_SHADER_DEVICE_ADDRESS_BIT,.sharingMode=VK_SHARING_MODE_EXCLUSIVE};
    VmaAllocationCreateInfo ai={.usage=VMA_MEMORY_USAGE_AUTO,
        .flags=data ? VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT|VMA_ALLOCATION_CREATE_MAPPED_BIT : 0};
    if (!data) ai.pool=traversal_pool(&ci);
    VmaAllocationInfo info;
    VkResult allocated=vmaCreateBuffer(R.c->vma,&ci,&ai,&b->b,&b->a,&info);
    if (allocated!=VK_SUCCESS && ai.pool) {
        rt_log("rt traversal memory: priority allocation failed (%d), retaining ordinary allocation path",allocated);
        ai.pool=NULL;allocated=vmaCreateBuffer(R.c->vma,&ci,&ai,&b->b,&b->a,&info);
    }
    if (allocated!=VK_SUCCESS) return 0;
    b->bytes=size;
    if (data) { memcpy(info.pMappedData,data,(size_t)size); vmaFlushAllocation(R.c->vma,b->a,0,size); }
    VkBufferDeviceAddressInfo ad={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=b->b};
    b->address=vkGetBufferDeviceAddress(R.c->device,&ad);
    return b->address!=0;
}
static void free_buffer(Buffer *b) {
    if (b->b) vmaDestroyBuffer(R.c->vma,b->b,b->a);
    memset(b,0,sizeof *b);
}
static void retire_build_scratch(void *arg) { Buffer *b=arg;free_buffer(b);free(b); }
static int reserve_build_scratch_bytes(VkExec *ex,uint64_t required) {
    if (R.build_scratch.bytes>=required) return 1;
    Buffer next={0};
    if (!buffer(&next,required,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,NULL)) { free_buffer(&next);return 0; }
    if (R.build_scratch.b) {
        Buffer *old=malloc(sizeof *old);if (!old) { free_buffer(&next);return 0; }
        *old=R.build_scratch;vk_completion_add(ex->fence,retire_build_scratch,old);
    }
    R.build_scratch=next;return 1;
}
static int reserve_build_scratch(VkExec *ex) { return reserve_build_scratch_bytes(ex,R.build_scratch_required); }
static VkDeviceAddress build_scratch_address(void) {
    return (R.build_scratch.address+R.scratch_alignment-1)&~(R.scratch_alignment-1);
}
static void synchronize_build_scratch(VkCommandBuffer cb) {
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask=VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
        .srcAccessMask=VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR|VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
        .dstStageMask=VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
        .dstAccessMask=VK_ACCESS_2_ACCELERATION_STRUCTURE_READ_BIT_KHR|VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR};
    VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(cb,&dependency);
}
static void free_varying_page(void *data) {
    VaryingPage *page=data;free_buffer(&page->buffer);free(page);
}
// Retained native inputs can remove a large instanced draw from a capture page.
// Reclaim its unused capacity without moving any in-flight GPU address. The
// previous frame's entire occupancy fits; future larger draws use normal growth.
static VaryingPage *resize_varying_page(VaryingPage *page,uint64_t fence) {
    const uint64_t quantum=64ull*1024*1024;
    if(!page || !fence || !page->used || page->used>UINT64_MAX-(quantum-1))return page;
    uint64_t capacity=(page->used+quantum-1)&~(quantum-1);
    if(capacity>=page->capacity || page->capacity-capacity<quantum)return page;
    VaryingPage *fresh=calloc(1,sizeof *fresh);if(!fresh)return page;
    fresh->capacity=capacity;fresh->next=page->next;
    if(!buffer(&fresh->buffer,capacity,VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT|
        VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_SRC_BIT,NULL)) {
        free_varying_page(fresh);return page;
    }
    vk_completion_add(fence,free_varying_page,page);return fresh;
}
static int reserve_varyings(VkExec *ex,uint64_t vertices) {
    if (!R.capture_layout) return 1;
    uint64_t bytes=R.capture_native?0:vertices*R.capture_layout->stride;
    if ((!bytes && !R.capture_native) || bytes>R.c->rt_varying_buffer_size) return 0;
    // Draw order changes with visibility. Search all retained tails instead of
    // abandoning each tail when the next draw does not fit. These ranges remain
    // immutable until the frame ends; selecting a different page changes no
    // address already recorded in a material or transform-feedback command.
    VaryingPage *page=NULL;
    VaryingPage **unused=NULL;
    for (VaryingPage **slot=&R.varying_pages;*slot;slot=&(*slot)->next) {
        VaryingPage *candidate=*slot;
        if (bytes<=candidate->capacity-candidate->used &&
            (!page || candidate->capacity-candidate->used<page->capacity-page->used)) page=candidate;
        if (!candidate->used && (!unused || candidate->capacity>(*unused)->capacity)) unused=slot;
    }
    if (!page && bytes) {
        VaryingPage *fresh=calloc(1,sizeof *fresh);if (!fresh) return 0;
        fresh->capacity=bytes>64*1024*1024?bytes:64*1024*1024;
        if (fresh->capacity>R.c->rt_varying_buffer_size) fresh->capacity=R.c->rt_varying_buffer_size;
        if (!buffer(&fresh->buffer,fresh->capacity,VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT|
            VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_SRC_BIT,NULL)) { free_varying_page(fresh);return 0; }
        if (unused) {
            // Only an empty page may be replaced. Occupied pages can still be
            // referenced by subsequent ray passes in this same submission.
            page=*unused;fresh->next=page->next;*unused=fresh;
            vk_completion_add(ex->fence,free_varying_page,page);
        } else { fresh->next=R.varying_pages;R.varying_pages=fresh; }
        page=fresh;
    }
    R.varying_page=page;
    if (R.material_draw_count==R.material_draw_capacity) {
        uint64_t capacity=R.material_draw_capacity?(uint64_t)R.material_draw_capacity*2:256;
        if (capacity>UINT32_MAX || capacity>SIZE_MAX/sizeof *R.material_draws) return 0;
        CapturedMaterialDraw *draws=realloc(R.material_draws,(size_t)capacity*sizeof *draws);
        if (!draws) return 0;R.material_draws=draws;R.material_draw_capacity=(uint32_t)capacity;
    }
    return 1;
}
static void free_page(void *arg) {
    Page *p=arg;
    if (p->blas) R.destroy_as(R.c->device,p->blas,NULL);
    free_buffer(&p->clip); free_buffer(&p->geometry);
    free_buffer(&p->store); free_buffer(&p->scratch);free_buffer(&p->omm_index);free(p->omm_draws);free(p->draw_identity); free(p);
}
static void free_top(void *arg) {
    Top *t=arg;
    if (t->as) R.destroy_as(R.c->device,t->as,NULL);
    free_buffer(&t->instances); free_buffer(&t->store); free_buffer(&t->scratch);
    free(t);
}
// Leaf micromaps decide (opaque or transparent cells, see rtBakeStore) unless XCX_RT_OMM_EXACT=1 asks for the
// earlier behaviour, in which a cell is transparent or unknown and the cut-out program answers every ray.
static int omm_opaque(void) { static int v=-1;if (v<0) { const char *e=getenv("XCX_RT_OMM_EXACT");v=!(e && !strcmp(e,"1")); } return v; }
static VkAccelerationStructureGeometryKHR triangles(const Page *p) {
    return (VkAccelerationStructureGeometryKHR){.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR,
        .geometryType=VK_GEOMETRY_TYPE_TRIANGLES_KHR,.flags=p->leaf && omm_opaque()?0:VK_GEOMETRY_OPAQUE_BIT_KHR,
        .geometry.triangles={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR,
            .vertexFormat=VK_FORMAT_R32G32B32_SFLOAT,.vertexData.deviceAddress=p->geometry.address,
            .vertexStride=16,.maxVertex=p->capacity-1,.indexType=VK_INDEX_TYPE_NONE_KHR,.pNext=p->omm_use?&p->omm:NULL}};
}
static VkAccelerationStructureGeometryKHR instances(const Top *t) {
    return (VkAccelerationStructureGeometryKHR){.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR,
        .geometryType=VK_GEOMETRY_TYPE_INSTANCES_KHR,
        .geometry.instances={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_INSTANCES_DATA_KHR,
            .data.deviceAddress=t->instances.address}};
}
static VkAccelerationStructureBuildGeometryInfoKHR build_info(int top, const VkAccelerationStructureGeometryKHR *g,
        VkAccelerationStructureKHR as, VkDeviceAddress scratch) {
    return (VkAccelerationStructureBuildGeometryInfoKHR){.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_GEOMETRY_INFO_KHR,
        .type=top ? VK_ACCELERATION_STRUCTURE_TYPE_TOP_LEVEL_KHR : VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR,
        .flags=(R.prefer_fast_trace ? VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR :
            VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_BUILD_BIT_KHR) |
            (R.allow_update ? VK_BUILD_ACCELERATION_STRUCTURE_ALLOW_UPDATE_BIT_KHR : 0),
        .mode=VK_BUILD_ACCELERATION_STRUCTURE_MODE_BUILD_KHR,
        .dstAccelerationStructure=as,.geometryCount=1,.pGeometries=g,.scratchData.deviceAddress=scratch};
}
// An update moves the triangles but keeps the hierarchy of the last build. A mesh that keeps its vertex count was
// never built again, however far its shape had gone from the one it was built for. XCX_RT_BLAS_REFITS: the updates
// between two builds (0: no limit, as before).
static int page_refits(const Page *p) {
    static int limit=-1;if (limit<0) { const char *v=getenv("XCX_RT_BLAS_REFITS");limit=v?atoi(v):8;if (limit<0) limit=0; }
    return R.allow_update && p->vertices && p->vertices==p->previous_vertices && p->layout==p->previous_layout &&
        (!limit || p->refits<(uint32_t)limit);
}
static VkAccelerationStructureBuildGeometryInfoKHR page_build_info(const Page *p,
        const VkAccelerationStructureGeometryKHR *g) {
    VkAccelerationStructureBuildGeometryInfoKHR info=build_info(0,g,p->blas,build_scratch_address());
    if (page_refits(p)) {
        info.mode=VK_BUILD_ACCELERATION_STRUCTURE_MODE_UPDATE_KHR; info.srcAccelerationStructure=p->blas;
    }
    return info;
}
static VkAccelerationStructureBuildGeometryInfoKHR top_build_info(const VkAccelerationStructureGeometryKHR *g) {
    VkAccelerationStructureBuildGeometryInfoKHR info=build_info(1,g,R.top.as,build_scratch_address());
    if (R.allow_update && R.total_instances && R.top.previous_count==R.total_instances) {
        info.mode=VK_BUILD_ACCELERATION_STRUCTURE_MODE_UPDATE_KHR; info.srcAccelerationStructure=R.top.as;
    }
    return info;
}
static int acceleration(int top, const VkAccelerationStructureGeometryKHR *g, uint32_t capacity,
        Buffer *store, Buffer *scratch, VkAccelerationStructureKHR *as, VkDeviceAddress *scratch_address) {
    VkAccelerationStructureBuildGeometryInfoKHR info=build_info(top,g,VK_NULL_HANDLE,0);
    VkAccelerationStructureBuildSizesInfoKHR sizes={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR};
    R.sizes(R.c->device,VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR,&info,&capacity,&sizes);
    if (!buffer(store,sizes.accelerationStructureSize,VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR,NULL)) return 0;
    VkAccelerationStructureCreateInfoKHR ci={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR,
        .buffer=store->b,.size=sizes.accelerationStructureSize,.type=info.type};
    if (R.create_as(R.c->device,&ci,NULL,as)!=VK_SUCCESS) return 0;
    uint64_t bytes=sizes.buildScratchSize>sizes.updateScratchSize?sizes.buildScratchSize:sizes.updateScratchSize;
    // Captured/dynamic BLASes and the TLAS are built serially on the replay
    // queue. Keep their individual requirements, not one scratch allocation
    // per object. The independent prop-upload worker retains its own scratch.
    if (bytes>UINT64_MAX-R.scratch_alignment) return 0;
    scratch->bytes=bytes+R.scratch_alignment;*scratch_address=0;
    if (scratch->bytes>R.build_scratch_required) R.build_scratch_required=scratch->bytes;
    return 1;
}
static void capacity_failure(const char *why) {
    // A real allocation/device limit is a persistent failure, never an oscillating
    // switch between two shadow systems as camera coverage crosses a threshold.
    if (!R.failed) rt_log("rt sun: disabled for this session: %s; native shadows retained, no truncated scene",why);
    R.failed=1; R.overflow=1;
}
static Page *allocate_page_size(uint32_t need,uint32_t minimum) {
    if (need>R.vertex_limit) return NULL;
    Page *p=calloc(1,sizeof *p); if (!p) return NULL;
    p->capacity=need>minimum?need:minimum;
    if (p->capacity>R.vertex_limit) p->capacity=R.vertex_limit;
    p->clip_dirty=p->capacity; // first use must initialize even untouched bytes
    if (!buffer(&p->clip,p->capacity*16ull,VK_BUFFER_USAGE_TRANSFORM_FEEDBACK_BUFFER_BIT_EXT|VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT|VK_BUFFER_USAGE_TRANSFER_SRC_BIT,NULL) ||
        !buffer(&p->geometry,p->capacity*16ull,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR|VK_BUFFER_USAGE_TRANSFER_SRC_BIT,NULL)) {
        free_page(p); return NULL;
    }
    VkAccelerationStructureGeometryKHR g=triangles(p);
    if (!acceleration(0,&g,p->capacity/3,&p->store,&p->scratch,&p->blas,&p->scratch_address)) {
        free_page(p); return NULL;
    }
    return p;
}
static Page *new_page(uint32_t need,uint32_t minimum) {
    if (R.page_count>=R.page_limit) return NULL;
    Page *p=allocate_page_size(need,minimum); if (!p) return NULL;
    Page **tail=&R.pages; while (*tail) tail=&(*tail)->next;
    *tail=p; R.page_count++;
    rt_log("rt sun: retained geometry page %u, capacity %u vertices",R.page_count,p->capacity);
    return p;
}
static int top_for(VkExec *ex) {
    uint32_t capacity=R.total_instances;
    if (R.top.capacity>=capacity) return 1;
    Top fresh={0};
    int ok=buffer(&fresh.instances,(VkDeviceSize)capacity*sizeof(VkAccelerationStructureInstanceKHR),VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR|VK_BUFFER_USAGE_TRANSFER_DST_BIT,NULL);
    VkAccelerationStructureGeometryKHR g=instances(&fresh);
    if (ok) ok=acceleration(1,&g,capacity,&fresh.store,&fresh.scratch,&fresh.as,&fresh.scratch_address);
    Top *old=malloc(sizeof *old);
    if (!old) {
        if (fresh.as) R.destroy_as(R.c->device,fresh.as,NULL);
        free_buffer(&fresh.instances); free_buffer(&fresh.store); free_buffer(&fresh.scratch); return 0;
    }
    if (!ok) { *old=fresh; free_top(old); return 0; }
    *old=R.top; fresh.capacity=capacity; R.top=fresh;
    // Earlier frames can still reference the old instance array and TLAS. Never
    // update their host memory or destroy them until this submission completes.
    vk_completion_add(ex->fence,free_top,old);
    return 1;
}
typedef struct {
    VkCommandBuffer cb;
    VkAccelerationStructureInstanceKHR batch[512];
    uint32_t count,offset;
} InstanceWriter;
static void flush_instances(InstanceWriter *w) {
    if (!w->count) return;
    vkCmdUpdateBuffer(w->cb,R.top.instances.b,(VkDeviceSize)w->offset*sizeof *w->batch,w->count*sizeof *w->batch,w->batch);
    w->offset+=w->count;w->count=0;
}
static void append_instance(InstanceWriter *w,const VkAccelerationStructureInstanceKHR *instance) {
    w->batch[w->count++]=*instance;
    if (w->count==512) flush_instances(w);
}
static int kills(const GfxShader *s);
// The resident part of the scene. Chunks of a scene revision are immutable, so everything that follows from them
// alone is built once per revision: the TLAS record of every placed prop mesh (without the camera), the plain row
// each has in the ray tables, and the groups of placements that share one native model mesh. A frame then touches
// the groups (a few lookups each) and the placements of groups whose native programs are resident.
// rows: the group's placements had native rows in the last frame's ray tables.
typedef struct { const RtSceneChunk *chunk;uint32_t model,mesh,ordinal,first,count;uint8_t cutout,opaque,rows; } ResidentGroup;
typedef struct { uint32_t placement,instance; } ResidentMember;
typedef struct { const RtSceneChunk *chunk;uint32_t model,mesh; } ResidentGroupKey;
static struct {
    int valid,hybrid;uint64_t signature,serial;const void *cache;
    uint32_t count,cutouts,group_count,member_count;
    size_t storage_capacity;uint32_t *group_of;
    double tlas_anchor[3];
    VkAccelerationStructureInstanceKHR *tlas;double *origin;
    uint32_t *index_count;uint8_t *cut;
    ResidentGroup *groups;ResidentMember *members;
    // Ray table rows of the props, kept across frames (blocks of table_alloc).
    RtRayInstance *instances;RtRayDraw *draws;uint32_t instance_capacity,draw_capacity;uint64_t rows_serial;
    uint32_t *dirty,dirty_count;
    // Rows that differ from the previous table build (the native rows of that build and of this one), for the upload.
    uint32_t *changed,changed_count;uint64_t rows_generation,rows_full;
} RC;
uint64_t g_resident_build_ns,g_resident_builds;
static uint32_t resident_active(void) { return R.prop_instances && RC.valid?RC.count:0; }
// The identity of the props in a snapshot: which published chunks they are, in which order.
static const RtSceneChunk **resident_held;static uint32_t resident_held_count;static uint64_t resident_built_frame;
static uint64_t resident_signature(const RtSceneSnapshot *scene) {
    uint64_t h=1469598103934665603ull;
    for (uint32_t g=0;g<scene->count;g++) {
        const RtSceneChunk *chunk=scene->chunks[g];
        if (chunk->group==UINT32_MAX) continue;
        h=(h^chunk->serial)*1099511628211ull;h^=h>>29;
    }
    return h;
}
static int resident_build(const RtSceneSnapshot *scene,uint64_t signature) {
    static uint64_t serial;
    // The groups name their chunks; the chunks are held so a build may wait while newer snapshots pass (below).
    for (uint32_t i=0;i<resident_held_count;i++) rt_scene_chunk_release(resident_held[i]);
    free(resident_held);resident_held=NULL;resident_held_count=0;
    free(RC.groups);RC.groups=NULL;RC.changed_count=0;
    RC.valid=0;RC.count=RC.cutouts=RC.group_count=RC.member_count=RC.dirty_count=0;
    const RtPropHeader *h=(const void*)R.prop_cache->data;
    const RtPropGroup *groups=(const void*)(R.prop_cache->data+h->groups);
    const RtPropMesh *meshes=(const void*)(R.prop_cache->data+h->meshes);
    uint64_t count=0;
    for (uint32_t g=0;g<scene->count;g++) {
        const RtSceneChunk *chunk=scene->chunks[g];
        if (chunk->group==UINT32_MAX) continue;
        if (chunk->group>=h->group_count || chunk->base_count!=groups[chunk->group].instance_count) return 0;
        if (chunk->part!=chunk->view_part) continue;
        const RtPropBinding *props=(const void*)(R.prop_cache->data+groups[chunk->group].props);
        for (uint32_t i=0;i<chunk->count;i++) {
            const RtScenePlacement *p=chunk->placements+i;
            if (p->prop>=groups[chunk->group].prop_count) return 0;
            for (unsigned k=0;k<16;k++) if (!isfinite(p->world[k])) return 0;
            if (p->excluded[0] || p->excluded[1] || (R.hybrid && rt_scene_placement_requires_evaluation(p))) continue;
            count+=props[p->prop].count;
        }
    }
    if (count>UINT32_MAX/2) return 0;
    size_t n=count?(size_t)count:1;
    // These are CPU-only staging arrays. Vulkan sees command-owned copies,
    // and the independently retained ray tables keep their own lifetimes.
    // Keep the high water allocation across changes in visible chunks.
    if (n>RC.storage_capacity) {
        free(RC.tlas);free(RC.origin);free(RC.index_count);free(RC.cut);
        free(RC.members);free(RC.dirty);free(RC.changed);free(RC.group_of);
        RC.storage_capacity=0;
        RC.tlas=malloc(n*sizeof *RC.tlas);RC.origin=malloc(n*3*sizeof *RC.origin);
        RC.index_count=malloc(n*sizeof *RC.index_count);RC.cut=malloc(n);
        RC.members=malloc(n*sizeof *RC.members);RC.dirty=malloc(n*sizeof *RC.dirty);
        RC.changed=malloc(n*2*sizeof *RC.changed);RC.group_of=malloc(n*sizeof *RC.group_of);
        if (!RC.tlas || !RC.origin || !RC.index_count || !RC.cut || !RC.members ||
            !RC.dirty || !RC.changed || !RC.group_of) return 0;
        RC.storage_capacity=n;
    }
    uint32_t *group_of=RC.group_of;
    nvn_hmap keys;nvn_hm_init(&keys,sizeof(ResidentGroupKey));
    uint32_t group_capacity=0,instance=0,members=0;int ok=1;
    // First count the runs, without constructing an unsorted TLAS.
    for (uint32_t g=0;ok && g<scene->count;g++) {
        const RtSceneChunk *chunk=scene->chunks[g];
        if (chunk->group==UINT32_MAX || chunk->part!=chunk->view_part) continue;
        const RtPropBinding *props=(const void*)(R.prop_cache->data+groups[chunk->group].props);
        const RtPropBinding *last=NULL;uint32_t last_model=0,last_start=0;
        for (uint32_t i=0;ok && i<chunk->count;i++) {
            const RtScenePlacement *p=chunk->placements+i;
            if (p->excluded[0] || p->excluded[1] || (R.hybrid && rt_scene_placement_requires_evaluation(p))) continue;
            const RtPropBinding *b=props+p->prop;
            const uint32_t *ids=(const void*)(R.prop_cache->data+b->meshes);
            // Consecutive placements of the same model use identical mesh
            // keys in this chunk. Transforms are still evaluated individually.
            if (b==last && p->model==last_model) {
                for (uint32_t k=0;k<b->count;k++,instance++) {
                    uint32_t group=group_of[last_start+k];
                    group_of[instance]=group;
                    if (group!=UINT32_MAX) { RC.groups[group].count++;members++; }
                }
                continue;
            }
            last=b;last_model=p->model;last_start=instance;
            for (uint32_t k=0;k<b->count;k++,instance++) {
                const RtPropMesh *mesh=meshes+ids[k];uint32_t ordinal=mesh->native_mesh&RT_PROP_MESH_ORDINAL;
                int cutout=(mesh->native_mesh&RT_PROP_MESH_CUTOUT)!=0;
                group_of[instance]=UINT32_MAX;
                if (h->version<3 || !ordinal || p->model==UINT32_MAX) continue;
                ResidentGroupKey key={chunk,p->model,ids[k]};
                uintptr_t found=(uintptr_t)nvn_hm_get(&keys,&key);
                if (!found) {
                    if (RC.group_count==group_capacity) {
                        uint32_t capacity=group_capacity?group_capacity*2:1024;void *next=realloc(RC.groups,(size_t)capacity*sizeof *RC.groups);
                        if (!next) { ok=0;break; }
                        RC.groups=next;group_capacity=capacity;
                    }
                    RC.groups[RC.group_count]=(ResidentGroup){chunk,p->model,ids[k],ordinal,0,0,(uint8_t)cutout,(uint8_t)!cutout};
                    found=++RC.group_count;nvn_hm_put(&keys,&key,(void*)found);
                }
                group_of[instance]=(uint32_t)(found-1);RC.groups[found-1].count++;members++;
            }
        }
    }
    free(keys.keys);free(keys.vals);
    if (!ok || instance!=count) return 0;
    uint32_t first=0,loose=members;
    for (uint32_t g=0;g<RC.group_count;g++) {
        RC.groups[g].first=first;first+=RC.groups[g].count;RC.groups[g].count=0;
    }
    // Emit once into the final order. Loose instances follow grouped runs,
    // with original placement order preserved inside every run.
    uint32_t source=0;
    for (unsigned r=0;r<3;r++) RC.tlas_anchor[r]=R.camera[11+r][3];
    for (uint32_t g=0;g<scene->count;g++) {
        const RtSceneChunk *chunk=scene->chunks[g];
        if (chunk->group==UINT32_MAX || chunk->part!=chunk->view_part) continue;
        const RtPropBinding *props=(const void*)(R.prop_cache->data+groups[chunk->group].props);
        for (uint32_t i=0;i<chunk->count;i++) {
            const RtScenePlacement *p=chunk->placements+i;
            if (p->excluded[0] || p->excluded[1] || (R.hybrid && rt_scene_placement_requires_evaluation(p))) continue;
            const RtPropBinding *b=props+p->prop;
            const uint32_t *ids=(const void*)(R.prop_cache->data+b->meshes);
            for (uint32_t k=0;k<b->count;k++) {
                uint32_t group=group_of[source++];
                if (group==UINT32_MAX) instance=loose++;
                else {
                    ResidentGroup *rg=RC.groups+group;
                    instance=rg->first+rg->count++;
                    RC.members[instance]=(ResidentMember){i,instance};
                }
                const RtPropMesh *mesh=meshes+ids[k];
                int cutout=(mesh->native_mesh&RT_PROP_MESH_CUTOUT)!=0;
                VkAccelerationStructureInstanceKHR *out=RC.tlas+instance;
                *out=(VkAccelerationStructureInstanceKHR){.mask=(cutout?8:2)|RT_RAY_MASK_STATIC,
                    .flags=VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR|
                        (cutout?VK_GEOMETRY_INSTANCE_FORCE_NO_OPAQUE_BIT_KHR:VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR),
                    .accelerationStructureReference=R.props[ids[k]].address,.instanceCustomIndex=ids[k]};
                // A placement with no native model or mesh ordinal cannot be
                // checked against a draw. Treat it like groups awaiting their
                // first recipe. Otherwise an invisible LOD can block both sun
                // and bounce rays (Central Melville Street). Keep the slot for
                // draw/instance indexing, and leave legacy shadow caches alone.
                if (R.hybrid && h->version>=3 && group==UINT32_MAX) {
                    out->mask=0;
                    out->accelerationStructureReference=0;
                }
                for (unsigned r=0;r<3;r++) {
                    for (unsigned c=0;c<3;c++) out->transform.matrix[r][c]=p->world[c*4+r];
                    RC.origin[(size_t)instance*3+r]=p->world[12+r];
                    out->transform.matrix[r][3]=(float)(RC.origin[(size_t)instance*3+r]-RC.tlas_anchor[r]);
                }
                RC.index_count[instance]=mesh->index_count;RC.cut[instance]=(uint8_t)cutout;RC.cutouts+=cutout;
            }
        }
    }
    if (source!=count || loose!=count) return 0;
    RC.count=(uint32_t)count;RC.member_count=members;RC.signature=signature;RC.cache=R.prop_cache;RC.hybrid=R.hybrid!=NULL;
    resident_held=malloc((scene->count?scene->count:1)*sizeof *resident_held);
    if (!resident_held) return 0;
    for (uint32_t g=0;g<scene->count;g++) { rt_scene_chunk_retain(scene->chunks[g]);resident_held[resident_held_count++]=scene->chunks[g]; }
    resident_built_frame=R.frame;
    RC.serial=++serial;RC.valid=1;
    rt_log("rt resident scene: signature %llx built: %u prop instances, %u native groups with %u placements",
        (unsigned long long)RC.signature,RC.count,RC.group_count,members);
    return 1;
}
static void barrier(VkExec *ex);
// The resident props' TLAS records, relative to an anchor point, in a buffer of their own. They were written
// anew every frame, camera-relative: 130 000 records in the Grieving Plains, 8 MiB through the command buffer,
// 1.9 ms of the render thread. Now they are uploaded when the scene revision, a group's ray state or the anchor
// (camera further than 1 km from it) changes, and rt_sun_instances.comp makes a frame's records from them.
static struct { Buffer source;uint64_t serial;double anchor[3];int valid; } RS;
static void retire_buffer(void *arg) { Buffer *b=arg;free_buffer(b);free(b); }
static uint32_t resident_changed_groups[64],resident_changed_count;
static int resident_instances_gpu(VkExec *ex,int changed,int cutout_test) {
    static int on=-1;if (on<0) { const char *v=getenv("XCX_RT_INSTANCES_GPU");on=!(v && !strcmp(v,"0")); }
    if (!on || !R.instance_pipeline || !RC.count) return 0;
    const double origin[3]={R.camera[11][3],R.camera[12][3],R.camera[13][3]};
    uint64_t bytes=(uint64_t)RC.count*sizeof(VkAccelerationStructureInstanceKHR);
    // A few groups changed their ray state: only their records (a run each) are written again.
    int partial=changed && resident_changed_count<=64;
    int upload=(changed && !partial) || !RS.valid || RS.serial!=RC.serial || RS.source.bytes<bytes;
    for (unsigned r=0;r<3 && !upload;r++) upload=fabs(origin[r]-RS.anchor[r])>1024;
    if (!upload && partial) {
        static VkAccelerationStructureInstanceKHR run[512];
        for (uint32_t c=0;c<resident_changed_count;c++) {
            const ResidentGroup *rg=RC.groups+resident_changed_groups[c];
            for (uint32_t first=0;first<rg->count;first+=512) {
                uint32_t n=rg->count-first;if (n>512) n=512;
                for (uint32_t k=0;k<n;k++) {
                    uint32_t i=RC.members[rg->first+first+k].instance;VkAccelerationStructureInstanceKHR *out=run+k;*out=RC.tlas[i];
                    if (cutout_test && RC.cut[i]) { if (cutout_test==1) out->mask=0;else out->flags=VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR|VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR; }
                    for (unsigned r=0;r<3;r++) out->transform.matrix[r][3]=(float)(RC.origin[(size_t)i*3+r]-RS.anchor[r]);
                }
                // A group's members hold consecutive instance numbers (resident_build).
                vkCmdUpdateBuffer(ex->cb,RS.source.b,(VkDeviceSize)RC.members[rg->first+first].instance*sizeof *run,n*sizeof *run,run);
            }
        }
        barrier(ex);
    }
    if (upload) {
        if (RS.source.bytes<bytes) {
            if (RS.source.b) { Buffer *old=malloc(sizeof *old);if (!old) return 0;*old=RS.source;memset(&RS.source,0,sizeof RS.source);vk_completion_add(ex->fence,retire_buffer,old); }
            RS.valid=0;
            if (!buffer(&RS.source,bytes+bytes/8,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT,NULL)) { memset(&RS.source,0,sizeof RS.source);return 0; }
        }
        memcpy(RS.anchor,origin,sizeof RS.anchor);
        // A normal rebuild already produced the final anchored records.
        // Give the queue one immutable copy instead of encoding several
        // hundred immediate updates. Never reuse the CPU staging array on
        // the GPU. Keep the old path for re-anchoring and diagnostics.
        VkDescriptorBufferInfo snapshot;
        if (!cutout_test && ex->fence && R.material_fence==ex->fence && R.material_resources &&
            !memcmp(RC.tlas_anchor,origin,sizeof origin) &&
            vk_rt_resources_data(R.material_resources,RC.tlas,bytes,&snapshot)) {
            VkBufferCopy region={snapshot.offset,0,bytes};
            vkCmdCopyBuffer(ex->cb,snapshot.buffer,RS.source.b,1,&region);
        } else {
            static VkAccelerationStructureInstanceKHR batch[512];
            for (uint32_t first=0;first<RC.count;first+=512) {
                uint32_t n=RC.count-first;if (n>512) n=512;
                for (uint32_t k=0;k<n;k++) {
                    uint32_t i=first+k;VkAccelerationStructureInstanceKHR *out=batch+k;*out=RC.tlas[i];
                    if (cutout_test && RC.cut[i]) { if (cutout_test==1) out->mask=0;else out->flags=VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR|VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR; }
                    for (unsigned r=0;r<3;r++) out->transform.matrix[r][3]=(float)(RC.origin[(size_t)i*3+r]-RS.anchor[r]);
                }
                vkCmdUpdateBuffer(ex->cb,RS.source.b,(VkDeviceSize)first*sizeof *batch,n*sizeof *batch,batch);
            }
        }
        RS.serial=RC.serial;RS.valid=1;
        barrier(ex);
    }
    struct { uint64_t source,destination;float shift[3];uint32_t count; } pc={RS.source.address,R.top.instances.address,
        {(float)(RS.anchor[0]-origin[0]),(float)(RS.anchor[1]-origin[1]),(float)(RS.anchor[2]-origin[2])},RC.count};
    vkCmdBindPipeline(ex->cb,VK_PIPELINE_BIND_POINT_COMPUTE,R.instance_pipeline);
    vkCmdPushConstants(ex->cb,R.instance_layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof pc,&pc);
    vkCmdDispatch(ex->cb,(RC.count+255)/256,1,1);
    return 1;
}
// The page mask and its shader-visible draw rows must classify each capture
// identically. An existing row without a native identity is a moving caster.
static int captured_moving(const RtNativeDraw *n) {
    return !n->valid || n->kind==RT_NATIVE_DRAW_OBJECT;
}
// Reserve separate pages for the opaque scenery that can use hardware
// intersection. The reserve-time classification is only a hint. Resident
// groups or dynamic replacements can change before building the TLAS.
static int possible_static_replacement(const RtNativeDraw *n,int current) {
    DynamicKey key={n->owner,n->generation,n->model,n->mesh,UINT32_MAX,0};
    if (nvn_hm_get(&R.replaced,&key)) return 1;
    if (!resident_active()) return 0;
    static uint64_t serial;
    static nvn_hmap groups;
    if (!groups.klen) nvn_hm_init(&groups,sizeof(DynamicKey));
    if (!RC.serial) return 1;
    if (serial!=RC.serial) {
        // Only touch the chunk pointers during the actual TLAS update.
        if (!current) return 0;
        nvn_hm_clear(&groups,NULL);
        for (uint32_t g=0;g<RC.group_count;g++) {
            const ResidentGroup *r=RC.groups+g;
            DynamicKey candidate={r->chunk->owner,r->chunk->generation,r->model,r->ordinal-1u,UINT32_MAX,0};
            nvn_hm_put(&groups,&candidate,(void*)1);
        }
        serial=RC.serial;
    }
    return nvn_hm_get(&groups,&key)!=NULL;
}
// Prove every triangle opaque and static, then exclude both current
// replacement routes. A potential resident match is enough to keep the
// original filtered queries even when its material has not finished linking.
static int hardware_static_page(const Page *p) {
    if (!p->scenery_opaque || p->leaf || p->cutout || p->moving_opaque || !R.hybrid ||
        !p->vertices || p->caster_mask!=RT_RAY_MASK_STATIC) return 0;
    uint32_t vertices=0;
    for (uint32_t i=0;i<R.material_draw_count;i++) {
        const CapturedMaterialDraw *draw=R.material_draws+i;
        if (draw->geometry<p->geometry.address || draw->geometry>=p->geometry.address+(uint64_t)p->vertices*16) continue;
        const RtNativeDraw *n=&draw->native;
        if (draw->first_vertex!=vertices || !draw->vertices || draw->vertices>p->vertices-vertices ||
            captured_moving(n) || (draw->fragment_shader && kills(draw->fragment_shader)) ||
            possible_static_replacement(n,1)) return 0;
        vertices+=draw->vertices;
    }
    return vertices==p->vertices;
}
// A confirmed hit on a wholly opaque actor page is a hardware answer for
// both sun and lighting queries. Prove the complete page has this property
// before the TLAS upload. The resident material rows are resolved later:
// reject even a potential replacement from the same owner/generation.
static int hardware_mover_page(const Page *p) {
    if (!p->moving_opaque || p->leaf || p->cutout || !R.hybrid) return 0;
    uint32_t vertices=0;
    uint64_t owner=0,generation=0;int checked=0;
    for (uint32_t i=0;i<R.material_draw_count;i++) {
        const CapturedMaterialDraw *draw=R.material_draws+i;
        if (draw->geometry<p->geometry.address || draw->geometry>=p->geometry.address+(uint64_t)p->vertices*16) continue;
        if (draw->first_vertex!=vertices || !draw->vertices || draw->vertices>p->vertices-vertices ||
            (draw->fragment_shader && kills(draw->fragment_shader))) return 0;
        vertices+=draw->vertices;
        const RtNativeDraw *n=&draw->native;
        if (!n->valid) continue;
        if (n->kind!=RT_NATIVE_DRAW_OBJECT) return 0;
        DynamicKey key={n->owner,n->generation,n->model,n->mesh,UINT32_MAX,0};
        if (nvn_hm_get(&R.replaced,&key)) return 0;
        if (resident_active() && (!checked || n->owner!=owner || n->generation!=generation)) {
            owner=n->owner;generation=n->generation;checked=1;
            for (uint32_t g=0;g<RC.group_count;g++) {
                const RtSceneChunk *chunk=RC.groups[g].chunk;
                if (chunk->owner==owner && chunk->generation==generation) return 0;
            }
        }
    }
    return vertices==p->vertices;
}
// ex: the frame's recorder; NULL from a probe, which writes every record itself.
static void update_world_instances_for(VkExec *ex,VkCommandBuffer cb) {
    // Record the snapshot into command-buffer-owned data. Updating mapped host
    // memory here would race the preceding frames' TLAS builds on the GPU.
    // 512 * 64 bytes fits vkCmdUpdateBuffer's 65536-byte per-command limit.
    InstanceWriter writer={.cb=cb};uint32_t hardware_opaque=0,shader_filtered=0;
    // Resident props come first: their instance numbers, and so their table rows, do not move when the number of
    // captured pages or dynamic meshes changes.
    // An inactive TLAS instance (address zero) retains its instance ID but
    // need not enter the hierarchy. A Vulkan UPDATE cannot change which
    // slots are active. Rebuild on a new placement list or an active flip.
    uint64_t serial=resident_active()?RC.serial:0;
    if (R.top.resident_serial!=serial) R.top.previous_count=0;
    R.top.resident_serial=serial;
    if (resident_active()) {
        // A group's surface is known from the record of its native draw. Without one (the game has not drawn the
        // model yet: a plant beyond its fade distance, a chunk that has just arrived) nothing says whether its
        // triangles are solid or leaf cards, and no ray can be given a material at it. Such a group was traced
        // as solid: meadows cast card-shaped black shadows that popped away as the player walked up and the game
        // began to draw the plants. It takes no part in rays until its record exists (state 2).
        int state_changed=0;resident_changed_count=0;
        if (R.hybrid && R.mesh_cache) {
            uint32_t unknown=0;
            for (uint32_t g=0;g<RC.group_count;g++) {
                ResidentGroup *rg=RC.groups+g;
                const VkRtMeshRecord *recipe=vk_rt_mesh_cache_for_chunk(R.mesh_cache,rg->chunk,rg->model,rg->ordinal-1,0);
                if (!recipe) recipe=vk_rt_mesh_cache_for_chunk(R.mesh_cache,rg->chunk,rg->model,rg->ordinal-1,1);
                uint8_t state=!recipe?2:rg->cutout?0:!(recipe->forward || (recipe->fragment_shader && kills(recipe->fragment_shader)));
                // A cut-out group whose placements have no native rows is traced through its captured draws
                // (the cut-out page). Its resident copy could only hand rays candidates that no program answers:
                // measured, 230 000 a frame at Talon Rock, every one dropped. It waits outside the rays (state 3).
                if (state==0 && !rg->rows) state=3;
                if (state==2) unknown+=rg->count;
                if (state==rg->opaque) continue;
                if ((state>=2)!=(rg->opaque>=2)) R.top.previous_count=0;
                rg->opaque=state;state_changed=1;
                if (resident_changed_count<64) resident_changed_groups[resident_changed_count]=g;
                resident_changed_count++;
                for (uint32_t m=0;m<rg->count;m++) {
                    VkAccelerationStructureInstanceKHR *out=RC.tlas+RC.members[rg->first+m].instance;
                    out->flags=VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR|
                        (state==1?VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR:VK_GEOMETRY_INSTANCE_FORCE_NO_OPAQUE_BIT_KHR);
                    out->mask=state>=2?0:(rg->cutout?8:2)|RT_RAY_MASK_STATIC;
                    out->accelerationStructureReference=state>=2?0:R.props[rg->mesh].address;
                }
            }
            static uint32_t logged=UINT32_MAX;
            if (unknown!=logged && !(R.frame%60)) { logged=unknown;rt_log("rt resident scene: %u of %u prop instances wait for their first native draw",unknown,RC.count); }
        }
        // The scene is traced around the camera, so only the translation of a stored record changes.
        const double origin[3]={R.camera[11][3],R.camera[12][3],R.camera[13][3]};
        // Diagnostic XCX_RT_TEST_CUTOUT_PROPS: 1 leaves cut-out props out of every ray, 2 makes them solid.
        static int cutout_test=-1;if (cutout_test<0) { const char *v=getenv("XCX_RT_TEST_CUTOUT_PROPS");cutout_test=v?atoi(v):0; }
        if (ex && resident_instances_gpu(ex,state_changed,cutout_test)) writer.offset=RC.count;
        else for (uint32_t i=0;i<RC.count;i++) {
            VkAccelerationStructureInstanceKHR *out=writer.batch+writer.count++;*out=RC.tlas[i];
            if (cutout_test && RC.cut[i]) { if (cutout_test==1) out->mask=0;else out->flags=VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR|VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR; }
            for (unsigned r=0;r<3;r++) out->transform.matrix[r][3]=(float)(RC.origin[(size_t)i*3+r]-origin[r]);
            if (writer.count==512) flush_instances(&writer);
        }
    }
    for (Page *p=R.pages;p && p->vertices;p=p->next) {
        VkAccelerationStructureDeviceAddressInfoKHR ad={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR,.accelerationStructure=p->blas};
        VkAccelerationStructureInstanceKHR instance={.mask=(p->cutout?4:1)|RT_RAY_MASK_STATIC|RT_RAY_MASK_DYNAMIC,
            .flags=VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR|VK_GEOMETRY_INSTANCE_FORCE_NO_OPAQUE_BIT_KHR,
            .accelerationStructureReference=R.address(R.c->device,&ad)};
        // A single-class page can skip traversal by the opposite sun channel
        // even if it needs shader filtering. Keep low bits, cutout evaluation
        // and the replacement check. Only proven pages use hardware opacity.
        if (R.hybrid && !p->leaf && (p->caster_mask==RT_RAY_MASK_STATIC || p->caster_mask==RT_RAY_MASK_DYNAMIC))
            instance.mask=(p->cutout?4:1)|p->caster_mask;
        if (p->leaf) {
            // The leaf page is the grass: cut-out draws without a native identity. The original draws none of it
            // into its shadow map, and its crossed cards shadowing each other turned every tuft black and made the
            // ground around it flicker as the blades sway. XCX_RT_GRASS_SHADOWS=1 lets it cast again (diagnostic).
            static int casts=-1;if (casts<0) { const char *v=getenv("XCX_RT_GRASS_SHADOWS");casts=v && !strcmp(v,"1"); }
            // A fully opaque micromap cell commits in hardware, bypassing rtRayDrawIncluded.
            // Keep object and scenery pages separate so even these hits use the right sun
            // channel (and ray start). Unknown cells still get the native material test.
            instance.mask=4|(p->leaf==2?RT_RAY_MASK_STATIC:
                p->leaf==3 || casts?RT_RAY_MASK_DYNAMIC:RT_RAY_MASK_UNSHADOWING);
        }
        if (p->leaf && omm_opaque()) instance.flags=VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR;
        if (hardware_mover_page(p) || hardware_static_page(p)) {
            instance.mask=1|(p->scenery_opaque?RT_RAY_MASK_STATIC:RT_RAY_MASK_DYNAMIC);
            instance.flags=VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR|VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR;
            hardware_opaque++;
        } else shader_filtered++;
        if (p->scenery_opaque && !(R.frame%120))
            rt_log("rt opaque scenery: frame %llu %u triangles %s",(unsigned long long)R.frame,p->vertices/3,
                (instance.flags&VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR)?"hardware":"filtered");
        if (p->moving_opaque && !(R.frame%300))
            rt_log("rt opaque movers: frame %llu %u triangles %s",(unsigned long long)R.frame,p->vertices/3,
                (instance.flags&VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR)?"hardware":"filtered");
        rt_world_transform(instance.transform.matrix,R.camera);
        append_instance(&writer,&instance);
    }
    for (DynamicMesh *m=R.dynamic_meshes;m;m=m->next) if (m->active) {
        VkAccelerationStructureDeviceAddressInfoKHR ad={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR,.accelerationStructure=m->page->blas};
        VkAccelerationStructureInstanceKHR instance={.mask=(m->page->cutout?4:1)|
                (m->kind==RT_NATIVE_DRAW_OBJECT?RT_RAY_MASK_DYNAMIC:RT_RAY_MASK_STATIC),
            .flags=VK_GEOMETRY_INSTANCE_TRIANGLE_FACING_CULL_DISABLE_BIT_KHR|
                (m->page->cutout?VK_GEOMETRY_INSTANCE_FORCE_NO_OPAQUE_BIT_KHR:VK_GEOMETRY_INSTANCE_FORCE_OPAQUE_BIT_KHR),
            .accelerationStructureReference=R.address(R.c->device,&ad)};
        rt_world_transform(instance.transform.matrix,R.camera);append_instance(&writer,&instance);
        if (m->page->cutout) shader_filtered++;else hardware_opaque++;
    }
    flush_instances(&writer);
    if (!(R.frame%300)) {
        uint32_t k=0,dynamic=0;for (DynamicMesh *m=R.dynamic_meshes;m;m=m->next) dynamic+=m->active!=0;
        for (Page *p=R.pages;p && p->vertices;p=p->next,k++)
            rt_log("rt scene pages: page %u after %u props (then %u dynamic meshes): %s, %u triangles, micromap %s",k,resident_active(),dynamic,
                p->leaf==1?"leaf":p->leaf?"cut-out with micromaps":p->cutout?"cut-out":"opaque",p->vertices/3,p->omm_use?"in use":"none");
    }
    static unsigned reports;
    if (reports++<8) rt_log("rt scene opacity: frame=%llu hardware-opaque=%u shader-filtered=%u",
        (unsigned long long)R.frame,hardware_opaque,shader_filtered);
}
static void update_world_instances(VkCommandBuffer cb) { update_world_instances_for(NULL,cb); }
static int pipeline(VkDescriptorSetLayout *set,VkPipelineLayout *layout,VkPipeline *pipeline,
                    const VkDescriptorType *types,uint32_t count,uint32_t push_size,const uint32_t *code,size_t bytes) {
    VkDescriptorSetLayoutBinding bindings[4]={0};
    for (uint32_t i=0;i<count;i++) bindings[i]=(VkDescriptorSetLayoutBinding){i,types[i],1,VK_SHADER_STAGE_COMPUTE_BIT,NULL};
    VkDescriptorSetLayoutCreateInfo si={.sType=VK_STRUCTURE_TYPE_DESCRIPTOR_SET_LAYOUT_CREATE_INFO,
        .flags=VK_DESCRIPTOR_SET_LAYOUT_CREATE_PUSH_DESCRIPTOR_BIT_KHR,.bindingCount=count,.pBindings=bindings};
    if (vkCreateDescriptorSetLayout(R.c->device,&si,NULL,set)!=VK_SUCCESS) return 0;
    VkPushConstantRange range={VK_SHADER_STAGE_COMPUTE_BIT,0,push_size};
    VkPipelineLayoutCreateInfo li={.sType=VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO,.setLayoutCount=1,
        .pSetLayouts=set,.pushConstantRangeCount=1,.pPushConstantRanges=&range};
    if (vkCreatePipelineLayout(R.c->device,&li,NULL,layout)!=VK_SUCCESS) return 0;
    VkShaderModuleCreateInfo mi={.sType=VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,.codeSize=bytes,.pCode=code};
    VkShaderModule module;
    if (vkCreateShaderModule(R.c->device,&mi,NULL,&module)!=VK_SUCCESS) return 0;
    VkComputePipelineCreateInfo pi={.sType=VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,.layout=*layout,
        .stage={.sType=VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,.stage=VK_SHADER_STAGE_COMPUTE_BIT,.module=module,.pName="main"}};
    VkResult result=vkCreateComputePipelines(R.c->device,VK_NULL_HANDLE,1,&pi,NULL,pipeline);
    vkDestroyShaderModule(R.c->device,module,NULL);
    return result==VK_SUCCESS;
}
static int init(void) {
    R.tried=1; R.c=vk_ctx();
    if (!R.c || !R.c->has_rt_sun) return 0;
    rt_prop_cache_get(); // prepare file data while the original game is loading
    R.allow_update=cfg_bool("XCX_RT_SUN_UPDATE");
    // Captured geometry serves every hybrid visibility query, not only sun
    // shadows. Keep size queries, initial builds and refits on the same policy.
    R.prefer_fast_trace=cfg_bool("XCX_RT_AS_FAST_TRACE");
    rt_log("rt AS: prefer fast %s, updates=%d",R.prefer_fast_trace?"trace":"build",R.allow_update);
    R.hybrid_capture=cfg_bool("XCX_RT_HYBRID") && R.c->rt_varying_stride;
    if (R.hybrid_capture) {
        vk_rt_material_cache_init(R.c);R.hybrid=vk_rt_native_create(R.c);
        R.mesh_cache=vk_rt_mesh_cache_create();
        nvn_hm_init(&R.dynamic_map,sizeof(DynamicKey));
        nvn_hm_init(&R.replaced,sizeof(DynamicKey));
        nvn_hm_init(&R.depth_coverage,sizeof(CoverageKey));
        if (!R.hybrid) rt_log("rt hybrid: native lighting pipeline unavailable; feature remains disabled");
    }
    int samples=cfg_int("XCX_RT_SUN_SAMPLES");
    R.sun_samples=samples>=1 && samples<=256 ? (unsigned)samples : 1;
    double angle=cfg_double("XCX_RT_SUN_ANGLE");
    R.sun_angle=isfinite(angle) && angle>=0 && angle<=10 ? tanf((float)angle*0.01745329252f) : 0;
    R.ao_enabled=cfg_bool("XCX_RT_AO");
    samples=cfg_int("XCX_RT_AO_SAMPLES");
    R.ao_samples=samples>=1 && samples<=256 ? (unsigned)samples : 32;
    double radius=cfg_double("XCX_RT_AO_RADIUS"), strength=cfg_double("XCX_RT_AO_STRENGTH");
    R.ao_radius=isfinite(radius) && radius>0 && radius<=3.402823466e38 ? (float)radius : 3;
    R.ao_strength=isfinite(strength) && strength>=0 && strength<=1 ? (float)strength : 1;
    // Path mode (docs/path-tracing-transition.md): one random path a pixel and
    // frame. Until the sun and occlusion join the path, their separate passes
    // keep a small fixed set.
    R.path=R.hybrid_capture && cfg_bool("XCX_RT_PATH");
    if (R.path) {
        // The sun's samples are fixed directions inside its disc (rt_sampling.glsl), so one sample is a
        // sharp, stable shadow and four cost 8 ms more a frame at 1080p for a four-step penumbra.
        // XCX_RT_PATH_SUN_SAMPLES (1..4, default 1) chooses; a soft sun belongs in the path history.
        const char *sun_option=getenv("XCX_RT_PATH_SUN_SAMPLES");
        unsigned sun_limit=sun_option && *sun_option>='1' && *sun_option<='4' && !sun_option[1]?(unsigned)(*sun_option-'0'):1;
        if (R.sun_samples>sun_limit) R.sun_samples=sun_limit;
        if (R.ao_samples>4) R.ao_samples=4;rt_log("rt path: path-traced lighting enabled, sun samples %u",R.sun_samples);
    }
#define PROC(field,name) R.field=(PFN_##name)vkGetDeviceProcAddr(R.c->device,#name); if (!R.field) return 0
    PROC(bind_xfb,vkCmdBindTransformFeedbackBuffersEXT);
    PROC(begin_xfb,vkCmdBeginTransformFeedbackEXT); PROC(end_xfb,vkCmdEndTransformFeedbackEXT);
    PROC(create_as,vkCreateAccelerationStructureKHR); PROC(destroy_as,vkDestroyAccelerationStructureKHR);
    PROC(sizes,vkGetAccelerationStructureBuildSizesKHR); PROC(address,vkGetAccelerationStructureDeviceAddressKHR);
    PROC(build,vkCmdBuildAccelerationStructuresKHR); PROC(push,vkCmdPushDescriptorSetKHR);
#undef PROC
    if (R.c->has_rt_omm) {
        R.create_micromap=(PFN_vkCreateMicromapEXT)vkGetDeviceProcAddr(R.c->device,"vkCreateMicromapEXT");
        R.destroy_micromap=(PFN_vkDestroyMicromapEXT)vkGetDeviceProcAddr(R.c->device,"vkDestroyMicromapEXT");
        R.micromap_sizes=(PFN_vkGetMicromapBuildSizesEXT)vkGetDeviceProcAddr(R.c->device,"vkGetMicromapBuildSizesEXT");
        R.build_micromaps=(PFN_vkCmdBuildMicromapsEXT)vkGetDeviceProcAddr(R.c->device,"vkCmdBuildMicromapsEXT");
        R.omm_records=calloc(OMM_TRIANGLES,sizeof *R.omm_records);nvn_hm_init(&R.omm_entries,sizeof(OmmKey));
        // The build wants its inputs at multiples of 256 bytes.
        R.omm=R.create_micromap && R.destroy_micromap && R.micromap_sizes && R.build_micromaps && R.omm_records &&
            buffer(&R.omm_data,(VkDeviceSize)OMM_DATA_BYTES+256,VK_BUFFER_USAGE_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT|VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT|VK_BUFFER_USAGE_TRANSFER_SRC_BIT,NULL) &&
            buffer(&R.omm_data_other,(VkDeviceSize)OMM_DATA_BYTES+256,VK_BUFFER_USAGE_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT|VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT|VK_BUFFER_USAGE_TRANSFER_SRC_BIT,NULL) &&
            buffer(&R.omm_triangles,(VkDeviceSize)OMM_TRIANGLES*sizeof(VkMicromapTriangleEXT)+256,VK_BUFFER_USAGE_MICROMAP_BUILD_INPUT_READ_ONLY_BIT_EXT|VK_BUFFER_USAGE_TRANSFER_DST_BIT,NULL);
        R.omm_data_base=(R.omm_data.address+255)&~(VkDeviceAddress)255;R.omm_triangle_base=(R.omm_triangles.address+255)&~(VkDeviceAddress)255;
        rt_log("rt opacity micromaps: %s",R.omm?"enabled for leaf geometry":"unavailable");
    }
    VkPhysicalDeviceTransformFeedbackPropertiesEXT xfb={.sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_TRANSFORM_FEEDBACK_PROPERTIES_EXT};
    VkPhysicalDeviceAccelerationStructurePropertiesKHR prop={.sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_ACCELERATION_STRUCTURE_PROPERTIES_KHR,.pNext=&xfb};
    VkPhysicalDeviceProperties2 physical={.sType=VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2,.pNext=&prop};
    vkGetPhysicalDeviceProperties2(R.c->phys,&physical);
    R.scratch_alignment=prop.minAccelerationStructureScratchOffsetAlignment;
    uint64_t limit=physical.properties.limits.maxStorageBufferRange/16;
    if (limit>xfb.maxTransformFeedbackBufferSize/16) limit=xfb.maxTransformFeedbackBufferSize/16;
    if (limit>prop.maxPrimitiveCount*3) limit=prop.maxPrimitiveCount*3;
    if (limit>UINT32_MAX) limit=UINT32_MAX;
    R.vertex_limit=(uint32_t)(limit/3*3);
    R.page_limit=(uint32_t)prop.maxInstanceCount;
    R.primitive_limit=prop.maxPrimitiveCount;
    if (!R.scratch_alignment || !R.vertex_limit || !R.page_limit) return 0;
    VkDescriptorType cv[]={VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,VK_DESCRIPTOR_TYPE_STORAGE_BUFFER};
    VkDescriptorType rt[]={VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,VK_DESCRIPTOR_TYPE_STORAGE_IMAGE};
    if (!pipeline(&R.convert_set,&R.convert_layout,&R.convert,cv,2,72,rt_sun_vertices_spv,sizeof rt_sun_vertices_spv) ||
        !pipeline(&R.trace_set,&R.trace_layout,&R.trace,rt,3,128,rt_sun_trace_spv,sizeof rt_sun_trace_spv)) return 0;
    if (!pipeline(&R.instance_set,&R.instance_layout,&R.instance_pipeline,NULL,0,32,rt_sun_instances_spv,sizeof rt_sun_instances_spv)) return 0;
    if (R.hybrid && !pipeline(&R.dynamic_set,&R.dynamic_layout,&R.dynamic_pipeline,NULL,0,40,
        rt_dynamic_vertices_spv,sizeof rt_dynamic_vertices_spv)) return 0;
    if (R.ao_enabled) {
        VkDescriptorType ao[]={VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR,VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,
            VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,VK_DESCRIPTOR_TYPE_STORAGE_IMAGE};
        if (!pipeline(&R.ao_set,&R.ao_layout,&R.ao,ao,4,112,rt_ao_trace_spv,sizeof rt_ao_trace_spv)) return 0;
    }
    VkSamplerCreateInfo si={.sType=VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO,.magFilter=VK_FILTER_NEAREST,.minFilter=VK_FILTER_NEAREST,
        .addressModeU=VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,.addressModeV=VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE,
        .addressModeW=VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE};
    if (vkCreateSampler(R.c->device,&si,NULL,&R.sampler)!=VK_SUCCESS) return 0;
    R.ready=R.enabled=1; R.mode=rt_knob("RT_SUN","0");
    rt_log(R.hybrid?
        "rt hybrid: native resident/dynamic scene and material-aware visibility initialized; F8 toggles sun shadows.":
        "rt sun: legacy opaque capture initialized; F8 toggles sun shadows.");
    rt_log("rt lighting: sun samples=%u angular-radius-tangent=%.6g; AO=%d samples=%u radius=%.6g strength=%.6g",
        R.sun_samples,R.sun_angle,R.ao_enabled,R.ao_samples,R.ao_radius,R.ao_strength);
    return 1;
}
#include "rt_native_lighting.h"
static uint64_t hash_shader(const GfxShader *s) {
    return gfx_shader_hash(s);
}
static int kills(const GfxShader *s) {
    return gfx_shader_discards(s);
}
static void coverage(int state,const char *reason) {
    if (state==R.coverage) return;
    R.coverage=state;
    rt_log("rt sun: coverage frame %llu: %s; vertices=%u unavailable-scene-draws=%u resolve-seen=%u missing-uniforms=%u unavailable-resolve-candidates=%u variant=%016llx",
        (unsigned long long)R.frame,reason,R.vertices,R.unavailable,R.resolve_seen,R.resolve_missing_uniforms,R.unavailable_resolves,(unsigned long long)R.resolve_variant);
}
static uint64_t begin_frame(uint64_t fence) {
    uint64_t frame=__atomic_load_n(&gfx_counters.frames,__ATOMIC_RELAXED)+1;
    if (R.frame!=frame) {
        if (R.vertices && !R.done && R.enabled) {
            if (R.resolve_missing_uniforms) coverage(5,"native: resolve uniforms unavailable");
            else if (R.unavailable_resolves) coverage(6,"native: resolve shader or pipeline unavailable");
            else coverage(2,"native: RT resolve draw not observed");
        }
        if (R.probe_draws) { fclose(R.probe_draws); R.probe_draws=NULL; }
        for (uint32_t i=0;i<R.material_draw_count;i++) {
            vk_rt_material_snapshot_free(&R.material_draws[i].material_snapshot);
            vk_rt_material_snapshot_free(&R.material_draws[i].vertex_snapshot);
            vk_rt_material_snapshot_free(&R.material_draws[i].colour_snapshot);
        }
        for (DynamicMesh *m=R.dynamic_meshes;m;m=m->next) {
            vk_rt_material_snapshot_free(&m->vertex);vk_rt_material_snapshot_free(&m->fragment);
            vk_rt_material_snapshot_free(&m->traversal);vk_rt_material_snapshot_free(&m->colour);m->active=0;
        }
        R.dynamic_count=R.dynamic_cutouts=0;nvn_hm_clear(&R.replaced,NULL);
        R.equal_captured=R.equal_covered=0;nvn_hm_clear(&R.depth_coverage,NULL);
        R.local_light_count=0;R.local_flags=(VkDescriptorImageInfo){0};R.native_environment=(VkDescriptorImageInfo){0};
        vk_rt_resources_retire(R.material_resources,R.material_fence);R.material_resources=NULL;R.material_fence=0;
        R.frame=frame; R.vertices=R.draws=R.excluded=R.unavailable=R.overflow=R.done=0; R.depth_view=VK_NULL_HANDLE;
        R.forward_target=VK_NULL_HANDLE;
        R.normal_view=VK_NULL_HANDLE; R.ao_resolve=R.ao_done=R.scene_ready=0;
        R.camera_seen=R.camera_mismatch=0;
        R.resolve_seen=R.resolve_missing_uniforms=R.unavailable_resolves=0; R.resolve_variant=0;
        R.page=R.pages;memset(R.capture_pages,0,sizeof R.capture_pages); R.active_pages=0;
        for (Page *p=R.pages;p;p=p->next) { p->vertices=0;p->omm_count=0; p->layout=0xcbf29ce484222325ull;
            p->previous_identity_count=p->identity_count;p->identity_count=0;
            memset(p->identity_changes,0,sizeof p->identity_changes); }
        VaryingPage **varying_slot=&R.varying_pages;
        while (*varying_slot) {
            VaryingPage *p=*varying_slot;
            if (!p->used) {
                *varying_slot=p->next;
                // A page unused throughout the preceding frame is no longer
                // part of the working set. Older submissions may still read
                // it, so retire through the current replay fence.
                vk_completion_add(fence,free_varying_page,p);
            } else {
                if(R.retained_capture_draws)p=resize_varying_page(p,fence);
                *varying_slot=p;p->used=0;varying_slot=&p->next;
            }
        }
        R.varying_page=R.varying_pages;R.material_draw_count=0;R.full_varying_bytes=R.retained_varying_bytes=0;R.retained_capture_draws=0;R.warm_capture_count=0;
        memset(R.capture_refused,0,sizeof R.capture_refused);memset(R.no_material,0,sizeof R.no_material);memset(R.mesh_refused,0,sizeof R.mesh_refused);memset(R.refused_by_outputs,0,sizeof R.refused_by_outputs);
        R.probe=0;
        const char *prefix=cfg_get("XCX_RT_SUN_PROBE"), *frames=cfg_get("XCX_RT_SUN_PROBE_FRAMES");
        unsigned lo=1800,hi=1800,step=120;
        if (frames) sscanf(frames,"%u-%u:%u",&lo,&hi,&step);
        if (prefix && *prefix && step && frame>=lo && frame<=hi && !((frame-lo)%step)) {
            char path[1024]; snprintf(path,sizeof path,"%s-%llu-draws.jsonl",prefix,(unsigned long long)frame);
            R.probe=1; R.probe_draws=fopen(path,"wb");
        }
        {   // XCX_RT_OFF_AT=<frame>: a measurement control; ray tracing and its capture stop at that frame so
            // XCX_RT_PASS_TIMES shows what the rasterised passes cost without them.
            static long long off_at=-2;if (off_at==-2) { const char *v=getenv("XCX_RT_OFF_AT");off_at=v?atoll(v):-1; }
            if (off_at>=0 && (long long)frame>=off_at && R.enabled) { R.enabled=0;rt_log("rt sun: off at frame %llu (XCX_RT_OFF_AT)",(unsigned long long)frame); }
        }
        if (R.mode==2) {
            int enabled=rt_ab();
            if (enabled!=R.enabled) rt_log("rt sun: A/B frame %llu %s",(unsigned long long)frame,enabled?"on":"off");
            R.enabled=enabled;
        }
#ifdef _WIN32
        if (!cfg_bool("XCX_PT_UI") && R.mode!=2 && (GetAsyncKeyState(VK_F8)&1)) { R.enabled=!R.enabled; rt_log("rt sun: F8 %s",R.enabled?"on":"off"); }
#endif
        pt_frame_begin();
        pt.nightWeight=0;
        if (pt.ui && R.path && pt.v.ENABLE && pt.v.MODE && pt.night) {
            float ticks=pt_scene_clock();
            pt.nightWeight=pt_night_weight(ticks);
            if (frame%600==0) rt_log("pt night frame %llu clock=%.3f weight=%.3f slider=%d",
                (unsigned long long)frame,ticks,pt.nightWeight,pt.night);
        }
        if (pt.ui && R.path) {
            // Disposable-save comparison harness only. No cfg writes.
            const char *comparison=getenv("XCX_PT_COMPARE");
            if (comparison && atoi(comparison)>0 && frame>=1024) {
                unsigned block=(unsigned)((frame-1024)/96);
                static unsigned last_block=UINT32_MAX;
                static PtOptions saved;
                // Extended run checks independent controls against the same scene.
                if (block>9 && atoi(comparison)<2) block=9;
                if (block>18) block=18;
                if (last_block!=block) {
                    if (last_block==UINT32_MAX) saved=pt.v;
                    last_block=block;pt.v=saved;
                    pt.v.ENABLE=block!=0;
                    pt.v.MODE=block>=2;
                    pt.v.VIEW=block>=3 && block<=7?(int)block-1:block==8?1:0;
                    if (block==10) pt.v.KEY=0;
                    if (block==11) pt.v.AMBIENT=100;
                    if (block==12) pt.v.CUBE=100;
                    if (block==13) pt.v.AO=100;
                    if (block==14) pt.v.NATIVE=100;
                    if (block==15) pt.v.SHADOW=100;
                    if (block==16) pt.v.SKY=1;
                    if (block==17) pt.v.SKY=2;
                    if (block<=2 || block==8 || block==9 || block>=16) pt.generation++;
                    rt_log("pt comparison frame %llu block %u enabled %d mode %d view %d",
                        (unsigned long long)frame,block,pt.v.ENABLE,pt.v.MODE,pt.v.VIEW);
                }
            }
            R.enabled=pt.v.ENABLE && pt.v.VIEW!=1;
            R.sun_samples=1u<<pt.v.SUN;
            R.sun_angle=tanf(pt.v.SOFT*0.0001745329252f);
        }
    }
    return frame;
}
void vk_rt_sun_unavailable(const VkExec *ex) {
    if (!R.ready || !R.enabled || R.failed) return;
    begin_frame(ex->fence);
    if (ex->pass_ncolor==7) R.unavailable++;
    // Candidate contract only: the shader may not have finished translating.
    if (ex->pass_ncolor==1 && (ex->ubo[RT_NVN_FS][0].size>=30*16 && ex->ubo[RT_NVN_FS][0].size<=sizeof R.uniforms) &&
        ex->pass_w==R.width && ex->pass_h==R.height) R.unavailable_resolves++;
}
// XCX_RT_PASS_TIMES=1: every 120th frame, the GPU time between changes of the render target set, to
// find GPU time that no ray-tracing pass accounts for. The marks split render passes: a readout only.
static void barrier(VkExec *ex);
typedef struct { VkCtx *c;VkQueryPool pool;uint32_t n;uint64_t frame;uint32_t draws[512];char label[512][48]; } PassMarks;
static void finish_pass_marks(void *arg) {
    PassMarks *m=arg;static uint64_t t[512];
    if (m->n>1 && vkGetQueryPoolResults(m->c->device,m->pool,0,m->n,sizeof(uint64_t)*m->n,t,sizeof(uint64_t),VK_QUERY_RESULT_64_BIT)==VK_SUCCESS)
        for (uint32_t i=0;i+1<m->n;i++) rt_log("rt pass mark: frame=%llu %s draws=%u %.3f ms",(unsigned long long)m->frame,m->label[i],
            m->draws[i],(double)(t[i+1]-t[i])*m->c->props.limits.timestampPeriod/1000000.0);
    vkDestroyQueryPool(m->c->device,m->pool,NULL);free(m);
}
static void pass_mark(VkExec *ex) {
    static int on=-1;static PassMarks *m;static uint64_t signature;
    if (on<0) { const char *o=getenv("XCX_RT_PASS_TIMES");on=o && !strcmp(o,"1"); }
    if (!on || !ex->fence) return;
    if (m && m->frame!=R.frame) {
        barrier(ex);vkCmdWriteTimestamp2(ex->cb,VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,m->pool,m->n++);
        vk_completion_add(ex->fence,finish_pass_marks,m);m=NULL;
    }
    if (!m) {
        if (R.frame%120) return;
        m=calloc(1,sizeof *m);if (!m) return;
        m->c=R.c;m->frame=R.frame;
        VkQueryPoolCreateInfo info={.sType=VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO,.queryType=VK_QUERY_TYPE_TIMESTAMP,.queryCount=512};
        if (vkCreateQueryPool(R.c->device,&info,NULL,&m->pool)!=VK_SUCCESS) { free(m);m=NULL;return; }
        barrier(ex);vkCmdResetQueryPool(ex->cb,m->pool,0,512);signature=~0ull;
    }
    uint64_t now=ex->pass_ncolor|(uint64_t)ex->pass_w<<8|(uint64_t)ex->pass_h<<24|(uint64_t)(ex->depth.format&0xfff)<<40|(uint64_t)(ex->color[0].format&0xfff)<<52;
    if (now!=signature && m->n<510) {
        barrier(ex);vkCmdWriteTimestamp2(ex->cb,VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,m->pool,m->n);
        snprintf(m->label[m->n],sizeof m->label[0],"colours=%u %ux%u depth=%d colour0=%d",ex->pass_ncolor,ex->pass_w,ex->pass_h,(int)ex->depth.format,(int)ex->color[0].format);
        m->n++;signature=now;
    }
    if (m->n) m->draws[m->n-1]++;
}
// Props the rays already have. A model whose placements all stand in the resident scene with their native rows
// had its captured draws marked replaced, after they were captured: bindings copied, vertices transformed and
// stored in a page, a table row each, every frame. Measured in the Grieving Plains: most of the G-buffer's draws.
// The keys of such groups are kept from one frame's tables to the next, and a draw of one is not captured. A group
// that stops being complete leaves the set with the tables of that frame and is captured again from the next.
// XCX_RT_CAPTURE_REPLACED=1: capture them as before.
static nvn_hmap replaced_last;static int replaced_on;static uint32_t replaced_skipped,replaced_skipped_frame;
static int replaced_skip(const VkExec *ex) {
    static int on=-1;if (on<0) { const char *v=getenv("XCX_RT_CAPTURE_REPLACED");on=!(v && !strcmp(v,"1"));nvn_hm_init(&replaced_last,sizeof(DynamicKey));replaced_on=on; }
    if (!on || !R.path || !ex->native_draw.valid || !replaced_last.n) return 0;
    DynamicKey key={ex->native_draw.owner,ex->native_draw.generation,ex->native_draw.model,ex->native_draw.mesh,UINT32_MAX,0};
    if (!nvn_hm_get(&replaced_last,&key)) return 0;
    replaced_skipped++;return 1;
}
static void timed_prepare(VkExec *ex,const VkPipeState *s) {
    vk_rt_material_snapshot_free(&R.capture_snapshot);
    vk_rt_material_snapshot_free(&R.capture_vertex);vk_rt_material_snapshot_free(&R.capture_colour);
    R.capture=R.resolve=R.ao_resolve=R.hybrid_resolve=R.sunless_resolve=0;
    R.mesh_pending=R.mesh_eligible=0;
    R.capture_layout=NULL;R.capture_vs=R.capture_fs=NULL;R.no_material_why=0;
    R.capture_material=NULL;R.capture_native=0;R.capture_state=*s;
    memset(&R.capture_geometry,0,sizeof R.capture_geometry);
    if (!cfg_bool("XCX_RT_SUN")) return;
    if (!R.tried && !init()) rt_log("rt sun: initialization failed; original shadows retained");
    if (!R.ready || R.failed) return;
    uint64_t frame=begin_frame(ex->fence);
    pass_mark(ex);
    const RtSceneSnapshot *recipe_scene=rt_scene_replaying();
    uint64_t recipe_revision=recipe_scene?recipe_scene->revision:0;
    if (R.mesh_cache && (R.mesh_prune_frame!=frame || R.mesh_prune_revision!=recipe_revision)) {
        vk_rt_mesh_cache_prune(R.mesh_cache,recipe_scene,ex->fence);
        R.mesh_prune_frame=frame;R.mesh_prune_revision=recipe_revision;
    }
    R.material_fence=ex->fence;
    if (!R.enabled) return;
    uint64_t fs_hash=s->fs?hash_shader(s->fs):0;
    if (R.hybrid && R.camera_seen && ex->pass_ncolor==1 && ex->pass_w==R.width && ex->pass_h==R.height) {
        RtHybridLight lights[4];float world[3][4];rt_world_transform(world,R.camera);
        uint32_t count=vk_exec_native_local_lights(ex,s->fs,world,lights,&R.local_flags);
        for (uint32_t i=0;i<count;i++) {
            uint32_t j=0;for (;j<R.local_light_count;j++) if (!memcmp(lights+i,R.local_lights+j,sizeof *lights)) break;
            if (j<R.local_light_count) continue;
            if (R.local_light_count==R.local_light_capacity) {
                size_t capacity=R.local_light_capacity?(size_t)R.local_light_capacity*2:32;
                if (capacity>UINT32_MAX || capacity>SIZE_MAX/sizeof *lights) break;
                void *grown=realloc(R.local_lights,capacity*sizeof *lights);if (!grown) break;
                R.local_lights=grown;R.local_light_capacity=(uint32_t)capacity;
            }
            R.local_lights[R.local_light_count++]=lights[i];
        }
    }
    // XCX_RT_SCENE_PROBE=1: what a frame without the sun resolve draw still
    // offers (lighting draws, full-screen passes of unknown shaders).
    static int scene_probe=-1;
    if (scene_probe<0) { const char *o=getenv("XCX_RT_SCENE_PROBE");scene_probe=o && !strcmp(o,"1"); }
    if (scene_probe && !(frame%120) && s->fs && ex->pass_w==R.width && ex->pass_h==R.height && R.width &&
        (rt_native_lighting_kind(fs_hash) || ex->pass_ncolor==2 || (ex->pass_ncolor==1 && ex->color[0].format==VK_FORMAT_R8G8B8A8_UNORM)))
        rt_log("rt scene probe: frame %llu fs %016llx colours=%u format0=%d lighting-kind=%d scene-ready=%d camera-seen=%d fs-uniform-bytes=%llu resolve-layout=%u",
            (unsigned long long)frame,(unsigned long long)fs_hash,ex->pass_ncolor,(int)ex->color[0].format,(int)rt_native_lighting_kind(fs_hash),
            R.scene_ready,R.camera_seen,(unsigned long long)ex->ubo[RT_NVN_FS][0].size,rt_sun_resolve_layout(fs_hash).bytes);
    // The lighting draws follow the sun pass. A frame that reaches one without
    // a sun pass has none (night, sunless interiors): the scene is then built
    // here, without the sun (XCX_RT_SUNLESS=0 keeps such frames native).
    static int sunless_allowed=-1;
    if (sunless_allowed<0) { const char *o=getenv("XCX_RT_SUNLESS");sunless_allowed=!(o && !strcmp(o,"0")); }
    int sunless_now=sunless_allowed && R.hybrid && R.path && !R.done && !R.scene_ready && R.vertices && !R.overflow && R.depth_view && R.camera_seen;
    if (R.hybrid && (R.scene_ready || sunless_now) && rt_native_lighting_kind(fs_hash) && ex->pass_ncolor==2 &&
        ex->pass_w==R.width && ex->pass_h==R.height) {
        R.hybrid_resolve=1;R.lighting_fragment=s->fs;R.forward_target=ex->color[0].image;
        R.sunless_resolve=!R.scene_ready;
    }
    // Measured final native AO filter. Replace its red visibility after the draw,
    // before the original contact-occluder draws and lighting consume the target.
    // Require this frame's complete AS and the same view; never reuse stale rays.
    if (R.ao_enabled && !(pt.ui && pt.v.MODE) && R.scene_ready && !R.ao_done && fs_hash==0xc1cd2b12788faf0dull &&
        ex->pass_ncolor==1 && ex->color[0].format==VK_FORMAT_R8G8_UNORM &&
        ex->pass_w*2==R.width && ex->pass_h*2==R.height && ex->ubo[RT_NVN_FS][0].size==0x30)
        R.ao_resolve=1;
    // Forward object draws usually follow the deferred lighting pass. Keep
    // their native bindings for next-frame ray evaluation even after resolve.
    if (R.hybrid_capture && vk_rt_sun_forward_target(ex) && ex->native_draw.valid && ex->depth.image && s->vs && s->fs &&
        !s->raster_discard && (ex->pass_ncolor==1 || ex->pass_ncolor==2)) {
        uint32_t outputs=gfx_shader_outputs(s->fs,NULL);
        if ((outputs&1) && !(outputs&~3u)) {
            R.mesh_eligible=1;R.capture_vs=s->vs;R.capture_fs=s->fs;
        }
    }
    if (R.done) return;
    RtSunResolveLayout layout=rt_sun_resolve_layout(fs_hash);
    if (ex->pass_ncolor==1 && layout.bytes && !(frame%120))
        rt_log("rt sun: resolve candidate fs %016llx area %ux%u captured %u depth %p uniform-bytes=%llu remap=%u",
            (unsigned long long)fs_hash,ex->pass_w,ex->pass_h,R.vertices,(void*)R.depth_view,
            (unsigned long long)ex->ubo[RT_NVN_FS][0].size,layout.remap);
    if (ex->pass_ncolor==7 && ex->depth.image && ex->color[2].format==VK_FORMAT_R16G16_SFLOAT &&
        ex->color[4].format==VK_FORMAT_R8G8B8A8_UNORM && s->fs && !s->raster_discard) {
        if (!vk_rt_sun_depth_candidate(ex,s)) return;
        int material=s->vs && vk_rt_sun_material_outputs(gfx_shader_outputs(s->fs,NULL));
        if (!s->ds.dw && !material) return;
        // Cache native bindings on the first draw, even if ray pipelines are
        // still compiling. Off-camera activation must not require a revisit.
        if (R.hybrid_capture && material) {
            R.mesh_eligible=1;R.capture_vs=s->vs;R.capture_fs=s->fs;
        } else if (R.hybrid_capture) {
            // Readout: the output sets of G-buffer shaders that are not taken as material sources.
            static uint32_t seen[16];static unsigned seen_count;R.refused_outputs=s->vs?gfx_shader_outputs(s->fs,NULL):0xffffffffu;
            uint32_t outputs=s->vs?gfx_shader_outputs(s->fs,NULL):0xffffffffu;unsigned i=0;
            while (i<seen_count && seen[i]!=outputs) i++;
            if (i==seen_count && seen_count<16) {
                seen[seen_count++]=outputs;
                rt_log("rt sun: G-buffer shader %016llx not a material source: outputs %#x%s",(unsigned long long)fs_hash,outputs,s->vs?"":" (no vertex shader)");
            }
        // A fragment shader without colour outputs in the G-buffer pass is the depth pre-pass: the same geometry is
        // drawn again with its material. Capturing both puts a second, material-less copy of every such surface
        // into the ray scene, coincident with the real one (XCX_RT_CAPTURE_PREPASS=1 keeps the old behaviour).
        if (R.hybrid_capture && s->vs && !gfx_shader_outputs(s->fs,NULL)) {
            const char *keep=getenv("XCX_RT_CAPTURE_PREPASS");
            if (!keep || strcmp(keep,"1")) { R.excluded++;return; }
        }
        { const char *none=getenv("XCX_RT_NO_CAPTURE");if (none && !strcmp(none,"1")) { R.excluded++;return; }
        }
        }
        if (R.hybrid_capture) R.capture_material=vk_rt_material_cache_request(s->fs,&R.no_material_state,&R.no_material_reason);
        if (kills(s->fs) && (!R.capture_material || !vk_rt_material_traversal(R.capture_material))) { R.excluded++; return; }
        const p_bind_buf *camera=&ex->ubo[0][0];
        const float *cam=camera->size==0x300 ? (const float*)vk_usnap_bytes(camera->addr,sizeof R.camera):NULL;
        if (cam) {
            if (R.camera_seen && memcmp(R.camera,cam,28*sizeof(float))) R.camera_mismatch=1;
            if (!R.camera_seen) memcpy(R.camera,cam,sizeof R.camera);
            R.camera_seen=1;
        }
        if (R.probe_draws) {
            fprintf(R.probe_draws,"{\"offset\":%u,\"vs\":\"%016llx\",\"vb\":%llu,\"camera\":[",R.vertices,
                (unsigned long long)hash_shader(s->vs),(unsigned long long)ex->vbuf[0].address);
            if (cam) for (unsigned i=0;i<56;i++) fprintf(R.probe_draws,"%s%.9g",i?",":"",cam[i]);
            fprintf(R.probe_draws,"]}\n");
        }
        if (!R.depth_view) {
            R.depth_view=vk_exec_target_view(ex->color[4].img,ex->color[4].format,VK_IMAGE_VIEW_TYPE_2D,VK_IMAGE_ASPECT_COLOR_BIT,0,0,1,0);
            R.width=ex->pass_w; R.height=ex->pass_h;
            R.normal_view=vk_exec_target_view(ex->color[2].img,ex->color[2].format,VK_IMAGE_VIEW_TYPE_2D,VK_IMAGE_ASPECT_COLOR_BIT,0,0,1,0);
        }
        if (replaced_skip(ex)) { R.excluded++;return; }
        R.capture=1;
        if (R.hybrid_capture) {
            const RtVertexCaptureLayout *layout=gfx_shader_ray_varyings_mask(s->vs,s->fs?gfx_shader_inputs(s->fs,NULL):UINT32_MAX);
            if (!layout) R.no_material_why=1;
            else if (layout->stride>R.c->rt_varying_stride) R.no_material_why=2;
            else if (!R.capture_material) R.no_material_why=3;
            if (layout && layout->stride<=R.c->rt_varying_stride) {
                R.capture_layout=layout;R.capture_vs=s->vs;R.capture_fs=s->fs;
                VkViewport vp=vk_exec_draw_viewport(ex);
                R.capture_geometry.provoking=vk_pipeline_provoking_last()?2:0;
                R.capture_geometry.viewport_scale[0]=vp.width*0.5f;
                R.capture_geometry.viewport_scale[1]=vp.height*0.5f;
                R.capture_geometry.viewport_scale[2]=(vp.maxDepth-vp.minDepth)*(s->depth_minus_w?0.5f:1);
                R.capture_geometry.viewport_bias[0]=vp.x+vp.width*0.5f;
                R.capture_geometry.viewport_bias[1]=vp.y+vp.height*0.5f;
                R.capture_geometry.viewport_bias[2]=s->depth_minus_w?(vp.minDepth+vp.maxDepth)*0.5f:vp.minDepth;
                if (R.capture_material && !rt_material_link(&R.capture_geometry,layout,vk_rt_material_interface(R.capture_material)))
                    { R.capture_material=NULL;R.no_material_why=4; }
            }
            if (kills(s->fs) && (!R.capture_layout || !R.capture_material)) { R.capture=0;R.excluded++;return; }
        }
    }
    // A measured shader identity + attachment/uniform contract, not a program serial
    // or address that changes between sessions. Unknown variants retain native shadows.
    if (s->fs && ex->pass_ncolor==1 && ex->color[0].format==VK_FORMAT_R8G8B8A8_UNORM &&
        ex->pass_w==R.width && ex->pass_h==R.height && layout.bytes) {
        R.resolve_seen++;
        const p_bind_buf *b=&ex->ubo[RT_NVN_FS][0];
        const void *bytes=b->size>=layout.bytes ? vk_usnap_bytes(b->addr,layout.bytes):NULL;
        if (rt_sun_resolve_decode(R.uniforms,bytes,b->size,layout)) {
            R.resolve=1; R.resolve_variant=fs_hash;
            if (!(R.variants_seen&layout.bit)) {
                R.variants_seen|=layout.bit;
                rt_log("rt sun: native resolve variant %016llx enabled; uniform-bytes=%llu read=%u remap=%u",
                    (unsigned long long)fs_hash,(unsigned long long)b->size,layout.bytes,layout.remap);
            }
        } else R.resolve_missing_uniforms++;
    }
}
static void timed_reserve(VkExec *ex,int prim,uint32_t count,uint32_t instances_count) {
    if (!R.capture || !R.enabled || R.overflow || count<3 || !instances_count) return;
    uint64_t vertices=0;
    if (prim==NVN_DRAW_PRIMITIVE_TRIANGLES) vertices=count/3*3ull;
    else if (prim==NVN_DRAW_PRIMITIVE_TRIANGLE_STRIP || prim==NVN_DRAW_PRIMITIVE_TRIANGLE_FAN) vertices=(count-2)*3ull;
    else return;
    if (vertices>R.vertex_limit/instances_count) {
        capacity_failure("instanced draw exceeds device geometry limits"); return;
    }
    vertices*=instances_count;
    if (vertices>UINT32_MAX-R.vertices || vertices>R.vertex_limit) {
        capacity_failure("draw exceeds device geometry limits"); return;
    }
    unsigned cutout=R.capture_fs && kills(R.capture_fs);
    // leaf: a cut-out page whose triangles can carry opacity micromaps (triangle lists). 1: draws without a native
    // identity, the grass. 2: static scenery. 3: moving objects. Measured on East Gate Plain: the 6371 native triangles,
    // without micromaps, returned three of four cut-out candidates of the bounce rays. XCX_RT_OMM_NATIVE=0: as before.
    static int native_omm=-1;if (native_omm<0) { const char *v=getenv("XCX_RT_OMM_NATIVE");native_omm=!(v && !strcmp(v,"0")); }
    unsigned leaf=0;
    if (R.omm && cutout && prim==NVN_DRAW_PRIMITIVE_TRIANGLES) {
        if (!ex->native_draw.valid) leaf=1;
        else if (native_omm) leaf=ex->native_draw.kind==RT_NATIVE_DRAW_OBJECT?3:2;
    }
    // Keep opaque actor triangles together. Other pages may mix caster
    // classes or contain a copy about to be replaced by the resident scene.
    static int split_opaque=-1;
    if (split_opaque<0) {
        const char *option=getenv("XCX_RT_OPAQUE_MOVERS");
        split_opaque=!(option && !strcmp(option,"0"));
    }
    unsigned moving=split_opaque && R.hybrid && R.capture_layout && !cutout && captured_moving(&ex->native_draw);
    static int split_scenery=-1;
    if (split_scenery<0) {
        const char *option=getenv("XCX_RT_OPAQUE_SCENERY");
        split_scenery=option && !strcmp(option,"1");
    }
    unsigned scenery=split_scenery && R.hybrid && R.capture_layout && !cutout &&
        !captured_moving(&ex->native_draw) && !possible_static_replacement(&ex->native_draw,0);
    Page *p=R.capture_pages[scenery?6:moving?5:leaf?1+leaf:cutout];
    if (!p || vertices>p->capacity-p->vertices) {
        // Occupied pages stay a prefix of the retained pool. Keep independent
        // cursors so alternating opaque/cutout draws do not allocate per draw.
        p=R.pages;while (p && p->vertices) p=p->next;
    }
    // With separate actor and scenery pages, neither opaque class needs
    // a full-size reservation for its first small draw. Overflow appends
    // another page. Larger draws still promote at the usual fence.
    uint32_t minimum=(cutout || (split_opaque && R.hybrid && R.capture_layout)) && vertices<=RT_CUTOUT_VERTICES?RT_CUTOUT_VERTICES:RT_VERTICES;
    if (minimum>R.vertex_limit) minimum=R.vertex_limit;
    if (p && (vertices>p->capacity || (!p->vertices && p->capacity<minimum))) {
        Page *fresh=allocate_page_size((uint32_t)vertices,minimum);
        if (!fresh) { capacity_failure("larger geometry page allocation"); return; }
        Page **slot=&R.pages; while (*slot!=p) slot=&(*slot)->next;
        fresh->next=p->next; *slot=fresh;
        vk_completion_add(ex->fence,free_page,p);
        p=fresh; R.top.capacity=0;
    }
    if (!p) p=new_page((uint32_t)vertices,minimum);
    if (!p) { capacity_failure("geometry page allocation or device instance limit"); return; }
    R.page=p;
    if (!p->vertices) {
        p->cutout=cutout;p->leaf=leaf;p->moving_opaque=moving;p->scenery_opaque=scenery;
        p->layout=0xcbf29ce484222325ull;
        // A capture page only receives contiguous 16-byte positions from
        // transform feedback. Clear its previous reservation, including
        // any unwritten holes, before the next use. The tail stays zero.
        // Clear other unused pages here too, sharing the render-pass break.
        // Never clear a page already used by this frame.
        if (p->clip_dirty) {
            vk_exec_barrier(ex);
            for (Page *q=p;q;q=q->next) if (!q->vertices && q->clip_dirty) {
                vkCmdFillBuffer(ex->cb,q->clip.b,0,16ull*q->clip_dirty,0);
                ex->recorded++;
                q->clip_dirty=0;
            }
            vk_exec_barrier(ex); vk_exec_pass_begin(ex); ex->dirty|=VK_EXEC_DIRTY_ALL;
        }
    }
    if (R.capture_layout && R.capture_material) {
        if (!R.material_resources) R.material_resources=vk_rt_resources_create(R.c);
        if (!R.material_resources || !vk_exec_material_snapshot(ex,R.capture_fs,R.capture_material,R.material_resources,&R.capture_snapshot))
            { R.capture_material=NULL;R.no_material_why=5; }
    }
    if (cutout && !R.capture_material) { R.capture=0;R.excluded++; }
}
void vk_rt_sun_mesh_source(VkExec *ex,int prim,const RtVertexFetch *source) {
    R.mesh_pending=0;
    uint32_t weight=source?source->count:0;
    if (!R.mesh_cache) { R.mesh_refused[0]+=weight;return; }
    if (!R.mesh_eligible) { if (R.capture) { R.mesh_refused[1]+=weight;R.refused_by_outputs[R.refused_outputs==0?0:R.refused_outputs==0x55?1:R.refused_outputs==0x15?2:3]+=weight; } return; }
    if (!ex->native_draw.valid) { R.mesh_refused[2]+=weight;return; }
    if (!source) { R.mesh_refused[3]++;return; }
    if (!rt_vertex_triangle_count(source->vertices,(uint32_t)prim,ex->prim_restart.enable && source->index_size)) { R.mesh_refused[4]+=weight;return; }
    R.mesh_source=*source;
    if (!vk_exec_vertex_sources_shader(ex,R.capture_vs,&R.mesh_source)) { R.mesh_refused[5]+=weight;return; }
    R.mesh_draw_index=R.material_draw_count;R.mesh_primitive=(uint32_t)prim;R.mesh_pending=1;
}
int vk_rt_sun_forward_target(const VkExec *ex) {
    // An output at location zero alone does not identify a surface material:
    // native depth/shadow and utility passes also have that interface. Match
    // the actual HDR destination produced by native final lighting this frame.
    return ex && R.forward_target && ex->color[0].image==R.forward_target &&
        ex->pass_w==R.width && ex->pass_h==R.height && (ex->pipe.chmask.mask&7);
}
static int timed_recipe(VkExec *ex,int prim,const RtVertexFetch *source,const GfxShader *vertex,const GfxShader *fragment) {
    if (!R.mesh_cache || !ex->native_draw.valid || !source || !cfg_bool("XCX_RT_HYBRID") ||
        !rt_vertex_triangle_count(source->vertices,(uint32_t)prim,ex->prim_restart.enable && source->index_size)) return 0;
    return vk_rt_mesh_cache_capture(R.mesh_cache,ex,&ex->native_draw,source,(uint32_t)prim,
        ex->prim_restart.enable,ex->prim_restart.index,R.frame,vertex,fragment,NULL,NULL);
}
static uint64_t capture_input_identity(const VkExec *ex,int mode) {
    // mesh_pending is reset at draw preparation and set only after a
    // successful decode of this same vertex shader and attribute bindings.
    RtVertexFetch decoded;
    const RtVertexFetch *fetch=R.mesh_pending?&R.mesh_source:&decoded;
    uint64_t hash=0xcbf29ce484222325ull;
    if(!R.mesh_pending && !vk_exec_vertex_sources_shader(ex,R.capture_vs,&decoded)) {
        // Unsupported fetch decoding must retain the conservative old identity.
        for(unsigned i=0;i<16;i++)hash=(hash^ex->vbuf[i].address)*0x100000001b3ull;
        return hash;
    }
    hash=(hash^fetch->mask)*0x100000001b3ull;
    for(unsigned i=0;i<32;i++)if(fetch->mask&(1u<<i)) {
        const RtVertexAttribute *a=fetch->attributes+i;
        if((mode==1 && a->instance) || (mode==2 && !a->instance))continue;
        uint64_t fields[]={a->address,a->bytes,a->stride,a->offset,a->format,a->instance};
        for(unsigned j=0;j<sizeof fields/sizeof fields[0];j++)hash=(hash^fields[j])*0x100000001b3ull;
    }
    return hash;
}
static void capture_identity_probe(Page *p,const VkExec *ex,const uint64_t values[7]) {
    if(p->identity_count==p->identity_capacity) {
        if(p->identity_capacity>UINT32_MAX-64)return;
        uint32_t capacity=p->identity_capacity+64;
        void *fresh=realloc(p->draw_identity,(size_t)capacity*sizeof *p->draw_identity);
        if(!fresh)return;p->draw_identity=fresh;p->identity_capacity=capacity;
    }
    uint64_t *old=p->draw_identity[p->identity_count];
    if(p->identity_count<p->previous_identity_count)
        for(unsigned i=0;i<7;i++)p->identity_changes[i]+=old[i]!=values[i];
    memcpy(old,values,7*sizeof *old);p->identity_count++;
}
static int warm_capture_program(VkRtMaterial *program) {
    for(uint32_t i=0;i<R.warm_capture_count;i++)if(R.warm_capture_programs[i]==program)return 1;
    if(R.warm_capture_count==R.warm_capture_capacity) {
        uint64_t n=(uint64_t)R.warm_capture_capacity+64;
        if(n>UINT32_MAX || n>SIZE_MAX/sizeof *R.warm_capture_programs)return 0;
        void *fresh=realloc(R.warm_capture_programs,(size_t)n*sizeof *R.warm_capture_programs);
        if(!fresh)return 0;R.warm_capture_programs=fresh;R.warm_capture_capacity=(uint32_t)n;
    }
    R.warm_capture_programs[R.warm_capture_count++]=program;return 1;
}
static int capture_native_inputs(VkExec *ex,int primitive,uint64_t vertices) {
#define REFUSED(n) do { R.capture_refused[n]+=vertices;return 0; } while (0)
    const char *option=getenv("XCX_RT_RETAIN_CAPTURE_INPUTS");
    if(!option || strcmp(option,"1"))return 0;
    if(!R.mesh_pending)REFUSED(0);
    if(!R.capture_layout || !R.capture_material || !R.capture_snapshot.pipeline) {
        R.no_material[R.no_material_why<6?R.no_material_why:0]+=vertices;
        static uint64_t seen[24];static unsigned seen_count;uint64_t hash=R.capture_state.fs?hash_shader(R.capture_state.fs):0;unsigned i=0;
        while(i<seen_count && seen[i]!=hash)i++;
        if(i==seen_count && seen_count<24 && R.frame>1200) { seen[seen_count++]=hash;rt_log("rt hybrid: no ray material for fragment shader %016llx: cause %d, program state %d reason %u, outputs %#x, vertices %llu",
            (unsigned long long)hash,R.no_material_why,R.no_material_state,R.no_material_reason,R.capture_state.fs?gfx_shader_outputs(R.capture_state.fs,NULL):0,(unsigned long long)vertices); }
        REFUSED(1);
    }
    if(primitive!=NVN_DRAW_PRIMITIVE_TRIANGLES || (ex->prim_restart.enable && R.mesh_source.index_size))REFUSED(2);
    if(kills(R.capture_fs))REFUSED(3);
    VkRtMaterial *vertex=vk_rt_vertex_cache_request(R.capture_vs,NULL,NULL);
    VkRtMaterial *pair=vk_rt_material_pair_source_cache_request(R.capture_fs,R.capture_vs,NULL,NULL);
    if(!vertex || !pair || !warm_capture_program(pair))REFUSED(4);
    RtMaterialGeometry geometry=R.capture_geometry;
    if(!rt_material_vertex_link(&geometry,vk_rt_vertex_interface(vertex),vk_rt_material_interface(R.capture_material)))REFUSED(5);
    const VkPipeInfo *info=NULL;VkPipeline pipeline=vk_pipeline_graphics_position_only(&R.capture_state,&info);
    if(!pipeline || !info)REFUSED(6);
    // Register the prospective pair in this frame's shared-bank request first.
    // Until a ready bank contains it, preserve full captured attributes and
    // avoid restoring separate vertex commands/arrays across every lighting pass.
    VkRtMaterial *bank=vk_rt_material_bank_available(&pair,1);
    if(!bank || vk_rt_material_bank_index(bank,pair)==UINT32_MAX)REFUSED(7);
    RtVertexFetch source=R.mesh_source,fetch;
    source.vertices=source.vertices/3*3;source.count=(uint32_t)vertices;
    if(!source.vertices || vertices>UINT32_MAX)REFUSED(8);
    // Retention is useful only when exact input storage is no larger than the
    // expanded output it replaces. Otherwise keep full capture, at same quality.
    if(!vk_exec_vertex_sources_snapshot(ex,R.material_resources,&source,&fetch,vertices*R.capture_layout->stride))REFUSED(9);
    if(!vk_exec_material_snapshot(ex,R.capture_vs,vertex,R.material_resources,&R.capture_vertex))return 0;
    if(!vk_rt_material_pair_snapshot(pair,&R.capture_snapshot,&R.capture_vertex,&R.capture_colour))return 0;
    VkDescriptorBufferInfo record;
    if(!vk_rt_resources_data(R.material_resources,&fetch,sizeof fetch,&record))return 0;
    VkBufferDeviceAddressInfo address={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=record.buffer};
    uint64_t base=vkGetBufferDeviceAddress(R.c->device,&address);
    if(!base || record.offset>UINT64_MAX-base)return 0;geometry.vertex_source=base+record.offset;
#undef REFUSED
    R.capture_geometry=geometry;R.capture_native=1;R.retained_capture_draws++;
    R.retained_varying_bytes+=vertices*R.capture_layout->stride;
    vk_exec_capture_bind(ex,&R.capture_state,info,pipeline);return 1;
}
// The opacity of a triangle comes from its texture coordinates and its textures, so both identify the bake:
// an index buffer shared by several vertex buffers (grass cards) or a texture exchanged under the same mesh
// must not reuse another mesh's micromap.
static uint64_t omm_inputs(const VkExec *ex) {
    // Only what the draw reads: the first vertex stream and the textures the fragment program samples. Slots it
    // does not use keep whatever an earlier draw bound and would give one mesh a new micromap every time.
    uint64_t h=0xcbf29ce484222325ull;
    const uint64_t *words=(const uint64_t *)ex->vbuf;
    for (size_t i=0;i<sizeof ex->vbuf[0]/8;i++) h=(h^words[i])*0x100000001b3ull;
    const GfxShaderRes *res;int n=R.capture_fs?gfx_shader_resources(R.capture_fs,GFX_RES_TEX,&res):0;
    for (int r=0;r<n;r++) for (int k=0;k<(res[r].count?res[r].count:1);k++) {
        int slot=res[r].slot+k;
        if (slot>=0 && slot<128) h=(h^ex->tex[1][slot])*0x100000001b3ull; // stage 1: fragment
    }
    return h;
}
static OmmEntry *omm_entry(uint64_t draw_key,uint64_t inputs,int prim,uint32_t count,uint32_t program) {
    OmmKey key={draw_key,inputs,count,(uint32_t)prim,program,0};
    OmmEntry *entry=nvn_hm_get(&R.omm_entries,&key);
    if (entry) entry->seen=R.frame;
    if (entry || count<3) return entry;
    entry=calloc(1,sizeof *entry);if (!entry) return NULL;
    entry->triangles=count/3;entry->seen=R.frame;
    // About 2^16 micro-triangles a mesh: few large triangles (leaf cards) are divided finely, dense meshes coarsely.
    // An outline cell is decided per ray by the cut-out program, so a coarser map costs rays, not shape. Measured
    // on East Gate Plain: 2^22, 2^18 and 2^16 a mesh give the same standing frame rate; 2^22 filled the store in
    // 25 s of walking, and baking 2^18 a mesh took 20 to 38 ms of a frame while new meshes came into view.
    static int cells_log2=-1;if (cells_log2<0) { const char *v=getenv("XCX_RT_OMM_CELLS");cells_log2=v?atoi(v):omm_opaque()?16:17;if (cells_log2<10 || cells_log2>26) cells_log2=17; }
    uint32_t level=2;while (level<8 && ((uint64_t)entry->triangles<<(2*(level+1)))<=(1ull<<cells_log2)) level++;
    entry->level=level;
    nvn_hm_put(&R.omm_entries,&key,entry);return entry;
}
static void omm_retire_blas(void *arg) {
    struct { VkAccelerationStructureKHR blas;Buffer store; } *old=arg;
    if (old->blas) R.destroy_as(R.c->device,old->blas,NULL);
    free_buffer(&old->store);free(old);
}
static void omm_retire(void *arg) {
    struct { VkMicromapEXT micromap;Buffer store,scratch; } *old=arg;
    if (old->micromap) R.destroy_micromap(R.c->device,old->micromap,NULL);
    free_buffer(&old->store);free_buffer(&old->scratch);free(old);
}
static void omm_update(VkExec *ex,VkBuffer target,uint64_t offset,const void *data,uint64_t bytes) {
    for (uint64_t at=0;at<bytes;at+=65536) {
        uint64_t part=bytes-at<65536?bytes-at:65536;
        vkCmdUpdateBuffer(ex->cb,target,offset+at,part,(const uint8_t*)data+at);ex->recorded++;
    }
}
// Every entry that has space is in the micromap; a page only names the finished ones.
static void omm_build(VkExec *ex) {
    R.omm_dirty=0;
    VkMicromapUsageEXT usage[13];uint32_t usages=0;
    for (uint32_t level=0;level<13;level++) if (R.omm_levels[level])
        usage[usages++]=(VkMicromapUsageEXT){R.omm_levels[level],level,VK_OPACITY_MICROMAP_FORMAT_4_STATE_EXT};
    if (!usages) return;
    VkMicromapBuildInfoEXT info={.sType=VK_STRUCTURE_TYPE_MICROMAP_BUILD_INFO_EXT,.type=VK_MICROMAP_TYPE_OPACITY_MICROMAP_EXT,
        .flags=VK_BUILD_MICROMAP_PREFER_FAST_TRACE_BIT_EXT,.mode=VK_BUILD_MICROMAP_MODE_BUILD_EXT,
        .usageCountsCount=usages,.pUsageCounts=usage,.data.deviceAddress=R.omm_data_base,
        .triangleArray.deviceAddress=R.omm_triangle_base,.triangleArrayStride=sizeof(VkMicromapTriangleEXT)};
    VkMicromapBuildSizesInfoEXT sizes={.sType=VK_STRUCTURE_TYPE_MICROMAP_BUILD_SIZES_INFO_EXT};
    R.micromap_sizes(R.c->device,VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR,&info,&sizes);
    struct { VkMicromapEXT micromap;Buffer store,scratch; } *old=calloc(1,sizeof *old);if (!old) return;
    Buffer store={0};VkMicromapEXT micromap=VK_NULL_HANDLE;
    VkDeviceSize scratch_bytes=sizes.buildScratchSize+R.scratch_alignment+256;
    if (!buffer(&store,sizes.micromapSize,VK_BUFFER_USAGE_MICROMAP_STORAGE_BIT_EXT,NULL) ||
        !buffer(&old->scratch,scratch_bytes,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,NULL)) { free_buffer(&store);free_buffer(&old->scratch);free(old);return; }
    VkMicromapCreateInfoEXT create={.sType=VK_STRUCTURE_TYPE_MICROMAP_CREATE_INFO_EXT,.buffer=store.b,.size=sizes.micromapSize,
        .type=VK_MICROMAP_TYPE_OPACITY_MICROMAP_EXT};
    if (R.create_micromap(R.c->device,&create,NULL,&micromap)!=VK_SUCCESS) { free_buffer(&store);free_buffer(&old->scratch);free(old);return; }
    info.dstMicromap=micromap;
    info.scratchData.deviceAddress=(old->scratch.address+R.scratch_alignment-1)&~((VkDeviceAddress)R.scratch_alignment-1);
    if (R.omm_uploaded<R.omm_triangle_count) {
        omm_update(ex,R.omm_triangles.b,R.omm_triangle_base-R.omm_triangles.address+(uint64_t)R.omm_uploaded*sizeof(VkMicromapTriangleEXT),
            R.omm_records+R.omm_uploaded,(uint64_t)(R.omm_triangle_count-R.omm_uploaded)*sizeof(VkMicromapTriangleEXT));
        R.omm_uploaded=R.omm_triangle_count;
    }
    barrier(ex);
    R.build_micromaps(ex->cb,1,&info);ex->recorded++;
    barrier(ex);
    old->micromap=R.omm_micromap;old->store=R.omm_store;vk_completion_add(ex->fence,omm_retire,old);
    R.omm_micromap=micromap;R.omm_store=store;R.omm_serial++;
    uint32_t ready=0;
    for (uint32_t i=0;i<R.omm_entries.cap;i++) if (R.omm_entries.vals[i]) {
        OmmEntry *entry=R.omm_entries.vals[i];if (entry->state==2) entry->state=3;
        ready+=entry->state==3;
    }
    rt_log("rt opacity micromap %llu built: %u meshes, %u triangles, %.1f MiB of opacity, %.1f MiB micromap",
        (unsigned long long)R.omm_serial,ready,R.omm_triangle_count,R.omm_data_used/1048576.0,sizes.micromapSize/1048576.0);
}
// A leaf page's micromap use for this frame: the index of every triangle (an entry's triangle for each instance of
// a baked draw, "unknown" elsewhere), and a build instead of a refit whenever that list or the micromap changed.
static void omm_page(VkExec *ex,Page *p) {
    uint32_t triangle_count=p->vertices/3,baked=0;
    uint64_t hash=0xcbf29ce484222325ull^R.omm_serial;
    for (uint32_t i=0;i<p->omm_count;i++) {
        const OmmDraw *d=p->omm_draws+i;if (d->entry->state!=3) continue;
        uint64_t fields[]={d->first_triangle,d->triangles,d->instances,d->entry->first};baked++;
        for (unsigned k=0;k<4;k++) hash=(hash^fields[k])*0x100000001b3ull;
    }
    int use=R.omm_micromap && baked;
    if (!use) {
        if (p->omm_use) p->previous_layout=~p->layout; // back to a plain build
        p->omm_use=0;p->omm_serial=0;p->omm_hash=0;return;
    }
    if (!p->omm_index.b && !buffer(&p->omm_index,(uint64_t)(p->capacity/3+1)*4,
        VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR|VK_BUFFER_USAGE_TRANSFER_DST_BIT,NULL)) { p->omm_use=0;return; }
    int same=p->omm_use && p->omm_hash==hash && p->omm_serial==R.omm_serial && p->vertices==p->previous_vertices && p->layout==p->previous_layout;
    if (!same) {
        uint32_t *index=malloc((size_t)(triangle_count+1)*4);if (!index) { p->omm_use=0;return; }
        uint32_t levels[13]={0},unknown=(uint32_t)VK_OPACITY_MICROMAP_SPECIAL_INDEX_FULLY_UNKNOWN_OPAQUE_EXT;
        for (uint32_t i=0;i<triangle_count;i++) index[i]=unknown;
        for (uint32_t i=0;i<p->omm_count;i++) {
            const OmmDraw *d=p->omm_draws+i;if (d->entry->state!=3 || d->triangles!=d->entry->triangles) continue;
            for (uint32_t instance=0;instance<d->instances;instance++) for (uint32_t t=0;t<d->triangles;t++) {
                uint64_t at=(uint64_t)d->first_triangle+(uint64_t)instance*d->triangles+t;
                if (at<triangle_count) { index[at]=d->entry->first+t;levels[d->entry->level]++; }
            }
        }
        omm_update(ex,p->omm_index.b,0,index,(uint64_t)triangle_count*4);free(index);
        p->omm_usages=0;
        for (uint32_t level=0;level<13;level++) if (levels[level])
            p->omm_usage[p->omm_usages++]=(VkMicromapUsageEXT){levels[level],level,VK_OPACITY_MICROMAP_FORMAT_4_STATE_EXT};
        p->previous_layout=~p->layout; // the index list is part of the structure: build, never refit
    }
    p->omm=(VkAccelerationStructureTrianglesOpacityMicromapEXT){.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_TRIANGLES_OPACITY_MICROMAP_EXT,
        .indexType=VK_INDEX_TYPE_UINT32,.indexBuffer.deviceAddress=p->omm_index.address,.indexStride=4,
        .usageCountsCount=p->omm_usages,.pUsageCounts=p->omm_usage,.micromap=R.omm_micromap};
    p->omm_use=1;p->omm_hash=hash;p->omm_serial=R.omm_serial;
    // A structure with a micromap can need more room than the plain one the page was sized for.
    VkAccelerationStructureGeometryKHR g=triangles(p);
    VkAccelerationStructureBuildGeometryInfoKHR info=build_info(0,&g,VK_NULL_HANDLE,0);
    VkAccelerationStructureBuildSizesInfoKHR sizes={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR};
    R.sizes(R.c->device,VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR,&info,&triangle_count,&sizes);
    uint64_t scratch=(sizes.buildScratchSize>sizes.updateScratchSize?sizes.buildScratchSize:sizes.updateScratchSize)+R.scratch_alignment;
    if (sizes.accelerationStructureSize>p->store.bytes) {
        Buffer store={0};VkAccelerationStructureKHR blas=VK_NULL_HANDLE;
        uint64_t bytes=sizes.accelerationStructureSize+sizes.accelerationStructureSize/4;
        VkAccelerationStructureCreateInfoKHR ci={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR,
            .size=bytes,.type=VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR};
        struct OldBlas { VkAccelerationStructureKHR blas;Buffer store; } *old=calloc(1,sizeof *old);
        if (!old || !buffer(&store,bytes,VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR,NULL) ||
            (ci.buffer=store.b,R.create_as(R.c->device,&ci,NULL,&blas)!=VK_SUCCESS)) {
            free_buffer(&store);free(old);p->omm_use=0;p->previous_layout=~p->layout;return;
        }
        old->blas=p->blas;old->store=p->store;vk_completion_add(ex->fence,omm_retire_blas,old);
        p->blas=blas;p->store=store;p->previous_layout=~p->layout;R.top.capacity=0;
        rt_log("rt opacity micromap: leaf page structure grown to %.1f MiB",bytes/1048576.0);
    }
    if (scratch>p->scratch.bytes) p->scratch.bytes=scratch;
    if (scratch>R.build_scratch_required) { R.build_scratch_required=scratch;reserve_build_scratch(ex); }
}
// The store is full: meshes that no draw named for OMM_KEEP_FRAMES give their space up, the others move together
// into the second data buffer (the two change places), and the micromap is built again from them in this frame.
// Walking brings about two thousand new meshes a minute; without this every mesh met after the store filled stayed
// without a micromap and its every ray went to the cut-out program (measured: 34 fps -> 23 after 25 s of walking).
static int omm_compact(VkExec *ex) {
    uint32_t keep=0,drop=0;
    for (uint32_t i=0;i<R.omm_entries.cap;i++) if (R.omm_entries.vals[i]) {
        OmmEntry *entry=R.omm_entries.vals[i];if (!entry->state) continue;
        if (R.frame-entry->seen<=OMM_KEEP_FRAMES) keep++;else drop++;
    }
    if (!drop) return 0;
    VkBufferCopy *regions=malloc((size_t)(keep?keep:1)*sizeof *regions);if (!regions) return 0;
    uint64_t source=R.omm_data_base-R.omm_data.address,target=((R.omm_data_other.address+255)&~(VkDeviceAddress)255)-R.omm_data_other.address;
    uint64_t used=0;uint32_t first=0,count=0;memset(R.omm_levels,0,sizeof R.omm_levels);
    for (uint32_t i=0;i<R.omm_entries.cap;i++) if (R.omm_entries.vals[i]) {
        OmmEntry *entry=R.omm_entries.vals[i];if (!entry->state) continue;
        if (R.frame-entry->seen>OMM_KEEP_FRAMES) { entry->state=0;entry->baked=0;entry->data=0;entry->first=0;continue; }
        uint32_t cells=1u<<(2*entry->level);uint64_t bytes=(uint64_t)entry->triangles*cells/4;
        regions[count++]=(VkBufferCopy){source+entry->data,target+used,bytes};
        entry->data=used;entry->first=first;if (entry->state==3) entry->state=2; // in the next micromap, not in this one
        for (uint32_t t=0;t<entry->triangles;t++)
            R.omm_records[first+t]=(VkMicromapTriangleEXT){(uint32_t)(used+(uint64_t)t*cells/4),(uint16_t)entry->level,VK_OPACITY_MICROMAP_FORMAT_4_STATE_EXT};
        R.omm_levels[entry->level]+=entry->triangles;used+=bytes;first+=entry->triangles;
    }
    barrier(ex);
    for (uint32_t at=0;at<count;at+=4096) { vkCmdCopyBuffer(ex->cb,R.omm_data.b,R.omm_data_other.b,count-at<4096?count-at:4096,regions+at);ex->recorded++; }
    vkCmdFillBuffer(ex->cb,R.omm_data_other.b,target+used,VK_WHOLE_SIZE,0);ex->recorded++;
    barrier(ex);free(regions);
    Buffer swap=R.omm_data;R.omm_data=R.omm_data_other;R.omm_data_other=swap;
    R.omm_data_base=(R.omm_data.address+255)&~(VkDeviceAddress)255;
    rt_log("rt opacity micromap store: full at %.1f MiB and %u triangles; %u meshes unused for %u frames dropped, %u kept in %.1f MiB",
        R.omm_data_used/1048576.0,R.omm_triangle_count,drop,(unsigned)OMM_KEEP_FRAMES,keep,used/1048576.0);
    R.omm_data_used=used;R.omm_triangle_count=first;R.omm_uploaded=0;R.omm_dirty=1;return 1;
}
// Once a frame, before the instances and the page builds: count the bakes the last frame recorded, build the
// micromap again when a mesh finished, and decide every leaf page's use of it.
static void omm_frame(VkExec *ex) {
    if (!R.omm) return;
    for (uint32_t i=0;i<R.omm_recorded && i<R.omm_job_count;i++) {
        OmmEntry *entry=R.omm_job_entries[i];entry->baked+=R.omm_job_triangles[i];
        if (entry->baked>=entry->triangles && entry->state==1) { entry->state=2;R.omm_dirty=1; }
    }
    R.omm_job_count=R.omm_recorded=0;
    if (!R.omm_cleared) {
        vkCmdFillBuffer(ex->cb,R.omm_data.b,0,VK_WHOLE_SIZE,0);ex->recorded++;R.omm_cleared=1;barrier(ex);
    }
    // One build serves every mesh finished since the last; while an area loads, meshes finish every frame.
    static uint64_t omm_built_frame;
    int compacted=0;
    if (R.omm_full && R.omm_cleared && (!R.omm_compacted_frame || R.frame-R.omm_compacted_frame>=120)) {
        R.omm_compacted_frame=R.frame;compacted=omm_compact(ex);
    }
    R.omm_full=0;
    // Publish finished visible casters sooner. Every pixel behind an unbuilt
    // caster has to replay its native material on all eight sun directions.
    // Keep the usual rebuild cadence for grass and for a large packed store.
    uint32_t interval=30;
    if (R.omm_dirty && R.omm_data_used<=(16u<<20) && R.frame-omm_built_frame>=8) {
        for (Page *p=R.pages;p && p->vertices && interval==30;p=p->next) if (p->leaf>=2)
            for (uint32_t i=0;i<p->omm_count;i++)
                if (p->omm_draws[i].entry->state==2) { interval=8;break; }
    }
    if (R.omm_dirty && (compacted || !omm_built_frame || R.frame-omm_built_frame>=interval)) { omm_build(ex);omm_built_frame=R.frame; }
    for (Page *p=R.pages;p && p->vertices;p=p->next) {
        if (p->leaf) omm_page(ex,p);
        else if (p->omm_use) { p->omm_use=0;p->previous_layout=~p->layout; } // a page that held leaves before
    }
}
// The frame's bakes: unfinished leaf draws of this frame, a bounded number of micro-triangles.
static void omm_jobs(const uint32_t *batches,const VkRtMaterialSnapshot **snapshots,VkRtNativeFrame *frame) {
    if (!R.omm) return;
    if (R.omm_jobs_frame!=R.frame) {
        R.omm_jobs_frame=R.frame;R.omm_job_count=R.omm_recorded=0;
        // Spread native shader work over multiple frames during traversal.
        // The same cells and samples are baked. Until ready the original
        // cutout shader handles these intersections.
        uint32_t waiting=0;
        for (Page *p=R.pages;p && p->vertices;p=p->next) if (p->leaf)
            for (uint32_t i=0;i<p->omm_count;i++) waiting+=p->omm_draws[i].entry->state<=1;
        uint32_t budget=waiting>256?OMM_CELLS_A_FRAME/8:OMM_CELLS_A_FRAME/32;
        // Prioritise pages that cast direct shadows. Give the grass first
        // use every fourth frame so a continuous turn cannot starve it.
        for (unsigned pass=0;pass<2 && budget && R.omm_job_count<OMM_JOBS;pass++) {
        uint32_t instance=resident_active();
        int grass=(R.frame%4==0)==(pass==0);
        for (Page *p=R.pages;p && p->vertices;p=p->next,instance++) if (p->leaf && (p->leaf==1)==grass)
            for (uint32_t i=0;i<p->omm_count && R.omm_job_count<OMM_JOBS && budget;i++) {
                const OmmDraw *d=p->omm_draws+i;OmmEntry *entry=d->entry;
                if (entry->state>1 || entry->job_frame==R.frame || d->draw>=R.material_draw_count || !snapshots[d->draw] ||
                    d->triangles!=entry->triangles) continue;
                uint32_t cells=1u<<(2*entry->level);uint64_t bytes=(uint64_t)entry->triangles*cells/4;
                if (entry->state==0) {
                    // XCX_RT_OMM_MIB: a smaller store (diagnostic: makes omm_compact run soon).
                    static uint64_t store_bytes;if (!store_bytes) { const char *v=getenv("XCX_RT_OMM_MIB");int mib=v?atoi(v):0;store_bytes=mib>0 && mib<128?(uint64_t)mib<<20:OMM_DATA_BYTES; }
                    if (R.omm_data_used+bytes>store_bytes || R.omm_triangle_count+entry->triangles>OMM_TRIANGLES) { R.omm_full=1;continue; }
                    entry->data=R.omm_data_used;entry->first=R.omm_triangle_count;entry->state=1;
                    for (uint32_t t=0;t<entry->triangles;t++)
                        R.omm_records[entry->first+t]=(VkMicromapTriangleEXT){(uint32_t)(entry->data+(uint64_t)t*cells/4),(uint16_t)entry->level,VK_OPACITY_MICROMAP_FORMAT_4_STATE_EXT};
                    R.omm_data_used+=bytes;R.omm_triangle_count+=entry->triangles;R.omm_levels[entry->level]+=entry->triangles;
                }
                uint32_t now=budget/cells;if (!now) now=1;
                if (now>entry->triangles-entry->baked) now=entry->triangles-entry->baked;
                uint32_t job=R.omm_job_count++;
                R.omm_jobs[job]=(VkRtNativeBake){.data=R.omm_data_base+entry->data,.first_cell=(uint64_t)entry->baked*cells,
                    .instance=instance,.first_triangle=d->first_triangle,.level=entry->level,.samples=omm_opaque()?OMM_SAMPLES|0x100u:OMM_SAMPLES,
                    .cells=now*cells,.batch=batches[d->draw]};
                R.omm_job_entries[job]=entry;R.omm_job_triangles[job]=now;entry->job_frame=R.frame;
                budget=budget>now*cells?budget-now*cells:0;
                R.omm_cells_baked+=(uint64_t)now*cells;
            }
        }
    }
    if (R.frame%600==0 && R.omm_cells_logged!=R.frame) {
        R.omm_cells_logged=R.frame;
        rt_log("rt opacity micromap bakes: %.0f thousand cells a frame over the last 600 frames",R.omm_cells_baked/600.0/1000.0);
        R.omm_cells_baked=0;
    }
    frame->bakes=R.omm_jobs;frame->bake_count=R.omm_job_count;frame->bake_recorded=&R.omm_recorded;
}
static void timed_capture(VkExec *ex,int prim,uint32_t count,uint32_t instances_count,uint64_t draw_key) {
    if (!R.capture || !R.enabled || R.overflow || count<3 || !instances_count) return;
    uint64_t vertices=0;
    if (prim==NVN_DRAW_PRIMITIVE_TRIANGLES) vertices=count/3*3ull;
    else if (prim==NVN_DRAW_PRIMITIVE_TRIANGLE_STRIP || prim==NVN_DRAW_PRIMITIVE_TRIANGLE_FAN) vertices=(count-2)*3ull;
    else return;
    if (vertices>R.vertex_limit/instances_count) {
        capacity_failure("instanced draw exceeds device geometry limits"); return;
    }
    vertices*=instances_count;
    // A cutout can already have been captured by its single-output depth
    // shader. Its depth-equal pass lacks that mask. Keep the first capture
    // in that case. Skipped opaque prepasses never enter depth_coverage.
    CoverageKey key={(uint64_t)ex->depth.image,ex->vbuf[0].address,draw_key,count,instances_count};
    if (!R.capture_state.ds.dw && nvn_hm_get(&R.depth_coverage,&key)) {
        R.equal_covered++;
        return;
    }
    capture_native_inputs(ex,prim,vertices);
    if (!reserve_varyings(ex,vertices)) { capacity_failure("native varying capture allocation or device limit");return; }
    Page *p=R.page;
    if (!p || vertices>p->capacity-p->vertices) { capacity_failure("capture reservation mismatch"); return; }
    if (!p->vertices) R.active_pages++;
    R.capture_pages[p->scenery_opaque?6:p->moving_opaque?5:p->leaf?1+p->leaf:p->cutout]=p;
    // Refit only the same ordered draw layout, not a coincidentally equal count
    // from different objects after culling, streaming or LOD changes.
    uint64_t fields[]={draw_key,(uint64_t)prim,count,instances_count,ex->prog?ex->prog->serial:0};
    for (unsigned i=0;i<sizeof fields/sizeof fields[0];i++) p->layout=(p->layout^fields[i])*0x100000001b3ull;
    // The three input identities decode the draw's vertex fetch each (measured:
    // 12% of the replay thread). They serve the identity report, now behind
    // XCX_RT_IDENTITY_PROBE=1, and the two opt-in refit keys below.
    const char *used_only=getenv("XCX_RT_CAPTURE_USED_BINDINGS"),*probe=getenv("XCX_RT_IDENTITY_PROBE");
    int probing=probe && !strcmp(probe,"1"),keyed=used_only && (!strcmp(used_only,"1") || !strcmp(used_only,"2"));
    uint64_t used=0,per_vertex=0,per_instance=0;
    if(probing || (keyed && used_only[0]=='1'))used=capture_input_identity(ex,0);
    if(probing || (keyed && used_only[0]=='2'))per_vertex=capture_input_identity(ex,1);
    if(probing)per_instance=capture_input_identity(ex,2);
    uint64_t all=0xcbf29ce484222325ull,native=0xcbf29ce484222325ull;
    if (probing) for(unsigned i=0;i<16;i++)all=(all^ex->vbuf[i].address)*0x100000001b3ull;
    const RtNativeDraw *n=&ex->native_draw;
    uint64_t ids[]={n->valid,n->owner,n->generation,n->model,n->mesh,n->kind,n->vertex_object,n->instance_offset,n->instances,n->pass};
    for(unsigned i=0;i<sizeof ids/sizeof ids[0];i++)native=(native^ids[i])*0x100000001b3ull;
    uint64_t identity[]={draw_key,fields[4],used,all,native,per_vertex,per_instance};if(probing)capture_identity_probe(p,ex,identity);
    if(used_only && !strcmp(used_only,"2")) {
        // Per-instance inputs deform or move the same ordered primitives. Their
        // changing allocation is not topology. Refit still consumes this frame's
        // captured positions; native ownership prevents cross-object reuse.
        p->layout=((p->layout^per_vertex)*0x100000001b3ull^native)*0x100000001b3ull;
    } else if(used_only && !strcmp(used_only,"1"))p->layout=(p->layout^used)*0x100000001b3ull;
    else
    for (unsigned i=0;i<16;i++) p->layout=(p->layout^ex->vbuf[i].address)*0x100000001b3ull;
    VkDeviceSize offset=p->vertices*16ull,size=vertices*16ull;
    if (R.capture_layout) {
        VaryingPage *varying=R.varying_page;
        uint64_t bytes=R.capture_native?0:vertices*R.capture_layout->stride;
        if ((!R.capture_native && (!varying || bytes>varying->capacity-varying->used)) || R.material_draw_count>=R.material_draw_capacity) {
            capacity_failure("native varying reservation mismatch");return;
        }
        VkBuffer buffers[2]={p->clip.b,varying?varying->buffer.b:VK_NULL_HANDLE};
        VkDeviceSize offsets[2]={offset,varying?varying->used:0},sizes[2]={size,bytes};
        if(R.capture_native)rec_xfb_begin(R.bind_xfb,R.begin_xfb,ex->cb,p->clip.b,offset,size);
        else rec_xfb_begin_material(R.bind_xfb,R.begin_xfb,ex->cb,buffers,offsets,sizes);
        R.capture_geometry.clip=p->clip.address+offset;
        R.capture_geometry.varyings=R.capture_native?0:varying->buffer.address+varying->used;
        R.capture_geometry.vertices=(uint32_t)vertices;
        R.capture_geometry.reserved=rt_lighting_stencil_write(ex->pipe.ds,ex->st_ref,ex->st_wmask);
        R.capture_geometry.flags=(R.capture_geometry.flags&~63u)|rt_material_facing_flags(ex->pipe.poly.cull,ex->pipe.poly.front==NVN_FRONT_FACE_CCW,
            R.camera,R.capture_geometry.viewport_scale);
        RtMaterialBlend blend=rt_material_blend_capture(ex->pipe.blend[0],ex->pipe.color,ex->pipe.chmask,0,ex->blend_color);
        R.capture_geometry.blend_factors=blend.factors;R.capture_geometry.blend_control=blend.control;
        memcpy(R.capture_geometry.blend_constant,blend.constant,sizeof blend.constant);
        R.material_draws[R.material_draw_count++]=(CapturedMaterialDraw){
            .native=ex->native_draw,
            .geometry=p->geometry.address+offset,.varyings=R.capture_geometry.varyings,
            .vertices=(uint32_t)vertices,.first_vertex=p->vertices,.vertex_shader=R.capture_vs,
            .fragment_shader=R.capture_fs,.layout=R.capture_layout,.material_pipeline=R.capture_material,
            .material_snapshot=R.capture_snapshot,.vertex_snapshot=R.capture_vertex,.colour_snapshot=R.capture_colour,.material_geometry=R.capture_geometry};
        memset(&R.capture_snapshot,0,sizeof R.capture_snapshot);
        memset(&R.capture_vertex,0,sizeof R.capture_vertex);memset(&R.capture_colour,0,sizeof R.capture_colour);
        if(varying)varying->used+=bytes;
        const RtVertexCaptureLayout *full=gfx_shader_ray_varyings(R.capture_vs);
        R.full_varying_bytes+=vertices*(full?full->stride:R.capture_layout->stride);
    } else rec_xfb_begin(R.bind_xfb,R.begin_xfb,ex->cb,p->clip.b,offset,size);
    if (p->leaf) {
        OmmEntry *entry=omm_entry(draw_key,omm_inputs(ex),prim,count,ex->prog?ex->prog->serial:0);
        uint32_t material_draw=R.capture_layout?R.material_draw_count-1:UINT32_MAX;
        if (entry && material_draw!=UINT32_MAX) R.material_draws[material_draw].omm=entry;
        if (entry && p->omm_count==p->omm_capacity) {
            uint32_t capacity=p->omm_capacity?p->omm_capacity*2:256;void *next=realloc(p->omm_draws,(size_t)capacity*sizeof *p->omm_draws);
            if (next) { p->omm_draws=next;p->omm_capacity=capacity; }
        }
        if (entry && p->omm_count<p->omm_capacity)
            p->omm_draws[p->omm_count++]=(OmmDraw){p->vertices/3,count/3,instances_count,material_draw,entry};
    }
    // Count classes only when appending the geometry, after all capture
    // skips. Every append with a layout wrote one contiguous draw row above.
    // A missing row permanently keeps both bits for this use of the page.
    if (!p->vertices) p->caster_mask=0;
    p->caster_mask|=!R.capture_layout ? (RT_RAY_MASK_STATIC|RT_RAY_MASK_DYNAMIC) :
        captured_moving(n) ? RT_RAY_MASK_DYNAMIC : RT_RAY_MASK_STATIC;
    p->vertices+=(uint32_t)vertices;
    p->clip_dirty=p->vertices;
    R.capturing=1; R.vertices+=(uint32_t)vertices; R.draws++;
    if (!R.capture_state.ds.dw) R.equal_captured++;
    else if (R.hybrid_capture && !R.mesh_eligible && R.refused_outputs<=1)
        nvn_hm_put(&R.depth_coverage,&key,(void*)1);
}
static void barrier(VkExec *ex) {
    ex->recorded++; vk_exec_barrier(ex); rec_drain();
}
// The sky map exists in path mode only; XCX_RT_SKY=0 leaves the game's environment texture as the answer to a
// miss (diagnostic: that texture is a reflection probe of the camera's surroundings).
#define RT_SKY_TEXEL_COUNT (128u*128u+8u*8u+2u)
static uint64_t sky_address(void) {
    static int on=-1;if (on<0) { const char *o=getenv("XCX_RT_SKY");on=!o || strcmp(o,"0"); }
    if (!on || !R.path) return 0;
    if (!R.sky.b) {
        void *zero=calloc(RT_SKY_TEXEL_COUNT,16);
        if (!zero || !buffer(&R.sky,RT_SKY_TEXEL_COUNT*16,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,zero)) { free(zero);on=0;return 0; }
        free(zero);rt_log("rt sky: world-space sky map of %u texels; a ray that leaves the scene takes the captured sky",RT_SKY_TEXEL_COUNT);
    }
    return R.sky.address;
}
// Only diagnostic views allocate this scratch. Later native forward draws
// (in particular the Skell thruster halo) would contaminate an isolated term.
// Keep a black background outside the deferred stencil, then publish the term
// after sky capture and before exposure, tone mapping, DLSS and the HUD.
static void diagnostic_sync(VkCommandBuffer cb) {
    VkMemoryBarrier2 m={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT};
    VkDependencyInfo d={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&m};
    vkCmdPipelineBarrier2(cb,&d);
}
uint64_t vk_rt_sun_view_buffer(VkExec *ex) {
    uint64_t bytes=(uint64_t)ex->pass_w*ex->pass_h*4;
    if (!bytes || !ex->fence || !R.frame || !pt.ui || pt.v.VIEW<2) return 0;
    if (R.view_frame==R.frame) return R.view_w==ex->pass_w && R.view_h==ex->pass_h?R.view.address:0;
    if (bytes>R.view.bytes) {
        Buffer next={0};
        if (!buffer(&next,bytes,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_SRC_BIT|
                     VK_BUFFER_USAGE_TRANSFER_DST_BIT,NULL)) return 0;
        if (R.view.b) {
            Buffer *old=malloc(sizeof *old);
            if (!old) { free_buffer(&next);return 0; }
            *old=R.view;vk_completion_add(ex->fence,retire_buffer,old);
        }
        R.view=next;
    }
    R.view_frame=R.frame;R.view_w=ex->pass_w;R.view_h=ex->pass_h;
    diagnostic_sync(ex->cb);
    vkCmdFillBuffer(ex->cb,R.view.b,0,bytes,0);
    diagnostic_sync(ex->cb);
    ex->recorded++;
    return R.view.address;
}
void vk_rt_sun_present_view(VkExec *ex) {
    const VkExecTarget *target=ex->color;
    if (!R.view_frame || R.view_frame!=R.frame || !target->img || target->samples!=1) return;
    if (R.view_w!=ex->pass_w || R.view_h!=ex->pass_h || target->format!=VK_FORMAT_B10G11R11_UFLOAT_PACK32 ||
        !(target->img->usage&VK_IMAGE_USAGE_TRANSFER_DST_BIT)) {
        static int warned;
        if (!warned++) rt_log("pt diagnostic: incompatible tonemap target %ux%u format=%u usage=%x",
            ex->pass_w,ex->pass_h,target->format,target->img->usage);
        return;
    }
    barrier(ex);
    VkBufferImageCopy copy={.imageSubresource={VK_IMAGE_ASPECT_COLOR_BIT,target->level,target->base_layer,1},
        .imageExtent={R.view_w,R.view_h,1}};
    diagnostic_sync(ex->cb);
    vkCmdCopyBufferToImage(ex->cb,R.view.b,target->image,VK_IMAGE_LAYOUT_GENERAL,1,&copy);
    diagnostic_sync(ex->cb);
    vk_exec_draw_new_cb();ex->dirty|=VK_EXEC_DIRTY_ALL;ex->recorded++;
    vk_exec_pass_begin(ex);
    if (cfg_env("XCX_PT_COMPARE") && !(R.frame%16))
        rt_log("pt diagnostic: frame %llu view %d %ux%u before tone map",(unsigned long long)R.frame,pt.v.VIEW,R.view_w,R.view_h);
    R.view_frame=0;
}
int vk_rt_sun_sky_wanted(void) { return R.sky.b && R.sky_frame==R.frame && R.sky_depth.imageView; }
void vk_rt_sun_sky(VkExec *ex) {
    if (!vk_rt_sun_sky_wanted() || !R.hybrid || !ex->color[0].img || ex->color[0].samples!=1) return;
    const VkExecTarget *target=ex->color;
    VkImageView view=vk_exec_target_view(target->img,target->format,VK_IMAGE_VIEW_TYPE_2D,target->aspect,
        target->level,target->base_layer,target->layers,0);
    if (!view) return;
    R.sky_frame=0; // once a frame
    VkDescriptorImageInfo images[2]={R.sky_depth,{R.sampler,view,VK_IMAGE_LAYOUT_GENERAL}};
    // A grid of samples that moves inside its cells from frame to frame: every texel of the map is met by several
    // of them, and over a few frames by every pixel.
    RtSkyCaptureParameters parameters={.sky=R.sky.address,.grid={(target->width+3)/4,(target->height+3)/4},
        .offset={(uint32_t)(R.frame*97u)&255u,(uint32_t)(R.frame*61u)&255u}};
    memcpy(parameters.world,R.sky_world,sizeof parameters.world);
    parameters.projection[0]=R.sky_projection[0];parameters.projection[1]=R.sky_projection[1];
    parameters.projection[2]=(float)(R.frame%(1u<<23))+1;
    barrier(ex);
    int ok=vk_rt_hybrid_sky_record(vk_rt_native_vertex_pipeline(R.hybrid),ex->cb,ex->fence,images,&parameters);
    vk_exec_draw_new_cb();ex->dirty|=VK_EXEC_DIRTY_ALL;ex->recorded++;
    vk_exec_pass_begin(ex);
    // Readout every 600 frames (the map is host-visible; a frame or two behind the GPU): the mean of the visible sky,
    // how much of the map has been seen lately, and its brightest texel against the mean.
    // Scanning device memory from the CPU is expensive on discrete GPUs.
    // Keep the diagnostic opt-in. The sky pass above runs every frame.
    if (R.frame%600==0 && getenv("XCX_RT_SKY_STATS") && !strcmp(getenv("XCX_RT_SKY_STATS"),"1")) {
        VmaAllocationInfo info;vmaGetAllocationInfo(R.c->vma,R.sky.a,&info);const float (*t)[4]=info.pMappedData;
        if (t) {
            float clock=t[RT_SKY_TEXEL_COUNT-1][0],peak=0;uint32_t written=0,fresh=0,peak_at=0;
            for (uint32_t i=0;i<128u*128u;i++) if (t[i][3]!=0) {
                written++;if (clock-t[i][3]<=300) fresh++;
                float y=0.2126f*t[i][0]+0.7152f*t[i][1]+0.0722f*t[i][2];if (y>peak) { peak=y;peak_at=i; }
            }
            const float *w=t[128u*128u+64u];
            rt_log("rt sky: frame=%llu clock %.0f, mean of the visible sky %.3f %.3f %.3f; texels written %u, seen in the last 300 frames %u of 16384; brightest %.3f (%.3f %.3f %.3f) at texel %u,%u",
                (unsigned long long)R.frame,clock,w[0],w[1],w[2],written,fresh,peak,t[peak_at][0],t[peak_at][1],t[peak_at][2],peak_at%128u,peak_at/128u);
        }
    }
    static int reported=-1;
    if (reported!=ok) { reported=ok;rt_log("rt sky: capture before tone mapping %s, scene %ux%u format %u",ok?"recorded":"unavailable",target->width,target->height,target->format); }
}
static void free_props(void) {
    for (uint32_t i=0;i<R.prop_mesh_count;i++) {
        if (R.props[i].as) R.destroy_as(R.c->device,R.props[i].as,NULL);
        free_buffer(&R.props[i].store);
    }
    free(R.props);R.props=NULL;R.prop_mesh_count=0;
    free_buffer(&R.prop_vertices);free_buffer(&R.prop_indices);free_buffer(&R.prop_scratch);
    R.props_ready=0;
}
static void prepare_props_worker(void *arg) {
    const RtPropCache *cache=arg;
    const RtPropHeader *h=(const void*)cache->data;
    const RtPropMesh *meshes=(const void*)(cache->data+h->meshes);
    // The validated cache registry resolves original source indices and LOD
    // signatures. Native snapshots retain their original map-part activation.
    int ok=h->mesh_count<=0xffffff;
    uint32_t n=(uint32_t)h->mesh_count;
    VkAccelerationStructureGeometryKHR *geometry=ok?calloc(n,sizeof *geometry):NULL;
    VkAccelerationStructureBuildGeometryInfoKHR *info=ok?calloc(n,sizeof *info):NULL;
    VkAccelerationStructureBuildRangeInfoKHR *ranges=ok?calloc(n,sizeof *ranges):NULL;
    const VkAccelerationStructureBuildRangeInfoKHR **range_ptrs=ok?calloc(n,sizeof *range_ptrs):NULL;
    R.props=ok?calloc(n,sizeof *R.props):NULL;
    ok=ok && geometry && info && ranges && range_ptrs && R.props;
    if (R.props) R.prop_mesh_count=n;
    if (ok) ok=buffer(&R.prop_vertices,h->vertex_count*16,VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR,cache->data+h->vertices) &&
        buffer(&R.prop_indices,h->index_count*4,VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_BUILD_INPUT_READ_ONLY_BIT_KHR,cache->data+h->indices);
    uint64_t scratch_bytes=0;
    for (uint32_t i=0;ok && i<n;i++) {
        const RtPropMesh *m=meshes+i;
        if (m->index_count/3>R.primitive_limit) { ok=0;break; }
        geometry[i]=(VkAccelerationStructureGeometryKHR){.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_KHR,
            .geometryType=VK_GEOMETRY_TYPE_TRIANGLES_KHR,.flags=VK_GEOMETRY_OPAQUE_BIT_KHR,
            .geometry.triangles={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_GEOMETRY_TRIANGLES_DATA_KHR,
                .vertexFormat=VK_FORMAT_R32G32B32_SFLOAT,.vertexData.deviceAddress=R.prop_vertices.address+m->vertex*16,
                .vertexStride=16,.maxVertex=m->vertex_count-1,.indexType=VK_INDEX_TYPE_UINT32,
                .indexData.deviceAddress=R.prop_indices.address+m->index*4}};
        info[i]=build_info(0,geometry+i,VK_NULL_HANDLE,0);
        info[i].flags=VK_BUILD_ACCELERATION_STRUCTURE_PREFER_FAST_TRACE_BIT_KHR;
        uint32_t triangles=m->index_count/3;
        VkAccelerationStructureBuildSizesInfoKHR sizes={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_BUILD_SIZES_INFO_KHR};
        R.sizes(R.c->device,VK_ACCELERATION_STRUCTURE_BUILD_TYPE_DEVICE_KHR,info+i,&triangles,&sizes);
        if (!buffer(&R.props[i].store,sizes.accelerationStructureSize,VK_BUFFER_USAGE_ACCELERATION_STRUCTURE_STORAGE_BIT_KHR,NULL)) { ok=0;break; }
        VkAccelerationStructureCreateInfoKHR create={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_CREATE_INFO_KHR,
            .buffer=R.props[i].store.b,.size=sizes.accelerationStructureSize,.type=VK_ACCELERATION_STRUCTURE_TYPE_BOTTOM_LEVEL_KHR};
        if (R.create_as(R.c->device,&create,NULL,&R.props[i].as)!=VK_SUCCESS) { ok=0;break; }
        VkAccelerationStructureDeviceAddressInfoKHR address={.sType=VK_STRUCTURE_TYPE_ACCELERATION_STRUCTURE_DEVICE_ADDRESS_INFO_KHR,.accelerationStructure=R.props[i].as};
        R.props[i].address=R.address(R.c->device,&address);
        if (!R.props[i].address || scratch_bytes>UINT64_MAX-R.scratch_alignment-sizes.buildScratchSize) { ok=0;break; }
        scratch_bytes=(scratch_bytes+R.scratch_alignment-1)&~(R.scratch_alignment-1);
        info[i].dstAccelerationStructure=R.props[i].as;
        info[i].scratchData.deviceAddress=scratch_bytes;
        scratch_bytes+=sizes.buildScratchSize;
        ranges[i].primitiveCount=triangles;range_ptrs[i]=ranges+i;
    }
    if (ok) ok=scratch_bytes<=UINT64_MAX-R.scratch_alignment && buffer(&R.prop_scratch,scratch_bytes+R.scratch_alignment,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,NULL);
    if (ok) {
        VkDeviceAddress base=(R.prop_scratch.address+R.scratch_alignment-1)&~(R.scratch_alignment-1);
        for (uint32_t i=0;i<n;i++) info[i].scratchData.deviceAddress+=base;
        // Allocation and AS sizing run on this worker. Hold the shared upload
        // recorder only for the Vulkan commands, then publish after submitting.
        // Later render submissions use the same queue, so the build and barrier
        // precede their TLAS reads without a rendering-thread wait.
        VkCommandBuffer cb=vk_upload_begin();
        rec_build_acceleration(R.build,cb,n,info,range_ptrs);
        VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
            .srcStageMask=VK_PIPELINE_STAGE_2_ACCELERATION_STRUCTURE_BUILD_BIT_KHR,
            .srcAccessMask=VK_ACCESS_2_ACCELERATION_STRUCTURE_WRITE_BIT_KHR,
            .dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT};
        VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
        vkCmdPipelineBarrier2(cb,&dependency);
        vk_upload_end();vk_upload_flush(0);
        R.prop_cache=cache;
        rt_log("rt prop cache: built %u persistent opaque BLASes once; %.1f MiB scratch, native lifetime selection",n,(double)scratch_bytes/(1024*1024));
    } else {
        // Cleanup is performed after the worker publishes failure, on replay.
        // No GPU build was recorded on this path.
        rt_log("rt prop cache: preparation failed; submitted-geometry tracing and native fallback retained");
    }
    free(geometry);free(info);free(ranges);free(range_ptrs);
    __atomic_store_n(&R.props_state,ok?2:-1,__ATOMIC_RELEASE);
}
static void prepare_props(VkExec *ex) {
    (void)ex;
    if (R.props_ready || R.props_failed) return;
    int state=__atomic_load_n(&R.props_state,__ATOMIC_ACQUIRE);
    if (state==2) { R.props_ready=1;return; }
    if (state<0) { free_props();R.props_failed=1;return; }
    if (state) return;
    const RtPropCache *cache=rt_prop_cache_get();if (!cache) return;
    __atomic_store_n(&R.props_state,1,__ATOMIC_RELEASE);
    R.props_worker=plat_thread_new(prepare_props_worker,(void*)cache,"ray geometry prepare");
    if (!R.props_worker) { __atomic_store_n(&R.props_state,-1,__ATOMIC_RELEASE);R.props_failed=1; }
}
// The per-draw timers read the clock some thirty thousand times a frame; they run only with XCX_RT_CPU_TIMINGS.
static inline uint64_t rt_clock(void) {
    static int on=-1;if (on<0) on=getenv("XCX_RT_CPU_TIMINGS")!=NULL;
    return on?kern_now_ns():0;
}
static int count_prop_instances(const RtSceneSnapshot *scene) {
    R.prop_instances=R.prop_cutouts=0;
    if (!R.props_ready || !scene) return 1;
    uint64_t signature=resident_signature(scene);
    // A build is 20 ms of this thread (10 ms the lists of 130 000 instances, 10 ms their rows and uploads), and the
    // game republishes a chunk every few frames while the player moves and, near New LA, while standing: measured
    // on 20 to 59 % of the frames of a played session, each of them 45 ms instead of 25. So a changed scene waits
    // until the last build is XCX_RT_RESIDENT_FRAMES frames old (default 30, 0 builds at once); the rays meet the
    // props of the earlier snapshot meanwhile, whose chunks are held.
    static int wait_frames=-1;
    if (wait_frames<0) { const char *e=getenv("XCX_RT_RESIDENT_FRAMES");wait_frames=e?atoi(e):30;if (wait_frames<0) wait_frames=0; }
    int waits=RC.valid && RC.signature!=signature && RC.cache==R.prop_cache && RC.hybrid==(R.hybrid!=NULL) &&
        R.frame>=resident_built_frame && R.frame-resident_built_frame<(uint64_t)wait_frames;
    if (!waits && (!RC.valid || RC.signature!=signature || RC.cache!=R.prop_cache || RC.hybrid!=(R.hybrid!=NULL))) {
        uint64_t t=rt_clock();int ok=resident_build(scene,signature);g_resident_build_ns+=rt_clock()-t;g_resident_builds++;
        if (!ok) return 0;
    }
    for (unsigned r=0;r<3;r++) if (!isfinite(R.camera[11+r][3])) return 0;
    if (RC.count>R.page_limit-R.active_pages) return 0;
    R.prop_instances=RC.count;R.prop_cutouts=RC.cutouts;return 1;
}
// Diagnostic readback is opt-in and fence-owned. It records the actual GPU outputs,
// rather than recomputing the suspect shader on the CPU and calling that evidence.
typedef struct {
    VkCtx *ctx; VkBuffer buffer; VmaAllocation allocation; void *map;
    uint32_t count; float uniforms[39][4],camera[14][4]; char path[1024];
} Probe;
static void probe_done(void *arg) {
    Probe *j=arg;
    vmaInvalidateAllocation(j->ctx->vma,j->allocation,0,VK_WHOLE_SIZE);
    FILE *f=fopen(j->path,"wb");
    if (f) {
        uint32_t header[]={1,j->count};
        fwrite(header,sizeof header,1,f); fwrite(j->uniforms,sizeof j->uniforms,1,f);
        fwrite(j->camera,sizeof j->camera,1,f); fwrite(j->map,(size_t)j->count*32,1,f); fclose(f);
        rt_log("rt sun: probe saved %s (%u vertices)",j->path,j->count);
    }
    vmaDestroyBuffer(j->ctx->vma,j->buffer,j->allocation); free(j);
}
static void probe_copy(VkExec *ex) {
    if (!R.probe) return;
    Probe *j=calloc(1,sizeof *j); if (!j) return;
    j->ctx=R.c; j->count=R.vertices;
    memcpy(j->uniforms,R.uniforms,sizeof j->uniforms); memcpy(j->camera,R.camera,sizeof j->camera);
    snprintf(j->path,sizeof j->path,"%s-%llu.bin",cfg_get("XCX_RT_SUN_PROBE"),(unsigned long long)R.frame);
    VkBufferCreateInfo bi={.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,.size=R.vertices*32ull,.usage=VK_BUFFER_USAGE_TRANSFER_DST_BIT};
    VmaAllocationCreateInfo ai={.usage=VMA_MEMORY_USAGE_AUTO,
        .flags=VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT|VMA_ALLOCATION_CREATE_MAPPED_BIT};
    VmaAllocationInfo allocation;
    if (vmaCreateBuffer(R.c->vma,&bi,&ai,&j->buffer,&j->allocation,&allocation)!=VK_SUCCESS) { free(j); return; }
    j->map=allocation.pMappedData;
    uint64_t offset=0;
    for (Page *p=R.pages;p && p->vertices;p=p->next) {
        VkBufferCopy copy={.dstOffset=offset,.size=p->vertices*16ull};
        vkCmdCopyBuffer(ex->cb,p->clip.b,j->buffer,1,&copy);
        copy.dstOffset=R.vertices*16ull+offset;
        vkCmdCopyBuffer(ex->cb,p->geometry.b,j->buffer,1,&copy);
        offset+=copy.size;
    }
    VkMemoryBarrier2 mb={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_COPY_BIT,
        .srcAccessMask=VK_ACCESS_2_TRANSFER_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_HOST_BIT,.dstAccessMask=VK_ACCESS_2_HOST_READ_BIT};
    VkDependencyInfo di={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&mb};
    vkCmdPipelineBarrier2(ex->cb,&di); ex->recorded+=3;
    vk_completion_add(ex->fence,probe_done,j);
    // The following AS command uses a device function pointer directly. Finish
    // recorder-owned copies before that command touches the same command buffer.
    rec_drain();
}
static void free_dynamic_cache(void *data) {
    Buffer *b=data;__atomic_sub_fetch(&R.dynamic_cache_bytes,b->bytes,__ATOMIC_RELAXED);free_buffer(b);free(b);
}
static int dynamic_cache(VkExec *ex,DynamicMesh *mesh,uint64_t bytes) {
    static int mib=-1;if(mib<0)mib=rt_knob_n("RT_VERTEX_CACHE_MIB",256);
    if(mib<=0)return 0;
    if(mesh->varying_cache.bytes>=bytes)return 1;
    uint64_t live=__atomic_load_n(&R.dynamic_cache_bytes,__ATOMIC_RELAXED),budget=(uint64_t)mib*1048576;
    // Includes retired buffers until their fence completes; never wait or grow
    // without bound. Failure retains exact per-hit evaluation of every surface.
    if(live>budget || bytes>budget-live)return 0;
    Buffer fresh={0},*old=NULL;
    if(mesh->varying_cache.b){old=malloc(sizeof *old);if(!old)return 0;}
    if(!buffer(&fresh,bytes,VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,NULL)){free_buffer(&fresh);free(old);return 0;}
    __atomic_add_fetch(&R.dynamic_cache_bytes,fresh.bytes,__ATOMIC_RELAXED);
    if(old){*old=mesh->varying_cache;vk_completion_add(ex->fence,free_dynamic_cache,old);}
    mesh->varying_cache=fresh;return 1;
}
static void free_dynamic(void *data) {
    DynamicMesh *m=data;if (m->page) free_page(m->page);
    __atomic_sub_fetch(&R.dynamic_cache_bytes,m->varying_cache.bytes,__ATOMIC_RELAXED);free_buffer(&m->varying_cache);
    vk_rt_material_snapshot_free(&m->vertex);vk_rt_material_snapshot_free(&m->fragment);
    vk_rt_material_snapshot_free(&m->traversal);vk_rt_material_snapshot_free(&m->colour);free(m);
}
static void free_dynamic_work(void *data) {
    Buffer *b=data;free_buffer(b);free_buffer(b+1);free(b);
}
static int dynamic_work(VkExec *ex,uint32_t count) {
    if (count<=R.dynamic_capacity) return 1;
    Buffer fresh[2]={0},*old=malloc(sizeof fresh);if (!old) return 0;
    if (!buffer(fresh,(uint64_t)count*sizeof(RtVertexInput),VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,NULL) ||
        !buffer(fresh+1,(uint64_t)count*sizeof(RtVertexOutput),VK_BUFFER_USAGE_STORAGE_BUFFER_BIT,NULL)) {
        free_buffer(fresh);free_buffer(fresh+1);free(old);return 0;
    }
    old[0]=R.dynamic_input;old[1]=R.dynamic_output;R.dynamic_input=fresh[0];R.dynamic_output=fresh[1];R.dynamic_capacity=count;
    vk_completion_add(ex->fence,free_dynamic_work,old);return 1;
}
static int snapshot_uses(const VkRtMaterialSnapshot *s,uint64_t owner) {
    size_t at=0;if (!s->native_buffers) return 0;
    for (uint32_t i=0;i<s->count;i++) for (uint32_t k=0;k<s->writes[i].write.descriptorCount;k++,at++)
        if (s->native_buffers[at].owner==owner) return 1;
    return 0;
}
// A native recipe supplies the material and vertex program; the current
// queued placement supplies its transform. No last-seen camera geometry.
// XCX_RT_SCENE_SPLIT=1: where the dynamic meshes of a frame end, by exit, with
// their vertices (exit 0: prepared).
static uint32_t dynamic_exits[16],dynamic_exit_vertices[16],dynamic_why[48];
static int scene_split(void);
// XCX_RT_PENDING_NATIVE_MESHES=1: resident and uncached dynamic meshes enter the scene before a bank holds
// their program pair, as before (diagnostic).
static int pending_native_meshes(void) {
    static int value=-1;if(value<0){const char *v=getenv("XCX_RT_PENDING_NATIVE_MESHES");value=v && !strcmp(v,"1");}
    return value;
}
static uint64_t cpu_part[4],cpu_mark[8],cpu_mark_last;
static uint64_t cpu_loop[5],cpu_loop_last;static int cpu_loop_on;
#define LOOP_MARK(i) do{if(cpu_loop_on){uint64_t n_=rt_clock();cpu_loop[i]+=n_-cpu_loop_last;cpu_loop_last=n_;}}while(0)
static uint64_t cpu_tab[5],cpu_tab_last;
#define TAB_MARK(i) do{if(cpu_loop_on){uint64_t n_=rt_clock();cpu_tab[i]+=n_-cpu_tab_last;cpu_tab_last=n_;}}while(0)
#define CPU_MARK(i) do{uint64_t n_=rt_clock();cpu_mark[i]+=n_-cpu_mark_last;cpu_mark_last=n_;}while(0)
static int dynamic_exit(unsigned which,uint32_t vertices) {
    if (which<16) { dynamic_exits[which]++;dynamic_exit_vertices[which]+=vertices; }
    return 1;
}
static int prepare_dynamic_mesh(VkExec *ex,const VkRtMeshRecord *recipe,const RtSceneChunk *object,
    DynamicKey key,const float world[16],float opacity) {
    DynamicMesh *m=nvn_hm_get(&R.dynamic_map,&key);if (m && m->active) return 1;
    uint32_t count=rt_vertex_triangle_count(recipe->source.vertices,recipe->primitive,
        recipe->restart && recipe->source.index_size);if (!count) return 1;
    uint32_t count_hint=count;
    // A mesh whose vertex record was refused is not prepared again for a while:
    // the preparation before the refusal is GPU work every frame otherwise.
    if (m && m->skip_until>R.frame) return dynamic_exit(11,count_hint);
    if (!m) {
        m=calloc(1,sizeof *m);if (!m) return 0;
        m->key=key;m->next=R.dynamic_meshes;R.dynamic_meshes=m;nvn_hm_put(&R.dynamic_map,&key,m);
    }
    // A mesh that needs its program pair in a bank is not prepared while no bank holds the pair: the uniform
    // snapshots and the preparation steps before the same test further down were GPU and CPU work in every frame
    // for every such mesh as long as a bank was compiling (Talon Rock: 470 meshes, 12 ms of GPU time a frame).
    {
        const char *fused=getenv("XCX_RT_FUSED_NATIVE_COLOUR");
        if (fused && !strcmp(fused,"1") && !pending_native_meshes() && !m->varying_cache.b &&
            !(recipe->forward || kills(recipe->fragment_shader))) {
            VkRtMaterial *source=vk_rt_material_pair_source_cache_request(recipe->fragment_shader,recipe->vertex_shader,NULL,NULL);
            VkRtMaterial *bank=source?vk_rt_material_bank_available(&source,1):NULL;
            if (!bank || vk_rt_material_bank_index(bank,source)==UINT32_MAX) { m->skip_until=R.frame+15;return dynamic_exit(12,count_hint); }
        }
    }
    vk_rt_material_snapshot_free(&m->vertex);vk_rt_material_snapshot_free(&m->fragment);vk_rt_material_snapshot_free(&m->traversal);vk_rt_material_snapshot_free(&m->colour);
    if (!vk_rt_mesh_refresh(recipe,ex,R.material_resources,&m->vertex,&m->fragment)) return dynamic_exit(1,count_hint);
    if (recipe->identity.kind==RT_NATIVE_DRAW_PROP && ((recipe->identity.model_flags&4) || recipe->identity.auxiliary_buffer)) {
        const RtSceneSnapshot *scene=rt_scene_replaying();const RtSceneAnimation *animation=NULL,*auxiliary=NULL;
        if (scene) for (uint32_t i=0;i<scene->count;i++) {
            const RtSceneChunk *chunk=scene->chunks[i];
            if (chunk->owner!=key.owner || chunk->generation!=key.generation) continue;
            for (uint32_t j=0;j<chunk->animation_count;j++) if (chunk->animations[j].instance==key.placement &&
                chunk->animations[j].model==key.model) {
                    if (chunk->animations[j].kind==0) animation=chunk->animations+j;
                    else if (chunk->animations[j].kind==1) auxiliary=chunk->animations+j;
                }
            break;
        }
        if ((recipe->identity.model_flags&4) && (!animation ||
            !vk_rt_mesh_animation_uniforms(recipe,animation,R.material_resources,&m->vertex,1) ||
            !vk_rt_mesh_animation_uniforms(recipe,animation,R.material_resources,&m->fragment,0))) return dynamic_exit(2,count_hint);
        if (recipe->identity.auxiliary_buffer && (!auxiliary ||
            !vk_rt_mesh_auxiliary_uniforms(recipe,auxiliary,R.material_resources,&m->vertex,&m->fragment))) return dynamic_exit(3,count_hint);
    }
    if (!vk_rt_preparation_run(vk_rt_native_vertex_pipeline(R.hybrid),ex,recipe,object,world,R.camera,opacity,
        R.material_resources,&m->vertex,&m->fragment)) return dynamic_exit(4,count_hint);
    const RtMaterialInterface *face=vk_rt_material_interface(m->fragment.pipeline);
    const RtVertexInterface *vertex=vk_rt_vertex_interface(m->vertex.pipeline);
    if (!face || (!recipe->forward && (face->output_mask&0x1e)!=0x1e)) return dynamic_exit(5,count_hint);
    int cutout=recipe->forward || kills(recipe->fragment_shader);
    const char *fused_colour=getenv("XCX_RT_FUSED_NATIVE_COLOUR");
    if (cutout) {
        VkRtMaterial *pair=vk_rt_material_pair_cache_request(recipe->fragment_shader,recipe->vertex_shader,NULL,NULL);
        if(!vk_rt_material_pair_snapshot(pair,&m->fragment,&m->vertex,&m->traversal))return dynamic_exit(6,count_hint);
        face=vk_rt_material_interface(pair);
    } else if(fused_colour && !strcmp(fused_colour,"1")) {
        VkRtMaterial *source=vk_rt_material_pair_source_cache_request(recipe->fragment_shader,recipe->vertex_shader,NULL,NULL);
        vk_rt_material_pair_snapshot(source,&m->fragment,&m->vertex,&m->colour);
        // A mesh without a varying cache needs its vertex program at every hit; see the resident meshes.
        VkRtMaterial *bank=source?vk_rt_material_bank_available(&source,1):NULL;
        if(!pending_native_meshes() && !m->varying_cache.b && (!bank || vk_rt_material_bank_index(bank,source)==UINT32_MAX))
            return dynamic_exit(10,count_hint);
    }
    if (!m->page || m->page->capacity<count) {
        Page *fresh=allocate_page_size(count,count);if (!fresh) return 0;
        if (m->page) vk_completion_add(ex->fence,free_page,m->page);m->page=fresh;
    }
    if (!dynamic_work(ex,count)) return 0;
    VkDescriptorBufferInfo input={R.dynamic_input.b,0,(uint64_t)count*sizeof(RtVertexInput)},
        output={R.dynamic_output.b,0,(uint64_t)count*sizeof(RtVertexOutput)};
    if (object && (!vk_rt_mesh_pose_uniforms(recipe,ex,object,&m->fragment) ||
        (snapshot_uses(&m->fragment,recipe->identity.transform_buffer) &&
         !vk_rt_mesh_object_uniforms(recipe,ex,world,R.camera,opacity,&m->fragment)))) return dynamic_exit(7,count_hint);
    m->material=(RtMaterialGeometry){.vertices=count,.reserved=recipe->lighting_stencil,.flags=recipe->forward?1u:0u};
    m->material.blend_factors=recipe->blend.factors;m->material.blend_control=recipe->blend.control;
    memcpy(m->material.blend_constant,recipe->blend.constant,sizeof recipe->blend.constant);
    if (!rt_material_vertex_link(&m->material,vertex,face)) return dynamic_exit(8,count_hint);
    { extern int vk_rt_mesh_why;vk_rt_mesh_why=0; }
    m->material.vertex_source=vk_rt_mesh_fetch_prepare(vk_rt_native_vertex_pipeline(R.hybrid),ex,recipe,world,R.camera,opacity,R.material_resources,m->vertex.prepared);
    if (!m->material.vertex_source || !vk_rt_mesh_vertex_record(vk_rt_native_vertex_pipeline(R.hybrid),ex,recipe,&m->vertex,
        world,R.camera,opacity,R.material_resources,&input,&output)) {
        extern int vk_rt_mesh_why;
        if (vk_rt_mesh_why>0 && vk_rt_mesh_why<48) dynamic_why[vk_rt_mesh_why]++;
        if (vk_rt_mesh_why==28) m->skip_until=R.frame+300;
        return dynamic_exit(9,count_hint);
    }
    memcpy(m->material.viewport_scale,R.material_draws[0].material_geometry.viewport_scale,sizeof m->material.viewport_scale);
    memcpy(m->material.viewport_bias,R.material_draws[0].material_geometry.viewport_bias,sizeof m->material.viewport_bias);
    m->material.flags|=rt_material_facing_flags(recipe->polygon_cull,recipe->polygon_ccw,R.camera,m->material.viewport_scale);
    barrier(ex);vkCmdBindPipeline(ex->cb,VK_PIPELINE_BIND_POINT_COMPUTE,R.dynamic_pipeline);
    RtMaterialGeometry cached=m->material;uint32_t mask=rt_material_compact_vertex_layout(&cached);
    int cache=dynamic_cache(ex,m,(uint64_t)count*cached.stride);
    struct { uint64_t source,destination,varyings;uint32_t count,first,mask,stride; } pc={
        R.dynamic_output.address,m->page->clip.address,cache?m->varying_cache.address:0,count,0,mask,cached.stride};
    for (uint32_t first=0;first<count;) {
        uint32_t n=count-first;uint64_t limit=(uint64_t)R.c->props.limits.maxComputeWorkGroupCount[0]*256;
        if (n>limit) n=(uint32_t)limit;pc.first=first;
        vkCmdPushConstants(ex->cb,R.dynamic_layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof pc,&pc);
        vkCmdDispatch(ex->cb,(n+255)/256,1,1);first+=n;
    }
    barrier(ex);
    if(cache){cached.clip=m->page->clip.address;cached.varyings=m->varying_cache.address;cached.vertex_source=0;m->material=cached;}
    m->page->vertices=count;m->page->layout=count;m->page->cutout=cutout;
    m->kind=recipe->identity.kind;m->active=1;R.dynamic_count++;R.dynamic_cutouts+=cutout;
    return dynamic_exit(10,count_hint);
}
static int prepare_dynamic(VkExec *ex,const RtSceneSnapshot *scene) {
    if (!R.hybrid || !scene || !R.material_resources || !R.dynamic_pipeline) return 1;
    nvn_hmap owners,captured;nvn_hm_init(&owners,sizeof(uint64_t));nvn_hm_init(&captured,sizeof(DynamicKey));
    for (uint32_t i=0;i<scene->count;i++) nvn_hm_put(&owners,&scene->chunks[i]->owner,scene->chunks[i]);
    for (uint32_t i=0;i<R.material_draw_count;i++) {
        const RtNativeDraw *n=&R.material_draws[i].native;
        if (n->valid && n->kind==RT_NATIVE_DRAW_OBJECT) {
            DynamicKey key={n->owner,n->generation,n->model,n->mesh,UINT32_MAX,0};nvn_hm_put(&captured,&key,(void*)1);
        }
    }
    DynamicMesh **slot=&R.dynamic_meshes;
    while (*slot) {
        DynamicMesh *m=*slot;const RtSceneChunk *object=nvn_hm_get(&owners,&m->key.owner);
        if (object && object->generation==m->key.generation) { slot=&m->next;continue; }
        *slot=m->next;nvn_hm_del(&R.dynamic_map,&m->key);vk_completion_add(ex->fence,free_dynamic,m);
    }
    int ok=1;
    for (uint32_t i=0;i<scene->count && ok;i++) {
        const RtSceneChunk *object=scene->chunks[i];
        if (object->group!=UINT32_MAX || object->count!=1) continue;
        for (uint32_t j=0;j<object->mesh_count;j++) {
            const RtSceneMesh *selected=object->meshes+j;
            DynamicKey key={object->owner,object->generation,selected->model,selected->mesh,UINT32_MAX,0};
            const VkRtMeshRecord *recipe=vk_rt_mesh_cache_find(R.mesh_cache,key.owner,key.generation,key.model,key.mesh,selected->pass);
            if (!recipe || recipe->identity.kind!=RT_NATIVE_DRAW_OBJECT || !recipe->identity.transform_buffer ||
                recipe->identity.transform_buffer!=selected->transform_buffer) continue;
            if (recipe->forward) key.pad=0x80000000u|selected->pass;
            if (nvn_hm_get(&captured,&key)) continue;
            DynamicMesh *m=nvn_hm_get(&R.dynamic_map,&key);if (m && m->active) continue;
            uint32_t count=rt_vertex_triangle_count(recipe->source.vertices,recipe->primitive,
                recipe->restart && recipe->source.index_size);if (!count) continue;
            if (!prepare_dynamic_mesh(ex,recipe,object,key,selected->world,selected->opacity)) { ok=0;break; }
        }
    }
    // Resident terrain/prop owners without an exported cache still have native
    // geometry and material recipes. Track placements separately from meshes.
    nvn_hmap groups,attempts;nvn_hm_init(&groups,sizeof(DynamicKey));nvn_hm_init(&attempts,sizeof(DynamicKey));
    typedef struct { uint32_t expected,ready; } Group;
    for (uint32_t ci=0;ci<scene->count && ok;ci++) {
      const RtSceneChunk *chunk=scene->chunks[ci];
      // Object recipes were handled above. None can pass the non-object
      // placement test below, even when an engine-less chunk scans the cache.
      if (!chunk->count || chunk->part!=chunk->view_part || chunk->native_kind==RT_NATIVE_DRAW_OBJECT) continue;
      const VkRtMeshRecord *first=chunk->engine?vk_rt_mesh_cache_first_engine(R.mesh_cache,chunk->engine):vk_rt_mesh_cache_first_owner(R.mesh_cache,chunk->owner);
      for (const VkRtMeshRecord *recipe=first;recipe && ok;recipe=chunk->engine?recipe->engine_next:recipe->owner_next) {
        int native_instance=recipe->identity.kind==RT_NATIVE_DRAW_PROP && ((recipe->identity.model_flags&12) || recipe->identity.auxiliary_buffer);
        if (recipe->identity.kind==RT_NATIVE_DRAW_OBJECT || recipe->identity.kind!=chunk->native_kind ||
            (!chunk->engine && (recipe->identity.owner!=chunk->owner || recipe->identity.generation!=chunk->generation)) ||
            (chunk->group!=UINT32_MAX && !native_instance && !recipe->forward)) continue;
        DynamicKey group_key={chunk->owner,chunk->generation,recipe->identity.model,recipe->identity.mesh,UINT32_MAX,0};
        if (recipe->forward) group_key.pad=0x80000000u|recipe->identity.pass;
        DynamicKey attempt=group_key;attempt.pad=recipe->identity.pass;
        if (nvn_hm_get(&attempts,&attempt)) continue;
        nvn_hm_put(&attempts,&attempt,(void*)1);
        const VkRtMeshRecord *selected=vk_rt_mesh_cache_for_chunk(R.mesh_cache,chunk,
            recipe->identity.model,recipe->identity.mesh,recipe->identity.pass);
        if (!selected) continue;
        Group *group=nvn_hm_get(&groups,&group_key);
        if (!group) {
            group=calloc(1,sizeof *group);if (!group) { ok=0;break; }
            for (uint32_t j=0;j<chunk->count;j++) {
                const RtScenePlacement *p=chunk->placements+j;
                if (p->model==group_key.model && !p->excluded[0] && !p->excluded[1]) group->expected++;
            }
            nvn_hm_put(&groups,&group_key,group);
        }
        for (uint32_t j=0;j<chunk->count;j++) {
            const RtScenePlacement *p=chunk->placements+j;
            if (p->model!=group_key.model || p->excluded[0] || p->excluded[1]) continue;
            DynamicKey key=group_key;key.placement=j;
            if (!prepare_dynamic_mesh(ex,selected,NULL,key,p->world,1)) { ok=0;break; }
        }
    }
    }
    for (DynamicMesh *m=R.dynamic_meshes;m;m=m->next) if (m->active && m->kind!=RT_NATIVE_DRAW_OBJECT) {
        DynamicKey key=m->key;key.placement=UINT32_MAX;Group *group=nvn_hm_get(&groups,&key);
        if (group) group->ready++;
    }
    for (uint32_t i=0;i<groups.cap;i++) if (groups.vals[i]) {
        const Group *group=groups.vals[i];
        if (group->expected && group->expected==group->ready) nvn_hm_put(&R.replaced,groups.keys+(size_t)i*groups.klen,(void*)1);
    }
    for (DynamicMesh *m=R.dynamic_meshes;m;m=m->next) if (m->active && m->kind!=RT_NATIVE_DRAW_OBJECT) {
        DynamicKey key=m->key;key.placement=UINT32_MAX;
        if (!nvn_hm_get(&R.replaced,&key)) { m->active=0;R.dynamic_count--;R.dynamic_cutouts-=m->page->cutout; }
    }
    if (scene_split() && !(R.frame%120)) {
        char text[512];int at=0;
        for (unsigned i=0;i<16;i++) if (dynamic_exits[i]) at+=snprintf(text+at,sizeof text-at," %u:%u/%u",i,dynamic_exits[i],dynamic_exit_vertices[i]);
        rt_log("rt dynamic meshes: frame=%llu exit:count/vertices%s (last exit number is the prepared one)",(unsigned long long)R.frame,text);
        at=0;text[0]=0;
        for (unsigned i=0;i<48;i++) if (dynamic_why[i]) at+=snprintf(text+at,sizeof text-at," %u:%u",i,dynamic_why[i]);
        rt_log("rt dynamic meshes: frame=%llu vertex record refusals, number:count%s",(unsigned long long)R.frame,text);
    }
    memset(dynamic_why,0,sizeof dynamic_why);memset(dynamic_exits,0,sizeof dynamic_exits);memset(dynamic_exit_vertices,0,sizeof dynamic_exit_vertices);
    nvn_hm_clear(&groups,free);free(groups.keys);free(groups.vals);
    free(attempts.keys);free(attempts.vals);
    free(owners.keys);free(owners.vals);free(captured.keys);free(captured.vals);
    return ok;
}
static int trace_materials(VkExec *ex,const VkDescriptorImageInfo visibility_images[3],const RtVisibilityParameters *visibility);
// A resident cut-out runs its native vertex and fragment program for every leaf a ray meets. While most banks were
// still compiling hardly any was resident; with every bank ready 322 were, and Talon Rock went from 20 to 58 ms (sun
// 1.6 -> 29 ms, shadows of the bounce light 0.3 -> 7.6 ms). They stay on their captured draws, which have opacity
// micromaps and texture coordinates ready. XCX_RT_RESIDENT_CUTOUTS=1 makes them resident again.
static int resident_cutouts(void) { static int v=-1;if (v<0) { const char *e=getenv("XCX_RT_RESIDENT_CUTOUTS");v=e && !strcmp(e,"1"); } return v; }
static int rows_forced(void) { static int v=-1;if (v<0) { const char *e=getenv("XCX_RT_RESIDENT_ROWS");v=e && !strcmp(e,"2"); } return v; } // diagnostic
static void convert_page(VkExec *ex,Page *p,int stable) {
    VkWriteDescriptorSet writes[2]={0};
    VkDescriptorBufferInfo buffers[]={{p->clip.b,0,VK_WHOLE_SIZE},{p->geometry.b,0,VK_WHOLE_SIZE}};
    for (int i=0;i<2;i++) writes[i]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=(uint32_t)i,
        .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_STORAGE_BUFFER,.pBufferInfo=&buffers[i]};
    rec_push(R.push,ex->cb,VK_PIPELINE_BIND_POINT_COMPUTE,R.convert_layout,0,2,writes);
    struct { float inverse[16]; uint32_t count,stable; } pc;
    memcpy(pc.inverse,R.uniforms,64); pc.count=p->vertices; pc.stable=stable;
    vkCmdBindPipeline(ex->cb,VK_PIPELINE_BIND_POINT_COMPUTE,R.convert);
    vkCmdPushConstants(ex->cb,R.convert_layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof pc,&pc);
    vkCmdDispatch(ex->cb,(p->vertices+255)/256,1,1);
}
// XCX_RT_SCENE_SETS=1: the captured pages and dynamic meshes of the scene, whenever their set changes.
static void report_scene_set(void) {
    static int on=-1;if (on<0) { const char *v=getenv("XCX_RT_SCENE_SETS");on=v && !strcmp(v,"1"); }
    if (!on) return;
    uint64_t hash=0;uint32_t count=0;static uint64_t last;
    for (DynamicMesh *m=R.dynamic_meshes;m;m=m->next) if (m->active) {
        uint64_t h=(m->key.owner^(uint64_t)m->key.model<<40^(uint64_t)m->key.mesh<<20^m->key.placement)*0x9e3779b97f4a7c15ull;hash+=h^h>>29;count++;
    }
    for (Page *p=R.pages;p && p->vertices;p=p->next) count++;
    hash+=count;if (hash==last) return;last=hash;
    for (Page *p=R.pages;p && p->vertices;p=p->next) rt_log("rt scene set: frame=%llu page leaf=%u cutout=%u mover=%u scenery=%u vertices=%u refits=%u",
        (unsigned long long)R.frame,p->leaf,p->cutout,p->moving_opaque,p->scenery_opaque,p->vertices,p->refits);
    for (DynamicMesh *m=R.dynamic_meshes;m;m=m->next) if (m->active)
        rt_log("rt scene set: frame=%llu mesh owner=%llx kind=%u model=%u mesh=%u placement=%d pad=%x cutout=%u vertices=%u refits=%u",
            (unsigned long long)R.frame,(unsigned long long)m->key.owner,m->kind,m->key.model,m->key.mesh,(int)m->key.placement,
            m->key.pad,m->page->cutout,m->page->vertices,m->page->refits);
}
// Batch independent BLASes with disjoint aligned scratch ranges, as in
// Falcor Scene::buildBlas and RTX Remix AccelManager. No geometry is omitted.
static int batch_page_builds(VkExec *ex,int stable,uint32_t *updates,uint32_t *builds) {
    const char *option=getenv("XCX_RT_BATCH_BLAS");
    if(!option || strcmp(option,"1"))return 0;
    uint64_t limit=(uint64_t)R.active_pages+R.dynamic_count;
    if(!limit || limit>UINT32_MAX || limit>SIZE_MAX/sizeof(VkAccelerationStructureBuildGeometryInfoKHR))return 0;
    Page **pages=calloc((size_t)limit,sizeof *pages);
    VkAccelerationStructureGeometryKHR *geometries=calloc((size_t)limit,sizeof *geometries);
    VkAccelerationStructureBuildGeometryInfoKHR *infos=calloc((size_t)limit,sizeof *infos);
    VkAccelerationStructureBuildRangeInfoKHR *ranges=calloc((size_t)limit,sizeof *ranges);
    const VkAccelerationStructureBuildRangeInfoKHR **range_ptrs=calloc((size_t)limit,sizeof *range_ptrs);
    int ok=0;uint32_t count=0;
    if(!pages || !geometries || !infos || !ranges || !range_ptrs)goto done;
    for(Page *p=R.pages;p && p->vertices;p=p->next){if(count>=limit)goto done;pages[count++]=p;}
    for(DynamicMesh *m=R.dynamic_meshes;m;m=m->next)if(m->active){if(count>=limit)goto done;pages[count++]=m->page;}
    if(!count)goto done;
    uint64_t align=R.scratch_alignment,required=align;
    if(!align || (align&(align-1)))goto done;
    for(uint32_t i=0;i<count;i++) {
        uint64_t bytes=pages[i]->scratch.bytes;
        if(!bytes || bytes>UINT64_MAX-(align-1))goto done;
        bytes=(bytes+align-1)&~(align-1);
        if(bytes>UINT64_MAX-required)goto done;required+=bytes;
    }
    if(required<R.build_scratch_required)required=R.build_scratch_required;
    // Failed growth keeps the previous serial arena and exact serial work.
    if(!reserve_build_scratch_bytes(ex,required))goto done;
    uint64_t address=build_scratch_address();
    for(uint32_t i=0;i<count;i++) {
        Page *p=pages[i];geometries[i]=triangles(p);infos[i]=page_build_info(p,geometries+i);
        infos[i].scratchData.deviceAddress=address;
        address+=(p->scratch.bytes+align-1)&~(align-1);
        ranges[i]=(VkAccelerationStructureBuildRangeInfoKHR){.primitiveCount=p->vertices/3};range_ptrs[i]=ranges+i;
        convert_page(ex,p,stable);
    }
    // Conversion destinations and AS stores are disjoint. One dependency
    // makes all converted positions available before the batch; another orders
    // these writes before TLAS construction and any later scratch reuse.
    barrier(ex);synchronize_build_scratch(ex->cb);
    rec_build_acceleration(R.build,ex->cb,count,infos,range_ptrs);
    for(uint32_t i=0;i<count;i++) {
        Page *p=pages[i];
        if(infos[i].mode==VK_BUILD_ACCELERATION_STRUCTURE_MODE_UPDATE_KHR){(*updates)++;p->refits++;}else{(*builds)++;p->refits=0;}
        p->previous_vertices=p->vertices;p->previous_layout=p->layout;
    }
    barrier(ex);ok=1;
    static uint64_t last_bytes;static uint32_t last_count;
    if(last_bytes!=required || last_count!=count){
        rt_log("rt AS batch: %u independent BLASes, scratch=%.1f MiB (serial maximum=%.1f MiB)",count,required/1048576.0,R.build_scratch_required/1048576.0);
        last_bytes=required;last_count=count;
    }
 done:
    free(pages);free(geometries);free(infos);free(ranges);free(range_ptrs);return ok;
}
// XCX_RT_SCENE_SPLIT=1: GPU time of the parts of "prepare dynamic scene".
static int scene_split(void) {
    static int on=-1;
    if(on<0){const char *o=getenv("XCX_RT_SCENE_SPLIT");on=o && !strcmp(o,"1");}
    return on;
}
typedef struct { VkCtx *c;VkQueryPool pool;uint64_t frame;uint32_t count,builds,updates,count_changes,layout_changes;
    uint64_t build_vertices,update_vertices;uint32_t identity_changes[7]; } RtSceneTimer;
static void finish_scene_timer(void *arg) {
    RtSceneTimer *t=arg;uint64_t ticks[8];
    static const char *coarse[]={"prepare dynamic scene","capture conversion and BLAS","TLAS","sun visibility"};
    static const char *fine[]={"props","dynamic meshes","instance records","capture conversion and BLAS","TLAS","sun visibility","?"};
    const char **names=scene_split()?fine:coarse;
    if(t->count>1 && vkGetQueryPoolResults(t->c->device,t->pool,0,t->count,
        sizeof ticks,ticks,sizeof(uint64_t),VK_QUERY_RESULT_64_BIT)==VK_SUCCESS)
        for(uint32_t i=1;i<t->count;i++)if(ticks[i]>=ticks[i-1])
            rt_log("rt scene stage: frame=%llu %s %.3f ms",(unsigned long long)t->frame,names[i-1],
                (ticks[i]-ticks[i-1])*t->c->props.limits.timestampPeriod/1e6);
    if(t->count>=3)rt_log("rt scene AS work: frame=%llu builds=%u updates=%u build-vertices=%llu update-vertices=%llu count-changes=%u layout-changes=%u",
        (unsigned long long)t->frame,t->builds,t->updates,(unsigned long long)t->build_vertices,
        (unsigned long long)t->update_vertices,t->count_changes,t->layout_changes);
    if(t->count>=3)rt_log("rt scene identity changes: frame=%llu draw-key=%u program=%u used-inputs=%u all-bindings=%u native-object=%u per-vertex=%u per-instance=%u",
        (unsigned long long)t->frame,t->identity_changes[0],t->identity_changes[1],t->identity_changes[2],t->identity_changes[3],t->identity_changes[4],t->identity_changes[5],t->identity_changes[6]);
    vkDestroyQueryPool(t->c->device,t->pool,NULL);free(t);
}
static void scene_stamp(RtSceneTimer *t,VkExec *ex) {
    if(t && t->count<8)vkCmdWriteTimestamp2(ex->cb,VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,t->pool,t->count++);
}
static RtSceneTimer *scene_timer(VkExec *ex) {
    const char *option=getenv("XCX_RT_GPU_TIMINGS");
    if(!ex->fence || !option || strcmp(option,"1"))return NULL;
    RtSceneTimer *t=calloc(1,sizeof *t);if(!t)return NULL;
    t->c=R.c;t->frame=R.frame;
    VkQueryPoolCreateInfo info={.sType=VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO,.queryType=VK_QUERY_TYPE_TIMESTAMP,.queryCount=8};
    if(vkCreateQueryPool(t->c->device,&info,NULL,&t->pool)!=VK_SUCCESS){free(t);return NULL;}
    vkCmdResetQueryPool(ex->cb,t->pool,0,8);scene_stamp(t,ex);
    vk_completion_add(ex->fence,finish_scene_timer,t);return t;
}
typedef struct { VkCtx *c;VkQueryPool pool;uint64_t frame;uint32_t count,capacity; } RtPageTimer;
static void finish_page_timer(void *arg) {
    RtPageTimer *t=arg;uint64_t *ticks=calloc(t->count,sizeof *ticks);
    if(ticks && t->count && vkGetQueryPoolResults(t->c->device,t->pool,0,t->count,
        (size_t)t->count*sizeof *ticks,ticks,sizeof *ticks,VK_QUERY_RESULT_64_BIT)==VK_SUCCESS) {
        uint64_t convert=0,build=0;
        for(uint32_t i=0;i+2<t->count;i+=3) {
            if(ticks[i+1]>=ticks[i])convert+=ticks[i+1]-ticks[i];
            if(ticks[i+2]>=ticks[i+1])build+=ticks[i+2]-ticks[i+1];
        }
        rt_log("rt scene AS spans: frame=%llu pages=%u conversion=%.3f ms build=%.3f ms",
            (unsigned long long)t->frame,t->count/3,convert*t->c->props.limits.timestampPeriod/1e6,
            build*t->c->props.limits.timestampPeriod/1e6);
    }
    free(ticks);vkDestroyQueryPool(t->c->device,t->pool,NULL);free(t);
}
static RtPageTimer *page_timer(VkExec *ex) {
    uint64_t count=((uint64_t)R.active_pages+R.dynamic_count)*3;
    if(!ex->fence || !count || count>UINT32_MAX)return NULL;
    RtPageTimer *t=calloc(1,sizeof *t);if(!t)return NULL;
    t->c=R.c;t->frame=R.frame;t->capacity=(uint32_t)count;
    VkQueryPoolCreateInfo info={.sType=VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO,.queryType=VK_QUERY_TYPE_TIMESTAMP,.queryCount=t->capacity};
    if(vkCreateQueryPool(t->c->device,&info,NULL,&t->pool)!=VK_SUCCESS){free(t);return NULL;}
    vkCmdResetQueryPool(ex->cb,t->pool,0,t->capacity);
    vk_completion_add(ex->fence,finish_page_timer,t);return t;
}
static void page_stamp(RtPageTimer *t,VkExec *ex) {
    if(t && t->count<t->capacity)vkCmdWriteTimestamp2(ex->cb,VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,t->pool,t->count++);
}
static void trace(VkExec *ex) {
    const RtSceneSnapshot *scene=rt_scene_replaying();
    static uint64_t seen_revision=UINT64_MAX;
    if (scene && scene->revision!=seen_revision && (seen_revision==UINT64_MAX || !(R.frame%120))) {
        uint64_t active=0,excluded=0;
        for (uint32_t g=0;g<scene->count;g++) {
            const RtSceneChunk *chunk=scene->chunks[g];
            for (uint32_t i=0;i<chunk->count;i++) {
                const RtScenePlacement *p=chunk->placements+i;
                if (chunk->part==chunk->view_part && !p->excluded[0] && !p->excluded[1]) active++;else excluded++;
            }
        }
        rt_log("rt scene observer: queued revision %llu, %u owners, %llu active placements, %llu excluded; persistent cache readiness=%d",
            (unsigned long long)scene->revision,scene->count,(unsigned long long)active,(unsigned long long)excluded,R.props_ready);
        seen_revision=scene->revision;
    }
    R.done=1;
    // Diagnostic isolation only. Capture still runs through the same patched
    // vertex pipelines; leave the native mask intact when stopping here.
    const char *stage=cfg_value("XCX_RT_SUN_DIAGNOSTIC_STAGE");
    if (!strcmp(stage,"capture")) {
        coverage(7,"diagnostic: vertex capture only, native shadow mask");
        return;
    }
    int sunless=R.sunless;
    if (!R.vertices || R.overflow || !R.depth_view || (!sunless && (!ex->color[0].img || !(ex->color[0].img->usage&VK_IMAGE_USAGE_STORAGE_BIT)))) {
        coverage(3,"native: no usable captured geometry or shadow target");
        if (!(R.frame%120)) rt_log("rt sun: original mask retained, vertices=%u overflow=%d",R.vertices,R.overflow);
        return;
    }
    VkImageView mask=sunless?VK_NULL_HANDLE:vk_exec_target_view(ex->color[0].img,ex->color[0].format,VK_IMAGE_VIEW_TYPE_2D,VK_IMAGE_ASPECT_COLOR_BIT,0,0,1,0);
    if (!mask && !sunless) return;
    if (sunless) {
        // What the sun pass's uniform block supplies, from the camera block of
        // the G-buffer draws and the constant depth packing.
        if (!R.camera_seen || !(R.camera[3][0]!=0) || !(R.camera[4][1]!=0)) return;
        memset(R.uniforms,0,sizeof R.uniforms);
        R.uniforms[0][0]=1/R.camera[3][0];R.uniforms[1][1]=1/R.camera[4][1];
        R.uniforms[28][0]=-0.12451171875f;R.uniforms[28][1]=-31.875f;R.uniforms[28][2]=-8160.0f;
    }
    int geometry=rt_knob("RT_SUN_GEOMETRY","1");
    int stable=geometry==2 ? rt_ab() : geometry!=0;
    // This algebra requires the observed symmetric perspective projection, a
    // shared view for captured camera blocks, and the same inverse XY scales.
    // Unsupported cameras keep their native shadows; never guess a transform.
    const float *p=&R.camera[3][0];
    int canonical=R.camera_seen && !R.camera_mismatch && p[14]==-1 && p[15]==0 &&
        p[1]==0 && p[2]==0 && p[3]==0 && p[4]==0 && p[6]==0 && p[7]==0 &&
        p[8]==0 && p[9]==0 && p[12]==0 && p[13]==0 &&
        fabsf(p[0]*R.uniforms[0][0]-1)<1e-5f && fabsf(p[5]*R.uniforms[1][1]-1)<1e-5f;
    if (!rt_world_camera_valid(R.camera) || ((stable || cfg_bool("XCX_RT_SUN_FIXED_LIGHT")) && !canonical)) {
        coverage(4,"native: unsupported camera projection");
        if (!(R.frame%120)) rt_log("rt sun: native mask retained: unverified camera projection, seen=%d mismatch=%d",R.camera_seen,R.camera_mismatch);
        return;
    }
    barrier(ex);
    RtSceneTimer *scene_time=scene_timer(ex);
    prepare_props(ex);
    if (scene_split()) { barrier(ex);scene_stamp(scene_time,ex); }
    if (!count_prop_instances(scene)) { capacity_failure("persistent scene identity, transform or device instance limit");return; }
    CPU_MARK(0);
    if (!prepare_dynamic(ex,scene)) { capacity_failure("dynamic scene allocation");return; }
    CPU_MARK(1);
    if (scene_split()) { barrier(ex);scene_stamp(scene_time,ex); }
    uint64_t total=(uint64_t)R.active_pages+R.prop_instances+R.dynamic_count;
    if (total>R.page_limit || total>UINT32_MAX) { capacity_failure("dynamic scene device instance limit");return; }
    R.total_instances=(uint32_t)total;
    if (!top_for(ex)) { capacity_failure("TLAS allocation"); return; }
    if (!reserve_build_scratch(ex)) { capacity_failure("shared acceleration scratch allocation");return; }
    CPU_MARK(2);omm_frame(ex);
    update_world_instances_for(ex,ex->cb);CPU_MARK(3);
    barrier(ex);scene_stamp(scene_time,ex);
    VkWriteDescriptorSet writes[3]={0};
    uint32_t updates=0,builds=0;
    // Snapshot reasons before either recorder updates the previous-page state.
    // These counters accompany completed GPU timings, including early frames
    // before the periodic scene log, without reading back or waiting on GPU work.
    if(scene_time) {
        Page *captured=R.pages;DynamicMesh *dynamic=R.dynamic_meshes;
        for(;;) {
            Page *p=NULL;
            if(captured && captured->vertices){p=captured;captured=captured->next;}
            else {while(dynamic && !dynamic->active)dynamic=dynamic->next;
                if(!dynamic)break;p=dynamic->page;dynamic=dynamic->next;}
            for(unsigned i=0;i<7;i++)scene_time->identity_changes[i]+=p->identity_changes[i];
            if(page_refits(p)) {
                scene_time->updates++;scene_time->update_vertices+=p->vertices;
            } else {
                scene_time->builds++;scene_time->build_vertices+=p->vertices;
                scene_time->count_changes+=p->vertices!=p->previous_vertices;
                scene_time->layout_changes+=p->layout!=p->previous_layout;
            }
        }
    }
    report_scene_set();
    Page *captured_page=R.pages;DynamicMesh *dynamic_page=R.dynamic_meshes;
    int batched=batch_page_builds(ex,stable,&updates,&builds);
    RtPageTimer *page_time=scene_time && !batched?page_timer(ex):NULL;
    if(!batched)for (;;) {
        Page *p=NULL;
        if (captured_page && captured_page->vertices) { p=captured_page;captured_page=captured_page->next; }
        else {
            while (dynamic_page && !dynamic_page->active) dynamic_page=dynamic_page->next;
            if (!dynamic_page) break;p=dynamic_page->page;dynamic_page=dynamic_page->next;
        }
        page_stamp(page_time,ex);
        convert_page(ex,p,stable);barrier(ex);page_stamp(page_time,ex);
        VkAccelerationStructureGeometryKHR g=triangles(p);
        VkAccelerationStructureBuildGeometryInfoKHR info=page_build_info(p,&g);
        VkAccelerationStructureBuildRangeInfoKHR range={.primitiveCount=p->vertices/3};
        const VkAccelerationStructureBuildRangeInfoKHR *ranges=&range;
        if (info.mode==VK_BUILD_ACCELERATION_STRUCTURE_MODE_UPDATE_KHR) { updates++;p->refits++; } else { builds++;p->refits=0; }
        synchronize_build_scratch(ex->cb);
        rec_build_acceleration(R.build,ex->cb,1,&info,&ranges);
        p->previous_vertices=p->vertices; p->previous_layout=p->layout;
        barrier(ex);page_stamp(page_time,ex);
    }
    scene_stamp(scene_time,ex);CPU_MARK(4);
    probe_copy(ex);
    VkAccelerationStructureGeometryKHR g=instances(&R.top);
    VkAccelerationStructureBuildGeometryInfoKHR info=top_build_info(&g);
    VkAccelerationStructureBuildRangeInfoKHR range={.primitiveCount=R.total_instances};
    const VkAccelerationStructureBuildRangeInfoKHR *ranges=&range;
    synchronize_build_scratch(ex->cb);
    rec_build_acceleration(R.build,ex->cb,1,&info,&ranges); R.top.previous_count=R.total_instances;
    barrier(ex);scene_stamp(scene_time,ex);
    if (!strcmp(stage,"acceleration")) {
        // Conversion and AS construction used compute state. Restore the
        // replay memo exactly as the full trace path does before returning.
        vk_exec_draw_new_cb(); ex->dirty|=VK_EXEC_DIRTY_ALL;
        coverage(8,"diagnostic: acceleration structures only, native shadow mask");
        return;
    }
    if (sunless) {
        // No sun to trace: the scene alone, for the lighting draws that follow.
        static const float up[4]={0,1,0,0};
        memcpy(R.resolved_sun,up,sizeof up);R.scene_ready=1;
        scene_stamp(scene_time,ex);
        vk_exec_draw_new_cb();ex->dirty|=VK_EXEC_DIRTY_ALL;
        coverage(1,"RT scene without a sun pass");
        static int reported;
        if (!reported++ || !(R.frame%600)) rt_log("rt sun: frame %llu has no sun pass; scene built at the lighting draw (pages=%u persistent-instances=%u)",
            (unsigned long long)R.frame,R.active_pages,R.prop_instances);
        return;
    }
    VkWriteDescriptorSetAccelerationStructureKHR as={.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR,
        .accelerationStructureCount=1,.pAccelerationStructures=&R.top.as};
    VkDescriptorImageInfo images[]={{R.sampler,R.depth_view,VK_IMAGE_LAYOUT_GENERAL},{VK_NULL_HANDLE,mask,VK_IMAGE_LAYOUT_GENERAL}};
    writes[0]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.pNext=&as,.dstBinding=0,
        .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR};
    for (int i=1;i<3;i++) writes[i]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=(uint32_t)i,
        .descriptorCount=1,.descriptorType=i==1?VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER:VK_DESCRIPTOR_TYPE_STORAGE_IMAGE,.pImageInfo=&images[i-1]};
    rec_push(R.push,ex->cb,VK_PIPELINE_BIND_POINT_COMPUTE,R.trace_layout,0,3,writes);
    float parameters[32]={R.uniforms[0][0],R.uniforms[1][1],0,0,
        R.uniforms[28][0],R.uniforms[28][1],R.uniforms[28][2],0,
        -R.uniforms[4][2],-R.uniforms[5][2],-R.uniforms[6][2],0.04f,
        R.uniforms[37][0],R.uniforms[37][1],cfg_bool("XCX_RT_SUN_FALLBACK")?1.0f:0.0f,pt.ui?(float)pt.v.DIST:rt_quality_ray_distance()};
    // Full replacement needs unremapped geometric visibility, with no
    // native minimum. Hybrid retains its existing shadow compositing.
    if (pt.ui && pt.v.MODE) {
        parameters[12]=1;parameters[13]=0;
        // 0 replaces, 1 keeps the legacy minimum, 2..102 mixes 0..100 percent.
        parameters[14]=pt.v.SHADOW?2.0f+pt.v.SHADOW:0.0f;
    }
    vk_dlss_scene_jitter(parameters+2);
    if (cfg_bool("XCX_RT_SUN_FIXED_LIGHT")) {
        if (!R.light_fixed) {
            float length=sqrtf(parameters[8]*parameters[8]+parameters[9]*parameters[9]+parameters[10]*parameters[10]);
            for (unsigned r=0;r<3;r++) R.world_sun[r]=(R.camera[11+r][0]*parameters[8]+R.camera[11+r][1]*parameters[9]+R.camera[11+r][2]*parameters[10])/length;
            if (R.frame>=1200) {
                R.light_fixed=1;
                rt_log("rt sun: fixed diagnostic world light %.9g %.9g %.9g",R.world_sun[0],R.world_sun[1],R.world_sun[2]);
            }
        }
        for (unsigned r=0;r<3;r++) parameters[8+r]=R.camera[r][0]*R.world_sun[0]+R.camera[r][1]*R.world_sun[1]+R.camera[r][2]*R.world_sun[2];
    }
    // The shader constructs its emitter disk in the world-space TLAS. Convert
    // the native light once; the camera must not rotate the sample pattern.
    float world[3];
    float length=sqrtf(parameters[8]*parameters[8]+parameters[9]*parameters[9]+parameters[10]*parameters[10]);
    if (!(length>0) || !isfinite(length)) { vk_exec_draw_new_cb();ex->dirty|=VK_EXEC_DIRTY_ALL;return; }
    for (unsigned r=0;r<3;r++) world[r]=(R.camera[11+r][0]*parameters[8]+R.camera[11+r][1]*parameters[9]+R.camera[11+r][2]*parameters[10])/length;
    memcpy(parameters+8,world,sizeof world);
    memcpy(R.resolved_sun,world,sizeof world);R.resolved_sun[3]=R.sun_angle;
    parameters[16]=R.sun_angle;parameters[17]=(float)R.sun_samples;
    rt_world_transform((float (*)[4])(parameters+20),R.camera);
    R.scene_ready=1;
    { const char *o=getenv("XCX_RT_SCENE_PROBE");
      if (o && !strcmp(o,"1") && !(R.frame%120)) {
        char text[2048];int at=0;
        for (unsigned i=0;i<56 && at<(int)sizeof text-24;i++) at+=snprintf(text+at,sizeof text-at," %.7g",((const float*)R.camera)[i]);
        rt_log("rt scene probe: frame %llu projection %.9g %.9g depth-decode %.9g %.9g %.9g remap %.9g %.9g camera-floats:%s",
            (unsigned long long)R.frame,R.uniforms[0][0],R.uniforms[1][1],R.uniforms[28][0],R.uniforms[28][1],R.uniforms[28][2],
            R.uniforms[37][0],R.uniforms[37][1],text);
      } }
    static int previous_geometry=-1;
    if (R.probe || !(R.frame%120) || stable!=previous_geometry) rt_log("rt sun: world geometry frame %llu stable=%d camera=(%.9g %.9g %.9g) ray=(%.9g %.9g %.9g)",
        (unsigned long long)R.frame,stable,R.camera[11][3],R.camera[12][3],R.camera[13][3],parameters[8],parameters[9],parameters[10]);
    previous_geometry=stable;
    coverage(1,"RT plus configured native fallback");
    if (!(R.frame%120)) rt_log("rt sun: acceleration frame %llu pages=%u/%u builds=%u updates=%u vertices=%u unavailable-scene-draws=%u persistent-instances=%u",
        (unsigned long long)R.frame,R.active_pages,R.page_count,builds,updates,R.vertices,R.unavailable,R.prop_instances);
    RtVisibilityParameters visibility={.width=R.width,.height=R.height,.samples=R.sun_angle>0?R.sun_samples:1,
        .fallback=(uint32_t)parameters[14],.pad=R.hybrid?7:0};
    memcpy(visibility.projection,parameters,16);memcpy(visibility.depth_decode,parameters+4,16);
    memcpy(visibility.sun,parameters+8,12);visibility.sun[3]=R.sun_angle;
    { static float start=-1;if (start<0) { const char *v=getenv("XCX_RT_WRAP_SHADOW_START");start=v?(float)atof(v):0.3f;if (!(start>=0 && start<=5)) start=0.3f; }
      visibility.depth_decode[3]=R.hybrid && R.normal_view?start:0;
      // Full visibility uses the receiver's projected footprint instead of
      // skipping the first 14-34 cm of a character's shadow.
      if (pt.ui && pt.v.MODE && R.normal_view) {
          visibility.depth_decode[3]=-1;
          parameters[11]=0;
      } }
    visibility.quality[0]=parameters[15];visibility.quality[1]=parameters[11];
    visibility.quality[2]=parameters[12];visibility.quality[3]=parameters[13];
    memcpy(visibility.world,parameters+20,48);
    VkDescriptorImageInfo visibility_images[]={images[0],{R.sampler,R.normal_view?R.normal_view:R.depth_view,VK_IMAGE_LAYOUT_GENERAL},images[1]};
    if ((!R.hybrid && !R.capture_pages[1] && !R.prop_cutouts && !R.dynamic_cutouts) || !trace_materials(ex,visibility_images,&visibility)) {
        rec_push(R.push,ex->cb,VK_PIPELINE_BIND_POINT_COMPUTE,R.trace_layout,0,3,writes);
        vkCmdBindPipeline(ex->cb,VK_PIPELINE_BIND_POINT_COMPUTE,R.trace);
        vkCmdPushConstants(ex->cb,R.trace_layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof parameters,parameters);
        vkCmdDispatch(ex->cb,(R.width+7)/8,(R.height+7)/8,1);
    }
    barrier(ex);
    scene_stamp(scene_time,ex);
    // Compute disturbed the replay's memo of pipelines and descriptors.
    vk_exec_draw_new_cb(); ex->dirty|=VK_EXEC_DIRTY_ALL;
    if (!(R.frame%120)) rt_log("rt sun: frame %llu traced %u triangles from %u draws, %u alpha draws omitted; depth decode %.5g %.5g %.5g, sun %.5g %.5g %.5g, remap %.3g %.3g",
        (unsigned long long)R.frame,R.vertices/3,R.draws,R.excluded,parameters[4],parameters[5],parameters[6],parameters[8],parameters[9],parameters[10],parameters[12],parameters[13]);
}
static void trace_ao(VkExec *ex) {
    R.ao_done=1;
    // Path tracing: the traced diffuse light already carries the occlusion of the surroundings, so no occlusion
    // rays are traced (9.7 ms at 1920x1080) and the target keeps the game's own screen-space value. Writing the
    // target as fully visible instead made hair glow red. XCX_RT_PATH_AO=1 keeps the traced occlusion.
    static int path_ao=-1;if (path_ao<0) { const char *v=getenv("XCX_RT_PATH_AO");path_ao=v && !strcmp(v,"1"); }
    if (R.path && !path_ao) return;
    if (!R.normal_view || !R.depth_view || !ex->color[0].img || !(ex->color[0].img->usage&VK_IMAGE_USAGE_STORAGE_BIT)) return;
    VkImageView mask=vk_exec_target_view(ex->color[0].img,ex->color[0].format,VK_IMAGE_VIEW_TYPE_2D,VK_IMAGE_ASPECT_COLOR_BIT,0,0,1,0);
    if (!mask) return;
    barrier(ex);
    VkWriteDescriptorSetAccelerationStructureKHR as={.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET_ACCELERATION_STRUCTURE_KHR,
        .accelerationStructureCount=1,.pAccelerationStructures=&R.top.as};
    VkDescriptorImageInfo images[]={{R.sampler,R.depth_view,VK_IMAGE_LAYOUT_GENERAL},
        {R.sampler,R.normal_view,VK_IMAGE_LAYOUT_GENERAL},{VK_NULL_HANDLE,mask,VK_IMAGE_LAYOUT_GENERAL}};
    VkWriteDescriptorSet writes[4]={{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.pNext=&as,.dstBinding=0,
        .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_ACCELERATION_STRUCTURE_KHR}};
    for (int i=1;i<4;i++) writes[i]=(VkWriteDescriptorSet){.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=(uint32_t)i,
        .descriptorCount=1,.descriptorType=i==3?VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER,.pImageInfo=&images[i-1]};
    float p[28]={R.uniforms[0][0],R.uniforms[1][1],0,0,
        R.uniforms[28][0],R.uniforms[28][1],R.uniforms[28][2],0,
        R.ao_radius,0.04f,R.ao_strength,(float)R.ao_samples,
        cfg_bool("XCX_RT_AO_FALLBACK")?1.0f:0.0f,0,0,0};
    rt_world_transform((float (*)[4])(p+16),R.camera);
    vk_dlss_scene_jitter(p+2);
    RtVisibilityParameters visibility={.width=ex->pass_w,.height=ex->pass_h,.samples=R.ao_samples,.effect=1,.fallback=p[12]>0.5f};
    memcpy(visibility.projection,p,16);memcpy(visibility.depth_decode,p+4,16);
    memcpy(visibility.quality,p+8,16);memcpy(visibility.world,p+16,48);
    if ((!R.hybrid && !R.capture_pages[1] && !R.prop_cutouts && !R.dynamic_cutouts) || !trace_materials(ex,images,&visibility)) {
        rec_push(R.push,ex->cb,VK_PIPELINE_BIND_POINT_COMPUTE,R.ao_layout,0,4,writes);
        vkCmdBindPipeline(ex->cb,VK_PIPELINE_BIND_POINT_COMPUTE,R.ao);
        vkCmdPushConstants(ex->cb,R.ao_layout,VK_SHADER_STAGE_COMPUTE_BIT,0,sizeof p,p);
        vkCmdDispatch(ex->cb,(ex->pass_w+7)/8,(ex->pass_h+7)/8,1);
    }
    barrier(ex);
    vk_exec_draw_new_cb();ex->dirty|=VK_EXEC_DIRTY_ALL;
    if (!(R.frame%120)) rt_log("rt AO: frame %llu traced %ux%u at %u samples radius %.6g; native lighting target",
        (unsigned long long)R.frame,ex->pass_w,ex->pass_h,R.ao_samples,R.ao_radius);
}
typedef struct { VkRtMaterialSnapshot *vertex,*fragment,*traversal,*colour;uint32_t count; } PersistentMaterials;
static void table_free(void *table);
static void free_persistent_materials(void *data) {
    PersistentMaterials *p=data;
    for (uint32_t i=0;i<p->count;i++) {
        vk_rt_material_snapshot_free(p->vertex+i);vk_rt_material_snapshot_free(p->fragment+i);vk_rt_material_snapshot_free(p->traversal+i);vk_rt_material_snapshot_free(p->colour+i);
    }
    table_free(p->vertex);table_free(p->fragment);table_free(p->traversal);table_free(p->colour);free(p);
}
// The ray scene tables of one frame. Sun visibility, ambient occlusion and
// every native lighting draw of a submission trace the same scene, so
// trace_materials builds the tables for the first of them and the others read
// that copy. They are freed at the submission's fence. stencils keeps each
// geometry record's native lighting stencil, because a lighting draw writes
// its own resolved lighting classes into the record's reserved word.
typedef struct {
    RtRayInstance *instances;RtRayDraw *draws;RtMaterialGeometry *geometry;
    const VkRtMaterialSnapshot **materials,**snapshots,**vertex_materials,**traversal_materials,**fused_materials;
    uint32_t *batches,*stencils;PersistentMaterials *persistent;
    uint32_t batch_count,vertex_count,cursor,geometry_count;uint64_t token;
} SceneTables;
static SceneTables *shared_tables;static uint64_t shared_tables_frame,shared_tables_fence;
// The instance and draw tables are written densely every frame (tens of MiB with a hundred thousand props). Fresh
// zero pages from the system cost a page fault each on first touch, so these two blocks are kept and reused; the
// sparse tables stay with calloc, whose untouched pages cost nothing. A block carries its capacity in a header.
enum { TABLE_POOL=64,TABLE_HEADER=16 }; // header: capacity in bytes, references
static struct { void *block;size_t bytes; } table_pool[TABLE_POOL];
static atomic_flag table_pool_lock=ATOMIC_FLAG_INIT;
static void *table_alloc(size_t count,size_t size) {
    size_t bytes=count*size;if (!bytes) bytes=1;
    void *block=NULL;
    while (atomic_flag_test_and_set(&table_pool_lock)) {}
    for (unsigned i=0;i<TABLE_POOL;i++) if (table_pool[i].block && table_pool[i].bytes>=bytes && table_pool[i].bytes/2<=bytes) {
        block=table_pool[i].block;table_pool[i].block=NULL;break;
    }
    atomic_flag_clear(&table_pool_lock);
    // Not cleared: both tables are assigned whole entries in order, and only that written prefix is used.
    if (block) { ((size_t*)block)[1]=1;return (char*)block+TABLE_HEADER; }
    block=calloc(1,bytes+TABLE_HEADER);if (!block) return NULL;
    ((size_t*)block)[0]=bytes;((size_t*)block)[1]=1;return (char*)block+TABLE_HEADER;
}
static void table_free(void *table) {
    if (!table) return;
    void *block=(char*)table-TABLE_HEADER;size_t bytes=*(size_t*)block;
    while (atomic_flag_test_and_set(&table_pool_lock)) {}
    if (--((size_t*)block)[1]) { atomic_flag_clear(&table_pool_lock);return; }
    unsigned slot=TABLE_POOL;
    for (unsigned i=0;i<TABLE_POOL;i++) if (!table_pool[i].block) { slot=i;break; }
    // A full pool keeps the larger blocks: the scene's tables only grow as an area loads.
    if (slot==TABLE_POOL) for (unsigned i=0;i<TABLE_POOL;i++) if (table_pool[i].bytes<bytes) {
        void *old=table_pool[i].block;table_pool[i].block=block;table_pool[i].bytes=bytes;block=old;bytes=0;break;
    }
    if (slot<TABLE_POOL) { table_pool[slot].block=block;table_pool[slot].bytes=bytes;block=NULL; }
    atomic_flag_clear(&table_pool_lock);
    free(block);
}
static void table_retain(void *table) {
    while (atomic_flag_test_and_set(&table_pool_lock)) {}
    ((size_t*)((char*)table-TABLE_HEADER))[1]++;
    atomic_flag_clear(&table_pool_lock);
}
// The props' rows live in blocks the resident scene keeps; a frame's tables hold a reference like any other block.
static int resident_rows(uint32_t instance_need,uint32_t draw_need) {
    if (!RC.instances || RC.instance_capacity<instance_need) {
        table_free(RC.instances);uint32_t capacity=instance_need+instance_need/8+4096;
        RC.instances=table_alloc(capacity,sizeof *RC.instances);RC.instance_capacity=RC.instances?capacity:0;RC.rows_serial=0;
    }
    if (!RC.draws || RC.draw_capacity<draw_need) {
        table_free(RC.draws);uint32_t capacity=draw_need+draw_need/8+4096;
        RC.draws=table_alloc(capacity,sizeof *RC.draws);RC.draw_capacity=RC.draws?capacity:0;RC.rows_serial=0;
    }
    return RC.instances && RC.draws;
}
static void free_scene_tables(void *data) {
    SceneTables *t=data;
    table_free(t->instances);table_free(t->draws);table_free(t->geometry);table_free(t->materials);table_free(t->snapshots);
    table_free(t->vertex_materials);table_free(t->traversal_materials);table_free(t->fused_materials);table_free(t->batches);table_free(t->stencils);
    free_persistent_materials(t->persistent);free(t);
}
static int report_rt_memory(const char *stage) {
    static unsigned frames;static uint64_t last_frame;
    if (last_frame!=R.frame) { last_frame=R.frame;frames++; }
    if (frames>8 && R.frame%120) return 0;
    uint64_t clip=0,positions=0,varyings=0,used_varyings=0,structures=R.top.store.bytes;
    uint64_t old_scratch=R.top.scratch.bytes,resources[5];
    for (Page *p=R.pages;p;p=p->next) {
        clip+=p->clip.bytes;positions+=p->geometry.bytes;structures+=p->store.bytes;old_scratch+=p->scratch.bytes;
    }
    for (DynamicMesh *m=R.dynamic_meshes;m;m=m->next) if (m->page) {
        Page *p=m->page;clip+=p->clip.bytes;positions+=p->geometry.bytes;structures+=p->store.bytes;old_scratch+=p->scratch.bytes;
    }
    for (VaryingPage *p=R.varying_pages;p;p=p->next) { varyings+=p->capacity;used_varyings+=p->used; }
    rt_log("rt memory %s: frame %llu depth-equal objects captured=%u already covered=%u",
        stage,(unsigned long long)R.frame,R.equal_captured,R.equal_covered);
    rt_log("rt memory %s: exact-input capture draws=%u expanded varyings avoided=%.1f MiB warm-pairs=%u",stage,R.retained_capture_draws,(double)R.retained_varying_bytes/1048576.0,R.warm_capture_count);
    rt_log("rt memory %s: full capture kept, vertices by reason: no-recipe=%llu no-material=%llu topology=%llu cutout=%llu no-pair=%llu link=%llu pipeline=%llu bank=%llu source=%llu larger=%llu",stage,
        (unsigned long long)R.capture_refused[0],(unsigned long long)R.capture_refused[1],(unsigned long long)R.capture_refused[2],(unsigned long long)R.capture_refused[3],
        (unsigned long long)R.capture_refused[4],(unsigned long long)R.capture_refused[5],(unsigned long long)R.capture_refused[6],(unsigned long long)R.capture_refused[7],
        (unsigned long long)R.capture_refused[8],(unsigned long long)R.capture_refused[9]);
    rt_log("rt memory %s: no ray material, vertices by cause: unknown=%llu no-layout=%llu wide-layout=%llu no-program=%llu link=%llu snapshot=%llu",stage,
        (unsigned long long)R.no_material[0],(unsigned long long)R.no_material[1],(unsigned long long)R.no_material[2],
        (unsigned long long)R.no_material[3],(unsigned long long)R.no_material[4],(unsigned long long)R.no_material[5]);
    rt_log("rt memory %s: draws without a mesh source, indices by reason: no-cache=%llu not-eligible=%llu no-native-draw=%llu no-source=%llu topology=%llu vertex-sources=%llu",stage,
        (unsigned long long)R.mesh_refused[0],(unsigned long long)R.mesh_refused[1],(unsigned long long)R.mesh_refused[2],
        (unsigned long long)R.mesh_refused[3],(unsigned long long)R.mesh_refused[4],(unsigned long long)R.mesh_refused[5]);
    rt_log("rt memory %s: not-eligible indices by G-buffer outputs: none=%llu 0x55=%llu 0x15=%llu other=%llu",stage,
        (unsigned long long)R.refused_by_outputs[0],(unsigned long long)R.refused_by_outputs[1],(unsigned long long)R.refused_by_outputs[2],(unsigned long long)R.refused_by_outputs[3]);
    rt_log("rt memory %s: consumed varying inputs=%.1f MiB, all declared outputs would be=%.1f MiB",stage,
        (double)used_varyings/1048576.0,(double)R.full_varying_bytes/1048576.0);
    // The prop worker publishes readiness with release/acquire ordering. Do
    // not inspect its partially constructed arrays while it is still running.
    uint64_t prop_geometry=0,prop_scratch=0;
    if (R.props_ready) {
        for (uint32_t i=0;i<R.prop_mesh_count;i++) structures+=R.props[i].store.bytes;
        prop_geometry=R.prop_vertices.bytes+R.prop_indices.bytes;prop_scratch=R.prop_scratch.bytes;
    }
    vk_rt_resources_memory(resources);
    rt_log("rt memory %s: native dynamic varying cache=%.1f MiB (includes fence-retired buffers)",stage,(double)__atomic_load_n(&R.dynamic_cache_bytes,__ATOMIC_RELAXED)/1048576.0);
    uint64_t hybrid_descriptors[3],material_descriptors[3];
    vk_rt_hybrid_descriptor_stats(vk_rt_native_vertex_pipeline(R.hybrid),hybrid_descriptors);
    vk_rt_material_descriptor_stats(material_descriptors);
    rt_log("rt memory %s: descriptor pools hybrid=%llu material=%llu; requests/reuses hybrid=%llu/%llu material=%llu/%llu (driver allocations, outside VMA counters)",stage,
        (unsigned long long)hybrid_descriptors[0],(unsigned long long)material_descriptors[0],
        (unsigned long long)hybrid_descriptors[1],(unsigned long long)hybrid_descriptors[2],
        (unsigned long long)material_descriptors[1],(unsigned long long)material_descriptors[2]);
    double mb=1.0/1048576.0;
    rt_log("rt memory %s frame=%llu: clip=%.1f positions=%.1f varyings=%.1f (used=%.1f) AS=%.1f shared-scratch=%.1f (per-object would be=%.1f) prop-geometry=%.1f prop-scratch=%.1f MiB",
        stage,(unsigned long long)R.frame,clip*mb,positions*mb,varyings*mb,used_varyings*mb,structures*mb,
        R.build_scratch.bytes*mb,old_scratch*mb,prop_geometry*mb,prop_scratch*mb);
    rt_log("rt memory %s: snapshot-buffers=%.1f (device-local=%.1f, idle-cache=%.1f) snapshot-images=%.1f (device-local=%.1f) MiB; categories are allocations, not residency",
        stage,resources[0]*mb,resources[1]*mb,resources[4]*mb,resources[2]*mb,resources[3]*mb);
    VmaBudget budgets[VK_MAX_MEMORY_HEAPS];vmaGetHeapBudgets(R.c->vma,budgets);
    for (uint32_t i=0;i<R.c->mem_props.memoryHeapCount;i++) if (R.c->mem_props.memoryHeaps[i].flags&VK_MEMORY_HEAP_DEVICE_LOCAL_BIT)
        rt_log("rt memory %s: device heap %u: VMA-live=%.1f VMA-blocks=%.1f total-usage=%.1f budget=%.1f MiB (total includes driver/non-VMA memory)",
            stage,i,budgets[i].statistics.allocationBytes*mb,budgets[i].statistics.blockBytes*mb,budgets[i].usage*mb,budgets[i].budget*mb);
    return 1;
}
extern uint64_t vk_rt_native_cpu[8];
static uint64_t cpu_scope[6]; // split, new command buffer, light gather, native lighting pass, splits
static VkCommandBuffer submit_hybrid_tile(void *context) {
    VkExec *ex=context;uint64_t scope=rt_clock();
    ex->cb=vk_sync_split();cpu_scope[0]+=rt_clock()-scope;cpu_scope[4]++;
    const char *progress=getenv("XCX_RT_GPU_PROGRESS");
    if (progress && !strcmp(progress,"1")) {
        static uint64_t last_report;
        uint64_t now=kern_now_ns();
        if (now-last_report>=UINT64_C(1000000000)) {
            last_report=now;vk_crumbs_report();
        }
    }
    scope=rt_clock();vk_exec_draw_new_cb();ex->dirty|=VK_EXEC_DIRTY_ALL;cpu_scope[1]+=rt_clock()-scope;
    return ex->cb;
}
static uint32_t merge_leader_classes(RtNativeLightingMerge *merge);
static void *pass_mark_begin(VkExec *ex,const char *label);
static void pass_mark_end(VkExec *ex,void *mark);
// All refreshed resident buffers are private snapshots. No draw or vertex fetch
// consumes them until the table is complete (the loop excludes restart meshes).
// Reuse the ordered copy queue so independent snapshots share transfer barriers.
static void finish_resident_copies(VkExec *ex) {
    vk_exec_material_copy_group(0);
    vk_rt_resources_defer(0);
    if (vk_rt_resources_deferred()) {
        rec_drain();
        vk_rt_resources_flush(ex->cb);
        ex->recorded++;
    }
}
static int compare_resident_index(const void *a,const void *b) {
    uint32_t x=*(const uint32_t*)a,y=*(const uint32_t*)b;
    return (x>y)-(x<y);
}
static int trace_materials(VkExec *ex,const VkDescriptorImageInfo visibility_images[3],const RtVisibilityParameters *visibility) {
    if (!R.hybrid || !R.material_draw_count || !R.total_instances || !R.scene_ready) return 0;
    int ok=0,batch_copies=0;
    RtHybridLight *lights=NULL;
    uint64_t total=(uint64_t)R.material_draw_count+R.prop_instances+R.dynamic_count;if (total>UINT32_MAX) return 0;
    CPU_MARK(5);cpu_loop_on=getenv("XCX_RT_CPU_TIMINGS")!=NULL;cpu_tab_last=rt_clock();
    void *tables_mark=pass_mark_begin(ex,visibility?"scene tables before sun visibility":"scene tables before lighting");
    uint32_t captured=R.material_draw_count,count=(uint32_t)total;
    const char *share_option=getenv("XCX_RT_SHARE_SCENE_TABLES");
    int share=ex->fence && !(share_option && !strcmp(share_option,"0"));
    SceneTables *shared=share && shared_tables && shared_tables_frame==R.frame && shared_tables_fence==ex->fence?shared_tables:NULL;
    uint32_t batch_count=0,vertex_count=0,instance=0,cursor=0,geometry_count=captured,vertex_rows[5]={0};
    uint32_t resident=shared?0:resident_active();
    if (resident && (resident>count || resident>R.total_instances || !resident_rows(R.total_instances,count))) resident=0;
    if (resident) { table_retain(RC.instances);table_retain(RC.draws); }
    RtRayInstance *instances=shared?shared->instances:resident?RC.instances:table_alloc(R.total_instances,sizeof *instances);
    RtRayDraw *draws=shared?shared->draws:resident?RC.draws:table_alloc(count,sizeof *draws);
    // Only placements belonging to recipe groups can append geometry.
    // The draw table still spans every caster, including plain placements.
    uint32_t geometry_capacity=count;
    if (resident && RC.member_count<R.prop_instances)
        geometry_capacity=count-R.prop_instances+RC.member_count;
    RtMaterialGeometry *geometry=shared?shared->geometry:table_alloc(geometry_capacity,sizeof *geometry);
    // Each captured draw and active dynamic mesh can introduce one batch.
    // Resident placements share one recipe per group. Do not reserve four
    // snapshot arrays sized for every individual tree in the world.
    uint32_t batch_capacity=count;
    if (resident && RC.group_count<R.prop_instances)
        batch_capacity=count-R.prop_instances+RC.group_count;
    // Blocks of table_alloc keep the bytes of an earlier frame: NEW_BATCH clears a batch's entries as it is taken.
    const VkRtMaterialSnapshot **materials=shared?shared->materials:table_alloc(batch_capacity,sizeof *materials);
    const VkRtMaterialSnapshot **snapshots=shared?shared->snapshots:table_alloc(batch_capacity,sizeof *snapshots);
    uint32_t *batches=shared?shared->batches:table_alloc(batch_capacity,sizeof *batches);
    VkRtMaterialSnapshot *persistent_vertex=shared?NULL:table_alloc(batch_capacity,sizeof *persistent_vertex),*persistent_fragment=shared?NULL:table_alloc(batch_capacity,sizeof *persistent_fragment);
    VkRtMaterialSnapshot *persistent_traversal=shared?NULL:table_alloc(batch_capacity,sizeof *persistent_traversal),*persistent_colour=shared?NULL:table_alloc(batch_capacity,sizeof *persistent_colour);
    PersistentMaterials *retirement=shared?NULL:malloc(sizeof *retirement);
    const VkRtMaterialSnapshot **vertex_materials=shared?shared->vertex_materials:table_alloc(batch_capacity,sizeof *vertex_materials);
    const VkRtMaterialSnapshot **traversal_materials=shared?shared->traversal_materials:table_alloc(batch_capacity,sizeof *traversal_materials);
    const VkRtMaterialSnapshot **fused_materials=shared?shared->fused_materials:table_alloc(batch_capacity,sizeof *fused_materials);
    nvn_hmap recipes;nvn_hm_init(&recipes,sizeof(const VkRtMeshRecord*));
    nvn_hmap static_groups;nvn_hm_init(&static_groups,sizeof(DynamicKey));
    typedef struct { uint32_t expected,ready; } StaticGroup;
    // Entries are needed only while resolving this frame's replacement map.
    // Each group introduces at most one key. Duplicate keys share the entry.
    StaticGroup *group_storage=resident && RC.group_count?calloc(RC.group_count,sizeof *group_storage):NULL;
    uint32_t *captured_draws=shared?NULL:malloc((size_t)captured*sizeof *captured_draws);
    if (resident && RC.group_count && (!group_storage || !vk_rt_map_reserve(&recipes,RC.group_count) ||
        !vk_rt_map_reserve(&static_groups,RC.group_count))) goto done;
    if (shared) {
        batch_count=shared->batch_count;vertex_count=shared->vertex_count;cursor=shared->cursor;geometry_count=shared->geometry_count;
        goto prepared;
    }
    TAB_MARK(0);
    if (captured_draws) for (uint32_t i=0;i<captured;i++) captured_draws[i]=UINT32_MAX;
    if (!instances || !draws || !geometry || !materials || !snapshots || !batches || !persistent_vertex || !persistent_fragment || !vertex_materials || !traversal_materials || !persistent_traversal || !persistent_colour || !fused_materials || !retirement || !captured_draws) goto done;
    #define NEW_BATCH(b) do { materials[b]=vertex_materials[b]=traversal_materials[b]=fused_materials[b]=NULL; \
        memset(persistent_vertex+(b),0,sizeof *persistent_vertex);memset(persistent_fragment+(b),0,sizeof *persistent_fragment); \
        memset(persistent_traversal+(b),0,sizeof *persistent_traversal);memset(persistent_colour+(b),0,sizeof *persistent_colour); } while (0)
    for (uint32_t i=0;i<captured;i++) { snapshots[i]=NULL;NEW_BATCH(i); } // vk_rt_material_group takes at most one each
    for (uint32_t i=0;i<captured;i++) {
        CapturedMaterialDraw *draw=R.material_draws+i;
        const RtMaterialInterface *face=draw->material_pipeline?vk_rt_material_interface(draw->material_pipeline):NULL;
        geometry[i]=draw->material_geometry;
        if (face && ((face->output_mask&0x1e)==0x1e || vk_rt_material_traversal(draw->material_pipeline)) &&
            draw->material_snapshot.pipeline && !draw->material_geometry.vertex_source) snapshots[i]=&draw->material_snapshot;
    }
    TAB_MARK(1);
    if (!vk_rt_material_group(snapshots,captured,materials,batches,&batch_count)) goto done;
    TAB_MARK(2);
    for(uint32_t i=0;i<captured;i++)if(R.material_draws[i].material_geometry.vertex_source) {
        CapturedMaterialDraw *d=R.material_draws+i;if (batch_count>=batch_capacity) goto done;
        uint32_t batch=batch_count++;NEW_BATCH(batch);
        snapshots[i]=materials[batch]=&d->material_snapshot;batches[i]=batch;
        vertex_materials[batch]=&d->vertex_snapshot;fused_materials[batch]=&d->colour_snapshot;vertex_count++;vertex_rows[0]++;
    }
    if(!batch_count)goto done;
    // Resident props hold the first instance and draw numbers (update_world_instances); a scene with props but
    // no usable resident rows cannot be described.
    if (!resident && resident_active()) goto done;
    instance=cursor=resident;
    for (Page *page=R.pages;page && page->vertices;page=page->next,instance++) {
        if (instance>=R.total_instances) goto done;
        instances[instance]=(RtRayInstance){.positions=page->geometry.address,.vertices=page->vertices,.stride=16,.first_draw=cursor};
        for (uint32_t i=0;i<captured;i++) {
            CapturedMaterialDraw *draw=R.material_draws+i;
            if (draw->geometry<page->geometry.address || draw->geometry>=page->geometry.address+(uint64_t)page->vertices*16) continue;
            const RtMaterialInterface *face=draw->material_pipeline?vk_rt_material_interface(draw->material_pipeline):NULL;
            captured_draws[i]=cursor;
            draws[cursor++]=(RtRayDraw){draw->first_vertex,draw->vertices,snapshots[i]?i:UINT32_MAX,batches[i],
                (draw->fragment_shader && kills(draw->fragment_shader)?RT_RAY_DRAW_CUTOUT:0)|
                (captured_moving(&draw->native)?RT_RAY_DRAW_DYNAMIC:0)|
                (!face || (face->output_mask&0x1e)!=0x1e?RT_RAY_DRAW_MATERIAL_INCOMPLETE:0)};
            if (draw->native.valid) {
                DynamicKey key={draw->native.owner,draw->native.generation,draw->native.model,draw->native.mesh,UINT32_MAX,0};
                if (nvn_hm_get(&R.replaced,&key)) draws[cursor-1].flags|=RT_RAY_DRAW_REPLACED;
            }
            instances[instance].draws++;
        }
    }
    // Match the TLAS writer's exact chunk/placement/mesh order. Each resident
    // native recipe refreshes uniforms once; placements share those snapshots
    // and differ only in their regenerated native vertex-fetch instance record.
    const RtSceneSnapshot *scene=rt_scene_replaying();
    for (DynamicMesh *m=R.dynamic_meshes;m;m=m->next) if (m->active) {
        if (instance>=R.total_instances || cursor>=count || batch_count>=batch_capacity || geometry_count>=geometry_capacity) goto done;
        uint32_t batch=batch_count++;NEW_BATCH(batch);materials[batch]=&m->fragment;vertex_materials[batch]=m->material.vertex_source?&m->vertex:NULL;
        if (m->traversal.pipeline) traversal_materials[batch]=&m->traversal;
        if (m->colour.pipeline) fused_materials[batch]=&m->colour;
        instances[instance++]=(RtRayInstance){.positions=m->page->geometry.address,.vertices=m->page->vertices,
            .stride=16,.first_draw=cursor,.draws=1};
        geometry[geometry_count]=m->material;
        draws[cursor++]=(RtRayDraw){0,m->page->vertices,geometry_count++,batch,(m->kind==RT_NATIVE_DRAW_OBJECT?RT_RAY_DRAW_DYNAMIC:0)|(m->page->cutout?RT_RAY_DRAW_CUTOUT:0)};
        vertex_count+=vertex_materials[batch]!=NULL;
        if (vertex_materials[batch]) vertex_rows[m->page->cutout?2:1]++;
    }
    (void)scene;
    if (resident) {
        const RtPropHeader *header=(const void*)R.prop_cache->data;
        const RtPropMesh *meshes=(const void*)(R.prop_cache->data+header->meshes);
        TAB_MARK(3);
        // A plain row: the prop is a caster without a native material until its group proves otherwise below.
        #define RESIDENT_PLAIN(i) do { instances[i]=(RtRayInstance){.first_draw=(i),.draws=1}; \
            draws[i]=(RtRayDraw){0,RC.index_count[i],UINT32_MAX,UINT32_MAX,RC.cut[i]?RT_RAY_DRAW_CUTOUT:0}; } while (0)
        RC.changed_count=0;RC.rows_generation++;
        if (RC.rows_serial!=RC.serial) { for (uint32_t i=0;i<resident;i++) RESIDENT_PLAIN(i);RC.rows_serial=RC.serial;RC.rows_full=RC.rows_generation; }
        else for (uint32_t d=0;d<RC.dirty_count;d++) { uint32_t i=RC.dirty[d];RESIDENT_PLAIN(i);RC.changed[RC.changed_count++]=i; }
        #undef RESIDENT_PLAIN
        const char *copies=getenv("XCX_RT_RESIDENT_COPIES");
        batch_copies=!ex->in_pass && (!copies || strcmp(copies,"0"));
        if (batch_copies) {
            vk_rt_resources_defer(1);
            static int grouped=-1;if (grouped<0) { const char *v=getenv("XCX_RT_GROUP_COPIES");grouped=!(v && !strcmp(v,"0")); }
            vk_exec_material_copy_group(grouped);
        }
        RC.dirty_count=0;
        for (uint32_t gi=0;gi<RC.group_count;gi++) {
            ResidentGroup *rg=RC.groups+gi;const RtSceneChunk *chunk=rg->chunk;rg->rows=0;
            const RtPropMesh *mesh=meshes+rg->mesh;uint32_t native_mesh=rg->ordinal;
            const VkRtMeshRecord *recipe;uint32_t batch;
            const RtMaterialInterface *face;const RtVertexInterface *vertex;int cutout;
            DynamicKey group_key={chunk->owner,chunk->generation,rg->model,native_mesh-1,UINT32_MAX,0};
            StaticGroup *group=nvn_hm_get(&static_groups,&group_key);
            if (!group) {
                group=group_storage+gi;
                nvn_hm_put(&static_groups,&group_key,group);
            }
            group->expected+=rg->count;
            recipe=vk_rt_mesh_cache_for_chunk(R.mesh_cache,chunk,rg->model,native_mesh-1,0);
            if (!recipe) recipe=vk_rt_mesh_cache_for_chunk(R.mesh_cache,chunk,rg->model,native_mesh-1,1);
            if (!recipe || recipe->primitive!=NVN_DRAW_PRIMITIVE_TRIANGLES || recipe->restart ||
                recipe->source.vertices!=mesh->index_count) continue;
            uintptr_t found=(uintptr_t)nvn_hm_get(&recipes,&recipe);
            if (!found) {
                if (batch_count>=batch_capacity) goto done;batch=batch_count++;NEW_BATCH(batch);
                nvn_hm_put(&recipes,&recipe,(void*)(uintptr_t)(batch+1));
                if (vk_rt_mesh_refresh(recipe,ex,R.material_resources,persistent_vertex+batch,persistent_fragment+batch)) {
                    materials[batch]=persistent_fragment+batch;vertex_materials[batch]=persistent_vertex+batch;
                    const char *fused_colour=getenv("XCX_RT_FUSED_NATIVE_COLOUR");
                    if (kills(recipe->fragment_shader)) {
                        VkRtMaterial *pair=vk_rt_material_pair_cache_request(recipe->fragment_shader,recipe->vertex_shader,NULL,NULL);
                        if (vk_rt_material_pair_snapshot(pair,persistent_fragment+batch,persistent_vertex+batch,persistent_traversal+batch))
                            traversal_materials[batch]=persistent_traversal+batch;
                        // A cut-out row is shaded through the pair's colour view; as below, without a ready
                        // bank that holds it (or without a view at all) the mesh stays on its captured draws.
                        VkRtMaterial *view=pair?vk_rt_material_colour_pair_view(pair):NULL;
                        VkRtMaterial *bank=view?vk_rt_material_bank_available(&view,1):NULL;
                        if(!rows_forced() && (!resident_cutouts() || (!pending_native_meshes() && (!bank || vk_rt_material_bank_index(bank,view)==UINT32_MAX))))
                            { materials[batch]=NULL;vertex_materials[batch]=NULL;traversal_materials[batch]=NULL; }
                    } else if(fused_colour && !strcmp(fused_colour,"1")) {
                        VkRtMaterial *source=vk_rt_material_pair_source_cache_request(recipe->fragment_shader,recipe->vertex_shader,NULL,NULL);
                        if(vk_rt_material_pair_snapshot(source,persistent_fragment+batch,persistent_vertex+batch,persistent_colour+batch))
                            fused_materials[batch]=persistent_colour+batch;
                        // Until a ready bank holds the pair its mesh stays on the captured draws: one row
                        // outside the bank would put per-hit vertex buffers under every pixel of the frame.
                        VkRtMaterial *bank=source?vk_rt_material_bank_available(&source,1):NULL;
                        if(!rows_forced() && !pending_native_meshes() && (!bank || vk_rt_material_bank_index(bank,source)==UINT32_MAX))
                            { materials[batch]=NULL;vertex_materials[batch]=NULL;fused_materials[batch]=NULL; }
                    }
                }
            } else batch=(uint32_t)(found-1);
            { static int rows=-1;if (rows<0) { const char *e=getenv("XCX_RT_RESIDENT_ROWS");rows=!(e && !strcmp(e,"0")); } if (!rows) continue; } // diagnostic
            if (!materials[batch] || !vertex_materials[batch]) continue;
            face=vk_rt_material_interface(materials[batch]->pipeline);
            vertex=vk_rt_vertex_interface(vertex_materials[batch]->pipeline);
            cutout=kills(recipe->fragment_shader);
            if ((mesh->native_mesh&RT_PROP_MESH_CUTOUT) && !cutout) continue;
            if (!face || (face->output_mask&0x1e)!=0x1e || (cutout && !traversal_materials[batch])) continue;
            for (uint32_t member=0;member<rg->count;member++) {
                    const RtScenePlacement *placement=chunk->placements+RC.members[rg->first+member].placement;
                    uint32_t resident_draw=RC.members[rg->first+member].instance;
                    if (geometry_count>=geometry_capacity) goto done;
                    RtMaterialGeometry g={.vertices=mesh->vertex_count,.indices=R.prop_indices.address+mesh->index*4,
                        .index_count=mesh->index_count,.reserved=recipe->lighting_stencil};
                    g.blend_factors=recipe->blend.factors;g.blend_control=recipe->blend.control;
                    memcpy(g.blend_constant,recipe->blend.constant,sizeof recipe->blend.constant);
                    if (!rt_material_vertex_link(&g,vertex,face)) continue;
                    g.vertex_source=vk_rt_mesh_fetch_prepare(vk_rt_native_vertex_pipeline(R.hybrid),ex,recipe,placement->world,R.camera,1,R.material_resources,NULL);
                    if (!g.vertex_source) continue;
                    // Use the original viewport from this frame, not the old
                    // off-screen draw's camera-dependent viewport constants.
                    memcpy(g.viewport_scale,R.material_draws[0].material_geometry.viewport_scale,sizeof g.viewport_scale);
                    memcpy(g.viewport_bias,R.material_draws[0].material_geometry.viewport_bias,sizeof g.viewport_bias);
                    g.flags|=rt_material_facing_flags(recipe->polygon_cull,recipe->polygon_ccw,R.camera,g.viewport_scale);
                    float view[13];if (!rt_world_instance(view,placement->world,R.camera,1)) continue;
                    RtRayInstance *out=instances+resident_draw;
                    *out=(RtRayInstance){.positions=R.prop_vertices.address+mesh->vertex*16,.vertices=mesh->vertex_count,
                        .stride=16,.first_draw=resident_draw,.draws=1,.indices=g.indices,.index_count=mesh->index_count,.flags=RT_RAY_INSTANCE_MODEL};
                    memcpy(out->model,view,sizeof out->model);
                    geometry[geometry_count]=g;draws[resident_draw]=(RtRayDraw){0,mesh->index_count,geometry_count++,batch,cutout?RT_RAY_DRAW_CUTOUT:0};
                    vertex_count++;vertex_rows[cutout?4:3]++;
                    rg->rows=1;group->ready++;RC.dirty[RC.dirty_count++]=resident_draw;RC.changed[RC.changed_count++]=resident_draw;
            }
        }
        if (batch_copies) { finish_resident_copies(ex);batch_copies=0; }
    }
    #undef NEW_BATCH
    if (instance!=R.total_instances) goto done;
    // Captured and persistent copies are the same native surface, not two
    // emitters. Replace only a fully materialized set of resident placements.
    for (uint32_t i=0;i<captured;i++) if (captured_draws[i]!=UINT32_MAX) {
        const RtNativeDraw *native=&R.material_draws[i].native;if (!native->valid) continue;
        DynamicKey key={native->owner,native->generation,native->model,native->mesh,UINT32_MAX,0};
        const StaticGroup *group=nvn_hm_get(&static_groups,&key);
        if (group && group->expected && group->expected==group->ready) draws[captured_draws[i]].flags|=RT_RAY_DRAW_REPLACED;
    }
    if (replaced_on) {
        if (replaced_skipped) { replaced_skipped_frame=replaced_skipped;replaced_skipped=0; }
        nvn_hm_clear(&replaced_last,NULL);
        for (uint32_t i=0;i<static_groups.cap;i++) if (static_groups.vals[i]) {
            const StaticGroup *group=static_groups.vals[i];
            if (group->expected && group->expected==group->ready) nvn_hm_put(&replaced_last,static_groups.keys+(size_t)i*static_groups.klen,(void*)1);
        }
        if (!(R.frame%600)) rt_log("rt capture: %u draws of props the resident scene holds were not captured in the last frame (%u complete groups)",replaced_skipped_frame,replaced_last.n);
    }
    if (share) {
        SceneTables *t=calloc(1,sizeof *t);uint32_t *stencils=table_alloc((size_t)geometry_count+1,sizeof *stencils);
        if (t && stencils) {
            for (uint32_t i=0;i<geometry_count;i++) stencils[i]=geometry[i].reserved;
            *retirement=(PersistentMaterials){persistent_vertex,persistent_fragment,persistent_traversal,persistent_colour,batch_count};
            *t=(SceneTables){instances,draws,geometry,materials,snapshots,vertex_materials,traversal_materials,fused_materials,
                batches,stencils,retirement,batch_count,vertex_count,cursor,geometry_count};
            vk_completion_add(ex->fence,free_scene_tables,t);
            static uint64_t table_tokens;t->token=++table_tokens;
            shared=shared_tables=t;shared_tables_frame=R.frame;shared_tables_fence=ex->fence;
        } else { free(t);table_free(stencils); }
    }
    { static uint32_t last[5];
      if (memcmp(last,vertex_rows,sizeof last)) {
          memcpy(last,vertex_rows,sizeof last);
          rt_log("rt vertex rows: captured=%u dynamic=%u dynamic-cut-out=%u resident=%u resident-cut-out=%u (instances with a vertex program at the hit)",
              vertex_rows[0],vertex_rows[1],vertex_rows[2],vertex_rows[3],vertex_rows[4]);
      } }
    TAB_MARK(4);
prepared:;
    CPU_MARK(6);
    VkRtNativeFrame frame={.scene=R.top.as,.instances=instances,.instance_count=R.total_instances,.draws=draws,.draw_count=cursor,
        .table_token=shared?shared->token:0,
        .geometry=geometry,.geometry_count=geometry_count,.materials=materials,.material_count=batch_count,
        .vertex_materials=vertex_count?vertex_materials:NULL,.fused_materials=fused_materials,.traversal_materials=traversal_materials,.hardware_opacity=1,
        .warm_colour_programs=R.warm_capture_programs,.warm_colour_count=R.warm_capture_count,
        .submit_tile=submit_hybrid_tile,.submit_context=ex};
    if (instances==RC.instances && draws==RC.draws && RC.rows_full) {
        frame.resident_rows=RC.count;frame.resident_changed=RC.changed;frame.resident_changed_count=RC.changed_count;
        frame.resident_serial=RC.rows_full;frame.resident_generation=RC.rows_generation;
        // RESIDENT_PLAIN sets positions to zero. Only the rows filled above
        // can emit. Preserve instance order because it defines the triangle CDF.
        // RC.dirty is CPU scratch, never the changed-row list sent to the GPU.
        if (!visibility && RC.dirty && RC.dirty_count<RC.count/8) {
            for (uint32_t i=1;i<RC.dirty_count;i++) if (RC.dirty[i]<RC.dirty[i-1]) {
                qsort(RC.dirty,RC.dirty_count,sizeof *RC.dirty,compare_resident_index);
                break;
            }
            frame.resident_material=RC.dirty;frame.resident_material_count=RC.dirty_count;
        }
    }
    omm_jobs(batches,snapshots,&frame);
    const char *shader_opacity=getenv("XCX_RT_SHADER_OPACITY");
    if (shader_opacity && !strcmp(shader_opacity,"1")) frame.hardware_opacity=0;
    int layers=cfg_int("XCX_RT_TRANSPARENT_LAYERS");frame.layer_capacity=layers>0?(uint32_t)layers:1;
    if (visibility) {
        pass_mark_end(ex,tables_mark);tables_mark=NULL;
        ok=vk_rt_native_visibility(R.hybrid,ex->cb,ex->fence,&frame,visibility_images,visibility);
        goto done;
    }
    const RtSceneSnapshot *light_scene=rt_scene_replaying();
    int independent_lights=0;
    uint64_t scope=rt_clock();
    lights=rt_native_lights_gather(light_scene,R.camera,R.local_lights,R.local_light_count,
        &frame.light_count,&independent_lights);if (!lights) goto done;
    cpu_scope[2]+=rt_clock()-scope;
    frame.sky=sky_address();
    frame.lights=lights;frame.native.flags=R.local_flags;frame.native.images[5]=R.native_environment;
    memcpy(frame.sun,R.resolved_sun,sizeof frame.sun);frame.sun_samples=R.sunless?0:R.sun_angle>0?R.sun_samples:1;
    memcpy(frame.sun_remap,R.uniforms[37],sizeof frame.sun_remap);
    if (pt.ui && pt.v.MODE) { frame.sun_remap[0]=1;frame.sun_remap[1]=0; }
    rt_world_transform(frame.parameters.world,R.camera);
    for (unsigned i=0;i<3;i++) frame.origin[i]=R.camera[11+i][3];
    frame.parameters.projection[0]=R.uniforms[0][0];frame.parameters.projection[1]=R.uniforms[1][1];
    vk_dlss_scene_jitter(frame.parameters.projection+2);
    int reflection=cfg_int("XCX_RT_REFLECTION_SAMPLES"),diffuse=cfg_int("XCX_RT_DIFFUSE_SAMPLES");
    frame.reflection_samples=reflection>0?(uint32_t)reflection:0;frame.diffuse_samples=diffuse>0?(uint32_t)diffuse:0;
    int emission=cfg_int("XCX_RT_EMISSION_SAMPLES");frame.emission_samples=emission>0?(uint32_t)emission:0;
    if (R.path) {
        if (frame.reflection_samples>1) frame.reflection_samples=1;
        if (frame.diffuse_samples>1) frame.diffuse_samples=1;
        if (frame.emission_samples>1) frame.emission_samples=1;
        if (pt.ui) {
            unsigned n=pt.v.SAMPLES?1u<<(pt.v.SAMPLES-1):1u;
            frame.diffuse_samples=frame.emission_samples=n;
            frame.reflection_samples=pt.v.REFLECT?n:0;
            memcpy(pt.sun,frame.sun,sizeof pt.sun);
            if (R.sunless) memset(pt.sun,0,sizeof pt.sun);
        }
        frame.sequence=(uint32_t)R.frame*2654435761u+1u;
    }
    barrier(ex);
    scope=rt_clock();
    RtNativeLightingMerge merge;
    ok=vk_exec_native_lighting(ex,R.lighting_fragment,R.sampler,R.material_resources,&frame.native,&frame.parameters,lights,
        merge_leader_classes(&merge)?&merge:NULL);
    cpu_scope[3]+=rt_clock()-scope;
    if (ok) {
        if (independent_lights) for (uint32_t i=2;i<frame.light_count;i++) lights[i].direction[3]=lights[0].cone[0];
        const uint32_t *classes=vk_exec_lighting_classes(ex);
        // Few different stencils among the records: resolve each of them once.
        uint32_t seen[32],resolved[32],seen_count=0;
        for (uint32_t i=0;i<geometry_count;i++) {
            uint32_t stencil=shared?shared->stencils[i]:geometry[i].reserved,j=0;
            while (j<seen_count && seen[j]!=stencil) j++;
            if (j==seen_count) {
                uint32_t value=rt_lighting_class_resolve(classes,stencil,1)|(rt_lighting_class_resolve(classes,stencil,0)<<8);
                if (seen_count<32) { seen[seen_count]=stencil;resolved[seen_count++]=value;j=seen_count-1; }
                else { geometry[i].reserved=value;continue; }
            }
            geometry[i].reserved=resolved[j];
        }
        frame.lighting_classes=1;
        R.native_environment=frame.native.images[5];
        if (frame.sky) { R.sky_depth=frame.native.images[0];memcpy(R.sky_world,frame.parameters.world,sizeof R.sky_world);
            R.sky_projection[0]=frame.parameters.projection[0];R.sky_projection[1]=frame.parameters.projection[1];R.sky_frame=R.frame; }
        int report_commands=report_rt_memory("before hybrid commands");
        uint64_t command_start=report_commands?rt_clock():0;
        pass_mark_end(ex,tables_mark);tables_mark=NULL;
        // Primary sunlight is scaled by relight. Secondary hits sample the
        // separate world light list. Leave the sky and local lights alone.
        if (pt.ui && pt.v.MODE && frame.light_count)
            for (int c=0;c<3;c++) lights[0].radiance[c]*=pt.v.KEY*0.01f;
        ok=vk_rt_native_record(R.hybrid,ex->cb,ex->fence,&frame);
        if (shared) for (uint32_t i=0;i<geometry_count;i++) geometry[i].reserved=shared->stencils[i];
        if (report_commands) rt_log("rt hybrid: frame=%llu native command recording=%.3f ms, completed=%d (CPU wall time, not GPU duration)",
            (unsigned long long)R.frame,(rt_clock()-command_start)/1e6,ok);
        report_rt_memory("after hybrid commands");
    }
    vk_exec_draw_new_cb();ex->dirty|=VK_EXEC_DIRTY_ALL;ex->recorded++;
    static int previous=-1;
    if (ok!=previous || !(R.frame%120)) rt_log("rt hybrid: native lighting %s; captured geometry=%u material batches=%u draws=%u instances=%u reflection samples=%u diffuse samples=%u emission samples=%u",
        ok?"recorded":"unavailable",count,batch_count,cursor,R.total_instances,frame.reflection_samples,frame.diffuse_samples,frame.emission_samples);
    if (ok && R.path && pt.ui) pt_traced();
    previous=ok;
done:
    if (batch_copies) finish_resident_copies(ex);
    // Material descriptor reuse keys include the snapshot's address. Retain
    // these identities to the submission fence, including multiple resolves.
    if (shared) {
        // The shared tables own every array below until the submission's fence.
    } else if (retirement && persistent_vertex && persistent_fragment && persistent_traversal && persistent_colour) {
        *retirement=(PersistentMaterials){persistent_vertex,persistent_fragment,persistent_traversal,persistent_colour,batch_count};
        if (ex->fence) vk_completion_add(ex->fence,free_persistent_materials,retirement);
        else free_persistent_materials(retirement);
    } else { free(retirement);table_free(persistent_vertex);table_free(persistent_fragment);table_free(persistent_traversal);table_free(persistent_colour); }
    free(recipes.keys);free(recipes.vals);
    free(group_storage);free(static_groups.keys);free(static_groups.vals);free(captured_draws);free(lights);
    if (!shared) {
        table_free(vertex_materials);table_free(traversal_materials);table_free(fused_materials);
        table_free(instances);table_free(draws);table_free(geometry);table_free(materials);table_free(snapshots);table_free(batches);
    }
    return ok;
}
static void trace_hybrid(VkExec *ex) { trace_materials(ex,NULL,NULL); }
// One traced pass for the lighting classes of a frame. The game lights a frame in several draws, one a stencil
// class (six in the open world), with the same constants, lights and G-buffer; a pass for each cost about 1 ms of
// the render thread and 1 ms of fixed GPU steps whatever its pixel count. While the frames bring the same classes
// in the same order, merge through the last draw that can supply the common images.
// Verify the submitted draws before skipping any work in Full mode. This keeps
// terrain covered on camera cuts and on frames ending in a special surface.
// XCX_RT_MERGE_CLASSES=0: a pass for each draw.
typedef struct { float material[4],fog[4];uint32_t tile[2];RtHybridLight lights[2];float bloom[3];VkImageView views[7]; } MergeCommon;
static struct {
    uint64_t frame;uint32_t count,prev_count,stable,planned,leader;int sane,mismatch;
    RtNativeCoverage cur[8],prev[8];RtLightingDraw order[8];MergeCommon common;
} M;
static int merge_defer(VkExec *ex) {
    static int on=-1;if (on<0) { const char *v=getenv("XCX_RT_MERGE_CLASSES");on=!(v && !strcmp(v,"0")); }
    M.leader=0;
    if (!on || !R.path) return 0;
    if (M.frame!=R.frame) {
        int same=M.sane && M.count>=2 && M.count==M.prev_count;
        for (uint32_t i=0;same && i<M.count;i++) same=!memcmp(M.cur+i,M.prev+i,48);
        M.stable=same?M.stable+1:0;
        if (M.sane && M.count>=2) { memcpy(M.prev,M.cur,sizeof M.prev);M.prev_count=M.count; } else M.prev_count=0;
        M.frame=R.frame;M.count=0;M.sane=1;M.mismatch=0;
    }
    uint32_t i=M.count;
    if (i>=8) { M.sane=0;M.mismatch=1;return 0; }
    // Visibility can remove the predicted final pass. In Full mode, verify
    // the entire submitted order before deferring even the first class.
    if (!i) {
        M.planned=M.stable>=3?rt_native_merge_prefix(M.prev,M.prev_count):0;
        if (M.planned && pt.ui && pt.v.MODE && !vk_exec_lighting_order_matches(ex,M.order,M.prev_count))
            M.planned=0;
    }
    VkRtHybridNativeBindings native={0};RtHybridNativeParameters parameters={0};RtHybridLight lights[2];
    RtNativeLightingMerge described={.describe_only=1};
    native.flags=R.local_flags;native.images[5]=R.native_environment;
    rt_world_transform(parameters.world,R.camera);
    M.count=i+1;memset(M.cur+i,0,sizeof M.cur[i]);
    if (!vk_exec_native_lighting(ex,R.lighting_fragment,R.sampler,R.material_resources,&native,&parameters,lights,&described) ||
        !(described.own.flags&1) || described.own.compare!=3) { M.sane=0;M.mismatch=1;return 0; }
    M.cur[i]=described.own;
    M.order[i]=(RtLightingDraw){ex->prog?ex->prog->serial:0,M.cur[i].mask,M.cur[i].reference};
    // A class with an environment image of its own lends it to those without one (flag 8), as its pass did.
    if (!(described.own.flags&8u) && native.images[5].imageView) R.native_environment=native.images[5];
    MergeCommon common;memset(&common,0,sizeof common);
    memcpy(common.material,parameters.material,sizeof common.material);memcpy(common.fog,parameters.fog,sizeof common.fog);
    common.tile[0]=parameters.tile[2];common.tile[1]=parameters.tile[3];memcpy(common.lights,lights,sizeof common.lights);
    memcpy(common.bloom,native.bloom_weights,sizeof common.bloom);
    for (unsigned k=0;k<7;k++) common.views[k]=native.images[k].imageView;
    if (!i) M.common=common; else if (memcmp(&M.common,&common,sizeof common)) M.sane=0;
    for (uint32_t j=0;j<i;j++) if (M.cur[j].mask!=M.cur[i].mask || ((M.cur[j].reference^M.cur[i].reference)&M.cur[i].mask)==0 ||
        ((M.cur[j].flags^M.cur[i].flags)&3u) || memcmp(M.cur[j].bounds,M.cur[i].bounds,sizeof M.cur[i].bounds)) M.sane=0;
    if (!M.sane || M.mismatch || i>=M.planned) { M.mismatch=1;return 0; }
    if (memcmp(M.cur+i,M.prev+i,48)) {
        // Constants may still change. Resolve a compatible prefix now, then
        // leave any subsequent classes on their individual passes.
        if (i && pt.ui && pt.v.MODE && (M.cur[i].flags&12u)!=8u) M.leader=M.count;
        M.mismatch=1;return 0;
    }
    if (i+1<M.planned) return 1;
    // The last draw's own images serve every class: one whose shader has no occlusion image (flag 8 without 4)
    // cannot lead.
    if ((M.cur[i].flags&12u)==8u) { M.mismatch=1;return 0; }
    M.leader=M.count;
    static uint32_t told;if (told!=M.count) { told=M.count;rt_log("rt hybrid: one traced pass for %u lighting classes of a frame",M.count); }
    return 0;
}
static uint32_t merge_leader_classes(RtNativeLightingMerge *merge) {
    if (!M.leader) return 0;
    memset(merge,0,sizeof *merge);merge->count=M.leader;memcpy(merge->classes,M.cur,sizeof merge->classes);
    return M.leader;
}
typedef struct { VkCtx *c;VkQueryPool pool;uint64_t frame;const char *label; } RtPassTimer;
static void finish_pass_timer(void *arg) {
    RtPassTimer *timer=arg;uint64_t ticks[2];
    if (vkGetQueryPoolResults(timer->c->device,timer->pool,0,2,sizeof ticks,ticks,sizeof(uint64_t),VK_QUERY_RESULT_64_BIT)==VK_SUCCESS && ticks[1]>=ticks[0])
        rt_log("rt GPU pass: frame=%llu %s %.3f ms at=%.3f",(unsigned long long)timer->frame,timer->label,
            (ticks[1]-ticks[0])*timer->c->props.limits.timestampPeriod/1000000.0,
            (double)(ticks[0]%100000000000ull)*timer->c->props.limits.timestampPeriod/1000000.0);
    vkDestroyQueryPool(timer->c->device,timer->pool,NULL);free(timer);
}
// XCX_RT_GPU_TIMINGS=1: the GPU time of a stretch of one command buffer, as an "rt GPU pass" line.
static void *pass_mark_begin(VkExec *ex,const char *label) {
    static int on=-1;if (on<0) { const char *o=getenv("XCX_RT_GPU_TIMINGS");on=o && !strcmp(o,"1"); }
    if (!on || !ex->fence) return NULL;
    RtPassTimer *timer=calloc(1,sizeof *timer);if (!timer) return NULL;
    timer->c=R.c;timer->frame=R.frame;timer->label=label;
    VkQueryPoolCreateInfo info={.sType=VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO,.queryType=VK_QUERY_TYPE_TIMESTAMP,.queryCount=2};
    if (vkCreateQueryPool(R.c->device,&info,NULL,&timer->pool)!=VK_SUCCESS) { free(timer);return NULL; }
    barrier(ex);vkCmdResetQueryPool(ex->cb,timer->pool,0,2);
    // A mark that is never ended reads as zero.
    vkCmdWriteTimestamp2(ex->cb,VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,timer->pool,0);
    vkCmdWriteTimestamp2(ex->cb,VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,timer->pool,1);
    vk_completion_add(ex->fence,finish_pass_timer,timer);return timer;
}
static void pass_mark_end(VkExec *ex,void *mark) {
    RtPassTimer *timer=mark;if (!timer) return;
    vkCmdResetQueryPool(ex->cb,timer->pool,1,1);
    vkCmdWriteTimestamp2(ex->cb,VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,timer->pool,1);
}
static void timed_trace(VkExec *ex,void (*fn)(VkExec*),const char *label) {
    const char *enabled=getenv("XCX_RT_GPU_TIMINGS");RtPassTimer *timer=NULL;
    if (enabled && !strcmp(enabled,"1") && ex->fence) {
        timer=calloc(1,sizeof *timer);
        if (timer) {
            timer->c=R.c;timer->frame=R.frame;timer->label=label;
            VkQueryPoolCreateInfo info={.sType=VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO,.queryType=VK_QUERY_TYPE_TIMESTAMP,.queryCount=2};
            if (vkCreateQueryPool(R.c->device,&info,NULL,&timer->pool)!=VK_SUCCESS) { free(timer);timer=NULL; }
        }
        if (timer) {
            barrier(ex); // query reset is outside the original dynamic render pass
            vkCmdResetQueryPool(ex->cb,timer->pool,0,2);
            vkCmdWriteTimestamp2(ex->cb,VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,timer->pool,0);
        }
    }
    { // diagnostic: CPU time of a pass, apart for the frames that rebuilt the resident scene
        static uint64_t ns[2],calls[2],build_ns,builds,logged;extern uint64_t g_resident_build_ns,g_resident_builds;
        uint64_t before=g_resident_builds,t=rt_clock();fn(ex);t=rt_clock()-t;
        int rebuilt=g_resident_builds!=before;ns[rebuilt]+=t;calls[rebuilt]++;
        if (R.frame-logged>=600) { logged=R.frame;
            rt_log("rt CPU pass time: %.2f ms a pass (%llu), %.2f ms a pass that rebuilt the resident scene (%llu), of which the rebuild itself %.2f ms",
                calls[0]?ns[0]/1e6/calls[0]:0.0,(unsigned long long)calls[0],calls[1]?ns[1]/1e6/calls[1]:0.0,(unsigned long long)calls[1],
                g_resident_builds>builds?(g_resident_build_ns-build_ns)/1e6/(g_resident_builds-builds):0.0);
            ns[0]=ns[1]=calls[0]=calls[1]=0;build_ns=g_resident_build_ns;builds=g_resident_builds; }
    }
    if (timer) {
        vkCmdWriteTimestamp2(ex->cb,VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,timer->pool,1);
        vk_completion_add(ex->fence,finish_pass_timer,timer);
    }
}
static void timed_after_draw(VkExec *ex) {
    uint64_t part=rt_clock(),now;
#define PART(i) (now=rt_clock(),cpu_part[i]+=now-part,part=now)
    if (R.capturing) { rec_xfb_end(R.end_xfb,ex->cb); R.capturing=0; ex->recorded++; }
    if (R.mesh_pending) {
        R.mesh_pending=0;
        const CapturedMaterialDraw *draw=R.material_draw_count==R.mesh_draw_index+1?
            R.material_draws+R.mesh_draw_index:NULL;
        int captured=vk_rt_mesh_cache_capture(R.mesh_cache,ex,&ex->native_draw,&R.mesh_source,R.mesh_primitive,
            ex->prim_restart.enable,ex->prim_restart.index,R.frame,R.capture_vs,R.capture_fs,
            draw && draw->material_pipeline?&draw->material_snapshot:NULL,R.material_resources);
        if (captured && ex->native_mesh_batch) {
            const RtNativeDraw *id=&ex->native_draw;
            vk_rt_mesh_cache_siblings(R.mesh_cache,ex,vk_rt_mesh_cache_find(R.mesh_cache,id->owner,id->generation,
                id->model,id->mesh,id->pass),ex->native_mesh_batch);
        }
    }
    PART(0);cpu_mark_last=rt_clock();
    if (R.resolve) { R.resolve=0;R.sunless=0;timed_trace(ex,trace,"sun"); }
    if (R.sunless_resolve) {
        R.sunless_resolve=0;
        if (!R.done) { R.sunless=1;timed_trace(ex,trace,"sunless scene"); }
    }
    PART(1);
    if (R.ao_resolve) { R.ao_resolve=0;timed_trace(ex,trace_ao,"AO"); }
    PART(2);
    if (R.hybrid_resolve) { R.hybrid_resolve=0;if (R.scene_ready && !merge_defer(ex)) timed_trace(ex,trace_hybrid,"hybrid lighting"); }
    PART(3);CPU_MARK(7);
#undef PART
}
// XCX_RT_CPU_TIMINGS=1: render-thread time inside the ray-tracing entry points, every 120 frames.
static uint64_t cpu_ns[5],cpu_calls[5];
static int cpu_timed(void){static int v=-1;if(v<0){const char *o=getenv("XCX_RT_CPU_TIMINGS");v=o && !strcmp(o,"1");}return v;}
void vk_rt_sun_prepare(VkExec *ex,const VkPipeState *s) {
    if(!cpu_timed()){timed_prepare(ex,s);return;}
    uint64_t t=rt_clock();timed_prepare(ex,s);cpu_ns[0]+=rt_clock()-t;cpu_calls[0]++;
}
void vk_rt_sun_reserve(VkExec *ex,int prim,uint32_t count,uint32_t instances_count) {
    if(!cpu_timed()){timed_reserve(ex,prim,count,instances_count);return;}
    uint64_t t=rt_clock();timed_reserve(ex,prim,count,instances_count);cpu_ns[1]+=rt_clock()-t;cpu_calls[1]++;
}
int vk_rt_sun_recipe(VkExec *ex,int prim,const RtVertexFetch *source,const GfxShader *vertex,const GfxShader *fragment) {
    if(!cpu_timed())return timed_recipe(ex,prim,source,vertex,fragment);
    uint64_t t=rt_clock();int r=timed_recipe(ex,prim,source,vertex,fragment);cpu_ns[2]+=rt_clock()-t;cpu_calls[2]++;return r;
}
void vk_rt_sun_capture(VkExec *ex,int prim,uint32_t count,uint32_t instances_count,uint64_t draw_key) {
    if(!cpu_timed()){timed_capture(ex,prim,count,instances_count,draw_key);return;}
    uint64_t t=rt_clock();timed_capture(ex,prim,count,instances_count,draw_key);cpu_ns[3]+=rt_clock()-t;cpu_calls[3]++;
}
void rt_profile_thread(void);
void vk_rt_sun_after_draw(VkExec *ex) {
    rt_profile_thread();
    if(!cpu_timed()){timed_after_draw(ex);return;}
    uint64_t t=rt_clock();timed_after_draw(ex);cpu_ns[4]+=rt_clock()-t;cpu_calls[4]++;
    // A slow frame's own parts (XCX_RT_CPU_TIMINGS=1): the render thread's time in each entry point and stage
    // between two frames whose starts lie more than 40 ms apart.
    { extern uint64_t gfx_present_fence_ns;static uint64_t seen_frame,start,was_ns[5],was_part[4],was_mark[8],was_native[7],was_fence;
      if (seen_frame!=R.frame) {
          uint64_t now=rt_clock();
          if (start && now-start>40000000ull && cpu_ns[0]>=was_ns[0] && cpu_mark[7]>=was_mark[7] && cpu_part[1]>=was_part[1])
              rt_log("rt slow frame %llu: %.1f ms; waited for the GPU %.1f; prepare %.1f reserve %.1f recipe %.1f capture %.1f after-draw %.1f (mesh cache %.1f sun %.1f lighting %.1f); sun marks: dynamic %.1f instances %.1f pages %.1f tables %.1f rest %.1f; lighting record %.1f visibility %.1f",
                  (unsigned long long)seen_frame,(now-start)/1e6,(gfx_present_fence_ns-was_fence)/1e6,(cpu_ns[0]-was_ns[0])/1e6,(cpu_ns[1]-was_ns[1])/1e6,(cpu_ns[2]-was_ns[2])/1e6,(cpu_ns[3]-was_ns[3])/1e6,(cpu_ns[4]-was_ns[4])/1e6,
                  (cpu_part[0]-was_part[0])/1e6,(cpu_part[1]-was_part[1])/1e6,(cpu_part[3]-was_part[3])/1e6,
                  (cpu_mark[1]-was_mark[1])/1e6,(cpu_mark[3]-was_mark[3])/1e6,(cpu_mark[4]-was_mark[4])/1e6,(cpu_mark[6]-was_mark[6])/1e6,(cpu_mark[7]-was_mark[7])/1e6,
                  (double)(vk_rt_native_cpu[0]>=was_native[0]?vk_rt_native_cpu[0]-was_native[0]:0)/1e6,(double)(vk_rt_native_cpu[2]>=was_native[2]?vk_rt_native_cpu[2]-was_native[2]:0)/1e6);
          seen_frame=R.frame;start=now;was_fence=gfx_present_fence_ns;memcpy(was_ns,cpu_ns,sizeof was_ns);memcpy(was_part,cpu_part,sizeof was_part);memcpy(was_mark,cpu_mark,sizeof was_mark);
          for (unsigned i=0;i<7;i++) was_native[i]=(uint64_t)vk_rt_native_cpu[i];
      } }
    static uint64_t frame;if(frame!=R.frame && R.frame%120==0){frame=R.frame;
        rt_log("rt CPU: frame=%llu a frame: prepare %.2f ms/%llu, reserve %.2f/%llu, recipe %.2f/%llu, capture %.2f/%llu, after-draw %.2f/%llu",(unsigned long long)R.frame,
            cpu_ns[0]/120e6,(unsigned long long)cpu_calls[0]/120,cpu_ns[1]/120e6,(unsigned long long)cpu_calls[1]/120,cpu_ns[2]/120e6,(unsigned long long)cpu_calls[2]/120,cpu_ns[3]/120e6,(unsigned long long)cpu_calls[3]/120,cpu_ns[4]/120e6,(unsigned long long)cpu_calls[4]/120);
        rt_log("rt CPU: after-draw parts a frame: mesh cache %.2f ms, sun or sunless %.2f, AO %.2f, hybrid lighting %.2f",cpu_part[0]/120e6,cpu_part[1]/120e6,cpu_part[2]/120e6,cpu_part[3]/120e6);
        memset(cpu_ns,0,sizeof cpu_ns);memset(cpu_calls,0,sizeof cpu_calls);
        rt_log("rt CPU: marks a frame: to-dynamic %.2f, dynamic %.2f, to-instances %.2f, instances %.2f, pages %.2f, to-tables %.2f, tables %.2f, rest %.2f ms",cpu_mark[0]/120e6,cpu_mark[1]/120e6,cpu_mark[2]/120e6,cpu_mark[3]/120e6,cpu_mark[4]/120e6,cpu_mark[5]/120e6,cpu_mark[6]/120e6,cpu_mark[7]/120e6);
        rt_log("rt CPU: resident loop a frame: group %.2f, recipe %.2f, batch and checks %.2f, link and fetch %.2f, instance %.2f ms",cpu_loop[0]/120e6,cpu_loop[1]/120e6,cpu_loop[2]/120e6,cpu_loop[3]/120e6,cpu_loop[4]/120e6);memset(cpu_loop,0,sizeof cpu_loop);
        rt_log("rt CPU: tables a frame: allocation %.2f, captured draws %.2f, grouping %.2f, pages and dynamic %.2f, resident and sharing %.2f ms",cpu_tab[0]/120e6,cpu_tab[1]/120e6,cpu_tab[2]/120e6,cpu_tab[3]/120e6,cpu_tab[4]/120e6);memset(cpu_tab,0,sizeof cpu_tab);
        rt_log("rt CPU: calls a frame: lighting record %.2f ms (%.1f calls, tile loop %.2f, %.1f tiles), visibility %.2f (%.1f calls), splits %.2f + new buffer %.2f (%.1f), light gather %.2f, native lighting draw %.2f, table uploads %.2f",
            vk_rt_native_cpu[0]/120e6,vk_rt_native_cpu[3]/120.0,vk_rt_native_cpu[1]/120e6,vk_rt_native_cpu[5]/120.0,vk_rt_native_cpu[2]/120e6,vk_rt_native_cpu[4]/120.0,
            cpu_scope[0]/120e6,cpu_scope[1]/120e6,cpu_scope[4]/120.0,cpu_scope[2]/120e6,cpu_scope[3]/120e6,vk_rt_native_cpu[6]/120e6);
        memset(vk_rt_native_cpu,0,sizeof vk_rt_native_cpu);memset(cpu_scope,0,sizeof cpu_scope);
        memset(cpu_mark,0,sizeof cpu_mark);memset(cpu_part,0,sizeof cpu_part);}
}
void vk_rt_sun_shutdown(void) {
    if (!R.c) return;
    vk_rt_mesh_cache_destroy(R.mesh_cache);R.mesh_cache=NULL;
    while (R.dynamic_meshes) { DynamicMesh *next=R.dynamic_meshes->next;free_dynamic(R.dynamic_meshes);R.dynamic_meshes=next; }
    free(R.dynamic_map.keys);free(R.dynamic_map.vals);
    free(R.replaced.keys);free(R.replaced.vals);
    free(R.depth_coverage.keys);free(R.depth_coverage.vals);
    free(R.local_lights);
    free_buffer(&R.dynamic_input);free_buffer(&R.dynamic_output);
    if (R.props_worker) { plat_thread_join(R.props_worker);R.props_worker=NULL; }
    // The worker can submit an upload while shutdown is waiting to join it.
    vk_upload_flush(1);
    vk_rt_native_destroy(R.hybrid);R.hybrid=NULL;
    vk_rt_material_cache_shutdown();
    free_props();rt_prop_cache_shutdown();
    vk_rt_material_snapshot_free(&R.capture_snapshot);
    vk_rt_material_snapshot_free(&R.capture_vertex);vk_rt_material_snapshot_free(&R.capture_colour);
    for (uint32_t i=0;i<R.material_draw_count;i++) {
            vk_rt_material_snapshot_free(&R.material_draws[i].material_snapshot);
            vk_rt_material_snapshot_free(&R.material_draws[i].vertex_snapshot);
            vk_rt_material_snapshot_free(&R.material_draws[i].colour_snapshot);
        }
    vk_rt_resources_destroy(R.material_resources);R.material_resources=NULL;
    vk_rt_resources_shutdown();
    while (R.varying_pages) { VaryingPage *next=R.varying_pages->next;free_varying_page(R.varying_pages);R.varying_pages=next; }
    free(R.material_draws);free(R.warm_capture_programs);
    if (R.probe_draws) fclose(R.probe_draws);
    while (R.pages) { Page *next=R.pages->next; free_page(R.pages); R.pages=next; }
    if (R.top.as) R.destroy_as(R.c->device,R.top.as,NULL);
    free_buffer(&R.top.instances); free_buffer(&R.top.store); free_buffer(&R.top.scratch);
    free_buffer(&R.view);free_buffer(&R.sky);
    free_buffer(&R.build_scratch);
    for (unsigned i=0;i<VK_MAX_MEMORY_TYPES;i++) if (R.traversal_pools[i]) vmaDestroyPool(R.c->vma,R.traversal_pools[i]);
    if (R.convert) vkDestroyPipeline(R.c->device,R.convert,NULL);
    if (R.instance_pipeline) vkDestroyPipeline(R.c->device,R.instance_pipeline,NULL);
    if (R.instance_layout) vkDestroyPipelineLayout(R.c->device,R.instance_layout,NULL);
    if (R.instance_set) vkDestroyDescriptorSetLayout(R.c->device,R.instance_set,NULL);
    free_buffer(&RS.source);
    if (R.dynamic_pipeline) vkDestroyPipeline(R.c->device,R.dynamic_pipeline,NULL);
    if (R.dynamic_layout) vkDestroyPipelineLayout(R.c->device,R.dynamic_layout,NULL);
    if (R.dynamic_set) vkDestroyDescriptorSetLayout(R.c->device,R.dynamic_set,NULL);
    if (R.trace) vkDestroyPipeline(R.c->device,R.trace,NULL);
    if (R.ao) vkDestroyPipeline(R.c->device,R.ao,NULL);
    if (R.ao_layout) vkDestroyPipelineLayout(R.c->device,R.ao_layout,NULL);
    if (R.ao_set) vkDestroyDescriptorSetLayout(R.c->device,R.ao_set,NULL);
    if (R.convert_layout) vkDestroyPipelineLayout(R.c->device,R.convert_layout,NULL);
    if (R.trace_layout) vkDestroyPipelineLayout(R.c->device,R.trace_layout,NULL);
    if (R.convert_set) vkDestroyDescriptorSetLayout(R.c->device,R.convert_set,NULL);
    if (R.trace_set) vkDestroyDescriptorSetLayout(R.c->device,R.trace_set,NULL);
    if (R.sampler) vkDestroySampler(R.c->device,R.sampler,NULL);
    memset(&R,0,sizeof R);
}
#include "rt_lighting_probe.h"
#include "rt_hybrid_probe.h"
