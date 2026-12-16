// Vulkan surface and swapchain, present blit, 60 Hz vsync thread, focus: the window-system-free half of the window
// (the other half: gfx_window_win.c with Win32, gfx_window_sdl.c with SDL, through gfx_wsys.h).
// Swapchain set-up ported from LAS Recomp, runtime/nvn/vulkan/device.c:254-330 (https://github.com/peiikai/LASRecomp @
// da35b83a9611d046a9a681aae668d7085954d37f, MIT, Copyright (c) 2026 Peiikai). Focus and vsync behaviour from
// MacNativeGames, games/totk/runtime/frontend.m:88-97, 175-176, 350-352 (https://github.com/ly05010419/MacNativeGames @
// b75be8cfa704df3701e86130c8ced268e79d6b11, MIT, Copyright (c) 2026 MacNativeGames contributors).
//
// Threads: the window thread (the back end's) owns the window and never runs guest code. The vsync thread signals the
// bound system events. Presents come from any host thread (the back end's present worker) and take g_pl; every queue
// submission takes the recursive queue lock (vk_queue_lock). The swapchain is rebuilt lazily: a resize only marks it
// dirty (gfx_window_mark_dirty), the next present (or gfx_window_resize) rebuilds it.
//
// The in-game menu (ui/menu.h) draws over the game image in the present's command buffer, after the blit. The window's
// size and window mode are the settings XCX_WINDOW_SIZE and XCX_FULLSCREEN, which the back end applies at start
// and whenever a cfg_set changes them (window_settings_live -> gfx_window_apply_settings).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "cfg.h"
#include "flight.h"
#include "fs.h"
#include "gfx.h"
#include "gfx_wsys.h"
#include "nvn_api.h"
#include "ui/menu.h"
#include "vk.h"
#include "vk_dlss.h"
#include "vk_sl_wsi.h"
#include "platform/platform.h"

uint64_t kern_now_ns(void);
#define FRAMES 2
#define MAX_IMAGES 16
#define VSYNC_NS 1000000000ull
#define VSYNC_HZ 60

// ---- queue lock
static PlatRMutex g_ql;
// XCX_TRACE=present: time spent waiting for the queue lock, the present fence, the acquire and vkQueuePresentKHR,
// summed since the last present line (vk_present_times).
static volatile uint64_t g_t_ql, g_t_fence, g_t_acq, g_t_qp, g_t_qp_max;
void vk_queue_lock(void) {
    if (!(rt_trace & RT_TRACE_PRESENT)) { plat_rmutex_lock(&g_ql); return; }
    uint64_t t0 = kern_now_ns();
    plat_rmutex_lock(&g_ql);
    __atomic_fetch_add(&g_t_ql, kern_now_ns() - t0, __ATOMIC_RELAXED);
}
void vk_present_times(double out[5]) {
    uint64_t *v[5] = {(uint64_t *)&g_t_ql, (uint64_t *)&g_t_fence, (uint64_t *)&g_t_acq, (uint64_t *)&g_t_qp, (uint64_t *)&g_t_qp_max};
    for (int i = 0; i < 5; i++) out[i] = __atomic_exchange_n(v[i], 0, __ATOMIC_RELAXED) / 1e6;
}
void vk_queue_unlock(void) { plat_rmutex_unlock(&g_ql); }

// ---- window state shared with the back end
static VkSurfaceKHR g_surface;
static volatile int32_t g_dirty;               // the window was resized; swapchain stale
static volatile int32_t g_focused = 1;
static volatile int32_t g_focus_msgs;
static PlatRMutex g_start_lock;       // gfx_window_start / vsync start
static int g_started;

void gfx_window_mark_dirty(void) { plat_xchg32(&g_dirty, 1); }

// The window gained or lost the focus: the game hears it as nn::oe's focus state and a notification message.
void gfx_window_focus_changed(int in) {
    plat_xchg32(&g_focused, in);
    oe_set_focus(in);                          // pinned to 1 by XCX_ASSUME_FOCUS inside
    oe_push_message(OE_MSG_FOCUS_STATE_CHANGED);
    plat_inc32(&g_focus_msgs);
}

// The window was closed: the process ends with it, as in MNG, once a save Commit still running in the background is
// done.
void gfx_window_closed(void) {
    rt_log("gfx: window closed; exiting");
    fs_save_flush();
    vk_pipeline_save();
    prof_write();   // plat_exit runs no atexit handlers
    plat_exit(0);
}

// XCX_FULLSCREEN: 0 a window, borderless a window without a frame over the monitor that the desktop still composes (the
// taskbar and Alt+Tab come up over it), 1 the same window with the driver allowed to take the monitor for the swapchain
// (exclusive fullscreen at the desktop's mode). Any other value counts as 1, as when the key was a switch.
// XCX_WINDOW_SIZE=<w>x<h>: client area of the window (the swapchain follows the window; the game image is scaled to it).
int gfx_cfg_window_mode(void) {
    const char *v = cfg_value("XCX_FULLSCREEN");
    return !strcmp(v, "0") ? GFX_WINDOWED : !strcmp(v, "borderless") ? GFX_BORDERLESS : GFX_FULLSCREEN;
}

const char *gfx_window_mode_value(int mode) {
    return mode == GFX_BORDERLESS ? "borderless" : mode == GFX_FULLSCREEN ? "1" : "0";
}

void gfx_cfg_window_size(int *w, int *h) {
    int x = 0, y = 0;
    const char *size = cfg_value("XCX_WINDOW_SIZE");
    if (!strcmp(size, "display") && getenv("XCX_PT_DESKTOP")) size = getenv("XCX_PT_DESKTOP");
    if (sscanf(size, "%dx%d", &x, &y) != 2 || x < 640 || y < 360 || x > 7680 || y > 4320)
        sscanf(cfg_meta("WINDOW_SIZE")->def, "%dx%d", &x, &y);   // unparsable or out of range: the default
    *w = x;
    *h = y;
}

// The refresh rate of the window's monitor (XCX_FPS_LIMIT=display), measured by the back end's window thread when the
// window opens, lands on another monitor or the display mode changes; readers take the stored value.
static volatile int32_t g_rate_mhz;   // millihertz, 0 unknown

void gfx_window_set_refresh(double hz) {
    int32_t mhz = (int32_t)(hz * 1000 + 0.5);
    if (plat_xchg32(&g_rate_mhz, mhz) != mhz) rt_log("gfx: monitor refresh rate %.3f Hz", hz);
}

double gfx_window_refresh_hz(void) { return plat_cas32(&g_rate_mhz, 0, 0) / 1000.0; }

// ---- swapchain and present state (g_pl)
static PlatRMutex g_pl;
static VkSwapchainKHR g_sc;
static VkFormat g_sc_fmt;
static int g_sc_hdr;                        // HDR10 (XCX_HDR, vk_hdr.c): PQ code values in Rec. 2020
static VkExtent2D g_sc_ext;
static int g_sc_client[2];                  // the window client size the swapchain was made for
static int g_scaler;                        // the last present: 0 the game image 1:1, 1 scaled by the blit, 2 by FSR
static uint32_t g_sc_n;
static VkImage g_sc_img[MAX_IMAGES];
static VkImageView g_sc_view[MAX_IMAGES];   // colour attachment views for the menu overlay
static VkSemaphore g_render_done[MAX_IMAGES];
// The last present_image call's game image, for vk_present_repeat: the text entry shows it again while the game waits.
static struct { VkImage src; VkImageLayout layout; VkFormat fmt; int w, h, crop[4], has_crop; } g_last;
static VkCommandPool g_pool;
static VkCommandBuffer g_cb[FRAMES];
static VkFence g_fence[FRAMES];
// The full overlay's present time: a timestamp at the start and the end of each slot's command buffer, read once its
// fence has signalled (perf_present_gpu). g_ts_pool is made at the first timed present; 0 on a queue without timestamps.
static VkQueryPool g_ts_pool;
static int g_ts_tried, g_ts_written[FRAMES];
static VkSemaphore g_acquire[FRAMES];
static VkFence g_acquire_fence[FRAMES];   // signalled with g_acquire: the CPU waits for the image (present_image)
static unsigned g_frame;
static int g_capture;
static VkBuffer g_cap_buf;
static VmaAllocation g_cap_alloc;
static uint8_t *g_cap_ptr;
static VkDeviceSize g_cap_size;
static int g_cap_w, g_cap_h, g_cap_valid;
static int g_flip_on;            // vk_present_blit submitted the blit of swapchain image g_flip_idx; vk_present_flip presents it
static uint32_t g_flip_idx;

// ---- XCX_FLIGHT thumbnails (flight.c; g_pl): each present also blits the swapchain image down into slot frame % g_th_n
// of a host-visible ring. A slot's tag names the frame it holds complete; recording a new frame clears the tag first,
// and the tag is set once the fence of that present has signalled.
#define TH_BYTES ((VkDeviceSize)FLIGHT_THUMB_W * FLIGHT_THUMB_H * 4)
static int g_th_n, g_th_failed;
static uint64_t g_th_frame;                // frame of the next vk_present_image call (vk_thumbs_frame)
static uint64_t *g_th_tag;                 // per ring slot
static uint64_t g_th_pending[FRAMES];      // per fence slot: the frame whose thumbnail its submission writes
static VkImage g_th_img;
static VmaAllocation g_th_img_alloc;
static VkFormat g_th_fmt;
static VkBuffer g_th_buf;
static VmaAllocation g_th_alloc;
static uint8_t *g_th_ptr;

