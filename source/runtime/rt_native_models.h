#pragma once
#include <stdint.h>
// Original prop -> highest resident direct model. UINT32_MAX marks no direct
// model, including native hierarchy nodes handled by a separate traversal.
// Returned table is caller-owned. No camera distance or frustum test is used.
uint32_t *rt_native_prop_models(uint64_t owner,uint32_t *count);
uint32_t *rt_native_prop_flags(uint64_t owner,const uint32_t *models,uint32_t count);
uint16_t *rt_native_prop_auxiliary(uint64_t owner,const uint32_t *models,uint32_t count);
