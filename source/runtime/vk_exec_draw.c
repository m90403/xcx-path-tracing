// Draws, binds and dispatches of the Vulkan op-stream replay: the strong
// vk_exec_op_draw behind vk_exec.c's weak hook. The bind ops fill the VkExec slots; a draw opens the pass, resolves the
// bound program to translated shaders (the translator's answers come from the bound state), asks vk_pipeline.c for the
// pipeline, pushes (or allocates) set 0 as VkPipeInfo.bindings says and records the dynamic state, vertex and index
// buffers and the draw. A dispatch ends the pass and does the same for the compute shader. UPDATE_UB is a buffer copy
// from transient memory between full barriers.
//
// Per command buffer the replay keeps transient memory (support buffers, copied uniform ranges, generated indices),
// descriptor pools, image views and the storage-buffer ranges the GPU may write; all of it is freed, and the ranges are
// reported with vk_gpu_written, from one completion callback once the submission's fence is done (the write watch
// does not see GPU writes). Nothing here locks: it runs on the submitting thread under vk_sync_submit's lock.
//
// Provenance: the op semantics (bind ops, program and slot conventions, draw and dispatch flow, vertex streams with a
// zeroed buffer for unbound ones) follow MacNativeGames games/totk/third_party/d2r_gfx/gfx/nvn/nvn_mtl.m:7409-7460,
// 9365-9488, 9489-9921, 10013-10079 @ b75be8cf (MIT, Copyright (c) 2026 jhaizhou); the uniform-buffer spans, texture and
// sampler descriptor lookups and the dispatch flow follow LAS Recomp runtime/nvn/vulkan/exec.c:1851-1908, 2300-2516
// @ da35b83a (MIT, Copyright (c) 2026 Peiikai). The support buffer layout is Ryujinx's SupportBuffer.cs (MIT).
#include <math.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cfg.h"
#include "pt_options.h"
#include "host.h"
#include "nvn_api.h"
#include "nvn_hmap.h"
#include "test_hooks.h"
#include "vk.h"
#include "vk_rt_native.h"
#include "appendage_glyph.h"
#include "vk_exec.h"
#include "vk_rt_sun.h"
#include "vk_rt_material.h"
#include "vk_rt_resources.h"
#include "vk_rt_preparation.h"
#include "rt_native_lighting.h"
#include "vk_dlss.h"
#include "platform/platform.h"

#define MAX_BINDINGS 128
#define MAX_DESC 1024
#define CHUNK_BYTES (4u << 20)
#define ZERO_BYTES 65536u
#define SUPPORT_BYTES 1424u   // Ryujinx SupportBuffer (std140): alpha_test, is_bgra[8], viewport_inverse, viewport_size, ...;
                              // 1408: HDR parameters (support_fill)
#define NVN_STAGE_VS 0
#define NVN_STAGE_FS 1
#define NVN_STAGE_CS 5
#define ONESHOT_WAIT_MS 30000u   // prepare_draw: how long a one-shot draw waits for its pipeline before it is skipped

enum { W_PROGRAM, W_SHADER, W_PIPELINE, W_NO_VS, W_INDEX, W_UB, W_BIND, W_SSBO_ALIGN, W_SSBO_SLOT, W_RESTART, W_INDIRECT, W_COUNT };

static void warn_once(int key, const char *fmt, ...) {
    static volatile int32_t seen[W_COUNT];
    if (__atomic_exchange_n(&seen[key], 1, __ATOMIC_RELAXED)) return;
    char msg[256];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(msg, sizeof msg, fmt, ap);
    va_end(ap);
    rt_log("vk: %s (logged once)", msg);
}

static void *grow(void *p, int *cap, size_t elem) {
    *cap = *cap ? *cap * 2 : 8;
    p = realloc(p, elem * (size_t)*cap);
    if (!p) rt_fatal("vk: out of memory");
    return p;
}

// ---- resources of one command buffer, freed by its completion callback

typedef struct { VkBuffer buf; VmaAllocation alloc; uint8_t *map; uint64_t size, used; } Chunk;
typedef struct {
    VkImage image;
    VkFormat format;
    VkImageViewType type;
    uint32_t aspect, level0, levels, layer0, layers, swz;
} ViewKey;
_Static_assert(sizeof(ViewKey) == 40, "ViewKey is hashed as bytes: no padding");
typedef struct { uint64_t addr, size; } Range;
typedef struct {
    Chunk *chunks;
    int nchunks, cchunks;
    VkDescriptorPool *pools;
    int npools, cpools;
    Range *written;
    int nwritten, cwritten;
} CbRes;

static CbRes *cur;
static uint64_t cur_fence;

// Descriptor pools and full-size transient chunks go back to these lists when their command buffer completes, instead
// of being destroyed and created again for the next one: each creation is a driver memory allocation (on Windows an
// allocation, a map and a paging-fence wait on the CPU), about ten of them per frame inside the replay.
#define SPARE_POOLS 64
#define SPARE_CHUNKS 16
static PlatMutex spare_lock = PLAT_MUTEX_INIT;
static VkDescriptorPool spare_pool[SPARE_POOLS];
static Chunk spare_chunk[SPARE_CHUNKS];
static int nspare_pool, nspare_chunk;

// State of the command buffer being recorded that the Vulkan command buffer itself holds.
static struct {
    VkPipeline pipe[2];                  // bound per bind point: 0 graphics, 1 compute
    VkPipeState st;                      // the state of the last draw whose dynamic state was recorded
    int st_valid;                        // cleared when a graphics pipeline is bound
    // dyn: the state vk_pipeline_set_dynamic(_delta) last recorded. dyn_valid is not cleared by a pipeline bind (dynamic
    // state stays, vk_pipeline.c set_dynamic). The delta records only the commands whose values differ from dyn, so dyn
    // must be what the command buffer really holds: every path that records commands of its own into it (a pipeline,
    // descriptors, dynamic state: vk_ao.c, vk_bokeh.c, vk_dlss.c, the motion pass, a command buffer split in
    // vk_exec.c) must call vk_exec_draw_new_cb after them. A path that does not leaves the next draws with the wrong
    // state and no validation error.
    VkPipeState dyn;
    int dyn_valid;
    VkBuffer vb[17];                     // vertex buffers last bound
    VkDeviceSize vo[17], vsz[17], vstr[17];
    int vcls[17];                        // their pool class and pool record, for the census
    void *vpool[17];
    NVNbufferRange vin[16];              // the ranges they were resolved from, under vk_mem_gen vgen
    uint64_t vgen;
    int vb_valid;
    uint8_t support[SUPPORT_BYTES];      // last support buffer and where it lives
    float sup_in[3];                     // the support_fill arguments it was filled from
    VkBuffer sup_buf;
    VkDeviceSize sup_off;
    int sup_valid;
    uint8_t c0[3][VK_C0_BYTES];          // last c0 bank per stage (vertex, fragment, compute) and where it lives
    VkBuffer c0_buf[3];
    VkDeviceSize c0_off[3];
    int c0_valid[3];
    struct { p_bind_buf ssbo[16], ubo[16]; uint32_t dim[3], binst; } c0_in[3];   // what vk_c0_fill read for c0[k]
    VkPipelineLayout ds_layout;          // graphics layout the sets below were last pushed or bound with
    VkDescriptorSet ds_bound[2];         // allocated set bound per set number (0: none or pushed since)
    VkDescriptorSet ds_last[2];          // last allocated and written set per set number, contents in DS
    VkDescriptorSetLayout ds_last_layout[2];
    int ds_pushed[2];                    // set number holds the push of DS.psig under ds_layout
    int res_valid;                       // the graphics sets bound hold what the inputs in RS give (bind_resources)
    const uint8_t *fx_c1;                // the effect constants last narrowed (fx_c1_info) and where the copy lives
    VkBuffer fx_buf;
    VkDeviceSize fx_off;
} B;

// Contents of B.ds_last: the set's packed descriptors (VkDescSlot), which with its layout determine every write. A draw
// whose allocated set would hold the same reuses the set instead of allocating and writing one (a per-draw
// cost). psig: the same for the last push per set number; a push equal to it under the same layout is not recorded
// again (the descriptors stay bound across pipeline binds of that layout).
#define DS_SIG_BYTES (MAX_DESC * sizeof(VkDescSlot))
static struct { uint32_t n[2], pn[2]; uint8_t sig[2][DS_SIG_BYTES], psig[2][DS_SIG_BYTES]; } DS;

// XCX_BIND_STATS counters (bind_stats).
static struct {
    int on;
    uint64_t draws, bind[2], desc[2], push, push_skip, set_new, set_reuse, ac_miss, same_prog, same_all, bind_skip;
    uint64_t sm_hit, pm_hit, pmt_hit, dyn_set, sm_same, pm_same;   // shader memo and pipeline memo hits, dynamic state recorded
} BS = {-1};

// The inputs of the last graphics bind_resources (bind_sig) and what its build counted for the traffic census, which a
// skipped build counts again. RS_BYTES bounds the bound-slot bytes a pipeline reads (RsList): per binding at most one
// c0 storage table, otherwise one bound range or handle per descriptor.
#define RS_BYTES (MAX_BINDINGS * sizeof(((VkExec *)0)->ssbo[0]) + MAX_DESC * sizeof(p_bind_buf))
typedef struct { int cls, use; uint64_t bytes; } RsCount;
static struct {
    int on;                              // XCX_BIND_SKIP: 1 skip (default), 2 check, 0 off
    uint32_t hn;                         // words of h the last signature filled; 0: none
    uint64_t h[24];                      // generations, feedback images, support inputs, base instance
    const VkPipeInfo *info;              // the pipeline whose RsList ranges body holds, as of bind op generation gen
    uint64_t gen;
    uint8_t body[RS_BYTES];
    int rec;                             // a graphics build is running: count_use records, scratch copies mark volatile
    int volatile_;                       // the build copied guest bytes into transient memory: a rebuild differs
    RsCount cnt[2 * VK_MCLS_N], pcnt[2 * VK_MCLS_N];
    int ncnt, pncnt, cnt_over;
    int cmds;                            // check mode: pushes, binds and set writes the build recorded
    uint32_t ckn;                        // check mode: the last build's packed descriptors (bytes in ck)
    uint8_t ck[DS_SIG_BYTES];
} RS = {-1};

// The bound-slot bytes of VkExec a pipeline's descriptors read, as ranges merged where they touch, built once per
// pipeline info: c0's storage table, the uniform and storage ranges of the bound slots and the texture and image
// handles. sup and c0: the support inputs and the base instance count too. p: storage buffers whose address the shader
// loads from a user uniform block; the address read from the block counts too. ok 0: never skipped (too many
// descriptors or such buffers).
#define RS_PTRS 4
typedef struct { uint32_t off, len; } RsRange;
typedef struct { int st; const GfxShaderRes *res; } RsPtr;
typedef struct { uint32_t n, bytes; uint8_t sup, c0, ok, np; RsPtr p[RS_PTRS]; RsRange r[]; } RsList;
static nvn_hmap rs_lists;                // VkPipeInfo pointer -> RsList, until shutdown
static const VkPipeInfo *rs_last;        // the last lookup
static const RsList *rs_last_l;

static uint32_t c0_dim[3], c0_binst;     // the dispatch size and base instance of the draw or dispatch being bound
static uint64_t bind_gen = 1;            // bumped by every bind op that writes ex->prog, ubo, ssbo, tex or img

static void cb_done(void *arg) {   // completion thread
    CbRes *r = arg;
    VkCtx *c = vk_ctx();
    for (int i = 0; i < r->nwritten; i++) vk_gpu_written(r->written[i].addr, r->written[i].size);
    for (int i = 0; i < r->npools; i++) {
        vkResetDescriptorPool(c->device, r->pools[i], 0);
        plat_mutex_lock(&spare_lock);
        int kept = nspare_pool < SPARE_POOLS;
        if (kept) spare_pool[nspare_pool++] = r->pools[i];
        plat_mutex_unlock(&spare_lock);
        if (!kept) vkDestroyDescriptorPool(c->device, r->pools[i], NULL);
    }
    for (int i = 0; i < r->nchunks; i++) {
        plat_mutex_lock(&spare_lock);
        int kept = r->chunks[i].size == CHUNK_BYTES && nspare_chunk < SPARE_CHUNKS;
        if (kept) spare_chunk[nspare_chunk++] = r->chunks[i];
        plat_mutex_unlock(&spare_lock);
        if (!kept) vmaDestroyBuffer(c->vma, r->chunks[i].buf, r->chunks[i].alloc);
    }
    free(r->written), free(r->pools), free(r->chunks), free(r);
}

void vk_exec_draw_new_cb(void) { memset(&B, 0, sizeof B); }

static CbRes *cb_res(VkExec *ex) {
    if (cur && cur_fence == ex->fence) return cur;
    cur = calloc(1, sizeof *cur);
    if (!cur) rt_fatal("vk: out of memory");
    cur_fence = ex->fence;
    memset(&B, 0, sizeof B);
    vk_completion_add(ex->fence, cb_done, cur);
    return cur;
}

static uint8_t *scratch(VkExec *ex, uint64_t size, VkBuffer *buf, VkDeviceSize *off) {
    CbRes *r = cb_res(ex);
    size = (size + 255) & ~255ull;
    Chunk *c = r->nchunks ? &r->chunks[r->nchunks - 1] : NULL;
    if (!c || c->used + size > c->size) {
        if (r->nchunks == r->cchunks) r->chunks = grow(r->chunks, &r->cchunks, sizeof *r->chunks);
        c = &r->chunks[r->nchunks];
        uint64_t n = size > CHUNK_BYTES ? size : CHUNK_BYTES;
        int reused = 0;
        if (n == CHUNK_BYTES) {
            plat_mutex_lock(&spare_lock);
            if (nspare_chunk) *c = spare_chunk[--nspare_chunk], reused = 1;
            plat_mutex_unlock(&spare_lock);
        }
        if (reused) {
            c->used = 0;
            r->nchunks++;
            *buf = c->buf;
            *off = 0;
            c->used = size;
            return c->map;
        }
        VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = n,
                                 .usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_STORAGE_BUFFER_BIT |
                                          VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT |
                                          VK_BUFFER_USAGE_TRANSFER_SRC_BIT | VK_BUFFER_USAGE_TRANSFER_DST_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_HOST,
                                      .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT};
        VmaAllocationInfo info;
        VkResult res = vmaCreateBuffer(vk_ctx()->vma, &bi, &ai, &c->buf, &c->alloc, &info);
        if (res != VK_SUCCESS) rt_fatal("vk: transient buffer of %llu bytes failed (%d)", (unsigned long long)n, (int)res);
        c->map = info.pMappedData, c->size = n, c->used = 0;
        r->nchunks++;
    }
    *buf = c->buf;
    *off = c->used;
    uint8_t *p = c->map + c->used;
    c->used += size;
    return p;
}

static void note_written(VkExec *ex, uint64_t addr, uint64_t size) {
    CbRes *r = cb_res(ex);
    for (int i = 0; i < r->nwritten; i++)
        if (r->written[i].addr == addr && r->written[i].size == size) return;
    if (r->nwritten == r->cwritten) r->written = grow(r->written, &r->cwritten, sizeof *r->written);
    r->written[r->nwritten++] = (Range){addr, size};
    vk_mem_gpu_pending(addr, size);
}

// ---- stand-ins for what a binding names but the game did not bind (zeros, a 1x1 image, the default sampler)

enum { DV_1D, DV_1D_ARRAY, DV_2D, DV_2D_ARRAY, DV_3D, DV_CUBE, DV_CUBE_ARRAY, DV_2D_MS, DV_2D_MS_ARRAY, DV_COUNT };

static struct {
    int ready;
    VkBuffer zbuf;
    VmaAllocation zalloc;
    VkBufferView zview;
    VkSampler samp, samp_shadow;
    struct { VkImage image; VmaAllocation alloc; VkImageView view, sview; } img[DV_COUNT];
} Z;

static const struct { VkImageType t; VkImageViewType vt; uint32_t layers; VkSampleCountFlagBits s; VkImageCreateFlags f; } dinfo[DV_COUNT] = {
    {VK_IMAGE_TYPE_1D, VK_IMAGE_VIEW_TYPE_1D, 1, VK_SAMPLE_COUNT_1_BIT, 0},
    {VK_IMAGE_TYPE_1D, VK_IMAGE_VIEW_TYPE_1D_ARRAY, 1, VK_SAMPLE_COUNT_1_BIT, 0},
    {VK_IMAGE_TYPE_2D, VK_IMAGE_VIEW_TYPE_2D, 1, VK_SAMPLE_COUNT_1_BIT, 0},
    {VK_IMAGE_TYPE_2D, VK_IMAGE_VIEW_TYPE_2D_ARRAY, 1, VK_SAMPLE_COUNT_1_BIT, 0},
    {VK_IMAGE_TYPE_3D, VK_IMAGE_VIEW_TYPE_3D, 1, VK_SAMPLE_COUNT_1_BIT, 0},
    {VK_IMAGE_TYPE_2D, VK_IMAGE_VIEW_TYPE_CUBE, 6, VK_SAMPLE_COUNT_1_BIT, VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT},
    {VK_IMAGE_TYPE_2D, VK_IMAGE_VIEW_TYPE_CUBE_ARRAY, 6, VK_SAMPLE_COUNT_1_BIT, VK_IMAGE_CREATE_CUBE_COMPATIBLE_BIT},
    {VK_IMAGE_TYPE_2D, VK_IMAGE_VIEW_TYPE_2D, 1, VK_SAMPLE_COUNT_4_BIT, 0},
    {VK_IMAGE_TYPE_2D, VK_IMAGE_VIEW_TYPE_2D_ARRAY, 1, VK_SAMPLE_COUNT_4_BIT, 0}};

// A 1x1 stand-in image of view type dinfo[i] in `fmt`, moved to GENERAL by the upload batch (which reaches the queue before
// the submission that uses it). *sview is the view a storage descriptor takes (a cube becomes a 2D array).
static void make_dummy(int i, VkFormat fmt, VkImage *image, VmaAllocation *alloc, VkImageView *view, VkImageView *sview) {
    VkCtx *c = vk_ctx();
    int ms = dinfo[i].s != VK_SAMPLE_COUNT_1_BIT;
    VkImageCreateInfo ii = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .flags = dinfo[i].f, .imageType = dinfo[i].t,
                            .format = fmt, .extent = {1, 1, 1}, .mipLevels = 1, .arrayLayers = dinfo[i].layers,
                            .samples = dinfo[i].s, .tiling = VK_IMAGE_TILING_OPTIMAL,
                            .usage = VK_IMAGE_USAGE_SAMPLED_BIT | (ms ? 0 : VK_IMAGE_USAGE_STORAGE_BIT),
                            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED};
    VmaAllocationCreateInfo ia = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
    if (vmaCreateImage(c->vma, &ii, &ia, image, alloc, NULL) != VK_SUCCESS) rt_fatal("vk: stand-in image %d failed", i);
    VkImageViewCreateInfo vi = {.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, .image = *image,
                                .viewType = dinfo[i].vt, .format = fmt,
                                .subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, dinfo[i].layers}};
    if (vkCreateImageView(c->device, &vi, NULL, view) != VK_SUCCESS) rt_fatal("vk: stand-in view failed");
    *sview = *view;
    if (!ms && (dinfo[i].vt == VK_IMAGE_VIEW_TYPE_CUBE || dinfo[i].vt == VK_IMAGE_VIEW_TYPE_CUBE_ARRAY)) {
        vi.viewType = VK_IMAGE_VIEW_TYPE_2D_ARRAY;
        if (vkCreateImageView(c->device, &vi, NULL, sview) != VK_SUCCESS) rt_fatal("vk: stand-in view failed");
    }
    VkImageMemoryBarrier2 bar = {.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2,
                                 .dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                                 .dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT,
                                 .oldLayout = VK_IMAGE_LAYOUT_UNDEFINED, .newLayout = VK_IMAGE_LAYOUT_GENERAL,
                                 .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                                 .image = *image, .subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, dinfo[i].layers}};
    VkCommandBuffer cb = vk_upload_begin();
    VkDependencyInfo di = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .imageMemoryBarrierCount = 1, .pImageMemoryBarriers = &bar};
    vkCmdPipelineBarrier2(cb, &di);
    vk_upload_end();
}

// Storage image stand-ins in the format a shader declares (GfxShaderRes.format: Ryujinx TextureFormat order); Vulkan wants
// the view format to match the declaration. Created on first use.
static const VkFormat tex_format[40] = {
    VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_R8_UNORM, VK_FORMAT_R8_SNORM, VK_FORMAT_R8_UINT, VK_FORMAT_R8_SINT,
    VK_FORMAT_R16_SFLOAT, VK_FORMAT_R16_UNORM, VK_FORMAT_R16_SNORM, VK_FORMAT_R16_UINT, VK_FORMAT_R16_SINT,
    VK_FORMAT_R32_SFLOAT, VK_FORMAT_R32_UINT, VK_FORMAT_R32_SINT, VK_FORMAT_R8G8_UNORM, VK_FORMAT_R8G8_SNORM,
    VK_FORMAT_R8G8_UINT, VK_FORMAT_R8G8_SINT, VK_FORMAT_R16G16_SFLOAT, VK_FORMAT_R16G16_UNORM, VK_FORMAT_R16G16_SNORM,
    VK_FORMAT_R16G16_UINT, VK_FORMAT_R16G16_SINT, VK_FORMAT_R32G32_SFLOAT, VK_FORMAT_R32G32_UINT, VK_FORMAT_R32G32_SINT,
    VK_FORMAT_R8G8B8A8_UNORM, VK_FORMAT_R8G8B8A8_SNORM, VK_FORMAT_R8G8B8A8_UINT, VK_FORMAT_R8G8B8A8_SINT,
    VK_FORMAT_R16G16B16A16_SFLOAT, VK_FORMAT_R16G16B16A16_UNORM, VK_FORMAT_R16G16B16A16_SNORM, VK_FORMAT_R16G16B16A16_UINT,
    VK_FORMAT_R16G16B16A16_SINT, VK_FORMAT_R32G32B32A32_SFLOAT, VK_FORMAT_R32G32B32A32_UINT, VK_FORMAT_R32G32B32A32_SINT,
    VK_FORMAT_A2B10G10R10_UNORM_PACK32, VK_FORMAT_A2B10G10R10_UINT_PACK32, VK_FORMAT_B10G11R11_UFLOAT_PACK32};
static struct { int used, di; VkFormat fmt; VkImage image; VmaAllocation alloc; VkImageView view, sview; } SD[48];

static VkImageView storage_dummy(int di, int code) {
    VkFormat fmt = code > 0 && code < 40 ? tex_format[code] : VK_FORMAT_R8G8B8A8_UNORM;
    if (fmt == VK_FORMAT_R8G8B8A8_UNORM || dinfo[di].s != VK_SAMPLE_COUNT_1_BIT) return Z.img[di].sview;
    for (int i = 0; i < 48; i++) {
        if (!SD[i].used) {
            SD[i].used = 1, SD[i].di = di, SD[i].fmt = fmt;
            make_dummy(di, fmt, &SD[i].image, &SD[i].alloc, &SD[i].view, &SD[i].sview);
            return SD[i].sview;
        }
        if (SD[i].di == di && SD[i].fmt == fmt) return SD[i].sview;
    }
    return Z.img[di].sview;
}

static void dummies_init(void) {
    if (Z.ready) return;
    VkCtx *c = vk_ctx();
    VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = ZERO_BYTES,
                             .usage = VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT | VK_BUFFER_USAGE_STORAGE_BUFFER_BIT |
                                      VK_BUFFER_USAGE_VERTEX_BUFFER_BIT | VK_BUFFER_USAGE_INDEX_BUFFER_BIT |
                                      VK_BUFFER_USAGE_UNIFORM_TEXEL_BUFFER_BIT | VK_BUFFER_USAGE_STORAGE_TEXEL_BUFFER_BIT};
    VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_HOST,
                                  .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT};
    VmaAllocationInfo info;
    if (vmaCreateBuffer(c->vma, &bi, &ai, &Z.zbuf, &Z.zalloc, &info) != VK_SUCCESS) rt_fatal("vk: zero buffer failed");
    memset(info.pMappedData, 0, ZERO_BYTES);
    VkBufferViewCreateInfo bv = {.sType = VK_STRUCTURE_TYPE_BUFFER_VIEW_CREATE_INFO, .buffer = Z.zbuf,
                                 .format = VK_FORMAT_R32G32B32A32_SFLOAT, .range = ZERO_BYTES};
    if (vkCreateBufferView(c->device, &bv, NULL, &Z.zview) != VK_SUCCESS) rt_fatal("vk: zero buffer view failed");
    samp_par sp;
    memset(&sp, 0, sizeof sp);
    sp.lod_max = 1000.0f;
    Z.samp = vk_sampler_for(&sp);
    sp.cmp_mode = 1, sp.cmp_func = NVN_DEPTH_FUNC_ALWAYS;
    Z.samp_shadow = vk_sampler_for(&sp);

    for (int i = 0; i < DV_COUNT; i++)
        make_dummy(i, VK_FORMAT_R8G8B8A8_UNORM, &Z.img[i].image, &Z.img[i].alloc, &Z.img[i].view, &Z.img[i].sview);
    Z.ready = 1;
}

// Releases the stand-ins. The device must be idle; the game path leaves them to process exit like the pipelines.
static void pal_shutdown(void);
void vk_exec_draw_shutdown(void) {
    pal_shutdown();
    vk_mvprev_shutdown();
    if (!Z.ready) return;
    VkCtx *c = vk_ctx();
    for (int i = 0; i < DV_COUNT; i++) {
        if (Z.img[i].sview != Z.img[i].view) vkDestroyImageView(c->device, Z.img[i].sview, NULL);
        vkDestroyImageView(c->device, Z.img[i].view, NULL);
        vmaDestroyImage(c->vma, Z.img[i].image, Z.img[i].alloc);
    }
    for (int i = 0; i < 48 && SD[i].used; i++) {
        if (SD[i].sview != SD[i].view) vkDestroyImageView(c->device, SD[i].sview, NULL);
        vkDestroyImageView(c->device, SD[i].view, NULL);
        vmaDestroyImage(c->vma, SD[i].image, SD[i].alloc);
    }
    memset(SD, 0, sizeof SD);
    nvn_hm_clear(&rs_lists, free);
    rs_last = NULL, rs_last_l = NULL;
    for (int i = 0; i < nspare_pool; i++) vkDestroyDescriptorPool(c->device, spare_pool[i], NULL);
    for (int i = 0; i < nspare_chunk; i++) vmaDestroyBuffer(c->vma, spare_chunk[i].buf, spare_chunk[i].alloc);
    nspare_pool = nspare_chunk = 0;
    vk_usnap_shutdown();
    vkDestroyBufferView(c->device, Z.zview, NULL);
    vmaDestroyBuffer(c->vma, Z.zbuf, Z.zalloc);
    memset(&Z, 0, sizeof Z);
}

// ---- resource types

static VkImageViewType res_view_type(uint16_t t) {
    int arr = t & 0x100;
    switch (t & 0xff) {
    case 1: return arr ? VK_IMAGE_VIEW_TYPE_1D_ARRAY : VK_IMAGE_VIEW_TYPE_1D;
    case 4: return VK_IMAGE_VIEW_TYPE_3D;
    case 5: return arr ? VK_IMAGE_VIEW_TYPE_CUBE_ARRAY : VK_IMAGE_VIEW_TYPE_CUBE;
    default: return arr ? VK_IMAGE_VIEW_TYPE_2D_ARRAY : VK_IMAGE_VIEW_TYPE_2D;
    }
}

static int dummy_index(VkImageViewType vt, int ms) {
    switch (vt) {
    case VK_IMAGE_VIEW_TYPE_1D: return DV_1D;
    case VK_IMAGE_VIEW_TYPE_1D_ARRAY: return DV_1D_ARRAY;
    case VK_IMAGE_VIEW_TYPE_3D: return DV_3D;
    case VK_IMAGE_VIEW_TYPE_CUBE: return DV_CUBE;
    case VK_IMAGE_VIEW_TYPE_CUBE_ARRAY: return DV_CUBE_ARRAY;
    case VK_IMAGE_VIEW_TYPE_2D_ARRAY: return ms ? DV_2D_MS_ARRAY : DV_2D_ARRAY;
    default: return ms ? DV_2D_MS : DV_2D;
    }
}

// GFX_TEX_* of a bound texture slot (the translator's tex_type / img_type answers).
static int gfx_type_of(const VkTexImage *img, const view_t *v, int hv) {
    if (hv && v->set_target) return vk_pipeline_tex_type(v->target);
    int ms = img->samples > 1;
    switch (img->view_type) {
    case VK_IMAGE_VIEW_TYPE_1D: return GFX_TEX_1D;
    case VK_IMAGE_VIEW_TYPE_1D_ARRAY: return GFX_TEX_1D_ARRAY;
    case VK_IMAGE_VIEW_TYPE_2D_ARRAY: return ms ? GFX_TEX_2D_MS_ARRAY : GFX_TEX_2D_ARRAY;
    case VK_IMAGE_VIEW_TYPE_3D: return GFX_TEX_3D;
    case VK_IMAGE_VIEW_TYPE_CUBE: return GFX_TEX_CUBE;
    case VK_IMAGE_VIEW_TYPE_CUBE_ARRAY: return GFX_TEX_CUBE_ARRAY;
    default: return ms ? GFX_TEX_2D_MS : GFX_TEX_2D;
    }
}

static VkComponentSwizzle swz_of(uint8_t s) {
    switch (s) {
    case NVN_TEXTURE_SWIZZLE_ZERO: return VK_COMPONENT_SWIZZLE_ZERO;
    case NVN_TEXTURE_SWIZZLE_ONE: return VK_COMPONENT_SWIZZLE_ONE;
    case NVN_TEXTURE_SWIZZLE_R: return VK_COMPONENT_SWIZZLE_R;
    case NVN_TEXTURE_SWIZZLE_G: return VK_COMPONENT_SWIZZLE_G;
    case NVN_TEXTURE_SWIZZLE_B: return VK_COMPONENT_SWIZZLE_B;
    default: return VK_COMPONENT_SWIZZLE_A;
    }
}

// A view in STENCIL mode samples the stencil plane (TextureViewSetDepthStencilMode); otherwise depth wins. The
// translator declares every sampled image float and the shader takes the raw bits, as for integer formats (nxnative
// nvn_mtl.m).
VkImageAspectFlags vk_exec_view_aspect(const VkTexImage *img, const view_t *v, int hv) {
    if (hv && v->set_dsmode && v->dsmode == NVN_TEXTURE_DEPTH_STENCIL_MODE_STENCIL && (img->aspect & VK_IMAGE_ASPECT_STENCIL_BIT))
        return VK_IMAGE_ASPECT_STENCIL_BIT;
    return img->aspect & VK_IMAGE_ASPECT_DEPTH_BIT     ? VK_IMAGE_ASPECT_DEPTH_BIT
           : img->aspect & VK_IMAGE_ASPECT_STENCIL_BIT ? VK_IMAGE_ASPECT_STENCIL_BIT
                                                       : VK_IMAGE_ASPECT_COLOR_BIT;
}

// Image views of registered textures, kept for their image's lifetime: made per command buffer they were created again
// every frame (vkCreateImageView took about 8% of the fight replay on the 7900X). Used under the texture lock, as
// vk_exec_image_gone is (destroy_tex), which hands the views of a destroyed image to the deferred release with it.
typedef struct ViewNode { struct ViewNode *next; ViewKey k; VkImageView view; } ViewNode;
static nvn_hmap view_of;                 // ViewKey -> VkImageView
static nvn_hmap views_by_image;          // VkImage -> its first ViewNode

// An image view of a registered texture for a shader resource of type `rtype` (GfxShaderRes.type); VK_NULL_HANDLE when
// the image cannot serve it (the caller binds a stand-in). Texture lock held.
static VkImageView get_view(VkExec *ex, const VkTexImage *img, const view_t *v, int hv, uint16_t rtype, int storage) {
    VkImageViewType vt = res_view_type(rtype);
    int ms = (rtype & 0x200) != 0;
    if ((img->samples > 1) != ms || (storage && ms)) return VK_NULL_HANDLE;
    if (storage && !(img->usage & VK_IMAGE_USAGE_STORAGE_BIT)) return VK_NULL_HANDLE;
    int cube = vt == VK_IMAGE_VIEW_TYPE_CUBE || vt == VK_IMAGE_VIEW_TYPE_CUBE_ARRAY;
    int ok = 0;
    switch (vt) {
    case VK_IMAGE_VIEW_TYPE_1D:
    case VK_IMAGE_VIEW_TYPE_1D_ARRAY: ok = img->type == VK_IMAGE_TYPE_1D; break;
    case VK_IMAGE_VIEW_TYPE_3D: ok = img->type == VK_IMAGE_TYPE_3D; break;
    case VK_IMAGE_VIEW_TYPE_CUBE:
    case VK_IMAGE_VIEW_TYPE_CUBE_ARRAY:
        ok = img->type == VK_IMAGE_TYPE_2D && (img->view_type == VK_IMAGE_VIEW_TYPE_CUBE || img->view_type == VK_IMAGE_VIEW_TYPE_CUBE_ARRAY);
        break;
    default: ok = img->type == VK_IMAGE_TYPE_2D; break;
    }
    if (!ok) return VK_NULL_HANDLE;
    uint32_t l0 = hv && v->set_levels ? v->base_level : 0;
    if (l0 >= img->levels) return VK_NULL_HANDLE;
    uint32_t nl = hv && v->set_levels && v->nlevels ? v->nlevels : img->levels - l0;
    if (l0 + nl > img->levels) nl = img->levels - l0;
    if (storage) nl = 1;
    uint32_t y0 = 0, ny = 1;
    if (vt != VK_IMAGE_VIEW_TYPE_3D) {
        y0 = hv && v->set_layers ? v->min_layer : 0;
        if (y0 >= img->layers) return VK_NULL_HANDLE;
        uint32_t rest = hv && v->set_layers && v->nlayers ? v->nlayers : img->layers - y0;
        if (y0 + rest > img->layers) rest = img->layers - y0;
        if (vt == VK_IMAGE_VIEW_TYPE_1D || vt == VK_IMAGE_VIEW_TYPE_2D) ny = 1;
        else if (vt == VK_IMAGE_VIEW_TYPE_CUBE) ny = 6;
        else if (vt == VK_IMAGE_VIEW_TYPE_CUBE_ARRAY) ny = rest / 6 * 6;
        else ny = rest;
        if (!ny || y0 + ny > img->layers) return VK_NULL_HANDLE;
    }
    if (storage && cube) vt = VK_IMAGE_VIEW_TYPE_2D_ARRAY;
    uint32_t aspect = vk_exec_view_aspect(img, v, hv);
    uint8_t sw[4] = {NVN_TEXTURE_SWIZZLE_R, NVN_TEXTURE_SWIZZLE_G, NVN_TEXTURE_SWIZZLE_B, NVN_TEXTURE_SWIZZLE_A};
    if (!storage) {   // MNG nvn_mtl.m tex_swizzle_sel: view selectors replace the texture's, then the format remap
        memcpy(sw, hv && v->set_swizzle ? v->swz : img->swz, 4);
        if (img->alpha_one || img->chan[0])
            for (int i = 0; i < 4; i++) {
                if (img->alpha_one && sw[i] == NVN_TEXTURE_SWIZZLE_A) sw[i] = NVN_TEXTURE_SWIZZLE_ONE;
                else if (img->chan[0] && sw[i] >= NVN_TEXTURE_SWIZZLE_R && sw[i] <= NVN_TEXTURE_SWIZZLE_A)
                    sw[i] = img->chan[sw[i] - NVN_TEXTURE_SWIZZLE_R];
            }
    }
    uint32_t swz = (uint32_t)sw[0] | (uint32_t)sw[1] << 8 | (uint32_t)sw[2] << 16 | (uint32_t)sw[3] << 24;
    ViewKey k = {img->image, img->format, vt, aspect, l0, nl, y0, ny, swz};
    if (!view_of.klen) nvn_hm_init(&view_of, sizeof(ViewKey)), nvn_hm_init(&views_by_image, sizeof(VkImage));
    VkImageView found = (VkImageView)nvn_hm_get(&view_of, &k);
    if (found) return found;
    VkImageViewCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, .image = img->image, .viewType = vt,
                                .format = img->format,
                                .components = {swz_of(sw[0]), swz_of(sw[1]), swz_of(sw[2]), swz_of(sw[3])},
                                .subresourceRange = {aspect, l0, nl, y0, ny}};
    VkImageViewUsageCreateInfo use = {.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_USAGE_CREATE_INFO,
                                      .usage = VK_IMAGE_USAGE_SAMPLED_BIT};
    if (img->block_views) ci.pNext = &use;   // the image's COLOR_ATTACHMENT usage is its block views' (vk_texture.c)
    VkImageView view;
    if (vkCreateImageView(vk_ctx()->device, &ci, NULL, &view) != VK_SUCCESS) return VK_NULL_HANDLE;
    ViewNode *n = malloc(sizeof *n);
    if (!n) rt_fatal("vk: out of memory");
    *n = (ViewNode){nvn_hm_get(&views_by_image, &img->image), k, view};
    nvn_hm_put(&views_by_image, &img->image, n);
    nvn_hm_put(&view_of, &k, (void *)view);
    return view;
}

