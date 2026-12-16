#pragma once
#include "vk_rt_mesh.h"

typedef struct VkRtPreparation VkRtPreparation;
typedef struct VkRtPrepared VkRtPrepared;
int vk_rt_preparation_capture(VkRtPreparation **list,struct VkExec *execution,
    const GfxShader *shader,const RtVertexFetch *fetch);
VkRtPreparation *vk_rt_preparation_retain(VkRtPreparation *list);
void vk_rt_preparation_release(VkRtPreparation *list,uint64_t fence);
int vk_rt_preparation_run(struct VkRtHybrid *pipeline,struct VkExec *execution,
    const VkRtMeshRecord *mesh,const RtSceneChunk *object,const float world[16],
    const float camera[14][4],float opacity,struct VkRtResources *resources,
    VkRtMaterialSnapshot *vertex,VkRtMaterialSnapshot *fragment);
// Resolve a captured fetch against this object's prepared output aliases.
int vk_rt_prepared_fetch(const VkRtPrepared *prepared,const RtVertexFetch *source,RtVertexFetch *resolved);
void vk_rt_prepared_free(VkRtPrepared *prepared);