// ---- vsync
static PlatMutex g_vs_lock = PLAT_MUTEX_INIT;
static uint64_t g_vs_ev[16];
static int g_vs_nev;
static volatile int32_t *g_vs_ctr[4];
static int g_vs_nctr;
static volatile int64_t g_ticks;
static volatile int64_t g_vs_start_ns;
static int g_vs_started;

static void vsync_main(void *arg) {
    (void)arg;
    plat_thread_priority(PLAT_PRIO_HIGHEST);
    uint64_t n = 0;
    for (;;) {
        uint64_t start = (uint64_t)g_vs_start_ns;
        uint64_t due = start + (n + 1) * VSYNC_NS / VSYNC_HZ;
        uint64_t now = kern_now_ns();
        if (now > due + 100000000ull) {                  // the process stalled: restart the schedule, no catch-up burst
            g_vs_start_ns = (int64_t)(now - (n + 1) * VSYNC_NS / VSYNC_HZ);
        } else if (due > now) {
            plat_wait_ns(due - now);
        }
        n++;
        plat_xchg64(&g_ticks, (int64_t)n);
        uint64_t ev[16];
        volatile int32_t *ctr[4];
        int ne, nc;
        plat_mutex_lock_shared(&g_vs_lock);
        ne = g_vs_nev;
        nc = g_vs_nctr;
        memcpy(ev, g_vs_ev, sizeof ev);
        memcpy(ctr, g_vs_ctr, sizeof ctr);
        plat_mutex_unlock_shared(&g_vs_lock);
        for (int i = 0; i < nc; i++) plat_inc32(ctr[i]);
        for (int i = 0; i < ne; i++) kern_signal_system_event(ev[i]);
    }
    return;
}

static void vsync_ensure(void) {
    plat_rmutex_lock(&g_start_lock);
    if (!g_vs_started) {
        g_vs_started = 1;
        g_vs_start_ns = (int64_t)kern_now_ns();
        if (!plat_thread_spawn(vsync_main, NULL, "vsync", 0)) rt_fatal("gfx: cannot start the vsync thread");
    }
    plat_rmutex_unlock(&g_start_lock);
}

void gfx_vsync_bind(uint64_t system_event) {
    plat_mutex_lock(&g_vs_lock);
    int have = 0;
    for (int i = 0; i < g_vs_nev; i++) have |= g_vs_ev[i] == system_event;
    if (!have) {
        if (g_vs_nev == 16) rt_fatal("gfx: more than 16 vsync events");
        g_vs_ev[g_vs_nev++] = system_event;
    }
    plat_mutex_unlock(&g_vs_lock);
    vsync_ensure();
}

void gfx_vsync_bind_counter(volatile int32_t *counter) {
    plat_mutex_lock(&g_vs_lock);
    if (g_vs_nctr == 4) rt_fatal("gfx: more than 4 vsync counters");
    g_vs_ctr[g_vs_nctr++] = counter;
    plat_mutex_unlock(&g_vs_lock);
    vsync_ensure();
}

uint64_t gfx_vsync_ticks(void) { return (uint64_t)plat_cas64(&g_ticks, 0, 0); }
uint64_t gfx_vsync_time_ns(uint64_t tick) { return (uint64_t)g_vs_start_ns + tick * VSYNC_NS / VSYNC_HZ; }

// ---- focus
int gfx_window_focused(void) { return g_focused; }
unsigned gfx_window_focus_messages(void) { return (unsigned)g_focus_msgs; }

// Present path (g_pl held): a settings change (cfg_version) reaches the window thread, which applies a changed size or
// fullscreen; a changed XCX_VK_PRESENT rebuilds the swapchain at this present.
static void window_settings_live(void) {
    static unsigned seen;
    static int started;
    static char present[16];   // the XCX_VK_PRESENT the swapchain was made with
    unsigned v = cfg_version();
    if (started && v == seen) return;
    seen = v;
    const char *e = cfg_value("XCX_VK_PRESENT");
    if (!started || strncmp(e, present, sizeof present - 1)) {
        snprintf(present, sizeof present, "%s", e);
        if (started) plat_xchg32(&g_dirty, 1);
    }
    if (started) gfx_window_apply_settings();
    started = 1;
}

// ---- swapchain
static const char *g_present_got = "";   // the XCX_VK_PRESENT value of the mode the swapchain got; "" before one

static VkPresentModeKHR pick_present_mode(VkPhysicalDevice pd) {
    const char *e = cfg_value("XCX_VK_PRESENT");
    VkPresentModeKHR want = !strcmp(e, "mailbox") ? VK_PRESENT_MODE_MAILBOX_KHR
                          : !strcmp(e, "immediate") ? VK_PRESENT_MODE_IMMEDIATE_KHR : VK_PRESENT_MODE_FIFO_KHR;
    uint32_t n = 0;
    vkGetPhysicalDeviceSurfacePresentModesKHR(pd, g_surface, &n, NULL);
    VkPresentModeKHR m[16];
    if (n > 16) n = 16;
    vkGetPhysicalDeviceSurfacePresentModesKHR(pd, g_surface, &n, m);
    VkPresentModeKHR got = VK_PRESENT_MODE_FIFO_KHR;
    for (uint32_t i = 0; i < n; i++) if (m[i] == want) got = want;
    if (vk_sl_available()) {
        // DLSS-G on Vulkan requires vsync off. Preserve the configured
        // fallback mode if the surface does not support immediate presents.
        for (uint32_t i = 0; i < n; i++) if (m[i] == VK_PRESENT_MODE_IMMEDIATE_KHR) got = m[i];
        if (got != VK_PRESENT_MODE_IMMEDIATE_KHR) vk_sl_disable("surface lacks immediate presentation");
    }
    const char *name = got == VK_PRESENT_MODE_MAILBOX_KHR ? "mailbox" : got == VK_PRESENT_MODE_IMMEDIATE_KHR ? "immediate" : "fifo";
    __atomic_store_n(&g_present_got, name, __ATOMIC_RELEASE);
    static int logged = -1;   // the mode last logged: a change from the menu shows in the log
    if ((int)got != logged) {
        logged = (int)got;
        rt_log("gfx: present mode %s (XCX_VK_PRESENT=%s)", name, e);
    }
    return got;
}

const char *gfx_window_present_mode(void) { return __atomic_load_n(&g_present_got, __ATOMIC_ACQUIRE); }

// Queues the present of a blit vk_present_blit left waiting (g_pl held). A swapchain rebuild and the next blit flush it
// first; the device release drops it.
// Frame Generation (vk_dlss.c): g_fg_img[0] takes a copy of the finished window picture, g_fg_img[1] the generated
// picture, which goes into a second swapchain image that is presented before the real one.
static VkImage g_fg_img[2];
static VmaAllocation g_fg_mem[2];
static VkImageView g_fg_view[2];
static VkExtent2D g_fg_ext;
static VkFormat g_fg_fmt;
static int g_fg_fresh, g_fg_failed;
static VkSemaphore g_acquire2[FRAMES];
static int g_flip_gen;            // swapchain image g_flip_gen_idx holds a generated picture to present first
static uint32_t g_flip_gen_idx;

// Streamline Vulkan guide section 16. The acquire wait belongs before the
// next replay, not just before its final blit. Depth and motion vectors are
// reused by replay. Consume the binary semaphore on the same graphics queue
// while replay is still held, then pass only the image index to the blit.
// g_pl protects the index. The normal slot fence covers the wait and blit.
static int g_sl_acquired;
static uint32_t g_sl_index;

#ifdef XCX_STREAMLINE
static void acquire_before_replay(VkResult present) {
    VkCtx *c = vk_ctx();
    unsigned slot = g_frame % FRAMES;
    VkResult r = present;
    if (r == VK_SUCCESS && !wsys_minimized() && !plat_cas32(&g_dirty, 0, 0)) {
        r = vkWaitForFences(c->device, 1, &g_fence[slot], VK_TRUE, 5000000000ull);
        if (r == VK_SUCCESS)
            r = VK_SL_WSI(vkAcquireNextImageKHR)(c->device, g_sc, 1000000000ull, g_acquire[slot], VK_NULL_HANDLE, &g_sl_index);
        if (r == VK_SUCCESS || r == VK_SUBOPTIMAL_KHR) {
            VkSemaphoreSubmitInfo wait = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO,
                                          .semaphore = g_acquire[slot], .stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT};
            VkSubmitInfo2 si = {.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2, .waitSemaphoreInfoCount = 1,
                                .pWaitSemaphoreInfos = &wait};
            vk_queue_lock();
            VkResult submitted = vkQueueSubmit2(c->gfx_queue, 1, &si, VK_NULL_HANDLE);
            vk_queue_unlock();
            if (submitted != VK_SUCCESS) {
                vk_device_fault_report(submitted);
                rt_fatal("gfx: DLSS-G acquire wait failed (%d)", (int)submitted);
            }
            g_sl_acquired = 1;
            if (r == VK_SUBOPTIMAL_KHR) plat_xchg32(&g_dirty, 1);
            return;
        }
    }
    // No acquire to order the next replay against (resize, minimize, or
    // timeout). Drain the interposer before returning the inputs to replay.
    vk_device_fault_report(r);
    if (r != VK_ERROR_DEVICE_LOST) {
        vk_queue_lock();
        r = VK_SL_WSI(vkDeviceWaitIdle)(c->device);
        vk_queue_unlock();
        vk_device_fault_report(r);
    }
    plat_xchg32(&g_dirty, 1);
}
#endif

