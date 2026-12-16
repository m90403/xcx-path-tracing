#pragma once
#include "cpu.h"
// Read-only observation of the original prop LOD selector.
void rt_nla_lod_observe(Cpu *cpu, int selected);

void rt_nla_lod_range(Cpu *cpu, int secondary);