// An attachment view of a registered texture, kept with its sampled views for the image's lifetime: made per command
// buffer, every render target's views were created again each frame (vkCreateImageView under vk_exec_pass_begin, 2%
// of the fight replay on the 7900X). Attachment keys carry a swizzle word no sampled key has (those hold four NVN
// selectors, each below 8). The texture lock guards the tables, as for get_view; vk_exec_pass_begin may already hold it.
VkImageView vk_exec_target_view(const VkTexImage *img, VkFormat format, VkImageViewType type, uint32_t aspect,
                                uint32_t level, uint32_t base, uint32_t layers, int blocks) {
    ViewKey k = {img->image, format, type, aspect, level, 1, base, layers, blocks ? 0xfffffffeu : 0xffffffffu};
    vk_texture_lock();
    if (!view_of.klen) nvn_hm_init(&view_of, sizeof(ViewKey)), nvn_hm_init(&views_by_image, sizeof(VkImage));
    VkImageView view = (VkImageView)nvn_hm_get(&view_of, &k);
    if (!view) {
        VkImageViewCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, .image = img->image,
                                    .viewType = type, .format = format, .subresourceRange = {aspect, level, 1, base, layers}};
        VkImageViewUsageCreateInfo use = {.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_USAGE_CREATE_INFO,
                                          .usage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT};
        if (blocks) ci.pNext = &use;   // not the BC image's sampling and transfer usages
        if (vkCreateImageView(vk_ctx()->device, &ci, NULL, &view) != VK_SUCCESS)
            rt_fatal("vk: render target view (format %d) could not be created", (int)format);
        ViewNode *n = malloc(sizeof *n);
        if (!n) rt_fatal("vk: out of memory");
        *n = (ViewNode){nvn_hm_get(&views_by_image, &img->image), k, view};
        nvn_hm_put(&views_by_image, &img->image, n);
        nvn_hm_put(&view_of, &k, (void *)view);
    }
    vk_texture_unlock();
    return view;
}

void vk_exec_image_gone(VkImage image) {
    vk_exec_bc_gone(image);
    vk_hdr_image_gone(image);
    if (!views_by_image.klen) return;
    for (ViewNode *n = nvn_hm_del(&views_by_image, &image), *next; n; n = next) {
        next = n->next;
        nvn_hm_del(&view_of, &n->k);
        vk_defer_view(n->view);
        free(n);
    }
}

// ---- program to shaders

// (program, stage, answers) -> shader, 4-way set-associative, most recently used first. A miss costs a SHA-256 of the
// whole shader code (gfx_shader.c req_init), slow on CPUs without SHA instructions: a field frame looks up ~3000 and
// the 2048-slot direct-mapped table this replaced missed 3% of them on conflicts.
#define SHADER_SETS 2048
#define SHADER_WAYS 4
typedef struct { uint64_t serial; int stage; int used; GfxShaderAnswers a; const GfxShader *s; } ShaderEnt;
static ShaderEnt shader_tab[SHADER_SETS][SHADER_WAYS];

static int find_stage_scan(const prog_t *p, int nvn_stage, const uint8_t **ctl, const uint8_t **code, uint32_t *len) {
    for (uint32_t i = 0; i < p->nstage && i < 6; i++) {
        const uint8_t *c = p->sd[i].control;
        if (!c || !p->sd[i].data) continue;
        uint32_t st;
        memcpy(&st, c + 0x714, 4);
        if ((int)st != nvn_stage) continue;
        memcpy(len, c + 0x704, 4);
        *ctl = c, *code = (const uint8_t *)(uintptr_t)p->sd[i].data;
        return 1;
    }
    return 0;
}

// Which shader of a program serves each NVN stage, and its code length, per program serial (new at every
// nvnProgramSetShaders): the scan reads two words of every stage's control block, cold guest cache lines, and runs
// several times a draw. Direct-mapped; a collision only scans again.
#define STAGEM_N 512
static struct { uint64_t serial; int8_t idx[6]; uint32_t len[6]; } stagem[STAGEM_N];

static int find_stage(const prog_t *p, int nvn_stage, const uint8_t **ctl, const uint8_t **code, uint32_t *len) {
    if (!p->serial || (unsigned)nvn_stage >= 6) return find_stage_scan(p, nvn_stage, ctl, code, len);
    typeof(stagem[0]) *m = &stagem[p->serial * 0x9E3779B97F4A7C15ull >> 55];
    if (m->serial != p->serial) {
        m->serial = p->serial;
        memset(m->idx, -1, sizeof m->idx);
        for (uint32_t i = 0; i < p->nstage && i < 6; i++) {
            const uint8_t *c = p->sd[i].control;
            if (!c || !p->sd[i].data) continue;
            uint32_t st;
            memcpy(&st, c + 0x714, 4);
            if (st < 6 && m->idx[st] < 0) m->idx[st] = (int8_t)i, memcpy(&m->len[st], c + 0x704, 4);
        }
    }
    int i = m->idx[nvn_stage];
    if (i < 0) return 0;
    *ctl = p->sd[i].control, *code = (const uint8_t *)(uintptr_t)p->sd[i].data, *len = m->len[nvn_stage];
    return 1;
}

// Texture and image types of a stage's first 32 slots, each kept with the handle and the generation and slot token it
// was looked up under: a slot is looked up again, a hash probe, only when the handle changed or its slot may resolve
// otherwise (slot_still).
static struct { uint64_t tex[32], img[32], ttok[32], itok[32]; uint32_t tgen[32], igen[32]; uint8_t tt[32], it[32]; } AC[6];

// vk_texture_slot_token of the slot a texture or image handle names; an empty handle always resolves to nothing.
static uint64_t token_of(uint64_t h) { return h ? vk_texture_slot_token((int)(h & 0xfffff)) : 1; }

// Whether what handle h resolved to under the global generation *egen and its slot token etok (both read before that
// lookup) still holds at global generation gen: nothing at all changed since, or not its slot (the token, read only when
// the global generation moved, about every 16 draws). A token hit moves *egen to gen.
static int slot_still(uint32_t *egen, uint64_t etok, uint64_t h, uint32_t gen) {
    if (*egen == gen) return 1;
    uint64_t t = token_of(h);
    if (!t || t != etok) return 0;
    *egen = gen;
    return 1;
}
static int shader_memo_on(void);

// The slots of (program, stage) whose types its translation reads (gfx_shader_slot_mask), learned from its first
// shader; ~0u while unknown. The types of other slots select the same shader, so answers_for leaves them zero instead
// of looking up all 64 handles. Direct-mapped by serial and stage; a collision only relearns.
#define SLOTM_N 4096
static struct { uint64_t serial; int st; uint32_t m; } slotm[SLOTM_N];

static uint32_t slotm_idx(uint64_t serial, int st) { return (uint32_t)((serial * 8 + (uint64_t)st) * 0x9E3779B97F4A7C15ull >> 52); }

static uint32_t slot_mask_of(uint64_t serial, int st) {
    const typeof(slotm[0]) *e = &slotm[slotm_idx(serial, st)];
    return serial && e->serial == serial && e->st == st ? e->m : ~0u;
}

static void slot_mask_learn(uint64_t serial, int st, const GfxShader *s) {
    if (!serial || slot_mask_of(serial, st) != ~0u) return;
    slotm[slotm_idx(serial, st)] = (typeof(slotm[0])){serial, st, gfx_shader_slot_mask(s)};
}

static uint8_t type_of_handle(uint64_t h) {   // texture lock held
    view_t v;
    int hv;
    const VkTexImage *img = h ? vk_appendage_texture_locked(h, &v, &hv) : NULL;
    return img ? (uint8_t)gfx_type_of(img, &v, hv) : 0;
}

// The answers of stage st for the slots in mask; the types of other slots stay zero.
static void answers_for(VkExec *ex, int st, const uint8_t *ctl, uint32_t mask, GfxShaderAnswers *a) {
    memset(a, 0, sizeof *a);
    if (st == NVN_STAGE_VS) vk_pipeline_answers(&ex->pipe, a, NULL);
    else if (st == NVN_STAGE_FS) vk_pipeline_answers(&ex->pipe, NULL, a);
    else
        for (int k = 0; k < 3; k++) {
            uint32_t l;
            memcpy(&l, ctl + 0x748 + 4 * k, 4);
            a->local[k] = (uint16_t)(l ? l : 1);
        }
    typeof(AC[0]) *c = &AC[st];
    // The generation and tokens are read before the lookups (one that creates an entry changes them) and unlocked: a
    // registration racing with them is ordered after this draw, and a slot stored under older ones is only looked up
    // again.
    uint32_t gen = vk_texture_slots_gen();
    int locked = 0, check = shader_memo_on() == 2;
    for (uint32_t m = mask; m; m &= m - 1) {
        int slot = __builtin_ctz(m);
        uint64_t h = ex->tex[st][slot], hi = ex->img[st][slot];
        int tmiss = c->tex[slot] != h || !c->ttok[slot] || !slot_still(&c->tgen[slot], c->ttok[slot], h, gen);
        int imiss = c->img[slot] != hi || !c->itok[slot] || !slot_still(&c->igen[slot], c->itok[slot], hi, gen);
        uint64_t tt = tmiss ? token_of(h) : 0, it = imiss ? token_of(hi) : 0;
        if ((tmiss || imiss || check) && !locked) vk_texture_lock(), locked = 1, BS.ac_miss++;
        if (tmiss) c->tt[slot] = type_of_handle(h), c->tex[slot] = h, c->ttok[slot] = tt, c->tgen[slot] = gen;
        if (imiss) c->it[slot] = type_of_handle(hi), c->img[slot] = hi, c->itok[slot] = it, c->igen[slot] = gen;
        if (check && (type_of_handle(h) != c->tt[slot] || type_of_handle(hi) != c->it[slot]))   // XCX_SHADER_MEMO=check
            rt_fatal("vk_exec: kept texture types of stage %d slot %d differ from a lookup", st, slot);
        a->tex_type[slot] = c->tt[slot], a->img_type[slot] = c->it[slot];
    }
    if (locked) vk_texture_unlock();
}

// *present: the program has this stage. Returns NULL when it has not or the translation failed. pending (graphics
// stages, vk_pipeline_async_on): a shader not translated yet is queued and NULL returned with *pending = 1. await: a
// shader queued earlier is waited for (gfx_shader_await) instead.
static int sf_mvprev;   // shader_for asks for the vertex shader's last-frame variant (per-object motion)
static int sf_recipe;

static const GfxShader *shader_for(VkExec *ex, int st, int *present, int *pending, int await) {
    const uint8_t *ctl, *code;
    uint32_t len;
    *present = 0;
    if (pending) *pending = 0;
    if (!ex->prog || !find_stage(ex->prog, st, &ctl, &code, &len)) return NULL;
    *present = 1;
    GfxShaderAnswers a;
    uint64_t serial = ex->prog->serial;
    answers_for(ex, st, ctl, slot_mask_of(serial, st), &a);
    a.mvprev = (uint8_t)(sf_mvprev && st == NVN_STAGE_VS);
    ShaderEnt *set = NULL;
    if (serial) {
        uint64_t h = (serial * 0x9E3779B97F4A7C15ull ^ (uint64_t)st) ^ nvn_hm_hash(&a, sizeof a);   // a is zero-padded
        set = shader_tab[(h ^ h >> 29) & (SHADER_SETS - 1)];
        for (int w = 0; w < SHADER_WAYS && set[w].used; w++) {
            ShaderEnt *e = &set[w];
            if (e->serial != serial || e->stage != st || memcmp(&e->a, &a, sizeof a)) continue;
            if (w) {   // to the front
                ShaderEnt hit = *e;
                memmove(&set[1], &set[0], w * sizeof *set);
                set[0] = hit;
            }
            return set[0].s;
        }
    }
    int gs = st == NVN_STAGE_VS ? GFX_STAGE_VS : st == NVN_STAGE_FS ? GFX_STAGE_FS : GFX_STAGE_CS;
    const GfxShader *s = await ? gfx_shader_await(gs, ctl, code, len, &a)
                       : pending && (vk_pipeline_async_on() || a.mvprev || sf_recipe) ? gfx_shader_get_async(gs, ctl, code, len, &a, pending)
                                                           : gfx_shader_get(gs, ctl, code, len, NULL, &a);
    if (pending && *pending) return NULL;
    if (s) slot_mask_learn(serial, st, s);
    if (!s) warn_once(W_SHADER, "a stage %d shader of program %llu failed to translate: draws with it are skipped", st,
                      (unsigned long long)serial);
    else if (set) {   // in front, the least recently used way drops out
        memmove(&set[1], &set[0], (SHADER_WAYS - 1) * sizeof *set);
        set[0] = (ShaderEnt){.serial = serial, .stage = st, .used = 1, .a = a, .s = s};
    }
    return s;
}

static RtLightingClassScan *lighting_scan;
static unsigned classify_lighting(void *user,const RtLightingScanState *state) {
    VkExec *probe=user;probe->prog=state->program;
    memcpy(probe->tex[NVN_STAGE_FS],state->textures,sizeof state->textures);
    memcpy(probe->img[NVN_STAGE_FS],state->images,sizeof state->images);
    for (unsigned i=0;i<8;i++) {
        const tex_t *target=i<(unsigned)state->targets.n?state->targets.color[i]:NULL;
        probe->pipe.color_fmt[i]=target?(state->targets.has_cview[i] && state->targets.cview[i].set_format?
            state->targets.cview[i].format:target->d.format):0;
    }
    int present=0,pending=0,previous=sf_recipe;sf_recipe=1;
    const GfxShader *shader=shader_for(probe,NVN_STAGE_FS,&present,&pending,0);sf_recipe=previous;
    uint64_t hash=shader?gfx_shader_hash(shader):0;unsigned kind=rt_native_lighting_kind(hash);
    return kind?RT_LIGHT_CLASS_VALID|(rt_native_half_vector(hash)?RT_LIGHT_CLASS_HALF_VECTOR:0)|
        (kind>=3?RT_LIGHT_CLASS_SPECIAL:0):0;
}
void vk_exec_lighting_scan_end(void) { rt_lighting_classes_free(lighting_scan);lighting_scan=NULL; }
void vk_exec_lighting_scan_begin(const VkExec *ex,const uint64_t *handles,int count) {
    vk_exec_lighting_scan_end();if (!cfg_bool("XCX_RT_HYBRID") || !count) return;
    RtLightingScanState state={.program=ex->prog,.targets=ex->rt,.depth=ex->pipe.ds,
        .disabled=ex->render_disabled,.conditional=ex->has_render_cond,.discard=ex->pipe.raster_discard};
    memcpy(state.reference,ex->st_ref,sizeof state.reference);memcpy(state.mask,ex->st_vmask,sizeof state.mask);
    memcpy(state.write_mask,ex->st_wmask,sizeof state.write_mask);
    memcpy(state.textures,ex->tex[NVN_STAGE_FS],sizeof state.textures);memcpy(state.images,ex->img[NVN_STAGE_FS],sizeof state.images);
    VkExec *probe=calloc(1,sizeof *probe);if (!probe) return;
    lighting_scan=rt_lighting_classes_scan(&state,handles,count,classify_lighting,probe);free(probe);
}
const uint32_t *vk_exec_lighting_classes(const VkExec *ex) { return rt_lighting_classes_find(lighting_scan,&ex->rt); }
int vk_exec_lighting_order_matches(const VkExec *ex,const RtLightingDraw *expected,unsigned count) {
    return rt_lighting_order_matches(lighting_scan,&ex->rt,expected,count);
}

// ---- descriptors

static int nvn_stage_of(int gfx_stage) {
    return gfx_stage == GFX_STAGE_VS ? NVN_STAGE_VS : gfx_stage == GFX_STAGE_FS ? NVN_STAGE_FS : NVN_STAGE_CS;
}

static VkDescriptorBufferInfo zero_info(uint64_t max) {
    return (VkDescriptorBufferInfo){Z.zbuf, 0, max < ZERO_BYTES ? max : ZERO_BYTES};
}

// vk_mem_count, also kept per (class, use) while a graphics build runs (RS).
static void count_use(int cls, int use, uint64_t n) {
    vk_mem_count(cls, use, n);
    if (!RS.rec) return;
    for (int i = 0; i < RS.ncnt; i++)
        if (RS.cnt[i].cls == cls && RS.cnt[i].use == use) {
            RS.cnt[i].bytes += n;
            return;
        }
    if (RS.ncnt < (int)(sizeof RS.cnt / sizeof RS.cnt[0])) RS.cnt[RS.ncnt++] = (RsCount){cls, use, n};
    else RS.cnt_over = 1;
}

// A buffer descriptor for [addr, addr+size) of guest memory: its backing (a pool's VRAM mirror when it has one) when
// aligned, a copy in transient memory when the backing is host memory with an unaligned offset. 0 when neither works.
// written: the shader stores into it (a mirror's range goes back to guest memory at the end of the submission).
static int bind_range(VkExec *ex, uint64_t addr, uint64_t size, uint64_t align, uint64_t max, int use, int written,
                      VkDescriptorBufferInfo *out) {
    VkMemSpan sp;
    if (!addr || !vk_mem_resolve(addr, 1, &sp)) return 0;
    uint64_t n = size && size < sp.avail ? size : sp.avail;
    if (n > max) n = max;
    if (!n) return 0;
    if (sp.offset % align == 0) {
        VK_MEM_USE(sp);
        *out = (VkDescriptorBufferInfo){sp.buffer, sp.offset, n};
        if (written) vk_mem_gpu_wrote(&sp, n), vk_usnap_drop(addr, n);
        count_use(sp.cls, use, n);
        VK_MEM_BOUND(sp);
        return 1;
    }
    if (sp.alloc) return 0;
    VkBuffer b;
    VkDeviceSize o;
    RS.volatile_ = 1;
    memcpy(scratch(ex, n, &b, &o), (const void *)(uintptr_t)addr, n);
    vk_mem_count(sp.cls, VK_MUSE_CPU_READ, n);
    vk_mem_count(VK_MCLS_SCRATCH, use, n);
    *out = (VkDescriptorBufferInfo){b, o, n};
    return 1;
}

static void c0_table(uint8_t *at, const p_bind_buf b[16]) {
    for (int r = 0; r < 16; r++) {
        uint64_t a = b[r].addr;
        uint32_t n = (uint32_t)b[r].size;
        memcpy(at + 16 * r, &a, 8);
        memcpy(at + 16 * r + 8, &n, 4);
    }
}

// The driver constant bank c0 as GLSLC-compiled shaders read it. Storage-buffer tables {u64 address, u32 size} every
// 16 bytes at 0x110 (vertex), 0x510 (fragment), 0x310 (compute): Ryujinx's GlobalToStorage fallback loads each
// candidate base from here and compares the global pointer against it. Compute: dispatch size at 0x200, the uniform
// buffer table at 0x210 + 16 r. Graphics: the largest point size (Maxwell's limit, GLSLC clamps gl_PointSize to it) at
// 0x610, the base instance at 0x644. Other stages: zeros. Unbound slots read zero, since the replay keeps them zero.
// Layout: nxnative dm/gfx/nvn/nvn_mtl.m (MIT).
void vk_c0_fill(uint8_t bank[VK_C0_BYTES], int stage, const p_bind_buf ssbo[16], const p_bind_buf ubo[16],
                const uint32_t dispatch[3], uint32_t base_instance) {
    memset(bank, 0, VK_C0_BYTES);
    int base = stage == NVN_STAGE_VS ? 0x110 : stage == NVN_STAGE_FS ? 0x510 : stage == NVN_STAGE_CS ? 0x310 : -1;
    if (base < 0) return;
    c0_table(bank + base, ssbo);
    if (stage == NVN_STAGE_CS) {
        memcpy(bank + 0x200, dispatch, 12);
        c0_table(bank + 0x210, ubo);
        return;
    }
    const float max_point = 2047.0f;
    memcpy(bank + 0x610, &max_point, 4);
    memcpy(bank + 0x644, &base_instance, 4);
}

static int c0_on(void) {   // XCX_FIX_C0=0: c0 reads zeros instead of the driver constants
    static int on = -1;
    if (on < 0) {
        on = cfg_bool("XCX_FIX_C0");
    }
    return on;
}

// c0 from replay scratch; a bank equal to the stage's previous one reuses its range, so it costs no copy.
static VkDescriptorBufferInfo c0_info(VkExec *ex, int st) {
    int k = st == NVN_STAGE_VS ? 0 : st == NVN_STAGE_FS ? 1 : 2;
    // vk_c0_fill reads the storage slots, and the uniform slots and dispatch size for compute or the base instance for
    // graphics: equal inputs give the same bank, so neither the fill nor the 2 KiB compare is needed.
    typeof(B.c0_in[0]) in;
    memset(&in, 0, sizeof in);
    memcpy(in.ssbo, ex->ssbo[st], sizeof in.ssbo);
    if (st == NVN_STAGE_CS) memcpy(in.ubo, ex->ubo[st], sizeof in.ubo), memcpy(in.dim, c0_dim, sizeof in.dim);
    else in.binst = c0_binst;
    if (B.c0_valid[k] && !memcmp(&in, &B.c0_in[k], sizeof in))
        return (VkDescriptorBufferInfo){B.c0_buf[k], B.c0_off[k], VK_C0_BYTES};
    B.c0_in[k] = in;
    uint8_t tmp[VK_C0_BYTES];
    vk_c0_fill(tmp, st, ex->ssbo[st], ex->ubo[st], c0_dim, c0_binst);
    if (!B.c0_valid[k] || memcmp(tmp, B.c0[k], VK_C0_BYTES)) {
        memcpy(scratch(ex, VK_C0_BYTES, &B.c0_buf[k], &B.c0_off[k]), tmp, VK_C0_BYTES);
        memcpy(B.c0[k], tmp, VK_C0_BYTES);
        B.c0_valid[k] = 1;
    }
    return (VkDescriptorBufferInfo){B.c0_buf[k], B.c0_off[k], VK_C0_BYTES};
}

// The buffer range limits, read once: the device's properties are a cold cache line on every binding of every draw.
static struct { uint64_t ubo_max, ubo_align, sbo_max, sbo_align; } LIM;

static void limits_init(void) {
    const VkPhysicalDeviceLimits *l = &vk_ctx()->props.limits;
    LIM.ubo_align = l->minUniformBufferOffsetAlignment, LIM.sbo_max = l->maxStorageBufferRange;
    LIM.sbo_align = l->minStorageBufferOffsetAlignment;
    __atomic_store_n(&LIM.ubo_max, l->maxUniformBufferRange, __ATOMIC_RELEASE);
}

// Per-object motion (section at the end): while it records a draw again, these replace the uniform bindings of the
// vertex stage's slots 18-20 (last frame's camera, bones and place) and the fragment stage's slot 3 (its parameters).
static int mo_ovr_on;
static VkDescriptorBufferInfo mo_ovr[2][32];   // [vertex, fragment][slot]; buffer 0: not replaced

static VkDescriptorBufferInfo private_buffer_info(VkExec *ex,const p_rt_bind_bytes *p,uint64_t lead,uint64_t maximum) {
    if (!p || !p->binding.size || lead>=maximum) return zero_info(maximum);
    uint64_t size=p->binding.size;
    if (size>maximum-lead) size=maximum-lead;
    VkDescriptorBufferInfo out={.range=size+lead};
    uint8_t *data=scratch(ex,out.range,&out.buffer,&out.offset);
    memset(data,0,(size_t)lead);memcpy(data+lead,p->data,(size_t)size);
    return out;
}
// The effects' vertex shaders (particles, the hologram rings and panels over items, the markers over NPCs) place a
// camera-facing quad by adding its corners to the projected centre in clip space, scaled by the compiler constants
// c1[0].x and c1[0].y: 1/1280 and 1/720, so a corner offset counts in pixels of a 1280x720 frame. Those are baked into the
// shader for 16:9, and on a wider frame each quad came out wider by the frame's ratio over 16:9: round rings drew as
// ovals and the text panels stretched (#275). The copy bound here keeps c1[0].y and scales c1[0].x by 16:9 over the
// frame's ratio, so a corner is as many pixels across as up, as at 16:9. The shaders are known by their first three
// constants, these two and 0.001 (a depth clamp); at 16:9 or narrower they keep their own.
static int fx_c1_info(VkExec *ex, const uint8_t *c1, uint32_t n, VkDescriptorBufferInfo *out) {
    static const uint32_t sig[3] = {0x3a4ccccd, 0x3ab60b61, 0x3a83126f};   // 1/1280, 1/720, 0.001
    if (n < sizeof sig || n > 0x1000 || memcmp(c1, sig, sizeof sig)) return 0;
    unsigned o[2], scene[2];
    res_sizes(o, scene);
    float k = 16.0f / 9 * (float)o[1] / (float)o[0];
    if (!(k < 1)) return 0;
    if (B.fx_c1 != c1) {
        uint8_t *p = scratch(ex, n, &B.fx_buf, &B.fx_off);
        memcpy(p, c1, n);
        float x;
        memcpy(&x, c1, 4), x *= k, memcpy(p, &x, 4);
        B.fx_c1 = c1;
    }
    *out = (VkDescriptorBufferInfo){B.fx_buf, B.fx_off, n};
    return 1;
}

static VkDescriptorBufferInfo ubo_info(VkExec *ex, int st, int slot) {
    if (mo_ovr_on && (st == NVN_STAGE_VS || st == NVN_STAGE_FS) && slot >= 0 && slot < 32 && mo_ovr[st][slot].buffer)
        return mo_ovr[st][slot];
    if (!__atomic_load_n(&LIM.ubo_max, __ATOMIC_ACQUIRE)) limits_init();
    uint64_t max = LIM.ubo_max, align = LIM.ubo_align;
    VkDescriptorBufferInfo bi;
    if (slot == 0 && c0_on()) return c0_info(ex, st);
    if (slot == 1 && ex->prog) {   // compiler constants stored after the shader code
        const uint8_t *ctl, *code;
        uint32_t len, c1;
        if (find_stage(ex->prog, st, &ctl, &code, &len)) {
            memcpy(&c1, ctl + 0x700, 4);
            if (c1 < len && st == NVN_STAGE_VS && fx_c1_info(ex, code + c1, len - c1, &bi)) return bi;
            if (c1 < len && bind_range(ex, (uint64_t)(uintptr_t)code + c1, len - c1, align, max, VK_MUSE_UBO, 0, &bi))
                return bi;
        }
    } else if (slot >= 3 && slot - 3 < 18) {
        const p_bind_buf *b = &ex->ubo[st][slot - 3];
        if (ex->native_recipe && ex->private_ubo[st][slot-3])
            return private_buffer_info(ex,ex->private_ubo[st][slot-3],0,max);
        if (b->size && vk_usnap_find(b->addr, b->size < max ? b->size : max, align, &bi)) {   // as of the submit call
            count_use(VK_MCLS_SCRATCH, VK_MUSE_UBO, bi.range);
            return bi;
        }
        if (bind_range(ex, b->addr, b->size, align, max, VK_MUSE_UBO, 0, &bi)) return bi;
    }
    return zero_info(max);
}

// The NVN slot of a storage binding. Ryujinx numbers a shader's storage buffers in the order it meets them
// (GfxShaderRes.slot); the NVN slot is the entry of the driver constant buffer c0 that holds the buffer's address
// (cbuf_slot 0, handle = word offset): 16-byte entries at byte 0x110 (vertex), 0x510 (fragment) and 0x310 (compute).
// A compute address at c0 0x210..0x30f is uniform block (offset - 0x210) / 16 read as storage: *ubo is set. -1: the
// address is not in c0 (the shader loads it from a user uniform block: ubo_ptr) or the stage has no known table.
// Mapping: MacNativeGames games/totk/tools/totk_xlate/Service.cs:206-222 @ b75be8cf (MIT, Copyright (c) 2026 jhaizhou).
static int ssbo_slot(const GfxShaderRes *r, int st, int *ubo) {
    *ubo = 0;
    if (r->cbuf_slot != 0) return -1;
    int off = r->handle * 4, base = st == NVN_STAGE_VS ? 0x110 : st == NVN_STAGE_FS ? 0x510 : st == NVN_STAGE_CS ? 0x310 : -1;
    if (st == NVN_STAGE_CS && off >= 0x210 && off < 0x310 && (off - 0x210) % 16 == 0) {
        *ubo = 1;
        return (off - 0x210) / 16;
    }
    return base >= 0 && off >= base && off < base + 0x100 && (off - base) % 16 == 0 ? (off - base) / 16 : -1;
}

// 1 when the shader loads the storage buffer's address from a user uniform block (cbuf_slot 3.., NVN uniform slot
// cbuf_slot - 3, byte offset handle * 4). The Depths terrain reads its vertices through one, about 500 draws a frame;
// with a zero buffer they collapse and the ground is missing. MacNativeGames resolves these the same way (NVN_RB_SBUFU,
// games/totk/third_party/d2r_gfx/gfx/nvn/nvn_mtl.m @ b75be8cf).
static int ubo_ptr_res(const GfxShaderRes *r) {
    return r->cbuf_slot >= 3 && r->cbuf_slot - 3 < 18;
}

// The inline uniform updates of the submission being replayed, newest last (a ring of UPD_N). op_update_ub writes them
// into the buffer's GPU copy; guest memory gets them only from the write-back when the submission ends. The terrain
// rewrites its pointer block this way before every draw, all at one address, so ubo_ptr reads the latest update that
// covers the pointer, else memory. Payloads stay in the recorded command buffer for the whole replay.
#define UPD_N 4096
static struct {
    uint64_t fence;                      // the submission the entries belong to
    uint32_t n;                          // updates noted in it
    struct { uint64_t lo, hi; const uint8_t *data; } u[UPD_N];
} UPD;

static void upd_note(const VkExec *ex, const p_update_ub *u) {
    if (UPD.fence != ex->fence) UPD.fence = ex->fence, UPD.n = 0;
    UPD.u[UPD.n++ % UPD_N] = (typeof(UPD.u[0])){u->dst, u->dst + u->size, u->data};
}

// 1 when an update of this submission supplied [a, a+n).
static int upd_read(const VkExec *ex, uint64_t a, void *out, size_t n) {
    if (UPD.fence != ex->fence) return 0;
    for (uint32_t i = UPD.n, end = UPD.n > UPD_N ? UPD.n - UPD_N : 0; i-- > end;) {
        const typeof(UPD.u[0]) *e = &UPD.u[i % UPD_N];
        if (a >= e->hi || a + n <= e->lo) continue;
        if (a < e->lo || a + n > e->hi) return 0;   // partly covered: memory
        memcpy(out, e->data + (a - e->lo), n);
        return 1;
    }
    return 0;
}

// That address as the bound block holds it at this point of the replay; 0 when the block is unbound or too short. The
// block has no size field.
static uint64_t ubo_ptr(const VkExec *ex, int st, const GfxShaderRes *r) {
    const p_bind_buf *u = &ex->ubo[st][r->cbuf_slot - 3];
    uint64_t off = (uint64_t)r->handle * 4, a = 0;
    VkMemSpan sp;
    const p_rt_bind_bytes *p=ex->native_recipe?ex->private_ubo[st][r->cbuf_slot-3]:NULL;
    if (p) {
        if (off<=p->binding.size && 8<=p->binding.size-off) memcpy(&a,p->data+off,8);
        return a;
    }
    if (!u->addr || u->size < off + 8 || upd_read(ex, u->addr + off, &a, 8)) return a;
    if (vk_mem_resolve(u->addr + off, 8, &sp)) memcpy(&a, (const void *)(uintptr_t)(u->addr + off), 8);
    return a;
}

static VkDescriptorBufferInfo ssbo_info(VkExec *ex, int st, const GfxShaderRes *r, int written) {
    if (!__atomic_load_n(&LIM.ubo_max, __ATOMIC_ACQUIRE)) limits_init();
    uint64_t max = LIM.sbo_max, align = LIM.sbo_align;
    VkDescriptorBufferInfo bi;
    int ubo, slot = ssbo_slot(r, st, &ubo);
    p_bind_buf up = {0};
    const p_bind_buf *b = NULL;
    if (slot >= 0 && slot < 16) b = ubo ? &ex->ubo[st][slot] : &ex->ssbo[st][slot];
    else if (ubo_ptr_res(r)) up.addr = ubo_ptr(ex, st, r), b = &up;   // size 0: up to the end of the backing
    if (b) {
        // vk_caps.c: shaders translated for sbuf_align address the buffer from its address rounded down to it.
        uint64_t lead = vk_caps.sbuf_align ? b->addr & (vk_caps.sbuf_align - 1) : 0;
        const p_rt_bind_bytes *p=ex->native_recipe && slot>=0 && slot<16?
            (ubo?ex->private_ubo[st][slot]:ex->private_ssbo[st][slot]):NULL;
        if (p) return written?zero_info(max):private_buffer_info(ex,p,lead,max);
        if (bind_range(ex, b->addr - lead, b->size ? b->size + lead : 0, align, max, ubo ? VK_MUSE_UBO : VK_MUSE_SSBO,
                       written, &bi)) {
            if (written && bi.buffer != VK_NULL_HANDLE) note_written(ex, b->addr - lead, bi.range);
            return bi;
        }
        if (b->addr) warn_once(W_SSBO_ALIGN, "storage buffer %#llx is not backed or not aligned: a zero buffer is bound",
                               (unsigned long long)b->addr);
    } else {
        warn_once(W_SSBO_SLOT, "a storage buffer whose address is at c%d+%#x (stage %d) is not replayed: a zero buffer is bound",
                  r->cbuf_slot, r->handle * 4, st);
    }
    return zero_info(max);
}

// ---- feedback loops (maxwell.md 1.9, vk.h VkCtx.feedback)
// XCX's G-buffer and terrain shaders sample targets of the pass that renders them, at their own pixel, after earlier
// draws of the pass wrote them (albedo, normals, R32F linear depth). Maxwell reads see those writes; in Vulkan the read
// is undefined without a barrier, and on the RX 9070 it showed as dark screen-aligned blocks on the island ground
// and hid Tulin's sage spirit. Before a draw whose fragment shader samples an attachment of
// the open pass that a draw or clear of the pass wrote since the pass began or the last barrier:
// - VK_FEEDBACK_LAYOUT: the image is learned (VkTexImage.fb_learned; it has the feedback usage since its creation), the
//   pass restarts once with it in ATTACHMENT_FEEDBACK_LOOP_OPTIMAL_EXT, and from then on its passes attach it in that
//   layout, its descriptors carry that layout, the draws that sample it use a pipeline with the feedback flag
//   (VkPipeState.feedback) and a by-region barrier precedes such a draw.
// - VK_FEEDBACK_RESTART: the pass ends and restarts behind the full barrier (vk_exec_pass_begin).
static int in_fbl(const VkExec *ex, VkImage img) {
    for (int i = 0; i < ex->nfbl; i++)
        if (ex->fbl_img[i] == img) return 1;
    return 0;
}

// The image and the levels [l0, l1) and layers [a0, a1) a texture's view covers.
typedef struct { VkImage image; uint32_t l0, l1, a0, a1; } SubRange;

