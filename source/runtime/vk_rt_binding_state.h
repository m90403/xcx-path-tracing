#pragma once
#include "vk_exec.h"

// Restore bindings only. Resource snapshots taken in a private recipe scope
// still belong to this command buffer: preserve its views, barriers, pass state
// and recorded commands, including a pass ended/reopened by a texture copy.
static inline void vk_rt_binding_restore(VkExec *ex,const VkExec *saved) {
#define RESTORE(field) memcpy(&ex->field,&saved->field,sizeof ex->field)
    RESTORE(native_draw);RESTORE(native_recipe);RESTORE(native_mesh_batch);RESTORE(native_buffer);
    RESTORE(native_preparation);
    RESTORE(native_ubo);RESTORE(native_ssbo);RESTORE(pipe);RESTORE(prog);RESTORE(prog_stages);
    RESTORE(private_ubo);RESTORE(private_ssbo);
    RESTORE(vbuf);RESTORE(ubo);RESTORE(ssbo);RESTORE(tex);RESTORE(samp);RESTORE(img);
    RESTORE(st_vmask);RESTORE(st_wmask);RESTORE(st_ref);RESTORE(point_size);
    RESTORE(poly_offset);RESTORE(prim_restart);RESTORE(blend_color);
#undef RESTORE
    ex->dirty=VK_EXEC_DIRTY_ALL;ex->tex_serial++;ex->fb_fs=NULL;
}