static void flip_one(uint32_t idx) {
    VkPresentInfoKHR pi = {.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR, .waitSemaphoreCount = 1,
                           .pWaitSemaphores = &g_render_done[idx], .swapchainCount = 1, .pSwapchains = &g_sc,
                           .pImageIndices = &idx};
    vk_queue_lock();
    if (vk_sl_enabled()) vk_sl_present_begin();
    uint64_t t0 = kern_now_ns();
    VkResult r = VK_SL_WSI(vkQueuePresentKHR)(vk_ctx()->gfx_queue, &pi);
    uint64_t dt = kern_now_ns() - t0;
    if (vk_sl_enabled()) vk_sl_present_end(r);
    vk_queue_unlock();
    g_t_qp += dt;
    if (dt > g_t_qp_max) g_t_qp_max = dt;
    vk_device_fault_report(r);
    if (r == VK_ERROR_OUT_OF_DATE_KHR || r == VK_SUBOPTIMAL_KHR) plat_xchg32(&g_dirty, 1);
#ifdef XCX_STREAMLINE
    if (vk_sl_available()) acquire_before_replay(r);
#endif
}

static int flip_generated_locked(void) {
    if (!g_flip_gen) return 0;
    g_flip_gen = 0;
    if (!g_sc) return 0;
    flip_one(g_flip_gen_idx);
    return 1;
}

static void flip_locked(void) {
    flip_generated_locked();
    if (!g_flip_on) return;
    g_flip_on = 0;
    if (!g_sc) return;
    flip_one(g_flip_idx);
}

void vk_present_target(uint32_t *w, uint32_t *h, VkFormat *fmt) {
    *w = g_sc && !g_sc_hdr ? g_sc_ext.width : 0, *h = g_sc_ext.height, *fmt = g_sc_fmt;
}

static void free_fg(void) {
    VkCtx *c = vk_ctx();
    for (int i = 0; i < 2; i++) {
        if (g_fg_view[i]) vkDestroyImageView(c->device, g_fg_view[i], NULL);
        if (g_fg_img[i]) vmaDestroyImage(c->vma, g_fg_img[i], g_fg_mem[i]);
        g_fg_view[i] = VK_NULL_HANDLE, g_fg_img[i] = VK_NULL_HANDLE;
    }
}

// The two pictures of the swapchain's size and format. Called with g_pl held.
static int ensure_fg(int count) {
    VkCtx *c = vk_ctx();
    if (g_fg_failed) return 0;
    if (g_fg_img[count-1] && g_fg_ext.width == g_sc_ext.width && g_fg_ext.height == g_sc_ext.height && g_fg_fmt == g_sc_fmt)
        return 1;
    vk_queue_lock();
    VK_SL_WSI(vkDeviceWaitIdle)(c->device);
    vk_queue_unlock();
    free_fg();
    VkSemaphoreCreateInfo semi = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
    for (int i = 0; count == 2 && i < FRAMES; i++)
        if (!g_acquire2[i] && vkCreateSemaphore(c->device, &semi, NULL, &g_acquire2[i]) != VK_SUCCESS) return g_fg_failed = 1, 0;
    VkFormatProperties fp;
    vkGetPhysicalDeviceFormatProperties(c->phys, g_sc_fmt, &fp);
    VkImageUsageFlags usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT |
                              VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    if (count == 2 && (fp.optimalTilingFeatures & VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT)) usage |= VK_IMAGE_USAGE_STORAGE_BIT;
    for (int i = 0; i < count; i++) {
        VkImageCreateInfo ii = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D,
                                .format = g_sc_fmt, .extent = {g_sc_ext.width, g_sc_ext.height, 1}, .mipLevels = 1,
                                .arrayLayers = 1, .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL,
                                .usage = usage, .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        VkImageViewCreateInfo vi = {.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, .viewType = VK_IMAGE_VIEW_TYPE_2D,
                                    .format = g_sc_fmt, .subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1}};
        if (vmaCreateImage(c->vma, &ii, &ai, &g_fg_img[i], &g_fg_mem[i], NULL) != VK_SUCCESS ||
            (vi.image = g_fg_img[i], vkCreateImageView(c->device, &vi, NULL, &g_fg_view[i])) != VK_SUCCESS) {
            rt_log("gfx: frame generation pictures of %ux%u could not be made: off", g_sc_ext.width, g_sc_ext.height);
            free_fg();
            return g_fg_failed = 1, 0;
        }
    }
    g_fg_ext = g_sc_ext, g_fg_fmt = g_sc_fmt, g_fg_fresh = 1;
    rt_log("gfx: frame generation pictures %ux%u format %d%s", g_sc_ext.width, g_sc_ext.height, (int)g_sc_fmt,
           usage & VK_IMAGE_USAGE_STORAGE_BIT ? "" : " (no storage use for this format)");
    return 1;
}

int vk_present_flip_generated(void) {
    plat_rmutex_lock(&g_pl);
    int r = flip_generated_locked();
    plat_rmutex_unlock(&g_pl);
    return r;
}

static void free_capture(void) {
    VkCtx *c = vk_ctx();
    if (g_cap_buf && c) vmaDestroyBuffer(c->vma, g_cap_buf, g_cap_alloc);
    g_cap_buf = VK_NULL_HANDLE;
    g_cap_ptr = NULL;
    g_cap_size = 0;
    g_cap_valid = 0;
}

// Returns 1 with a usable swapchain, 0 when the window has no area (minimised). Called with g_pl held.
// The dirty mark is taken before the window's size is read, not cleared at the end: the window thread may resize the
// window while the swapchain is made (the fullscreen switch at the first activation lands in the device wait and
// vkCreateSwapchainKHR), and clearing the mark afterwards lost that resize. NVIDIA's native Vulkan present on Windows
// does not report the old size as out of date, so the swapchain stayed at the windowed client size (2560x1421 on a
// 1440p monitor) in fullscreen (issue #148). A failed build puts the mark back.
static int create_swapchain_once(void);
static int create_swapchain(void) {
    plat_xchg32(&g_dirty, 0);
    int ok = create_swapchain_once();
    if (!ok) plat_xchg32(&g_dirty, 1);
    return ok;
}