static SubRange sub_of(const VkTexImage *img, const view_t *v, int hv) {
    SubRange r = {img->image, 0, img->levels, 0, img->layers};
    if (hv && v->set_levels) r.l0 = v->base_level, r.l1 = v->base_level + (v->nlevels ? v->nlevels : img->levels);
    if (hv && v->set_layers) r.a0 = v->min_layer, r.a1 = v->min_layer + (v->nlayers ? v->nlayers : img->layers);
    return r;
}

// Attachment slots of the open pass (bit 8 depth) whose subresource r covers.
static uint32_t attached_as(const VkExec *ex, const SubRange *r) {
    uint32_t m = 0;
    if (!r->image) return 0;
    for (uint32_t i = 0; i < 9; i++) {
        const VkExecTarget *t = i < 8 ? &ex->color[i] : &ex->depth;
        if ((i < 8 && i >= ex->pass_ncolor) || t->image != r->image) continue;
        if (t->level < r->l0 || t->level >= r->l1) continue;
        if (!t->is3d && (t->base_layer + t->layers <= r->a0 || t->base_layer >= r->a1)) continue;
        m |= 1u << i;
    }
    return m;
}

// XCX_TEX_MEMO (tex_info, feedback_scan): 0 off, 1 on, 2 (=check) computes every hit again and stops on a difference.
static int td_mode(void) {
    static int on = -1;
    if (on < 0) {
        const char *e = cfg_value("XCX_TEX_MEMO");
        on = !strcmp(e, "check") ? 2 : strcmp(e, "0") != 0;
    }
    return on;
}

// The subresource a texture handle samples, per handle, kept while its slot resolves the same (slot_still): a draw's
// texture bindings change the whole-scan memo below, but the handles they bind were mostly looked up before, in this
// pass or an earlier one. Direct-mapped.
#define FM_N 8192
static struct { uint64_t h, tok; uint32_t gen; SubRange r; } FM[FM_N];

static SubRange sampled_sub(uint64_t h) {   // texture lock held
    view_t v;
    int hv;
    const VkTexImage *img = vk_appendage_texture_locked(h, &v, &hv);
    return img ? sub_of(img, &v, hv) : (SubRange){0};
}

// Attachments of the open pass the fragment shader fs samples; kept while the shader, the texture bindings and the
// pass stay the same.
static uint32_t feedback_scan(VkExec *ex, const GfxShader *fs) {
    if (ex->fb_fs == fs && ex->fb_serial == ex->tex_serial && ex->fb_pass == ex->pass_serial) return ex->fb_sampled;
    const GfxShaderRes *res;
    int n = gfx_shader_resources(fs, GFX_RES_TEX, &res);
    uint32_t m = 0, gen = vk_texture_slots_gen();   // before any lookup
    int memo = td_mode(), locked = 0;
    for (int r = 0; r < n; r++)
        for (int k = 0; k < (res[r].count ? res[r].count : 1); k++) {
            int slot = res[r].slot + k;
            uint64_t h = slot >= 0 && slot < 128 ? ex->tex[NVN_STAGE_FS][slot] : 0;
            if (!h) continue;
            typeof(FM[0]) *f = &FM[(h * 0x9E3779B97F4A7C15ull) >> 51];
            if (memo && f->h == h && slot_still(&f->gen, f->tok, h, gen)) {
                if (memo == 2) {
                    if (!locked) vk_texture_lock(), locked = 1;
                    SubRange c = sampled_sub(h);
                    if (memcmp(&c, &f->r, sizeof c))
                        rt_fatal("vk_exec: feedback memo of handle %#llx differs from a lookup", (unsigned long long)h);
                }
                m |= attached_as(ex, &f->r);
                continue;
            }
            uint64_t tok = token_of(h);   // before the lookup
            if (!locked) vk_texture_lock(), locked = 1;
            SubRange sr = sampled_sub(h);
            m |= attached_as(ex, &sr);
            if (tok) *f = (typeof(*f)){.h = h, .tok = tok, .gen = gen, .r = sr};
            else f->h = 0;
        }
    if (locked) vk_texture_unlock();
    ex->fb_fs = fs, ex->fb_serial = ex->tex_serial, ex->fb_pass = ex->pass_serial, ex->fb_sampled = m;
    return m;
}

// The attachments the draw with state s writes: colour targets with a nonzero effective write mask, depth with depth
// writes or the stencil test on.
static uint32_t feedback_writes(const VkExec *ex, const VkPipeState *s) {
    uint32_t w = 0;
    if (ex->depth.image && ((s->ds.dt && s->ds.dw) || s->ds.st)) w |= 0x100;
    for (uint32_t i = 0; i < ex->pass_ncolor; i++)
        if (ex->color[i].image && vk_pipeline_target_wmask(s, (int)i)) w |= 1u << i;
    return w;
}

// Write after read (XCX_FEEDBACK_WAR, default on): a draw of the open pass sampled an attachment that a later draw or
// clear of the pass writes. Vulkan keeps attachment writes in rasterization order, but not an earlier draw's texture
// reads against them, so without a dependency the write can land before the read and the earlier draw samples the new
// texels. The RX 9070 (RDNA4; AMD's driver and RADV alike) does: grass in the G-buffer pass went black for a frame or
// two while the camera moved (issue 220). The read-after-write barrier alone (feedback_barrier before a draw that
// samples a written attachment) left this order open, and so did the pass restart.
static int war_on(void) {
    static int on = -1;
    if (on < 0) on = rt_knob("FEEDBACK_WAR", "1");
    return on;
}

static void feedback_barrier(VkExec *ex);

// Before a draw or clear that writes the attachments in written: the dependency on the pass's earlier sampled reads.
// In the feedback layout it is feedback_barrier, recorded here when now is set (a clear) or by the caller after the
// draw's resources (returns 1); otherwise the pass restarts behind the full barrier.
static int feedback_war(VkExec *ex, uint32_t written, int now) {
    int mode = vk_ctx()->feedback;
    if (mode == VK_FEEDBACK_OFF || !ex->in_pass || !(written & ex->fb_read) || !war_on()) return 0;
    vk_exec_frame.fb_wars++;
    if (mode != VK_FEEDBACK_LAYOUT) {
        vk_exec_pass_end(ex);
        vk_exec_pass_begin(ex);   // clears fb_read
        vk_exec_frame.fb_restarts++;
        return 0;
    }
    if (now) feedback_barrier(ex);
    return !now;
}

void vk_exec_feedback_war(VkExec *ex, uint32_t written) { feedback_war(ex, written, 1); }

// Before the pipeline lookup of a draw with fragment shader fs: learns and restarts as the mode says. Returns the
// sampled attachments in the feedback layout (the pipeline's feedback flag and feedback_barrier). *read: every
// attachment fs samples (fb_read once the draw is recorded); *war: a write-after-read barrier is due (feedback_war).
static uint32_t feedback_prepare(VkExec *ex, const GfxShader *fs, uint32_t *read, int *war) {
    int mode = vk_ctx()->feedback;
    *read = 0, *war = 0;
    if (mode == VK_FEEDBACK_OFF || !ex->in_pass) return 0;
    if (ex->fb_read) {   // the state as the draw will have it: target_wmask reads the shader's outputs
        VkPipeState t = ex->pipe;
        t.fs = fs;
        *war = feedback_war(ex, feedback_writes(ex, &t), 0);
    }
    if (!fs) return 0;
    uint32_t m = feedback_scan(ex, fs);
    *read = m;
    uint32_t d = m & ex->fb_dirty;
    if (d) vk_exec_frame.fb_draws++;
    if (d & ~(mode == VK_FEEDBACK_LAYOUT ? ex->fbl_mask : 0)) {
        if (mode == VK_FEEDBACK_LAYOUT)
            for (uint32_t i = 0; i < 9; i++) {
                const VkExecTarget *t = i < 8 ? &ex->color[i] : &ex->depth;
                if ((d >> i & 1) && t->img && t->img->fb_usage) ((VkTexImage *)t->img)->fb_learned = 1;
            }
        vk_exec_pass_end(ex);
        vk_exec_pass_begin(ex);   // learned targets now in the feedback layout; the full barrier cleared fb_dirty
        vk_exec_frame.fb_restarts++;
    }
    return mode == VK_FEEDBACK_LAYOUT ? m & ex->fbl_mask : 0;
}

// By-region barrier inside the pass: earlier attachment writes become visible to this draw's fragment shader reads,
// and earlier fragment shader reads finish before the attachment writes of this draw or clear (feedback_war).
static void feedback_barrier(VkExec *ex) {
    const VkPipelineStageFlags2 att = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT |
                                      VK_PIPELINE_STAGE_2_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_2_LATE_FRAGMENT_TESTS_BIT;
    VkMemoryBarrier2 mb = {.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
                           .srcStageMask = att | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
                           .srcAccessMask = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT | VK_ACCESS_2_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT,
                           .dstStageMask = att | VK_PIPELINE_STAGE_2_FRAGMENT_SHADER_BIT,
                           .dstAccessMask = VK_ACCESS_2_SHADER_SAMPLED_READ_BIT};
    VkDependencyInfo di = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .dependencyFlags = VK_DEPENDENCY_BY_REGION_BIT,
                           .memoryBarrierCount = 1, .pMemoryBarriers = &mb};
    vkCmdPipelineBarrier2(ex->cb, &di);
    ex->recorded++;
    ex->fb_dirty = 0;
    ex->fb_read = 0;
    vk_exec_frame.fb_barriers++;
}

// Marks the attachments the draw with state s writes (feedback_writes) and those its fragment shader samples (reads).
static void feedback_written(VkExec *ex, const VkPipeState *s, uint32_t reads) {
    if (vk_ctx()->feedback == VK_FEEDBACK_OFF) return;
    ex->fb_dirty |= feedback_writes(ex, s);
    ex->fb_read |= reads;
}

static void tex_info_full(VkExec *ex, const GfxShaderRes *r, uint64_t h, int storage, int separate,
                          VkDescriptorImageInfo *out, VkImage *image,const VkTexImage **source);

// Sampled-texture descriptors per (handle, resource type, separate), kept while nothing they derive from changed: the
// slot's resolution and texture entry (slot_still) and the samplers (vk_sampler_gen); the layout is set again on every
// hit from the images in the feedback layout (in_fbl of the image kept with it). The first binding of a slot in a submission (vk_texture_epoch) still makes the slot lookup
// for its storage check; a re-upload writes the same image, so the descriptor stays. Draws bind the same textures
// thousands of times a frame (15,000 lookups a frame in the monsters fight); a hit skips the slot lookup, the view key
// with its hash probe and the sampler lookup. Storage images, which note their binding per submission, are
// not kept. Direct-mapped; texture lock held. XCX_TEX_MEMO=0 turns it off; =check computes every hit again and stops
// on a difference.
#define TD_N 8192
static struct {
    uint64_t h, tok;
    uint32_t gen, epoch, sgen;
    uint16_t type;
    uint8_t separate, valid;
    VkImage image;
    VkDescriptorImageInfo out;
} TD[TD_N];

static void tex_info(VkExec *ex, const GfxShaderRes *r, uint64_t h, int storage, int separate, VkDescriptorImageInfo *out,
                     VkImage *image_out) {
    int td_on = td_mode();
    VkImage image, *ip = image_out ? image_out : &image;
    if (!h || storage || !td_on) return tex_info_full(ex, r, h, storage, separate, out, ip, NULL);
    uint32_t gen = vk_texture_slots_gen(), ep = vk_texture_epoch(), sg = vk_sampler_gen();   // before any lookup
    typeof(TD[0]) *m = &TD[(h * 0x9E3779B97F4A7C15ull ^ (uint64_t)r->type << 7 ^ (uint64_t)separate) >> 51];
    if (m->valid && m->h == h && m->type == r->type && m->separate == separate && m->sgen == sg &&
        slot_still(&m->gen, m->tok, h, gen)) {
        if (m->epoch != ep) {   // the slot's first binding in this submission: only its storage check is due
            vk_appendage_texture_locked(h, NULL, NULL);
            m->epoch = ep;
        }
        *out = m->out;
        if (image_out) *image_out = m->image;
        out->imageLayout = m->image && ex->nfbl && in_fbl(ex, m->image) ? VK_IMAGE_LAYOUT_ATTACHMENT_FEEDBACK_LOOP_OPTIMAL_EXT
                                                                          : VK_IMAGE_LAYOUT_GENERAL;
        if (td_on == 2) {
            VkDescriptorImageInfo full;
            tex_info_full(ex, r, h, storage, separate, &full, &image,NULL);
            if (full.sampler != out->sampler || full.imageView != out->imageView || full.imageLayout != out->imageLayout)
                rt_fatal("vk_exec: texture descriptor memo of handle %#llx type %#x differs from a lookup",
                         (unsigned long long)h, r->type);
        }
        return;
    }
    uint64_t tok = token_of(h);   // before the lookup
    tex_info_full(ex, r, h, storage, separate, out, &image, NULL);
    if (image_out) *image_out = image;
    *m = (typeof(*m)){.h = h, .tok = tok, .gen = gen, .epoch = ep, .sgen = sg, .type = r->type,
                      .separate = (uint8_t)separate, .valid = 1, .image = image, .out = *out};
}

static void tex_info_full(VkExec *ex, const GfxShaderRes *r, uint64_t h, int storage, int separate,
                          VkDescriptorImageInfo *out, VkImage *image,const VkTexImage **source) {
    int ms = (r->type & 0x200) != 0;
    *image = VK_NULL_HANDLE;
    if (source) *source=NULL;
    VkImageView view = VK_NULL_HANDLE;
    VkSampler samp = VK_NULL_HANDLE;
    VkImageLayout layout = VK_IMAGE_LAYOUT_GENERAL;
    if (h) {
        view_t v;
        int hv;
        const VkTexImage *img = vk_appendage_texture_locked(h, &v, &hv);
        if (img && !(appendage_handle_tagged(h) && appendage_glyph_failure("view")))
            view = get_view(ex, img, &v, hv, r->type, storage), *image = img->image;
        if (!view && appendage_handle_tagged(h)) {
            appendage_glyph_note_fallback();
            img = vk_texture_by_id_locked((int)(h & 0xfffff), &v, &hv);
            if (img) view = get_view(ex, img, &v, hv, r->type, storage), *image = img->image;
        }
        if (img && storage) vk_texture_storage_bound_locked(img);
        if (source && view) *source=img;
        if (img && !storage && ex->nfbl && in_fbl(ex, img->image)) layout = VK_IMAGE_LAYOUT_ATTACHMENT_FEEDBACK_LOOP_OPTIMAL_EXT;
        if (!storage && !separate) {
            // A depth texture sampled without a compare reads one texel on the Switch, whatever the sampler's filter:
            // blending neighbouring depths puts reconstructed positions in mid-air at object edges (shadow masks).
            int sid = (int)(h >> 20 & 0xfff);
            int point = img && (img->aspect & VK_IMAGE_ASPECT_DEPTH_BIT) && !(r->type & 0x400) &&
                        vk_exec_view_aspect(img, &v, hv) != VK_IMAGE_ASPECT_STENCIL_BIT;
            samp = point ? vk_sampler_point_by_id_locked(sid) : vk_sampler_by_id_locked(sid);
        }
    }
    if (!view) {
        int di = dummy_index(res_view_type(r->type), ms);
        view = storage ? storage_dummy(di, r->format) : Z.img[di].view;
    }
    if (!samp) samp = r->type & 0x400 ? Z.samp_shadow : Z.samp;
    *out = (VkDescriptorImageInfo){separate || storage ? VK_NULL_HANDLE : samp, view, layout};
}

static void support_in(const VkExec *ex,float in[3]);
static void support_fill(uint8_t *b,float w,float h,float point_size);
static const uint8_t *material_buffer_bytes(const VkDescriptorBufferInfo *b) {
    const uint8_t *bytes=vk_usnap_descriptor_bytes(b);if (bytes) return bytes;
    if (cur) for (int i=0;i<cur->nchunks;i++) {
        const Chunk *chunk=cur->chunks+i;
        if (chunk->buf==b->buffer && b->offset<=chunk->used && b->range<=chunk->used-b->offset) return chunk->map+b->offset;
    }
    return NULL;
}
// Snapshot copies inside a render pass are listed and recorded at the pass's end (vk_rt_resources.c) instead of
// ending and restarting the pass for each draw. XCX_RT_DEFER_COPIES=0 restores the copy at the draw.
static int rt_copies_begin(VkExec *ex) {
    static int enabled=-1;
    if (enabled<0) { const char *option=getenv("XCX_RT_DEFER_COPIES");enabled=!(option && !strcmp(option,"0")); }
    if (enabled && ex->in_pass) { vk_rt_resources_defer(1);return 1; }
    vk_exec_barrier(ex);rec_drain();ex->recorded++;return 0;
}
static void rt_copies_end(VkExec *ex,int deferred,int restore_pass) {
    if (deferred) { vk_rt_resources_defer(0);return; }
    vk_exec_draw_new_cb();if (restore_pass) vk_exec_pass_begin(ex);ex->dirty|=VK_EXEC_DIRTY_ALL;
}
static int vertex_inputs(VkExec *ex,VkRtResources *resources,RtVertexFetch *fetch) {
    if (!ex || !fetch || !ex->pipe.vs || !vk_ctx()->has_buffer_device_address) return 0;
    GfxShaderIo io[32];fetch->mask=gfx_shader_inputs(ex->pipe.vs,io);
    memset(fetch->attributes,0,sizeof fetch->attributes);
    int deferred_copies=rt_copies_begin(ex);
    static uint64_t serial;uint64_t generation=++serial;int ok=1;
    VkDescriptorBufferInfo streams[16]={0};uint64_t addresses[16]={0},logical_sizes[16]={0},prefixes[16]={0};
    for (unsigned location=0;location<32 && ok;location++) {
        if (!(fetch->mask&(1u<<location))) continue;
        va_st va={0};if (location<16) memcpy(&va,&ex->pipe.vattr[location],sizeof va);
        VkFormat format=va.fmt?vk_vertex_format((int)va.fmt,NULL):VK_FORMAT_UNDEFINED;
        RtVertexAttribute *attribute=fetch->attributes+location;
        attribute->format=(io[location].type==GFX_TYPE_UINT?4u:io[location].type==GFX_TYPE_SINT?5u:0u)<<9;
        if (format==VK_FORMAT_UNDEFINED || va.stream>=16) continue;
        uint32_t encoded=rt_vertex_fetch_format(format);
        if (!encoded) { ok=0;break; }
        unsigned stream=va.stream;const NVNbufferRange *range=ex->vbuf+stream;
        if (!streams[stream].buffer) {
            VkMemSpan span;
            // A valid format on the zero buffer has all stored components zero;
            // Vulkan supplies one only when the format lacks a fourth component.
            if (!range->address || !vk_mem_resolve(range->address,1,&span)) {
                attribute->format=(encoded&(7u<<9))|(((encoded>>6)&7u)==4?0x8000u:0);continue;
            }
            VK_MEM_USE(span);
            uint64_t bytes=range->size && range->size<span.avail?range->size:span.avail;
            uint64_t prefix=span.offset%4;
            if (bytes>UINT64_MAX-prefix-3 || ((bytes+prefix+3)&~3ull)-prefix>span.avail) { ok=0;break; }
            VkDescriptorBufferInfo source={span.buffer,span.offset-prefix,(bytes+prefix+3)&~3ull};
            if (resources) {
                if (!vk_rt_resources_buffer(resources,ex->cb,&source,NULL,generation,streams+stream)) { ok=0;break; }
            } else streams[stream]=source;
            VkBufferDeviceAddressInfo ai={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=streams[stream].buffer};
            uint64_t base=vkGetBufferDeviceAddress(vk_ctx()->device,&ai);
            if (!base) { ok=0;break; }
            addresses[stream]=base+streams[stream].offset;
            prefixes[stream]=prefix;logical_sizes[stream]=bytes+prefix;
        }
        if (va.offset>UINT32_MAX-prefixes[stream]) { ok=0;break; }
        *attribute=(RtVertexAttribute){addresses[stream],logical_sizes[stream],ex->pipe.vstream[stream].stride,
            (uint32_t)(va.offset+prefixes[stream]),encoded,ex->pipe.vstream[stream].divisor!=0};
    }
    rt_copies_end(ex,deferred_copies,1);return ok;
}
int vk_exec_vertex_sources_shader(const VkExec *ex,const GfxShader *vertex,RtVertexFetch *fetch) {
    if (!ex || !fetch || !vertex) return 0;
    GfxShaderIo io[32];fetch->mask=gfx_shader_inputs(vertex,io);
    memset(fetch->attributes,0,sizeof fetch->attributes);
    for (unsigned location=0;location<32;location++) {
        if (!(fetch->mask&(1u<<location))) continue;
        va_st va={0};if (location<16) memcpy(&va,&ex->pipe.vattr[location],sizeof va);
        VkFormat format=va.fmt?vk_vertex_format((int)va.fmt,NULL):VK_FORMAT_UNDEFINED;
        RtVertexAttribute *a=fetch->attributes+location;
        a->format=(io[location].type==GFX_TYPE_UINT?4u:io[location].type==GFX_TYPE_SINT?5u:0u)<<9;
        if (format==VK_FORMAT_UNDEFINED || va.stream>=16) continue;
        uint32_t encoded=rt_vertex_fetch_format(format);if (!encoded) return 0;
        const NVNbufferRange *range=ex->vbuf+va.stream;
        *a=(RtVertexAttribute){range->address,range->size,ex->pipe.vstream[va.stream].stride,
            va.offset,encoded,ex->pipe.vstream[va.stream].divisor!=0};
    }
    return 1;
}
int vk_exec_vertex_sources(const VkExec *ex,RtVertexFetch *fetch) {
    return vk_exec_vertex_sources_shader(ex,ex?ex->pipe.vs:NULL,fetch);
}
int vk_exec_rt_recipe(VkExec *ex,uint32_t op,const void *payload) {
    if (!ex || !ex->native_draw.valid || !payload) return 0;
    if (ex->pipe.raster_discard && op==OP_DRAW) {
        const p_draw *draw=payload;
        if (draw->prim!=0 || draw->count<0 || draw->first<0 || draw->instances!=1) return 0;
        if (!draw->count) return 1;
        int present=0,pending=0,old_mvprev=sf_mvprev,old_recipe=sf_recipe;
        sf_mvprev=0;sf_recipe=1;
        const GfxShader *vertex=shader_for(ex,NVN_STAGE_VS,&present,&pending,0);
        sf_mvprev=old_mvprev;sf_recipe=old_recipe;if (!vertex) return 0;
        ex->pipe.vs=vertex;
        RtVertexFetch fetch={.count=(uint32_t)draw->count,.vertices=(uint32_t)draw->count,
            .first=(uint32_t)draw->first,.first_instance=(uint32_t)draw->base_instance};
        if (!vk_exec_vertex_sources(ex,&fetch)) return 0;
        cb_res(ex);dummies_init();uint32_t old_instance=c0_binst;c0_binst=fetch.first_instance;
        int ok=vk_rt_preparation_capture(&ex->native_preparation,ex,vertex,&fetch);
        c0_binst=old_instance;return ok;
    }
    if (!ex->rt.depth || ex->pipe.raster_discard ||
        !((ex->rt.n==7 && vk_rt_sun_depth_candidate(ex,&ex->pipe)) || ex->rt.n==1 || ex->rt.n==2)) return 0;
    RtVertexFetch fetch={0};int primitive;
    if (op==OP_DRAW_IDX) {
        const p_draw_idx *d=payload;
        if (d->itype<0 || d->itype>2 || d->count<3 || d->instances<=0) return 0;
        primitive=d->prim;fetch=(RtVertexFetch){.indices=d->ibuf,.index_bytes=(uint64_t)d->count*(1u<<d->itype),
            .count=(uint32_t)d->count,.vertices=(uint32_t)d->count,.base_vertex=(uint32_t)d->base_vertex,
            .first_instance=(uint32_t)d->base_instance,.index_size=1u<<d->itype};
    } else if (op==OP_DRAW) {
        const p_draw *d=payload;if (d->first<0 || d->count<3 || d->instances<=0) return 0;
        primitive=d->prim;fetch=(RtVertexFetch){.first=(uint32_t)d->first,.count=(uint32_t)d->count,
            .vertices=(uint32_t)d->count,.first_instance=(uint32_t)d->base_instance};
    } else return 0;
    if (!rt_vertex_triangle_count(fetch.vertices,(uint32_t)primitive,ex->prim_restart.enable && fetch.index_size)) return 0;
    int present=0,pending=0,old_mvprev=sf_mvprev,old_recipe=sf_recipe;
    sf_mvprev=0;sf_recipe=1;
    const GfxShader *vertex=shader_for(ex,NVN_STAGE_VS,&present,&pending,0);
    const GfxShader *fragment=shader_for(ex,NVN_STAGE_FS,&present,&pending,0);
    sf_mvprev=old_mvprev;sf_recipe=old_recipe;
    if (!vertex || !fragment) return 0;
    uint32_t outputs=gfx_shader_outputs(fragment,NULL);
    if (!vk_rt_sun_material_outputs(outputs)) {
        if (ex->rt.n==7 && !ex->pipe.ds.dw) return 0;
        if (!(outputs&1) || (outputs&~3u) || !vk_rt_sun_forward_target(ex)) return 0;
    }
    ex->pipe.vs=vertex;ex->pipe.fs=fragment;
    if (!vk_exec_vertex_sources(ex,&fetch)) return 0;
    cb_res(ex);dummies_init();uint32_t old_instance=c0_binst;c0_binst=fetch.first_instance;
    int ok=vk_rt_sun_recipe(ex,primitive,&fetch,vertex,fragment);
    c0_binst=old_instance;return ok;
}
int vk_exec_vertex_inputs_snapshot(VkExec *ex,VkRtResources *resources,RtVertexFetch *fetch) {
    return resources && vertex_inputs(ex,resources,fetch);
}
int vk_exec_vertex_inputs_borrow(VkExec *ex,RtVertexFetch *fetch) {
    return vertex_inputs(ex,NULL,fetch);
}
int vk_exec_vertex_indices_borrow(uint64_t address,uint64_t bytes,RtVertexFetch *fetch) {
    if (!fetch || !bytes || !vk_ctx()->has_buffer_device_address ||
        (fetch->index_size!=1 && fetch->index_size!=2 && fetch->index_size!=4)) return 0;
    VkMemSpan span;if (!vk_mem_resolve(address,bytes,&span)) return 0;
    VK_MEM_USE(span);
    uint64_t prefix=span.offset%4;
    if (prefix%fetch->index_size || bytes>UINT64_MAX-prefix-3 ||
        ((bytes+prefix+3)&~3ull)-prefix>span.avail || fetch->first>UINT32_MAX-prefix/fetch->index_size) return 0;
    VkBufferDeviceAddressInfo ai={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=span.buffer};
    uint64_t base=vkGetBufferDeviceAddress(vk_ctx()->device,&ai);
    if (!base) return 0;
    fetch->indices=base+span.offset-prefix;fetch->index_bytes=bytes+prefix;
    fetch->first+=(uint32_t)(prefix/fetch->index_size);return 1;
}
// Snapshot the exact selected shader's input ranges before later native writes.
// Plan and validate every range before recording copies. One draw generation
// deduplicates shared streams, never aliases a later draw's modified inputs.
int vk_exec_vertex_sources_snapshot(VkExec *ex,VkRtResources *resources,
    const RtVertexFetch *source,RtVertexFetch *fetch,uint64_t maximum) {
    if(!ex || !resources || !source || !fetch || source==fetch)return 0;
    VkDescriptorBufferInfo ranges[33]={0};uint64_t prefixes[33]={0},total=0;
    *fetch=*source;
    for(unsigned i=0;i<33;i++) {
        uint64_t address,bytes;
        if(i==32) { if(!source->index_size)continue;address=source->indices;bytes=source->index_bytes; }
        else { const RtVertexAttribute *a=source->attributes+i;
            if(!(source->mask&(1u<<i)) || !(a->format&63))continue;
            address=a->address;bytes=a->bytes;
            if(!address){fetch->attributes[i].format=(a->format&(7u<<9))|(((a->format>>6)&7u)==4?0x8000u:0);continue;}
        }
        VkMemSpan span;if(!address || !bytes || !vk_mem_resolve(address,bytes,&span))return 0;
        uint64_t prefix=span.offset%4;
        if(bytes>UINT64_MAX-prefix-3 || ((bytes+prefix+3)&~3ull)-prefix>span.avail)return 0;
        if(i==32) { if((source->index_size!=1 && source->index_size!=2 && source->index_size!=4) ||
            prefix%source->index_size || source->first>UINT32_MAX-prefix/source->index_size)return 0; }
        else if(source->attributes[i].offset>UINT32_MAX-prefix)return 0;
        ranges[i]=(VkDescriptorBufferInfo){span.buffer,span.offset-prefix,(bytes+prefix+3)&~3ull};prefixes[i]=prefix;
        int duplicate=0;for(unsigned j=0;j<i;j++)if(!memcmp(ranges+j,ranges+i,sizeof *ranges)){duplicate=1;break;}
        if(!duplicate){if(total>maximum || ranges[i].range>maximum-total)return 0;total+=ranges[i].range;}
        VK_MEM_USE(span);VK_MEM_BOUND(span);
    }
    int deferred_copies=rt_copies_begin(ex);
    static uint64_t serial;uint64_t generation=++serial;int ok=1;
    for(unsigned i=0;i<33 && ok;i++)if(ranges[i].buffer) {
        VkDescriptorBufferInfo copied;
        if(!vk_rt_resources_buffer(resources,ex->cb,ranges+i,NULL,generation,&copied)){ok=0;break;}
        VkBufferDeviceAddressInfo ai={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=copied.buffer};
        uint64_t base=vkGetBufferDeviceAddress(vk_ctx()->device,&ai);
        if(!base || copied.offset>UINT64_MAX-base){ok=0;break;}base+=copied.offset;
        if(i==32){fetch->indices=base;fetch->index_bytes=source->index_bytes+prefixes[i];fetch->first+=(uint32_t)(prefixes[i]/source->index_size);}
        else {fetch->attributes[i].address=base;fetch->attributes[i].bytes=source->attributes[i].bytes+prefixes[i];fetch->attributes[i].offset+=(uint32_t)prefixes[i];}
    }
    rt_copies_end(ex,deferred_copies,1);return ok;
}
int vk_exec_vertex_sources_resolve(const RtVertexFetch *source,RtVertexFetch *fetch) {
    if (!source || !fetch || source==fetch || !vk_ctx()->has_buffer_device_address) return 0;
    *fetch=*source;
    if (fetch->index_size && !vk_exec_vertex_indices_borrow(source->indices,source->index_bytes,fetch)) return 0;
    for (unsigned i=0;i<32;i++) {
        RtVertexAttribute *a=fetch->attributes+i;
        if (!(fetch->mask&(1u<<i)) || !(a->format&63)) continue;
        if (!a->address) { a->format=(a->format&(7u<<9))|(((a->format>>6)&7u)==4?0x8000u:0);continue; }
        VkMemSpan span;if (!vk_mem_resolve(a->address,1,&span)) return 0;
        VK_MEM_USE(span);VK_MEM_BOUND(span);
        uint64_t bytes=a->bytes && a->bytes<span.avail?a->bytes:span.avail,prefix=span.offset%4;
        if (a->offset>UINT32_MAX-prefix || bytes>UINT64_MAX-prefix-3 || ((bytes+prefix+3)&~3ull)-prefix>span.avail) return 0;
        VkBufferDeviceAddressInfo ai={.sType=VK_STRUCTURE_TYPE_BUFFER_DEVICE_ADDRESS_INFO,.buffer=span.buffer};
        uint64_t base=vkGetBufferDeviceAddress(vk_ctx()->device,&ai);if (!base) return 0;
        a->address=base+span.offset-prefix;a->bytes=bytes+prefix;a->offset+=(uint32_t)prefix;
    }
    return 1;
}
static int material_snapshot(VkExec *ex,const GfxShader *fragment,VkRtMaterial *pipeline,
    VkRtResources *resources,VkRtMaterialSnapshot *snapshot,int preparation) {
    // Resource discovery does not depend on completion of the async pipeline.
    // A null pipeline snapshot is retained but cannot be dispatched.
    if (!ex || !fragment || !resources || !snapshot) return 0;
    int shader_stage=gfx_shader_stage(fragment);
    if (shader_stage!=GFX_STAGE_VS && shader_stage!=GFX_STAGE_FS) return 0;
    int stage=shader_stage==GFX_STAGE_VS?NVN_STAGE_VS:NVN_STAGE_FS;
    uint64_t bindings=1,descriptors=1;
    for (int kind=0;kind<GFX_RES_KINDS;kind++) {
        const GfxShaderRes *r;int n=gfx_shader_resources(fragment,kind,&r);bindings+=(unsigned)n;
        for (int i=0;i<n;i++) descriptors+=r[i].count?r[i].count:1;
    }
    if (bindings>UINT32_MAX || bindings>SIZE_MAX/sizeof *snapshot->writes || descriptors>SIZE_MAX/sizeof *snapshot->descriptors || descriptors>SIZE_MAX/sizeof *snapshot->native_buffers) return 0;
    if (!vk_rt_material_snapshot_arrays(snapshot,(size_t)bindings,(size_t)descriptors)) { vk_rt_material_snapshot_free(snapshot);return 0; }
    snapshot->pipeline=pipeline;snapshot->count=(uint32_t)bindings;
    // Copy commands are ordered at this draw, before later native writes. They
    // never read a pool's CPU memory in place of what the raster GPU reads.
    int restore_pass=ex->in_pass;
    int deferred_copies=rt_copies_begin(ex);
    static uint64_t serial;uint64_t generation=++serial;
    // All SDR support bytes are determined by viewport and point size.
    // HDR has extra live tonemap inputs, so always snapshot it separately.
    float support[3];support_in(ex,support);
    VkDescriptorBufferInfo *uniform=&snapshot->descriptors[0].buffer;
    int hdr=vk_hdr_wanted();
    if (hdr || !vk_rt_resources_support(resources,support,uniform)) {
        uint8_t support_bytes[SUPPORT_BYTES];
        support_fill(support_bytes,support[0],support[1],support[2]);
        if (!vk_rt_resources_data(resources,support_bytes,SUPPORT_BYTES,uniform)) goto failed;
        if (!hdr) vk_rt_resources_remember_support(resources,support,uniform);
    }
    snapshot->writes[0]=(VkRtMaterialWrite){0,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=0,
        .descriptorCount=1,.descriptorType=VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,.pBufferInfo=&snapshot->descriptors[0].buffer}};
    uint32_t at=1,descriptor=1;
    for (int kind=0;kind<GFX_RES_KINDS;kind++) {
        const GfxShaderRes *r;int n=gfx_shader_resources(fragment,kind,&r);
        for (int i=0;i<n;i++) {
            uint32_t count=r[i].count?r[i].count:1;VkDescSlot *d=snapshot->descriptors+descriptor;
            VkDescriptorType type;
            if (kind==GFX_RES_UBO || kind==GFX_RES_SSBO) {
                type=kind==GFX_RES_UBO?VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER:VK_DESCRIPTOR_TYPE_STORAGE_BUFFER;
                int writable=kind==GFX_RES_SSBO && (r[i].flags&1);
                if (writable && !preparation) goto failed;
                for (uint32_t k=0;k<count;k++) {
                    VkDescriptorBufferInfo source=kind==GFX_RES_UBO?ubo_info(ex,stage,r[i].slot+(int)k):ssbo_info(ex,stage,r+i,0);
                    // Native c0/c1/c2 are support/constants/driver buffers. c3 onward
                    // maps to the game's UBO slot zero onward (ubo_info).
                    int slot=r[i].slot+(int)k;
                    RtNativeBufferRef reference={0};uint64_t lead=0,address=0;int private_bytes=0;
                    if (kind==GFX_RES_UBO && slot>=3 && slot<21 &&
                        !(mo_ovr_on && mo_ovr[stage][slot].buffer)) {
                        reference=ex->native_ubo[stage][slot-3];private_bytes=ex->private_ubo[stage][slot-3]!=NULL;
                        address=ex->ubo[stage][slot-3].addr;
                    }
                    else if (kind==GFX_RES_SSBO && count==1) {
                        int uniform=0;slot=ssbo_slot(r+i,stage,&uniform);
                        if (slot>=0 && slot<16) {
                            reference=uniform?ex->native_ubo[stage][slot]:ex->native_ssbo[stage][slot];
                            private_bytes=(uniform?ex->private_ubo[stage][slot]:ex->private_ssbo[stage][slot])!=NULL;
                            const p_bind_buf *bound=uniform?&ex->ubo[stage][slot]:&ex->ssbo[stage][slot];
                            lead=vk_caps.sbuf_align?bound->addr&(vk_caps.sbuf_align-1):0;
                            address=bound->addr-lead;
                        } else if (ubo_ptr_res(r+i)) {
                            uint64_t pointer=ubo_ptr(ex,stage,r+i);
                            lead=vk_caps.sbuf_align?pointer&(vk_caps.sbuf_align-1):0;
                            address=pointer-lead;
                        }
                    }
                    if (source.buffer!=Z.zbuf && reference.generation && reference.offset>=lead && source.range<=reference.size+lead) {
                        reference.offset-=lead;reference.size=source.range;snapshot->native_buffers[descriptor+k]=reference;
                    }
                    snapshot->private_buffers[descriptor+k]=(uint8_t)(private_bytes || writable);
                    snapshot->writable_buffers[descriptor+k]=(uint8_t)writable;
                    snapshot->native_addresses[descriptor+k]=source.buffer!=Z.zbuf?address:0;
                    if (writable && (!address || source.buffer==Z.zbuf)) goto failed;
                    const uint8_t *cpu=material_buffer_bytes(&source);
                    if (!(writable?vk_rt_resources_private_buffer(resources,ex->cb,&source,&d[k].buffer):
                        vk_rt_resources_buffer(resources,ex->cb,&source,cpu,cpu?ex->fence:generation,&d[k].buffer))) goto failed;
                }
                snapshot->writes[at]=(VkRtMaterialWrite){r[i].set,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=r[i].binding,
                    .descriptorCount=count,.descriptorType=type,.pBufferInfo=&d->buffer}};
            } else {
                // The shader adapter rejects image writes and atomics. Read-only
                // storage images use the original typed view on an immutable copy.
                // Native buffer textures still have no resource resolver here.
                if ((kind!=GFX_RES_TEX && kind!=GFX_RES_IMG) || (r[i].type&255)==2) goto failed;
                int storage=kind==GFX_RES_IMG;
                if (storage && (r[i].flags&1)) goto failed;
                type=storage?VK_DESCRIPTOR_TYPE_STORAGE_IMAGE:
                    r[i].separate?VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE:VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER;
                vk_texture_lock();int ok=1;
                for (uint32_t k=0;k<count && ok;k++) {
                    int slot=r[i].slot+(int)k;
                    uint64_t handle=storage?(slot>=0 && slot<32?ex->img[stage][slot]:0):
                        (slot>=0 && slot<128?ex->tex[stage][slot]:0);
                    VkImage image;const VkTexImage *source;
                    tex_info_full(ex,r+i,handle,storage,r[i].separate,&d[k].image,&image,&source);
                    if (source) {
                        ViewNode *view=nvn_hm_get(&views_by_image,&source->image);
                        while (view && view->view!=d[k].image.imageView) view=view->next;
                        if (!view) { ok=0;break; }
                        const ViewKey *key=&view->k;
                        VkImageViewCreateInfo ci={.sType=VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,.image=source->image,.viewType=key->type,.format=key->format,
                            .components={swz_of(key->swz&255),swz_of((key->swz>>8)&255),swz_of((key->swz>>16)&255),swz_of(key->swz>>24)},
                            .subresourceRange={key->aspect,key->level0,key->levels,key->layer0,key->layers}};
                        ok=vk_rt_resources_image(resources,ex->cb,source,&ci,d[k].image.sampler,&d[k].image);
                    }
                }
                vk_texture_unlock();if (!ok) goto failed;
                snapshot->writes[at]=(VkRtMaterialWrite){r[i].set,{.sType=VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,.dstBinding=r[i].binding,
                    .descriptorCount=count,.descriptorType=type,.pImageInfo=&d->image}};
            }
            at++;descriptor+=count;
        }
    }
    rt_copies_end(ex,deferred_copies,restore_pass);return 1;
