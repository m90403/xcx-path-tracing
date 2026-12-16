#pragma once
#include "cpu.h"
typedef struct RtNativeEval RtNativeEval;
int rt_native_eval_available(void);
#define RT_NATIVE_EVAL_BUFFER_EVENT UINT64_MAX
typedef int (*RtNativeEvalRead)(void *user,uint64_t address,void *data,size_t bytes);
// Call interception: positive = handled, zero = original isolated function,
// negative = abort this evaluation without publishing its output.
typedef int (*RtNativeEvalCall)(void *user,RtNativeEval *evaluation,Cpu *cpu,uint64_t function);
RtNativeEval *rt_native_eval_create(RtNativeEvalRead read,RtNativeEvalCall call,void *user);
void rt_native_eval_destroy(RtNativeEval *evaluation);
// Reads and writes use private copy-on-write pages. The source reader is never
// called for a write, and original CPU state is not passed to any native code.
int rt_native_eval_read(RtNativeEval *evaluation,uint64_t address,void *data,size_t bytes);
int rt_native_eval_write(RtNativeEval *evaluation,uint64_t address,const void *data,size_t bytes);
// Whether a range differs from the bytes originally read into this evaluation.
// Untouched pages need not be read (including GPU-only address ranges).
int rt_native_eval_modified(const RtNativeEval *evaluation,uint64_t address,uint64_t bytes);
int rt_native_eval_run(RtNativeEval *evaluation,const Cpu *input,uint64_t function,Cpu *output);
uint64_t rt_native_eval_fault(const RtNativeEval *evaluation);
