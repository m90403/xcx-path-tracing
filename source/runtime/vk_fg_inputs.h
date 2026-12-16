#pragma once
#include <stdint.h>
#include <vulkan/vulkan.h>

// Borrowed DLSS images in GENERAL, mip 0, layer 0. Consume on the present
// thread before releasing replay to overwrite or recycle these resources.
typedef struct VkFgInputs {
    VkImage depth, mv;
    VkImageView depth_view, mv_view;
    VkFormat dfmt;
    uint32_t w, h;   // scene depth and RG16F motion in render pixels
    VkImage hudless;
    VkImageView hudless_view;
    VkFormat hudless_fmt;
    uint32_t ow, oh; // display-encoded DLSS output before UI compositing
    // Row vectors, 0..1 clip depth, unjittered transforms.
    float view_to_clip[16], clip_to_view[16], clip_to_prev[16], prev_to_clip[16];
    float pos[3], up[3], right[3], fwd[3];
    float znear, zfar, fov, aspect, jitter[2];
    int reset;
} VkFgInputs;