failed:
    vk_rt_material_snapshot_free(snapshot);rt_copies_end(ex,deferred_copies,restore_pass);return 0;
}
int vk_exec_material_snapshot(VkExec *ex,const GfxShader *shader,VkRtMaterial *pipeline,
    VkRtResources *resources,VkRtMaterialSnapshot *snapshot) {
    return material_snapshot(ex,shader,pipeline,resources,snapshot,0);
}
int vk_exec_preparation_snapshot(VkExec *ex,const GfxShader *shader,VkRtMaterial *pipeline,
    VkRtResources *resources,VkRtMaterialSnapshot *snapshot) {
    if (!ex || !shader || gfx_shader_stage(shader)!=GFX_STAGE_VS) return 0;
    cb_res(ex);dummies_init();
    return material_snapshot(ex,shader,pipeline,resources,snapshot,1);
}

// One serial for a run of copies that are all recorded at one place (the resident meshes of trace_materials):
// the same source range then holds the same bytes for every one of them, so the meshes of a frame share one copy
// of the scene's constants instead of taking hundreds. Never across a draw or a write to a copied buffer.
static uint64_t copy_serial=UINT64_C(1)<<62,copy_group; // apart from the serials of the snapshots above
void vk_exec_material_copy_group(int on) { copy_group=on?++copy_serial:0; }
int vk_exec_material_copy(VkExec *ex,const VkRtMaterialSnapshot *source,const VkRtResources *source_resources,
    VkRtResources *resources,int refresh_native,VkRtMaterialSnapshot *snapshot) {
    if (!ex || !source || !source->pipeline || !source->writes || !source_resources || !resources ||
        !snapshot || snapshot==source) return 0;
    size_t descriptors=0;
    for (uint32_t i=0;i<source->count;i++) {
        uint32_t count=source->writes[i].write.descriptorCount;
        if (__builtin_add_overflow(descriptors,(size_t)count,&descriptors)) return 0;
    }
    if (descriptors>SIZE_MAX/sizeof *snapshot->descriptors || descriptors>SIZE_MAX/sizeof *snapshot->native_buffers) return 0;
    if (!vk_rt_material_snapshot_arrays(snapshot,source->count,descriptors)) goto fail;
    snapshot->pipeline=source->pipeline;snapshot->count=source->count;
    if (!__atomic_load_n(&LIM.ubo_max,__ATOMIC_ACQUIRE)) limits_init();
    int restore_pass=ex->in_pass;
    int grouped=copy_group!=0,deferred_copies=grouped?0:rt_copies_begin(ex); // a group is deferred as a whole by its caller
    uint64_t generation=copy_group?copy_group:++copy_serial;size_t at=0;
    for (uint32_t i=0;i<source->count;i++) {
        snapshot->writes[i]=source->writes[i];VkWriteDescriptorSet *write=&snapshot->writes[i].write;
        const VkWriteDescriptorSet *original=&source->writes[i].write;
        VkDescSlot *d=snapshot->descriptors+at;
        if (write->descriptorType==VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER || write->descriptorType==VK_DESCRIPTOR_TYPE_STORAGE_BUFFER) {
            int uniform=write->descriptorType==VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER;
            if (!original->pBufferInfo) goto failed_recording;
            for (uint32_t k=0;k<write->descriptorCount;k++) {
                VkDescriptorBufferInfo buffer=original->pBufferInfo[k];const uint8_t *cpu=NULL;
                RtNativeBufferRef ref=source->native_buffers?source->native_buffers[at+k]:(RtNativeBufferRef){0};
                snapshot->native_buffers[at+k]=ref;
                int private_bytes=source->private_buffers && source->private_buffers[at+k];
                snapshot->private_buffers[at+k]=(uint8_t)private_bytes;
                int writable=source->writable_buffers && source->writable_buffers[at+k];
                snapshot->writable_buffers[at+k]=(uint8_t)writable;
                snapshot->native_addresses[at+k]=source->native_addresses?source->native_addresses[at+k]:0;
                if (refresh_native && ref.generation && !private_bytes) {
                    uint64_t address;
                    if (!rt_native_buffer_snapshot_resolve(rt_native_buffer_replaying(),&ref,&address)) goto failed_recording;
                    uint64_t alignment=uniform?LIM.ubo_align:LIM.sbo_align,maximum=uniform?LIM.ubo_max:LIM.sbo_max;
                    if (!(uniform && vk_usnap_find(address,ref.size,alignment,&buffer)) &&
                        !bind_range(ex,address,ref.size,alignment,maximum,uniform?VK_MUSE_UBO:VK_MUSE_SSBO,0,&buffer)) goto failed_recording;
                    if (buffer.range!=ref.size) goto failed_recording;
                    cpu=material_buffer_bytes(&buffer);
                }
                if (!(writable?vk_rt_resources_private_buffer(resources,ex->cb,&buffer,&d[k].buffer):
                    vk_rt_resources_buffer(resources,ex->cb,&buffer,cpu,generation,&d[k].buffer))) goto failed_recording;
            }
            write->pBufferInfo=&d->buffer;
        } else if (write->descriptorType==VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER ||
            write->descriptorType==VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE || write->descriptorType==VK_DESCRIPTOR_TYPE_STORAGE_IMAGE) {
            if (!original->pImageInfo) goto failed_recording;
            for (uint32_t k=0;k<write->descriptorCount;k++) {
                if (vk_rt_resources_retain_image(resources,source_resources,original->pImageInfo+k,&d[k].image)) continue;
                // Renderer-owned stand-ins live until shutdown; native views
                // are never silently treated as immortal resources.
                VkImageView view=original->pImageInfo[k].imageView;int global=0;
                for (unsigned j=0;j<DV_COUNT;j++) if (view && (view==Z.img[j].view || view==Z.img[j].sview)) global=1;
                for (unsigned j=0;j<48;j++) if (view && SD[j].used && (view==SD[j].view || view==SD[j].sview)) global=1;
                if (!global) goto failed_recording;d[k].image=original->pImageInfo[k];
            }
            write->pImageInfo=&d->image;
        } else goto failed_recording;
        at+=write->descriptorCount;
    }
    if (!grouped) rt_copies_end(ex,deferred_copies,restore_pass);
    return 1;
failed_recording:
    if (!grouped) rt_copies_end(ex,deferred_copies,restore_pass);
fail:
    vk_rt_material_snapshot_free(snapshot);return 0;
}

#include "rt_native_lights.h"
#include "rt_native_lighting.h"
uint32_t vk_exec_native_local_lights(VkExec *ex,const GfxShader *fragment,
    const float world[3][4],RtHybridLight lights[4],VkDescriptorImageInfo *flags) {
    if (!ex || !fragment) return 0;
    int spot;uint32_t count=rt_native_light_layout(gfx_shader_hash(fragment),&spot);
    size_t bytes=(8+(spot?4:3)*count)*16u;
    const p_bind_buf *uniform=&ex->ubo[NVN_STAGE_FS][0];
    if (!count || uniform->size<bytes) return 0;
    const void *data=vk_usnap_bytes(uniform->addr,bytes);
    count=rt_native_lights_decode(gfx_shader_hash(fragment),data,bytes,world,lights);
    if (!count || !flags) return 0;
    const GfxShaderRes *resources,*resource=NULL;int n=gfx_shader_resources(fragment,GFX_RES_TEX,&resources);
    for (int i=0;i<n;i++) if (resources[i].slot==10 && !resources[i].separate && resources[i].type==3) { resource=resources+i;break; }
    if (!resource) return 0;
    VkImage image;const VkTexImage *source=NULL;VkDescriptorImageInfo descriptor={0};
    vk_texture_lock();tex_info_full(ex,resource,ex->tex[NVN_STAGE_FS][10],0,0,&descriptor,&image,&source);
    int valid=source && source->samples==1 && source->width==ex->pass_w && source->height==ex->pass_h &&
        descriptor.imageView && descriptor.sampler && descriptor.imageLayout==VK_IMAGE_LAYOUT_GENERAL;
    vk_texture_unlock();if (!valid) return 0;
    *flags=descriptor;return count;
}
int vk_exec_native_lighting(VkExec *ex,const GfxShader *fragment,VkSampler sampler,VkRtResources *resources_owner,
    VkRtHybridNativeBindings *bindings,RtHybridNativeParameters *parameters,RtHybridLight lights[2],RtNativeLightingMerge *merge) {
    if (!ex || !fragment || !bindings || !parameters || !lights || !sampler ||
        !rt_native_lighting_kind(gfx_shader_hash(fragment)) || !ex->color[0].img ||
        !(ex->color[0].img->usage&VK_IMAGE_USAGE_STORAGE_BIT) || ex->color[0].samples!=1) return 0;
    const p_bind_buf *uniform=&ex->ubo[NVN_STAGE_FS][0];
    const float (*native)[4]=uniform->size>=18*16?(const float (*)[4])vk_usnap_bytes(uniform->addr,18*16):NULL;
    const uint8_t *control,*code;uint32_t length,offset;
    if (!native || !ex->prog || !find_stage(ex->prog,NVN_STAGE_FS,&control,&code,&length)) return 0;
    // Only rows 6 to 17 of the day layout are read below.
    int sunless=rt_native_lighting_sunless(gfx_shader_hash(fragment));
    native-=rt_native_lighting_row_shift(gfx_shader_hash(fragment));
    memcpy(&offset,control+0x700,4);if (offset>length || length-offset<16) return 0;
    float constants[4];memcpy(constants,code+offset,16);
    parameters->material[0]=native[6][0];parameters->material[1]=native[6][1];parameters->material[2]=constants[0];
    parameters->material[3]=sunless?0:native[7][1];
    memcpy(parameters->fog,native[17],16);
    parameters->tile[2]=ex->pass_w;parameters->tile[3]=ex->pass_h;
    const int slots[]={1,0,4,3,5,9,2,7};const GfxShaderRes *resources;int n=gfx_shader_resources(fragment,GFX_RES_TEX,&resources),ok=1;
    unsigned kind=rt_native_lighting_kind(gfx_shader_hash(fragment));
    vk_texture_lock();
    for (unsigned i=0;i<8 && ok;i++) {
        if (kind>=3 && i==5) {
            // Special surfaces have no native environment reflection term.
            // Ray misses still use this frame's common environment binding.
            if (!bindings->images[i].imageView || !bindings->images[i].sampler) ok=0;
            continue;
        }
        // No sun mask is bound: its weight above is zero, any image of the frame fills the binding.
        if (sunless && i==6) { bindings->images[i]=bindings->images[0];continue; }
        if (kind==3 && i==7) { bindings->images[i]=bindings->images[6];continue; }
        const GfxShaderRes *resource=NULL;for (int j=0;j<n;j++) if (resources[j].slot==slots[i]) { resource=resources+j;break; }
        if (!resource || resource->separate || (resource->type&255)!=3 || resource->count>1) { ok=0;break; }
        VkImage image;const VkTexImage *source=NULL;
        VkDescriptorImageInfo *destination=bindings->images+i;
        tex_info_full(ex,resource,ex->tex[NVN_STAGE_FS][slots[i]],0,0,destination,&image,&source);
        if (!source || !destination->imageView || !destination->sampler ||
            destination->imageLayout!=VK_IMAGE_LAYOUT_GENERAL || source->samples!=1 ||
            (i<5 && (source->width!=ex->pass_w || source->height!=ex->pass_h))) ok=0;
    }
    vk_texture_unlock();if (!ok) return 0;
    const VkExecTarget *target=ex->color;
    VkImageView view=vk_exec_target_view(target->img,target->format,VK_IMAGE_VIEW_TYPE_2D,target->aspect,
        target->level,target->base_layer,target->layers,0);
    if (!view) return 0;
    bindings->images[8]=(VkDescriptorImageInfo){sampler,view,VK_IMAGE_LAYOUT_GENERAL};
    bindings->images[9]=(VkDescriptorImageInfo){VK_NULL_HANDLE,view,VK_IMAGE_LAYOUT_GENERAL};
    const VkExecTarget *aux=ex->color+1;
    if (!aux->img || !(aux->img->usage&VK_IMAGE_USAGE_STORAGE_BIT) || aux->samples!=1 ||
        aux->width!=ex->pass_w || aux->height!=ex->pass_h) return 0;
    VkImageView bloom=vk_exec_target_view(aux->img,aux->format,VK_IMAGE_VIEW_TYPE_2D,aux->aspect,
        aux->level,aux->base_layer,aux->layers,0);
    if (!bloom) return 0;
    bindings->bloom[0]=(VkDescriptorImageInfo){sampler,bloom,VK_IMAGE_LAYOUT_GENERAL};
    bindings->bloom[1]=(VkDescriptorImageInfo){VK_NULL_HANDLE,bloom,VK_IMAGE_LAYOUT_GENERAL};
    static unsigned native_target_reports;
    if (native_target_reports++<4) rt_log("rt hybrid targets: colour format=%u usage=%#x extent=%ux%u level=%u layer=%u count=%u; bloom format=%u usage=%#x extent=%ux%u level=%u layer=%u count=%u",
        target->format,target->img->usage,target->width,target->height,target->level,target->base_layer,target->layers,
        aux->format,aux->img->usage,aux->width,aux->height,aux->level,aux->base_layer,aux->layers);
    bindings->bloom_weights[0]=0.16666699945926666259765625f;
    bindings->bloom_weights[1]=bindings->bloom_weights[2]=constants[kind>=3 || gfx_shader_hash(fragment)==UINT64_C(0x74e81f831f4b405d)?2:1];
    memset(lights,0,2*sizeof *lights);
    for (unsigned i=0;i<2;i++) {
        memcpy(lights[i].radiance,native[8+i],16);
        lights[i].direction[3]=native[10+i][3];lights[i].cone[0]=native[7][2];
        for (unsigned row=0;row<3;row++) for (unsigned column=0;column<3;column++)
            lights[i].direction[row]-=parameters->world[row][column]*native[10+i][column];
    }
    RtNativeCoverage coverage={0};
    if (rt_native_half_vector(gfx_shader_hash(fragment))) coverage.flags|=16;
    if (kind>=3) coverage.flags|=8;
    if (kind==2 || kind==4) {
        coverage.flags|=4;coverage.ambient[0]=native[6][2];coverage.ambient[1]=native[6][3];coverage.ambient[2]=native[7][0];
    }
    if (ex->has_scissor) {
        VkRect2D scissor=vk_exec_scissor(ex);
        coverage.flags|=2;coverage.bounds[0]=scissor.offset.x;coverage.bounds[1]=scissor.offset.y;
        coverage.bounds[2]=scissor.offset.x+(int32_t)scissor.extent.width;
        coverage.bounds[3]=scissor.offset.y+(int32_t)scissor.extent.height;
    }
    uint64_t stencil_bytes=0;
    const ds_st *ds=&ex->pipe.ds;
    if (ds->st) {
        // Copy after this draw only when it preserves the tested stencil.
        // Both faces must use the same test for a fullscreen compute resolve.
        if (ds->sf_f!=ds->sf_b || ex->st_ref[0]!=ex->st_ref[1] || ex->st_vmask[0]!=ex->st_vmask[1] ||
            (ex->st_wmask[0] && (ds->fail_f!=1 || ds->zfail_f!=1 || ds->zpass_f!=1)) ||
            (ex->st_wmask[1] && (ds->fail_b!=1 || ds->zfail_b!=1 || ds->zpass_b!=1)) ||
            !ex->depth.img || !(ex->depth.aspect&VK_IMAGE_ASPECT_STENCIL_BIT) || ex->depth.samples!=1 ||
            ex->depth.width!=ex->pass_w || ex->depth.height!=ex->pass_h || ex->depth.layers!=1) return 0;
        coverage.flags|=1;coverage.compare=ds->sf_f;coverage.mask=ex->st_vmask[0];coverage.reference=ex->st_ref[0];
        stencil_bytes=((uint64_t)ex->pass_w*ex->pass_h+3)&~UINT64_C(3);
    }
    if (merge) {
        merge->own=coverage;
        if (merge->describe_only) return 1;
        if (merge->count>1 && merge->count<=8 && (coverage.flags&1) && coverage.compare==3) {
            coverage.flags|=32u|merge->count<<8;
            for (uint32_t i=0;i<merge->count;i++) {
                coverage.classes[i][0]=merge->classes[i].reference;coverage.classes[i][1]=merge->classes[i].flags&28u;
                memcpy(coverage.class_ambient[i],merge->classes[i].ambient,sizeof coverage.class_ambient[i]);
            }
        }
    }
    if (pt.ui) {
        const float values[16]={
            pt.v.GI*.01f,pt.v.INDIRECT*.01f,pt.v.AMBIENT*.01f,pt.v.EMIT*.01f,
            pt.v.REFLECT*.01f,pt.v.ROUGH*.01f,pt.v.METAL*.01f,(float)pt.v.RANGE,
            pt.v.SPILL*.01f,(pt.v.MODE?pt.night*pt.nightWeight:pt.v.GRADE)*.01f,(float)pt.v.FILTER,(float)((1<<pt.v.CONTACT)-1),
            pt.sun[0],pt.sun[1],pt.sun[2],pt.sun[3]};
        memcpy(coverage.tuning,values,sizeof values);coverage.flags|=4096u;
        float compare[]={pt.v.MODE,pt.v.VIEW,pt.v.AO*.01f,pt.v.CUBE*.01f};
        float sources[]={pt.v.KEY*.01f,pt.v.LOCAL*.01f,pt.v.NATIVE*.01f,constants[kind>=3 || gfx_shader_hash(fragment)==UINT64_C(0x74e81f831f4b405d)?1:2]};
        if (pt.v.VIEW>=2) coverage.diagnostic=vk_rt_sun_view_buffer(ex);
        memcpy(coverage.comparison,compare,sizeof compare);
        memcpy(coverage.sources,sources,sizeof sources);
        memcpy(coverage.key,native[8],16);
        memcpy(coverage.direction,native[10],16);coverage.direction[3]=(float)pt.v.DIST;
        memcpy(coverage.fog_rows,native+12,sizeof coverage.fog_rows);
        if (cfg_env("XCX_PT_LOG_EXPOSURE")) {
            uint64_t f=__atomic_load_n(&gfx_counters.frames,__ATOMIC_RELAXED)+1;
            if (f>=920 && !(f%16)) {
                float world[3]={0};
                for(int j=0;j<3;j++) for(int k=0;k<3;k++)
                    world[j]+=parameters->world[j][k]*coverage.direction[k];
                rt_log("pt sun frame=%llu key=%.4f %.4f %.4f direct=%.5f %.5f %.5f shadow=%.5f %.5f %.5f ramp=%.3f factor=%.2f",
                    (unsigned long long)f,native[8][0],native[8][1],native[8][2],world[0],world[1],world[2],pt.sun[0],pt.sun[1],pt.sun[2],native[6][0],sources[0]);
            }
        }
        if (cfg_env("XCX_PT_COMPARE")) {
            uint64_t f=__atomic_load_n(&gfx_counters.frames,__ATOMIC_RELAXED)+1;
            if (f>=1000 && !(f%16)) rt_log("pt light %llu mode=%d view=%d key %.6g %.6g %.6g %.6g dir %.6g %.6g %.6g other %.6g %.6g %.6g gamma %.6g lift %.6g fogK %.6g",
                (unsigned long long)f,pt.v.MODE,pt.v.VIEW,native[8][0],native[8][1],native[8][2],native[8][3],
                native[10][0],native[10][1],native[10][2],native[9][0],native[9][1],native[9][2],native[6][0],native[6][1],sources[3]);
        }
    }
    if (!vk_rt_resources_reserve(resources_owner,sizeof coverage+stencil_bytes,&bindings->coverage)) return 0;
    vkCmdUpdateBuffer(ex->cb,bindings->coverage.buffer,bindings->coverage.offset,sizeof coverage,&coverage);
    if (stencil_bytes) {
        VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
            .srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_TRANSFER_BIT,.dstAccessMask=VK_ACCESS_2_TRANSFER_READ_BIT};
        VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
        vkCmdPipelineBarrier2(ex->cb,&dependency);
        VkBufferImageCopy copy={.bufferOffset=bindings->coverage.offset+sizeof coverage,
            .imageSubresource={VK_IMAGE_ASPECT_STENCIL_BIT,ex->depth.level,ex->depth.base_layer,1},
            .imageExtent={ex->pass_w,ex->pass_h,1}};
        vkCmdCopyImageToBuffer(ex->cb,ex->depth.image,VK_IMAGE_LAYOUT_GENERAL,bindings->coverage.buffer,1,&copy);
    }
    return 1;
}

static VkDescriptorSet alloc_set(VkExec *ex, VkDescriptorSetLayout layout) {
    CbRes *r = cb_res(ex);
    VkCtx *c = vk_ctx();
    for (int attempt = 0; attempt < 2; attempt++) {
        if (r->npools) {
            VkDescriptorSetAllocateInfo ai = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_SET_ALLOCATE_INFO,
                                              .descriptorPool = r->pools[r->npools - 1], .descriptorSetCount = 1,
                                              .pSetLayouts = &layout};
            VkDescriptorSet set;
            VkResult res = vkAllocateDescriptorSets(c->device, &ai, &set);
            if (res == VK_SUCCESS) return set;
            if (res != VK_ERROR_OUT_OF_POOL_MEMORY && res != VK_ERROR_FRAGMENTED_POOL) rt_fatal("vk: descriptor set allocation failed (%d)", (int)res);
        }
        static const VkDescriptorPoolSize sizes[] = {
            {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 4096}, {VK_DESCRIPTOR_TYPE_STORAGE_BUFFER, 2048},
            {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 4096}, {VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE, 1024},
            {VK_DESCRIPTOR_TYPE_STORAGE_IMAGE, 1024}, {VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER, 256},
            {VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER, 256}};
        VkDescriptorPoolCreateInfo pi = {.sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO, .maxSets = 256,
                                         .poolSizeCount = sizeof sizes / sizeof sizes[0], .pPoolSizes = sizes};
        if (r->npools == r->cpools) r->pools = grow(r->pools, &r->cpools, sizeof *r->pools);
        VkDescriptorPool pool = VK_NULL_HANDLE;
        plat_mutex_lock(&spare_lock);
        if (nspare_pool) pool = spare_pool[--nspare_pool];
        plat_mutex_unlock(&spare_lock);
        if (!pool && vkCreateDescriptorPool(c->device, &pi, NULL, &pool) != VK_SUCCESS) rt_fatal("vk: descriptor pool failed");
        r->pools[r->npools++] = pool;
    }
    rt_fatal("vk: descriptor set allocation failed twice");
    return VK_NULL_HANDLE;
}

static void support_in(const VkExec *ex, float in[3]) {   // what support_fill reads: viewport size, point size
    in[0] = ex->in_pass && ex->has_vp ? ex->vp[0][2] : (float)ex->pass_w;
    in[1] = ex->in_pass && ex->has_vp ? ex->vp[0][3] : (float)ex->pass_h;
    in[2] = ex->point_size > 0 ? ex->point_size : 1.0f;
}

static void support_fill(uint8_t *b, float w, float h, float point_size) {
    memset(b, 0, SUPPORT_BYTES);
    float inv[4] = {w > 0 ? 2.0f / w : 0, h > 0 ? 2.0f / h : 0, 0, 0}, size[4] = {w, h, 0, 0};
    memcpy(b + 144, inv, 16);
    memcpy(b + 160, size, 16);
    const float one = 1.0f;
    memcpy(b + 1392, &point_size, 4);   // point_size (translator patch 0008): vertex shaders that write none output it
    for (int i = 0; i < 73; i++) memcpy(b + 192 + 16 * i, &one, 4);   // render scale 1: the host renders at guest size
    if (vk_hdr_wanted()) {   // read by the HDR tonemap only (shaders/hdr_tonemap.frag), which declares it past the translator's
        float hdr[4];
        vk_hdr_support(hdr);
        memcpy(b + 1408, hdr, 16);
    }
    // A negative mode selects the Full replacement SDR shoulder. The
    // positive HDR10 mode and all non-Full views keep their existing curves.
    if (pt.ui && pt.v.ENABLE && pt.v.MODE && !pt.v.VIEW && pt.v.ROLLOFF && !vk_hdr_active()) {
        float mode=-1;
        memcpy(b+1420,&mode,sizeof mode);
    }
}

// XCX_BIND_STATS=1: bindings and descriptors per draw of each stage (Task 2.2's choice of the pushed stage), and how
// often a draw repeats the previous one, logged every 20000 draws: pushes recorded and skipped, allocated sets written
// and reused, stage texture-type recomputations (answers_for), draws with the previous draw's program, bound state
// and textures (shaders and pipeline would be the same) and those that also have its buffers and viewport (all
// descriptors would be the same). BS is declared beside DS.
static int bind_stats_on(void) {
    if (BS.on < 0) {
        const char *e = cfg_get("XCX_BIND_STATS");
        BS.on = e && *e && strcmp(e, "0");
    }
    return BS.on;
}

static void bind_stats(const VkPipeInfo *info) {
    if (!bind_stats_on() || info->bind_point != VK_PIPELINE_BIND_POINT_GRAPHICS) return;
    for (uint32_t i = 0; i < info->n_bindings; i++) {
        const VkPipeBinding *b = &info->bindings[i];
        int fs = info->n_sets > 1 ? b->set : !(b->stages & VK_SHADER_STAGE_VERTEX_BIT);
        BS.bind[fs]++, BS.desc[fs] += b->count ? b->count : 1;
    }
    if (++BS.draws % 20000 == 0) {
        double d = (double)BS.draws;
        rt_log("vk_exec: per draw over %llu draws: vertex %.2f bindings %.2f descriptors, fragment %.2f bindings %.2f descriptors",
               (unsigned long long)BS.draws, BS.bind[0] / d, BS.desc[0] / d, BS.bind[1] / d, BS.desc[1] / d);
        rt_log("vk_exec: per draw: pushes %.3f skipped %.3f, sets written %.3f reused %.3f, texture types %.3f; "
               "same program and state as the draw before %.3f, also same buffers %.3f; descriptor builds skipped %.3f",
               BS.push / d, BS.push_skip / d, BS.set_new / d, BS.set_reuse / d, BS.ac_miss / d, BS.same_prog / d,
               BS.same_all / d, BS.bind_skip / d);
        rt_log("vk_exec: per draw: shader memo hits %.3f (misses with the same shaders %.3f), pipeline memo hits %.3f "
               "(misses with the same pipeline %.3f), recent-state table hits %.3f, dynamic state recorded %.3f",
               BS.sm_hit / d, BS.sm_same / d, BS.pm_hit / d, BS.pm_same / d, BS.pmt_hit / d, BS.dyn_set / d);
    }
}

// The bound state a draw reads, compared with the previous draw's (XCX_BIND_STATS only).
static void repeat_stats(const VkExec *ex, const VkPipeInfo *info) {
    static struct {
        const prog_t *prog;
        VkPipeState pipe;
        uint64_t tex[2][128], img[2][32];
        const VkPipeInfo *info;
        p_bind_buf ubo[2][18], ssbo[2][16];
        float vp[6], point_size;
    } last, cur;
    if (!bind_stats_on()) return;
    memset(&cur, 0, sizeof cur);
    cur.prog = ex->prog, cur.pipe = ex->pipe, cur.info = info;
    const int st[2] = {NVN_STAGE_VS, NVN_STAGE_FS};
    for (int k = 0; k < 2; k++) {
        memcpy(cur.tex[k], ex->tex[st[k]], sizeof cur.tex[k]), memcpy(cur.img[k], ex->img[st[k]], sizeof cur.img[k]);
        memcpy(cur.ubo[k], ex->ubo[st[k]], sizeof cur.ubo[k]), memcpy(cur.ssbo[k], ex->ssbo[st[k]], sizeof cur.ssbo[k]);
    }
    memcpy(cur.vp, ex->vp[0], sizeof cur.vp), cur.point_size = ex->point_size;
    size_t prog_part = offsetof(typeof(cur), info);
    if (!memcmp(&cur, &last, prog_part)) {
        BS.same_prog++;
        if (!memcmp((const char *)&cur + prog_part, (const char *)&last + prog_part, sizeof cur - prog_part)) BS.same_all++;
    }
    last = cur;
}

static int push_skip_on(void) {   // XCX_PUSH_SKIP=0: every graphics draw pushes its set again
    static int on = -1;
    if (on < 0) {
        on = cfg_bool("XCX_PUSH_SKIP");
    }
    return on;
}

// A graphics draw whose descriptor inputs equal the previous graphics draw's in this command buffer skips building its
// sets: every write would be the same, the push would be skipped and the allocated set reused without a bind (about a
// quarter of field and monsters2 draws, XCX_BIND_STATS). The inputs, compared and stored in place, are what
// bind_resources and its helpers read beyond the pipeline info's fixed bindings and Z's stand-ins:
// - the info (bindings, layouts), the program and its serial (the compiler-constant range of UBO slot 1);
// - vk_texture_slots_gen, vk_texture_epoch (a slot's image, view and once-per-submit storage check), vk_sampler_gen;
// - vk_mem_gen (buffer and offset of a span, mirror creation and per-submission sync);
// - the images in the feedback layout (the sampled layout);
// - per binding: the support inputs, c0's storage table and base instance, the bound uniform and storage ranges, the
//   texture and image handles (RsList; compared only when a bind op ran since the last draw, bind_gen);
// - storage buffer addresses read from user uniform blocks (RsList.p, ubo_ptr): compared on every draw, since the
//   block's contents change without a bind op.
// The side effects of a build repeat as no-ops in the same command buffer and submission: c0 and support buffers kept
// in B, note_written's ranges, vk_mem_gpu_wrote's write-backs, the per-submission mirror sync and dirty census note,
// the views cached per submission. The census counts are added again. A build that copied guest bytes into transient
// memory (an unaligned host range) is never skipped after: the copy may differ. B.res_valid says the sets bound hold
// the last build; vk_exec_draw_new_cb's memset clears it, and every build clears it until it ends.
// XCX_BIND_SKIP=0 builds every draw; =check builds every draw and stops when a draw with equal inputs gets other
// writes, census counts or descriptor commands.
static int bind_skip_on(void) {
    if (RS.on < 0) {
        const char *e = cfg_value("XCX_BIND_SKIP");
        RS.on = !strcmp(e, "check") ? 2 : strcmp(e, "0") != 0;
        if (RS.on != 1) rt_log("vk_exec: descriptor build skip %s", RS.on ? "check" : "off");
    }
    return RS.on;
}

static void rs_add(RsRange *r, uint32_t *n, const VkExec *ex, const void *at, size_t len) {
    uint32_t off = (uint32_t)((const uint8_t *)at - (const uint8_t *)ex);
    if (*n && r[*n - 1].off + r[*n - 1].len == off) r[*n - 1].len += (uint32_t)len;
    else r[(*n)++] = (RsRange){off, (uint32_t)len};
}