static int create_swapchain_once(void) {
    flip_locked();   // the acquired image goes out before its swapchain is replaced
    if (g_sc && vk_sl_enabled()) vk_sl_pause();
    VkCtx *c = vk_ctx();
    VkSurfaceCapabilitiesKHR caps;
    if (vkGetPhysicalDeviceSurfaceCapabilitiesKHR(c->phys, g_surface, &caps) != VK_SUCCESS) return 0;
    int cw = 0, ch = 0;
    wsys_client_size(&cw, &ch);
    VkExtent2D ext = caps.currentExtent.width != UINT32_MAX ? caps.currentExtent
                                                            : (VkExtent2D){(uint32_t)cw, (uint32_t)ch};
    if (!ext.width || !ext.height) return 0;
    uint32_t nf = 0;
    vkGetPhysicalDeviceSurfaceFormatsKHR(c->phys, g_surface, &nf, NULL);
    VkSurfaceFormatKHR fmts[64];
    if (nf > 64) nf = 64;
    vkGetPhysicalDeviceSurfaceFormatsKHR(c->phys, g_surface, &nf, fmts);
    if (!nf) return 0;
    // UNORM: the blit writes the bytes the game wrote (no sRGB encode). XCX_HDR: HDR10 when the surface offers it.
    VkSurfaceFormatKHR sf = fmts[0];
    int hdr = vk_hdr_surface_format(fmts, nf, &sf), found = hdr;
    for (uint32_t i = 0; i < nf && !found; i++)
        if (fmts[i].format == VK_FORMAT_B8G8R8A8_UNORM && fmts[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) { sf = fmts[i]; found = 1; }
    for (uint32_t i = 0; i < nf && !found; i++)
        if (fmts[i].format == VK_FORMAT_R8G8B8A8_UNORM && fmts[i].colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR) { sf = fmts[i]; found = 1; }
    // Two more than the minimum, so the image an acquire returns is usually free already (present_image waits for it):
    // with one more, FIFO at the frame limit of the refresh rate gave 7.8 ms of present waits per frame and paired
    // frames (issue 106); with two, none. XCX_SWAPCHAIN_IMAGES sets the count.
    uint32_t count = caps.minImageCount + 2;
    int want_n = cfg_int("XCX_SWAPCHAIN_IMAGES");
    if (want_n > 0) count = (uint32_t)want_n < caps.minImageCount ? caps.minImageCount : (uint32_t)want_n;
    if (caps.maxImageCount && count > caps.maxImageCount) count = caps.maxImageCount;
    if (count > 8) count = 8;

    vk_queue_lock();
    VK_SL_WSI(vkDeviceWaitIdle)(c->device);
    g_sl_acquired = 0;   // the old swapchain and its reserved image retire together
    VkSwapchainKHR old = g_sc;
    VkSwapchainCreateInfoKHR ci = {
        .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR, .surface = g_surface, .minImageCount = count,
        .imageFormat = sf.format, .imageColorSpace = sf.colorSpace, .imageExtent = ext, .imageArrayLayers = 1,
        .imageUsage = VK_IMAGE_USAGE_TRANSFER_DST_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT |
                      VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT,   // every surface supports it (the menu overlay draws into it)
        .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE, .preTransform = caps.currentTransform,
        .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR, .presentMode = pick_present_mode(c->phys), .clipped = VK_TRUE,
        .oldSwapchain = old, .pNext = wsys_swapchain_next()};
    if (vk_sl_available()) {
        // Streamline clones swapchain images for compute interpolation.
        VkFormatProperties props;
        vkGetPhysicalDeviceFormatProperties(c->phys, sf.format, &props);
        if (props.optimalTilingFeatures & VK_FORMAT_FEATURE_STORAGE_IMAGE_BIT)
            ci.imageUsage |= caps.supportedUsageFlags & VK_IMAGE_USAGE_STORAGE_BIT;
        if (props.optimalTilingFeatures & VK_FORMAT_FEATURE_SAMPLED_IMAGE_BIT)
            ci.imageUsage |= caps.supportedUsageFlags & VK_IMAGE_USAGE_SAMPLED_BIT;
        rt_log("sl: swapchain image usage %#x", ci.imageUsage);
    }
    VkResult r = VK_SL_WSI(vkCreateSwapchainKHR)(c->device, &ci, NULL, &g_sc);
    // Passing oldSwapchain can retire it even if creation fails. Never
    // acquire from it again, including when the proxy reports an error.
    for (uint32_t i = 0; i < g_sc_n; i++) {
        vkDestroySemaphore(c->device, g_render_done[i], NULL);
        if (g_sc_view[i]) vkDestroyImageView(c->device, g_sc_view[i], NULL);
        g_sc_view[i] = VK_NULL_HANDLE;
    }
    if (old) VK_SL_WSI(vkDestroySwapchainKHR)(c->device, old, NULL);
    if (r != VK_SUCCESS) {
        rt_log("gfx: vkCreateSwapchainKHR failed (%d)", (int)r);
        g_sc = VK_NULL_HANDLE;
        g_sc_n = 0;
        vk_queue_unlock();
        return 0;
    }
    // Ask for the proxy's client image count before requesting the images.
    // The extra internal images used by DLSS-G are not client buffers.
    g_sc_n = 0;
    r = VK_SL_WSI(vkGetSwapchainImagesKHR)(c->device, g_sc, &g_sc_n, NULL);
    if (r == VK_SUCCESS && g_sc_n && g_sc_n <= MAX_IMAGES)
        r = VK_SL_WSI(vkGetSwapchainImagesKHR)(c->device, g_sc, &g_sc_n, g_sc_img);
    if (r != VK_SUCCESS || !g_sc_n || g_sc_n > MAX_IMAGES) {
        rt_log("gfx: vkGetSwapchainImagesKHR failed (%d, count %u)", (int)r, g_sc_n);
        VK_SL_WSI(vkDestroySwapchainKHR)(c->device, g_sc, NULL);
        g_sc = VK_NULL_HANDLE;
        g_sc_n = 0;
        vk_queue_unlock();
        return 0;
    }
    g_sc_fmt = sf.format;
    g_sc_hdr = hdr;
    vk_hdr_set_active(hdr);
    if (hdr) vk_hdr_metadata(g_sc, 1);
    if (g_sc_ext.width && (ext.width != g_sc_ext.width || ext.height != g_sc_ext.height))
        rt_log("gfx: swapchain %ux%u (window %dx%d)", ext.width, ext.height, cw, ch);   // the first one: gfx_window_start
    rt_log("gfx: swapchain of %u images (minimum %u)", count, caps.minImageCount);
    g_sc_ext = ext;
    VkSemaphoreCreateInfo semi = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
    for (uint32_t i = 0; i < g_sc_n; i++) {
        vkCreateSemaphore(c->device, &semi, NULL, &g_render_done[i]);
        VkImageViewCreateInfo vi = {.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO, .image = g_sc_img[i],
                                    .viewType = VK_IMAGE_VIEW_TYPE_2D, .format = sf.format,
                                    .subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1}};
        if (vkCreateImageView(c->device, &vi, NULL, &g_sc_view[i]) != VK_SUCCESS) g_sc_view[i] = VK_NULL_HANDLE;
    }
    free_capture();
    vk_queue_unlock();
    if (vk_sl_enabled()) vk_sl_swapchain(sf.format, ext.width, ext.height, hdr, ci.presentMode);
    g_sc_client[0] = cw, g_sc_client[1] = ch;
    return 1;
}

static void sync_barrier(VkCommandBuffer cb, VkImage img, VkImageLayout from, VkImageLayout to, VkPipelineStageFlags2 s0,
                         VkAccessFlags2 a0, VkPipelineStageFlags2 s1, VkAccessFlags2 a1) {
    VkImageMemoryBarrier2 b = {.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2, .srcStageMask = s0, .srcAccessMask = a0,
                               .dstStageMask = s1, .dstAccessMask = a1, .oldLayout = from, .newLayout = to,
                               .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED, .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
                               .image = img, .subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1}};
    VkDependencyInfo d = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .imageMemoryBarrierCount = 1, .pImageMemoryBarriers = &b};
    vkCmdPipelineBarrier2(cb, &d);
}

static int ensure_capture_buffer(void) {
    VkCtx *c = vk_ctx();
    VkDeviceSize need = (VkDeviceSize)g_sc_ext.width * g_sc_ext.height * 4;
    if (g_cap_buf && g_cap_size == need) return 1;
    free_capture();
    VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = need, .usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT};
    VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_HOST,
                                  .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT};
    VmaAllocationInfo info;
    if (vmaCreateBuffer(c->vma, &bi, &ai, &g_cap_buf, &g_cap_alloc, &info) != VK_SUCCESS) { g_cap_buf = VK_NULL_HANDLE; return 0; }
    g_cap_ptr = info.pMappedData;
    g_cap_size = need;
    return g_cap_ptr != NULL;
}

void vk_thumbs_enable(int n) {
    plat_rmutex_lock(&g_pl);
    if (!g_th_n && n > 0 && (g_th_tag = calloc((size_t)n, sizeof *g_th_tag))) g_th_n = n;
    plat_rmutex_unlock(&g_pl);
}

void vk_thumbs_frame(uint64_t frame) {
    plat_rmutex_lock(&g_pl);
    g_th_frame = frame;
    plat_rmutex_unlock(&g_pl);
}

static void free_thumbs(void) {
    VkCtx *c = vk_ctx();
    if (g_th_img && c) vmaDestroyImage(c->vma, g_th_img, g_th_img_alloc);
    if (g_th_buf && c) vmaDestroyBuffer(c->vma, g_th_buf, g_th_alloc);
    g_th_img = VK_NULL_HANDLE, g_th_buf = VK_NULL_HANDLE, g_th_ptr = NULL;
    if (g_th_tag) memset(g_th_tag, 0, sizeof *g_th_tag * (size_t)g_th_n);
    memset(g_th_pending, 0, sizeof g_th_pending);
}

// The ring and the blit target in the swapchain's format; allocated on the first present, the image again when the
// swapchain format changes. A failure turns the thumbnails off for the session.
static int ensure_thumbs(void) {
    if (!g_th_n || g_th_failed || !g_th_frame) return 0;
    VkCtx *c = vk_ctx();
    if (!g_th_buf) {
        VkBufferCreateInfo bi = {.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO, .size = TH_BYTES * (VkDeviceSize)g_th_n,
                                 .usage = VK_BUFFER_USAGE_TRANSFER_DST_BIT};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_HOST,
                                      .flags = VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT | VMA_ALLOCATION_CREATE_MAPPED_BIT};
        VmaAllocationInfo info;
        if (vmaCreateBuffer(c->vma, &bi, &ai, &g_th_buf, &g_th_alloc, &info) != VK_SUCCESS || !info.pMappedData) {
            if (g_th_buf) vmaDestroyBuffer(c->vma, g_th_buf, g_th_alloc);
            g_th_buf = VK_NULL_HANDLE;
            g_th_failed = 1;
            rt_log("gfx: flight thumbnails off: no host-visible ring of %llu MB", (unsigned long long)(bi.size >> 20));
            return 0;
        }
        g_th_ptr = info.pMappedData;
    }
    // an HDR10 swapchain blits into RGBA8: its PQ codes, flat-looking but readable as bytes
    VkFormat tf = g_sc_hdr ? VK_FORMAT_R8G8B8A8_UNORM : g_sc_fmt;
    if (g_th_img && g_th_fmt != tf) {
        vmaDestroyImage(c->vma, g_th_img, g_th_img_alloc);   // the previous present's fence was waited for: idle
        g_th_img = VK_NULL_HANDLE;
    }
    if (!g_th_img) {
        VkImageCreateInfo ci = {.sType = VK_STRUCTURE_TYPE_IMAGE_CREATE_INFO, .imageType = VK_IMAGE_TYPE_2D, .format = tf,
                                .extent = {FLIGHT_THUMB_W, FLIGHT_THUMB_H, 1}, .mipLevels = 1, .arrayLayers = 1,
                                .samples = VK_SAMPLE_COUNT_1_BIT, .tiling = VK_IMAGE_TILING_OPTIMAL,
                                .usage = VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT,
                                .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED};
        VmaAllocationCreateInfo ai = {.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE};
        if (vmaCreateImage(c->vma, &ci, &ai, &g_th_img, &g_th_img_alloc, NULL) != VK_SUCCESS) {
            g_th_img = VK_NULL_HANDLE;
            g_th_failed = 1;
            rt_log("gfx: flight thumbnails off: no %ux%u image", FLIGHT_THUMB_W, FLIGHT_THUMB_H);
            return 0;
        }
        g_th_fmt = tf;
    }
    return 1;
}

