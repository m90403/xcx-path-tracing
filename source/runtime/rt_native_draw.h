#pragma once
#include <stdint.h>
typedef struct {
    uint64_t owner,generation,engine,vertex_object;
    uint32_t group,model,mesh,material,instance_offset,instances,pass,valid;
    uint32_t model_flags,kind;
    uint64_t transform_buffer; // native object constant-buffer owner, zero if not established
    uint64_t animation_buffer,animation_offset; // native prop palette slice
    uint64_t auxiliary_buffer,auxiliary_offset; // native per-instance parameter slice
    uint32_t auxiliary_channel,reserved;
} RtNativeDraw;
enum { RT_NATIVE_DRAW_PROP=0,RT_NATIVE_DRAW_TERRAIN=1,RT_NATIVE_DRAW_OBJECT=2 };
struct Cpu;
// Scope around the original prop mesh submission, not a renderer draw number.
// Only copies native identities; never changes the game or its draw selection.
void rt_native_draw_begin(struct Cpu *cpu,int alternate);
void rt_native_draw_terrain(struct Cpu *cpu);
void rt_native_draw_object(struct Cpu *cpu);
void rt_native_object_lifetime(struct Cpu *cpu,int initialized);
void rt_native_object_update(struct Cpu *cpu);
void rt_native_draw_end(void);
const RtNativeDraw *rt_native_draw_current(void);
const struct Cpu *rt_native_draw_input(void);
_Static_assert(sizeof(RtNativeDraw)==120,"native draw identity ABI");
