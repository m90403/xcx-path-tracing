#pragma once
#include <vulkan/vulkan.h>

// A GPU-generated material job: select an exact native program, its batch
// header and dispatch size. Descriptor resources are shared by the containing
// page; programs in a page must have compatible descriptor/push layouts.
typedef struct {
    uint32_t program, batch, indexed;
    VkDispatchIndirectCommand dispatch;
} RtGeneratedJob;
_Static_assert(sizeof(RtGeneratedJob)==24,"generated material job ABI");
typedef struct {
    uint64_t program;uint32_t batch,indexed;VkDispatchIndirectCommand dispatch;uint32_t pad;
} RtGeneratedJobNV;
_Static_assert(sizeof(RtGeneratedJobNV)==32,"address-selected material job ABI");

typedef struct RtGeneratedCommands {
    VkDevice device;
    VkIndirectExecutionSetEXT programs;
    VkIndirectCommandsLayoutEXT layout;
    VkMemoryRequirements scratch;
    uint32_t capacity;
    // Caller provides batch dependencies and disjoint scratch/output ranges.
    // Zero retains the conservative standalone execution dependencies.
    int external_sync;
    // Serialize host execution-set access with asynchronous unused-slot publication.
    void *host_sync;void (*host_lock)(void *),(*host_unlock)(void *);
    PFN_vkDestroyIndirectExecutionSetEXT destroy_programs;
    PFN_vkDestroyIndirectCommandsLayoutEXT destroy_layout;
    PFN_vkCmdExecuteGeneratedCommandsEXT execute;
    VkIndirectCommandsLayoutNV nv_layout;
    PFN_vkGetGeneratedCommandsMemoryRequirementsNV nv_requirements;
    PFN_vkDestroyIndirectCommandsLayoutNV nv_destroy;
    PFN_vkCmdExecuteGeneratedCommandsNV nv_execute;
    // NV takes buffer handles/offsets. Immutable submission-owned backing ranges.
    VkBuffer nv_jobs,nv_scratch;VkDeviceAddress nv_jobs_base,nv_scratch_base;
} RtGeneratedCommands;

// Pipelines must be INDIRECT_BINDABLE and layout-compatible. These objects and
// all pipelines outlive submitted execution; caller owns fence retirement.
VkResult rt_generated_create(RtGeneratedCommands *out,VkDevice device,VkPipelineLayout layout,
    const VkPipeline *pipelines,uint32_t programs,uint32_t capacity);
// Borrow an immutable execution set; its owner must outlive these commands.
// Each command object owns its layout and has independently queried scratch.
VkResult rt_generated_create_shared(RtGeneratedCommands *out,VkDevice device,VkPipelineLayout layout,
    VkIndirectExecutionSetEXT programs,uint32_t capacity);
void rt_generated_destroy(RtGeneratedCommands *commands);
// Caller binds the page descriptors and an initial compatible pipeline, and
// supplies scratch memory matching scratch size/alignment/type bits. The count
// is GPU-produced, never mapped/read by the CPU. State is invalidated on return.
// EXT DGC requires a PRIMARY command buffer without SIMULTANEOUS_USE.
void rt_generated_record(const RtGeneratedCommands *commands,VkCommandBuffer cb,
    VkDeviceAddress jobs,VkDeviceAddress count,VkDeviceAddress scratch,VkDeviceSize scratch_size);

// Only the compiler worker appends. Published slots never change; unused slots
// carry distinct inert pipelines for drivers which reject empty/repeated slots.
// Caller serializes all host set access and retains real pipelines until destroy.
typedef struct {
    RtGeneratedCommands commands;VkPipeline *placeholders;
    uint32_t count,capacity;
    PFN_vkUpdateIndirectExecutionSetPipelineEXT update;
} RtGeneratedBank;
VkResult rt_generated_bank_create(RtGeneratedBank *bank,VkDevice device,VkPipelineLayout layout,
    VkPipeline initial,uint32_t capacity);
VkResult rt_generated_bank_append(RtGeneratedBank *bank,VkPipeline pipeline,uint32_t *index);
void rt_generated_bank_destroy(RtGeneratedBank *bank);

// GPU pipeline addresses replace the EXT execution table. Exact programs still
// share descriptors and own disjoint output quads. No program-count scan or
// readiness cohort is required when recording this backend.
// Query exact scratch for a private copy of an initialized NV layout.
void rt_generated_resize_nv(RtGeneratedCommands *commands,uint32_t capacity);
VkResult rt_generated_create_nv(RtGeneratedCommands *out,VkDevice device,VkPipelineLayout layout,uint32_t capacity);
