#pragma once
#include "cpu.h"
// Pure state setters only. Apply to caller-owned local storage; never invoke
// a command, object-lifetime operation, callback, or backend entry point.
size_t nvn_state_eval_bytes(const char *name);
int nvn_state_eval_apply(const char *name,const Cpu *input,void *state);
