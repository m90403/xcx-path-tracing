#pragma once
#include "vk_streamline.h"

// Bind the whole presentation path once per device. Disabling generation on
// an existing swapchain must not bypass its remaining Streamline hooks.
typedef struct {
    PFN_vkVoidFunction vkCreateWin32SurfaceKHR;  // cast in the Win32 translation unit
    PFN_vkDestroySurfaceKHR vkDestroySurfaceKHR;
    PFN_vkDeviceWaitIdle vkDeviceWaitIdle;
    PFN_vkCreateSwapchainKHR vkCreateSwapchainKHR;
    PFN_vkDestroySwapchainKHR vkDestroySwapchainKHR;
    PFN_vkGetSwapchainImagesKHR vkGetSwapchainImagesKHR;
    PFN_vkAcquireNextImageKHR vkAcquireNextImageKHR;
    PFN_vkQueuePresentKHR vkQueuePresentKHR;
} VkSlWsi;

extern VkSlWsi vk_sl_wsi;
#ifdef XCX_STREAMLINE
#define VK_SL_WSI(fn) (vk_sl_wsi.fn ? (PFN_##fn)vk_sl_wsi.fn : (fn))
#else
#define VK_SL_WSI(fn) (fn)
#endif
