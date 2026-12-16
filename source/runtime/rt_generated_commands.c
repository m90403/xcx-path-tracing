/*
 * Copyright (c) 2019-2024, NVIDIA CORPORATION.  All rights reserved.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * SPDX-FileCopyrightText: Copyright (c) 2019-2024 NVIDIA CORPORATION
 * SPDX-License-Identifier: Apache-2.0
 */
// Modified for native compute-material scheduling in the XCX experiment.
#include "rt_generated_commands.h"
#include "rt_material_placeholder_spv.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// Execution-set, token and scratch flow follows the Vulkan EXT DGC contract;
// also inspected nvpro-samples/vk_device_generated_cmds renderer_vkgen_ext.cpp
// initIndirectCommandsLayout, initIndirectExecutionSet, setupPreprocess and
// cmdExecute. This implementation specializes that flow to compute materials.
void rt_generated_destroy(RtGeneratedCommands *c) {
    if (!c) return;
    if (c->programs && c->destroy_programs) c->destroy_programs(c->device,c->programs,NULL);
    if (c->layout && c->destroy_layout) c->destroy_layout(c->device,c->layout,NULL);
    if(c->nv_layout && c->nv_destroy)c->nv_destroy(c->device,c->nv_layout,NULL);
    memset(c,0,sizeof *c);
}
static VkResult create(RtGeneratedCommands *c,VkDevice device,VkPipelineLayout layout,
    const VkPipeline *pipelines,uint32_t programs,uint32_t capacity,VkIndirectExecutionSetEXT shared) {
    if (!c || !device || !layout || (!shared && (!pipelines || !programs)) || !capacity) return VK_ERROR_INITIALIZATION_FAILED;
    memset(c,0,sizeof *c);c->device=device;c->capacity=capacity;
    PFN_vkCreateIndirectExecutionSetEXT create_programs=(PFN_vkCreateIndirectExecutionSetEXT)vkGetDeviceProcAddr(device,"vkCreateIndirectExecutionSetEXT");
    PFN_vkUpdateIndirectExecutionSetPipelineEXT update=(PFN_vkUpdateIndirectExecutionSetPipelineEXT)vkGetDeviceProcAddr(device,"vkUpdateIndirectExecutionSetPipelineEXT");
    PFN_vkCreateIndirectCommandsLayoutEXT create_layout=(PFN_vkCreateIndirectCommandsLayoutEXT)vkGetDeviceProcAddr(device,"vkCreateIndirectCommandsLayoutEXT");
    PFN_vkGetGeneratedCommandsMemoryRequirementsEXT requirements=(PFN_vkGetGeneratedCommandsMemoryRequirementsEXT)vkGetDeviceProcAddr(device,"vkGetGeneratedCommandsMemoryRequirementsEXT");
    c->destroy_programs=(PFN_vkDestroyIndirectExecutionSetEXT)vkGetDeviceProcAddr(device,"vkDestroyIndirectExecutionSetEXT");
    c->destroy_layout=(PFN_vkDestroyIndirectCommandsLayoutEXT)vkGetDeviceProcAddr(device,"vkDestroyIndirectCommandsLayoutEXT");
    c->execute=(PFN_vkCmdExecuteGeneratedCommandsEXT)vkGetDeviceProcAddr(device,"vkCmdExecuteGeneratedCommandsEXT");
    if (!create_programs || !update || !create_layout || !requirements || !c->destroy_programs || !c->destroy_layout || !c->execute) {
        rt_generated_destroy(c);return VK_ERROR_EXTENSION_NOT_PRESENT;
    }
    VkResult result=VK_SUCCESS;
    if (shared) { c->programs=shared;c->destroy_programs=NULL; }
    else {
    VkIndirectExecutionSetPipelineInfoEXT info={.sType=VK_STRUCTURE_TYPE_INDIRECT_EXECUTION_SET_PIPELINE_INFO_EXT,
        .initialPipeline=pipelines[0],.maxPipelineCount=programs};
    VkIndirectExecutionSetCreateInfoEXT create={.sType=VK_STRUCTURE_TYPE_INDIRECT_EXECUTION_SET_CREATE_INFO_EXT,
        .type=VK_INDIRECT_EXECUTION_SET_INFO_TYPE_PIPELINES_EXT,.info.pPipelineInfo=&info};
    result=create_programs(device,&create,NULL,&c->programs);
    if (result!=VK_SUCCESS) goto fail;
    if(programs>1) {
        VkWriteIndirectExecutionSetPipelineEXT *writes=calloc(programs-1,sizeof *writes);
        if(!writes){result=VK_ERROR_OUT_OF_HOST_MEMORY;goto fail;}
        for(uint32_t i=1;i<programs;i++)writes[i-1]=(VkWriteIndirectExecutionSetPipelineEXT){
            .sType=VK_STRUCTURE_TYPE_WRITE_INDIRECT_EXECUTION_SET_PIPELINE_EXT,.index=i,.pipeline=pipelines[i]};
        update(device,c->programs,programs-1,writes);free(writes);
    }
    }
    VkIndirectCommandsExecutionSetTokenEXT execution={.type=VK_INDIRECT_EXECUTION_SET_INFO_TYPE_PIPELINES_EXT,.shaderStages=VK_SHADER_STAGE_COMPUTE_BIT};
    VkIndirectCommandsPushConstantTokenEXT push={.updateRange={VK_SHADER_STAGE_COMPUTE_BIT,0,8}};
    VkIndirectCommandsLayoutTokenEXT tokens[]={
        {.sType=VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_TOKEN_EXT,.type=VK_INDIRECT_COMMANDS_TOKEN_TYPE_EXECUTION_SET_EXT,
            .data.pExecutionSet=&execution,.offset=offsetof(RtGeneratedJob,program)},
        {.sType=VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_TOKEN_EXT,.type=VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_CONSTANT_EXT,
            .data.pPushConstant=&push,.offset=offsetof(RtGeneratedJob,batch)},
        {.sType=VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_TOKEN_EXT,.type=VK_INDIRECT_COMMANDS_TOKEN_TYPE_DISPATCH_EXT,
            .offset=offsetof(RtGeneratedJob,dispatch)}};
    VkIndirectCommandsLayoutCreateInfoEXT token_info={.sType=VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_CREATE_INFO_EXT,
        // Exact native material programs own disjoint output quads. Allow the
        // implementation to schedule their sequences like the nvpro reference.
        .flags=VK_INDIRECT_COMMANDS_LAYOUT_USAGE_UNORDERED_SEQUENCES_BIT_EXT,
        .shaderStages=VK_SHADER_STAGE_COMPUTE_BIT,.indirectStride=sizeof(RtGeneratedJob),.pipelineLayout=layout,
        .tokenCount=3,.pTokens=tokens};
    const char *ordered=getenv("XCX_RT_ORDERED_GENERATED_SEQUENCES");
    if (ordered && !strcmp(ordered,"1")) token_info.flags=0;
    result=create_layout(device,&token_info,NULL,&c->layout);if (result!=VK_SUCCESS) goto fail;
    VkGeneratedCommandsMemoryRequirementsInfoEXT memory={.sType=VK_STRUCTURE_TYPE_GENERATED_COMMANDS_MEMORY_REQUIREMENTS_INFO_EXT,
        .indirectExecutionSet=c->programs,.indirectCommandsLayout=c->layout,.maxSequenceCount=capacity};
    VkMemoryRequirements2 queried={.sType=VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2};
    requirements(device,&memory,&queried);c->scratch=queried.memoryRequirements;return VK_SUCCESS;
fail: rt_generated_destroy(c);return result;
}
VkResult rt_generated_create(RtGeneratedCommands *c,VkDevice device,VkPipelineLayout layout,
    const VkPipeline *pipelines,uint32_t programs,uint32_t capacity) {
    return create(c,device,layout,pipelines,programs,capacity,VK_NULL_HANDLE);
}
VkResult rt_generated_create_shared(RtGeneratedCommands *c,VkDevice device,VkPipelineLayout layout,
    VkIndirectExecutionSetEXT programs,uint32_t capacity) {
    if (!programs) return VK_ERROR_INITIALIZATION_FAILED;
    return create(c,device,layout,NULL,0,capacity,programs);
}
void rt_generated_record(const RtGeneratedCommands *c,VkCommandBuffer cb,
    VkDeviceAddress jobs,VkDeviceAddress count,VkDeviceAddress scratch,VkDeviceSize scratch_size) {
    // This also orders reuse of the implicit preprocessing scratch against the
    // preceding execution. Native material outputs remain unchanged.
    VkMemoryBarrier2 memory={.sType=VK_STRUCTURE_TYPE_MEMORY_BARRIER_2,
        .srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT,.srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT|VK_ACCESS_2_MEMORY_READ_BIT,
        .dstStageMask=VK_PIPELINE_STAGE_2_COMMAND_PREPROCESS_BIT_EXT|VK_PIPELINE_STAGE_2_DRAW_INDIRECT_BIT|VK_PIPELINE_STAGE_2_COMPUTE_SHADER_BIT,
        .dstAccessMask=VK_ACCESS_2_COMMAND_PREPROCESS_READ_BIT_EXT|VK_ACCESS_2_COMMAND_PREPROCESS_WRITE_BIT_EXT|VK_ACCESS_2_INDIRECT_COMMAND_READ_BIT|VK_ACCESS_2_SHADER_READ_BIT|VK_ACCESS_2_SHADER_WRITE_BIT};
    VkDependencyInfo dependency={.sType=VK_STRUCTURE_TYPE_DEPENDENCY_INFO,.memoryBarrierCount=1,.pMemoryBarriers=&memory};
    if (!c->external_sync) vkCmdPipelineBarrier2(cb,&dependency);
    if(c->nv_layout) {
        VkIndirectCommandsStreamNV stream={c->nv_jobs,jobs-c->nv_jobs_base};
        VkGeneratedCommandsInfoNV info={.sType=VK_STRUCTURE_TYPE_GENERATED_COMMANDS_INFO_NV,
            .pipelineBindPoint=VK_PIPELINE_BIND_POINT_COMPUTE,.indirectCommandsLayout=c->nv_layout,
            .streamCount=1,.pStreams=&stream,.sequencesCount=c->capacity,
            .preprocessBuffer=c->nv_scratch,.preprocessOffset=scratch-c->nv_scratch_base,.preprocessSize=scratch_size,
            .sequencesCountBuffer=c->nv_jobs,.sequencesCountOffset=count-c->nv_jobs_base};
        c->nv_execute(cb,VK_FALSE,&info);
    } else {
    VkGeneratedCommandsInfoEXT info={.sType=VK_STRUCTURE_TYPE_GENERATED_COMMANDS_INFO_EXT,.shaderStages=VK_SHADER_STAGE_COMPUTE_BIT,
        .indirectExecutionSet=c->programs,.indirectCommandsLayout=c->layout,.indirectAddress=jobs,
        .indirectAddressSize=(VkDeviceSize)c->capacity*sizeof(RtGeneratedJob),.preprocessAddress=scratch,
        .preprocessSize=scratch_size,.maxSequenceCount=c->capacity,.sequenceCountAddress=count};
    if(c->host_lock)c->host_lock(c->host_sync);
    c->execute(cb,VK_FALSE,&info);
    if(c->host_unlock)c->host_unlock(c->host_sync);
    }
    memory.srcStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    memory.srcAccessMask=VK_ACCESS_2_MEMORY_WRITE_BIT|VK_ACCESS_2_MEMORY_READ_BIT;
    memory.dstStageMask=VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    memory.dstAccessMask=VK_ACCESS_2_MEMORY_READ_BIT|VK_ACCESS_2_MEMORY_WRITE_BIT;
    if (!c->external_sync) vkCmdPipelineBarrier2(cb,&dependency);
}