static const RsList *rs_list(const VkExec *ex, const VkPipeInfo *info) {
    if (info == rs_last) return rs_last_l;
    if (!rs_lists.klen) nvn_hm_init(&rs_lists, sizeof info);
    RsList *l = nvn_hm_get(&rs_lists, &info);
    if (!l) {
        static RsRange tmp[MAX_DESC];
        RsPtr ptr[RS_PTRS];
        uint32_t n = 0, nd = 0, np = 0;
        int sup = 0, c0 = 0, ok = 1;
        for (uint32_t i = 0; i < info->n_bindings && ok; i++) {
            const VkPipeBinding *b = &info->bindings[i];
            const GfxShaderRes *r = b->res;
            uint32_t cnt = b->count ? b->count : 1;
            if ((nd += cnt) > MAX_DESC) { ok = 0; break; }   // the build stops on it
            int st = nvn_stage_of(b->stage);
            if (b->kind == VK_PIPE_SUPPORT) {
                sup = 1;
            } else if (b->kind == GFX_RES_UBO) {
                for (uint32_t k = 0; k < cnt; k++) {
                    int slot = r->slot + (int)k;
                    if (slot == 0 && c0_on()) c0 = 1, rs_add(tmp, &n, ex, ex->ssbo[st], sizeof ex->ssbo[st]);
                    else if (slot >= 3 && slot - 3 < 18) rs_add(tmp, &n, ex, &ex->ubo[st][slot - 3], sizeof(p_bind_buf));
                }   // slot 1: the program (bind_sig); others: the zero buffer
            } else if (b->kind == GFX_RES_SSBO) {   // every descriptor of the binding is the same range
                int ubo, slot = ssbo_slot(r, st, &ubo);
                if (slot >= 0 && slot < 16) {
                    rs_add(tmp, &n, ex, ubo ? &ex->ubo[st][slot] : &ex->ssbo[st][slot], sizeof(p_bind_buf));
                } else if (ubo_ptr_res(r)) {
                    if (np == RS_PTRS) { ok = 0; break; }
                    rs_add(tmp, &n, ex, &ex->ubo[st][r->cbuf_slot - 3], sizeof(p_bind_buf));
                    ptr[np++] = (RsPtr){st, r};
                }
            } else if ((b->kind == GFX_RES_TEX || b->kind == GFX_RES_IMG) && b->type != VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER &&
                       b->type != VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER) {
                int img = b->kind == GFX_RES_IMG, cap = img ? 32 : 128;
                for (uint32_t k = 0; k < cnt; k++) {
                    int slot = r->slot + (int)k;
                    if (slot >= 0 && slot < cap) rs_add(tmp, &n, ex, img ? &ex->img[st][slot] : &ex->tex[st][slot], 8);
                }
            }
        }
        uint64_t bytes = 0;
        for (uint32_t i = 0; i < n; i++) bytes += tmp[i].len;
        if (bytes > RS_BYTES) ok = 0;
        l = malloc(sizeof *l + sizeof *tmp * n);
        if (!l) rt_fatal("vk: out of memory");
        l->n = n, l->bytes = (uint32_t)bytes, l->sup = (uint8_t)sup, l->c0 = (uint8_t)c0, l->ok = (uint8_t)ok;
        l->np = (uint8_t)np;
        memcpy(l->p, ptr, sizeof *ptr * np);
        memcpy(l->r, tmp, sizeof *tmp * n);
        nvn_hm_put(&rs_lists, &info, l);
    }
    rs_last = info, rs_last_l = l;
    return l;
}

// The signature of a graphics draw's descriptor inputs into RS; 1 when it equals the stored one. The bound-slot bytes
// are compared only when a bind op ran since they were stored or the pipeline changed: otherwise they are the same.
// Check mode compares them anyway and stops when the bind op generation said they could not differ but they do.
static int bind_sig(const VkExec *ex, const VkPipeInfo *info) {
    const RsList *l = rs_list(ex, info);
    if (!l->ok) return RS.hn = 0, RS.info = NULL, 0;
    uint64_t *h = RS.h, diff = 0;
    uint32_t n = 0;
#define PUT(v) do { uint64_t v_ = (uint64_t)(v); diff |= h[n] ^ v_; h[n++] = v_; } while (0)
    PUT((uintptr_t)info);
    PUT((uintptr_t)ex->prog);
    PUT(ex->prog->serial);
    PUT((uint64_t)vk_texture_slots_gen() << 32 | vk_texture_epoch());
    PUT((uint64_t)vk_sampler_gen() << 32 | (uint32_t)ex->nfbl);
    PUT(vk_mem_gen() + vk_usnap_gen());   // both only grow
    for (int i = 0; i < ex->nfbl && i < 9; i++) PUT((uintptr_t)ex->fbl_img[i]);
    if (l->sup) {
        float in[3];
        support_in(ex, in);
        uint64_t a;
        uint32_t ps;
        memcpy(&a, in, 8), memcpy(&ps, &in[2], 4);
        PUT(a);
        PUT(ps);
    }
    if (l->c0) PUT(c0_binst);
    for (int i = 0; i < l->np; i++) PUT(ubo_ptr(ex, l->p[i].st, l->p[i].res));
#undef PUT
    diff |= n != RS.hn;
    RS.hn = n;
    int fast = RS.info == info && RS.gen == bind_gen;
    if (fast && RS.on != 2) return !diff;
    const uint8_t *e = (const uint8_t *)ex;
    uint8_t *d = RS.body;
    int bd = 0;
    for (uint32_t i = 0; i < l->n; i++) {
        const RsRange *r = &l->r[i];
        if (!bd && memcmp(d, e + r->off, r->len)) bd = 1;
        if (bd) memcpy(d, e + r->off, r->len);
        d += r->len;
    }
    if (fast && bd) rt_fatal("vk_exec: descriptor build skip check: bound slots changed without a bind op");
    RS.info = info, RS.gen = bind_gen;
    return !diff && !bd;
}

// Writes allocated set s from its packed descriptors d (bytes of them): through the layout's update template, made by
// the recorder thread ahead of the bind that follows in cb (rec_update_tpl), or with the write structs w[i0..i1) when
// it has none.
static void write_set(VkCommandBuffer cb, const VkPipeInfo *info, uint32_t s, VkDescriptorSet set, const VkDescSlot *d,
                      uint32_t bytes, VkWriteDescriptorSet *w, uint32_t i0, uint32_t i1) {
    if (i1 == i0) return;
    if (info->tpl[s]) {
        rec_update_tpl(vk_pipeline_update_tpl_fn(), cb, vk_ctx()->device, set, info->tpl[s], d, bytes);
        return;
    }
    for (uint32_t k = i0; k < i1; k++) w[k].dstSet = set;
    vkUpdateDescriptorSets(vk_ctx()->device, i1 - i0, w + i0, 0, NULL);
}

// Writes the pipeline's sets from the bound state: set 0, and set 1 with independent layouts. Each is pushed into the
// command buffer, or allocated, written and bound; a graphics set whose contents equal the last one allocated for that
// set number in this command buffer is reused, and bound again only when another layout or a push came between. A
// graphics push equal to the last one at its set number, with no other layout or bind between, is not recorded.
// The descriptors go into one packed array d, a VkDescSlot per descriptor in binding order, which a set's update
// template reads directly (VkPipeInfo.tpl); write structs are filled only when a set has no template.
static void bind_resources(VkExec *ex, const VkPipeInfo *info) {
    static VkWriteDescriptorSet w[MAX_BINDINGS];
    static VkDescSlot d[MAX_DESC];
    static VkBufferView bv[MAX_DESC];
    if (info->n_bindings > MAX_BINDINGS) rt_fatal("vk: %u descriptor bindings exceed the replay's %d", info->n_bindings, MAX_BINDINGS);
    bind_stats(info);
    int gfx = info->bind_point == VK_PIPELINE_BIND_POINT_GRAPHICS;
    int skip = gfx ? bind_skip_on() : 0, same = 0, was_valid = B.res_valid;
    static int compare=-1;
    if (compare<0) { const char *v=getenv("XCX_PT_COMPARE");compare=v && atoi(v)>0; }
    static int report_gain=-1;
    if (report_gain<0) report_gain=getenv("XCX_PT_LOG_EXPOSURE")!=NULL;
    int inspect_gain=(compare || report_gain) && gfx && vk_hdr_is_tonemap(ex,info);
    if (inspect_gain) skip=0;
    if (skip) {
        same = bind_sig(ex, info);
        if (same && was_valid && skip == 1) {
            for (int i = 0; i < RS.ncnt; i++) vk_mem_count(RS.cnt[i].cls, RS.cnt[i].use, RS.cnt[i].bytes);
            BS.bind_skip++;
            ex->recorded++;
            return;
        }
        B.res_valid = 0;   // until the build below ends
        if (skip == 2) memcpy(RS.pcnt, RS.cnt, sizeof RS.cnt), RS.pncnt = RS.ncnt;
        RS.rec = 1, RS.ncnt = 0, RS.cnt_over = 0, RS.volatile_ = 0, RS.cmds = 0;
    }
    uint32_t n_sets = info->n_sets ? info->n_sets : 1;
    uint32_t lo[2] = {0, 0}, hi[2] = {0, 0}, d0[2] = {0, 0};   // bindings [lo, hi) and first descriptor per set
    int need_w = 0;                                             // a set without a template: fill the write structs
    for (uint32_t s = 0, i0 = 0; s < n_sets; s++) {
        uint32_t i1 = i0;
        while (i1 < info->n_bindings && (n_sets == 1 || info->bindings[i1].set == s)) i1++;
        lo[s] = i0, hi[s] = i1, i0 = i1;
        if (i1 > lo[s] && !info->tpl[s]) need_w = 1;
    }
    uint32_t nd = 0;
    for (uint32_t i = 0; i < info->n_bindings; i++) {
        const VkPipeBinding *b = &info->bindings[i];
        const GfxShaderRes *r = b->res;
        uint32_t cnt = b->count ? b->count : 1;
        if (nd + cnt > MAX_DESC) rt_fatal("vk: %u descriptors exceed the replay's %d", nd + cnt, MAX_DESC);
        if (n_sets == 2 && i == lo[1]) d0[1] = nd;
        VkDescSlot *o = &d[nd];
        int st = nvn_stage_of(b->stage), kind = 0;   // kind: 0 buffer, 1 image, 2 texel buffer view
        if (b->kind == VK_PIPE_SUPPORT) {
            float in[3];
            support_in(ex, in);
            if (!B.sup_valid || memcmp(in, B.sup_in, sizeof in)) {   // support_fill reads only these
                uint8_t tmp[SUPPORT_BYTES];
                support_fill(tmp, in[0], in[1], in[2]);
                memcpy(B.sup_in, in, sizeof in);
                if (!B.sup_valid || memcmp(tmp, B.support, SUPPORT_BYTES)) {   // a new buffer only when the contents changed
                    VkBuffer sb;
                    VkDeviceSize so;
                    memcpy(scratch(ex, SUPPORT_BYTES, &sb, &so), tmp, SUPPORT_BYTES);
                    memcpy(B.support, tmp, SUPPORT_BYTES);
                    B.sup_buf = sb, B.sup_off = so, B.sup_valid = 1;
                }
            }
            o->buffer = (VkDescriptorBufferInfo){B.sup_buf, B.sup_off, SUPPORT_BYTES};
        } else if (b->kind == GFX_RES_UBO) {
            for (uint32_t k = 0; k < cnt; k++) o[k].buffer = ubo_info(ex, st, r->slot + (int)k);
            // Lock exposure only in the controlled comparison. Reuse the
            // settled Standard gain. Never patch the game's uniform memory.
            if (inspect_gain && st==NVN_STAGE_FS && r->slot==3 && cnt==1) {
                uint64_t f=__atomic_load_n(&gfx_counters.frames,__ATOMIC_RELAXED)+1;
                const p_bind_buf *slot=&ex->ubo[st][0];
                uint64_t bytes=slot->size<o->buffer.range?slot->size:o->buffer.range;
                const uint8_t *u=(compare?f>=1072:!(f%8)) && bytes>=32 && bytes<=65536?vk_usnap_bytes(slot->addr,bytes):NULL;
                if (u) {
                    float gain;memcpy(&gain,u+16,sizeof gain);
                    static float locked;
                    if (report_gain) rt_log("pt metering frame=%llu gain=%.8g",(unsigned long long)f,gain);
                    if (compare && !locked && isfinite(gain) && gain>0) locked=gain;
                    if (compare && locked>0) {
                        uint8_t *copy=scratch(ex,bytes,&o->buffer.buffer,&o->buffer.offset);
                        memcpy(copy,u,bytes);memcpy(copy+16,&locked,sizeof locked);
                        o->buffer.range=bytes;
                        rt_log("pt exposure %llu original %.9g locked %.9g",(unsigned long long)f,gain,locked);
                    }
                }
            }
        } else if (b->kind == GFX_RES_SSBO) {
            for (uint32_t k = 0; k < cnt; k++) o[k].buffer = ssbo_info(ex, st, r, r->flags & 1);
        } else if (b->kind == GFX_RES_TEX || b->kind == GFX_RES_IMG) {
            int img = b->kind == GFX_RES_IMG;
            if (b->type == VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER || b->type == VK_DESCRIPTOR_TYPE_STORAGE_TEXEL_BUFFER) {
                kind = 2;
                for (uint32_t k = 0; k < cnt; k++) {   // buffer textures are not replayed yet
                    o[k].w[0] = 0, o[k].w[1] = 0, o[k].w[2] = 0;
                    o[k].view = Z.zview;
                    if (need_w) bv[nd + k] = Z.zview;
                }
            } else {
                kind = 1;
                vk_texture_lock();   // tex_info looks up with the texture lock held
                for (uint32_t k = 0; k < cnt; k++) {
                    int slot = r->slot + (int)k;
                    uint64_t h = 0;
                    if (img) h = slot >= 0 && slot < 32 ? ex->img[st][slot] : 0;
                    else h = slot >= 0 && slot < 128 ? ex->tex[st][slot] : 0;
                    VkImage im = VK_NULL_HANDLE;
                    tex_info(ex, r, h, img, r->separate, &o[k].image, &im);
                    if (vk_ao_swap_image && im == vk_ao_swap_image && !img) vk_ao_swap(&o[k].image);   // Strong (vk_ao.c)
                    o[k].w[2] = (uint32_t)o[k].image.imageLayout;   // zero the tail padding
                }
                vk_texture_unlock();
            }
        } else {
            rt_fatal("vk: binding %u has an unknown kind %d", (unsigned)b->binding, (int)b->kind);
        }
        if (need_w) {
            w[i] = (VkWriteDescriptorSet){.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET,
                                          .dstBinding = b->binding, .descriptorCount = cnt, .descriptorType = b->type};
            if (kind == 0) w[i].pBufferInfo = &o->buffer;   // a VkDescSlot is as large as either info struct
            else if (kind == 1) w[i].pImageInfo = &o->image;
            else w[i].pTexelBufferView = &bv[nd];
        }
        nd += cnt;
    }
    // A set 1 without bindings (a fragment shader with no resources) starts after every descriptor; left at 0, set 0's
    // template data would be sized 0 and the driver would read whatever follows the recorded command.
    if (n_sets == 2 && lo[1] == info->n_bindings) d0[1] = nd;
    // Under the validation layer, a new graphics layout binds set 1 before set 0 is pushed or bound. The layer (SDK
    // 1.4.363, PipelineLayoutCompatDef::operator==) takes any two INDEPENDENT_SETS layouts as compatible, so
    // vkCmdPushDescriptorSetKHR keeps the push set it made for an earlier layout and drops writes to bindings that
    // layout lacks (false VUID-vkCmdDrawIndexed-None-08114, then an access violation inside the layer). A bind at set 1
    // disturbs set 0 by its canonical id, which drops the layer's push set: the push after it gets a new one.
    int set1_first = 0;
    if (gfx && info->layout != B.ds_layout) {   // another layout: sets bound before may be disturbed
        B.ds_layout = info->layout;
        B.ds_bound[0] = B.ds_bound[1] = VK_NULL_HANDLE;
        B.ds_pushed[0] = B.ds_pushed[1] = 0;
        set1_first = n_sets == 2 && vk_ctx()->validation;
    }
    for (uint32_t k = 0; k < n_sets; k++) {
        uint32_t s = set1_first ? 1 - k : k, i0 = lo[s], i1 = hi[s];
        const VkDescSlot *ds = &d[d0[s]];
        uint32_t dbytes = (uint32_t)(((s + 1 < n_sets ? d0[s + 1] : nd) - d0[s]) * sizeof *d);
        if (s && i1 == i0) {               // no fragment stage: set 1 is empty and unused
            if (set1_first) {              // bound only to drop the layer's push set (comment above)
                VkDescriptorSet set = alloc_set(ex, info->set_layout1);
                vkCmdBindDescriptorSets(ex->cb, info->bind_point, info->layout, 1, 1, &set, 0, NULL);
                B.ds_bound[1] = set, B.ds_pushed[1] = 0;
                RS.cmds++;
            }
            continue;
        }
        if (s ? info->push1 : info->push) {
            uint32_t n = gfx && push_skip_on() ? dbytes : 0;
            if (n && B.ds_pushed[s] && DS.pn[s] == n && !memcmp(DS.psig[s], ds, n)) {
                BS.push_skip++;
                continue;
            }
            if (info->tpl[s]) rec_push_tpl(vk_pipeline_push_tpl_fn(), ex->cb, info->tpl[s], info->layout, s, ds, dbytes);
            else rec_push(vk_pipeline_push_fn(), ex->cb, info->bind_point, info->layout, s, i1 - i0, w + i0);
            BS.push++;
            RS.cmds++;
            if (gfx) {
                B.ds_bound[s] = VK_NULL_HANDLE, B.ds_pushed[s] = n != 0;
                if (n) DS.pn[s] = n, memcpy(DS.psig[s], ds, n);
            }
        } else if (!gfx || s > 1) {
            VkDescriptorSet set = alloc_set(ex, s ? info->set_layout1 : info->set_layout);
            write_set(ex->cb, info, s, set, ds, dbytes, w, i0, i1);
            vkCmdBindDescriptorSets(ex->cb, info->bind_point, info->layout, s, 1, &set, 0, NULL);
        } else {
            VkDescriptorSetLayout sl = s ? info->set_layout1 : info->set_layout;
            VkDescriptorSet set = B.ds_last[s];
            if (!set || B.ds_last_layout[s] != sl || DS.n[s] != dbytes || memcmp(DS.sig[s], ds, dbytes)) {
                set = alloc_set(ex, sl);
                write_set(ex->cb, info, s, set, ds, dbytes, w, i0, i1);
                B.ds_last[s] = set, B.ds_last_layout[s] = sl, DS.n[s] = dbytes;
                memcpy(DS.sig[s], ds, dbytes);
                BS.set_new++;
                RS.cmds++;
            } else {
                BS.set_reuse++;
            }
            if (B.ds_bound[s] != set) {
                vkCmdBindDescriptorSets(ex->cb, info->bind_point, info->layout, s, 1, &set, 0, NULL);
                B.ds_bound[s] = set, B.ds_pushed[s] = 0;
                RS.cmds++;
            }
        }
    }
    if (skip) {
        RS.rec = 0;
        // An equal next draw records nothing when every push set holds its push (XCX_PUSH_SKIP on) and nothing made
        // the build unrepeatable; allocated sets are always bound to the one written last.
        int valid = !RS.volatile_ && !RS.cnt_over && RS.hn;
        for (uint32_t s = 0; s < n_sets; s++)
            if (hi[s] > lo[s] && (s ? info->push1 : info->push) && !B.ds_pushed[s]) valid = 0;
        if (skip == 2) {   // with the pipeline info equal (bind_sig), the packed descriptors determine every write
            uint32_t n = (uint32_t)(nd * sizeof *d);
            int wr = n != RS.ckn || memcmp(RS.ck, d, n);
            int cn = RS.ncnt != RS.pncnt || memcmp(RS.cnt, RS.pcnt, sizeof RS.cnt[0] * (size_t)RS.ncnt);
            if (same && was_valid && (wr || cn || RS.cmds))
                rt_fatal("vk_exec: descriptor build skip check: a draw of program %llu with the inputs of the previous one "
                         "gets %s", (unsigned long long)ex->prog->serial,
                         RS.cmds ? "descriptor commands" : wr ? "other writes" : "other census counts");
            if (same && was_valid) BS.bind_skip++;   // the draws a skip would have spared, compared instead
            RS.ckn = n;
            memcpy(RS.ck, d, n);
        }
        B.res_valid = valid;
    }
    ex->recorded++;
}

// ---- draws

static void bind_pipeline(VkExec *ex, VkPipelineBindPoint bp, VkPipeline p) {
    int k = bp == VK_PIPELINE_BIND_POINT_COMPUTE;
    if (B.pipe[k] == p) return;
    vkCmdBindPipeline(ex->cb, bp, p);
    ex->recorded++;
    B.pipe[k] = p;
    if (!k) B.st_valid = 0;
}

VkViewport vk_exec_draw_viewport(VkExec *ex) {
    float x = 0, y = 0, w = (float)ex->pass_w, h = (float)ex->pass_h;
    if (ex->has_vp) x = ex->vp[0][0], y = ex->vp[0][1], w = ex->vp[0][2], h = ex->vp[0][3];
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    VkViewport v = {x, y + h, w, -h, ex->depth_range[0], ex->depth_range[1]};   // the y flip: negative height
    vk_dlss_viewport(&v);   // the scene's draws move by the DLSS jitter
    return v;
}

static void record_fixed(VkExec *ex) {
    VkCommandBuffer cb = ex->cb;
    if (ex->dirty & VK_EXEC_DIRTY_VIEWPORT) {
        VkViewport v = vk_exec_draw_viewport(ex);
        vkCmdSetViewportWithCount(cb, 1, &v);
        ex->recorded++;
    }
    if (ex->dirty & VK_EXEC_DIRTY_SCISSOR) {
        VkRect2D r = vk_exec_scissor(ex);
        vkCmdSetScissorWithCount(cb, 1, &r);
        ex->recorded++;
    }
    if (ex->dirty & VK_EXEC_DIRTY_DEPTH_BIAS) {
        vkCmdSetDepthBias(cb, ex->poly_offset.units, ex->poly_offset.clamp, ex->poly_offset.factor);
        ex->recorded++;
    }
    if (ex->dirty & VK_EXEC_DIRTY_BLEND_CONST) {
        vkCmdSetBlendConstants(cb, ex->blend_color);
        ex->recorded++;
    }
    if (ex->dirty & VK_EXEC_DIRTY_STENCIL) {
        for (int f = 0; f < 2; f++) {
            VkStencilFaceFlags face = f ? VK_STENCIL_FACE_BACK_BIT : VK_STENCIL_FACE_FRONT_BIT;
            vkCmdSetStencilCompareMask(cb, face, ex->st_vmask[f]);
            vkCmdSetStencilWriteMask(cb, face, ex->st_wmask[f]);
            vkCmdSetStencilReference(cb, face, ex->st_ref[f]);
            ex->recorded += 3;
        }
    }
    ex->dirty = 0;
}

static void bind_vertex_buffers(VkExec *ex) {
    VkBuffer vb[17];
    VkDeviceSize vo[17], vsz[17], vstr[17];
    int vcls[17] = {0};
    void *vpool[17] = {0};
    int dyn = vk_pipeline_vertex_input_dynamic();
    // A stream whose range is the one its bound buffer was resolved from, with no pool or mirror change since
    // (vk_mem_gen, read before any resolve), resolves to that buffer again: most draws change one stream or none.
    uint64_t gen = vk_mem_gen();
    int same_gen = B.vb_valid && B.vgen == gen;
    for (int b = 0; b < 17; b++) {
        vb[b] = Z.zbuf, vo[b] = 0, vsz[b] = ZERO_BYTES, vstr[b] = b < 16 ? ex->pipe.vstream[b].stride : 0;
        if (b == VK_PIPE_ZERO_BINDING) continue;
        const NVNbufferRange *r = &ex->vbuf[b];
        if (same_gen && B.vin[b].address == r->address && B.vin[b].size == r->size) {
            vb[b] = B.vb[b], vo[b] = B.vo[b], vsz[b] = B.vsz[b], vcls[b] = B.vcls[b], vpool[b] = B.vpool[b];
            continue;
        }
        VkMemSpan sp;
        if (!r->address || !vk_mem_resolve(r->address, 1, &sp)) continue;
        VK_MEM_USE(sp);
        uint64_t n = r->size && r->size < sp.avail ? r->size : sp.avail;
        vb[b] = sp.buffer, vo[b] = sp.offset, vsz[b] = n, vcls[b] = sp.cls, vpool[b] = sp.pool;
    }
    memcpy(B.vcls, vcls, sizeof vcls), memcpy(B.vpool, vpool, sizeof vpool);
    memcpy(B.vin, ex->vbuf, sizeof B.vin);
    B.vgen = gen;
    if (B.vb_valid && !memcmp(B.vb, vb, sizeof vb) && !memcmp(B.vo, vo, sizeof vo) && !memcmp(B.vsz, vsz, sizeof vsz) &&
        (dyn || !memcmp(B.vstr, vstr, sizeof vstr)))
        return;
    vkCmdBindVertexBuffers2(ex->cb, 0, 17, vb, vo, vsz, dyn ? NULL : vstr);
    ex->recorded++;
    for (int b = 0; b < 17; b++)
        if (vcls[b]) vk_mem_count(vcls[b], VK_MUSE_VB, vsz[b]);
    if (rt_trace & RT_TRACE_PERF)
        for (int b = 0; b < 17; b++)
            if (vpool[b]) vk_mem_bound_note(vpool[b]);
    memcpy(B.vb, vb, sizeof vb), memcpy(B.vo, vo, sizeof vo), memcpy(B.vsz, vsz, sizeof vsz), memcpy(B.vstr, vstr, sizeof vstr);
    B.vb_valid = 1;
}

// XCX_PIPE_SKIP: which draws are skipped, rather than waited for, while their shaders or pipeline build.
// strict (0): only draws whose pass targets were all rendered in the previous presented frame; a pass with a target
//   that was not counts as one-shot and waits.
// any (1): also draws in a pass with at least one target rendered in the previous frame (a per-frame depth
//   buffer or g-buffer with a colour target the frame before did not use: half-resolution effect buffers in fights).
//   Passes with none (volumes, LUTs, shadow layers seen for the first time) still wait.
// fullscreen (2, default): as any, and full-screen draws into such passes are skipped instead of waiting from their
//   budget. A full-screen pass whose stage libraries are cold in the driver cache took 86 ms on average (up to 194 ms)
//   in a fight on an RX 9070: three frames in a row each spent the 50 ms budget, and some of the draws were skipped
//   after all. Skipping costs the pass for the frames until the pipeline is ready.
static int pipe_skip_mode(void) {
    static int mode = -1;
    if (mode < 0) {
        const char *e = cfg_value("XCX_PIPE_SKIP");
        mode = !strcmp(e, "strict") || !strcmp(e, "0") ? 0 : !strcmp(e, "fullscreen") || !strcmp(e, "2") ? 2 : 1;
        static const char *const what[3] = {"only draws into per-frame passes (XCX_PIPE_SKIP=strict)",
                                            "draws into passes with a target the previous frame rendered",
                                            "those and full-screen draws (XCX_PIPE_SKIP=fullscreen)"};
        rt_log("vk_exec: draws skipped while their pipeline builds: %s", what[mode]);
    }
    return mode;
}

// The previous draw's shaders, kept while its program, bound pipeline state, the vertex and fragment stages' first 32
// texture and image handles and every slot's resolution (vk_texture_slots_gen, read unlocked: a registration racing
// with it is ordered after this draw, as answers_for's own check would order it) stay the same: answers_for reads
// nothing else, so shader_for would return the same shaders. About 65% of field draws repeat them
// (XCX_BIND_STATS). XCX_SHADER_MEMO=0 turns it off; =check looks the shaders up on every hit too, and every slot's
// texture type in answers_for, and stops on a difference.
// tex_serial (bumped by every texture and image bind) equal to the key's means the handles were not rebound since
// they were compared, so the 1 KiB compare is skipped; a rebind to the same handles still matches by the compare.
typedef struct {
    const prog_t *prog;
    uint64_t serial;
    uint32_t gen, tex_serial;
    uint64_t tex[2][32], img[2][32];
    VkPipeState pipe;
} MemoKey;
static struct { int on, valid, has_fs; MemoKey k; const GfxShader *vs, *fs; } SM = {-1};

static void memo_key(const VkExec *ex, uint32_t gen, MemoKey *k) {
    k->prog = ex->prog, k->serial = ex->prog->serial, k->gen = gen, k->tex_serial = ex->tex_serial;
    memcpy(k->tex[0], ex->tex[NVN_STAGE_VS], sizeof k->tex[0]), memcpy(k->tex[1], ex->tex[NVN_STAGE_FS], sizeof k->tex[1]);
    memcpy(k->img[0], ex->img[NVN_STAGE_VS], sizeof k->img[0]), memcpy(k->img[1], ex->img[NVN_STAGE_FS], sizeof k->img[1]);
    memcpy(&k->pipe, &ex->pipe, sizeof k->pipe);
}

static int memo_match(const VkExec *ex, uint32_t gen, MemoKey *k) {
    if (k->prog != ex->prog || k->serial != ex->prog->serial || k->gen != gen || memcmp(&k->pipe, &ex->pipe, sizeof k->pipe))
        return 0;
    if (k->tex_serial == ex->tex_serial) return 1;
    if (memcmp(k->tex[0], ex->tex[NVN_STAGE_VS], sizeof k->tex[0]) || memcmp(k->tex[1], ex->tex[NVN_STAGE_FS], sizeof k->tex[1]) ||
        memcmp(k->img[0], ex->img[NVN_STAGE_VS], sizeof k->img[0]) || memcmp(k->img[1], ex->img[NVN_STAGE_FS], sizeof k->img[1]))
        return 0;
    k->tex_serial = ex->tex_serial;
    return 1;
}

static int shader_memo_on(void) {
    if (SM.on < 0) {
        const char *e = cfg_value("XCX_SHADER_MEMO");
        SM.on = !strcmp(e, "check") ? 2 : strcmp(e, "0") != 0;
    }
    return SM.on;
}

static struct { int on, valid; VkPipeState s; const VkPipeInfo *info; } PM = {-1};

// Behind PM, the pipelines of recent states (PMT, direct-mapped; a collision replaces): draws alternate between a few
// states (a shadow tile's casters, a G-buffer's materials), so about half of the draws missed the previous-draw memo
// and went through vk_pipeline_graphics_async's key, hash and lock for a pipeline found before. An entry holds the
// whole state and is compared whole, so it answers exactly as PM does; pipelines and their infos live until shutdown.
// The slot is picked from the fields that most often tell states apart.
#define PMT_N 1024
static struct { int valid; VkPipeState s; const VkPipeInfo *info; } PMT[PMT_N];

// The memos hold the pipeline found for a state under the layout mode at the time (vk_pipeline.c P.indep), which the
// state does not record: vk_pipeline_set_indep forgets them when the mode changes.
void vk_exec_draw_forget_pipelines(void) {
    PM.valid = 0;
    for (int i = 0; i < PMT_N; i++) PMT[i].valid = 0;
}

static uint32_t pmt_idx(const VkPipeState *s) {
    uint64_t ds, bl;
    memcpy(&ds, &s->ds, 8), memcpy(&bl, &s->blend[0], 8);
    uint64_t h = (uintptr_t)s->vs * 0x9E3779B97F4A7C15ull ^ (uintptr_t)s->fs * 0xC2B2AE3D27D4EB4Full;
    h ^= (ds ^ bl * 0x165667B19E3779F9ull ^ ((uint64_t)(uint32_t)s->color_fmt[0] << 32 | (uint32_t)s->depth_fmt) ^
          (uint64_t)s->prim << 56 ^ (uint64_t)s->chmask.mask << 24 ^ (uint64_t)s->vattr[0] << 40 ^ s->vstream[0].stride) *
         0xFF51AFD7ED558CCDull;
    return (uint32_t)(h >> 54) & (PMT_N - 1);
}

// XCX_DYN_DELTA=0: every draw whose state differs from the previous draw's records all of its dynamic state; on, only
// the commands whose values changed since the last ones recorded in this command buffer (about half of the draws
// change state, mostly one or two of the 20-odd commands).
static int dyn_delta_on(void) {
    static int on = -1;
    if (on < 0) on = cfg_bool("XCX_DYN_DELTA");
    return on;
}

static int pipe_memo_on(void) {
    if (PM.on < 0) PM.on = cfg_bool("XCX_PIPE_MEMO");
    return PM.on;
}

// Camera rain droplets (XCX_RAIN_DROPLETS, live, on by default). In rain the game draws round droplets (a 32x32
// six-frame flip book) in a small volume 1 to 4 m in front of the camera. They follow the view and, on screen, land on
// whatever is behind them, so they read as big blobs on distant ledges, more so at 1440p and 4K. Off skips those draws;
// the falling rain and the splashes on the ground near the player are other effects and stay.
// The draws are recognised by their program, from the FNV-1a hash of its guest shader code (not of our translation,
// which changes with the translator), and by the 32x32x6 flip book in fragment slot 3: another effect in New LA uses
// the same program in clear weather with a 16x16x8 book and is left alone.
static uint64_t guest_fnv(const uint8_t *p, uint32_t n) {
    uint64_t h = 0xcbf29ce484222325ull;
    for (uint32_t i = 0; i < n; i++) h = (h ^ p[i]) * 0x100000001b3ull;
    return h;
}

// The game's draws the Effects rows look for, recognised by the FNV-1a hash of each program's guest shader code (2.0.0),
// not of our translation, which changes with the translator. One table and one memo for all of them, so a program is
// hashed once, whichever row asks first. A miss (another game version) only leaves the game's own draw.
// - The camera rain droplets (the Camera rain droplets row).
// - The sky's clouds (the depth of field, vk_bokeh.c vk_bokeh_clouds): one program draws them in their own pass into the
//   light target. A miss means no cloud mask: the clouds then count as sky and the Sky row decides for them.
// - Ambient occlusion (vk_ao.c): the occlusion (half size, into an RG8 target) and its two blurs, and the lighting
//   programs that read it (fragment slot 7) with c3[7].y as its floor: a day set and a night set by the hour, the same
//   on every continent and indoors (2026-11-22 census and later views); the night's fifth program has another block,
//   whose [7] changes with the hour, and is left as the game's.
// - Bloom (bloom_copy): the sum of the bloom's three blur levels (into the 640x360 bloom image at 1440p, before the draw
//   that adds it to the scene).
// The one rule for whether the Effects rows apply on this game build: only the 2.0.0 update was checked, and a build
// with any of its world-detail sites is taken for it. The menu grays the rows by it; the draws above also need their
// programs' hashes, which another build would not match, but the depth of field finds its draws by their targets, so
// vk_bokeh.c read_setting asks this too.
int rt_effects_available(void) { return rt_grass_available() || rt_crowd_available() || rt_objlod_available(); }

#define FX_AO_VS 0xabbcb083bd1f3d5full        // the full-screen vertex shader of the occlusion and its blurs
#define FX_BLOOM_VS 0xa48c2f85eb5c9004ull     // and of the bloom sum
#define FX_LIGHT_VS 0xb660f8fc9937fa19ull     // and of the lighting volumes, by day
#define FX_NIGHT_VS 0x75a1420393e6fa11ull     // and at night
static const struct { uint64_t fs; uint32_t len; uint64_t vs; } FX_PROG[] = {
    {0x8eaffeb44d1e1319ull, 1024, 0xbcfbcf458a0c3bfdull},   // FX_RAIN: the camera rain droplets
    {0x883703b13fd58ddeull, 512, 0xad39e80aac9a9174ull},    // FX_CLOUDS: the sky's clouds
    {0x126d0c01aa456aebull, 2304, FX_AO_VS},      // FX_AO: the occlusion
    {0x573ce30d9479469aull, 1024, FX_AO_VS},      // FX_AO_BLUR1: the blur across
    {0xb5cc3a5222c072b1ull, 768, FX_AO_VS},       // FX_AO_BLUR2: the blur down
    {0x6dd829724a6c17f2ull, 512, FX_BLOOM_VS},    // FX_BLOOM: the bloom sum
    {0x725cff79c5ea7637ull, 3328, FX_LIGHT_VS},   // FX_LIGHT..: the lighting programs, the day set
    {0xd9b93f8264728846ull, 3584, FX_LIGHT_VS},
    {0x9a2faefe74f5b3dcull, 3584, FX_LIGHT_VS},
    {0x8ae61fd1ebd4547aull, 3840, FX_LIGHT_VS},
    {0xcad7a5fbe9896e3eull, 4352, FX_LIGHT_VS},
    {0x85e6435e29d64192ull, 3328, FX_NIGHT_VS},   //   and the night set
    {0xf173f67683d60d85ull, 3328, FX_NIGHT_VS},
    {0x70a51d62960a0834ull, 3584, FX_NIGHT_VS},
    {0x3d261aac23257586ull, 3584, FX_NIGHT_VS},
};
enum { FX_NONE, FX_RAIN, FX_CLOUDS, FX_AO, FX_AO_BLUR1, FX_AO_BLUR2, FX_BLOOM, FX_LIGHT };   // FX_LIGHT and up: lighting

