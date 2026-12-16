#pragma once
#include <vulkan/vulkan.h>
#include "vk_fg_inputs.h"
#ifdef __cplusplus
extern "C" {
#endif

// Opt-in on startup. An active Vulkan proxy remains in use even when
// generation is disabled or temporarily unavailable for a specific frame.
#if defined(XCX_STREAMLINE)
void vk_sl_device(VkPhysicalDevice phys);
void vk_sl_pause(void);
void vk_sl_simulate(uint64_t frame);
void vk_sl_submit(uint64_t frame);
int vk_sl_window_active(void);
int vk_sl_init(void);
int vk_sl_enabled(void);
int vk_sl_available(void);
void vk_sl_disable(const char *reason);
void vk_sl_shutdown(void);
PFN_vkVoidFunction vk_sl_instance_proc(VkInstance instance, const char *name);
PFN_vkVoidFunction vk_sl_device_proc(VkDevice device, const char *name);
void vk_sl_swapchain(VkFormat format, uint32_t width, uint32_t height, int hdr, VkPresentModeKHR mode);
void vk_sl_begin(uint64_t frame);
void vk_sl_tag(VkCommandBuffer cb, const VkFgInputs *in, const int rect[4]);
void vk_sl_present_begin(void);
void vk_sl_present_end(VkResult status);
int vk_sl_multiplier(void);
float vk_sl_presented_fps(void);
#else
// Keep the ordinary RT build independent of the optional SDK.
#define vk_sl_window_active() 0
#define vk_sl_init() 0
#define vk_sl_enabled() 0
#define vk_sl_available() 0
#define vk_sl_device(...) ((void)0)
#define vk_sl_disable(...) ((void)0)
#define vk_sl_shutdown() ((void)0)
#define vk_sl_instance_proc(...) ((PFN_vkVoidFunction)0)
#define vk_sl_device_proc(...) ((PFN_vkVoidFunction)0)
#define vk_sl_swapchain(...) ((void)0)
#define vk_sl_pause() ((void)0)
#define vk_sl_simulate(...) ((void)0)
#define vk_sl_submit(...) ((void)0)
#define vk_sl_begin(...) ((void)0)
#define vk_sl_tag(...) ((void)0)
#define vk_sl_present_begin() ((void)0)
#define vk_sl_present_end(...) ((void)0)
#define vk_sl_multiplier() 1
#define vk_sl_presented_fps() 0.f
#endif
#ifdef __cplusplus
}
#endif
