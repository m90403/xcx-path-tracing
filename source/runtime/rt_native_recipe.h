#pragma once
#include "rt_native_draw.h"
// Shared producer/replay progress for private material discovery. Pending
// records retry when translation has not completed. Successful captures refresh
// on the producer's existing discovery budget; zero interval means capture once.
// A failed refresh never removes the previous renderer-owned material snapshot.
int rt_native_recipe_claim(const RtNativeDraw *identity,uint64_t frame,uint32_t refresh_frames);
void rt_native_recipe_finish(const RtNativeDraw *identity,int ready);
void rt_native_recipe_forget(uint64_t owner,uint64_t generation);