static int fx_program(VkExec *ex) {   // FX_*; kept per program serial
    static struct { uint64_t serial; int8_t kind; } memo[4096];
    uint64_t serial = ex->prog->serial;
    typeof(memo[0]) *m = &memo[(serial * 0x9E3779B97F4A7C15ull) >> 52];
    if (serial && m->serial == serial) return m->kind;
    const uint8_t *ctl, *code;
    uint32_t len;
    int kind = FX_NONE;
    if (find_stage(ex->prog, NVN_STAGE_FS, &ctl, &code, &len)) {
        uint64_t fh = 0;
        for (int i = 0; i < (int)(sizeof FX_PROG / sizeof FX_PROG[0]) && !kind; i++) {
            if (len != FX_PROG[i].len) continue;   // most programs differ in length: no hash for them
            if (!fh) fh = guest_fnv(code, len);
            if (fh != FX_PROG[i].fs) continue;
            const uint8_t *vc;
            uint32_t vl;
            if (find_stage(ex->prog, NVN_STAGE_VS, &ctl, &vc, &vl) && guest_fnv(vc, vl) == FX_PROG[i].vs) kind = i + 1;
        }
    }
    if (serial) m->serial = serial, m->kind = (int8_t)kind;
    return kind;
}

// 1 when the draw is the camera rain droplets and the setting hides them.
static int rain_droplets_hidden(VkExec *ex) {
    static unsigned ver = ~0u;
    static int off;
    if (cfg_version() != ver) {
        ver = cfg_version();
        int o = !cfg_bool("XCX_RAIN_DROPLETS");
        if (o != off) rt_log("rain droplets: %s", o ? "hidden" : "shown");
        off = o;
    }
    if (!off || fx_program(ex) != FX_RAIN) return 0;
    uint64_t h = ex->tex[NVN_STAGE_FS][3];
    view_t v;
    int hv = 0;
    const VkTexImage *t = h ? vk_texture_by_id(NVN_HANDLE_TEX(h), &v, &hv) : NULL;
    return t && t->width == 32 && t->height == 32 && t->depth == 6;
}

// XCX_HIDE_UI (test_hooks.c test_hooks_ui_hidden) skips the draws into a presented window image, which are the game's
// interface, except the one draw that brings the 3D scene into that image. Which draw that is depends on the path the
// scene takes (2.0.0, measured at 2560x1440, 2026-12-01):
// - Render scale "game", 50 or 75: the game's FXAA, which also scales the scene up, draws into the window image in a
//   pass of its own (vk_dlss.c, "where DLSS runs"). With DLSS on, DLSS has already written the image and skips it.
// - Render scale 100 (the "scenefull" patch, resolution.c scene_scale): FXAA (or DLSS) writes an image of its own, and
//   a plain full-screen copy then draws it into the window image as the first draw of the interface's pass.
//   (Measured with a log of the draws hide UI skipped, on a field view.)
// In both cases it is the frame's first draw into a window image. It is recognized by its program's guest code, as
// fx_program does, and kept only as that first draw, so an interface draw that shares one of the programs is still
// skipped. A frame counts from the present (vk_backend.c present_image calls vk_exec_hide_ui_frame), which runs in the
// order the draws are prepared, with or without the replay thread, as vk_dlss_frame does. A miss (another game version)
// skips the scene too, as before: the hidden picture is black, except where DLSS writes the window image itself (DLSS on,
// render scale game, 50 or 75, no supersampling).
static const struct { uint64_t fs; uint32_t len; uint64_t vs; } HIDE_UI_SCENE[] = {
    {0xa48df9b30bd5f4e7ull, 1792, 0x8759c749c4ff093bull},   // FXAA and the scaling
    {0x6e1de8851041584full, 256, FX_BLOOM_VS},              // the copy at render scale 100
};
static int hide_ui_seen;   // a draw into a window image since the last present (the thread that prepares the draws)

void vk_exec_hide_ui_frame(void) { hide_ui_seen = 0; }

static int hide_ui_skips(VkExec *ex) {
    int first = !hide_ui_seen;
    hide_ui_seen = 1;
    const uint8_t *ctl, *code, *vc;
    uint32_t len, vl;
    if (!first || !find_stage(ex->prog, NVN_STAGE_FS, &ctl, &code, &len)) return 1;
    uint64_t fh = 0;
    for (int i = 0; i < (int)(sizeof HIDE_UI_SCENE / sizeof HIDE_UI_SCENE[0]); i++) {
        if (len != HIDE_UI_SCENE[i].len) continue;
        if (!fh) fh = guest_fnv(code, len);
        if (fh == HIDE_UI_SCENE[i].fs && find_stage(ex->prog, NVN_STAGE_VS, &ctl, &vc, &vl) &&
            guest_fnv(vc, vl) == HIDE_UI_SCENE[i].vs)
            return 0;
    }
    return 1;
}

// The bound fragment c3 as the draw reads it: the game sends these blocks with inline uniform updates, which op_update_ub
// copies into the buffer's GPU copy, so guest memory may not hold it. From the latest inline update that covers it, else
// the copy taken at the submit call (vk_usnap), else guest memory. 0: not readable.
static int fs_c3_read(VkExec *ex, void *dst, uint32_t n) {
    const p_bind_buf *u = &ex->ubo[NVN_STAGE_FS][0];
    const uint8_t *snap;
    VkMemSpan ms;
    if (!u->addr || (u->size && u->size < n)) return 0;
    if (upd_read(ex, u->addr, dst, n)) return 1;
    if ((snap = vk_usnap_bytes(u->addr, n))) return memcpy(dst, snap, n), 1;
    if (vk_mem_resolve(u->addr, n, &ms)) return memcpy(dst, (const void *)(uintptr_t)u->addr, n), 1;
    return 0;
}

// The occlusion draw's projection, from its fragment c3 (rows 0-3, column-major): the depth column's a and b, then the
// x and y scale. 0 when the block is not readable.
static int ao_projection(VkExec *ex, float proj[4]) {
    float c3[16];
    if (!fs_c3_read(ex, c3, sizeof c3)) return 0;
    proj[0] = c3[10], proj[1] = c3[14], proj[2] = c3[0], proj[3] = c3[5];
    return 1;
}

// Bloom (XCX_BLOOM = off | soft | original | strong | intense, live; the menu lists them by amount): the bloom sum's
// fragment shader weighs its three levels by c3[1].xyz (0.2, 0.1, 0.1 in the field); Soft binds a copy of c3 with them
// halved, Strong with them 1.5 times, Intense twice, Off at 0, so the draw that adds the bloom to the scene adds less,
// more or nothing. Original binds nothing. Strong and Intense were picked from pictures of New LA at night and a
// Primordia sunset and then in game (2026-11-25): Intense gives big halos at night and can wash a bright sunset sky
// out, which is why Strong stays too.
static float bloom_scale(void) {
    static unsigned ver = ~0u;
    static float scale = 1;
    if (cfg_version() == ver) return scale;
    ver = cfg_version();
    const char *m = cfg_value("XCX_BLOOM");
    float s = !strcmp(m, "soft")      ? 0.5f
              : !strcmp(m, "strong")  ? 1.5f
              : !strcmp(m, "intense") ? 2.0f
              : !strcmp(m, "off")     ? 0.0f
                                      : 1.0f;
    if (s != scale)
        rt_log("bloom: %s", s == 1      ? "original"
                            : s > 1.5f  ? "intense (2x)"
                            : s > 1     ? "strong (1.5x)"
                            : s > 0     ? "soft (half)"
                                        : "off");
    scale = s;
    return scale;
}

// The weights are c3[1].xyz of the first 32 bytes, read as they always were. The copy is as big as the game's binding
// (u->size; 2.0.0 binds 32 bytes, the two vectors its shader reads), so a program that reads more of the block still
// finds the game's values there: the rest comes from a read of the whole binding. When that read fails, or the binding
// is over 512 bytes, the copy is the 32 bytes alone (logged once).
static int bloom_copy(VkExec *ex, float scale, VkDescriptorBufferInfo *out) {
    enum { MIN = 2 * 16 };
    float c3[128], whole[128];
    if (!fs_c3_read(ex, c3, MIN)) return 0;
    uint32_t n = ex->ubo[NVN_STAGE_FS][0].size;
    if (n > MIN && (n > sizeof whole || !fs_c3_read(ex, whole, n))) {
        static int part;
        if (!part) part = 1, rt_log("bloom: the bloom block's %u bytes are not readable whole: a copy of its first %u", n,
                                    (unsigned)MIN);
        n = MIN;
    }
    if (n > MIN) memcpy((uint8_t *)c3 + MIN, (const uint8_t *)whole + MIN, n - MIN);
    if (n < MIN) n = MIN;
    static int told;
    if (!told) told = 1, rt_log("bloom: the bloom sum found (the game's weights %.3f %.3f %.3f, copying %u bytes)", c3[4], c3[5],
                                  c3[6], n);
    for (int i = 4; i < 7; i++) c3[i] *= scale;
    VkBuffer b;
    VkDeviceSize o;
    memcpy(scratch(ex, n, &b, &o), c3, n);
    *out = (VkDescriptorBufferInfo){b, o, n};
    return 1;
}

// The lighting programs' floor for the occlusion (vk_ao_floor): a copy of their whole fragment c3 with [7].y scaled.
static int light_copy(VkExec *ex, float scale, VkDescriptorBufferInfo *out) {
    float c3[128];
    uint32_t n = ex->ubo[NVN_STAGE_FS][0].size;
    if (n > sizeof c3) {   // a block bigger than any lighting program's we have seen: that program keeps the game's floor
        static int big;
        if (!big) big = 1, rt_log("ambient occlusion: a lighting block of %u bytes is over %u: the game's floor for it", n,
                                  (unsigned)sizeof c3);
        return 0;
    }
    if (n < 8 * 16 || !fs_c3_read(ex, c3, n)) return 0;
    static int told;
    if (!told) told = 1, rt_log("ambient occlusion: the lighting found (the game's floor %.3f, now %.3f)", c3[29], c3[29] * scale);
    c3[29] *= scale;
    VkBuffer b;
    VkDeviceSize o;
    memcpy(scratch(ex, n, &b, &o), c3, n);
    *out = (VkDescriptorBufferInfo){b, o, n};
    return 1;
}

// Pass, shaders, pipeline, fixed state and resources for a draw. 0: the draw is skipped.
static int prepare_draw(VkExec *ex, int prim, int32_t count, int restart, uint32_t rt_instances) {
    if (ex->render_disabled) return 0;
    cb_res(ex);
    dummies_init();
    {   // XCX_RT_DRAW_CENSUS=1: every 600 frames, one frame's draws by the size and target count of their pass
        // (measured on the Grieving Plains: 2 729 draws into the seven-target G-buffer, 467 into the game's three sun
        // shadow maps; leaving those out stops the ray-traced lighting, which takes the sun from that pass)
        static int census = -1;
        if (census < 0) { const char *o = getenv("XCX_RT_DRAW_CENSUS"); census = o && !strcmp(o, "1"); }
        if (census) {
            static struct { uint32_t w, h, colours, depth, draws; uint64_t vertices; } rows[32];
            static uint32_t used; static uint64_t at;
            uint64_t f = __atomic_load_n(&gfx_counters.frames, __ATOMIC_RELAXED);
            if (f != at) {
                if (at % 600 == 0) for (uint32_t i = 0; i < used; i++)
                    rt_log("draw census: frame %llu pass %ux%u colours=%u depth=%u: %u draws, %llu vertices", (unsigned long long)at,
                           rows[i].w, rows[i].h, rows[i].colours, rows[i].depth, rows[i].draws, (unsigned long long)rows[i].vertices);
                at = f, used = 0;
            }
            uint32_t i = 0, depth = ex->pass_depth != VK_FORMAT_UNDEFINED;
            while (i < used && (rows[i].w != ex->pass_w || rows[i].h != ex->pass_h || rows[i].colours != ex->pass_ncolor || rows[i].depth != depth)) i++;
            if (i < 32) {
                if (i == used) rows[used++] = (typeof(rows[0])){ex->pass_w, ex->pass_h, ex->pass_ncolor, depth, 0, 0};
                rows[i].draws++, rows[i].vertices += (uint64_t)(count > 0 ? count : 0) * (rt_instances ? rt_instances : 1);
            }
        }
    }
    if (ex->pass_noatt) {   // no attachment: the pass covers this draw's viewport or scissor, reopened when it needs more
        uint32_t w, h;
        vk_exec_noatt_dims(ex, &w, &h);
        if (ex->in_pass && (w > ex->pass_w || h > ex->pass_h)) vk_exec_pass_end(ex);
        if (!ex->in_pass) ex->rt_resolved = 0;
    }
    // the depth of field copies the light target before the clouds go on (it may end the open pass)
    if (ex->prog && vk_bokeh_wants_clouds() && fx_program(ex) == FX_CLOUDS) vk_bokeh_clouds(ex);
    if (!ex->in_pass) ex->dirty |= VK_EXEC_DIRTY_VIEWPORT | VK_EXEC_DIRTY_SCISSOR;
    vk_exec_pass_begin(ex);
    VkRect2D sc = vk_exec_scissor(ex);
    if (!sc.extent.width || !sc.extent.height) return 0;
    if (!ex->prog) return warn_once(W_PROGRAM, "a draw without a bound program is skipped"), 0;
    int has_vs, has_fs, vs_wait = 0, fs_wait = 0, memo = shader_memo_on();
    const GfxShader *vs, *fs;
    uint32_t gen = memo ? vk_texture_slots_gen() : 0;   // before shader_for, whose lookups may bump it
    if (memo && SM.valid && memo_match(ex, gen, &SM.k)) {
        vs = SM.vs, fs = SM.fs, has_vs = 1, has_fs = SM.has_fs;
        BS.sm_hit++;
        if (memo == 2) {
            int hv, hf, wv, wf;
            const GfxShader *v2 = shader_for(ex, NVN_STAGE_VS, &hv, &wv, 0), *f2 = shader_for(ex, NVN_STAGE_FS, &hf, &wf, 0);
            if (v2 != vs || f2 != fs || hf != has_fs || wv || wf)
                rt_fatal("vk_exec: shader memo of program %llu differs from the lookup", (unsigned long long)ex->prog->serial);
        }
    } else {
        const GfxShader *pvs = SM.vs, *pfs = SM.fs;
        SM.valid = 0;
        vs = shader_for(ex, NVN_STAGE_VS, &has_vs, &vs_wait, 0);
        fs = shader_for(ex, NVN_STAGE_FS, &has_fs, &fs_wait, 0);
        if (vs == pvs && fs == pfs) BS.sm_same++;
        if (memo && vs && !vs_wait && !fs_wait && (!has_fs || fs))
            memo_key(ex, gen, &SM.k), SM.vs = vs, SM.fs = fs, SM.has_fs = has_fs, SM.valid = 1;
    }
    if (!has_vs) return warn_once(W_NO_VS, "a draw with a program that has no vertex stage is skipped"), 0;
    // A draw into a target the previous frame did not render (or into none) waits for a pending shader or pipeline:
    // one-shot draws (volumes and LUTs generated once, later only sampled) would leave their target empty for the
    // session. A draw into per-frame targets is skipped until they are ready and comes back next frame.
    int oneshot = -1, skip = pipe_skip_mode();   // -1: not looked up
    if (vs_wait || fs_wait) {
        if (!(oneshot = !vk_exec_targets_recent(ex, skip >= 1))) { vk_rt_sun_unavailable(ex); return perf_count(PERF_CNT_SHADER_SKIP), 0; }   // skipped until ready
        perf_count(PERF_CNT_ONESHOT_WAIT);
        if (vs_wait) vs = shader_for(ex, NVN_STAGE_VS, &has_vs, NULL, 1);
        if (fs_wait) fs = shader_for(ex, NVN_STAGE_FS, &has_fs, NULL, 1);
    }
    if (!vs || (has_fs && !fs)) { vk_rt_sun_unavailable(ex); return 0; }
    if (has_fs && rain_droplets_hidden(ex)) return 0;   // the camera rain droplets, when the setting hides them
    if (TEST_HOOKS_ON() && __atomic_load_n(&g_test_hide_ui, __ATOMIC_RELAXED) && ex->color[0].tex &&
        test_hooks_ui_hidden(ex->color[0].tex->mem) && hide_ui_skips(ex))
        return 0;   // XCX_HIDE_UI
    int fx_ovr = 0;   // the Effects rows: a c3 copy bound for this draw (Bloom's, the lighting's floor)
    VkDescriptorBufferInfo fx_info = {0};
    if (has_fs) {
        float bs = bloom_scale();
        if (bs != 1 || vk_ao_active()) {
            int k = fx_program(ex);
            if (k == FX_AO) {
                float proj[4] = {0};
                if (ao_projection(ex, proj) && vk_ao_draw(ex, 1, proj)) return 0;
            } else if (k == FX_AO_BLUR1 || k == FX_AO_BLUR2) {
                if (vk_ao_draw(ex, k == FX_AO_BLUR1 ? 2 : 3, NULL)) return 0;
            } else if (k == FX_BLOOM && bs != 1) {
                fx_ovr = bloom_copy(ex, bs, &fx_info);
            } else if (k >= FX_LIGHT) {
                float fl = vk_ao_floor();
                if (fl != 1) fx_ovr = light_copy(ex, fl, &fx_info);
            }
        }
    }
    if (vk_dlss_skip_draw(ex, fs)) return 0;   // the game's FXAA scaling, whose target DLSS wrote (vk_dlss.c)
    uint32_t fb_reads;
    int fb_war;
    uint32_t fbl = feedback_prepare(ex, fs, &fb_reads, &fb_war);
    VkPipeState s = ex->pipe;
    s.vs = vs, s.fs = fs;
    s.feedback = (uint8_t)((fbl & 0xff ? 1 : 0) | (fbl & 0x100 ? 2 : 0));
    s.prim = (uint8_t)prim;
    s.depth_minus_w = (uint8_t)(nvn_depth_minus_w() != 0);
    s.y_flip = 1;
    s.prim_restart = (uint8_t)(restart != 0);
    const VkPipeInfo *info = NULL;
    int pending;
    // A draw of at most 6 vertices over half the render area or more (a full-screen triangle or quad, a tile) waits for
    // its pipeline: skipping it can leave a black tile. The waits share 50 ms per presented frame
    // (XCX_PIPE_SKIP=fullscreen skips them instead). A one-shot draw waits without that budget. Everything else is
    // skipped while its pipeline is built.
    static uint64_t wait_frame;
    static uint64_t wait_left_ns;
    uint32_t wait_ms = 0;
    uint64_t t0 = 0;
    if (oneshot > 0) {
        wait_ms = ONESHOT_WAIT_MS;
    } else if (skip < 2 && count <= 6 && (uint64_t)sc.extent.width * sc.extent.height * 2 >= (uint64_t)ex->pass_w * ex->pass_h) {
        uint64_t f = __atomic_load_n(&gfx_counters.frames, __ATOMIC_RELAXED);
        if (f != wait_frame) wait_frame = f, wait_left_ns = 50000000;
        wait_ms = (uint32_t)(wait_left_ns / 1000000);
        if (wait_ms) t0 = kern_now_ns();
    }
    // The previous draw's pipeline while its state repeats (PM, XCX_PIPE_MEMO=0 turns it off): the cache key is made
    // from the state alone, and a pipeline once found only changes from its fast link to its optimised build, read
    // from the info the cache entry keeps.
    VkPipeline p;
    const char *why = NULL;
    uint64_t w0 = 0;
    uint32_t pi = 0;
    if (pipe_memo_on() && PM.valid && !memcmp(&PM.s, &s, sizeof s)) {
        info = PM.info, pending = 0;
        BS.pm_hit++;
        p = __atomic_load_n(&info->pipeline, __ATOMIC_ACQUIRE);
    } else if (pipe_memo_on() && PMT[pi = pmt_idx(&s)].valid && !memcmp(&PMT[pi].s, &s, sizeof s)) {
        info = PMT[pi].info, pending = 0;
        BS.pmt_hit++;
        p = __atomic_load_n(&info->pipeline, __ATOMIC_ACQUIRE);
        PM.s = s, PM.info = info, PM.valid = p != VK_NULL_HANDLE;
    } else {
        w0 = t0 ? t0 : wait_ms ? kern_now_ns() : 0;   // the clock is read only for draws that may wait
        p = vk_pipeline_graphics_async(&s, &info, &pending, wait_ms);
        if (t0) {
            uint64_t spent = kern_now_ns() - t0;
            wait_left_ns = spent < wait_left_ns ? wait_left_ns - spent : 0;
        }
        why = oneshot > 0 ? "one-shot, shader" : wait_ms ? "full-screen" : NULL;
        if (pending && oneshot < 0 && !vk_exec_targets_recent(ex, skip >= 1)) {
            perf_count(PERF_CNT_ONESHOT_WAIT);
            why = "one-shot";
            if (!w0) w0 = kern_now_ns();
            p = vk_pipeline_graphics_async(&s, &info, &pending, ONESHOT_WAIT_MS);
        }
        if (PM.valid && info == PM.info) BS.pm_same++;
        PM.valid = !pending && p && info;
        if (PM.valid) {
            PM.s = s, PM.info = info;
            if (pipe_memo_on()) PMT[pi].s = s, PMT[pi].info = info, PMT[pi].valid = 1;
        }
    }
    uint64_t waited = w0 ? kern_now_ns() - w0 : 0;
    static int wait_logs;
    if (why && waited >= 2000000 && wait_logs < 200) {
        char tg[512];
        wait_logs++;
        vk_exec_targets_describe(ex, tg, sizeof tg);
        rt_log("vk_exec: frame %llu: a draw waited %.1f ms for its pipeline (%s%s): %u vertices, pass %ux%u, %s",
               (unsigned long long)__atomic_load_n(&gfx_counters.frames, __ATOMIC_RELAXED) + 1, waited / 1e6, why,
               pending ? ", skipped after all" : "", count, ex->pass_w, ex->pass_h, tg);
    }
    if (pending) { vk_rt_sun_unavailable(ex); return 0; }   // a background worker is building it: the draw is skipped until it is ready
    if (!p || !info) return warn_once(W_PIPELINE, "a graphics pipeline could not be created: draws with it are skipped"), 0;
    // The finished scene, right before tone mapping changes it in place: the path tracer takes the sky from it. The
    // capture ends the pass and starts it again; everything bound for this draw is bound below.
    if ((vk_rt_sun_sky_wanted() || (pt.ui && pt.v.VIEW>=2)) && vk_hdr_is_tonemap(ex, info)) {
        if (vk_rt_sun_sky_wanted()) vk_rt_sun_sky(ex);
        if (pt.ui && pt.v.VIEW>=2) vk_rt_sun_present_view(ex);
    }
    vk_rt_sun_prepare(ex, &s);
    vk_rt_sun_reserve(ex, prim, count > 0 ? (uint32_t)count : 0, rt_instances);
    bind_pipeline(ex, VK_PIPELINE_BIND_POINT_GRAPHICS, p);
    if (!B.st_valid || memcmp(&B.st, &s, sizeof s)) {
        if (B.dyn_valid && dyn_delta_on()) vk_pipeline_set_dynamic_delta(ex->cb, &s, &B.dyn);
        else vk_pipeline_set_dynamic(ex->cb, &s);
        B.dyn = s, B.dyn_valid = 1;
        BS.dyn_set++;
        ex->recorded++;
        B.st = s, B.st_valid = 1;
    }
    vk_bokeh_draw(ex);         // the scene projection, while far bokeh is on (vk_bokeh.c)
    vk_dlss_draw(ex, count);   // the scene camera and the jitter (vk_dlss.c)
    vk_mvsurvey_draw(ex);
    vk_mvprev_draw(ex);
    record_fixed(ex);
    repeat_stats(ex, info);
    if (fx_ovr) {   // the copy in place of c3 for this draw only; both builds around it run in full
        memset(mo_ovr, 0, sizeof mo_ovr);
        mo_ovr[NVN_STAGE_FS][3] = fx_info;
        mo_ovr_on = 1, B.res_valid = 0;
    }
    bind_resources(ex, info);
    if (fx_ovr) mo_ovr_on = 0, B.res_valid = 0;   // off again: the entries are unused until the next override sets them
    if ((fbl & ex->fb_dirty) || fb_war) feedback_barrier(ex);
    feedback_written(ex, &s, fb_reads);
    bind_vertex_buffers(ex);
    if (vk_dump_armed) vk_dump_draw(ex, &s, p, info);
    vk_rt_sun_observe(ex, &s, count);
    if (vk_hdr_track) vk_hdr_draw(ex, info);
    vk_exec_oq_draw(ex);
    return 1;
}

// A capture copy ends/restarts the pass. Restore the original raster state
// with a compatible position-only shader; no raster calculation is changed.
void vk_exec_capture_bind(VkExec *ex,const VkPipeState *s,const VkPipeInfo *info,VkPipeline pipeline) {
    bind_pipeline(ex,VK_PIPELINE_BIND_POINT_GRAPHICS,pipeline);
    vk_pipeline_set_dynamic(ex->cb,s);ex->recorded++;B.st=*s;B.st_valid=1;
    record_fixed(ex);bind_resources(ex,info);bind_vertex_buffers(ex);
}

// ---- per-object motion
// The camera pass (vk_dlaa.c mv_pass) gives everything the camera's motion, so a character that moves with the camera,
// or on its own, gets the wrong one and DLSS throws its history away there. Each solid scene draw whose position reads
// an object's own uniform blocks (bones c5, place c7, c6; mvobj_draw_ says which are left out and why) is therefore
// drawn a second time (listed during the replay, MQ, and recorded by mv_pass) with its vertex shader's last-frame
// variant (translator patch 0012: the position again from last frame's blocks, bound at slot bank + 15, and last
// frame's camera, written to a spare output) and the fragment shader of vk_mvobj_fs.h, which writes last frame's window
// position minus this frame's. The draw keeps everything else of the original: vertex and index buffers, the other
// uniform blocks, the jittered viewport and the scene depth, tested with the game's own test and its equal case
// (LEQUAL, GEQUAL) without writes, so only the visible surface writes its vector. Last frame's blocks:
// vk_mvprev_find and mo_prev_block; the camera: vk_dlaa_prev_camera. A draw whose variant or pipeline is still
// building, or whose last-frame blocks are not in the snapshot, keeps the camera's motion. XCX_DLAA_OBJMV=0 turns it
// off (vk_mvprev.c).
#include "vk_mvobj_fs.h"
static const char MO_FS_RES[] = "{\"key\":\"mvobj\",\"stage\":\"ps\",\"notes\":[],\"cbufs\":[{\"binding\":1,\"slot\":3}],"
                                "\"sbufs\":[],\"textures\":[],\"images\":[]}";
static struct {
    const GfxShader *fs[16];     // per input Location
    int failed;
    uint64_t cand, still, draws, nodata, building, ran, dropped;
    uint64_t ns_check, ns_rec, n_rec, ns_emit, ns_still;
    uint64_t ns_part[3], n_part[3], misses, cyc[3], ncyc, big;   // checks: filter, data and stillness (memo misses), variant and pipeline   // time spent: checks and lookups of every candidate; recording the draws again   // cand: draws whose vertex shader reads c5 or c7
    uint64_t why[5];             // nodata by cause: camera, bones, place, bones copy, place copy
    uint64_t no_out, storage, no_fs;   // variant without the extra output, with storage resources; no fs
    uint64_t other_cam;          // listed draws left out: their camera block is not the scene camera
    uint64_t lk[14][5];          // last-frame lookups per binding index: none, self, side, nearer, refused (another object)
    uint64_t e_draws, e_pipe, e_dyn, e_push, e_pushw, e_sets, e_vb, e_setw, e_setreuse;   // emitted commands (summary)
} MO;
// XCX's banks (measured at the DLSS point in New Los Angeles, two frames apart, every scene draw): c3 is the scene
// camera (vk_dlss.c), c4 an object's own block (about 270 blocks a frame) and c5 a group's (about 20); c4 and c5 sit
// in two copies 0x100 apart that take turns, the other copy holding last frame's, as TotK's object and bone blocks do.
#define MO_CAM 3                          // the camera bank: last frame's comes from vk_dlss_prev_camera
#define MO_OBJ (1u << 4 | 1u << 5)        // a position that reads one of these may move on its own
#define MO_SB (1u << 20)                  // the position reads a storage buffer (translator patch 0010, StorageBank)
#define MO_UBANKS 0x1fff8u                // the user uniform banks c3..c16

// The motion draws of the frame, kept as a list while the scene replays and recorded into the replay's own command
// buffer by vk_mvobj_execute, through the recorder thread (vk_rec.h) like every other draw: recording them straight
// into a secondary command buffer made the driver's work for each one on the replay thread. What a draw shares with
// the one before it (pipeline, dynamic state, viewport, buffers, descriptors) is recorded once; a push descriptor set
// is pushed again only where a binding changed (pushes update the set in place while its layout stays bound).
typedef struct {
    VkPipeline pipe;
    const VkPipeInfo *info;
    uint32_t st, desc, vb;       // indices into MQ.st, MQ.desc (the draw's packed descriptors) and MQ.vb
    VkDescriptorSet set[2];      // allocated sets; VK_NULL_HANDLE for a pushed one
    VkViewport v;
    VkRect2D sc;
    float bias[3];
    VkBuffer ib;
    VkDeviceSize ib_off;
    VkIndexType it;
    uint32_t count, instances, base_instance;
    int32_t base_vertex;
    uint64_t cam;                // the draw's camera block (c4), this frame's
} MoDraw;
typedef struct { VkBuffer b[17]; VkDeviceSize o[17], sz[17], str[17]; } MoVb;
static struct {
    uint64_t frame, fence;       // the frame and submission the list belongs to
    VkFormat depth_fmt;
    MoDraw *d;
    VkPipeState *st;
    VkDescSlot *desc;
    MoVb *vb;
    int n, cap, nst, cst, nvb, cvb;
    uint32_t ndesc, cdesc;
    NVNbufferRange vin[17];      // the vertex ranges MQ.vb[nvb - 1] was resolved from, under vk_mem_gen vgen
    uint64_t vgen;
    float sup_in[3];             // the support buffer last filled for the list and its inputs
    VkDescriptorBufferInfo sup;
    float par_in[4];             // the fragment shader's parameters last written and their inputs
    VkDescriptorBufferInfo par;
    VkDescriptorSetLayout aset_layout[2];   // the last allocated set per set number, with its descriptors
    VkDescriptorSet aset[2];
    uint32_t aset_n[2];
    VkDescSlot aset_d[2][MAX_DESC];
} MQ;

static void *mo_grow(void *p, int *cap, int need, size_t elem) {
    if (need <= *cap) return p;
    int c = *cap ? *cap : 256;
    while (c < need) c *= 2;
    if (!(p = realloc(p, elem * (size_t)c))) rt_fatal("vk_exec: out of memory");
    *cap = c;
    return p;
}

// The position bank masks of the draws considered (gfx_shader_mvprev_banks), with counts, for the summary.
static struct { uint32_t mask; uint64_t n; int ubo, ssbo, tex; } MM[32];   // ubo, ssbo, tex: the first vertex shader's
static void mo_mask_note(uint32_t banks, const GfxShader *vs) {
    for (int i = 0; i < 32; i++)
        if (MM[i].mask == banks || !MM[i].n) {
            if (!MM[i].n) {
                const GfxShaderRes *r;
                MM[i].ubo = gfx_shader_resources(vs, GFX_RES_UBO, &r), MM[i].ssbo = gfx_shader_resources(vs, GFX_RES_SSBO, &r);
                MM[i].tex = gfx_shader_resources(vs, GFX_RES_TEX, &r);
            }
            MM[i].mask = banks, MM[i].n++;
            return;
        }
}

static void mo_drop(void) {
    if (MQ.n) MO.dropped++;
    MQ.n = MQ.nst = MQ.nvb = 0, MQ.ndesc = 0, MQ.frame = 0;
}

static uint64_t mo_gen = 1;   // the list's snapshot (mo_prev_cached), bumped by mo_begin
static struct { uint32_t mask, chg, n; } MF[16];   // this list's draws per position banks and changed banks
static char fm_last[400];                          // the last executed list's, formatted (vk_mvobj_frame_masks)

// Starts this frame's list (the old one, never executed, is dropped).
static void mo_begin(VkExec *ex, uint64_t frame) {
    mo_drop();
    mo_gen++;
    memset(MF, 0, sizeof MF);
    MQ.frame = frame, MQ.fence = ex->fence, MQ.depth_fmt = ex->depth.format;
    memset(MQ.vin, 0, sizeof MQ.vin);
    MQ.vgen = 0, MQ.sup.buffer = MQ.par.buffer = VK_NULL_HANDLE;
    memset(MQ.aset, 0, sizeof MQ.aset);
}

static const GfxShader *mo_fs(int loc) {
    if (loc < 0 || loc >= 16) return NULL;
    if (!MO.fs[loc]) {
        uint32_t w[sizeof mvobj_fs_spv / 4];
        memcpy(w, mvobj_fs_spv, sizeof w);
        w[MVOBJ_FS_LOCATION_WORD] = (uint32_t)loc;
        MO.fs[loc] = gfx_shader_own(w, sizeof w / 4, MO_FS_RES);
        if (!MO.fs[loc]) MO.failed = 1, rt_log("vk_exec: the per-object motion fragment shader is malformed: off");
    }
    return MO.fs[loc];
}

// The write of binding b from its packed descriptors.
static VkWriteDescriptorSet mo_write(const VkPipeBinding *b, const VkDescSlot *d) {
    VkWriteDescriptorSet w = {.sType = VK_STRUCTURE_TYPE_WRITE_DESCRIPTOR_SET, .dstBinding = b->binding,
                              .descriptorCount = b->count ? b->count : 1, .descriptorType = b->type};
    if (b->type == VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER || b->type == VK_DESCRIPTOR_TYPE_SAMPLED_IMAGE ||
        b->type == VK_DESCRIPTOR_TYPE_SAMPLER)
        w.pImageInfo = &d->image;
    else
        w.pBufferInfo = &d->buffer;   // VkDescSlot is 24 bytes, as VkDescriptorBufferInfo: arrays line up
    return w;
}

