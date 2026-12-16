"""Opt-in graphics hooks for the privately inspected DE 2.0.0 renderer.

Every branch replacement retains exactly the original two successors, so the
register planner's control-flow graph remains valid. No frustum, residency,
array-count, allocation or queue-capacity condition is overridden.
"""
BUILD_ID = 'ec4ed46bbc4a9ebbe7ce0af7a4a8ebbc09e5724a'
BASE = 0x7000000000

# offset: (instruction, condition control, force taken when enabled)
BRANCHES = {
    0x9fa490: (0x5400014d, 'QUALITY_PROP_DISTANCE', True),
    0x9fa4b4: (0x540005ac, 'QUALITY_PROP_DISTANCE', False),
    0x9a1a14: (0x5400014d, 'QUALITY_PROP_DISTANCE', True),
    0x9a1a38: (0x540003ac, 'QUALITY_PROP_DISTANCE', False),
    # Map material/vertex request traversal: only radial distance rejection.
    0x9f3b48: (0x5400134c, 'QUALITY_MAP_STREAM', False),
    0x9f3c74: (0x5400046a, 'QUALITY_MAP_STREAM', True),
    # Alternate pass chooses last LOD in context 2. Use the detailed model only
    # when the original stream-residency bit says it is available.
    0x9fb23c: (0x540000a1, 'rt_quality_first_resident(c->x[21], c->x[25])', True),
    0x9a3614: (0x540000c1, 'QUALITY_PROP_LOD', True),
}
CALLS = {
    # Read-only lifecycle trace for the null command-manager startup failure.
    0x287eb0: (0xd10703ff, 'rt_quality_boot_observe(c, 1);'),
    0x28ac40: (0xd101c3ff, 'rt_quality_boot_observe(c, 0); if (rt_quality_boot_defer(c)) return;'),
    0x28d708: (0xb000cd88, 'rt_quality_boot_observe(c, 2);'),
    0x28d66c: (0xa9be7bfd, 'rt_quality_boot_observe(c, 3);'),
    0x28d6c0: (0xa9be7bfd, 'rt_quality_boot_observe(c, 4);'),
    0x28d728: (0xd000f228, 'rt_quality_boot_observe(c, 5);'),
    # Collect original local lights before screen-tile clipping. Observers only.
    0xa0b020: (0xf900141f, 'rt_native_light_observe(c, 4);'),
    0xa0b2f4: (0xa9be7bfd, 'rt_native_light_observe(c, 4);'),
    0xa0b3e8: (0xa9bc7bfd, 'rt_native_light_observe(c, 0);'),
    0xa0b630: (0xb9402008, 'rt_native_light_observe(c, 1);'),
    0xa0bab0: (0xb9402008, 'rt_native_light_observe(c, 2);'),
    0xa0b624: (0xb900201f, 'rt_native_light_observe(c, 3);'),
    # Native buffer lifetimes and logical bindings, without changing native state.
    0x95cab0: (0x528000a8, 'rt_native_buffer_invalidate(c);'),
    0x95cac8: (0xa9be7bfd, 'rt_native_buffer_invalidate(c);'),
    0x95caf0: (0xa9be7bfd, 'rt_native_buffer_invalidate(c);'),
    0x95cb18: (0xa9bd7bfd, 'rt_native_buffer_invalidate(c);'),
    0x95cb98: (0xa9bc7bfd, 'rt_native_buffer_invalidate(c);'),
    0x95cc28: (0xa9be7bfd, 'rt_native_buffer_invalidate(c);'),
    0x95cc5c: (0xa9bc7bfd, 'rt_native_buffer_invalidate(c);'),
    0x95d0e4: (0x528000a8, 'rt_native_buffer_invalidate(c);'),
    0x95d0f8: (0xa9be7bfd, 'rt_native_buffer_invalidate(c);'),
    0x95d120: (0xa9be7bfd, 'rt_native_buffer_invalidate(c);'),
    0x95d148: (0xa9bd7bfd, 'rt_native_buffer_invalidate(c);'),
    0x95d1b0: (0xa9bc7bfd, 'rt_native_buffer_invalidate(c);'),
    0x95d224: (0xa9be7bfd, 'rt_native_buffer_invalidate(c);'),
    0x95d258: (0xa9bd7bfd, 'rt_native_buffer_invalidate(c);'),
    0x95cd50: (0xa9bb7bfd, 'rt_native_buffer_begin(c, 2);'),
    0x95ce30: (0xa9bb7bfd, 'rt_native_buffer_begin(c, 2);'),
    0x95cf10: (0xa9bb7bfd, 'rt_native_buffer_begin(c, 2);'),
    0x95d000: (0xa9bb7bfd, 'rt_native_buffer_begin(c, 2);'),
    0x95d2f0: (0xa9bb7bfd, 'rt_native_buffer_begin(c, 1);'),
    0x95d3c0: (0xa9bb7bfd, 'rt_native_buffer_begin(c, 1);'),
    0x95d490: (0xa9bb7bfd, 'rt_native_buffer_begin(c, 1);'),
    0x95ce10: (0xa9444ff4, 'rt_native_buffer_end();'),
    0x95cef0: (0xa9444ff4, 'rt_native_buffer_end();'),
    0x95cfdc: (0xa9444ff4, 'rt_native_buffer_end();'),
    0x95d0cc: (0xa9444ff4, 'rt_native_buffer_end();'),
    0x95d3a0: (0xa9444ff4, 'rt_native_buffer_end();'),
    0x95d470: (0xa9444ff4, 'rt_native_buffer_end();'),
    0x95d54c: (0xa9444ff4, 'rt_native_buffer_end();'),
    0x9adb00: (0x97ff85b0, 'rt_native_draw_begin(c, 0);'),
    0x9adb04: (0x91010318, 'rt_native_draw_end();'),
    0x9adcd8: (0x97ff853a, 'rt_native_draw_begin(c, 1);'),
    0x9adcdc: (0x17ffffe5, 'rt_native_draw_end();'),
    # Native render-object lifetime and mesh identity, independent of culling.
    0x99b5b8: (0xa9bb7bfd, 'rt_native_object_lifetime(c, 0);'),
    0x99b794: (0xf9400bf9, 'rt_native_object_lifetime(c, 1);'),
    0x99b7ac: (0xa9444ff4, 'rt_native_object_lifetime(c, 1);'),
    0x99c40c: (0xa9be7bfd, 'rt_native_object_lifetime(c, 0);'),
    0x98ea30: (0xd10203ff, 'rt_native_draw_object(c);'),
    0x98ee54: (0xd65f03c0, 'rt_native_draw_end();'),
    0x99cc8c: (0xfd400be8, 'rt_native_object_update(c);'),
    0x99cd48: (0xfd400be8, 'rt_native_object_update(c);'),
    0x99cda8: (0xfd400be8, 'rt_native_object_update(c);'),
    # The alternate update completes resource/pose reset before restoring x19.
    0x99ce10: (0xf9400bf3, 'rt_native_object_update(c);'),
    # Terrain submissions after native material and resident vertex selection.
    0x9ab82c: (0x97ff8c70, 'rt_native_draw_terrain(c);'),
    0x9ab830: (0x79400b28, 'rt_native_draw_end();'),
    0x9ab870: (0x97ff8c5f, 'rt_native_draw_terrain(c);'),
    0x9ab874: (0x79400a68, 'rt_native_draw_end();'),
    0x9ab934: (0x97ff8c2e, 'rt_native_draw_terrain(c);'),
    0x9ab938: (0x79400b28, 'rt_native_draw_end();'),
    0x9ab970: (0x97ff8c1f, 'rt_native_draw_terrain(c);'),
    0x9ab974: (0x79400a68, 'rt_native_draw_end();'),
    0x9abad4: (0x97ff8bc6, 'rt_native_draw_terrain(c);'),
    0x9abad8: (0x79400b28, 'rt_native_draw_end();'),
    0x9abb10: (0x97ff8bb7, 'rt_native_draw_terrain(c);'),
    0x9abb14: (0x79400a68, 'rt_native_draw_end();'),
    0x9abbd8: (0x97ff8b85, 'rt_native_draw_terrain(c);'),
    0x9abbdc: (0x79400b28, 'rt_native_draw_end();'),
    0x9abc14: (0x97ff8b76, 'rt_native_draw_terrain(c);'),
    0x9abc18: (0x79400a68, 'rt_native_draw_end();'),
    # Terrain has separate owners and 24-byte resident vertex groups. Observe
    # every completed update, including its early exits, before restoring x19.
    0x9f1d2c: (0xb900101f, 'rt_terrain_native(c, 0);'),
    0x9f1da0: (0xa9bd7bfd, 'rt_terrain_native(c, 0);'),
    0x9f1e90: (0xa9bc7bfd, 'rt_terrain_native(c, 0);'),
    0x9f31b8: (0xa9464ff4, 'rt_terrain_native(c, 1);'),
    # Read-only scene observer: constructor reset, destruction, completed setup,
    # and map-part selection before native frustum/distance traversal.
    0x9f68dc: (0xb900101f, 'rt_scene_native(c, 3);'),
    0x9f6960: (0xa9bd7bfd, 'rt_scene_native(c, 1);'),
    0x9f7258: (0xf94013fb, 'rt_scene_native(c, 0);'),
    0x9f7fdc: (0xf9400e68, 'rt_scene_native(c, 2);'),
    0x99d808: (0x6f00e401, 'rt_quality_traffic_projection(c);'),
    # Population thresholds: vehicle subclass only in shared evaluators,
    # pedestrian groups and named NPCs at their dedicated evaluators.
    0x38bdb0: (0x910023e8, 'rt_quality_population_range(c, 8, 1, 1, 0);'),
    0x38beb4: (0x910023e8, 'rt_quality_population_range(c, 8, 1, 1, 1);'),
    0x38c33c: (0x910033e8, 'rt_quality_population_range(c, 8, 1, 1, 2);'),
    0x3982e8: (0x1e202020, 'rt_quality_population_range(c, 0, 0, 0, 3);'),
    0x39774c: (0x1e202020, 'rt_quality_population_range(c, 0, 0, 0, 4);'),
    0x3977a0: (0xf9403e68, 'rt_quality_population_range(c, 8, 1, 0, 5);'),
    0x39a5c8: (0x1e212000, 'rt_quality_population_range(c, 1, 1, 0, 6);'),
    0x39ab7c: (0x1e222000, 'rt_quality_population_range(c, 2, 1, 0, 7); rt_quality_population_range(c, 3, 0, 0, 8);'),
    0x9a2db4: (0x97ff33f0, 'rt_quality_prop_range(c, 9);'),
    0x9a39f8: (0x1e210821, 'rt_quality_prop_range(c, 1);'),
    # After native enter/leave margins, before each stream-selection loop.
    0x9f5138: (0x14000027, 'rt_quality_map_stream(c, 0);'),
    0x9f5190: (0x140000c9, 'rt_quality_map_stream(c, 1);'),
}

def site(mod, address, table):
    if mod.name != 'main' or mod.nso.build_id != BUILD_ID:
        return None
    found = table.get(address - BASE)
    if found and mod.word(address) != found[0]:
        raise ValueError(f'Graphics quality instruction mismatch at {address:#x}')
    return found
