#pragma once
#include "rt_native_eval.h"

// Evaluate the original per-instance parameter producer in private memory.
// output contains one native 16-byte parameter record per model channel.
// Original CPU, instance links, upload pools and renderer state remain intact.
int rt_prop_auxiliary_evaluate(const Cpu *cpu,RtNativeEvalRead read,void *user,
    uint64_t context,uint64_t engine,uint64_t model,uint64_t instance,unsigned flags,
    void *output,size_t output_bytes,uint32_t *channels,uint64_t *fault);