// Motion palettes keep exact GPU bytes from the previous presented frame.
// Native owner/generation/slice identifies ringed allocations; unidentified
// buffers retain address identity. This does not infer remapped palette slots.
#define MO_SB_PREV 32
typedef struct {
    VkBuffer buffer;VmaAllocation allocation;
    uint64_t capacity,frame,bytes;
} PalBuffer;
typedef struct PalHistory {
    struct PalHistory *next;
    uint64_t owner,generation,offset,address,last_frame;
    PalBuffer history[2];
    VkDescriptorBufferInfo source;
    uint64_t source_frame;
    int ambiguous;
} PalHistory;
static PalHistory *palettes;
static uint64_t pal_missing,pal_invalid;
static void pal_buffer_free(void *data) {
    PalBuffer *b=data;if(b->buffer)vmaDestroyBuffer(vk_ctx()->vma,b->buffer,b->allocation);free(b);
}
static void pal_free(void *data) {
    PalHistory *p=data;for(unsigned i=0;i<2;i++)if(p->history[i].buffer)
        vmaDestroyBuffer(vk_ctx()->vma,p->history[i].buffer,p->history[i].allocation);
    free(p);
}
static void pal_shutdown(void) {
    while(palettes){PalHistory *p=palettes;palettes=p->next;pal_free(p);}
}
static PalHistory *pal_find(const RtNativeBufferRef *ref,uint64_t address,uint64_t lead,uint64_t frame,uint64_t fence) {
    uint64_t owner=ref->owner,generation=ref->generation,offset=0;
    if(owner && generation){if(ref->offset<lead)return NULL;offset=ref->offset-lead;address=0;}
    else owner=generation=0;
    PalHistory **slot=&palettes,*found=NULL;
    while(*slot){
        PalHistory *p=*slot;
        // Only the preceding presented frame can contribute motion. Retire
        // absent allocations behind the current queue fence, never on the CPU.
        if(p->last_frame<frame && frame-p->last_frame>1){*slot=p->next;vk_completion_add(fence,pal_free,p);continue;}
        if(p->owner==owner && p->generation==generation && p->offset==offset && p->address==address){p->last_frame=frame;found=p;}
        slot=&p->next;
    }
    if(found)return found;
    PalHistory *p=calloc(1,sizeof *p);if(!p)return NULL;
    p->owner=owner;p->generation=generation;p->offset=offset;p->address=address;p->last_frame=frame;*slot=p;return p;
}
static int pal_allocate(PalBuffer *b,uint64_t size,uint64_t fence) {
    if(b->buffer && b->capacity>=size)return 1;
    PalBuffer fresh={.capacity=size},*old=NULL;
    if(b->buffer){old=malloc(sizeof *old);if(!old)return 0;}
    VkBufferCreateInfo bi={.sType=VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO,.size=size,
        .usage=VK_BUFFER_USAGE_STORAGE_BUFFER_BIT|VK_BUFFER_USAGE_TRANSFER_DST_BIT};
    VmaAllocationCreateInfo ai={.usage=VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
    if(vmaCreateBuffer(vk_ctx()->vma,&bi,&ai,&fresh.buffer,&fresh.allocation,NULL)!=VK_SUCCESS){free(old);return 0;}
    if(old){*old=*b;vk_completion_add(fence,pal_buffer_free,old);}*b=fresh;return 1;
}
// Multiple motion executions in one frame all write that frame's bank; they
// never replace the bank still needed for previous-frame motion.
static void pal_gh_copy(VkCommandBuffer cb) {
    int any=0;for(PalHistory *p=palettes;p;p=p->next)
        any|=p->source_frame==MQ.frame && p->source.buffer && !p->ambiguous;
    if(!any)return;
    VkMemoryBarrier2 mb={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .srcAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT,.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
        .dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT};
    VkDependencyInfo di={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&mb};
    vkCmdPipelineBarrier2(cb,&di);
    for(PalHistory *p=palettes;p;p=p->next){
        if(p->source_frame!=MQ.frame || !p->source.buffer)continue;
        PalBuffer *b=p->history+(MQ.frame&1);
        if(p->ambiguous){b->bytes=0;continue;}
        if(!pal_allocate(b,p->source.range,MQ.fence)){b->bytes=0;pal_missing++;continue;}
        VkBufferCopy copy={p->source.offset,0,p->source.range};vkCmdCopyBuffer(cb,p->source.buffer,b->buffer,1,&copy);
        b->frame=MQ.frame;b->bytes=p->source.range;
    }
    vkCmdPipelineBarrier2(cb,&di);
}
static VkDescriptorBufferInfo mo_pal_prev(VkExec *ex,int st,const GfxShaderRes *r) {
    GfxShaderRes original=*r;original.cbuf_slot=(int8_t)(r->cbuf_slot-MO_SB_PREV);
    VkDescriptorBufferInfo current=ssbo_info(ex,st,&original,0);
    int ubo,slot=ssbo_slot(&original,st,&ubo);
    const p_bind_buf *binding=slot>=0 && slot<16 && !ubo?&ex->ssbo[st][slot]:NULL;
    if(!binding || !binding->addr || !current.buffer)return current;
    if(!current.range || current.range==VK_WHOLE_SIZE || current.range>vk_ctx()->props.limits.maxStorageBufferRange){pal_invalid++;return current;}
    uint64_t lead=vk_caps.sbuf_align?binding->addr&(vk_caps.sbuf_align-1):0;
    const RtNativeBufferRef *ref=&ex->native_ssbo[st][slot];
    if(ref->owner && ref->generation && (ref->size>UINT64_MAX-lead || current.range>ref->size+lead)){pal_invalid++;return current;}
    PalHistory *p=pal_find(ref,binding->addr-lead,lead,MQ.frame,ex->fence);
    if(!p){pal_missing++;return current;}
    if(p->source_frame!=MQ.frame || !p->source.buffer){p->source=current;p->source_frame=MQ.frame;p->ambiguous=0;}
    else if(p->source.buffer==current.buffer && p->source.offset==current.offset){if(current.range>p->source.range)p->source.range=current.range;}
    else {p->ambiguous=1;p->history[MQ.frame&1].bytes=0;}
    static int palcur=-1;if(palcur<0)palcur=rt_knob("MVOBJ_PALCUR","0");
    PalBuffer *previous=p->history+((MQ.frame^1)&1);
    if(palcur || p->ambiguous || !previous->buffer || !MQ.frame || previous->frame!=MQ.frame-1 || previous->bytes<current.range)return current;
    return (VkDescriptorBufferInfo){previous->buffer,0,current.range};
}

// The descriptors of a motion draw, packed into MQ.desc at q->desc without the binding caches of the command buffer
// being replayed (B, DS, RS), which then stay true for its next draw: uniform buffers (through ubo_info, so with
// mo_ovr), the support buffer, sampled textures, read-only storage buffers as bound and the last-frame palettes. An
// allocated set is written here (or the last one reused when it would hold the same); a pushed set is pushed by
// mo_emit. 0 for a pipeline with other resources (not drawn again).
static int mo_desc(VkExec *ex, const VkPipeInfo *info, MoDraw *q) {
    if (info->n_bindings > MAX_BINDINGS) return 0;
    uint32_t total = 0;
    for (uint32_t i = 0; i < info->n_bindings; i++) total += info->bindings[i].count ? info->bindings[i].count : 1;
    if (total > MAX_DESC) return 0;
    int cdesc = (int)MQ.cdesc;
    MQ.desc = mo_grow(MQ.desc, &cdesc, (int)(MQ.ndesc + total), sizeof *MQ.desc);
    MQ.cdesc = (uint32_t)cdesc;
    VkDescSlot *d = MQ.desc + MQ.ndesc;
    memset(d, 0, total * sizeof *d);   // unused bytes zero: equal descriptors compare equal
    for (uint32_t i = 0, nd = 0; i < info->n_bindings; i++) {
        const VkPipeBinding *b = &info->bindings[i];
        const GfxShaderRes *r = b->res;
        uint32_t cnt = b->count ? b->count : 1;
        VkDescSlot *o = &d[nd];
        int st = nvn_stage_of(b->stage);
        if (b->kind == VK_PIPE_SUPPORT) {
            float in[3];
            support_in(ex, in);
            if (!MQ.sup.buffer || memcmp(in, MQ.sup_in, sizeof in)) {
                VkBuffer sb;
                VkDeviceSize so;
                support_fill(scratch(ex, SUPPORT_BYTES, &sb, &so), in[0], in[1], in[2]);
                MQ.sup = (VkDescriptorBufferInfo){sb, so, SUPPORT_BYTES};
                memcpy(MQ.sup_in, in, sizeof in);
            }
            o->buffer = MQ.sup;
        } else if (b->kind == GFX_RES_UBO) {
            for (uint32_t k = 0; k < cnt; k++) o[k].buffer = ubo_info(ex, st, r->slot + (int)k);
        } else if (b->kind == GFX_RES_SSBO && r->cbuf_slot >= MO_SB_PREV) {   // last frame's palette
            for (uint32_t k = 0; k < cnt; k++) o[k].buffer = mo_pal_prev(ex, st, r);
        } else if (b->kind == GFX_RES_SSBO && !(r->flags & 1)) {   // read only: instance data of foliage and such
            for (uint32_t k = 0; k < cnt; k++) o[k].buffer = ssbo_info(ex, st, r, 0);
        } else if (b->kind == GFX_RES_TEX && b->type != VK_DESCRIPTOR_TYPE_UNIFORM_TEXEL_BUFFER) {
            vk_texture_lock();
            for (uint32_t k = 0; k < cnt; k++) {
                int slot = r->slot + (int)k;
                tex_info(ex, r, slot >= 0 && slot < 128 ? ex->tex[st][slot] : 0, 0, r->separate, &o[k].image, NULL);
            }
            vk_texture_unlock();
        } else {
            return 0;
        }
        nd += cnt;
    }
    uint32_t n_sets = info->n_sets ? info->n_sets : 1;
    q->set[0] = q->set[1] = VK_NULL_HANDLE;
    for (uint32_t s = 0, i0 = 0, k0 = 0; s < n_sets && s < 2; s++) {
        uint32_t i1 = i0, k1 = k0;
        while (i1 < info->n_bindings && (n_sets == 1 || info->bindings[i1].set == s))
            k1 += info->bindings[i1].count ? info->bindings[i1].count : 1, i1++;
        if ((i1 > i0 || (s==1 && n_sets==2 && info->push && vk_ctx()->validation)) && !(s ? info->push1 : info->push)) {
            VkDescriptorSetLayout sl = s ? info->set_layout1 : info->set_layout;
            if (MQ.aset[s] && MQ.aset_layout[s] == sl && MQ.aset_n[s] == k1 - k0 &&
                !memcmp(MQ.aset_d[s], d + k0, (k1 - k0) * sizeof *d)) {
                q->set[s] = MQ.aset[s];
                MO.e_setreuse++;
            } else {
                static VkWriteDescriptorSet w[MAX_BINDINGS];
                VkDescriptorSet set = alloc_set(ex, sl);
                for (uint32_t i = i0, k = k0; i < i1; k += info->bindings[i].count ? info->bindings[i].count : 1, i++)
                    w[i - i0] = mo_write(&info->bindings[i], d + k), w[i - i0].dstSet = set;
                vkUpdateDescriptorSets(vk_ctx()->device, i1 - i0, w, 0, NULL);
                q->set[s] = MQ.aset[s] = set, MQ.aset_layout[s] = sl, MQ.aset_n[s] = k1 - k0;
                memcpy(MQ.aset_d[s], d + k0, (k1 - k0) * sizeof *d);
                MO.e_setw++;
            }
        }
        i0 = i1, k0 = k1;
    }
    q->desc = MQ.ndesc;
    MQ.ndesc += total;
    return 1;
}

// The draw's vertex buffers as bind_vertex_buffers resolves them, into MQ.vb; the previous entry again while the
// ranges and vk_mem_gen are the same (most motion draws in a row are one model's parts).
static uint32_t mo_vertex_buffers(VkExec *ex) {
    uint64_t gen = vk_mem_gen();
    if (MQ.nvb && MQ.vgen == gen && !memcmp(MQ.vin, ex->vbuf, sizeof MQ.vin)) {
        const MoVb *l = &MQ.vb[MQ.nvb - 1];
        int same = 1;
        if (!vk_pipeline_vertex_input_dynamic())
            for (int b = 0; b < 16 && same; b++) same = l->str[b] == ex->pipe.vstream[b].stride;
        if (same) return (uint32_t)MQ.nvb - 1;
    }
    MQ.vb = mo_grow(MQ.vb, &MQ.cvb, MQ.nvb + 1, sizeof *MQ.vb);
    MoVb *v = &MQ.vb[MQ.nvb];
    for (int b = 0; b < 17; b++) {
        v->b[b] = Z.zbuf, v->o[b] = 0, v->sz[b] = ZERO_BYTES, v->str[b] = b < 16 ? ex->pipe.vstream[b].stride : 0;
        if (b == VK_PIPE_ZERO_BINDING) continue;
        const NVNbufferRange *r = &ex->vbuf[b];
        VkMemSpan sp;
        if (!r->address || !vk_mem_resolve(r->address, 1, &sp)) continue;
        VK_MEM_USE(sp);
        v->b[b] = sp.buffer, v->o[b] = sp.offset, v->sz[b] = r->size && r->size < sp.avail ? r->size : sp.avail;
    }
    memcpy(MQ.vin, ex->vbuf, sizeof MQ.vin);
    MQ.vgen = gen;
    return (uint32_t)MQ.nvb++;
}

// Records the list into cb (the replay's command buffer, inside the motion pass's rendering), skipping what the draw
// before already set.
static void mo_emit(VkCommandBuffer cb) {
    int dyn_vi = vk_pipeline_vertex_input_dynamic();
    VkPipeline pipe = VK_NULL_HANDLE;
    uint32_t st = UINT32_MAX, vb = UINT32_MAX;
    VkPipelineLayout lay[2] = {0};
    const VkPipeInfo *pinfo[2] = {0};
    int pdesc[2] = {-1, -1};      // the pushed set's descriptors (MQ.desc index) under lay/pinfo, -1 none
    VkDescriptorSet bound[2] = {0};
    const MoDraw *p = NULL;
    for (int n = 0; n < MQ.n; p = &MQ.d[n++]) {
        const MoDraw *q = &MQ.d[n];
        const VkPipeInfo *info = q->info;
        if (q->pipe != pipe) vkCmdBindPipeline(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, q->pipe), pipe = q->pipe, MO.e_pipe++;
        if (q->st != st) vk_pipeline_set_dynamic(cb, &MQ.st[q->st]), st = q->st, MO.e_dyn++;
        if (!p || memcmp(&q->v, &p->v, sizeof q->v)) vkCmdSetViewportWithCount(cb, 1, &q->v);
        if (!p || memcmp(&q->sc, &p->sc, sizeof q->sc)) vkCmdSetScissorWithCount(cb, 1, &q->sc);
        if (!p || memcmp(q->bias, p->bias, sizeof q->bias)) vkCmdSetDepthBias(cb, q->bias[0], q->bias[1], q->bias[2]);
        uint32_t n_sets = info->n_sets ? info->n_sets : 1;
        const VkDescSlot *d = MQ.desc + q->desc;
        // Match bind_resources' independent-layout validation workaround. The
        // motion pass has its own binding cache and must also disturb the old
        // vertex push set before pushing a different vertex layout. This changes
        // command order only under validation, never the motion shaders/data.
        if(n_sets==2 && info->push && vk_ctx()->validation && lay[0]!=info->layout) {
            vkCmdBindDescriptorSets(cb,VK_PIPELINE_BIND_POINT_GRAPHICS,info->layout,1,1,q->set+1,0,NULL);
            bound[1]=q->set[1];lay[1]=info->layout;pinfo[1]=info;pdesc[1]=-1;MO.e_sets++;
            lay[0]=VK_NULL_HANDLE;pinfo[0]=NULL;pdesc[0]=-1;
        }
        for (uint32_t s = 0, i0 = 0, k0 = 0; s < n_sets && s < 2; s++) {
            uint32_t i1 = i0, k1 = k0;
            while (i1 < info->n_bindings && (n_sets == 1 || info->bindings[i1].set == s))
                k1 += info->bindings[i1].count ? info->bindings[i1].count : 1, i1++;
            if (i1 > i0) {
                if (s ? info->push1 : info->push) {
                    // the bindings that differ from the last push of this layout and pipeline (all after another)
                    int same = lay[s] == info->layout && pinfo[s] == info && pdesc[s] >= 0;
                    const VkDescSlot *pd = same ? MQ.desc + pdesc[s] : NULL;
                    VkWriteDescriptorSet w[MAX_BINDINGS];
                    uint32_t nw = 0;
                    for (uint32_t i = i0, k = k0; i < i1; i++) {
                        uint32_t cnt = info->bindings[i].count ? info->bindings[i].count : 1;
                        if (!same || memcmp(d + k, pd + k, cnt * sizeof *d)) w[nw++] = mo_write(&info->bindings[i], d + k);
                        k += cnt;
                    }
                    if (nw) rec_push(vk_pipeline_push_fn(), cb, VK_PIPELINE_BIND_POINT_GRAPHICS, info->layout, s, nw, w);
                    MO.e_push += nw != 0, MO.e_pushw += nw;
                    lay[s] = info->layout, pinfo[s] = info, pdesc[s] = (int)q->desc, bound[s] = VK_NULL_HANDLE;
                } else if (q->set[s] != bound[s] || lay[s] != info->layout) {
                    vkCmdBindDescriptorSets(cb, VK_PIPELINE_BIND_POINT_GRAPHICS, info->layout, s, 1, &q->set[s], 0, NULL);
                    bound[s] = q->set[s], lay[s] = info->layout, pinfo[s] = info, pdesc[s] = -1, MO.e_sets++;
                }
            }
            i0 = i1, k0 = k1;
        }
        if (q->vb != vb) {
            const MoVb *v = &MQ.vb[q->vb];
            vkCmdBindVertexBuffers2(cb, 0, 17, v->b, v->o, v->sz, dyn_vi ? NULL : v->str);
            vb = q->vb, MO.e_vb++;
        }
        if (!p || q->ib != p->ib || q->ib_off != p->ib_off || q->it != p->it) vkCmdBindIndexBuffer(cb, q->ib, q->ib_off, q->it);
        vkCmdDrawIndexed(cb, q->count, q->instances, 0, q->base_vertex, q->base_instance);
        MO.e_draws++;
    }
}

static void mvobj_draw_(VkExec *ex, const p_draw_idx *d, VkBuffer ib, VkDeviceSize ib_off, uint64_t t0);
static void mvobj_draw(VkExec *ex, const p_draw_idx *d, VkBuffer ib, VkDeviceSize ib_off) {
    if (MO.failed || !vk_mvprev_on() || !B.st_valid) return;
    static int timed = -1;
    if (timed < 0) timed = rt_knob("MVOBJ_TIMES", "0");   // XCX_MVOBJ_TIMES=1: the summary's times (the clock reads cost)
    if (!timed) return mvobj_draw_(ex, d, ib, ib_off, 0);
    uint64_t t0 = kern_now_ns();
    mvobj_draw_(ex, d, ib, ib_off, t0);
    MO.ns_check += kern_now_ns() - t0;
}

// XCX_MVOBJ_BANKS=1 (test): for scene draws, the words of each other uniform bank (c3, c6, c8-c16) that changed
// since the same shader's draw last frame, logged at frame 3000: where the time that moves wind and water lives
static void mvobj_banks(VkExec *ex) {
    static int on = -1;
    if (on < 0) on = rt_knob("MVOBJ_BANKS", "0");
    if (!on || !B.st_valid) return;
    uint64_t frame = __atomic_load_n(&gfx_counters.frames, __ATOMIC_RELAXED);
    if (frame < 2999 || frame > 3000) return;
    static struct { const GfxShader *vs; int bank; uint64_t frame; float w[64]; int n; } tab[4096];
    static int logged;
    const GfxShaderRes *ur;
    int nu = gfx_shader_resources(B.st.vs, GFX_RES_UBO, &ur);
    for (int i = 0; i < nu; i++) {
        int bank = ur[i].slot;
        if (bank < 3 || bank == 4 || bank == 5 || bank == 7 || bank > 16) continue;
        const p_bind_buf *u = &ex->ubo[NVN_STAGE_VS][bank - 3];
        uint32_t n = u->size < 256 ? (uint32_t)u->size / 4 : 64;
        const float *now = n ? (const float *)vk_usnap_bytes(u->addr, n * 4) : NULL;
        if (!now) continue;
        uint32_t k = (uint32_t)(((uintptr_t)B.st.vs ^ (uint64_t)bank * 0x9E3779B97F4A7C15ull) * 0xff51afd7ed558ccdull >> 52);
        if (frame == 2999) {
            tab[k].vs = B.st.vs, tab[k].bank = bank, tab[k].frame = frame, tab[k].n = (int)n;
            memcpy(tab[k].w, now, n * 4);
        } else if (tab[k].vs == B.st.vs && tab[k].bank == bank && tab[k].frame == 2999 && logged < 80) {
            char line[700];
            int o = 0, nd = 0;
            for (int j = 0; j < tab[k].n && j < (int)n && o < 600; j++)
                if (memcmp(&tab[k].w[j], &now[j], 4)) nd++, o += snprintf(line + o, sizeof line - o, " [%d] %g>%g", j, tab[k].w[j], now[j]);
            if (nd) logged++, rt_log("mvbanks: vs %p c%d size %#llx: %d words%s", (const void *)B.st.vs, bank,
                                     (unsigned long long)u->size, nd, line);
            tab[k].frame = 0;
        }
    }
}

// 1: old is cur a little changed or the same (every float within 10 %, at least 1.0 and at most 4.0); *changed: not
// the same. The cap: TotK's world positions are in the thousands, and 10 % of them let another object's block a few
// units away pass as this one moved; nothing moves 4 units in a frame.
static int mo_similar(const uint8_t *cur, const uint8_t *old, uint64_t n, int *changed) {
    *changed = 0;
    if (!memcmp(cur, old, n)) return 1;
    // word by word as integers; float arithmetic only on two normal floats (the blocks hold integers too, and
    // denormal arithmetic took this loop 1.9 million cycles a block)
    const uint32_t *x = (const uint32_t *)cur, *y = (const uint32_t *)old;
    for (uint64_t w = 0; w < n / 4; w++) {
        if (x[w] == y[w]) continue;
        uint32_t ex = x[w] >> 23 & 0xff, ey = y[w] >> 23 & 0xff;
        if (!ex || ex == 0xff || !ey || ey == 0xff) continue;   // not both normal floats: an integer or a tiny value
        float fx, fy;
        memcpy(&fx, &x[w], 4), memcpy(&fy, &y[w], 4);
        float dd = fabsf(fx - fy), tol = 0.1f * fabsf(fy);
        if (dd > (tol < 1.0f ? 1.0f : tol > 4.0f ? 4.0f : tol)) return 0;
    }
    *changed = 1;
    return 1;
}

// Known native allocations use their actual prior presented-frame bytes. Only
// unidentified bindings retain the legacy address/similarity path. A missing or
// ambiguous known allocation never falls through to a neighboring object's data.
// 1 and *out: found; 0: unavailable, so the draw retains current data.
static int mo_prev_block(VkExec *ex,int index, const p_bind_buf *u, VkDescriptorBufferInfo *out, int *changed) {
    uint64_t max = LIM.ubo_max, n = u->size < max ? u->size : max, pa;
    int how;
    *changed = 0;
    // c9 and c11 keep this frame's block. With the copies the address rule finds for c11 and last frame's c9, the
    // c4 c7 c9 c11 draws (walls, cliffs, arches) got several pixels of motion under a still camera (XCX_MV_CHECK,
    // those draws alone: 34 % of the picture moving; with c11 kept, 0.8 %). With c11 kept, their c9 still changes every
    // frame while nothing moves (the check's per-draw line: about 120 such draws a frame changed in c9 alone), the
    // object scale the picture shows is 0.6-0.8 of theirs, and with Link stopped against a cliff 40-77 % of the picture
    // got 1-3 px of motion that flipped direction, three times the warp error of the camera's vectors. With c9 kept too,
    // the turning run is as good (object warp error 0.46 of the camera's). Why their copies are wrong is not known.
    // XCX_MVPREV_SKIP=<hex bank mask> (test) replaces the default a00 (bit n: cn).
    static long skip = -2;
    if (skip == -2) {
        const char *e = cfg_get("XCX_MVPREV_SKIP");
        skip = e && *e ? strtol(e, NULL, 16) : 0;
    }
    if (skip >> (index + 3) & 1) return 0;
    const RtNativeBufferRef *ref=&ex->native_ubo[NVN_STAGE_VS][index];
    if(ref->owner && ref->generation && !ex->native_recipe) {
        const uint8_t *current=vk_usnap_bytes(u->addr,n);
        if(!current || n>ref->size)return 0;
        const uint8_t *previous=vk_mvprev_native(ref->owner,ref->generation,ref->offset,n,current);
        if(!previous)return 0;
        *changed=memcmp(current,previous,n)!=0;
        if(!*changed)return vk_usnap_find(u->addr,n,LIM.ubo_align,out);
        // scratch is immutable until this draw's GPU fence completes. This is
        // the real prior bytes even for a single-buffer allocation overwritten
        // in place, not a neighbor from the current native address ring.
        memcpy(scratch(ex,n,&out->buffer,&out->offset),previous,n);out->range=n;
        return 1;
    }
    uint64_t c0 = __builtin_ia32_rdtsc();
    int found = vk_mvprev_find(index, u->addr, u->size, &pa, &how);
    uint64_t c1 = __builtin_ia32_rdtsc();
    MO.cyc[0] += c1 - c0, MO.ncyc++, MO.big += n;
    if (index >= 0 && index < 14) MO.lk[index][found ? how : MVPREV_NONE]++;
    if (!found || !vk_usnap_find(pa, n, LIM.ubo_align, out)) return 0;
    if (how == MVPREV_SELF) return 1;   // bound at the same address last frame: not written again
    const uint8_t *map = vk_usnap_map(), *cur = vk_usnap_bytes(u->addr, n);
    uint64_t c2 = __builtin_ia32_rdtsc();
    MO.cyc[1] += c2 - c1;
    if (!cur) return 0;
    const uint8_t *old = map + out->offset;
    static long trust = -2;   // XCX_MVPREV_TRUST=<hex bank mask> (test): the copy found is taken without the check
    if (trust == -2) {
        const char *e = cfg_get("XCX_MVPREV_TRUST");
        trust = e && *e ? strtol(e, NULL, 16) : 0;
    }
    if (trust >> (index + 3) & 1) {
        *changed = memcmp(cur, old, n) != 0;
        return 1;
    }
    int r = mo_similar(cur, old, n, changed);
    MO.cyc[2] += __builtin_ia32_rdtsc() - c2;
    if (!r && index >= 0 && index < 14) MO.lk[index][4]++;
    return r;
}

// mo_prev_block once per block and list: many draws share their blocks (the scene's c14, a model's c7 and c9 across
// its parts), and the lookup with its comparison was most of the checks' time.
static int mo_prev_cached(VkExec *ex,int index, const p_bind_buf *u, VkDescriptorBufferInfo *out, int *changed) {
    static struct { uint64_t gen, snapshot, fence, owner, generation, offset, native_size, addr, size; int index, r, changed; VkDescriptorBufferInfo out; } bc[4096];
    const RtNativeBufferRef *ref=&ex->native_ubo[NVN_STAGE_VS][index];
    uint64_t snapshot=vk_usnap_gen();
    uint32_t i = (uint32_t)((u->addr ^ ref->owner ^ ref->generation ^ ref->offset ^ (uint64_t)index << 56 ^ u->size << 40) * 0x9E3779B97F4A7C15ull >> 52);
    if (bc[i].gen == mo_gen && bc[i].snapshot==snapshot && bc[i].fence==ex->fence && bc[i].owner==ref->owner && bc[i].generation==ref->generation && bc[i].offset==ref->offset && bc[i].native_size==ref->size && bc[i].addr == u->addr && bc[i].size == u->size && bc[i].index == index) {
        *out = bc[i].out, *changed = bc[i].changed;
        return bc[i].r;
    }
    int r = mo_prev_block(ex,index, u, out, changed);
    bc[i].snapshot=snapshot;bc[i].fence=ex->fence;bc[i].owner=ref->owner;bc[i].generation=ref->generation;bc[i].offset=ref->offset;bc[i].native_size=ref->size;
    bc[i].gen = mo_gen, bc[i].addr = u->addr, bc[i].size = u->size, bc[i].index = index;
    bc[i].r = r, bc[i].changed = *changed, bc[i].out = *out;
    return r;
}

static void mvobj_draw_(VkExec *ex, const p_draw_idx *d, VkBuffer ib, VkDeviceSize ib_off, uint64_t t0) {
    mvobj_banks(ex);
    const VkExecTarget *z = &ex->depth;
    if (!vk_dlss_scene_draw(ex) || B.st.samples > 1 || B.st.raster_discard) return;
    // solid geometry only, which tests and writes the scene depth: effects, particles and screen quads write none, and
    // drawn again they would put their motion on the surfaces behind them (DLSS takes those from the surface)
    if (!B.st.ds.dt || !B.st.ds.dw) return;
    // a vertex shader that reads a user bank besides the camera's (c4) may move on its own
    const GfxShaderRes *ur;
    int nu = gfx_shader_resources(B.st.vs, GFX_RES_UBO, &ur), reads = 0;
    for (int i = 0; i < nu; i++) reads |= ur[i].slot >= 3 && ur[i].slot <= 16 && ur[i].slot != 4;
    if (!reads) return;
    MO.cand++;
    uint64_t tp = t0 ? kern_now_ns() : 0;
    if (t0) MO.ns_part[0] += tp - t0, MO.n_part[0]++;
    uint64_t frame = __atomic_load_n(&gfx_counters.frames, __ATOMIC_RELAXED);
    if (MQ.frame != frame || MQ.fence != ex->fence || MQ.depth_fmt != z->format) mo_begin(ex, frame);
    if (!__atomic_load_n(&LIM.ubo_max, __ATOMIC_ACQUIRE)) limits_init();
    // the variant: the translation of the same code and answers, kept per shader once found; it names the banks the
    // position depends on (0: none, the shader is skipped from then on)
    static struct { const GfxShader *of, *vs; uint32_t banks; } vmemo[1024];
    uint32_t vi = (uint32_t)((uintptr_t)B.st.vs * 0x9E3779B97F4A7C15ull >> 54);
    if (vmemo[vi].of != B.st.vs) {
        int has, pending = 0;
        sf_mvprev = 1;
        const GfxShader *v = shader_for(ex, NVN_STAGE_VS, &has, &pending, 0);
        sf_mvprev = 0;
        if (!v || pending) {
            MO.building++;
            return;
        }
        GfxShaderIo io[32];
        uint32_t extra = gfx_shader_outputs(v, io) & ~gfx_shader_outputs(B.st.vs, io);
        uint32_t banks = extra ? gfx_shader_mvprev_banks(v) & (MO_UBANKS | MO_SB) : 0;
        vmemo[vi].of = B.st.vs, vmemo[vi].vs = v, vmemo[vi].banks = banks;
        vk_mvprev_want((banks & MO_UBANKS & ~(1u << MO_CAM)) >> 3);   // binding index = bank - 3
    }
    const GfxShader *vs = vmemo[vi].vs;
    uint32_t banks = vmemo[vi].banks;
    if (!banks || !(banks & ~(1u << MO_CAM))) {
        MO.no_out++;
        return;
    }
    // a position without the scene camera (c4) has a view of its own (c8 c9 c10 [c13]: its c8 is at a new address every
    // frame, last frame's is never found): drawn again it would get this frame's view and no camera motion
    // (XCX_MV_CHECK while turning: 6.2 px end-point error against the camera vectors' 1.7)
    static int noc4 = -1;
    if (noc4 < 0) noc4 = rt_knob("MVOBJ_NOC4", "0");   // XCX_MVOBJ_NOC4=1 (test): drawn again all the same
    if (!(banks >> MO_CAM & 1) && !noc4) {
        MO.no_out++;
        return;
    }
    // only positions that read an object's own blocks: bones (c5), place (c7) or c6. The rest (terrain and grass: c14
    // c15 c16, with or without c9) measured no better than the camera's motion (XCX_MV_CHECK, turning, those draws
    // alone: object warp error 0.112 against the camera's 0.113, the object part 0.4 of what the picture shows) and
    // were half the draws checked and listed. XCX_MVOBJ_ALL=1 (test) takes them again.
    static int all = -1;
    if (all < 0) all = rt_knob("MVOBJ_ALL", "0");
    // palette draws. XCX re-packs its palettes every frame for instanced draws: their slots come from a per-instance
    // stream rewritten each frame, so last frame's palette at the same slot is often another object's (XCX_MV_CHECK,
    // New Los Angeles, camera still, all palette draws: object warp error 0.18 against the camera's 0.07). A draw
    // without per-instance streams reads its slots from its mesh, which stays. XCX_MVOBJ_PALETTE: 0 none, 1 draws
    // without per-instance streams (default), 2 all (test).
    static int palette = -1;
    if (palette < 0) palette = rt_knob_n("MVOBJ_PALETTE", 1);
    if (banks & MO_SB && palette < 2) {
        int inst = !palette || d->instances > 1;
        for (int i = 0; i < 16 && !inst; i++) {
            va_st va;
            memcpy(&va, &B.st.vattr[i], sizeof va);
            inst = B.st.vstream[va.stream & 15].divisor && ex->vbuf[va.stream & 15].address;
        }
        if (inst) {
            MO.no_out++;
            return;
        }
    }
    if (!all && !(banks & (MO_OBJ | MO_SB))) {
        MO.no_out++;
        return;
    }
    // XCX_MVOBJ_ONLY=<hex bank mask> (test): only draws whose position reads no bank outside the mask (bit n: cn)
    static long only = -2;
    if (only == -2) {
        const char *e = cfg_get("XCX_MVOBJ_ONLY");
        only = e && *e ? strtol(e, NULL, 16) : -1;
    }
    if (only >= 0 && banks & ~(uint32_t)only & ~(1u << MO_CAM)) return;
    static long exact = -2;   // XCX_MVOBJ_EXACT=<hex bank mask> (test): only draws with exactly these position banks
    if (exact == -2) {
        const char *e = cfg_get("XCX_MVOBJ_EXACT");
        exact = e && *e ? strtol(e, NULL, 16) : -1;
    }
    if (exact >= 0 && banks != (uint32_t)exact) return;
    mo_mask_note(banks, B.st.vs);
    // last frame's camera and blocks; held still when none of the position's blocks changed (most of the scenery)
    VkDescriptorBufferInfo cam, prevb[17];
    float jit[2];
    if (!vk_dlss_prev_camera(&cam, jit)) {
        MO.nodata++, MO.why[0]++;
        return;
    }
    static struct { uint64_t frame, key, generation, fence, snapshot; int moving; VkDescriptorBufferInfo b[17]; uint32_t have; } memo[8192];
    uint64_t key = banks;
    for (int b = 3; b <= 16; b++)
        if (banks >> b & 1 && b != MO_CAM) {
            const RtNativeBufferRef *ref=&ex->native_ubo[NVN_STAGE_VS][b-3];
            key=(key^ref->owner^ref->generation^ref->offset^ref->size)*0x100000001b3ull;
            key=(key^ex->ubo[NVN_STAGE_VS][b-3].addr^ex->ubo[NVN_STAGE_VS][b-3].size)*0x100000001b3ull;
        }
    uint32_t mi = (uint32_t)(key * 0xff51afd7ed558ccdull >> 51);
    uint32_t have = 0;
    if (memo[mi].frame == frame && memo[mi].key == key && memo[mi].generation==mo_gen && memo[mi].fence==ex->fence && memo[mi].snapshot==vk_usnap_gen()) {
        if (!memo[mi].moving) {
            if (t0) MO.ns_still += kern_now_ns() - tp;
            return (void)MO.still++;
        }
        memcpy(prevb, memo[mi].b, sizeof prevb), have = memo[mi].have;
    } else {
        MO.misses++;
        int moving = 0;
        for (int b = 3; b <= 16; b++) {
            if (!(banks >> b & 1) || b == MO_CAM) continue;
            const p_bind_buf *u = &ex->ubo[NVN_STAGE_VS][b - 3];
            int changed;
            if (u->addr && u->size && mo_prev_cached(ex,b - 3, u, &prevb[b], &changed))
                have |= 1u << b, moving |= changed << b;   // the banks whose block changed
        }
        moving |= (int)(banks & MO_SB);   // a palette's matrices are not compared: drawn again every frame
        memo[mi].generation=mo_gen;memo[mi].fence=ex->fence;memo[mi].snapshot=vk_usnap_gen();
        memo[mi].frame = frame, memo[mi].key = key, memo[mi].moving = moving;
        memcpy(memo[mi].b, prevb, sizeof prevb), memo[mi].have = have;
        if (!moving) {
            if (t0) MO.ns_still += kern_now_ns() - tp;
            return (void)MO.still++;
        }
    }
    if (t0) MO.ns_part[1] += kern_now_ns() - tp, MO.n_part[1]++, tp = kern_now_ns();
    GfxShaderIo io[32];
    uint32_t extra = gfx_shader_outputs(vs, io) & ~gfx_shader_outputs(B.st.vs, io);
    const GfxShaderRes *r;
    if (gfx_shader_resources(vs, GFX_RES_IMG, &r)) {
        MO.storage++;
        return;
    }
    const GfxShader *fs = mo_fs(31 - __builtin_clz(extra));
    if (!fs) {
        MO.no_fs++;
        return;
    }
    VkPipeState ms = B.st;
    ms.vs = vs, ms.fs = fs, ms.feedback = 0;
    memset(ms.color_fmt, 0, sizeof ms.color_fmt);
    ms.color_fmt[0] = NVN_FORMAT_RG16F;
    // blending off (blend_en below); the factors stay the game's, valid NVN values
    ms.color.blend_en = 0, ms.color.logic_op = 0;
    ms.chmask.mask = 0x3;   // r and g of target 0
    ms.ms.a2c = 0;
    // EQUAL: only the surface the draw left in the scene depth. The draw is recorded again with the bytes the game's
    // draw read (mo_pal_prev, pal_gh_copy) and an invariant position, so its depth is bit for bit the same. The game's test with
    // its equal case (LESS -> LEQUAL) also passed where the draw was nearer than the final depth: occluded geometry
    // wrote its vectors over most of the screen. XCX_MVOBJ_EQUAL=0 (test): that test.
    static int eq = -1;
    if (eq < 0) eq = rt_knob("MVOBJ_EQUAL", "1");
    int df = B.st.ds.df;
    df = eq ? NVN_DEPTH_FUNC_EQUAL : df == NVN_DEPTH_FUNC_LESS ? NVN_DEPTH_FUNC_LEQUAL
       : df == NVN_DEPTH_FUNC_GREATER ? NVN_DEPTH_FUNC_GEQUAL : df == NVN_DEPTH_FUNC_LEQUAL || df == NVN_DEPTH_FUNC_GEQUAL ? df
       : NVN_DEPTH_FUNC_EQUAL;
    ms.ds.dt = 1, ms.ds.dw = 0, ms.ds.df = (uint64_t)df, ms.ds.st = 0;
    // the pipeline per state, kept: the lookup hashes and locks the whole state
    static struct { VkPipeState st; VkPipeline p; const VkPipeInfo *info; int used; } pmemo[64];
    static int plast = -1;   // the entry of the last draw: a model's parts in a row share the state, no hash then
    uint32_t pi;
    if (plast >= 0 && pmemo[plast].used && !memcmp(&pmemo[plast].st, &ms, sizeof ms)) {
        pi = (uint32_t)plast;
    } else {
        uint64_t ph = 0xcbf29ce484222325ull;
        for (size_t i = 0; i < sizeof ms; i += 8) {
            uint64_t w8;
            memcpy(&w8, (const uint8_t *)&ms + i, sizeof ms - i < 8 ? sizeof ms - i : 8);
            ph = (ph ^ w8) * 0x100000001b3ull;
        }
        pi = (uint32_t)(ph >> 58);
    }
    const VkPipeInfo *info = NULL;
    VkPipeline pipe;
    int pending = 0;
    if (pmemo[pi].used && !memcmp(&pmemo[pi].st, &ms, sizeof ms)) {
        info = pmemo[pi].info;
        pipe = __atomic_load_n(&info->pipeline, __ATOMIC_ACQUIRE);   // its optimised build once swapped in
        if (!pipe) return;
    } else {
        pipe = vk_pipeline_graphics_async(&ms, &info, &pending, 0);
        if (pending || !pipe || !info) {
            MO.building += pending != 0;
            return;
        }
        pmemo[pi].st = ms, pmemo[pi].p = pipe, pmemo[pi].info = info, pmemo[pi].used = 1;
    }
    plast = (int)pi;
    uint64_t t1 = kern_now_ns();
    if (t0) MO.ns_part[2] += t1 - tp, MO.n_part[2]++;
    if (t0) MO.ns_check -= t1 - t0;   // counted as recording below
    // into the frame's list, past the primary's binding caches (mo_desc); mo_emit records it
    MQ.d = mo_grow(MQ.d, &MQ.cap, MQ.n + 1, sizeof *MQ.d);
    MoDraw *q = &MQ.d[MQ.n];
    float par_in[4] = {(float)z->width, (float)z->height, jit[0], jit[1]};
    if (!MQ.par.buffer || memcmp(par_in, MQ.par_in, sizeof par_in)) {
        VkBuffer pbuf;
        VkDeviceSize poff;
        memcpy(scratch(ex, 16, &pbuf, &poff), par_in, sizeof par_in);
        MQ.par = (VkDescriptorBufferInfo){pbuf, poff, 16};
        memcpy(MQ.par_in, par_in, sizeof par_in);
    }
    memset(mo_ovr, 0, sizeof mo_ovr);
    static int camcur = -1;   // XCX_MVOBJ_CAMCUR=1 (test): this frame's camera block in place of last frame's
    if (camcur < 0) camcur = rt_knob("MVOBJ_CAMCUR", "0");
    for (int bk = 3; bk <= 16; bk++)   // last frame's block, or this frame's where none was found
        mo_ovr[NVN_STAGE_VS][bk + 15] = bk == MO_CAM ? (camcur ? ubo_info(ex, NVN_STAGE_VS, bk) : cam)
                                      : have >> bk & 1 ? prevb[bk] : ubo_info(ex, NVN_STAGE_VS, bk);
    mo_ovr[NVN_STAGE_FS][3] = MQ.par;
    mo_ovr_on = 1;
    int bound = mo_desc(ex, info, q);
    mo_ovr_on = 0;
    if (!bound) {
        MO.storage++;
        return;
    }
    q->pipe = pipe, q->info = info;
    if (!MQ.nst || memcmp(&MQ.st[MQ.nst - 1], &ms, sizeof ms)) {
        MQ.st = mo_grow(MQ.st, &MQ.cst, MQ.nst + 1, sizeof *MQ.st);
        MQ.st[MQ.nst++] = ms;
    }
    q->st = (uint32_t)MQ.nst - 1;
    q->v = vk_exec_draw_viewport(ex), q->sc = vk_exec_scissor(ex);
    q->bias[0] = ex->poly_offset.units, q->bias[1] = ex->poly_offset.clamp, q->bias[2] = ex->poly_offset.factor;
    q->vb = mo_vertex_buffers(ex);
    q->ib = ib, q->ib_off = ib_off;
    q->it = d->itype == NVN_INDEX_TYPE_UNSIGNED_SHORT ? VK_INDEX_TYPE_UINT16 : VK_INDEX_TYPE_UINT32;
    q->count = (uint32_t)d->count, q->instances = d->instances > 0 ? (uint32_t)d->instances : 1;
    q->base_vertex = d->base_vertex, q->base_instance = (uint32_t)d->base_instance;
    q->cam = ex->ubo[NVN_STAGE_VS][MO_CAM - 3].addr;
    MQ.n++;
    MO.draws++;
    for (int i = 0; i < 16; i++)   // the frame's draws per position banks and changed banks (vk_mvobj_frame_masks)
        if (!MF[i].n || (MF[i].mask == banks && MF[i].chg == (uint32_t)memo[mi].moving)) {
            MF[i].mask = banks, MF[i].chg = (uint32_t)memo[mi].moving, MF[i].n++;
            break;
        }
    if (t0) MO.ns_rec += kern_now_ns() - t1, MO.n_rec++;
}

int vk_mvobj_execute(VkExec *ex, uint64_t cam, VkImageView mv, VkImageView depth, VkFormat depth_fmt, uint32_t w,
                     uint32_t h) {
    static uint64_t frames;
    if (++frames % 600 == 0)
        rt_log("vk_exec: per-object motion: %.2f ms a frame checking, %.2f ms listing (%.1f us a draw), %.2f ms recording",
               MO.ns_check / 1e6 / (frames ? frames : 1), MO.ns_rec / 1e6 / (frames ? frames : 1),
               MO.n_rec ? MO.ns_rec / 1e3 / MO.n_rec : 0.0, MO.ns_emit / 1e6 / (frames ? frames : 1));
    if (frames % 600 == 0) {
        char l[1400];
        int o = 0;
        for (int i = 0; i < 32 && MM[i].n && o < 1300; i++)
            o += snprintf(l + o, sizeof l - o, " %#x:%llu (u%d s%d t%d)", MM[i].mask, (unsigned long long)MM[i].n, MM[i].ubo,
                          MM[i].ssbo, MM[i].tex);
        if (o) rt_log("vk_exec: per-object motion position banks (bit n: cn) and draws:%s", l);
        o = 0;
        for (int i = 0; i < 14 && o < 1300; i++)
            if (MO.lk[i][0] + MO.lk[i][1] + MO.lk[i][2] + MO.lk[i][3])
                o += snprintf(l + o, sizeof l - o, " c%d %llu/%llu/%llu/%llu/%llu", i + 3, (unsigned long long)MO.lk[i][0],
                              (unsigned long long)MO.lk[i][1], (unsigned long long)MO.lk[i][2],
                              (unsigned long long)MO.lk[i][3], (unsigned long long)MO.lk[i][4]);
        if (o) rt_log("vk_exec: per-object motion last-frame lookups (none/self/side/nearer/refused):%s", l);
    }
    if (frames % 600 == 0 && MO.ran)
        rt_log("vk_exec: per-object motion recorded a frame: %.0f draws, %.0f pipeline binds, %.0f dynamic states, %.0f "
               "pushes of %.1f bindings, %.0f set binds, %.0f vertex buffer binds; sets written %.0f, reused %.0f",
               (double)MO.e_draws / MO.ran, (double)MO.e_pipe / MO.ran, (double)MO.e_dyn / MO.ran, (double)MO.e_push / MO.ran,
               MO.e_push ? (double)MO.e_pushw / MO.e_push : 0.0, (double)MO.e_sets / MO.ran, (double)MO.e_vb / MO.ran,
               (double)MO.e_setw / MO.ran, (double)MO.e_setreuse / MO.ran);
    if (frames % 600 == 0)
        rt_log("vk_exec: per-object motion checks: filter %.2f ms (%.0f a frame), data %.2f ms (%.0f), variant and "
               "pipeline %.2f ms (%.0f); %.0f objects looked up; still draws %.2f ms", MO.ns_part[0] / 1e6 / frames,
               (double)MO.n_part[0] / frames,
               MO.ns_part[1] / 1e6 / frames, (double)MO.n_part[1] / frames, MO.ns_part[2] / 1e6 / frames,
               (double)MO.n_part[2] / frames, (double)MO.misses / frames, MO.ns_still / 1e6 / frames);
    if (frames % 600 == 0 && MO.ncyc)
        rt_log("vk_exec: per-object motion lookups: %llu cycles finding last frame's, %llu the copies, %llu comparing, "
               "a lookup; %llu bytes a lookup", (unsigned long long)(MO.cyc[0] / MO.ncyc),
               (unsigned long long)(MO.cyc[1] / MO.ncyc), (unsigned long long)(MO.cyc[2] / MO.ncyc),
               (unsigned long long)(MO.big / MO.ncyc));
    if (frames % 600 == 0)
        rt_log("vk_exec: per-object motion: %llu draws read place or bones, %llu of them still, %llu drawn again, %llu without last frame's data, %llu "
               "waiting for a shader or pipeline; %llu frames ran, %llu dropped (no data: camera %llu, bones %llu, place %llu, "
               "bones copy %llu, place copy %llu; uniform alignment %llu; variant without its output %llu, with storage %llu, "
               "no fragment shader %llu; another camera %llu)",
               (unsigned long long)MO.cand, (unsigned long long)MO.still, (unsigned long long)MO.draws, (unsigned long long)MO.nodata,
               (unsigned long long)MO.building,
               (unsigned long long)MO.ran, (unsigned long long)MO.dropped, (unsigned long long)MO.why[0],
               (unsigned long long)MO.why[1], (unsigned long long)MO.why[2], (unsigned long long)MO.why[3],
               (unsigned long long)MO.why[4], (unsigned long long)LIM.ubo_align, (unsigned long long)MO.no_out,
               (unsigned long long)MO.storage, (unsigned long long)MO.no_fs, (unsigned long long)MO.other_cam);
    if(frames%600==0){
        uint64_t bytes=0,count=0;for(PalHistory *p=palettes;p;p=p->next){count++;bytes+=p->history[0].capacity+p->history[1].capacity;}
        rt_log("vk_exec: motion palettes: %llu allocations, %.2f MiB, %llu unavailable allocations, %llu invalid ranges",
            (unsigned long long)count,bytes/1048576.0,(unsigned long long)pal_missing,(unsigned long long)pal_invalid);
    }
    if (!MQ.n) return 0;
    static int exec = -1;
    if (exec < 0) exec = rt_knob("MVOBJ_EXEC", "1");   // XCX_MVOBJ_EXEC=0: listed, never recorded (test)
    if (!exec) {
        mo_drop();
        return 0;
    }
    uint64_t frame = __atomic_load_n(&gfx_counters.frames, __ATOMIC_RELAXED);
    if (MQ.frame != frame || MQ.fence != ex->fence || MQ.depth_fmt != depth_fmt) {
        mo_drop();
        return 0;
    }
    int fo = 0;
    for (int i = 0; i < 16 && MF[i].n && fo < (int)sizeof fm_last - 40; i++)
        fo += snprintf(fm_last + fo, sizeof fm_last - fo, " %#x/%#x:%u", MF[i].mask, MF[i].chg, MF[i].n);
    if (!fo) fm_last[0] = 0;
    // only draws with the scene camera block (vk_dlaa.c mv_pass's): last frame's camera they get is that block's, and
    // a draw of another view would move by the difference between the two views
    int kept = 0;
    for (int i = 0; i < MQ.n; i++)
        if (MQ.d[i].cam == cam) MQ.d[kept++] = MQ.d[i];
        else MO.other_cam++;
    MQ.n = kept;
    if (!MQ.n) {
        mo_drop();
        return 0;
    }
    uint64_t t0 = kern_now_ns();
    VkCommandBuffer cb = ex->cb;
    VkRenderingAttachmentInfo ca = {.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO, .imageView = mv,
                                    .imageLayout = VK_IMAGE_LAYOUT_GENERAL, .loadOp = VK_ATTACHMENT_LOAD_OP_LOAD,
                                    .storeOp = VK_ATTACHMENT_STORE_OP_STORE};
    VkRenderingAttachmentInfo da = {.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO, .imageView = depth,
                                    .imageLayout = VK_IMAGE_LAYOUT_GENERAL, .loadOp = VK_ATTACHMENT_LOAD_OP_LOAD,
                                    .storeOp = VK_ATTACHMENT_STORE_OP_STORE};
    VkRenderingInfo ri = {.sType = VK_STRUCTURE_TYPE_RENDERING_INFO, .renderArea = {{0, 0}, {w, h}}, .layerCount = 1,
                          .colorAttachmentCount = 1, .pColorAttachments = &ca, .pDepthAttachment = &da};
    vkCmdBeginRendering(cb, &ri);   // through the recorder (vk_rec.h), in order with the draws and the end
    mo_emit(cb);
    vkCmdEndRendering(cb);
    pal_gh_copy(cb);   // this frame's palettes, for the next frame's motion pass
    // the draws left their pipeline, descriptors, buffers and dynamic state bound: the next game draw sets everything
    vk_exec_draw_new_cb();
    ex->dirty = VK_EXEC_DIRTY_ALL;
    ex->recorded += MQ.n;
    MQ.n = MQ.nst = MQ.nvb = 0, MQ.ndesc = 0, MQ.frame = 0;
    MO.ran++;
    MO.ns_emit += kern_now_ns() - t0;
    return 1;
}

static void bind_index(VkExec *ex, const void *data, uint64_t bytes, VkIndexType type) {
    VkBuffer b;
    VkDeviceSize o;
    memcpy(scratch(ex, bytes, &b, &o), data, bytes);
    vkCmdBindIndexBuffer(ex->cb, b, o, type);
    ex->recorded++;
}

static void op_draw(VkExec *ex, const p_draw *d) {
    c0_binst = (uint32_t)d->base_instance;
    if (d->count <= 0 || !prepare_draw(ex, d->prim, d->count, 0, d->instances > 0 ? (uint32_t)d->instances : 1)) return;
    vk_exec_frame.draws++;
    uint32_t inst = d->instances > 0 ? (uint32_t)d->instances : 1, first = (uint32_t)d->first, n = (uint32_t)d->count;
    if (d->prim == NVN_DRAW_PRIMITIVE_QUADS && n >= 4) {   // quads become two triangles each
        uint32_t q = n / 4;
        uint32_t *ix = malloc(sizeof *ix * 6 * q);
        if (!ix) rt_fatal("vk: out of memory");
        for (uint32_t i = 0; i < q; i++) {
            uint32_t v = first + 4 * i, k[6] = {0, 1, 2, 0, 2, 3};
            for (int j = 0; j < 6; j++) ix[6 * i + j] = v + k[j];
        }
        bind_index(ex, ix, sizeof *ix * 6 * q, VK_INDEX_TYPE_UINT32);
        free(ix);
        vkCmdDrawIndexed(ex->cb, 6 * q, inst, 0, 0, (uint32_t)d->base_instance);
    } else if (d->prim == NVN_DRAW_PRIMITIVE_LINE_LOOP && n >= 2) {   // a strip that returns to its first vertex
        uint32_t *ix = malloc(sizeof *ix * (n + 1));
        if (!ix) rt_fatal("vk: out of memory");
        for (uint32_t i = 0; i < n; i++) ix[i] = first + i;
        ix[n] = first;
        bind_index(ex, ix, sizeof *ix * (n + 1), VK_INDEX_TYPE_UINT32);
        free(ix);
        vkCmdDrawIndexed(ex->cb, n + 1, inst, 0, 0, (uint32_t)d->base_instance);
    } else {
        RtVertexFetch source={.count=n,.vertices=n,.first=first,.first_instance=(uint32_t)d->base_instance};
        vk_rt_sun_mesh_source(ex,d->prim,&source);
        vk_rt_sun_capture(ex, d->prim, n, inst, ((uint64_t)first<<32) | (uint32_t)d->base_instance);
        vkCmdDraw(ex->cb, n, inst, first, (uint32_t)d->base_instance);
    }
    ex->recorded++;
    vk_rt_sun_after_draw(ex);
}

// Primitive restart of an indexed draw. NVN restarts strips wherever an index equals the SetPrimitiveRestart value;
// Vulkan restarts only at the all-ones value of the bound index type, and only strips and fans without
// primitiveTopologyListRestart. Byte indices are widened to 16 bits, so their restart value becomes 0xffff
// (op_draw_idx). Without restart the 0xffff entries of XCX's terrain and cliff strips fetch vertex 65535 + base and
// the triangles around them drop out.
static int restart_for(const VkExec *ex, int prim, int itype) {
    if (!ex->prim_restart.enable) return 0;
    switch (vk_pipeline_topology(prim)) {
    case VK_PRIMITIVE_TOPOLOGY_LINE_STRIP: case VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP: case VK_PRIMITIVE_TOPOLOGY_TRIANGLE_FAN:
    case VK_PRIMITIVE_TOPOLOGY_LINE_STRIP_WITH_ADJACENCY: case VK_PRIMITIVE_TOPOLOGY_TRIANGLE_STRIP_WITH_ADJACENCY: break;
    default: return 0;   // lists: a restart index only drops the unfinished primitive
    }
    static const uint32_t all_ones[3] = {0xffu, 0xffffu, 0xffffffffu};
    if (ex->prim_restart.index == all_ones[itype]) return 1;
    warn_once(W_RESTART, "primitive restart index %#x with %d-byte indices is not replayed: strips drawn without restart",
              ex->prim_restart.index, 1 << itype);
    return 0;
}

static void op_draw_idx(VkExec *ex, const p_draw_idx *d) {
    c0_binst = (uint32_t)d->base_instance;
    static const uint32_t isize[3] = {1, 2, 4};
    if (d->itype < 0 || d->itype > 2) return warn_once(W_INDEX, "index type %d is unknown: draw skipped", d->itype);
    int restart = restart_for(ex, d->prim, d->itype);
    if (d->count <= 0 || !prepare_draw(ex, d->prim, d->count, restart, d->instances > 0 ? (uint32_t)d->instances : 1)) return;
    vk_exec_frame.draws++;
    uint64_t bytes = (uint64_t)d->count * isize[d->itype];
    VkMemSpan sp;
    if (!vk_mem_resolve(d->ibuf, bytes, &sp)) return warn_once(W_INDEX, "index buffer %#llx is not backed: draws with it are skipped", (unsigned long long)d->ibuf);
    if (d->prim == NVN_DRAW_PRIMITIVE_QUADS) {   // Vulkan has no quads: each 4 indices become two triangles (XCX text)
        if (sp.alloc) return warn_once(W_INDEX, "indexed quads with indices in device-local memory: draw skipped");
        uint32_t q = (uint32_t)d->count / 4;
        if (!q) return;
        vk_mem_count(sp.cls, VK_MUSE_CPU_READ, bytes);
        vk_mem_count(VK_MCLS_SCRATCH, VK_MUSE_IB, 24ull * q);
        uint32_t *ix = malloc(sizeof *ix * 6 * (size_t)q);
        if (!ix) rt_fatal("vk: out of memory");
        const void *src = (const void *)(uintptr_t)d->ibuf;
        for (uint32_t i = 0; i < q; i++) {
            static const uint8_t k[6] = {0, 1, 2, 0, 2, 3};
            for (int j = 0; j < 6; j++) {
                uint32_t at = 4 * i + k[j];
                ix[6 * i + j] = d->itype == NVN_INDEX_TYPE_UNSIGNED_BYTE ? ((const uint8_t *)src)[at]
                              : d->itype == NVN_INDEX_TYPE_UNSIGNED_SHORT ? ((const uint16_t *)src)[at]
                              : ((const uint32_t *)src)[at];
            }
        }
        bind_index(ex, ix, sizeof *ix * 6 * q, VK_INDEX_TYPE_UINT32);
        free(ix);
        vkCmdDrawIndexed(ex->cb, 6 * q, d->instances > 0 ? (uint32_t)d->instances : 1, 0, d->base_vertex,
                         (uint32_t)d->base_instance);
        ex->recorded++;
        vk_rt_sun_after_draw(ex);
        return;
    }
    if (d->itype == NVN_INDEX_TYPE_UNSIGNED_BYTE) {   // no uint8 index type here: widen (host-readable backing only)
        if (sp.alloc) return warn_once(W_INDEX, "byte indices in device-local memory: draw skipped");
        vk_mem_count(sp.cls, VK_MUSE_CPU_READ, bytes);
        vk_mem_count(VK_MCLS_SCRATCH, VK_MUSE_IB, 2 * bytes);
        uint16_t *ix = malloc(sizeof *ix * (size_t)d->count);
        if (!ix) rt_fatal("vk: out of memory");
        for (int i = 0; i < d->count; i++) {
            uint8_t v = ((const uint8_t *)(uintptr_t)d->ibuf)[i];
            ix[i] = restart && v == 0xff ? 0xffff : v;
        }
        bind_index(ex, ix, sizeof *ix * (size_t)d->count, VK_INDEX_TYPE_UINT16);
        free(ix);
    } else if (sp.offset % isize[d->itype]) {
        return warn_once(W_INDEX, "index buffer %#llx is not aligned to its index size: draw skipped", (unsigned long long)d->ibuf);
    } else {
        VK_MEM_USE(sp);
        vkCmdBindIndexBuffer(ex->cb, sp.buffer, sp.offset, d->itype == NVN_INDEX_TYPE_UNSIGNED_SHORT ? VK_INDEX_TYPE_UINT16 : VK_INDEX_TYPE_UINT32);
        ex->recorded++;
        vk_mem_count(sp.cls, VK_MUSE_IB, bytes);
        VK_MEM_BOUND(sp);
    }
    RtVertexFetch source={.indices=d->ibuf,.index_bytes=bytes,.count=(uint32_t)d->count,.vertices=(uint32_t)d->count,
        .base_vertex=(uint32_t)d->base_vertex,.first_instance=(uint32_t)d->base_instance,.index_size=isize[d->itype]};
    vk_rt_sun_mesh_source(ex,d->prim,&source);
    vk_rt_sun_capture(ex, d->prim, (uint32_t)d->count, d->instances > 0 ? (uint32_t)d->instances : 1,
        d->ibuf ^ ((uint64_t)(uint32_t)d->base_vertex<<32) ^ (uint32_t)d->base_instance ^ ((uint64_t)d->itype<<60));
    vkCmdDrawIndexed(ex->cb, (uint32_t)d->count, d->instances > 0 ? (uint32_t)d->instances : 1, 0, d->base_vertex,
                     (uint32_t)d->base_instance);
    ex->recorded++;
    vk_rt_sun_after_draw(ex);
    if (d->itype != NVN_INDEX_TYPE_UNSIGNED_BYTE) mvobj_draw(ex, d, sp.buffer, sp.offset);
}

// DrawElementsIndirect: the arguments are read by the GPU from the pool buffer (they are often written by an earlier
// dispatch), as nxnative nvn_mtl.m does. The base instance stays out of c0 (0x644): c0 cannot be patched by a transfer
// inside a pass; gl_BaseInstance of the Vulkan draw is the argument's. Byte indices need the count to be widened: skipped.
static void op_draw_idx_ind(VkExec *ex, const p_draw_idx_ind *d) {
    c0_binst = 0;
    if (d->itype != NVN_INDEX_TYPE_UNSIGNED_SHORT && d->itype != NVN_INDEX_TYPE_UNSIGNED_INT)
        return warn_once(W_INDEX, "indirect draw with index type %d: skipped", d->itype);
    VkMemSpan ib, ip;
    if (!vk_mem_resolve(d->ind, sizeof(VkDrawIndexedIndirectCommand), &ip) || ip.offset % 4)
        return warn_once(W_INDIRECT, "indirect draw arguments at %#llx are not backed or not aligned: draws skipped", (unsigned long long)d->ind);
    if (!vk_mem_resolve(d->ibuf, 1, &ib) || ib.offset % (d->itype == NVN_INDEX_TYPE_UNSIGNED_SHORT ? 2 : 4))
        return warn_once(W_INDEX, "index buffer %#llx is not backed or not aligned: indirect draws skipped", (unsigned long long)d->ibuf);
    if (!prepare_draw(ex, d->prim, 0x7fffffff, restart_for(ex, d->prim, d->itype), 0)) return;
    vk_exec_frame.draws++;
    VK_MEM_USE(ip);
    VK_MEM_USE(ib);
    vkCmdBindIndexBuffer(ex->cb, ib.buffer, ib.offset, d->itype == NVN_INDEX_TYPE_UNSIGNED_SHORT ? VK_INDEX_TYPE_UINT16 : VK_INDEX_TYPE_UINT32);
    vkCmdDrawIndexedIndirect(ex->cb, ip.buffer, ip.offset, 1, sizeof(VkDrawIndexedIndirectCommand));
    ex->recorded += 2;
    vk_mem_count(ip.cls, VK_MUSE_IND, sizeof(VkDrawIndexedIndirectCommand));
    VK_MEM_BOUND(ip);
    VK_MEM_BOUND(ib);
}

// ---- dispatch and uniform buffer updates

static void op_dispatch(VkExec *ex, const p_dispatch *d) {
    if (d->x <= 0 || d->y <= 0 || d->z <= 0) return;
    if (!ex->prog) return warn_once(W_PROGRAM, "a dispatch without a bound program is skipped");
    cb_res(ex);
    dummies_init();
    int present;
    const GfxShader *cs = shader_for(ex, NVN_STAGE_CS, &present, NULL, 0);   // synchronous: a skipped dispatch changes results
    if (!cs) return;
    const VkPipeInfo *info = NULL;
    VkPipeline p = vk_pipeline_compute(cs, &info);
    if (!p || !info) return warn_once(W_PIPELINE, "a compute pipeline could not be created: dispatches with it are skipped");
    vk_exec_barrier(ex);   // ends the pass; earlier writes are visible to the shader
    bind_pipeline(ex, VK_PIPELINE_BIND_POINT_COMPUTE, p);
    c0_dim[0] = (uint32_t)d->x, c0_dim[1] = (uint32_t)d->y, c0_dim[2] = (uint32_t)d->z;
    bind_resources(ex, info);
    vkCmdDispatch(ex->cb, (uint32_t)d->x, (uint32_t)d->y, (uint32_t)d->z);
    ex->recorded++;
    if (vk_dump_armed) vk_dump_dispatch(ex, cs, p, info, d);
}

// DispatchComputeIndirect: vkCmdDispatchIndirect from the pool buffer. The shader reads the group counts from c0 0x200,
// so they are copied there on the GPU, into a c0 range no other dispatch uses, before the dispatch.
static void op_dispatch_ind(VkExec *ex, const p_dispatch_ind *d) {
    if (!ex->prog) return warn_once(W_PROGRAM, "a dispatch without a bound program is skipped");
    VkMemSpan ip;
    if (!vk_mem_resolve(d->ind, sizeof(VkDispatchIndirectCommand), &ip) || ip.offset % 4)
        return warn_once(W_INDIRECT, "indirect dispatch arguments at %#llx are not backed or not aligned: skipped", (unsigned long long)d->ind);
    cb_res(ex);
    dummies_init();
    int present;
    const GfxShader *cs = shader_for(ex, NVN_STAGE_CS, &present, NULL, 0);
    if (!cs) return;
    const VkPipeInfo *info = NULL;
    VkPipeline p = vk_pipeline_compute(cs, &info);
    if (!p || !info) return warn_once(W_PIPELINE, "a compute pipeline could not be created: dispatches with it are skipped");
    vk_exec_barrier(ex);
    VK_MEM_USE(ip);
    bind_pipeline(ex, VK_PIPELINE_BIND_POINT_COMPUTE, p);
    c0_dim[0] = c0_dim[1] = c0_dim[2] = 0;
    B.c0_valid[2] = 0;   // a fresh c0 range: the copy below must not change one an earlier dispatch reads
    bind_resources(ex, info);
    if (B.c0_valid[2]) {   // the shader binds c0
        VkBufferCopy cp = {ip.offset, B.c0_off[2] + 0x200, sizeof(VkDispatchIndirectCommand)};
        vkCmdCopyBuffer(ex->cb, ip.buffer, B.c0_buf[2], 1, &cp);
        ex->recorded++;
        vk_exec_barrier(ex);
        B.c0_valid[2] = 0;   // the range no longer holds B.c0[2]
    }
    vkCmdDispatchIndirect(ex->cb, ip.buffer, ip.offset);
    ex->recorded++;
    vk_mem_count(ip.cls, VK_MUSE_IND, sizeof(VkDispatchIndirectCommand));
    VK_MEM_BOUND(ip);
    if (vk_dump_armed) vk_dump_dispatch(ex, cs, p, info, &(p_dispatch){0, 0, 0, d->caller});
}

static void op_update_ub(VkExec *ex, const p_update_ub *u) {
    if (!u->size) return;
    VkMemSpan sp;
    if (!vk_mem_resolve(u->dst, u->size, &sp)) return warn_once(W_UB, "UpdateUniformBuffer to %#llx is not backed: dropped", (unsigned long long)u->dst);
    cb_res(ex);
    vk_exec_barrier(ex);   // earlier draws finished with the old contents
    VkBuffer b;
    VkDeviceSize o;
    memcpy(scratch(ex, u->size, &b, &o), u->data, u->size);
    VK_MEM_PICK(sp);
    VkBufferCopy cp = {o, sp.offset, u->size};
    vkCmdCopyBuffer(ex->cb, b, sp.buffer, 1, &cp);
    vk_mem_gpu_wrote(&sp, u->size);
    vk_usnap_drop(u->dst, u->size);
    ex->recorded++;
    vk_mem_count(sp.cls, VK_MUSE_GPU_WRITE, u->size);
    note_written(ex, u->dst, u->size);
    upd_note(ex, u);
}

// ---- bind ops

static void bind_handles(uint64_t *dst, int cap, const p_bind_handles *b) {
    if (b->stage < 0 || b->stage >= 6 || b->first < 0 || b->n < 0 || b->n > 32 || b->first + b->n > cap) {
        warn_once(W_BIND, "a bind of %d handles at %d of stage %d is out of range: ignored", b->n, b->first, b->stage);
        return;
    }
    memcpy(&dst[b->first], b->h, sizeof(uint64_t) * (size_t)b->n);
}

void vk_exec_op_draw(VkExec *ex, uint32_t op, const void *payload) {
    switch (op) {
    case OP_BIND_PROGRAM: {
        const p_bind_program *b = payload;
        ex->prog = b->prog, ex->prog_stages = b->stages;
        bind_gen++;
        break;
    }
    case OP_BIND_STATE: {
        const p_bind_state *b = payload;
        blend_st bs;
        switch (b->kind) {
        case 0:
            memcpy(&bs, b->bytes, sizeof bs);
            if (bs.target < 8) ex->pipe.blend[bs.target] = bs;
            break;
        case 1: memcpy(&ex->pipe.color, b->bytes, sizeof ex->pipe.color); break;
        case 2: memcpy(&ex->pipe.chmask, b->bytes, sizeof ex->pipe.chmask); break;
        case 3: memcpy(&ex->pipe.ms, b->bytes, sizeof ex->pipe.ms); break;
        case 4: memcpy(&ex->pipe.poly, b->bytes, sizeof ex->pipe.poly); break;
        case 5: memcpy(&ex->pipe.ds, b->bytes, sizeof ex->pipe.ds); break;
        case 6: memcpy(&ex->point_size, b->bytes, sizeof ex->point_size); break;
        }
        break;
    }
    case OP_BIND_VATTR: {
        const p_bind_vattr *b = payload;
        if (b->first < 0 || b->n < 0 || b->first + b->n > 16) break;
        memset(ex->pipe.vattr, 0, sizeof ex->pipe.vattr);   // MNG: the new list replaces the old one
        memcpy(&ex->pipe.vattr[b->first], b->st, sizeof(uint32_t) * (size_t)b->n);
        break;
    }
    case OP_BIND_VSTREAM: {
        const p_bind_vstream *b = payload;
        if (b->first < 0 || b->n < 0 || b->first + b->n > 16) break;
        memset(ex->pipe.vstream, 0, sizeof ex->pipe.vstream);
        memcpy(&ex->pipe.vstream[b->first], b->st, sizeof(vs_st) * (size_t)b->n);
        break;
    }
    case OP_BIND_VBUF: {
        const p_bind_vbuf *b = payload;
        if (b->first < 0 || b->n < 0 || b->first + b->n > 16) break;
        memcpy(&ex->vbuf[b->first], b->r, sizeof(NVNbufferRange) * (size_t)b->n);
        break;
    }
    case OP_BIND_UBO: {
        const p_bind_buf *b = payload;
        if (b->stage >= 0 && b->stage < 6 && b->index >= 0 && b->index < 18) {
            ex->ubo[b->stage][b->index] = *b;ex->native_ubo[b->stage][b->index]=ex->native_buffer;
            ex->private_ubo[b->stage][b->index]=NULL;
        }
        memset(&ex->native_buffer,0,sizeof ex->native_buffer);
        bind_gen++;
        break;
    }
    case OP_BIND_SSBO: {
        const p_bind_buf *b = payload;
        if (b->stage >= 0 && b->stage < 6 && b->index >= 0 && b->index < 16) {
            ex->ssbo[b->stage][b->index] = *b;ex->native_ssbo[b->stage][b->index]=ex->native_buffer;
            ex->private_ssbo[b->stage][b->index]=NULL;
        }
        memset(&ex->native_buffer,0,sizeof ex->native_buffer);
        bind_gen++;
        break;
    }
    case OP_RT_BIND_BYTES: {
        const p_rt_bind_bytes *p=payload;const p_bind_buf *b=&p->binding;
        if (!ex->native_recipe || p->storage>1 || b->stage<0 || b->stage>=6 ||
            b->index<0 || b->index>=(p->storage?16:18)) rt_fatal("vk: invalid private buffer binding");
        if (p->storage) {
            ex->ssbo[b->stage][b->index]=*b;ex->private_ssbo[b->stage][b->index]=p;
            ex->native_ssbo[b->stage][b->index]=p->reference;
        } else {
            ex->ubo[b->stage][b->index]=*b;ex->private_ubo[b->stage][b->index]=p;
            ex->native_ubo[b->stage][b->index]=p->reference;
        }
        memset(&ex->native_buffer,0,sizeof ex->native_buffer);bind_gen++;break;
    }
    case OP_BIND_TEX: {
        const p_bind_handles *b = payload;
        bind_handles(b->stage >= 0 && b->stage < 6 ? ex->tex[b->stage] : NULL, 128, b);
        ex->tex_serial++;
        bind_gen++;
        break;
    }
    case OP_BIND_SAMP: {
        const p_bind_handles *b = payload;
        bind_handles(b->stage >= 0 && b->stage < 6 ? ex->samp[b->stage] : NULL, 128, b);
        break;
    }
    case OP_BIND_IMG: {
        const p_bind_handles *b = payload;
        bind_handles(b->stage >= 0 && b->stage < 6 ? ex->img[b->stage] : NULL, 32, b);
        ex->tex_serial++;   // the shader memo's handle check (feedback_scan reads only textures: a rescan at most)
        bind_gen++;
        break;
    }
    case OP_UPDATE_UB: op_update_ub(ex, payload); break;
    case OP_DRAW: op_draw(ex, payload); break;
    case OP_DRAW_IDX: op_draw_idx(ex, payload); break;
    case OP_DISPATCH: op_dispatch(ex, payload); break;
    case OP_DRAW_IDX_IND: op_draw_idx_ind(ex, payload); break;
    case OP_DISPATCH_IND: op_dispatch_ind(ex, payload); break;
    default: rt_fatal("vk: op %s is not a draw op", nvn_op_name(op));
    }
}

// The last executed list's draws as " <position banks>/<changed banks>:<draws>" (bit n: cn), for XCX_MV_CHECK's lines.
const char *vk_mvobj_frame_masks(void) { return fm_last; }