// dst (TRANSFER_SRC, the swapchain image just written) -> thumbnail image -> ring slot of g_th_frame.
static void record_thumb(VkCommandBuffer cb, VkImage dst, unsigned fence_slot) {
    uint64_t f = g_th_frame;
    unsigned ring = (unsigned)(f % (uint64_t)g_th_n);
    g_th_tag[ring] = 0;   // under g_pl: vk_thumbs_read no longer hands this slot out
    sync_barrier(cb, g_th_img, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                 0, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
    VkImageBlit region = {
        .srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .srcOffsets = {{0, 0, 0}, {(int)g_sc_ext.width, (int)g_sc_ext.height, 1}},
        .dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .dstOffsets = {{0, 0, 0}, {FLIGHT_THUMB_W, FLIGHT_THUMB_H, 1}}};
    vkCmdBlitImage(cb, dst, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, g_th_img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region,
                   VK_FILTER_LINEAR);
    sync_barrier(cb, g_th_img, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL,
                 VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                 VK_ACCESS_2_TRANSFER_READ_BIT);
    VkBufferImageCopy bc = {.bufferOffset = TH_BYTES * ring, .imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                            .imageExtent = {FLIGHT_THUMB_W, FLIGHT_THUMB_H, 1}};
    vkCmdCopyImageToBuffer(cb, g_th_img, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, g_th_buf, 1, &bc);
    VkMemoryBarrier2 mb = {.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2, .srcStageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                           .srcAccessMask = VK_ACCESS_2_TRANSFER_WRITE_BIT, .dstStageMask = VK_PIPELINE_STAGE_2_HOST_BIT,
                           .dstAccessMask = VK_ACCESS_2_HOST_READ_BIT};
    VkDependencyInfo d = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .memoryBarrierCount = 1, .pMemoryBarriers = &mb};
    vkCmdPipelineBarrier2(cb, &d);
    g_th_pending[fence_slot] = f;
    g_th_frame = 0;
}

int vk_thumbs_read(uint64_t frame, uint8_t *rgba) {
    int ok = 0;
    plat_rmutex_lock(&g_pl);
    if (g_th_n && g_th_ptr && frame) {
        unsigned ring = (unsigned)(frame % (uint64_t)g_th_n);
        if (g_th_tag[ring] == frame) {
            VkCtx *c = vk_ctx();
            vmaInvalidateAllocation(c->vma, g_th_alloc, TH_BYTES * ring, TH_BYTES);
            memcpy(rgba, g_th_ptr + TH_BYTES * ring, TH_BYTES);
            ok = g_th_fmt == VK_FORMAT_B8G8R8A8_UNORM || g_th_fmt == VK_FORMAT_B8G8R8A8_SRGB ? 2 : 1;
        }
    }
    plat_rmutex_unlock(&g_pl);
    if (ok == 2)
        for (size_t i = 0; i < TH_BYTES; i += 4) {
            uint8_t t = rgba[i];
            rgba[i] = rgba[i + 2], rgba[i + 2] = t;
        }
    return ok != 0;
}

void vk_present_capture(int on) {
    plat_rmutex_lock(&g_pl);
    g_capture = on;
    if (!on) g_cap_valid = 0;
    plat_rmutex_unlock(&g_pl);
}

int vk_present_captured(const uint8_t **px, int *w, int *h, VkFormat *fmt) {
    plat_rmutex_lock(&g_pl);
    int ok = g_cap_valid;
    if (ok) { *px = g_cap_ptr; *w = g_cap_w; *h = g_cap_h; *fmt = g_sc_fmt; }
    plat_rmutex_unlock(&g_pl);
    return ok;
}

// The captured swapchain image as a PNG (the menu's test hook), RGBA with opaque alpha.
static void save_capture(const char *path) {
    size_t n = (size_t)g_cap_w * (size_t)g_cap_h * 4;
    uint8_t *px = malloc(n);
    if (!px) return;
    int bgra = g_sc_fmt == VK_FORMAT_B8G8R8A8_UNORM || g_sc_fmt == VK_FORMAT_B8G8R8A8_SRGB;
    if (g_sc_hdr) vk_hdr_to_srgb8(g_cap_ptr, px, n / 4, g_sc_fmt == VK_FORMAT_A2R10G10B10_UNORM_PACK32);
    else for (size_t i = 0; i < n; i += 4) {
        px[i] = g_cap_ptr[i + (bgra ? 2 : 0)];
        px[i + 1] = g_cap_ptr[i + 1];
        px[i + 2] = g_cap_ptr[i + (bgra ? 0 : 2)];
        px[i + 3] = 255;
    }
    rt_write_png(path, px, (uint32_t)g_cap_w, (uint32_t)g_cap_h);
    free(px);
    rt_log("gfx: menu test shot %s (%dx%d)", path, g_cap_w, g_cap_h);
}

// The rectangle {x, y, w, h} of a dw x dh swapchain image the cw x ch picture goes into: the whole image with
// XCX_PICTURE_FIT=stretch, else the largest one of the picture's own aspect ratio, centred (a 16:9 picture on the Steam
// Deck's 1280x800 screen gets bars of 40 rows above and below; a wider window, bars at the sides).
void gfx_fit_rect(int cw, int ch, int dw, int dh, int out[4]) {
    out[0] = out[1] = 0, out[2] = dw, out[3] = dh;
    if (cw <= 0 || ch <= 0 || !strcmp(cfg_value("XCX_PICTURE_FIT"), "stretch")) return;
    if ((int64_t)dw * ch > (int64_t)dh * cw) out[2] = (int)(((int64_t)dh * cw + ch / 2) / ch);   // window wider: pillarbox
    else out[3] = (int)(((int64_t)dw * ch + cw / 2) / cw);                                        // taller: letterbox
    out[2] += out[2] & 1, out[3] += out[3] & 1;   // even sizes keep the bars equal
    if (out[2] > dw) out[2] = dw;
    if (out[3] > dh) out[3] = dh;
    out[0] = (dw - out[2]) / 2, out[1] = (dh - out[3]) / 2;
}

uint64_t gfx_present_fence_ns;   // XCX_RT_CPU_TIMINGS=1: all the time presents waited for their frame fence
// XCX_PRESENT_WAIT: cpu (default) the CPU waits for the acquired swapchain image, then the submission waits for it
// before its first command; gpu the submission alone waits; copy the submission waits at the copy (before issue 148).
enum { PW_CPU, PW_GPU, PW_COPY };
static int present_wait_mode(void) {
    static int mode = -1;
    if (mode < 0) {
        const char *e = cfg_get("XCX_PRESENT_WAIT");
        mode = e && !strcmp(e, "copy") ? PW_COPY : e && !strcmp(e, "gpu") ? PW_GPU : PW_CPU;
        rt_log("gfx: the present waits for the swapchain image %s (XCX_PRESENT_WAIT)",
               mode == PW_COPY ? "at the copy" : mode == PW_GPU ? "on the GPU before its first command"
                                                                : "on the CPU, then before its first command");
    }
    return mode;
}

