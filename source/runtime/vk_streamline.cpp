// Optional Streamline bridge. Load only for the dedicated FG launcher. Vulkan
// uses the interposer for device and WSI calls, the existing NGX path for SR.
#define _WIN32_WINNT 0x0a00
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <atomic>
#include <cstring>
#include <cwchar>
#include <vulkan/vulkan.h>
#include <sl.h>
#include <sl_security.h>
#include <sl_dlss_g.h>
#include <sl_reflex.h>
#include <sl_pcl.h>
#include "vk_streamline.h"

extern "C" void rt_log(const char *, ...);
extern "C" int cfg_bool(const char *);

namespace {
struct Api {
    HMODULE dll;
    PFN_vkGetInstanceProcAddr instance;
    PFN_vkGetDeviceProcAddr device;
    PFun_slShutdown *shutdown;
    PFun_slIsFeatureSupported *support;
    PFun_slGetFeatureFunction *feature;
    PFun_slGetNewFrameToken *token;
    PFun_slSetConstants *constants;
    PFun_slSetTagForFrame *tag;
    PFun_slDLSSGSetOptions *options;
    PFun_slDLSSGGetState *state;
    PFun_slReflexSetOptions *latency;
    PFun_slReflexGetState *reflex;
    PFun_slReflexSleep *sleep;
    PFun_slPCLSetMarker *marker;
};
Api api{};
const sl::ViewportHandle viewport{0};
std::atomic<bool> hooked{false}, ready{false}, failed{false};
std::atomic<float> measured{0.0f};

// At most one queued present plus the frame being recorded and the game
// thread's next frame. A gap in submission must never recycle an old token.
struct Frame {
    std::atomic<uint64_t> index{0};
    sl::FrameToken *token{};
    bool submitted{};
};
Frame frames[4];
struct Present {
    uint32_t width{}, height{};
    VkFormat format{};
    bool suitable{}, on{}, tagged{}, reset{true}, hudless{};
    sl::FrameToken *token{};
    uint64_t frame{}, previous{}, start{};
    unsigned real{}, shown{}, resets{}, lastStatus{~0u};
};
Present p;

bool check(sl::Result result, const char *operation) {
    if (result == sl::Result::eOk) return true;
    if (!failed.exchange(true)) rt_log("sl: %s failed (%d), generation disabled", operation, int(result));
    measured = 0;
    return false;
}

template<class F> bool resolve(F *&fn, sl::Feature id, const char *name) {
    void *func = nullptr;
    if (!check(api.feature(id, name, func), name) || !func) return false;
    fn = reinterpret_cast<F *>(func);
    return true;
}

void clear_counts() {
    p.start = 0;
    p.real = p.shown = p.resets = 0;
    measured = 0;
}

bool generation(bool on) {
    if (p.on == on) return true;
    sl::DLSSGOptions opts{};
    opts.mode = on ? sl::DLSSGMode::eOn : sl::DLSSGMode::eOff;
    opts.numFramesToGenerate = 1; // one intermediate per pair of real frames
    opts.flags = sl::DLSSGFlags::eRetainResourcesWhenOff;
    opts.queueParallelismMode = sl::DLSSGQueueParallelismMode::eBlockPresentingClientQueue;
    if (!check(api.options(viewport, opts), "slDLSSGSetOptions")) return false;
    p.on = on;
    p.reset = true;
    clear_counts();
    return true;
}

void mark(sl::PCLMarker m, sl::FrameToken *token) {
    if (token && !failed.load()) check(api.marker(m, *token), "slPCLSetMarker");
}

sl::Resource image(VkImage tex, VkImageView view, VkFormat fmt, uint32_t w, uint32_t h, VkImageUsageFlags extra) {
    sl::Resource r{sl::ResourceType::eTex2d, (void *)tex, nullptr, (void *)view, VK_IMAGE_LAYOUT_GENERAL};
    r.width = w;
    r.height = h;
    r.nativeFormat = fmt;
    r.mipLevels = r.arrayLayers = 1;
    r.flags = 0;
    r.usage = VK_IMAGE_USAGE_SAMPLED_BIT | VK_IMAGE_USAGE_TRANSFER_SRC_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT | extra;
    return r;
}

sl::Constants camera(const VkFgInputs &in) {
    sl::Constants c{};
    static_assert(sizeof(c.cameraViewToClip) == sizeof(in.view_to_clip));
    std::memcpy(&c.cameraViewToClip, in.view_to_clip, sizeof(in.view_to_clip));
    std::memcpy(&c.clipToCameraView, in.clip_to_view, sizeof(in.clip_to_view));
    std::memcpy(&c.clipToPrevClip, in.clip_to_prev, sizeof(in.clip_to_prev));
    std::memcpy(&c.prevClipToClip, in.prev_to_clip, sizeof(in.prev_to_clip));
    const float identity[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
    std::memcpy(&c.clipToLensClip, identity, sizeof(identity));
    c.jitterOffset = {in.jitter[0], in.jitter[1]};
    c.mvecScale = {1.f / in.w, 1.f / in.h};
    c.cameraPinholeOffset = {0.f, 0.f};
    c.cameraPos = {in.pos[0], in.pos[1], in.pos[2]};
    c.cameraUp = {in.up[0], in.up[1], in.up[2]};
    c.cameraRight = {in.right[0], in.right[1], in.right[2]};
    c.cameraFwd = {in.fwd[0], in.fwd[1], in.fwd[2]};
    c.cameraNear = in.znear;
    c.cameraFar = in.zfar;
    c.cameraFOV = in.fov;
    c.cameraAspectRatio = in.aspect;
    c.depthInverted = sl::eFalse;
    c.cameraMotionIncluded = sl::eTrue;
    c.motionVectors3D = sl::eFalse;
    c.reset = (p.reset || in.reset || p.frame != p.previous + 1) ? sl::eTrue : sl::eFalse;
    return c;
}
} // namespace

int vk_sl_init(void) {
    if (hooked) return 1;
    static wchar_t dir[4096], logs[4096];
    const DWORD n = GetEnvironmentVariableW(L"XCX_SL_DIR", dir, 4096);
    if (!n) return 0;
    if (n >= 4096 || n < 3 || dir[1] != ':' || (dir[2] != '\\' && dir[2] != '/')) {
        rt_log("sl: XCX_SL_DIR must be an absolute path on a local drive");
        return 0;
    }
    wchar_t file[4160];
    std::swprintf(file, 4160, L"%ls\\sl.interposer.dll", dir);
    if (GetFileAttributesW(file) == INVALID_FILE_ATTRIBUTES || !sl::security::verifyEmbeddedSignature(file)) {
        rt_log("sl: missing or unverified NVIDIA interposer, using native presentation");
        return 0;
    }
    api.dll = LoadLibraryExW(file, nullptr, LOAD_LIBRARY_SEARCH_DLL_LOAD_DIR | LOAD_LIBRARY_SEARCH_DEFAULT_DIRS);
    if (!api.dll) {
        rt_log("sl: could not load sl.interposer.dll (%lu), using native presentation", GetLastError());
        return 0;
    }
    PFun_slInit *init = nullptr;
#define SL_LOAD(fn, name) do { \
    fn = reinterpret_cast<decltype(fn)>(GetProcAddress(api.dll, #name)); \
    if (!fn) { rt_log("sl: missing " #name); vk_sl_shutdown(); return 0; } \
} while (0)
    SL_LOAD(init, slInit);
    SL_LOAD(api.shutdown, slShutdown);
    SL_LOAD(api.support, slIsFeatureSupported);
    SL_LOAD(api.feature, slGetFeatureFunction);
    SL_LOAD(api.token, slGetNewFrameToken);
    SL_LOAD(api.constants, slSetConstants);
    SL_LOAD(api.tag, slSetTagForFrame);
    SL_LOAD(api.instance, vkGetInstanceProcAddr);
    SL_LOAD(api.device, vkGetDeviceProcAddr);
#undef SL_LOAD
    static const sl::Feature features[] = {sl::kFeatureDLSS_G, sl::kFeatureReflex, sl::kFeaturePCL};
    static const wchar_t *paths[] = {dir};
    sl::Preferences pref{};
    pref.renderAPI = sl::RenderAPI::eVulkan;
    pref.applicationId = 231313132; // same sample ID as the renderer's NGX SR initialization
    pref.featuresToLoad = features;
    pref.numFeaturesToLoad = 3;
    pref.pathsToPlugins = paths;
    pref.numPathsToPlugins = 1;
    DWORD len = GetTempPathW(4096, logs);
    if (len && len < 4096) pref.pathToLogsAndData = logs;
    // Use only the local release. No OTA plugin downloads or alternate plugin caches.
    pref.flags = sl::PreferenceFlags::eUseManualHooking | sl::PreferenceFlags::eUseFrameBasedResourceTagging |
                 sl::PreferenceFlags::eDisableCLStateTracking;
    if (!check(init(pref, sl::kSDKVersion), "slInit")) {
        vk_sl_shutdown();
        return 0;
    }
    hooked = true;
    rt_log("sl: initialized Vulkan proxies for DLSS-G and Reflex");
    return 1;
}

int vk_sl_enabled(void) { return hooked.load(); }
int vk_sl_available(void) { return hooked && !failed; }
int vk_sl_multiplier(void) { return measured.load() > 0 ? 2 : 1; }
float vk_sl_presented_fps(void) { return measured.load(); }

PFN_vkVoidFunction vk_sl_instance_proc(VkInstance instance, const char *name) {
    return hooked ? api.instance(instance, name) : nullptr;
}
PFN_vkVoidFunction vk_sl_device_proc(VkDevice device, const char *name) {
    return hooked ? api.device(device, name) : nullptr;
}

void vk_sl_device(VkPhysicalDevice phys) {
    sl::AdapterInfo adapter{};
    adapter.vkPhysicalDevice = phys;
    if (!check(api.support(sl::kFeatureDLSS_G, adapter), "DLSS-G support") ||
        !check(api.support(sl::kFeatureReflex, adapter), "Reflex support")) return;
    if (!resolve(api.options, sl::kFeatureDLSS_G, "slDLSSGSetOptions") ||
        !resolve(api.state, sl::kFeatureDLSS_G, "slDLSSGGetState") ||
        !resolve(api.latency, sl::kFeatureReflex, "slReflexSetOptions") ||
        !resolve(api.reflex, sl::kFeatureReflex, "slReflexGetState") ||
        !resolve(api.sleep, sl::kFeatureReflex, "slReflexSleep") ||
        !resolve(api.marker, sl::kFeaturePCL, "slPCLSetMarker")) {
        vk_sl_disable("missing DLSS-G or Reflex entry point");
        return;
    }
    sl::ReflexState state{};
    if (!check(api.reflex(state), "slReflexGetState")) return;
    if (!state.lowLatencyAvailable) {
        vk_sl_disable("Reflex unavailable");
        return;
    }
    rt_log("sl: DLSS-G and Reflex available, waiting for swapchain");
}

void vk_sl_pause(void) {
    generation(false);
    p.tagged = false;
    p.reset = true;
    clear_counts();
}

void vk_sl_disable(const char *reason) {
    if (!failed.exchange(true)) rt_log("sl: %s, using base frames only", reason);
    vk_sl_pause();
}

void vk_sl_shutdown(void) {
    ready = false;
    vk_sl_pause();
    if (hooked.exchange(false)) api.shutdown();
    if (api.dll) FreeLibrary(api.dll);
    api = {};
    for (auto &f : frames) f.index = 0;
    p = {};
    failed = false;
}

void vk_sl_swapchain(VkFormat format, uint32_t width, uint32_t height, int hdr, VkPresentModeKHR mode) {
    vk_sl_pause();
    // Vulkan Reflex programs the sleep mode on a specific swapchain.
    // A call before vkCreateSwapchainKHR can succeed without enabling it.
    if (!failed && api.latency) {
        sl::ReflexOptions opts{};
        opts.mode = cfg_bool("XCX_SL_FRAME_GENERATION") ? sl::ReflexMode::eLowLatency : sl::ReflexMode::eOff;
        ready = check(api.latency(opts), "slReflexSetOptions");
    }
    p.width = width;
    p.height = height;
    p.format = format;
    p.suitable = !hdr && mode == VK_PRESENT_MODE_IMMEDIATE_KHR;
    rt_log("sl: swapchain %ux%u format %d SDR immediate %d", width, height, int(format), int(p.suitable));
}

// Game thread, at the boundary just before work on the next game frame.
void vk_sl_simulate(uint64_t frame) {
    if (!ready || failed) return;
    // Reflex holds the game back for latency. Without generated frames that only
    // costs frame rate, so it sleeps and marks frames only while generation is
    // wanted. Without a token the presenter keeps generation off.
    static int reflex = -1;
    const int wanted = cfg_bool("XCX_SL_FRAME_GENERATION");
    if (reflex != wanted) {
        sl::ReflexOptions opts{};
        opts.mode = wanted ? sl::ReflexMode::eLowLatency : sl::ReflexMode::eOff;
        if (!check(api.latency(opts), "slReflexSetOptions")) return;
        reflex = wanted;
        rt_log("sl: Reflex %s with Frame Generation", wanted ? "on" : "off");
    }
    if (!wanted) return;
    Frame &f = frames[frame % 4];
    uint32_t id = uint32_t(frame);
    f.token = nullptr;
    f.submitted = false;
    if (!check(api.token(f.token, &id), "slGetNewFrameToken") || !f.token ||
        !check(api.sleep(*f.token), "slReflexSleep")) return;
    mark(sl::PCLMarker::eSimulationStart, f.token);
    f.index.store(frame, std::memory_order_release);
}

// Replay thread. Several command lists can belong to a single frame.
void vk_sl_submit(uint64_t frame) {
    if (!ready || failed) return;
    Frame &f = frames[frame % 4];
    if (f.index.load(std::memory_order_acquire) != frame || f.submitted) return;
    mark(sl::PCLMarker::eSimulationEnd, f.token);
    mark(sl::PCLMarker::eRenderSubmitStart, f.token);
    f.submitted = true;
}

// The job handoff to the presenter synchronizes with the replay thread.
void vk_sl_begin(uint64_t frame) {
    p.frame = frame;
    p.tagged = false;
    Frame &f = frames[frame % 4];
    p.token = ready && !failed && f.index.load(std::memory_order_acquire) == frame && f.submitted ? f.token : nullptr;
}

void vk_sl_tag(VkCommandBuffer cb, const VkFgInputs *in, const int rect[4]) {
    if (!p.token || failed || !p.suitable || !in || !in->w || !in->h ||
        !in->depth || !in->mv || !in->depth_view || !in->mv_view ||
        rect[0] < 0 || rect[1] < 0 || rect[2] <= 0 || rect[3] <= 0 ||
        uint32_t(rect[0] + rect[2]) > p.width || uint32_t(rect[1] + rect[3]) > p.height) {
        vk_sl_pause();
        return;
    }
    if (!generation(true)) return;
    auto c = camera(*in);
    auto depth = image(in->depth, in->depth_view, in->dfmt, in->w, in->h, VK_IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT);
    auto mv = image(in->mv, in->mv_view, VK_FORMAT_R16G16_SFLOAT, in->w, in->h,
                    VK_IMAGE_USAGE_STORAGE_BIT | VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT);
    auto scene = image(in->hudless, in->hudless_view, in->hudless_fmt, in->ow, in->oh, VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT);
    const sl::Extent render{0, 0, in->w, in->h};
    const sl::Extent target{uint32_t(rect[1]), uint32_t(rect[0]), uint32_t(rect[2]), uint32_t(rect[3])};
    const sl::Extent content{0, 0, in->ow, in->oh};
    constexpr auto life = sl::ResourceLifecycle::eValidUntilPresent;
    sl::ResourceTag tags[4] = {{&depth, sl::kBufferTypeDepth, life, &render},
                               {&mv, sl::kBufferTypeMotionVectors, life, &render}};
    unsigned n = 2;
    // A change from a letterboxed client to fullscreen must not introduce
    // an incompatible HUDless surface into the interpolation history.
    if (in->hudless && in->hudless_view && in->hudless_fmt == p.format &&
        in->ow == target.width && in->oh == target.height)
        tags[n++] = {&scene, sl::kBufferTypeHUDLessColor, life, &content};
    tags[n++] = {nullptr, sl::kBufferTypeBackbuffer, life, &target};
    const bool hudless = n == 4;
    if (hudless != p.hudless) c.reset = sl::eTrue;
    if (!check(api.constants(c, *p.token, viewport), "slSetConstants") ||
        !check(api.tag(*p.token, viewport, tags, n, (sl::CommandBuffer *)cb), "slSetTagForFrame")) {
        vk_sl_pause();
        return;
    }
    if (hudless != p.hudless) rt_log("sl: pre-UI scene %s %ux%u format %u", hudless ? "tagged" : "unavailable",
                                    in->ow, in->oh, (unsigned)in->hudless_fmt);
    p.hudless = hudless;
    if (c.reset == sl::eTrue) ++p.resets;
    p.reset = false;
    p.tagged = true;
}

void vk_sl_present_begin(void) {
    if (!p.tagged || failed) vk_sl_pause();
    mark(sl::PCLMarker::eRenderSubmitEnd, p.token);
    mark(sl::PCLMarker::ePresentStart, p.token);
}

void vk_sl_present_end(VkResult status) {
    mark(sl::PCLMarker::ePresentEnd, p.token);
    p.token = nullptr;
    if (status != VK_SUCCESS || failed || !p.tagged) {
        vk_sl_pause();
        return;
    }
    p.tagged = false;
    p.previous = p.frame;
    sl::DLSSGState state{};
    if (!check(api.state(viewport, state, nullptr), "slDLSSGGetState")) {
        vk_sl_pause();
        return;
    }
    if (p.lastStatus != unsigned(state.status)) {
        p.lastStatus = unsigned(state.status);
        rt_log("sl: DLSS-G status %#x, maximum intermediate frames %u", p.lastStatus, state.numFramesToGenerateMax);
    }
    if (state.status != sl::DLSSGStatus::eOk) {
        clear_counts();
        p.reset = true;
        return;
    }
    // The counter is cumulative since the last state query. Discard the first
    // query after any gap and average over a window to allow asynchronous flips.
    const uint64_t now = GetTickCount64();
    if (!p.start) { p.start = now; return; }
    ++p.real;
    p.shown += state.numFramesActuallyPresented;
    const uint64_t ms = now - p.start;
    if (ms >= 1000) {
        const float rate = 1000.f * p.shown / float(ms);
        measured = p.real >= 4 && p.shown >= p.real * 2 - 1 ? rate : 0.f;
        rt_log("sl: DLSS-G 2x requested, %u base / %u presented in %llu ms (%.1f presented FPS), history resets %u",
               p.real, p.shown, (unsigned long long)ms, rate, p.resets);
        p.start = now;
        p.real = p.shown = p.resets = 0;
    }
}
