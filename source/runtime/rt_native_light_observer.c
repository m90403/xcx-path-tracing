#include "graphics_quality.h"
#include "rt_scene_state.h"
#include "rt_native_lights.h"
#include "cfg.h"
#include "host.h"
#include "platform/platform.h"
#include <fenv.h>

static int read_at(uint64_t address,void *out,size_t bytes) {
    return address>=0x10000 && address<RT_ADDRESS_LIMIT && bytes<=RT_ADDRESS_LIMIT-address && plat_mem_read(address,out,bytes);
}
void rt_native_light_observe(Cpu *c,int event) {
    if (!c || !cfg_bool("XCX_RT_HYBRID")) return;
    uint64_t manager=c->x[0];
    if (event==4) { rt_scene_lights_forget(manager);return; }
    if (event==3) { rt_scene_lights_remove(manager);return; }
    uint32_t view=0;
    if (!read_at(manager+0x3c,&view,4)) return;
    fenv_t environment;fegetenv(&environment);
    if (!event) {
        uint64_t renderer=0,active=0,camera=0;float matrix[16]={0};
        if (read_at(manager,&renderer,8) && read_at(renderer+0x4f8,&active,8) &&
            read_at(active+0x10,&camera,8) && read_at(camera+0x40,matrix,sizeof matrix))
            rt_scene_lights_begin(manager,view,matrix);
        else rt_scene_lights_begin(manager,view,NULL);
    } else {
        float record[0xd4/4];RtHybridLight light;size_t bytes=event==2?0xd4:0xb0;
        int ok=read_at(c->x[1],record,bytes) && rt_native_light_world(record,bytes,event==2,&light);
        rt_scene_light_publish(manager,view,c->x[1],ok?&light:NULL);
    }
    fesetenv(&environment);
}