static void present_image(VkImage src, VkImageLayout layout, VkFormat fmt, int w, int h, const int crop[4], int defer) {
    int general = layout == VK_IMAGE_LAYOUT_GENERAL;
    gfx_window_start();
    VkCtx *c = vk_ctx();
    plat_rmutex_lock(&g_pl);
    flip_locked();
    // A client size other than the one the swapchain was made for rebuilds it too, should a resize ever reach the
    // window without its WM_SIZE mark (GetClientRect reads the window's own record, no message to the window thread).
    if (g_sc && !plat_cas32(&g_dirty, 0, 0) && !wsys_minimized()) {
        int cw = 0, ch = 0;
        wsys_client_size(&cw, &ch);
        if (cw > 0 && ch > 0 && (cw != g_sc_client[0] || ch != g_sc_client[1])) plat_xchg32(&g_dirty, 1);
    }
    if (!g_sc || plat_cas32(&g_dirty, 0, 0)) {
        if (!wsys_minimized() && !create_swapchain() && !g_sc) goto out;
    }
    if (wsys_minimized() || !g_sc) goto out;

    unsigned slot = g_frame % FRAMES;
    uint64_t tf = kern_now_ns();
    VkResult fr = vkWaitForFences(c->device, 1, &g_fence[slot], VK_TRUE, 5000000000ull);
    uint64_t ta = kern_now_ns();
    g_t_fence += ta - tf;
    gfx_present_fence_ns += ta - tf;
    // XCX_RT_CPU_TIMINGS=1: how long a frame waits here for the GPU to finish the frame before the last one.
    static int fence_timed = -1;
    if (fence_timed < 0) { const char *v = getenv("XCX_RT_CPU_TIMINGS"); fence_timed = v && !strcmp(v, "1"); }
    if (fence_timed) {
        static uint64_t waited, frames;
        waited += ta - tf;
        if (++frames == 120) { rt_log("present: waited %.2f ms a frame for the GPU (frame fence)", waited / 120e6); waited = frames = 0; }
    }
    if (fr != VK_SUCCESS) {
        rt_log("gfx: present fence wait timed out");
        goto out;
    }
    int acquired = g_sl_acquired;
    g_sl_acquired = 0;
    uint32_t idx = acquired ? g_sl_index : 0;
    // With Streamline the acquire already happened before the replay (acquire_before_replay), or goes through its
    // proxy as before: the CPU wait is for the plain swapchain.
    VkFence af = !vk_sl_available() && present_wait_mode() == PW_CPU ? g_acquire_fence[slot] : VK_NULL_HANDLE;
    VkResult r = acquired ? VK_SUCCESS :
        VK_SL_WSI(vkAcquireNextImageKHR)(c->device, g_sc, 1000000000ull, g_acquire[slot], af, &idx);
    if (r == VK_ERROR_OUT_OF_DATE_KHR) {
        plat_xchg32(&g_dirty, 1);
        if (!create_swapchain()) goto out;
        r = VK_SL_WSI(vkAcquireNextImageKHR)(c->device, g_sc, 1000000000ull, g_acquire[slot], af, &idx);
    }
    // The CPU waits until the display gave the image back before anything is submitted. A FIFO or mailbox swapchain
    // may hand out an image the presentation engine still holds; a submission that waits for it on the GPU holds up the
    // one graphics queue, and with it the next frame's rendering and its copies of guest memory (vk_sync.c). With the
    // frame limit at the refresh rate and the replay on the game's thread, FIFO showed frames in pairs (2.6 ms, then
    // 25-40 ms) at about half the frame rate of an immediate swapchain (issue 106). Waiting here holds the present
    // thread instead, and through vk_present_drain the game's next submission: the back-pressure lands between frames,
    // as with a blocking vsync present.
    if (af && (r == VK_SUCCESS || r == VK_SUBOPTIMAL_KHR)) {
        if (vkWaitForFences(c->device, 1, &af, VK_TRUE, 5000000000ull) != VK_SUCCESS) {
            rt_log("gfx: swapchain image wait timed out");   // the fence is still pending: the device is gone
            goto out;
        }
        vkResetFences(c->device, 1, &af);
    }
    g_t_acq += kern_now_ns() - ta;
    vk_device_fault_report(r);
    if (r != VK_SUCCESS && r != VK_SUBOPTIMAL_KHR) goto out;     // lost, not ready: skip the frame
    if (r == VK_SUBOPTIMAL_KHR) plat_xchg32(&g_dirty, 1);
    vkResetFences(c->device, 1, &g_fence[slot]);
    if (g_ts_written[slot]) {   // the fence has signalled: that submission's timestamps are there
        uint64_t ts[2];
        if (vkGetQueryPoolResults(c->device, g_ts_pool, 2 * slot, 2, sizeof ts, ts, sizeof *ts, VK_QUERY_RESULT_64_BIT) ==
                VK_SUCCESS && ts[1] > ts[0])
            perf_present_gpu((uint64_t)((double)(ts[1] - ts[0]) * c->props.limits.timestampPeriod));
        g_ts_written[slot] = 0;
    }
    if (!g_ts_tried && perf_gpu_timing()) {
        g_ts_tried = 1;
        uint32_t nq = 0;
        vkGetPhysicalDeviceQueueFamilyProperties(c->phys, &nq, NULL);
        VkQueueFamilyProperties qp[16];
        if (nq > 16) nq = 16;
        vkGetPhysicalDeviceQueueFamilyProperties(c->phys, &nq, qp);
        VkQueryPoolCreateInfo qi = {.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO, .queryType = VK_QUERY_TYPE_TIMESTAMP,
                                    .queryCount = 2 * FRAMES};
        if (c->gfx_family >= nq || !qp[c->gfx_family].timestampValidBits || c->props.limits.timestampPeriod <= 0 ||
            vkCreateQueryPool(c->device, &qi, NULL, &g_ts_pool) != VK_SUCCESS)
            g_ts_pool = VK_NULL_HANDLE;
    }
    int timed = g_ts_pool && perf_gpu_timing();
    if (g_sc_hdr) vk_hdr_metadata(g_sc, 0);   // a changed peak or white goes to the display
    if (g_th_pending[slot]) {   // that fence has signalled: the thumbnail its submission wrote is complete
        g_th_tag[g_th_pending[slot] % (uint64_t)g_th_n] = g_th_pending[slot];
        g_th_pending[slot] = 0;
    }

    int cx = 0, cy = 0, cw = w, ch = h;
    if (crop && crop[2] > 0 && crop[3] > 0) { cx = crop[0]; cy = crop[1]; cw = crop[2]; ch = crop[3]; }
    if (cx < 0) cx = 0;
    if (cy < 0) cy = 0;
    if (cx + cw > w) cw = w - cx;
    if (cy + ch > h) ch = h - cy;
    window_settings_live();
    // The menu overlay: laid out before recording (its first frame starts the ImGui back end and uploads the font)
    const char *menu_shot = NULL;
    MenuTarget mt = {c->instance, c->phys, c->device, c->gfx_family, c->gfx_queue,
                     g_sc_hdr ? VK_FORMAT_R8G8B8A8_UNORM : g_sc_fmt, g_sc_ext.width, g_sc_ext.height, cw, ch, g_scaler};
    int overlay = g_sc_view[idx] &&
                  menu_overlay_frame(__atomic_load_n(&gfx_counters.frames, __ATOMIC_RELAXED), &mt, &menu_shot);
    int cap = (g_capture || menu_shot) && ensure_capture_buffer();
    int thumb = g_th_n && ensure_thumbs();

    VkCommandBuffer cb = g_cb[slot];
    vkResetCommandBuffer(cb, 0);
    VkCommandBufferBeginInfo bi = {.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
                                   .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT};
    vkBeginCommandBuffer(cb, &bi);
    uint64_t crumb = __atomic_load_n(&gfx_counters.frames, __ATOMIC_RELAXED);
    vk_crumb(cb, VK_CRUMB_PRESENT, crumb);
    if (timed) {
        vkCmdResetQueryPool(cb, g_ts_pool, 2 * slot, 2);
        vkCmdWriteTimestamp2(cb, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, g_ts_pool, 2 * slot);
    }
    VkImage dst = g_sc_img[idx];
    sync_barrier(cb, dst, VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_PIPELINE_STAGE_2_TRANSFER_BIT, 0,
                 VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
    const int rect[4] = {cx, cy, cw, ch};
    int to[4];   // where the picture goes in the swapchain image: {x, y, w, h}
    gfx_fit_rect(cw, ch, (int)g_sc_ext.width, (int)g_sc_ext.height, to);
    if (to[2] != (int)g_sc_ext.width || to[3] != (int)g_sc_ext.height) {   // black bars beside or above and below it
        VkClearColorValue black = {.float32 = {0, 0, 0, 1}};
        VkImageSubresourceRange all = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};
        vkCmdClearColorImage(cb, dst, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, &black, 1, &all);
        sync_barrier(cb, dst, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                     VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT,
                     VK_ACCESS_2_TRANSFER_WRITE_BIT);
    }
    // On an HDR10 swapchain the PQ encode (vk_hdr.c), which puts the game's highlights back: a copy of the crop takes the
    // game image's place below
    VkImage encoded = general && g_sc_hdr ? vk_hdr_encode(cb, slot, src, fmt, rect) : VK_NULL_HANDLE;
    const int erect[4] = {0, 0, cw, ch};
    VkImage psrc = encoded ? encoded : src;
    VkFormat pfmt = encoded ? VK_FORMAT_R16G16B16A16_SFLOAT : fmt;
    const int *prect = encoded ? erect : rect;
    // FSR (XCX_UPSCALER) when the picture's rectangle is larger than the crop; else the bilinear blit
    int fsr = general && vk_fsr_record(cb, slot, psrc, pfmt, encoded ? cw : w, encoded ? ch : h, prect, dst, to[0], to[1],
                                       (uint32_t)to[2], (uint32_t)to[3]);
    g_scaler = fsr ? 2 : cw != to[2] || ch != to[3];
    if (!fsr) {
        if (general)   // a GENERAL source (vk_texture.c images): earlier submissions' writes become visible to the blit here
            sync_barrier(cb, psrc, VK_IMAGE_LAYOUT_GENERAL, VK_IMAGE_LAYOUT_GENERAL, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                         VK_ACCESS_2_MEMORY_WRITE_BIT, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_READ_BIT);
        VkImageBlit region = {
            .srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
            .srcOffsets = {{prect[0], prect[1], 0}, {prect[0] + cw, prect[1] + ch, 1}},
            .dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .dstOffsets = {{to[0], to[1], 0}, {to[0] + to[2], to[1] + to[3], 1}}};
        vkCmdBlitImage(cb, psrc, general ? VK_IMAGE_LAYOUT_GENERAL : VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, dst,
                       VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &region, VK_FILTER_LINEAR);
        if (general)   // later submissions that write the source wait for the blit's read
            sync_barrier(cb, psrc, VK_IMAGE_LAYOUT_GENERAL, VK_IMAGE_LAYOUT_GENERAL, VK_PIPELINE_STAGE_2_TRANSFER_BIT, 0,
                         VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, 0);
    }
    // last: the image's layout, and the stage and access of its last write, as each step leaves it
    VkImageLayout last = VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL;
    VkPipelineStageFlags2 last_stage = VK_PIPELINE_STAGE_2_TRANSFER_BIT;
    VkAccessFlags2 last_write = VK_ACCESS_2_TRANSFER_WRITE_BIT;
    // HDR10: the menu goes into vk_hdr.c's RGBA8 image, which is then blended onto the swapchain image at the HUD's white
    VkImageView menu_view = overlay && g_sc_hdr ? vk_hdr_ui_target(cb, g_sc_ext.width, g_sc_ext.height) : VK_NULL_HANDLE;
    if (overlay && g_sc_hdr && !menu_view) overlay = 0;
    if (overlay) {
        sync_barrier(cb, dst, last, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, last_stage, last_write,
                     VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,
                     VK_ACCESS_2_COLOR_ATTACHMENT_READ_BIT | VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT);
        VkRenderingAttachmentInfo ca = {.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO,
                                        .imageView = menu_view ? menu_view : g_sc_view[idx],
                                        .imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
                                        .loadOp = menu_view ? VK_ATTACHMENT_LOAD_OP_CLEAR : VK_ATTACHMENT_LOAD_OP_LOAD,
                                        .storeOp = VK_ATTACHMENT_STORE_OP_STORE};
        VkRenderingInfo ri = {.sType = VK_STRUCTURE_TYPE_RENDERING_INFO, .renderArea = {{0, 0}, g_sc_ext}, .layerCount = 1,
                              .colorAttachmentCount = 1, .pColorAttachments = &ca};
        vkCmdBeginRendering(cb, &ri);
        menu_overlay_draw(cb);
        vkCmdEndRendering(cb);
        if (menu_view) vk_hdr_ui_compose(cb, g_sc_view[idx], g_sc_fmt, g_sc_ext.width, g_sc_ext.height);
        last = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        last_stage = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        last_write = VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT;
    }
    // Frame Generation: the finished picture is copied out, the generated one goes into a second swapchain image
    int gen = 0;
    uint32_t idx2 = 0;
    if (!vk_sl_enabled() && !g_sc_hdr && vk_dlss_fg_ready() && ensure_fg(2)) {
        VkMemoryBarrier2 mb = {.sType = VK_STRUCTURE_TYPE_MEMORY_BARRIER_2, .srcStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                               .srcAccessMask = VK_ACCESS_2_MEMORY_WRITE_BIT, .dstStageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,
                               .dstAccessMask = VK_ACCESS_2_MEMORY_READ_BIT | VK_ACCESS_2_MEMORY_WRITE_BIT};
        VkDependencyInfo all = {.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO, .memoryBarrierCount = 1, .pMemoryBarriers = &mb};
        sync_barrier(cb, dst, last, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, last_stage, last_write,
                     VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_READ_BIT);
        last = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, last_stage = VK_PIPELINE_STAGE_2_TRANSFER_BIT, last_write = 0;
        for (int i = 0; i < 2; i++) {   // the generated picture starts as the real one: outside the scene's rectangle it stays
            sync_barrier(cb, g_fg_img[i], g_fg_fresh ? VK_IMAGE_LAYOUT_UNDEFINED : VK_IMAGE_LAYOUT_GENERAL, VK_IMAGE_LAYOUT_GENERAL,
                         VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_ACCESS_2_MEMORY_WRITE_BIT | VK_ACCESS_2_MEMORY_READ_BIT,
                         VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
            VkImageCopy cp = {.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                              .extent = {g_sc_ext.width, g_sc_ext.height, 1}};
            vkCmdCopyImage(cb, dst, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, g_fg_img[i], VK_IMAGE_LAYOUT_GENERAL, 1, &cp);
        }
        g_fg_fresh = 0;
        vkCmdPipelineBarrier2(cb, &all);
        gen = vk_dlss_fg_record(cb, g_fg_img[0], g_fg_view[0], g_fg_img[1], g_fg_view[1], g_sc_fmt, g_sc_ext.width,
                                g_sc_ext.height, to);
        if (gen) {
            VkResult r2 = VK_SL_WSI(vkAcquireNextImageKHR)(c->device, g_sc, 4000000ull, g_acquire2[slot], VK_NULL_HANDLE, &idx2);
            if (r2 != VK_SUCCESS && r2 != VK_SUBOPTIMAL_KHR) {
                static int told;
                if (!told++) rt_log("gfx: no second swapchain image for the generated frame (%d)", (int)r2);
                gen = 0;
            }
        }
        if (gen) {
            vkCmdPipelineBarrier2(cb, &all);
            sync_barrier(cb, g_sc_img[idx2], VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                         VK_PIPELINE_STAGE_2_TRANSFER_BIT, 0, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
            VkImageCopy cp = {.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}, .dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                              .extent = {g_sc_ext.width, g_sc_ext.height, 1}};
            vkCmdCopyImage(cb, g_fg_img[1], VK_IMAGE_LAYOUT_GENERAL, g_sc_img[idx2], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, 1, &cp);
            sync_barrier(cb, g_sc_img[idx2], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
                         VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT, VK_PIPELINE_STAGE_2_NONE, 0);
        }
    }
    static int fg_show = -1;   // XCX_RT_FG_SHOW=1 (test): screenshots take the generated picture
    if (fg_show < 0) fg_show = rt_knob_n("RT_FG_SHOW", 0);
    if (cap && gen && fg_show) {
        VkBufferImageCopy bc = {.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                                .imageExtent = {g_sc_ext.width, g_sc_ext.height, 1}};
        vkCmdCopyImageToBuffer(cb, g_fg_img[1], VK_IMAGE_LAYOUT_GENERAL, g_cap_buf, 1, &bc);
    } else if (cap) {
        sync_barrier(cb, dst, last, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, last_stage, last_write,
                     VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_READ_BIT);
        VkBufferImageCopy bc = {.imageSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                                .imageExtent = {g_sc_ext.width, g_sc_ext.height, 1}};
        vkCmdCopyImageToBuffer(cb, dst, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, g_cap_buf, 1, &bc);
        last = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        last_stage = VK_PIPELINE_STAGE_2_TRANSFER_BIT;
        last_write = 0;
    }
    if (thumb) {
        if (last != VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL)
            sync_barrier(cb, dst, last, VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL, last_stage, last_write,
                         VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_READ_BIT);
        last = VK_IMAGE_LAYOUT_TRANSFER_SRC_OPTIMAL;
        last_stage = VK_PIPELINE_STAGE_2_TRANSFER_BIT;
        last_write = 0;
        record_thumb(cb, dst, slot);
    }
    sync_barrier(cb, dst, last, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, last_stage, last_write, VK_PIPELINE_STAGE_2_NONE, 0);
#ifdef XCX_STREAMLINE
    if (vk_sl_enabled()) {
        VkFgInputs in;
        int fresh = vk_dlss_take_fg_inputs(&in);
        // Consume this frame even when disabled. A null input turns generation
        // off on the presenter and resets history before the next tagged frame.
        int requested = cfg_bool("XCX_SL_FRAME_GENERATION");
        static int previous = -1;
        if (previous != requested) {
            rt_log("sl: Graphics Frame Generation %s", requested ? "2x" : "off");
            previous = requested;
        }
        int active = requested && fresh && vk_sl_window_active();
        // The pre-UI DLSS resolve is FP16. Convert it to the same UNORM
        // encoding as the SDR window before Streamline compares the two.
        if (active && !g_sc_hdr && !fsr && in.hudless && in.hudless_fmt == VK_FORMAT_R16G16B16A16_SFLOAT &&
            (g_sc_fmt == VK_FORMAT_B8G8R8A8_UNORM || g_sc_fmt == VK_FORMAT_R8G8B8A8_UNORM) &&
            in.ow == g_sc_ext.width && in.oh == g_sc_ext.height && !to[0] && !to[1] &&
            to[2] == (int)in.ow && to[3] == (int)in.oh && ensure_fg(1)) {
            sync_barrier(cb, in.hudless, VK_IMAGE_LAYOUT_GENERAL, VK_IMAGE_LAYOUT_GENERAL,
                         VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_ACCESS_2_MEMORY_WRITE_BIT,
                         VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_READ_BIT);
            sync_barrier(cb, g_fg_img[0], VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                         VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, 0, VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT);
            VkImageBlit b = {.srcSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1},
                             .dstSubresource = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 0, 1}};
            b.srcOffsets[1] = b.dstOffsets[1] = (VkOffset3D){to[2], to[3], 1};
            vkCmdBlitImage(cb, in.hudless, VK_IMAGE_LAYOUT_GENERAL, g_fg_img[0], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL,
                           1, &b, VK_FILTER_NEAREST);
            sync_barrier(cb, g_fg_img[0], VK_IMAGE_LAYOUT_TRANSFER_DST_OPTIMAL, VK_IMAGE_LAYOUT_GENERAL,
                         VK_PIPELINE_STAGE_2_TRANSFER_BIT, VK_ACCESS_2_TRANSFER_WRITE_BIT,
                         VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, VK_ACCESS_2_MEMORY_READ_BIT);
            in.hudless = g_fg_img[0], in.hudless_view = g_fg_view[0], in.hudless_fmt = g_sc_fmt;
        }
        vk_sl_tag(cb, active ? &in : NULL, to);
    }
