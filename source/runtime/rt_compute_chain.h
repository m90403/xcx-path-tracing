#pragma once
#include <vulkan/vulkan.h>

// A chain contains only compute dispatches and binding/state commands. Resource
// uploads and changes to indirect command buffers must stay outside the chain.
// The middle dependency orders shared shader read-modify-writes without stalling
// unrelated graphics/transfer stages. Host snapshots are flushed before submit.
static inline void rt_compute_chain_barrier(VkCommandBuffer cb,unsigned boundary) {
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,.srcAccessMask=VK_ACCESS_2_SHADER_WRITE_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
        .dstAccessMask=VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT};
    if (boundary==0) {
        memory.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;memory.srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT;
        memory.dstStageMask|=VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT;
        memory.dstAccessMask|=VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT|VK_ACCESS_2_MEMORY_READ_BIT;
    } else if (boundary==2) {
        memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
        memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT;
    }
    VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    vkCmdPipelineBarrier2(cb,&dependency);
}
