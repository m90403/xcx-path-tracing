#pragma once
#include "rt_native_eval.h"
#include "nvn_obj.h"
#include "rt_native_buffer.h"

typedef struct RtNativeBindings RtNativeBindings;
typedef const char *(*RtNativeBindingName)(void *user,uint64_t function);
typedef int (*RtNativeBindingReference)(void *user,uint64_t owner,unsigned rings,uint64_t address,uint64_t bytes,RtNativeBufferRef *out);
RtNativeBindings *rt_native_bindings_create(RtNativeEvalRead read,RtNativeBindingName name,void *user);
void rt_native_bindings_destroy(RtNativeBindings *bindings);
void rt_native_bindings_set_reference(RtNativeBindings *bindings,RtNativeBindingReference reference);
typedef struct { uint64_t address;const void *data;size_t bytes; } RtNativeBindingPatch;
// Borrowed until capture returns. Applied only to the private memory image.
void rt_native_bindings_set_patches(RtNativeBindings *bindings,const RtNativeBindingPatch *patches,size_t count);
// A transaction: failures discard every emitted command. Original memory and
// input CPU are read-only. The resulting records contain no raster execution.
int rt_native_bindings_capture(RtNativeBindings *bindings,const Cpu *input,uint64_t function,
                              uint64_t context,uint64_t vertex_object);
typedef struct { const Cpu *input; uint64_t function; } RtNativeBindingStep;
// Several original setup functions may precede a draw. They share one private
// memory transaction; a failure in any step discards the complete recipe.
int rt_native_bindings_capture_steps(RtNativeBindings *bindings,const RtNativeBindingStep *steps,size_t count,
                                    uint64_t context,uint64_t vertex_object);
const void *rt_native_bindings_commands(const RtNativeBindings *bindings,size_t *bytes);
uint64_t rt_native_bindings_fault(const RtNativeBindings *bindings);