#endif
    if (timed) vkCmdWriteTimestamp2(cb, VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT, g_ts_pool, 2 * slot + 1);
    vk_crumb(cb, VK_CRUMB_PRESENT_END, crumb);
    vkEndCommandBuffer(cb);

    // Nothing in the command buffer starts before the swapchain image is free. With the wait at the copy only, the HDR
    // encode (a compute pass, the first command) could start and the GPU then sit inside this submission until the image
    // came back, which Windows counts as the game's GPU use (issue 148: 34 % to 81 % at the same work and power).
    // XCX_PRESENT_WAIT=copy keeps the old wait at the copy, =gpu the wait on the GPU alone, for comparison.
    int wait_at_copy = present_wait_mode() == PW_COPY;
    VkSemaphoreSubmitInfo wait[2] = {{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, .semaphore = g_acquire[slot],
                                      .stageMask = vk_sl_enabled() || !wait_at_copy ? VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT : VK_PIPELINE_STAGE_2_TRANSFER_BIT},
                                     {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, .semaphore = g_acquire2[slot],
                                      .stageMask = VK_PIPELINE_STAGE_2_TRANSFER_BIT}};
    VkSemaphoreSubmitInfo sig[2] = {{.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, .semaphore = g_render_done[idx],
                                     .stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT},
                                    {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO, .semaphore = g_render_done[gen ? idx2 : idx],
                                     .stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT}};
    VkCommandBufferSubmitInfo cbi = {.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO, .commandBuffer = cb};
    VkSubmitInfo2 si = {.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2, .waitSemaphoreInfoCount = acquired ? 0 : (gen ? 2 : 1), .pWaitSemaphoreInfos = wait,
                        .commandBufferInfoCount = 1, .pCommandBufferInfos = &cbi, .signalSemaphoreInfoCount = gen ? 2 : 1,
                        .pSignalSemaphoreInfos = sig};
    vk_queue_lock();
    r = vkQueueSubmit2(c->gfx_queue, 1, &si, g_fence[slot]);
    vk_queue_unlock();
    g_frame++;   // even an immediate flip must acquire into the next slot
    if (r == VK_SUCCESS) {
        g_ts_written[slot] = timed;
        g_flip_on = 1;
        g_flip_idx = idx;
        g_flip_gen = gen, g_flip_gen_idx = idx2;
        if (!defer) flip_locked();
    } else {
        vk_device_fault_report(r);
        rt_log("gfx: present submit failed (%d)", (int)r);
    }
    g_last.src = src, g_last.layout = layout, g_last.fmt = fmt, g_last.w = w, g_last.h = h;
    g_last.has_crop = crop != NULL;
    if (crop) memcpy(g_last.crop, crop, sizeof g_last.crop);
    if (cap) {
        vkWaitForFences(c->device, 1, &g_fence[slot], VK_TRUE, 5000000000ull);
        vmaInvalidateAllocation(c->vma, g_cap_alloc, 0, VK_WHOLE_SIZE);
        g_cap_w = (int)g_sc_ext.width;
        g_cap_h = (int)g_sc_ext.height;
        g_cap_valid = 1;
        if (menu_shot) save_capture(menu_shot);
    }
