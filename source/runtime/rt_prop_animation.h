#pragma once
#include <stdint.h>
#include <stddef.h>
struct Cpu;
typedef struct RtPropAnimation RtPropAnimation;
// Copy a native animation's nodes, curves and palette map. The result owns all
// data read by the original evaluator and survives native streaming changes.
RtPropAnimation *rt_prop_animation_copy(uint64_t engine,uint32_t model);
void rt_prop_animation_free(RtPropAnimation *animation);
size_t rt_prop_animation_bytes(const RtPropAnimation *animation);
// Calls the original pure pose evaluator with private CPU, stack, scratch and
// immutable animation data. Output is the native 16-byte header plus palette.
int rt_prop_animation_evaluate(const RtPropAnimation *animation,const struct Cpu *cpu,
    float time,void *output,size_t bytes);