void rt_generated_bank_destroy(RtGeneratedBank *b) {
    if(!b)return;VkDevice device=b->commands.device;
    rt_generated_destroy(&b->commands);
    if(b->placeholders)for(uint32_t i=1;i<b->capacity;i++)
        if(b->placeholders[i])vkDestroyPipeline(device,b->placeholders[i],NULL);
    free(b->placeholders);memset(b,0,sizeof *b);
}
VkResult rt_generated_bank_create(RtGeneratedBank *b,VkDevice device,VkPipelineLayout layout,
    VkPipeline initial,uint32_t capacity) {
    if(!b || !device || !layout || !initial || !capacity)return VK_ERROR_INITIALIZATION_FAILED;
    memset(b,0,sizeof *b);b->commands.device=device;b->capacity=capacity;
    b->placeholders=calloc(capacity,sizeof *b->placeholders);
    if(!b->placeholders)return VK_ERROR_OUT_OF_HOST_MEMORY;
    b->update=(PFN_vkUpdateIndirectExecutionSetPipelineEXT)vkGetDeviceProcAddr(device,"vkUpdateIndirectExecutionSetPipelineEXT");
    if(!b->update){rt_generated_bank_destroy(b);return VK_ERROR_EXTENSION_NOT_PRESENT;}
    VkShaderModule module=VK_NULL_HANDLE;
    VkShaderModuleCreateInfo shader={.sType=VK_STRUCTURE_TYPE_SHADER_MODULE_CREATE_INFO,
        .codeSize=sizeof rt_material_placeholder_spv,.pCode=rt_material_placeholder_spv};
    VkResult result=vkCreateShaderModule(device,&shader,NULL,&module);
    if(result!=VK_SUCCESS){rt_generated_bank_destroy(b);return result;}
    VkPipelineCreateFlags2CreateInfoKHR flags={.sType=VK_STRUCTURE_TYPE_PIPELINE_CREATE_FLAGS_2_CREATE_INFO_KHR,
        .flags=VK_PIPELINE_CREATE_2_INDIRECT_BINDABLE_BIT_EXT};
    VkComputePipelineCreateInfo create={.sType=VK_STRUCTURE_TYPE_COMPUTE_PIPELINE_CREATE_INFO,.pNext=&flags,.layout=layout,
        .stage={.sType=VK_STRUCTURE_TYPE_PIPELINE_SHADER_STAGE_CREATE_INFO,.stage=VK_SHADER_STAGE_COMPUTE_BIT,.module=module,.pName="main"}};
    // Separate handles are essential: never register the same placeholder in
    // multiple slots or execution sets, even though their shader is identical.
    for(uint32_t i=1;i<capacity;i++) {
        result=vkCreateComputePipelines(device,VK_NULL_HANDLE,1,&create,NULL,b->placeholders+i);
        if(result!=VK_SUCCESS)break;
    }
    vkDestroyShaderModule(device,module,NULL);
    if(result==VK_SUCCESS) {
        b->placeholders[0]=initial;
        result=rt_generated_create(&b->commands,device,layout,b->placeholders,capacity,1);
        b->placeholders[0]=VK_NULL_HANDLE;
    }
    if(result!=VK_SUCCESS) {
        // rt_generated_create clears its output on failure; pipeline teardown
        // still needs the caller's device.
        b->commands.device=device;rt_generated_bank_destroy(b);return result;
    }
    b->count=1;return VK_SUCCESS;
}
VkResult rt_generated_bank_append(RtGeneratedBank *b,VkPipeline pipeline,uint32_t *index) {
    if(!b || !pipeline || !index || !b->update || !b->commands.programs || b->count>=b->capacity)
        return VK_ERROR_INITIALIZATION_FAILED;
    VkWriteIndirectExecutionSetPipelineEXT write={.sType=VK_STRUCTURE_TYPE_WRITE_INDIRECT_EXECUTION_SET_PIPELINE_EXT,
        .index=b->count,.pipeline=pipeline};
    // This index has never been published in a GPU job. Other indices may be
    // in flight (VUID 11038); callers provide external host synchronization.
    b->update(b->commands.device,b->commands.programs,1,&write);
    *index=b->count++;return VK_SUCCESS;
}

