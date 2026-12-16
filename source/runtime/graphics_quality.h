#pragma once
#include "cpu.h"
#include "rt_native_draw.h"
#include "rt_native_buffer.h"

// Restart-only, opt-in controls. The normal renderer remains the default.
enum { QUALITY_PROP_DISTANCE, QUALITY_PROP_LOD, QUALITY_MAP_STREAM,
       QUALITY_TEXTURE_MIPS, QUALITY_TEXTURE_ANISO, QUALITY_RT_DISTANCE,
       QUALITY_POPULATION_DISTANCE, QUALITY_SETTING_COUNT };
float rt_quality_value(unsigned setting);
int rt_quality_unlimited(unsigned setting);
int rt_quality_first_resident(uint64_t owner, uint64_t record);
void rt_quality_prop_range(Cpu *c, unsigned reg);
void rt_quality_map_stream(Cpu *c, int paired);
float rt_quality_ray_distance(void);
void rt_quality_population_range(Cpu *c, unsigned reg, int squared, int vehicle_only, unsigned site);

void rt_quality_traffic_projection(Cpu *c);
void rt_quality_boot_observe(Cpu *c,unsigned event);
int rt_quality_boot_defer(const Cpu *c);
void rt_scene_native(Cpu *c,int event);
void rt_terrain_native(Cpu *c,int event);
void rt_native_light_observe(Cpu *c,int event);