out:
    plat_rmutex_unlock(&g_pl);
}

void vk_present_image(VkImage src, VkImageLayout layout, VkFormat fmt, int w, int h, const int crop[4]) {
    present_image(src, layout, fmt, w, h, crop, 0);
}

void vk_present_blit(VkImage src, VkImageLayout layout, VkFormat fmt, int w, int h, const int crop[4]) {
    present_image(src, layout, fmt, w, h, crop, 1);
}

int vk_present_repeat(void) {
    plat_rmutex_lock(&g_pl);
    int have = g_last.src != VK_NULL_HANDLE;
    if (have) {
        int crop[4];
        memcpy(crop, g_last.crop, sizeof crop);
        present_image(g_last.src, g_last.layout, g_last.fmt, g_last.w, g_last.h, g_last.has_crop ? crop : NULL, 0);
    }
    plat_rmutex_unlock(&g_pl);
    return have;
}

void vk_present_flip(void) {
    plat_rmutex_lock(&g_pl);
    flip_locked();
    plat_rmutex_unlock(&g_pl);
}

void gfx_window_resize(int cw, int chh) {
    gfx_window_start();
    wsys_resize(cw, chh);
    plat_rmutex_lock(&g_pl);
    create_swapchain();
    plat_rmutex_unlock(&g_pl);
}

// Called by vk_shutdown before the device goes away; the window and its thread stay.
void gfx_window_release_vk(void) {
    VkCtx *c = vk_ctx();
    plat_rmutex_lock(&g_pl);
    if (c && g_started) {
        if (g_sc && vk_sl_enabled()) vk_sl_pause();
        vk_queue_lock();
        VK_SL_WSI(vkDeviceWaitIdle)(c->device);
        vk_queue_unlock();
        g_sl_acquired = 0;
        g_flip_on = 0;   // its blit is done (device idle); the swapchain goes away unpresented
        menu_vk_release();
        vk_fsr_release();
        vk_hdr_release();
        free_capture();
        free_thumbs();
        for (int i = 0; i < FRAMES; i++) {
            vkDestroySemaphore(c->device, g_acquire[i], NULL);
            vkDestroyFence(c->device, g_acquire_fence[i], NULL);
            vkDestroyFence(c->device, g_fence[i], NULL);
            g_ts_written[i] = 0;
        }
        if (g_ts_pool) vkDestroyQueryPool(c->device, g_ts_pool, NULL);
        g_ts_pool = VK_NULL_HANDLE;
        g_ts_tried = 0;
        for (uint32_t i = 0; i < g_sc_n; i++) {
            vkDestroySemaphore(c->device, g_render_done[i], NULL);
            if (g_sc_view[i]) vkDestroyImageView(c->device, g_sc_view[i], NULL);
            g_sc_view[i] = VK_NULL_HANDLE;
        }
        if (g_pool) vkDestroyCommandPool(c->device, g_pool, NULL);
        if (g_sc) VK_SL_WSI(vkDestroySwapchainKHR)(c->device, g_sc, NULL);
        if (g_surface) VK_SL_WSI(vkDestroySurfaceKHR)(c->instance, g_surface, NULL);
        g_sc = VK_NULL_HANDLE; g_surface = VK_NULL_HANDLE; g_pool = VK_NULL_HANDLE; g_sc_n = 0;
        g_started = 0;     // the window and its thread stay; the next gfx_window_start makes a new surface
    }
    plat_rmutex_unlock(&g_pl);
}

void gfx_window_start(void) {
    plat_rmutex_lock(&g_start_lock);
    if (!g_started) {
        if (!vk_init()) rt_fatal("gfx: no usable Vulkan device (see the vk: lines above)");
        VkCtx *c = vk_ctx();
        static int opened;
        if (!opened && !(opened = wsys_open())) rt_fatal("gfx: window creation failed");
        g_surface = wsys_surface(c->instance);
        if (!g_surface) rt_fatal("gfx: no Vulkan surface for the window");

        VkCommandPoolCreateInfo pci = {.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO,
                                       .flags = VK_COMMAND_POOL_CREATE_RESET_COMMAND_BUFFER_BIT, .queueFamilyIndex = c->gfx_family};
        vkCreateCommandPool(c->device, &pci, NULL, &g_pool);
        VkCommandBufferAllocateInfo ai = {.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO, .commandPool = g_pool,
                                          .level = VK_COMMAND_BUFFER_LEVEL_PRIMARY, .commandBufferCount = FRAMES};
        vkAllocateCommandBuffers(c->device, &ai, g_cb);
        VkFenceCreateInfo fi = {.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO, .flags = VK_FENCE_CREATE_SIGNALED_BIT};
        VkSemaphoreCreateInfo semi = {.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO};
        for (int i = 0; i < FRAMES; i++) {
            vkCreateFence(c->device, &fi, NULL, &g_fence[i]);
            vkCreateSemaphore(c->device, &semi, NULL, &g_acquire[i]);
            VkFenceCreateInfo afi = {.sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO};
            vkCreateFence(c->device, &afi, NULL, &g_acquire_fence[i]);
        }
        g_frame = 0;
        g_started = 1;
        plat_rmutex_lock(&g_pl);
        create_swapchain();
        plat_rmutex_unlock(&g_pl);
        int cw = 0, ch = 0;
        wsys_client_size(&cw, &ch);
        rt_log("gfx: window %dx%d, swapchain %ux%u format %d", cw, ch, g_sc_ext.width, g_sc_ext.height, (int)g_sc_fmt);
    }
    plat_rmutex_unlock(&g_start_lock);
    vsync_ensure();
}