VkResult rt_generated_create_nv(RtGeneratedCommands *c,VkDevice device,VkPipelineLayout layout,uint32_t capacity) {
    if(!c || !device || !layout || !capacity)return VK_ERROR_INITIALIZATION_FAILED;
    memset(c,0,sizeof *c);c->device=device;c->capacity=capacity;
    PFN_vkCreateIndirectCommandsLayoutNV create=(PFN_vkCreateIndirectCommandsLayoutNV)vkGetDeviceProcAddr(device,"vkCreateIndirectCommandsLayoutNV");
    PFN_vkGetGeneratedCommandsMemoryRequirementsNV requirements=(PFN_vkGetGeneratedCommandsMemoryRequirementsNV)vkGetDeviceProcAddr(device,"vkGetGeneratedCommandsMemoryRequirementsNV");
    c->nv_destroy=(PFN_vkDestroyIndirectCommandsLayoutNV)vkGetDeviceProcAddr(device,"vkDestroyIndirectCommandsLayoutNV");
    c->nv_execute=(PFN_vkCmdExecuteGeneratedCommandsNV)vkGetDeviceProcAddr(device,"vkCmdExecuteGeneratedCommandsNV");
    if(!create || !requirements || !c->nv_destroy || !c->nv_execute){rt_generated_destroy(c);return VK_ERROR_EXTENSION_NOT_PRESENT;}
    uint32_t stride=sizeof(RtGeneratedJobNV);
    VkIndirectCommandsLayoutTokenNV tokens[]={
        {.sType=VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_TOKEN_NV,.tokenType=VK_INDIRECT_COMMANDS_TOKEN_TYPE_PIPELINE_NV,.offset=offsetof(RtGeneratedJobNV,program)},
        {.sType=VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_TOKEN_NV,.tokenType=VK_INDIRECT_COMMANDS_TOKEN_TYPE_PUSH_CONSTANT_NV,
            .offset=offsetof(RtGeneratedJobNV,batch),.pushconstantPipelineLayout=layout,.pushconstantShaderStageFlags=VK_SHADER_STAGE_COMPUTE_BIT,.pushconstantSize=8},
        {.sType=VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_TOKEN_NV,.tokenType=VK_INDIRECT_COMMANDS_TOKEN_TYPE_DISPATCH_NV,.offset=offsetof(RtGeneratedJobNV,dispatch)}};
    VkIndirectCommandsLayoutCreateInfoNV info={.sType=VK_STRUCTURE_TYPE_INDIRECT_COMMANDS_LAYOUT_CREATE_INFO_NV,
        .pipelineBindPoint=VK_PIPELINE_BIND_POINT_COMPUTE,.tokenCount=3,.pTokens=tokens,.streamCount=1,.pStreamStrides=&stride};
    VkResult result=create(device,&info,NULL,&c->nv_layout);if(result!=VK_SUCCESS){rt_generated_destroy(c);return result;}
    c->nv_requirements=requirements;
    rt_generated_resize_nv(c,capacity);return VK_SUCCESS;
}
void rt_generated_resize_nv(RtGeneratedCommands *c,uint32_t capacity) {
    c->capacity=capacity;
    VkGeneratedCommandsMemoryRequirementsInfoNV memory={.sType=VK_STRUCTURE_TYPE_GENERATED_COMMANDS_MEMORY_REQUIREMENTS_INFO_NV,
        .pipelineBindPoint=VK_PIPELINE_BIND_POINT_COMPUTE,.indirectCommandsLayout=c->nv_layout,.maxSequencesCount=capacity};
    VkMemoryRequirements2 queried={.sType=VK_STRUCTURE_TYPE_MEMORY_REQUIREMENTS_2};c->nv_requirements(c->device,&memory,&queried);
    c->scratch=queried.memoryRequirements;
}
