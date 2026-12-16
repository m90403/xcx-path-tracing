// Returns the name of an extension, as an index into kStrings
IndexRange ExtensionToIndexRange(Extension extension) {
  switch(extension) {
    case Extension::kSPV_ALTERA_arbitrary_precision_fixed_point: return IR(0, 43);
    case Extension::kSPV_ALTERA_arbitrary_precision_floating_point: return IR(43, 46);
    case Extension::kSPV_ALTERA_arbitrary_precision_integers: return IR(89, 40);
    case Extension::kSPV_ALTERA_blocking_pipes: return IR(129, 26);
    case Extension::kSPV_ALTERA_fpga_argument_interfaces: return IR(155, 36);
    case Extension::kSPV_ALTERA_fpga_buffer_location: return IR(191, 32);
    case Extension::kSPV_ALTERA_fpga_cluster_attributes: return IR(223, 35);
    case Extension::kSPV_ALTERA_fpga_dsp_control: return IR(258, 28);
    case Extension::kSPV_ALTERA_fpga_invocation_pipelining_attributes: return IR(286, 49);
    case Extension::kSPV_ALTERA_fpga_latency_control: return IR(335, 32);
    case Extension::kSPV_ALTERA_fpga_loop_controls: return IR(367, 30);
    case Extension::kSPV_ALTERA_fpga_memory_accesses: return IR(397, 32);
    case Extension::kSPV_ALTERA_fpga_memory_attributes: return IR(429, 34);
    case Extension::kSPV_ALTERA_fpga_reg: return IR(463, 20);
    case Extension::kSPV_ALTERA_global_variable_fpga_decorations: return IR(483, 44);
    case Extension::kSPV_ALTERA_io_pipes: return IR(527, 20);
    case Extension::kSPV_ALTERA_loop_fuse: return IR(547, 21);
    case Extension::kSPV_ALTERA_runtime_aligned: return IR(568, 27);
    case Extension::kSPV_ALTERA_task_sequence: return IR(595, 25);
    case Extension::kSPV_ALTERA_usm_storage_classes: return IR(620, 31);
    case Extension::kSPV_AMDX_multi_level_acceleration_structure: return IR(651, 44);
    case Extension::kSPV_AMDX_shader_enqueue: return IR(695, 24);
    case Extension::kSPV_AMD_gcn_shader: return IR(719, 19);
    case Extension::kSPV_AMD_gpu_shader_half_float: return IR(738, 30);
    case Extension::kSPV_AMD_gpu_shader_half_float_fetch: return IR(768, 36);
    case Extension::kSPV_AMD_gpu_shader_int16: return IR(804, 25);
    case Extension::kSPV_AMD_shader_ballot: return IR(829, 22);
    case Extension::kSPV_AMD_shader_early_and_late_fragment_tests: return IR(851, 45);
    case Extension::kSPV_AMD_shader_explicit_vertex_parameter: return IR(896, 41);
    case Extension::kSPV_AMD_shader_fragment_mask: return IR(937, 29);
    case Extension::kSPV_AMD_shader_image_load_store_lod: return IR(966, 36);
    case Extension::kSPV_AMD_shader_trinary_minmax: return IR(1002, 30);
    case Extension::kSPV_AMD_texture_gather_bias_lod: return IR(1032, 32);
    case Extension::kSPV_AMD_weak_linkage: return IR(1064, 21);
    case Extension::kSPV_ARM_cooperative_matrix_layouts: return IR(1085, 35);
    case Extension::kSPV_ARM_core_builtins: return IR(1120, 22);
    case Extension::kSPV_ARM_graph: return IR(1142, 14);
    case Extension::kSPV_ARM_tensors: return IR(1156, 16);
    case Extension::kSPV_EXT_arithmetic_fence: return IR(1172, 25);
    case Extension::kSPV_EXT_bfloat16_arithmetic: return IR(1197, 28);
    case Extension::kSPV_EXT_cooperative_matrix_maintenance1: return IR(1225, 40);
    case Extension::kSPV_EXT_demote_to_helper_invocation: return IR(1265, 36);
    case Extension::kSPV_EXT_descriptor_heap: return IR(1301, 24);
    case Extension::kSPV_EXT_descriptor_indexing: return IR(1325, 28);
    case Extension::kSPV_EXT_float8: return IR(1353, 15);
    case Extension::kSPV_EXT_fragment_fully_covered: return IR(1368, 31);
    case Extension::kSPV_EXT_fragment_invocation_density: return IR(1399, 36);
    case Extension::kSPV_EXT_fragment_shader_interlock: return IR(1435, 34);
    case Extension::kSPV_EXT_long_vector: return IR(1469, 20);
    case Extension::kSPV_EXT_mesh_shader: return IR(1489, 20);
    case Extension::kSPV_EXT_ocp_microscaling_types: return IR(1509, 31);
    case Extension::kSPV_EXT_opacity_micromap: return IR(1540, 25);
    case Extension::kSPV_EXT_optnone: return IR(1565, 16);
    case Extension::kSPV_EXT_physical_storage_buffer: return IR(1581, 32);
    case Extension::kSPV_EXT_relaxed_printf_string_address_space: return IR(1613, 44);
    case Extension::kSPV_EXT_replicated_composites: return IR(1657, 30);
    case Extension::kSPV_EXT_shader_64bit_indexing: return IR(1687, 30);
    case Extension::kSPV_EXT_shader_atomic_float16_add: return IR(1717, 34);
    case Extension::kSPV_EXT_shader_atomic_float_add: return IR(1751, 32);
    case Extension::kSPV_EXT_shader_atomic_float_min_max: return IR(1783, 36);
    case Extension::kSPV_EXT_shader_image_int64: return IR(1819, 27);
    case Extension::kSPV_EXT_shader_invocation_reorder: return IR(1846, 34);
    case Extension::kSPV_EXT_shader_stencil_export: return IR(1880, 30);
    case Extension::kSPV_EXT_shader_subgroup_partitioned: return IR(1910, 36);
    case Extension::kSPV_EXT_shader_tile_image: return IR(1946, 26);
    case Extension::kSPV_EXT_shader_viewport_index_layer: return IR(1972, 36);
    case Extension::kSPV_EXT_split_barrier: return IR(2008, 22);
    case Extension::kSPV_GOOGLE_decorate_string: return IR(2030, 27);
    case Extension::kSPV_GOOGLE_hlsl_functionality1: return IR(2057, 31);
    case Extension::kSPV_GOOGLE_user_type: return IR(2088, 21);
    case Extension::kSPV_INTEL_16bit_atomics: return IR(2109, 24);
    case Extension::kSPV_INTEL_2d_block_io: return IR(2133, 22);
    case Extension::kSPV_INTEL_arbitrary_precision_fixed_point: return IR(2155, 42);
    case Extension::kSPV_INTEL_arbitrary_precision_floating_point: return IR(2197, 45);
    case Extension::kSPV_INTEL_arbitrary_precision_integers: return IR(2242, 39);
    case Extension::kSPV_INTEL_bfloat16_conversion: return IR(2281, 30);
    case Extension::kSPV_INTEL_bindless_images: return IR(2311, 26);
    case Extension::kSPV_INTEL_blocking_pipes: return IR(2337, 25);
    case Extension::kSPV_INTEL_cache_controls: return IR(2362, 25);
    case Extension::kSPV_INTEL_debug_module: return IR(2387, 23);
    case Extension::kSPV_INTEL_device_barrier: return IR(2410, 25);
    case Extension::kSPV_INTEL_device_side_avc_motion_estimation: return IR(2435, 44);
    case Extension::kSPV_INTEL_float_controls2: return IR(2479, 26);
    case Extension::kSPV_INTEL_fp_conversions: return IR(2505, 25);
    case Extension::kSPV_INTEL_fp_fast_math_mode: return IR(2530, 28);
    case Extension::kSPV_INTEL_fp_max_error: return IR(2558, 23);
    case Extension::kSPV_INTEL_fpga_argument_interfaces: return IR(2581, 35);
    case Extension::kSPV_INTEL_fpga_buffer_location: return IR(2616, 31);
    case Extension::kSPV_INTEL_fpga_cluster_attributes: return IR(2647, 34);
    case Extension::kSPV_INTEL_fpga_dsp_control: return IR(2681, 27);
    case Extension::kSPV_INTEL_fpga_invocation_pipelining_attributes: return IR(2708, 48);
    case Extension::kSPV_INTEL_fpga_latency_control: return IR(2756, 31);
    case Extension::kSPV_INTEL_fpga_loop_controls: return IR(2787, 29);
    case Extension::kSPV_INTEL_fpga_memory_accesses: return IR(2816, 31);
    case Extension::kSPV_INTEL_fpga_memory_attributes: return IR(2847, 33);
    case Extension::kSPV_INTEL_fpga_reg: return IR(2880, 19);
    case Extension::kSPV_INTEL_function_pointers: return IR(2899, 28);
    case Extension::kSPV_INTEL_function_variants: return IR(2927, 28);
    case Extension::kSPV_INTEL_global_variable_fpga_decorations: return IR(2955, 43);
    case Extension::kSPV_INTEL_global_variable_host_access: return IR(2998, 38);
    case Extension::kSPV_INTEL_inline_assembly: return IR(3036, 26);
    case Extension::kSPV_INTEL_int4: return IR(3062, 15);
    case Extension::kSPV_INTEL_io_pipes: return IR(3077, 19);
    case Extension::kSPV_INTEL_kernel_attributes: return IR(3096, 28);
    case Extension::kSPV_INTEL_long_composites: return IR(3124, 26);
    case Extension::kSPV_INTEL_loop_fuse: return IR(3150, 20);
    case Extension::kSPV_INTEL_masked_gather_scatter: return IR(3170, 32);
    case Extension::kSPV_INTEL_maximum_registers: return IR(3202, 28);
    case Extension::kSPV_INTEL_media_block_io: return IR(3230, 25);
    case Extension::kSPV_INTEL_memory_access_aliasing: return IR(3255, 33);
    case Extension::kSPV_INTEL_optnone: return IR(3288, 18);
    case Extension::kSPV_INTEL_pause: return IR(3306, 16);
    case Extension::kSPV_INTEL_predicated_io: return IR(3322, 24);
    case Extension::kSPV_INTEL_rounded_divide_sqrt: return IR(3346, 30);
    case Extension::kSPV_INTEL_runtime_aligned: return IR(3376, 26);
    case Extension::kSPV_INTEL_shader_integer_functions2: return IR(3402, 36);
    case Extension::kSPV_INTEL_split_barrier: return IR(3438, 24);
    case Extension::kSPV_INTEL_subgroup_bitcast_shuffle: return IR(3462, 35);
    case Extension::kSPV_INTEL_subgroup_buffer_prefetch: return IR(3497, 35);
    case Extension::kSPV_INTEL_subgroup_matrix_multiply_accumulate: return IR(3532, 46);
    case Extension::kSPV_INTEL_subgroup_matrix_multiply_accumulate_float4: return IR(3578, 53);
    case Extension::kSPV_INTEL_subgroup_matrix_multiply_accumulate_float8: return IR(3631, 53);
    case Extension::kSPV_INTEL_subgroups: return IR(3684, 20);
    case Extension::kSPV_INTEL_task_sequence: return IR(3704, 24);
    case Extension::kSPV_INTEL_tensor_float32_conversion: return IR(3728, 36);
    case Extension::kSPV_INTEL_ternary_bitwise_function: return IR(3764, 35);
    case Extension::kSPV_INTEL_unstructured_loop_controls: return IR(3799, 37);
    case Extension::kSPV_INTEL_usm_storage_classes: return IR(3836, 30);
    case Extension::kSPV_INTEL_variable_length_array: return IR(3866, 32);
    case Extension::kSPV_INTEL_vector_compute: return IR(3898, 25);
    case Extension::kSPV_KHR_16bit_storage: return IR(3923, 22);
    case Extension::kSPV_KHR_8bit_storage: return IR(3945, 21);
    case Extension::kSPV_KHR_abort: return IR(3966, 14);
    case Extension::kSPV_KHR_bfloat16: return IR(3980, 17);
    case Extension::kSPV_KHR_bit_instructions: return IR(3997, 25);
    case Extension::kSPV_KHR_compute_shader_derivatives: return IR(4022, 35);
    case Extension::kSPV_KHR_constant_data: return IR(4057, 22);
    case Extension::kSPV_KHR_cooperative_matrix: return IR(4079, 27);
    case Extension::kSPV_KHR_device_group: return IR(4106, 21);
    case Extension::kSPV_KHR_expect_assume: return IR(4127, 22);
    case Extension::kSPV_KHR_float_controls: return IR(4149, 23);
    case Extension::kSPV_KHR_float_controls2: return IR(4172, 24);
    case Extension::kSPV_KHR_fma: return IR(4196, 12);
    case Extension::kSPV_KHR_fragment_shader_barycentric: return IR(4208, 36);
    case Extension::kSPV_KHR_fragment_shading_rate: return IR(4244, 30);
    case Extension::kSPV_KHR_integer_dot_product: return IR(4274, 28);
    case Extension::kSPV_KHR_linkonce_odr: return IR(4302, 21);
    case Extension::kSPV_KHR_maximal_reconvergence: return IR(4323, 30);
    case Extension::kSPV_KHR_multiview: return IR(4353, 18);
    case Extension::kSPV_KHR_no_integer_wrap_decoration: return IR(4371, 35);
    case Extension::kSPV_KHR_non_semantic_info: return IR(4406, 26);
    case Extension::kSPV_KHR_opacity_micromap: return IR(4432, 25);
    case Extension::kSPV_KHR_physical_storage_buffer: return IR(4457, 32);
    case Extension::kSPV_KHR_poison_freeze: return IR(4489, 22);
    case Extension::kSPV_KHR_post_depth_coverage: return IR(4511, 28);
    case Extension::kSPV_KHR_quad_control: return IR(4539, 21);
    case Extension::kSPV_KHR_ray_cull_mask: return IR(4560, 22);
    case Extension::kSPV_KHR_ray_query: return IR(4582, 18);
    case Extension::kSPV_KHR_ray_tracing: return IR(4600, 20);
    case Extension::kSPV_KHR_ray_tracing_position_fetch: return IR(4620, 35);
    case Extension::kSPV_KHR_relaxed_extended_instruction: return IR(4655, 37);
    case Extension::kSPV_KHR_shader_atomic_counter_ops: return IR(4692, 34);
    case Extension::kSPV_KHR_shader_ballot: return IR(4726, 22);
    case Extension::kSPV_KHR_shader_clock: return IR(4748, 21);
    case Extension::kSPV_KHR_shader_draw_parameters: return IR(4769, 31);
    case Extension::kSPV_KHR_storage_buffer_storage_class: return IR(4800, 37);
    case Extension::kSPV_KHR_subgroup_rotate: return IR(4837, 24);
    case Extension::kSPV_KHR_subgroup_uniform_control_flow: return IR(4861, 38);
    case Extension::kSPV_KHR_subgroup_vote: return IR(4899, 22);
    case Extension::kSPV_KHR_terminate_invocation: return IR(4921, 29);
    case Extension::kSPV_KHR_uniform_group_instructions: return IR(4950, 35);
    case Extension::kSPV_KHR_untyped_pointers: return IR(4985, 25);
    case Extension::kSPV_KHR_variable_pointers: return IR(5010, 26);
    case Extension::kSPV_KHR_vulkan_memory_model: return IR(5036, 28);
    case Extension::kSPV_KHR_workgroup_memory_explicit_layout: return IR(5064, 41);
    case Extension::kSPV_NVX_multiview_per_view_attributes: return IR(5105, 38);
    case Extension::kSPV_NV_bindless_texture: return IR(5143, 24);
    case Extension::kSPV_NV_cluster_acceleration_structure: return IR(5167, 38);
    case Extension::kSPV_NV_compute_shader_derivatives: return IR(5205, 34);
    case Extension::kSPV_NV_cooperative_matrix: return IR(5239, 26);
    case Extension::kSPV_NV_cooperative_matrix2: return IR(5265, 27);
    case Extension::kSPV_NV_cooperative_matrix_decode_vector: return IR(5292, 40);
    case Extension::kSPV_NV_cooperative_vector: return IR(5332, 26);
    case Extension::kSPV_NV_displacement_micromap: return IR(5358, 29);
    case Extension::kSPV_NV_fragment_shader_barycentric: return IR(5387, 35);
    case Extension::kSPV_NV_geometry_shader_passthrough: return IR(5422, 35);
    case Extension::kSPV_NV_linear_swept_spheres: return IR(5457, 28);
    case Extension::kSPV_NV_mesh_shader: return IR(5485, 19);
    case Extension::kSPV_NV_push_constant_bank: return IR(5504, 26);
    case Extension::kSPV_NV_raw_access_chains: return IR(5530, 25);
    case Extension::kSPV_NV_ray_tracing: return IR(5555, 19);
    case Extension::kSPV_NV_ray_tracing_motion_blur: return IR(5574, 31);
    case Extension::kSPV_NV_sample_mask_override_coverage: return IR(5605, 37);
    case Extension::kSPV_NV_shader_atomic_fp16_vector: return IR(5642, 33);
    case Extension::kSPV_NV_shader_image_footprint: return IR(5675, 30);
    case Extension::kSPV_NV_shader_invocation_reorder: return IR(5705, 33);
    case Extension::kSPV_NV_shader_sm_builtins: return IR(5738, 26);
    case Extension::kSPV_NV_shader_subgroup_partitioned: return IR(5764, 35);
    case Extension::kSPV_NV_shading_rate: return IR(5799, 20);
    case Extension::kSPV_NV_stereo_view_rendering: return IR(5819, 29);
    case Extension::kSPV_NV_tensor_addressing: return IR(5848, 25);
    case Extension::kSPV_NV_viewport_array2: return IR(5873, 23);
    case Extension::kSPV_QCOM_bfloat16_muladd: return IR(5896, 25);
    case Extension::kSPV_QCOM_cooperative_matrix_conversion: return IR(5921, 39);
    case Extension::kSPV_QCOM_image_processing: return IR(5960, 26);
    case Extension::kSPV_QCOM_image_processing2: return IR(5986, 27);
    case Extension::kSPV_QCOM_image_processing3: return IR(6013, 27);
    case Extension::kSPV_QCOM_image_vector_read_write: return IR(6040, 33);
    case Extension::kSPV_QCOM_multiple_wait_queues: return IR(6073, 30);
    case Extension::kSPV_QCOM_subgroup_size: return IR(6103, 23);
    case Extension::kSPV_QCOM_tile_shading: return IR(6126, 22);
    case Extension::kSPV_SAMSUNG_intrinsic: return IR(6148, 22);
    case Extension::kSPV_VALIDATOR_ignore_type_decl_unique: return IR(6170, 38);
    case Extension::kSPV_VALVE_mixed_float_dot_product: return IR(6208, 34);
    default: break;
  }
  return {};
}

// Extension names and values, ordered by name
// The fields in order are:
//   name, indexing into kStrings
//   enum value
static const std::array<NameValue,214> kExtensionNames{{
    {IR(0, 43), static_cast<uint32_t>(kSPV_ALTERA_arbitrary_precision_fixed_point)},
    {IR(43, 46), static_cast<uint32_t>(kSPV_ALTERA_arbitrary_precision_floating_point)},
    {IR(89, 40), static_cast<uint32_t>(kSPV_ALTERA_arbitrary_precision_integers)},
    {IR(129, 26), static_cast<uint32_t>(kSPV_ALTERA_blocking_pipes)},
    {IR(155, 36), static_cast<uint32_t>(kSPV_ALTERA_fpga_argument_interfaces)},
    {IR(191, 32), static_cast<uint32_t>(kSPV_ALTERA_fpga_buffer_location)},
    {IR(223, 35), static_cast<uint32_t>(kSPV_ALTERA_fpga_cluster_attributes)},
    {IR(258, 28), static_cast<uint32_t>(kSPV_ALTERA_fpga_dsp_control)},
    {IR(286, 49), static_cast<uint32_t>(kSPV_ALTERA_fpga_invocation_pipelining_attributes)},
    {IR(335, 32), static_cast<uint32_t>(kSPV_ALTERA_fpga_latency_control)},
    {IR(367, 30), static_cast<uint32_t>(kSPV_ALTERA_fpga_loop_controls)},
    {IR(397, 32), static_cast<uint32_t>(kSPV_ALTERA_fpga_memory_accesses)},
    {IR(429, 34), static_cast<uint32_t>(kSPV_ALTERA_fpga_memory_attributes)},
    {IR(463, 20), static_cast<uint32_t>(kSPV_ALTERA_fpga_reg)},
    {IR(483, 44), static_cast<uint32_t>(kSPV_ALTERA_global_variable_fpga_decorations)},
    {IR(527, 20), static_cast<uint32_t>(kSPV_ALTERA_io_pipes)},
    {IR(547, 21), static_cast<uint32_t>(kSPV_ALTERA_loop_fuse)},
    {IR(568, 27), static_cast<uint32_t>(kSPV_ALTERA_runtime_aligned)},
    {IR(595, 25), static_cast<uint32_t>(kSPV_ALTERA_task_sequence)},
    {IR(620, 31), static_cast<uint32_t>(kSPV_ALTERA_usm_storage_classes)},
    {IR(651, 44), static_cast<uint32_t>(kSPV_AMDX_multi_level_acceleration_structure)},
    {IR(695, 24), static_cast<uint32_t>(kSPV_AMDX_shader_enqueue)},
    {IR(719, 19), static_cast<uint32_t>(kSPV_AMD_gcn_shader)},
    {IR(738, 30), static_cast<uint32_t>(kSPV_AMD_gpu_shader_half_float)},
    {IR(768, 36), static_cast<uint32_t>(kSPV_AMD_gpu_shader_half_float_fetch)},
    {IR(804, 25), static_cast<uint32_t>(kSPV_AMD_gpu_shader_int16)},
    {IR(829, 22), static_cast<uint32_t>(kSPV_AMD_shader_ballot)},
    {IR(851, 45), static_cast<uint32_t>(kSPV_AMD_shader_early_and_late_fragment_tests)},
    {IR(896, 41), static_cast<uint32_t>(kSPV_AMD_shader_explicit_vertex_parameter)},
    {IR(937, 29), static_cast<uint32_t>(kSPV_AMD_shader_fragment_mask)},
    {IR(966, 36), static_cast<uint32_t>(kSPV_AMD_shader_image_load_store_lod)},
    {IR(1002, 30), static_cast<uint32_t>(kSPV_AMD_shader_trinary_minmax)},
    {IR(1032, 32), static_cast<uint32_t>(kSPV_AMD_texture_gather_bias_lod)},
    {IR(1064, 21), static_cast<uint32_t>(kSPV_AMD_weak_linkage)},
    {IR(1085, 35), static_cast<uint32_t>(kSPV_ARM_cooperative_matrix_layouts)},
    {IR(1120, 22), static_cast<uint32_t>(kSPV_ARM_core_builtins)},
    {IR(1142, 14), static_cast<uint32_t>(kSPV_ARM_graph)},
    {IR(1156, 16), static_cast<uint32_t>(kSPV_ARM_tensors)},
    {IR(1172, 25), static_cast<uint32_t>(kSPV_EXT_arithmetic_fence)},
    {IR(1197, 28), static_cast<uint32_t>(kSPV_EXT_bfloat16_arithmetic)},
    {IR(1225, 40), static_cast<uint32_t>(kSPV_EXT_cooperative_matrix_maintenance1)},
    {IR(1265, 36), static_cast<uint32_t>(kSPV_EXT_demote_to_helper_invocation)},
    {IR(1301, 24), static_cast<uint32_t>(kSPV_EXT_descriptor_heap)},
    {IR(1325, 28), static_cast<uint32_t>(kSPV_EXT_descriptor_indexing)},
    {IR(1353, 15), static_cast<uint32_t>(kSPV_EXT_float8)},
    {IR(1368, 31), static_cast<uint32_t>(kSPV_EXT_fragment_fully_covered)},
    {IR(1399, 36), static_cast<uint32_t>(kSPV_EXT_fragment_invocation_density)},
    {IR(1435, 34), static_cast<uint32_t>(kSPV_EXT_fragment_shader_interlock)},
    {IR(1469, 20), static_cast<uint32_t>(kSPV_EXT_long_vector)},
    {IR(1489, 20), static_cast<uint32_t>(kSPV_EXT_mesh_shader)},
    {IR(1509, 31), static_cast<uint32_t>(kSPV_EXT_ocp_microscaling_types)},
    {IR(1540, 25), static_cast<uint32_t>(kSPV_EXT_opacity_micromap)},
    {IR(1565, 16), static_cast<uint32_t>(kSPV_EXT_optnone)},
    {IR(1581, 32), static_cast<uint32_t>(kSPV_EXT_physical_storage_buffer)},
    {IR(1613, 44), static_cast<uint32_t>(kSPV_EXT_relaxed_printf_string_address_space)},
    {IR(1657, 30), static_cast<uint32_t>(kSPV_EXT_replicated_composites)},
    {IR(1687, 30), static_cast<uint32_t>(kSPV_EXT_shader_64bit_indexing)},
    {IR(1717, 34), static_cast<uint32_t>(kSPV_EXT_shader_atomic_float16_add)},
    {IR(1751, 32), static_cast<uint32_t>(kSPV_EXT_shader_atomic_float_add)},
    {IR(1783, 36), static_cast<uint32_t>(kSPV_EXT_shader_atomic_float_min_max)},
    {IR(1819, 27), static_cast<uint32_t>(kSPV_EXT_shader_image_int64)},
    {IR(1846, 34), static_cast<uint32_t>(kSPV_EXT_shader_invocation_reorder)},
    {IR(1880, 30), static_cast<uint32_t>(kSPV_EXT_shader_stencil_export)},
    {IR(1910, 36), static_cast<uint32_t>(kSPV_EXT_shader_subgroup_partitioned)},
    {IR(1946, 26), static_cast<uint32_t>(kSPV_EXT_shader_tile_image)},
    {IR(1972, 36), static_cast<uint32_t>(kSPV_EXT_shader_viewport_index_layer)},
    {IR(2008, 22), static_cast<uint32_t>(kSPV_EXT_split_barrier)},
    {IR(2030, 27), static_cast<uint32_t>(kSPV_GOOGLE_decorate_string)},
    {IR(2057, 31), static_cast<uint32_t>(kSPV_GOOGLE_hlsl_functionality1)},
    {IR(2088, 21), static_cast<uint32_t>(kSPV_GOOGLE_user_type)},
    {IR(2109, 24), static_cast<uint32_t>(kSPV_INTEL_16bit_atomics)},
    {IR(2133, 22), static_cast<uint32_t>(kSPV_INTEL_2d_block_io)},
    {IR(2155, 42), static_cast<uint32_t>(kSPV_INTEL_arbitrary_precision_fixed_point)},
    {IR(2197, 45), static_cast<uint32_t>(kSPV_INTEL_arbitrary_precision_floating_point)},
    {IR(2242, 39), static_cast<uint32_t>(kSPV_INTEL_arbitrary_precision_integers)},
    {IR(2281, 30), static_cast<uint32_t>(kSPV_INTEL_bfloat16_conversion)},
    {IR(2311, 26), static_cast<uint32_t>(kSPV_INTEL_bindless_images)},
    {IR(2337, 25), static_cast<uint32_t>(kSPV_INTEL_blocking_pipes)},
    {IR(2362, 25), static_cast<uint32_t>(kSPV_INTEL_cache_controls)},
    {IR(2387, 23), static_cast<uint32_t>(kSPV_INTEL_debug_module)},
    {IR(2410, 25), static_cast<uint32_t>(kSPV_INTEL_device_barrier)},
    {IR(2435, 44), static_cast<uint32_t>(kSPV_INTEL_device_side_avc_motion_estimation)},
    {IR(2479, 26), static_cast<uint32_t>(kSPV_INTEL_float_controls2)},
    {IR(2505, 25), static_cast<uint32_t>(kSPV_INTEL_fp_conversions)},
    {IR(2530, 28), static_cast<uint32_t>(kSPV_INTEL_fp_fast_math_mode)},
    {IR(2558, 23), static_cast<uint32_t>(kSPV_INTEL_fp_max_error)},
    {IR(2581, 35), static_cast<uint32_t>(kSPV_INTEL_fpga_argument_interfaces)},
    {IR(2616, 31), static_cast<uint32_t>(kSPV_INTEL_fpga_buffer_location)},
    {IR(2647, 34), static_cast<uint32_t>(kSPV_INTEL_fpga_cluster_attributes)},
    {IR(2681, 27), static_cast<uint32_t>(kSPV_INTEL_fpga_dsp_control)},
    {IR(2708, 48), static_cast<uint32_t>(kSPV_INTEL_fpga_invocation_pipelining_attributes)},
    {IR(2756, 31), static_cast<uint32_t>(kSPV_INTEL_fpga_latency_control)},
    {IR(2787, 29), static_cast<uint32_t>(kSPV_INTEL_fpga_loop_controls)},
    {IR(2816, 31), static_cast<uint32_t>(kSPV_INTEL_fpga_memory_accesses)},
    {IR(2847, 33), static_cast<uint32_t>(kSPV_INTEL_fpga_memory_attributes)},
    {IR(2880, 19), static_cast<uint32_t>(kSPV_INTEL_fpga_reg)},
    {IR(2899, 28), static_cast<uint32_t>(kSPV_INTEL_function_pointers)},
    {IR(2927, 28), static_cast<uint32_t>(kSPV_INTEL_function_variants)},
    {IR(2955, 43), static_cast<uint32_t>(kSPV_INTEL_global_variable_fpga_decorations)},
    {IR(2998, 38), static_cast<uint32_t>(kSPV_INTEL_global_variable_host_access)},
    {IR(3036, 26), static_cast<uint32_t>(kSPV_INTEL_inline_assembly)},
    {IR(3062, 15), static_cast<uint32_t>(kSPV_INTEL_int4)},
    {IR(3077, 19), static_cast<uint32_t>(kSPV_INTEL_io_pipes)},
    {IR(3096, 28), static_cast<uint32_t>(kSPV_INTEL_kernel_attributes)},
    {IR(3124, 26), static_cast<uint32_t>(kSPV_INTEL_long_composites)},
    {IR(3150, 20), static_cast<uint32_t>(kSPV_INTEL_loop_fuse)},
    {IR(3170, 32), static_cast<uint32_t>(kSPV_INTEL_masked_gather_scatter)},
    {IR(3202, 28), static_cast<uint32_t>(kSPV_INTEL_maximum_registers)},
    {IR(3230, 25), static_cast<uint32_t>(kSPV_INTEL_media_block_io)},
    {IR(3255, 33), static_cast<uint32_t>(kSPV_INTEL_memory_access_aliasing)},
    {IR(3288, 18), static_cast<uint32_t>(kSPV_INTEL_optnone)},
    {IR(3306, 16), static_cast<uint32_t>(kSPV_INTEL_pause)},
    {IR(3322, 24), static_cast<uint32_t>(kSPV_INTEL_predicated_io)},
    {IR(3346, 30), static_cast<uint32_t>(kSPV_INTEL_rounded_divide_sqrt)},
    {IR(3376, 26), static_cast<uint32_t>(kSPV_INTEL_runtime_aligned)},
    {IR(3402, 36), static_cast<uint32_t>(kSPV_INTEL_shader_integer_functions2)},
    {IR(3438, 24), static_cast<uint32_t>(kSPV_INTEL_split_barrier)},
    {IR(3462, 35), static_cast<uint32_t>(kSPV_INTEL_subgroup_bitcast_shuffle)},
    {IR(3497, 35), static_cast<uint32_t>(kSPV_INTEL_subgroup_buffer_prefetch)},
    {IR(3532, 46), static_cast<uint32_t>(kSPV_INTEL_subgroup_matrix_multiply_accumulate)},
    {IR(3578, 53), static_cast<uint32_t>(kSPV_INTEL_subgroup_matrix_multiply_accumulate_float4)},
    {IR(3631, 53), static_cast<uint32_t>(kSPV_INTEL_subgroup_matrix_multiply_accumulate_float8)},
    {IR(3684, 20), static_cast<uint32_t>(kSPV_INTEL_subgroups)},
    {IR(3704, 24), static_cast<uint32_t>(kSPV_INTEL_task_sequence)},
    {IR(3728, 36), static_cast<uint32_t>(kSPV_INTEL_tensor_float32_conversion)},
    {IR(3764, 35), static_cast<uint32_t>(kSPV_INTEL_ternary_bitwise_function)},
    {IR(3799, 37), static_cast<uint32_t>(kSPV_INTEL_unstructured_loop_controls)},
    {IR(3836, 30), static_cast<uint32_t>(kSPV_INTEL_usm_storage_classes)},
    {IR(3866, 32), static_cast<uint32_t>(kSPV_INTEL_variable_length_array)},
    {IR(3898, 25), static_cast<uint32_t>(kSPV_INTEL_vector_compute)},
    {IR(3923, 22), static_cast<uint32_t>(kSPV_KHR_16bit_storage)},
    {IR(3945, 21), static_cast<uint32_t>(kSPV_KHR_8bit_storage)},
    {IR(3966, 14), static_cast<uint32_t>(kSPV_KHR_abort)},
    {IR(3980, 17), static_cast<uint32_t>(kSPV_KHR_bfloat16)},
    {IR(3997, 25), static_cast<uint32_t>(kSPV_KHR_bit_instructions)},
    {IR(4022, 35), static_cast<uint32_t>(kSPV_KHR_compute_shader_derivatives)},
    {IR(4057, 22), static_cast<uint32_t>(kSPV_KHR_constant_data)},
    {IR(4079, 27), static_cast<uint32_t>(kSPV_KHR_cooperative_matrix)},
    {IR(4106, 21), static_cast<uint32_t>(kSPV_KHR_device_group)},
    {IR(4127, 22), static_cast<uint32_t>(kSPV_KHR_expect_assume)},
    {IR(4149, 23), static_cast<uint32_t>(kSPV_KHR_float_controls)},
    {IR(4172, 24), static_cast<uint32_t>(kSPV_KHR_float_controls2)},
    {IR(4196, 12), static_cast<uint32_t>(kSPV_KHR_fma)},
    {IR(4208, 36), static_cast<uint32_t>(kSPV_KHR_fragment_shader_barycentric)},
    {IR(4244, 30), static_cast<uint32_t>(kSPV_KHR_fragment_shading_rate)},
    {IR(4274, 28), static_cast<uint32_t>(kSPV_KHR_integer_dot_product)},
    {IR(4302, 21), static_cast<uint32_t>(kSPV_KHR_linkonce_odr)},
    {IR(4323, 30), static_cast<uint32_t>(kSPV_KHR_maximal_reconvergence)},
    {IR(4353, 18), static_cast<uint32_t>(kSPV_KHR_multiview)},
    {IR(4371, 35), static_cast<uint32_t>(kSPV_KHR_no_integer_wrap_decoration)},
    {IR(4406, 26), static_cast<uint32_t>(kSPV_KHR_non_semantic_info)},
    {IR(4432, 25), static_cast<uint32_t>(kSPV_KHR_opacity_micromap)},
    {IR(4457, 32), static_cast<uint32_t>(kSPV_KHR_physical_storage_buffer)},
    {IR(4489, 22), static_cast<uint32_t>(kSPV_KHR_poison_freeze)},
    {IR(4511, 28), static_cast<uint32_t>(kSPV_KHR_post_depth_coverage)},
    {IR(4539, 21), static_cast<uint32_t>(kSPV_KHR_quad_control)},
    {IR(4560, 22), static_cast<uint32_t>(kSPV_KHR_ray_cull_mask)},
    {IR(4582, 18), static_cast<uint32_t>(kSPV_KHR_ray_query)},
    {IR(4600, 20), static_cast<uint32_t>(kSPV_KHR_ray_tracing)},
    {IR(4620, 35), static_cast<uint32_t>(kSPV_KHR_ray_tracing_position_fetch)},
    {IR(4655, 37), static_cast<uint32_t>(kSPV_KHR_relaxed_extended_instruction)},
    {IR(4692, 34), static_cast<uint32_t>(kSPV_KHR_shader_atomic_counter_ops)},
    {IR(4726, 22), static_cast<uint32_t>(kSPV_KHR_shader_ballot)},
    {IR(4748, 21), static_cast<uint32_t>(kSPV_KHR_shader_clock)},
    {IR(4769, 31), static_cast<uint32_t>(kSPV_KHR_shader_draw_parameters)},
    {IR(4800, 37), static_cast<uint32_t>(kSPV_KHR_storage_buffer_storage_class)},
    {IR(4837, 24), static_cast<uint32_t>(kSPV_KHR_subgroup_rotate)},
    {IR(4861, 38), static_cast<uint32_t>(kSPV_KHR_subgroup_uniform_control_flow)},
    {IR(4899, 22), static_cast<uint32_t>(kSPV_KHR_subgroup_vote)},
    {IR(4921, 29), static_cast<uint32_t>(kSPV_KHR_terminate_invocation)},
    {IR(4950, 35), static_cast<uint32_t>(kSPV_KHR_uniform_group_instructions)},
    {IR(4985, 25), static_cast<uint32_t>(kSPV_KHR_untyped_pointers)},
    {IR(5010, 26), static_cast<uint32_t>(kSPV_KHR_variable_pointers)},
    {IR(5036, 28), static_cast<uint32_t>(kSPV_KHR_vulkan_memory_model)},
    {IR(5064, 41), static_cast<uint32_t>(kSPV_KHR_workgroup_memory_explicit_layout)},
    {IR(5105, 38), static_cast<uint32_t>(kSPV_NVX_multiview_per_view_attributes)},
    {IR(5143, 24), static_cast<uint32_t>(kSPV_NV_bindless_texture)},
    {IR(5167, 38), static_cast<uint32_t>(kSPV_NV_cluster_acceleration_structure)},
    {IR(5205, 34), static_cast<uint32_t>(kSPV_NV_compute_shader_derivatives)},
    {IR(5239, 26), static_cast<uint32_t>(kSPV_NV_cooperative_matrix)},
    {IR(5265, 27), static_cast<uint32_t>(kSPV_NV_cooperative_matrix2)},
    {IR(5292, 40), static_cast<uint32_t>(kSPV_NV_cooperative_matrix_decode_vector)},
    {IR(5332, 26), static_cast<uint32_t>(kSPV_NV_cooperative_vector)},
    {IR(5358, 29), static_cast<uint32_t>(kSPV_NV_displacement_micromap)},
    {IR(5387, 35), static_cast<uint32_t>(kSPV_NV_fragment_shader_barycentric)},
    {IR(5422, 35), static_cast<uint32_t>(kSPV_NV_geometry_shader_passthrough)},
    {IR(5457, 28), static_cast<uint32_t>(kSPV_NV_linear_swept_spheres)},
    {IR(5485, 19), static_cast<uint32_t>(kSPV_NV_mesh_shader)},
    {IR(5504, 26), static_cast<uint32_t>(kSPV_NV_push_constant_bank)},
    {IR(5530, 25), static_cast<uint32_t>(kSPV_NV_raw_access_chains)},
    {IR(5555, 19), static_cast<uint32_t>(kSPV_NV_ray_tracing)},
    {IR(5574, 31), static_cast<uint32_t>(kSPV_NV_ray_tracing_motion_blur)},
    {IR(5605, 37), static_cast<uint32_t>(kSPV_NV_sample_mask_override_coverage)},
    {IR(5642, 33), static_cast<uint32_t>(kSPV_NV_shader_atomic_fp16_vector)},
    {IR(5675, 30), static_cast<uint32_t>(kSPV_NV_shader_image_footprint)},
    {IR(5705, 33), static_cast<uint32_t>(kSPV_NV_shader_invocation_reorder)},
    {IR(5738, 26), static_cast<uint32_t>(kSPV_NV_shader_sm_builtins)},
    {IR(5764, 35), static_cast<uint32_t>(kSPV_NV_shader_subgroup_partitioned)},
    {IR(5799, 20), static_cast<uint32_t>(kSPV_NV_shading_rate)},
    {IR(5819, 29), static_cast<uint32_t>(kSPV_NV_stereo_view_rendering)},
    {IR(5848, 25), static_cast<uint32_t>(kSPV_NV_tensor_addressing)},
    {IR(5873, 23), static_cast<uint32_t>(kSPV_NV_viewport_array2)},
    {IR(5896, 25), static_cast<uint32_t>(kSPV_QCOM_bfloat16_muladd)},
    {IR(5921, 39), static_cast<uint32_t>(kSPV_QCOM_cooperative_matrix_conversion)},
    {IR(5960, 26), static_cast<uint32_t>(kSPV_QCOM_image_processing)},
    {IR(5986, 27), static_cast<uint32_t>(kSPV_QCOM_image_processing2)},
    {IR(6013, 27), static_cast<uint32_t>(kSPV_QCOM_image_processing3)},
    {IR(6040, 33), static_cast<uint32_t>(kSPV_QCOM_image_vector_read_write)},
    {IR(6073, 30), static_cast<uint32_t>(kSPV_QCOM_multiple_wait_queues)},
    {IR(6103, 23), static_cast<uint32_t>(kSPV_QCOM_subgroup_size)},
    {IR(6126, 22), static_cast<uint32_t>(kSPV_QCOM_tile_shading)},
    {IR(6148, 22), static_cast<uint32_t>(kSPV_SAMSUNG_intrinsic)},
    {IR(6170, 38), static_cast<uint32_t>(kSPV_VALIDATOR_ignore_type_decl_unique)},
    {IR(6208, 34), static_cast<uint32_t>(kSPV_VALVE_mixed_float_dot_product)},
}};

// Operand descriptions, ordered by (operand kind, operand enum value).
// The fields in order are:
//   enum value
//   operands, an IndexRange into kOperandSpans
//   name, a character-counting IndexRange into kStrings
//   aliases, an IndexRange into kAliasSpans
//   capabilities, an IndexRange into kCapabilitySpans
//   extensions, as an IndexRange into kExtensionSpans
//   version, first version of SPIR-V that has it
//   lastVersion, last version of SPIR-V that has it
static const std::array<OperandDesc, 1304> kOperandsByValue{{
  {0,IR(0, 0),IR(6242, 9)/* ReadOnly */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_QUALIFIER
  {1,IR(0, 0),IR(6258, 10)/* WriteOnly */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_QUALIFIER
  {2,IR(0, 0),IR(6268, 10)/* ReadWrite */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_QUALIFIER
  {0,IR(0, 0),IR(6278, 19)/* AccessShape2x1QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_SHAPE
  {1,IR(0, 0),IR(6297, 19)/* AccessShape3x1QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_SHAPE
  {2,IR(0, 0),IR(6316, 19)/* AccessShape4x1QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_SHAPE
  {3,IR(0, 0),IR(6335, 19)/* AccessShape2x2QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_SHAPE
  {0,IR(0, 0),IR(6354, 8)/* Logical */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {1,IR(0, 0),IR(6362, 11)/* Physical32 */,IR(0, 0),IR(1, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {2,IR(0, 0),IR(6383, 11)/* Physical64 */,IR(0, 0),IR(1, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {5348,IR(0, 0),IR(6394, 24)/* PhysicalStorageBuffer64 */,IR(0, 1),IR(2, 1),IR(0, 2),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {0,IR(0, 0),IR(6476, 9)/* Position */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {1,IR(0, 0),IR(6492, 10)/* PointSize */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {3,IR(0, 0),IR(6502, 13)/* ClipDistance */,IR(0, 0),IR(4, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4,IR(0, 0),IR(6515, 13)/* CullDistance */,IR(0, 0),IR(5, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5,IR(0, 0),IR(6528, 9)/* VertexId */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {6,IR(0, 0),IR(6537, 11)/* InstanceId */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {7,IR(0, 0),IR(6548, 12)/* PrimitiveId */,IR(0, 0),IR(6, 6),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {8,IR(0, 0),IR(6638, 13)/* InvocationId */,IR(0, 0),IR(12, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {9,IR(0, 0),IR(6651, 6)/* Layer */,IR(0, 0),IR(14, 5),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {10,IR(0, 0),IR(6697, 14)/* ViewportIndex */,IR(0, 0),IR(19, 5),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {11,IR(0, 0),IR(6745, 15)/* TessLevelOuter */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {12,IR(0, 0),IR(6760, 15)/* TessLevelInner */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {13,IR(0, 0),IR(6775, 10)/* TessCoord */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {14,IR(0, 0),IR(6785, 14)/* PatchVertices */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {15,IR(0, 0),IR(6799, 10)/* FragCoord */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {16,IR(0, 0),IR(6809, 11)/* PointCoord */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {17,IR(0, 0),IR(6820, 12)/* FrontFacing */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {18,IR(0, 0),IR(6832, 9)/* SampleId */,IR(0, 0),IR(25, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {19,IR(0, 0),IR(6859, 15)/* SamplePosition */,IR(0, 0),IR(25, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {20,IR(0, 0),IR(6874, 11)/* SampleMask */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {22,IR(0, 0),IR(6885, 10)/* FragDepth */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {23,IR(0, 0),IR(6895, 17)/* HelperInvocation */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {24,IR(0, 0),IR(6912, 14)/* NumWorkgroups */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {25,IR(0, 0),IR(6926, 14)/* WorkgroupSize */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {26,IR(0, 0),IR(6940, 12)/* WorkgroupId */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {27,IR(0, 0),IR(6952, 18)/* LocalInvocationId */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {28,IR(0, 0),IR(6970, 19)/* GlobalInvocationId */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {29,IR(0, 0),IR(6989, 21)/* LocalInvocationIndex */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {30,IR(0, 0),IR(7010, 8)/* WorkDim */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {31,IR(0, 0),IR(7018, 11)/* GlobalSize */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {32,IR(0, 0),IR(7029, 22)/* EnqueuedWorkgroupSize */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {33,IR(0, 0),IR(7051, 13)/* GlobalOffset */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {34,IR(0, 0),IR(7064, 15)/* GlobalLinearId */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {36,IR(0, 0),IR(7079, 13)/* SubgroupSize */,IR(0, 0),IR(26, 3),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {37,IR(0, 0),IR(7126, 16)/* SubgroupMaxSize */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {38,IR(0, 0),IR(7142, 13)/* NumSubgroups */,IR(0, 0),IR(29, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {39,IR(0, 0),IR(7155, 21)/* NumEnqueuedSubgroups */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {40,IR(0, 0),IR(7176, 11)/* SubgroupId */,IR(0, 0),IR(29, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {41,IR(0, 0),IR(7187, 26)/* SubgroupLocalInvocationId */,IR(0, 0),IR(26, 3),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {42,IR(0, 0),IR(7213, 12)/* VertexIndex */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {43,IR(0, 0),IR(7225, 14)/* InstanceIndex */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4160,IR(0, 0),IR(7239, 10)/* CoreIDARM */,IR(0, 0),IR(31, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4161,IR(0, 0),IR(7265, 13)/* CoreCountARM */,IR(0, 0),IR(31, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4162,IR(0, 0),IR(7278, 13)/* CoreMaxIDARM */,IR(0, 0),IR(31, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4163,IR(0, 0),IR(7291, 10)/* WarpIDARM */,IR(0, 0),IR(31, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4164,IR(0, 0),IR(7301, 13)/* WarpMaxIDARM */,IR(0, 0),IR(31, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4416,IR(0, 0),IR(7314, 15)/* SubgroupEqMask */,IR(1, 1),IR(32, 2),IR(2, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4417,IR(0, 0),IR(7369, 15)/* SubgroupGeMask */,IR(2, 1),IR(32, 2),IR(2, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4418,IR(0, 0),IR(7402, 15)/* SubgroupGtMask */,IR(3, 1),IR(32, 2),IR(2, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4419,IR(0, 0),IR(7435, 15)/* SubgroupLeMask */,IR(4, 1),IR(32, 2),IR(2, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4420,IR(0, 0),IR(7468, 15)/* SubgroupLtMask */,IR(5, 1),IR(32, 2),IR(2, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4424,IR(0, 0),IR(7501, 11)/* BaseVertex */,IR(0, 0),IR(34, 1),IR(3, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4425,IR(0, 0),IR(7527, 13)/* BaseInstance */,IR(0, 0),IR(34, 1),IR(3, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4426,IR(0, 0),IR(7540, 10)/* DrawIndex */,IR(0, 0),IR(35, 3),IR(4, 3),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4432,IR(0, 0),IR(7550, 24)/* PrimitiveShadingRateKHR */,IR(0, 0),IR(38, 1),IR(7, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4438,IR(0, 0),IR(7597, 12)/* DeviceIndex */,IR(0, 0),IR(39, 1),IR(8, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4440,IR(0, 0),IR(7621, 10)/* ViewIndex */,IR(0, 0),IR(40, 1),IR(9, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4444,IR(0, 0),IR(7641, 15)/* ShadingRateKHR */,IR(0, 0),IR(38, 1),IR(7, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4492,IR(0, 0),IR(7656, 15)/* TileOffsetQCOM */,IR(0, 0),IR(41, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4493,IR(0, 0),IR(7687, 18)/* TileDimensionQCOM */,IR(0, 0),IR(41, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4494,IR(0, 0),IR(7705, 18)/* TileApronSizeQCOM */,IR(0, 0),IR(41, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4992,IR(0, 0),IR(7723, 20)/* BaryCoordNoPerspAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4993,IR(0, 0),IR(7743, 28)/* BaryCoordNoPerspCentroidAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4994,IR(0, 0),IR(7771, 26)/* BaryCoordNoPerspSampleAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4995,IR(0, 0),IR(7797, 19)/* BaryCoordSmoothAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4996,IR(0, 0),IR(7816, 27)/* BaryCoordSmoothCentroidAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4997,IR(0, 0),IR(7843, 25)/* BaryCoordSmoothSampleAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4998,IR(0, 0),IR(7868, 22)/* BaryCoordPullModelAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5014,IR(0, 0),IR(7890, 18)/* FragStencilRefEXT */,IR(0, 0),IR(42, 1),IR(11, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5021,IR(0, 0),IR(7925, 29)/* RemainingRecursionLevelsAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5073,IR(0, 0),IR(7972, 16)/* ShaderIndexAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5122,IR(0, 0),IR(7988, 15)/* SamplerHeapEXT */,IR(0, 0),IR(44, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5123,IR(0, 0),IR(8021, 16)/* ResourceHeapEXT */,IR(0, 0),IR(44, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5190,IR(0, 0),IR(8037, 21)/* HitInstanceLevelAMDX */,IR(0, 0),IR(45, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5253,IR(0, 0),IR(8104, 15)/* ViewportMaskNV */,IR(0, 0),IR(46, 2),IR(12, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5257,IR(0, 0),IR(8140, 20)/* SecondaryPositionNV */,IR(0, 0),IR(48, 1),IR(14, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5258,IR(0, 0),IR(8179, 24)/* SecondaryViewportMaskNV */,IR(0, 0),IR(48, 1),IR(14, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5261,IR(0, 0),IR(8203, 18)/* PositionPerViewNV */,IR(0, 0),IR(49, 2),IR(15, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5262,IR(0, 0),IR(8241, 22)/* ViewportMaskPerViewNV */,IR(0, 0),IR(49, 2),IR(15, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5264,IR(0, 0),IR(8263, 16)/* FullyCoveredEXT */,IR(0, 0),IR(51, 1),IR(17, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5274,IR(0, 0),IR(8303, 12)/* TaskCountNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5275,IR(0, 0),IR(8315, 17)/* PrimitiveCountNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5276,IR(0, 0),IR(8332, 19)/* PrimitiveIndicesNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5277,IR(0, 0),IR(8351, 22)/* ClipDistancePerViewNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5278,IR(0, 0),IR(8373, 22)/* CullDistancePerViewNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5279,IR(0, 0),IR(8395, 15)/* LayerPerViewNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5280,IR(0, 0),IR(8410, 16)/* MeshViewCountNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5281,IR(0, 0),IR(8426, 18)/* MeshViewIndicesNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5286,IR(0, 0),IR(8444, 13)/* BaryCoordKHR */,IR(6, 1),IR(53, 1),IR(19, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5287,IR(0, 0),IR(8492, 20)/* BaryCoordNoPerspKHR */,IR(7, 1),IR(53, 1),IR(19, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5292,IR(0, 0),IR(8531, 12)/* FragSizeEXT */,IR(8, 1),IR(54, 1),IR(21, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5293,IR(0, 0),IR(8577, 23)/* FragInvocationCountEXT */,IR(9, 1),IR(54, 1),IR(21, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5294,IR(0, 0),IR(8622, 25)/* PrimitivePointIndicesEXT */,IR(0, 0),IR(55, 1),IR(23, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5295,IR(0, 0),IR(8647, 24)/* PrimitiveLineIndicesEXT */,IR(0, 0),IR(55, 1),IR(23, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5296,IR(0, 0),IR(8671, 28)/* PrimitiveTriangleIndicesEXT */,IR(0, 0),IR(55, 1),IR(23, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5299,IR(0, 0),IR(8699, 17)/* CullPrimitiveEXT */,IR(0, 0),IR(55, 1),IR(23, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5319,IR(0, 0),IR(8716, 12)/* LaunchIdKHR */,IR(10, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5320,IR(0, 0),IR(8739, 14)/* LaunchSizeKHR */,IR(11, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5321,IR(0, 0),IR(8766, 18)/* WorldRayOriginKHR */,IR(12, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5322,IR(0, 0),IR(8801, 21)/* WorldRayDirectionKHR */,IR(13, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5323,IR(0, 0),IR(8842, 19)/* ObjectRayOriginKHR */,IR(14, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5324,IR(0, 0),IR(8879, 22)/* ObjectRayDirectionKHR */,IR(15, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5325,IR(0, 0),IR(8922, 11)/* RayTminKHR */,IR(16, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5326,IR(0, 0),IR(8943, 11)/* RayTmaxKHR */,IR(17, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5327,IR(0, 0),IR(8964, 23)/* InstanceCustomIndexKHR */,IR(18, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5330,IR(0, 0),IR(9009, 17)/* ObjectToWorldKHR */,IR(19, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5331,IR(0, 0),IR(9042, 17)/* WorldToObjectKHR */,IR(20, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5332,IR(0, 0),IR(9075, 7)/* HitTNV */,IR(0, 0),IR(58, 1),IR(26, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5333,IR(0, 0),IR(9082, 11)/* HitKindKHR */,IR(21, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5334,IR(0, 0),IR(9103, 17)/* CurrentRayTimeNV */,IR(0, 0),IR(59, 1),IR(27, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5335,IR(0, 0),IR(9143, 30)/* HitTriangleVertexPositionsKHR */,IR(0, 0),IR(60, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5337,IR(0, 0),IR(9200, 34)/* HitMicroTriangleVertexPositionsNV */,IR(0, 0),IR(61, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5344,IR(0, 0),IR(9267, 37)/* HitMicroTriangleVertexBarycentricsNV */,IR(0, 0),IR(61, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5351,IR(0, 0),IR(9304, 20)/* IncomingRayFlagsKHR */,IR(22, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5352,IR(0, 0),IR(9343, 20)/* RayGeometryIndexKHR */,IR(0, 0),IR(62, 1),IR(28, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5359,IR(0, 0),IR(9363, 14)/* HitIsSphereNV */,IR(0, 0),IR(63, 1),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5360,IR(0, 0),IR(9405, 11)/* HitIsLSSNV */,IR(0, 0),IR(64, 1),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5361,IR(0, 0),IR(9455, 20)/* HitSpherePositionNV */,IR(0, 0),IR(63, 1),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5374,IR(0, 0),IR(9475, 13)/* WarpsPerSMNV */,IR(0, 0),IR(65, 1),IR(30, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5375,IR(0, 0),IR(9507, 10)/* SMCountNV */,IR(0, 0),IR(65, 1),IR(30, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5376,IR(0, 0),IR(9517, 9)/* WarpIDNV */,IR(0, 0),IR(65, 1),IR(30, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5377,IR(0, 0),IR(9526, 7)/* SMIDNV */,IR(0, 0),IR(65, 1),IR(30, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5396,IR(0, 0),IR(9533, 18)/* HitLSSPositionsNV */,IR(0, 0),IR(64, 1),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5405,IR(0, 0),IR(9551, 34)/* HitKindFrontFacingMicroTriangleNV */,IR(0, 0),IR(61, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5406,IR(0, 0),IR(9585, 33)/* HitKindBackFacingMicroTriangleNV */,IR(0, 0),IR(61, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5420,IR(0, 0),IR(9618, 18)/* HitSphereRadiusNV */,IR(0, 0),IR(63, 1),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5421,IR(0, 0),IR(9636, 14)/* HitLSSRadiiNV */,IR(0, 0),IR(64, 1),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5436,IR(0, 0),IR(9650, 12)/* ClusterIDNV */,IR(0, 0),IR(66, 1),IR(31, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {6021,IR(0, 0),IR(9703, 12)/* CullMaskKHR */,IR(0, 0),IR(67, 1),IR(32, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {6186,IR(0, 0),IR(9730, 33)/* DeviceBarrierExecutionValidINTEL */,IR(23, 1),IR(68, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {0,IR(0, 0),IR(9806, 7)/* Matrix */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {1,IR(0, 0),IR(6485, 7)/* Shader */,IR(0, 0),IR(69, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {2,IR(0, 0),IR(6560, 9)/* Geometry */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {3,IR(0, 0),IR(6569, 13)/* Tessellation */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4,IR(0, 0),IR(6373, 10)/* Addresses */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5,IR(0, 0),IR(9813, 8)/* Linkage */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6,IR(0, 0),IR(6251, 7)/* Kernel */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {7,IR(0, 0),IR(9821, 9)/* Vector16 */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {8,IR(0, 0),IR(9830, 14)/* Float16Buffer */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {9,IR(0, 0),IR(9844, 8)/* Float16 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {10,IR(0, 0),IR(9852, 8)/* Float64 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {11,IR(0, 0),IR(9860, 6)/* Int64 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {12,IR(0, 0),IR(9866, 13)/* Int64Atomics */,IR(0, 0),IR(70, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {13,IR(0, 0),IR(9879, 11)/* ImageBasic */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {14,IR(0, 0),IR(9890, 15)/* ImageReadWrite */,IR(0, 0),IR(71, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {15,IR(0, 0),IR(9905, 12)/* ImageMipmap */,IR(0, 0),IR(71, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {17,IR(0, 0),IR(9917, 6)/* Pipes */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {18,IR(0, 0),IR(9923, 7)/* Groups */,IR(0, 0),IR(1, 0),IR(33, 1),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {19,IR(0, 0),IR(9930, 14)/* DeviceEnqueue */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {20,IR(0, 0),IR(9944, 15)/* LiteralSampler */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {21,IR(0, 0),IR(9959, 14)/* AtomicStorage */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {22,IR(0, 0),IR(9973, 6)/* Int16 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {23,IR(0, 0),IR(9979, 22)/* TessellationPointSize */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {24,IR(0, 0),IR(10001, 18)/* GeometryPointSize */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {25,IR(0, 0),IR(10019, 20)/* ImageGatherExtended */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {27,IR(0, 0),IR(10039, 24)/* StorageImageMultisample */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {28,IR(0, 0),IR(10063, 34)/* UniformBufferArrayDynamicIndexing */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {29,IR(0, 0),IR(10097, 33)/* SampledImageArrayDynamicIndexing */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {30,IR(0, 0),IR(10130, 34)/* StorageBufferArrayDynamicIndexing */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {31,IR(0, 0),IR(10164, 33)/* StorageImageArrayDynamicIndexing */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {32,IR(0, 0),IR(6502, 13)/* ClipDistance */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {33,IR(0, 0),IR(6515, 13)/* CullDistance */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {34,IR(0, 0),IR(10197, 15)/* ImageCubeArray */,IR(0, 0),IR(73, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {35,IR(0, 0),IR(6841, 18)/* SampleRateShading */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {36,IR(0, 0),IR(10229, 10)/* ImageRect */,IR(0, 0),IR(74, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {37,IR(0, 0),IR(10239, 12)/* SampledRect */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {38,IR(0, 0),IR(10251, 15)/* GenericPointer */,IR(0, 0),IR(1, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {39,IR(0, 0),IR(10266, 5)/* Int8 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {40,IR(0, 0),IR(10271, 16)/* InputAttachment */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {41,IR(0, 0),IR(10287, 16)/* SparseResidency */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {42,IR(0, 0),IR(10303, 7)/* MinLod */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {43,IR(0, 0),IR(10310, 10)/* Sampled1D */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {44,IR(0, 0),IR(10320, 8)/* Image1D */,IR(0, 0),IR(75, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {45,IR(0, 0),IR(10212, 17)/* SampledCubeArray */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {46,IR(0, 0),IR(10328, 14)/* SampledBuffer */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {47,IR(0, 0),IR(10342, 12)/* ImageBuffer */,IR(0, 0),IR(76, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {48,IR(0, 0),IR(10354, 13)/* ImageMSArray */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {49,IR(0, 0),IR(10367, 28)/* StorageImageExtendedFormats */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {50,IR(0, 0),IR(10395, 11)/* ImageQuery */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {51,IR(0, 0),IR(10406, 18)/* DerivativeControl */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {52,IR(0, 0),IR(10424, 22)/* InterpolationFunction */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {53,IR(0, 0),IR(10446, 18)/* TransformFeedback */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {54,IR(0, 0),IR(10464, 16)/* GeometryStreams */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {55,IR(0, 0),IR(10480, 30)/* StorageImageReadWithoutFormat */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {56,IR(0, 0),IR(10510, 31)/* StorageImageWriteWithoutFormat */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {57,IR(0, 0),IR(6711, 14)/* MultiViewport */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {58,IR(0, 0),IR(10541, 17)/* SubgroupDispatch */,IR(0, 0),IR(77, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {59,IR(0, 0),IR(10558, 13)/* NamedBarrier */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {60,IR(0, 0),IR(10571, 12)/* PipeStorage */,IR(0, 0),IR(78, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {61,IR(0, 0),IR(7092, 16)/* GroupNonUniform */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {62,IR(0, 0),IR(10583, 20)/* GroupNonUniformVote */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {63,IR(0, 0),IR(10603, 26)/* GroupNonUniformArithmetic */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {64,IR(0, 0),IR(7347, 22)/* GroupNonUniformBallot */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {65,IR(0, 0),IR(10629, 23)/* GroupNonUniformShuffle */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {66,IR(0, 0),IR(10652, 31)/* GroupNonUniformShuffleRelative */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {67,IR(0, 0),IR(10683, 25)/* GroupNonUniformClustered */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {68,IR(0, 0),IR(10708, 20)/* GroupNonUniformQuad */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {69,IR(0, 0),IR(6657, 12)/* ShaderLayer */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {70,IR(0, 0),IR(6725, 20)/* ShaderViewportIndex */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {71,IR(0, 0),IR(10728, 18)/* UniformDecoration */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4165,IR(0, 0),IR(7249, 16)/* CoreBuiltinsARM */,IR(0, 0),IR(1, 0),IR(34, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4166,IR(0, 0),IR(10746, 28)/* TileImageColorReadAccessEXT */,IR(0, 0),IR(1, 0),IR(35, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4167,IR(0, 0),IR(10774, 28)/* TileImageDepthReadAccessEXT */,IR(0, 0),IR(1, 0),IR(35, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4168,IR(0, 0),IR(10802, 30)/* TileImageStencilReadAccessEXT */,IR(0, 0),IR(1, 0),IR(35, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4174,IR(0, 0),IR(10832, 11)/* TensorsARM */,IR(0, 0),IR(1, 0),IR(36, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4175,IR(0, 0),IR(10843, 37)/* StorageTensorArrayDynamicIndexingARM */,IR(0, 0),IR(1, 0),IR(36, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4176,IR(0, 0),IR(10880, 40)/* StorageTensorArrayNonUniformIndexingARM */,IR(0, 0),IR(1, 0),IR(36, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4191,IR(0, 0),IR(10920, 9)/* GraphARM */,IR(0, 0),IR(1, 0),IR(37, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4201,IR(0, 0),IR(10929, 28)/* CooperativeMatrixLayoutsARM */,IR(0, 0),IR(1, 0),IR(38, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4212,IR(0, 0),IR(10957, 10)/* Float8EXT */,IR(0, 0),IR(1, 0),IR(39, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4213,IR(0, 0),IR(10967, 27)/* Float8CooperativeMatrixEXT */,IR(0, 0),IR(80, 2),IR(39, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4228,IR(0, 0),IR(11015, 10)/* Float6EXT */,IR(0, 0),IR(1, 0),IR(40, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4229,IR(0, 0),IR(11025, 10)/* Float4EXT */,IR(0, 0),IR(1, 0),IR(40, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4230,IR(0, 0),IR(11035, 22)/* Float8UnsignedE8M0EXT */,IR(0, 0),IR(1, 0),IR(40, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4231,IR(0, 0),IR(11057, 10)/* MXInt8EXT */,IR(0, 0),IR(1, 0),IR(40, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4232,IR(0, 0),IR(11067, 18)/* BitcastExtractEXT */,IR(0, 0),IR(1, 0),IR(40, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4422,IR(0, 0),IR(7574, 23)/* FragmentShadingRateKHR */,IR(0, 0),IR(3, 1),IR(7, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4423,IR(0, 0),IR(7108, 18)/* SubgroupBallotKHR */,IR(0, 0),IR(1, 0),IR(2, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4427,IR(0, 0),IR(7512, 15)/* DrawParameters */,IR(0, 0),IR(3, 1),IR(3, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4428,IR(0, 0),IR(11085, 33)/* WorkgroupMemoryExplicitLayoutKHR */,IR(0, 0),IR(3, 1),IR(41, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4429,IR(0, 0),IR(11118, 43)/* WorkgroupMemoryExplicitLayout8BitAccessKHR */,IR(0, 0),IR(82, 1),IR(41, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4430,IR(0, 0),IR(11161, 44)/* WorkgroupMemoryExplicitLayout16BitAccessKHR */,IR(0, 0),IR(82, 1),IR(41, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4431,IR(0, 0),IR(11205, 16)/* SubgroupVoteKHR */,IR(0, 0),IR(1, 0),IR(42, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4433,IR(0, 0),IR(11221, 25)/* StorageBuffer16BitAccess */,IR(24, 1),IR(1, 0),IR(43, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4434,IR(0, 0),IR(11274, 35)/* UniformAndStorageBuffer16BitAccess */,IR(25, 1),IR(83, 1),IR(43, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4435,IR(0, 0),IR(11326, 22)/* StoragePushConstant16 */,IR(0, 0),IR(1, 0),IR(43, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4436,IR(0, 0),IR(11348, 21)/* StorageInputOutput16 */,IR(0, 0),IR(1, 0),IR(43, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4437,IR(0, 0),IR(7609, 12)/* DeviceGroup */,IR(0, 0),IR(1, 0),IR(8, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4439,IR(0, 0),IR(7631, 10)/* MultiView */,IR(0, 0),IR(3, 1),IR(9, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4441,IR(0, 0),IR(11369, 30)/* VariablePointersStorageBuffer */,IR(0, 0),IR(3, 1),IR(44, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4442,IR(0, 0),IR(11399, 17)/* VariablePointers */,IR(0, 0),IR(84, 1),IR(44, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4445,IR(0, 0),IR(11416, 17)/* AtomicStorageOps */,IR(0, 0),IR(85, 1),IR(45, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4447,IR(0, 0),IR(11433, 28)/* SampleMaskPostDepthCoverage */,IR(0, 0),IR(1, 0),IR(46, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4448,IR(0, 0),IR(11461, 24)/* StorageBuffer8BitAccess */,IR(0, 0),IR(1, 0),IR(47, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4449,IR(0, 0),IR(11485, 34)/* UniformAndStorageBuffer8BitAccess */,IR(0, 0),IR(86, 1),IR(47, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4450,IR(0, 0),IR(11519, 21)/* StoragePushConstant8 */,IR(0, 0),IR(1, 0),IR(47, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4464,IR(0, 0),IR(11540, 15)/* DenormPreserve */,IR(0, 0),IR(1, 0),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4465,IR(0, 0),IR(11555, 18)/* DenormFlushToZero */,IR(0, 0),IR(1, 0),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4466,IR(0, 0),IR(11573, 25)/* SignedZeroInfNanPreserve */,IR(0, 0),IR(1, 0),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4467,IR(0, 0),IR(11598, 16)/* RoundingModeRTE */,IR(0, 0),IR(1, 0),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4468,IR(0, 0),IR(11614, 16)/* RoundingModeRTZ */,IR(0, 0),IR(1, 0),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4471,IR(0, 0),IR(11630, 23)/* RayQueryProvisionalKHR */,IR(0, 0),IR(3, 1),IR(49, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4472,IR(0, 0),IR(11653, 12)/* RayQueryKHR */,IR(0, 0),IR(3, 1),IR(49, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4473,IR(0, 0),IR(11665, 19)/* UntypedPointersKHR */,IR(0, 0),IR(1, 0),IR(50, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4478,IR(0, 0),IR(11684, 32)/* RayTraversalPrimitiveCullingKHR */,IR(0, 0),IR(87, 2),IR(51, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4479,IR(0, 0),IR(6595, 14)/* RayTracingKHR */,IR(0, 0),IR(3, 1),IR(28, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4484,IR(0, 0),IR(11716, 26)/* TextureSampleWeightedQCOM */,IR(0, 0),IR(1, 0),IR(53, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4485,IR(0, 0),IR(11742, 21)/* TextureBoxFilterQCOM */,IR(0, 0),IR(1, 0),IR(53, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4486,IR(0, 0),IR(11763, 22)/* TextureBlockMatchQCOM */,IR(0, 0),IR(1, 0),IR(53, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4495,IR(0, 0),IR(7671, 16)/* TileShadingQCOM */,IR(0, 0),IR(3, 1),IR(54, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4496,IR(0, 0),IR(11785, 32)/* CooperativeMatrixConversionQCOM */,IR(0, 0),IR(89, 1),IR(55, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4498,IR(0, 0),IR(11817, 23)/* TextureBlockMatch2QCOM */,IR(0, 0),IR(1, 0),IR(56, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4504,IR(0, 0),IR(11840, 19)/* BFloat16MulAddQCOM */,IR(0, 0),IR(1, 0),IR(57, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4506,IR(0, 0),IR(11859, 17)/* SubgroupSizeQCOM */,IR(0, 0),IR(1, 0),IR(58, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4509,IR(0, 0),IR(11876, 26)/* VectorImageOperationsQCOM */,IR(0, 0),IR(1, 0),IR(59, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4539,IR(0, 0),IR(11902, 23)/* MultipleWaitQueuesQCOM */,IR(0, 0),IR(1, 0),IR(60, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4543,IR(0, 0),IR(11925, 22)/* ImageGatherLinearQCOM */,IR(0, 0),IR(1, 0),IR(61, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4544,IR(0, 0),IR(11947, 29)/* ImageGatherExtendedModesQCOM */,IR(0, 0),IR(1, 0),IR(61, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5008,IR(0, 0),IR(11976, 16)/* Float16ImageAMD */,IR(0, 0),IR(3, 1),IR(62, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5009,IR(0, 0),IR(11992, 22)/* ImageGatherBiasLodAMD */,IR(0, 0),IR(3, 1),IR(63, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5010,IR(0, 0),IR(12014, 16)/* FragmentMaskAMD */,IR(0, 0),IR(3, 1),IR(64, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5013,IR(0, 0),IR(7908, 17)/* StencilExportEXT */,IR(0, 0),IR(3, 1),IR(11, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5015,IR(0, 0),IR(12030, 21)/* ImageReadWriteLodAMD */,IR(0, 0),IR(3, 1),IR(65, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5016,IR(0, 0),IR(12051, 14)/* Int64ImageEXT */,IR(0, 0),IR(70, 1),IR(66, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5055,IR(0, 0),IR(12065, 15)/* ShaderClockKHR */,IR(0, 0),IR(1, 0),IR(67, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5067,IR(0, 0),IR(7954, 18)/* ShaderEnqueueAMDX */,IR(0, 0),IR(3, 1),IR(68, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5087,IR(0, 0),IR(12080, 15)/* QuadControlKHR */,IR(0, 0),IR(1, 0),IR(69, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5112,IR(0, 0),IR(12095, 14)/* Int4TypeINTEL */,IR(0, 0),IR(1, 0),IR(70, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5114,IR(0, 0),IR(12109, 27)/* Int4CooperativeMatrixINTEL */,IR(0, 0),IR(90, 2),IR(70, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5116,IR(0, 0),IR(12136, 16)/* BFloat16TypeKHR */,IR(0, 0),IR(1, 0),IR(71, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5117,IR(0, 0),IR(12152, 22)/* BFloat16DotProductKHR */,IR(0, 0),IR(92, 1),IR(71, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5118,IR(0, 0),IR(12174, 29)/* BFloat16CooperativeMatrixKHR */,IR(0, 0),IR(93, 2),IR(71, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5120,IR(0, 0),IR(12203, 9)/* AbortKHR */,IR(0, 0),IR(1, 0),IR(72, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5128,IR(0, 0),IR(8003, 18)/* DescriptorHeapEXT */,IR(0, 0),IR(95, 1),IR(73, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5146,IR(0, 0),IR(12212, 16)/* ConstantDataKHR */,IR(0, 0),IR(1, 0),IR(74, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5156,IR(0, 0),IR(12228, 16)/* PoisonFreezeKHR */,IR(0, 0),IR(1, 0),IR(75, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5181,IR(0, 0),IR(12244, 15)/* WeakLinkageAMD */,IR(0, 0),IR(96, 1),IR(76, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5191,IR(0, 0),IR(8058, 46)/* RayTracingMultiLevelAccelerationStructureAMDX */,IR(0, 0),IR(62, 1),IR(77, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5192,IR(0, 0),IR(12259, 44)/* RayQueryMultiLevelAccelerationStructureAMDX */,IR(0, 0),IR(97, 1),IR(77, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5249,IR(0, 0),IR(12303, 29)/* SampleMaskOverrideCoverageNV */,IR(0, 0),IR(25, 1),IR(78, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5251,IR(0, 0),IR(12332, 28)/* GeometryShaderPassthroughNV */,IR(0, 0),IR(72, 1),IR(79, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5254,IR(0, 0),IR(6669, 28)/* ShaderViewportIndexLayerEXT */,IR(26, 1),IR(98, 1),IR(80, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5255,IR(0, 0),IR(8119, 21)/* ShaderViewportMaskNV */,IR(0, 0),IR(99, 1),IR(82, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5259,IR(0, 0),IR(8160, 19)/* ShaderStereoViewNV */,IR(0, 0),IR(100, 1),IR(14, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5260,IR(0, 0),IR(8221, 20)/* PerViewAttributesNV */,IR(0, 0),IR(40, 1),IR(83, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5265,IR(0, 0),IR(8279, 24)/* FragmentFullyCoveredEXT */,IR(0, 0),IR(3, 1),IR(17, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5266,IR(0, 0),IR(6609, 14)/* MeshShadingNV */,IR(0, 0),IR(3, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5282,IR(0, 0),IR(12387, 17)/* ImageFootprintNV */,IR(0, 0),IR(1, 0),IR(84, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5283,IR(0, 0),IR(6623, 15)/* MeshShadingEXT */,IR(0, 0),IR(3, 1),IR(23, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5284,IR(0, 0),IR(8469, 23)/* FragmentBarycentricKHR */,IR(27, 1),IR(1, 0),IR(19, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5288,IR(0, 0),IR(12426, 31)/* ComputeDerivativeGroupQuadsKHR */,IR(28, 1),IR(3, 1),IR(85, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5291,IR(0, 0),IR(8558, 19)/* FragmentDensityEXT */,IR(29, 1),IR(3, 1),IR(21, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5297,IR(0, 0),IR(12501, 30)/* GroupNonUniformPartitionedEXT */,IR(30, 1),IR(1, 0),IR(87, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5301,IR(0, 0),IR(12560, 17)/* ShaderNonUniform */,IR(31, 1),IR(3, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5302,IR(0, 0),IR(12597, 23)/* RuntimeDescriptorArray */,IR(32, 1),IR(3, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5303,IR(0, 0),IR(12646, 36)/* InputAttachmentArrayDynamicIndexing */,IR(33, 1),IR(101, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5304,IR(0, 0),IR(12721, 39)/* UniformTexelBufferArrayDynamicIndexing */,IR(34, 1),IR(76, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5305,IR(0, 0),IR(12802, 39)/* StorageTexelBufferArrayDynamicIndexing */,IR(35, 1),IR(102, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5306,IR(0, 0),IR(12883, 37)/* UniformBufferArrayNonUniformIndexing */,IR(36, 1),IR(103, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5307,IR(0, 0),IR(12960, 36)/* SampledImageArrayNonUniformIndexing */,IR(37, 1),IR(103, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5308,IR(0, 0),IR(13035, 37)/* StorageBufferArrayNonUniformIndexing */,IR(38, 1),IR(103, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5309,IR(0, 0),IR(13112, 36)/* StorageImageArrayNonUniformIndexing */,IR(39, 1),IR(103, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5310,IR(0, 0),IR(13187, 39)/* InputAttachmentArrayNonUniformIndexing */,IR(40, 1),IR(104, 2),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5311,IR(0, 0),IR(13268, 42)/* UniformTexelBufferArrayNonUniformIndexing */,IR(41, 1),IR(106, 2),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5312,IR(0, 0),IR(13355, 42)/* StorageTexelBufferArrayNonUniformIndexing */,IR(42, 1),IR(108, 2),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5336,IR(0, 0),IR(9173, 27)/* RayTracingPositionFetchKHR */,IR(0, 0),IR(3, 1),IR(90, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5340,IR(0, 0),IR(6582, 13)/* RayTracingNV */,IR(0, 0),IR(3, 1),IR(26, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5341,IR(0, 0),IR(9120, 23)/* RayTracingMotionBlurNV */,IR(0, 0),IR(3, 1),IR(27, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5345,IR(0, 0),IR(13442, 18)/* VulkanMemoryModel */,IR(43, 1),IR(1, 0),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5346,IR(0, 0),IR(13481, 29)/* VulkanMemoryModelDeviceScope */,IR(44, 1),IR(1, 0),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5347,IR(0, 0),IR(6445, 31)/* PhysicalStorageBufferAddresses */,IR(45, 1),IR(3, 1),IR(0, 2),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5350,IR(0, 0),IR(13576, 32)/* ComputeDerivativeGroupLinearKHR */,IR(46, 1),IR(3, 1),IR(85, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5353,IR(0, 0),IR(13639, 25)/* RayTracingProvisionalKHR */,IR(0, 0),IR(3, 1),IR(28, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5357,IR(0, 0),IR(13664, 20)/* CooperativeMatrixNV */,IR(0, 0),IR(3, 1),IR(92, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5363,IR(0, 0),IR(13684, 33)/* FragmentShaderSampleInterlockEXT */,IR(0, 0),IR(3, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5372,IR(0, 0),IR(13717, 38)/* FragmentShaderShadingRateInterlockEXT */,IR(0, 0),IR(3, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5373,IR(0, 0),IR(9488, 19)/* ShaderSMBuiltinsNV */,IR(0, 0),IR(3, 1),IR(30, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5378,IR(0, 0),IR(13755, 32)/* FragmentShaderPixelInterlockEXT */,IR(0, 0),IR(3, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5379,IR(0, 0),IR(13787, 25)/* DemoteToHelperInvocation */,IR(47, 1),IR(3, 1),IR(94, 1),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5380,IR(0, 0),IR(13840, 23)/* DisplacementMicromapNV */,IR(0, 0),IR(3, 1),IR(95, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5381,IR(0, 0),IR(13863, 29)/* RayTracingOpacityMicromapKHR */,IR(48, 1),IR(3, 1),IR(96, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5383,IR(0, 0),IR(13921, 26)/* ShaderInvocationReorderNV */,IR(0, 0),IR(62, 1),IR(98, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5388,IR(0, 0),IR(13947, 27)/* ShaderInvocationReorderEXT */,IR(0, 0),IR(62, 1),IR(99, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5390,IR(0, 0),IR(13974, 18)/* BindlessTextureNV */,IR(0, 0),IR(1, 0),IR(100, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5391,IR(0, 0),IR(13992, 25)/* RayQueryPositionFetchKHR */,IR(0, 0),IR(3, 1),IR(90, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5394,IR(0, 0),IR(14017, 20)/* CooperativeVectorNV */,IR(0, 0),IR(1, 0),IR(101, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5404,IR(0, 0),IR(14037, 22)/* AtomicFloat16VectorNV */,IR(0, 0),IR(1, 0),IR(102, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5409,IR(0, 0),IR(9234, 33)/* RayTracingDisplacementMicromapNV */,IR(0, 0),IR(62, 1),IR(95, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5414,IR(0, 0),IR(14059, 18)/* RawAccessChainsNV */,IR(0, 0),IR(1, 0),IR(103, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5418,IR(0, 0),IR(9377, 28)/* RayTracingSpheresGeometryNV */,IR(0, 0),IR(1, 0),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5419,IR(0, 0),IR(9416, 39)/* RayTracingLinearSweptSpheresGeometryNV */,IR(0, 0),IR(1, 0),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5423,IR(0, 0),IR(14077, 20)/* PushConstantBanksNV */,IR(0, 0),IR(3, 1),IR(104, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5425,IR(0, 0),IR(14097, 14)/* LongVectorEXT */,IR(0, 0),IR(1, 0),IR(105, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5426,IR(0, 0),IR(14111, 23)/* Shader64BitIndexingEXT */,IR(0, 0),IR(1, 0),IR(106, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5429,IR(0, 0),IR(14134, 32)/* CooperativeMatrixConversionsEXT */,IR(0, 0),IR(1, 0),IR(107, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5430,IR(0, 0),IR(14166, 31)/* CooperativeMatrixReductionsEXT */,IR(49, 1),IR(1, 0),IR(108, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5431,IR(0, 0),IR(14227, 31)/* CooperativeMatrixConversionsNV */,IR(0, 0),IR(1, 0),IR(110, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5432,IR(0, 0),IR(14258, 41)/* CooperativeMatrixPerElementOperationsEXT */,IR(50, 1),IR(1, 0),IR(108, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5433,IR(0, 0),IR(14339, 36)/* CooperativeMatrixTensorAddressingNV */,IR(0, 0),IR(1, 0),IR(110, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5434,IR(0, 0),IR(14375, 30)/* CooperativeMatrixBlockLoadsNV */,IR(0, 0),IR(1, 0),IR(110, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5435,IR(0, 0),IR(14405, 28)/* CooperativeVectorTrainingNV */,IR(0, 0),IR(1, 0),IR(101, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5437,IR(0, 0),IR(9662, 41)/* RayTracingClusterAccelerationStructureNV */,IR(0, 0),IR(62, 1),IR(31, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5438,IR(0, 0),IR(14433, 34)/* CooperativeMatrixGetCoordinateEXT */,IR(0, 0),IR(1, 0),IR(107, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5439,IR(0, 0),IR(14467, 19)/* TensorAddressingNV */,IR(0, 0),IR(1, 0),IR(111, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5447,IR(0, 0),IR(14486, 32)/* CooperativeMatrixDecodeVectorNV */,IR(0, 0),IR(110, 1),IR(112, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5568,IR(0, 0),IR(14518, 21)/* SubgroupShuffleINTEL */,IR(0, 0),IR(1, 0),IR(113, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5569,IR(0, 0),IR(14539, 27)/* SubgroupBufferBlockIOINTEL */,IR(0, 0),IR(1, 0),IR(113, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5570,IR(0, 0),IR(14566, 26)/* SubgroupImageBlockIOINTEL */,IR(0, 0),IR(1, 0),IR(113, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5579,IR(0, 0),IR(14592, 31)/* SubgroupImageMediaBlockIOINTEL */,IR(0, 0),IR(1, 0),IR(114, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5582,IR(0, 0),IR(14623, 21)/* RoundToInfinityINTEL */,IR(0, 0),IR(1, 0),IR(115, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5583,IR(0, 0),IR(14644, 23)/* FloatingPointModeINTEL */,IR(0, 0),IR(1, 0),IR(115, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5584,IR(0, 0),IR(14667, 23)/* IntegerFunctions2INTEL */,IR(0, 0),IR(1, 0),IR(116, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5603,IR(0, 0),IR(14690, 22)/* FunctionPointersINTEL */,IR(0, 0),IR(1, 0),IR(117, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5604,IR(0, 0),IR(14712, 24)/* IndirectReferencesINTEL */,IR(0, 0),IR(1, 0),IR(117, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5606,IR(0, 0),IR(14736, 9)/* AsmINTEL */,IR(0, 0),IR(1, 0),IR(118, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5612,IR(0, 0),IR(14745, 23)/* AtomicFloat32MinMaxEXT */,IR(0, 0),IR(1, 0),IR(119, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5613,IR(0, 0),IR(14768, 23)/* AtomicFloat64MinMaxEXT */,IR(0, 0),IR(1, 0),IR(119, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5616,IR(0, 0),IR(14791, 23)/* AtomicFloat16MinMaxEXT */,IR(0, 0),IR(1, 0),IR(119, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5617,IR(0, 0),IR(14814, 19)/* VectorComputeINTEL */,IR(0, 0),IR(111, 1),IR(120, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5619,IR(0, 0),IR(14833, 15)/* VectorAnyINTEL */,IR(0, 0),IR(1, 0),IR(120, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5629,IR(0, 0),IR(14848, 16)/* ExpectAssumeKHR */,IR(0, 0),IR(1, 0),IR(121, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5696,IR(0, 0),IR(14864, 33)/* SubgroupAvcMotionEstimationINTEL */,IR(0, 0),IR(1, 0),IR(122, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5697,IR(0, 0),IR(14897, 38)/* SubgroupAvcMotionEstimationIntraINTEL */,IR(0, 0),IR(1, 0),IR(122, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5698,IR(0, 0),IR(14935, 39)/* SubgroupAvcMotionEstimationChromaINTEL */,IR(0, 0),IR(1, 0),IR(122, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5817,IR(0, 0),IR(14974, 25)/* VariableLengthArrayINTEL */,IR(0, 0),IR(1, 0),IR(123, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5821,IR(0, 0),IR(14999, 26)/* FunctionFloatControlINTEL */,IR(0, 0),IR(1, 0),IR(115, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5824,IR(0, 0),IR(15025, 27)/* FPGAMemoryAttributesALTERA */,IR(51, 1),IR(1, 0),IR(124, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5837,IR(0, 0),IR(15078, 20)/* FPFastMathModeINTEL */,IR(0, 0),IR(0, 1),IR(126, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5844,IR(0, 0),IR(15098, 33)/* ArbitraryPrecisionIntegersALTERA */,IR(52, 1),IR(1, 0),IR(127, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5845,IR(0, 0),IR(15163, 38)/* ArbitraryPrecisionFloatingPointALTERA */,IR(53, 1),IR(1, 0),IR(129, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5886,IR(0, 0),IR(15238, 30)/* UnstructuredLoopControlsINTEL */,IR(0, 0),IR(1, 0),IR(131, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5888,IR(0, 0),IR(15268, 23)/* FPGALoopControlsALTERA */,IR(54, 1),IR(1, 0),IR(132, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5892,IR(0, 0),IR(15313, 22)/* KernelAttributesINTEL */,IR(0, 0),IR(1, 0),IR(134, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5897,IR(0, 0),IR(15335, 26)/* FPGAKernelAttributesINTEL */,IR(0, 0),IR(1, 0),IR(134, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5898,IR(0, 0),IR(15361, 25)/* FPGAMemoryAccessesALTERA */,IR(55, 1),IR(1, 0),IR(135, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5904,IR(0, 0),IR(15410, 28)/* FPGAClusterAttributesALTERA */,IR(56, 1),IR(1, 0),IR(137, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5906,IR(0, 0),IR(15465, 15)/* LoopFuseALTERA */,IR(57, 1),IR(1, 0),IR(139, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5908,IR(0, 0),IR(15494, 21)/* FPGADSPControlALTERA */,IR(58, 1),IR(1, 0),IR(141, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5910,IR(0, 0),IR(15535, 26)/* MemoryAccessAliasingINTEL */,IR(0, 0),IR(1, 0),IR(143, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5916,IR(0, 0),IR(15561, 41)/* FPGAInvocationPipeliningAttributesALTERA */,IR(59, 1),IR(1, 0),IR(144, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5920,IR(0, 0),IR(15642, 25)/* FPGABufferLocationALTERA */,IR(60, 1),IR(1, 0),IR(146, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5922,IR(0, 0),IR(15691, 35)/* ArbitraryPrecisionFixedPointALTERA */,IR(61, 1),IR(1, 0),IR(148, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5935,IR(0, 0),IR(15760, 24)/* USMStorageClassesALTERA */,IR(62, 1),IR(1, 0),IR(150, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5939,IR(0, 0),IR(15807, 30)/* RuntimeAlignedAttributeALTERA */,IR(63, 1),IR(1, 0),IR(152, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5943,IR(0, 0),IR(15866, 14)/* IOPipesALTERA */,IR(64, 1),IR(1, 0),IR(154, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5945,IR(0, 0),IR(15893, 20)/* BlockingPipesALTERA */,IR(65, 1),IR(1, 0),IR(156, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5948,IR(0, 0),IR(15932, 14)/* FPGARegALTERA */,IR(66, 1),IR(1, 0),IR(158, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6016,IR(0, 0),IR(15959, 19)/* DotProductInputAll */,IR(67, 1),IR(1, 0),IR(160, 1),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6017,IR(0, 0),IR(16000, 22)/* DotProductInput4x8Bit */,IR(68, 1),IR(112, 1),IR(160, 1),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6018,IR(0, 0),IR(16047, 28)/* DotProductInput4x8BitPacked */,IR(69, 1),IR(1, 0),IR(160, 1),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6019,IR(0, 0),IR(16106, 11)/* DotProduct */,IR(70, 1),IR(1, 0),IR(160, 1),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6020,IR(0, 0),IR(9715, 15)/* RayCullMaskKHR */,IR(0, 0),IR(1, 0),IR(32, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6022,IR(0, 0),IR(10994, 21)/* CooperativeMatrixKHR */,IR(0, 0),IR(1, 0),IR(161, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6024,IR(0, 0),IR(16131, 24)/* ReplicatedCompositesEXT */,IR(0, 0),IR(1, 0),IR(162, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6025,IR(0, 0),IR(16155, 16)/* BitInstructions */,IR(0, 0),IR(1, 0),IR(163, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6026,IR(0, 0),IR(16171, 25)/* GroupNonUniformRotateKHR */,IR(0, 0),IR(79, 1),IR(164, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6029,IR(0, 0),IR(16196, 15)/* FloatControls2 */,IR(0, 0),IR(1, 0),IR(165, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6030,IR(0, 0),IR(16211, 7)/* FMAKHR */,IR(0, 0),IR(1, 0),IR(166, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6032,IR(0, 0),IR(16218, 42)/* RayTracingOpacityMicromapExecutionModeKHR */,IR(0, 0),IR(3, 1),IR(167, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6033,IR(0, 0),IR(16260, 20)/* AtomicFloat32AddEXT */,IR(0, 0),IR(1, 0),IR(168, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6034,IR(0, 0),IR(16280, 20)/* AtomicFloat64AddEXT */,IR(0, 0),IR(1, 0),IR(168, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6089,IR(0, 0),IR(16300, 20)/* LongCompositesINTEL */,IR(0, 0),IR(1, 0),IR(169, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6094,IR(0, 0),IR(16320, 11)/* OptNoneEXT */,IR(71, 1),IR(1, 0),IR(170, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6095,IR(0, 0),IR(16344, 20)/* AtomicFloat16AddEXT */,IR(0, 0),IR(1, 0),IR(172, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6114,IR(0, 0),IR(16364, 21)/* DebugInfoModuleINTEL */,IR(0, 0),IR(1, 0),IR(173, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6115,IR(0, 0),IR(16385, 24)/* BFloat16ConversionINTEL */,IR(0, 0),IR(1, 0),IR(174, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6141,IR(0, 0),IR(16409, 16)/* SplitBarrierEXT */,IR(72, 1),IR(1, 0),IR(175, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6144,IR(0, 0),IR(16443, 19)/* ArithmeticFenceEXT */,IR(0, 0),IR(1, 0),IR(177, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6150,IR(0, 0),IR(16462, 30)/* FPGAClusterAttributesV2ALTERA */,IR(73, 1),IR(113, 1),IR(137, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6161,IR(0, 0),IR(16521, 28)/* FPGAKernelAttributesv2INTEL */,IR(0, 0),IR(114, 1),IR(134, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6162,IR(0, 0),IR(16549, 19)/* TaskSequenceALTERA */,IR(74, 1),IR(1, 0),IR(178, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6169,IR(0, 0),IR(16586, 16)/* FPMaxErrorINTEL */,IR(0, 0),IR(1, 0),IR(180, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6171,IR(0, 0),IR(16602, 25)/* FPGALatencyControlALTERA */,IR(75, 1),IR(1, 0),IR(181, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6174,IR(0, 0),IR(16651, 29)/* FPGAArgumentInterfacesALTERA */,IR(76, 1),IR(1, 0),IR(183, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6185,IR(0, 0),IR(9787, 19)/* DeviceBarrierINTEL */,IR(0, 0),IR(1, 0),IR(185, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6187,IR(0, 0),IR(16708, 30)/* GlobalVariableHostAccessINTEL */,IR(0, 0),IR(1, 0),IR(186, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6189,IR(0, 0),IR(16738, 36)/* GlobalVariableFPGADecorationsALTERA */,IR(77, 1),IR(1, 0),IR(187, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6207,IR(0, 0),IR(16809, 28)/* SubgroupBitcastShuffleINTEL */,IR(0, 0),IR(1, 0),IR(189, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6209,IR(0, 0),IR(16837, 36)/* Float8MatrixMultiplyAccumulateINTEL */,IR(0, 0),IR(1, 0),IR(190, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6210,IR(0, 0),IR(16873, 36)/* Float4MatrixMultiplyAccumulateINTEL */,IR(0, 0),IR(1, 0),IR(191, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6215,IR(0, 0),IR(16909, 26)/* FloatConversionsFToFINTEL */,IR(0, 0),IR(1, 0),IR(192, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6216,IR(0, 0),IR(16935, 26)/* FloatConversionsFToSINTEL */,IR(0, 0),IR(1, 0),IR(192, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6220,IR(0, 0),IR(16961, 28)/* SubgroupBufferPrefetchINTEL */,IR(0, 0),IR(1, 0),IR(193, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6226,IR(0, 0),IR(16989, 22)/* BFloat16ArithmeticEXT */,IR(0, 0),IR(92, 1),IR(194, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6228,IR(0, 0),IR(17011, 23)/* Subgroup2DBlockIOINTEL */,IR(0, 0),IR(1, 0),IR(195, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6229,IR(0, 0),IR(17034, 30)/* Subgroup2DBlockTransformINTEL */,IR(0, 0),IR(115, 1),IR(195, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6230,IR(0, 0),IR(17064, 30)/* Subgroup2DBlockTransposeINTEL */,IR(0, 0),IR(115, 1),IR(195, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6236,IR(0, 0),IR(17094, 38)/* SubgroupMatrixMultiplyAccumulateINTEL */,IR(0, 0),IR(1, 0),IR(196, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6241,IR(0, 0),IR(17132, 28)/* TernaryBitwiseFunctionINTEL */,IR(0, 0),IR(1, 0),IR(197, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6243,IR(0, 0),IR(17160, 32)/* UntypedVariableLengthArrayINTEL */,IR(0, 0),IR(116, 2),IR(123, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6245,IR(0, 0),IR(17192, 21)/* SpecConditionalINTEL */,IR(0, 0),IR(1, 0),IR(198, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6246,IR(0, 0),IR(17213, 22)/* FunctionVariantsINTEL */,IR(0, 0),IR(118, 1),IR(198, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6255,IR(0, 0),IR(17235, 23)/* AtomicBFloat16AddINTEL */,IR(0, 0),IR(92, 1),IR(199, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6256,IR(0, 0),IR(17258, 26)/* AtomicBFloat16MinMaxINTEL */,IR(0, 0),IR(92, 1),IR(199, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6257,IR(0, 0),IR(17284, 18)/* PredicatedIOINTEL */,IR(0, 0),IR(1, 0),IR(200, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6260,IR(0, 0),IR(17302, 32)/* AtomicInt16CompareExchangeINTEL */,IR(0, 0),IR(119, 1),IR(199, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6261,IR(0, 0),IR(17334, 18)/* Int16AtomicsINTEL */,IR(0, 0),IR(120, 1),IR(199, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6262,IR(0, 0),IR(17352, 29)/* AtomicBFloat16LoadStoreINTEL */,IR(0, 0),IR(92, 1),IR(199, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6265,IR(0, 0),IR(17381, 23)/* RoundedDivideSqrtINTEL */,IR(0, 0),IR(1, 0),IR(201, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6266,IR(0, 0),IR(17404, 11)/* PauseINTEL */,IR(0, 0),IR(1, 0),IR(202, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6400,IR(0, 0),IR(17415, 26)/* GroupUniformArithmeticKHR */,IR(0, 0),IR(1, 0),IR(203, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6425,IR(0, 0),IR(17441, 27)/* TensorFloat32RoundingINTEL */,IR(0, 0),IR(1, 0),IR(204, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6427,IR(0, 0),IR(17468, 25)/* MaskedGatherScatterINTEL */,IR(0, 0),IR(1, 0),IR(205, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6441,IR(0, 0),IR(17493, 19)/* CacheControlsINTEL */,IR(0, 0),IR(1, 0),IR(206, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6460,IR(0, 0),IR(17512, 20)/* RegisterLimitsINTEL */,IR(0, 0),IR(1, 0),IR(207, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6528,IR(0, 0),IR(17532, 20)/* BindlessImagesINTEL */,IR(0, 0),IR(1, 0),IR(208, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6912,IR(0, 0),IR(17552, 33)/* DotProductFloat16AccFloat32VALVE */,IR(0, 0),IR(121, 1),IR(209, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6913,IR(0, 0),IR(17585, 33)/* DotProductFloat16AccFloat16VALVE */,IR(0, 0),IR(121, 1),IR(209, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6914,IR(0, 0),IR(17618, 27)/* DotProductBFloat16AccVALVE */,IR(0, 0),IR(92, 1),IR(209, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6915,IR(0, 0),IR(17645, 32)/* DotProductFloat8AccFloat32VALVE */,IR(0, 0),IR(122, 1),IR(209, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {7041,IR(0, 0),IR(17677, 17)/* IntrinsicSAMSUNG */,IR(0, 0),IR(1, 0),IR(210, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {0,IR(0, 0),IR(17694, 12)/* Unspecified */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {1,IR(0, 0),IR(17706, 8)/* Address */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {2,IR(0, 0),IR(17714, 8)/* Boolean */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {3,IR(0, 0),IR(17722, 6)/* Float */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {4,IR(0, 0),IR(17728, 7)/* Signed */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {5,IR(0, 0),IR(17735, 11)/* SignedChar */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {6,IR(0, 0),IR(17746, 9)/* Unsigned */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {7,IR(0, 0),IR(17755, 13)/* UnsignedChar */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {0,IR(0, 0),IR(17768, 6)/* Class */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE
  {1,IR(0, 0),IR(17774, 10)/* Structure */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE
  {2,IR(0, 0),IR(17784, 6)/* Union */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE
  {0,IR(0, 0),IR(17790, 15)/* ImportedModule */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY
  {1,IR(0, 0),IR(17805, 20)/* ImportedDeclaration */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {1,IR(0, 0),IR(17830, 16)/* FlagIsProtected */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {2,IR(0, 0),IR(17846, 14)/* FlagIsPrivate */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {3,IR(0, 0),IR(17860, 13)/* FlagIsPublic */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {4,IR(0, 0),IR(17873, 12)/* FlagIsLocal */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {8,IR(0, 0),IR(17885, 17)/* FlagIsDefinition */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {16,IR(0, 0),IR(17902, 12)/* FlagFwdDecl */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {32,IR(0, 0),IR(17914, 15)/* FlagArtificial */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {64,IR(0, 0),IR(17929, 13)/* FlagExplicit */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {128,IR(0, 0),IR(17942, 15)/* FlagPrototyped */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {256,IR(0, 0),IR(17957, 18)/* FlagObjectPointer */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {512,IR(0, 0),IR(17975, 17)/* FlagStaticMember */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {1024,IR(0, 0),IR(17992, 21)/* FlagIndirectVariable */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {2048,IR(0, 0),IR(18013, 20)/* FlagLValueReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {4096,IR(0, 0),IR(18033, 20)/* FlagRValueReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {8192,IR(0, 0),IR(18053, 16)/* FlagIsOptimized */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {16384,IR(0, 0),IR(18069, 16)/* FlagIsEnumClass */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {32768,IR(0, 0),IR(18085, 20)/* FlagTypePassByValue */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {65536,IR(0, 0),IR(18105, 24)/* FlagTypePassByReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {0,IR(0, 0),IR(18129, 6)/* Deref */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {1,IR(0, 0),IR(18135, 5)/* Plus */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {2,IR(0, 0),IR(18140, 6)/* Minus */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {3,IR(0, 1),IR(18179, 11)/* PlusUconst */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {4,IR(1, 2),IR(18190, 9)/* BitPiece */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {5,IR(0, 0),IR(18199, 5)/* Swap */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {6,IR(0, 0),IR(18204, 7)/* Xderef */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {7,IR(0, 0),IR(18211, 11)/* StackValue */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {8,IR(0, 1),IR(18222, 7)/* Constu */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {9,IR(1, 2),IR(18229, 9)/* Fragment */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {0,IR(0, 0),IR(18238, 10)/* ConstType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {1,IR(0, 0),IR(18248, 13)/* VolatileType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {2,IR(0, 0),IR(18261, 13)/* RestrictType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {3,IR(0, 0),IR(18274, 11)/* AtomicType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {0,IR(0, 0),IR(18285, 10)/* Float16NV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {1,IR(0, 0),IR(18295, 10)/* Float32NV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {2,IR(0, 0),IR(18305, 10)/* Float64NV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {3,IR(0, 0),IR(18315, 13)/* SignedInt8NV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {4,IR(0, 0),IR(18328, 14)/* SignedInt16NV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {5,IR(0, 0),IR(18342, 14)/* SignedInt32NV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {6,IR(0, 0),IR(18356, 14)/* SignedInt64NV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {7,IR(0, 0),IR(18370, 15)/* UnsignedInt8NV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {8,IR(0, 0),IR(18385, 16)/* UnsignedInt16NV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {9,IR(0, 0),IR(18401, 16)/* UnsignedInt32NV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {10,IR(0, 0),IR(18417, 16)/* UnsignedInt64NV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {1000491000,IR(0, 0),IR(18433, 19)/* SignedInt8PackedNV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {1000491001,IR(0, 0),IR(18452, 21)/* UnsignedInt8PackedNV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {1000491002,IR(0, 0),IR(18473, 12)/* FloatE4M3NV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {1000491003,IR(0, 0),IR(18485, 12)/* FloatE5M2NV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {0,IR(0, 0),IR(18497, 12)/* RowMajorKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {1,IR(0, 0),IR(18509, 15)/* ColumnMajorKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {4202,IR(0, 0),IR(18524, 25)/* RowBlockedInterleavedARM */,IR(0, 0),IR(123, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {4203,IR(0, 0),IR(18549, 28)/* ColumnBlockedInterleavedARM */,IR(0, 0),IR(123, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {0,IR(0, 0),IR(18577, 8)/* NoneKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {1,IR(0, 0),IR(18585, 27)/* MatrixASignedComponentsKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {2,IR(0, 0),IR(18612, 27)/* MatrixBSignedComponentsKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {4,IR(0, 0),IR(18639, 27)/* MatrixCSignedComponentsKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {8,IR(0, 0),IR(18666, 32)/* MatrixResultSignedComponentsKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {16,IR(0, 0),IR(18698, 26)/* SaturatingAccumulationKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {1,IR(0, 0),IR(18724, 4)/* Row */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE
  {2,IR(0, 0),IR(18728, 7)/* Column */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE
  {4,IR(0, 0),IR(18735, 4)/* 2x2 */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE
  {0,IR(0, 0),IR(18739, 11)/* MatrixAKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE
  {1,IR(0, 0),IR(18750, 11)/* MatrixBKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE
  {2,IR(0, 0),IR(18761, 21)/* MatrixAccumulatorKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE
  {0,IR(0, 0),IR(18782, 11)/* RowMajorNV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {1,IR(0, 0),IR(18793, 14)/* ColumnMajorNV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {2,IR(0, 0),IR(18807, 21)/* InferencingOptimalNV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {3,IR(0, 0),IR(18828, 18)/* TrainingOptimalNV */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {0,IR(0, 0),IR(17694, 12)/* Unspecified */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {1,IR(0, 0),IR(17706, 8)/* Address */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {2,IR(0, 0),IR(17714, 8)/* Boolean */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {4,IR(0, 0),IR(17722, 6)/* Float */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {5,IR(0, 0),IR(17728, 7)/* Signed */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {6,IR(0, 0),IR(17735, 11)/* SignedChar */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {7,IR(0, 0),IR(17746, 9)/* Unsigned */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {8,IR(0, 0),IR(17755, 13)/* UnsignedChar */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {0,IR(0, 0),IR(17768, 6)/* Class */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE
  {1,IR(0, 0),IR(17774, 10)/* Structure */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE
  {2,IR(0, 0),IR(17784, 6)/* Union */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {1,IR(0, 0),IR(17830, 16)/* FlagIsProtected */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {2,IR(0, 0),IR(17846, 14)/* FlagIsPrivate */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {3,IR(0, 0),IR(17860, 13)/* FlagIsPublic */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {4,IR(0, 0),IR(17873, 12)/* FlagIsLocal */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {8,IR(0, 0),IR(17885, 17)/* FlagIsDefinition */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {16,IR(0, 0),IR(17902, 12)/* FlagFwdDecl */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {32,IR(0, 0),IR(17914, 15)/* FlagArtificial */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {64,IR(0, 0),IR(17929, 13)/* FlagExplicit */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {128,IR(0, 0),IR(17942, 15)/* FlagPrototyped */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {256,IR(0, 0),IR(17957, 18)/* FlagObjectPointer */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {512,IR(0, 0),IR(17975, 17)/* FlagStaticMember */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {1024,IR(0, 0),IR(17992, 21)/* FlagIndirectVariable */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {2048,IR(0, 0),IR(18013, 20)/* FlagLValueReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {4096,IR(0, 0),IR(18033, 20)/* FlagRValueReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {8192,IR(0, 0),IR(18053, 16)/* FlagIsOptimized */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {0,IR(0, 0),IR(18129, 6)/* Deref */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {1,IR(0, 0),IR(18135, 5)/* Plus */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {2,IR(0, 0),IR(18140, 6)/* Minus */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {3,IR(0, 1),IR(18179, 11)/* PlusUconst */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {4,IR(1, 2),IR(18190, 9)/* BitPiece */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {5,IR(0, 0),IR(18199, 5)/* Swap */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {6,IR(0, 0),IR(18204, 7)/* Xderef */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {7,IR(0, 0),IR(18211, 11)/* StackValue */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {8,IR(0, 1),IR(18222, 7)/* Constu */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {0,IR(0, 0),IR(18238, 10)/* ConstType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER
  {1,IR(0, 0),IR(18248, 13)/* VolatileType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER
  {2,IR(0, 0),IR(18261, 13)/* RestrictType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER
  {0,IR(0, 0),IR(18846, 17)/* RelaxedPrecision */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {1,IR(0, 1),IR(18863, 7)/* SpecId */,IR(0, 0),IR(124, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {2,IR(0, 0),IR(18870, 6)/* Block */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {3,IR(0, 0),IR(18876, 12)/* BufferBlock */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),SPV_SPIRV_VERSION_WORD(1,3)}, // SPV_OPERAND_TYPE_DECORATION
  {4,IR(0, 0),IR(18888, 9)/* RowMajor */,IR(0, 0),IR(69, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5,IR(0, 0),IR(18897, 9)/* ColMajor */,IR(0, 0),IR(69, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6,IR(0, 1),IR(18906, 12)/* ArrayStride */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {7,IR(0, 1),IR(18918, 13)/* MatrixStride */,IR(0, 0),IR(69, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {8,IR(0, 0),IR(18931, 11)/* GLSLShared */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {9,IR(0, 0),IR(18942, 11)/* GLSLPacked */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {10,IR(0, 0),IR(18953, 8)/* CPacked */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {11,IR(3, 1),IR(18987, 8)/* BuiltIn */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {13,IR(0, 0),IR(18995, 14)/* NoPerspective */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {14,IR(0, 0),IR(19009, 5)/* Flat */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {15,IR(0, 0),IR(19014, 6)/* Patch */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {16,IR(0, 0),IR(19020, 9)/* Centroid */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {17,IR(0, 0),IR(19029, 7)/* Sample */,IR(0, 0),IR(25, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {18,IR(0, 0),IR(19036, 10)/* Invariant */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {19,IR(0, 0),IR(19046, 9)/* Restrict */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {20,IR(0, 0),IR(19055, 8)/* Aliased */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {21,IR(0, 0),IR(19063, 9)/* Volatile */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {22,IR(0, 0),IR(19072, 9)/* Constant */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {23,IR(0, 0),IR(19081, 9)/* Coherent */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {24,IR(0, 0),IR(19090, 12)/* NonWritable */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {25,IR(0, 0),IR(19102, 12)/* NonReadable */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {26,IR(0, 0),IR(19114, 8)/* Uniform */,IR(0, 0),IR(126, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {27,IR(4, 1),IR(19148, 10)/* UniformId */,IR(0, 0),IR(126, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {28,IR(0, 0),IR(19158, 20)/* SaturatedConversion */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {29,IR(0, 1),IR(19178, 7)/* Stream */,IR(0, 0),IR(128, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {30,IR(0, 1),IR(19185, 9)/* Location */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {31,IR(0, 1),IR(19194, 10)/* Component */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {32,IR(0, 1),IR(19204, 6)/* Index */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {33,IR(0, 1),IR(19210, 8)/* Binding */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {34,IR(0, 1),IR(19218, 14)/* DescriptorSet */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {35,IR(0, 1),IR(19232, 7)/* Offset */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {36,IR(0, 1),IR(19239, 10)/* XfbBuffer */,IR(0, 0),IR(129, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {37,IR(0, 1),IR(19249, 10)/* XfbStride */,IR(0, 0),IR(129, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {38,IR(5, 1),IR(19305, 14)/* FuncParamAttr */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {39,IR(6, 1),IR(19353, 15)/* FPRoundingMode */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {40,IR(7, 1),IR(19403, 15)/* FPFastMathMode */,IR(0, 0),IR(130, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {41,IR(8, 2),IR(19480, 18)/* LinkageAttributes */,IR(0, 0),IR(96, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {42,IR(0, 0),IR(19498, 14)/* NoContraction */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {43,IR(0, 1),IR(19512, 21)/* InputAttachmentIndex */,IR(0, 0),IR(101, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {44,IR(0, 1),IR(19533, 10)/* Alignment */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {45,IR(0, 1),IR(19543, 14)/* MaxByteOffset */,IR(0, 0),IR(1, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {46,IR(10, 1),IR(19577, 12)/* AlignmentId */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,2),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {47,IR(10, 1),IR(19589, 16)/* MaxByteOffsetId */,IR(0, 0),IR(1, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,2),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4216,IR(0, 0),IR(19605, 44)/* SaturatedToLargestFloat8NormalConversionEXT */,IR(0, 0),IR(122, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4469,IR(0, 0),IR(19649, 13)/* NoSignedWrap */,IR(0, 0),IR(1, 0),IR(211, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4470,IR(0, 0),IR(19662, 15)/* NoUnsignedWrap */,IR(0, 0),IR(1, 0),IR(211, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4487,IR(0, 0),IR(19677, 18)/* WeightTextureQCOM */,IR(0, 0),IR(1, 0),IR(53, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4488,IR(0, 0),IR(19695, 22)/* BlockMatchTextureQCOM */,IR(0, 0),IR(1, 0),IR(53, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4499,IR(0, 0),IR(19717, 22)/* BlockMatchSamplerQCOM */,IR(0, 0),IR(1, 0),IR(56, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4999,IR(0, 0),IR(19739, 18)/* ExplicitInterpAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5019,IR(10, 1),IR(19757, 32)/* NodeSharesPayloadLimitsWithAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5020,IR(10, 1),IR(19789, 20)/* NodeMaxPayloadsAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5078,IR(0, 0),IR(19809, 23)/* TrackFinishWritingAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5091,IR(10, 1),IR(19832, 20)/* PayloadNodeNameAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5098,IR(10, 1),IR(19852, 25)/* PayloadNodeBaseIndexAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5099,IR(0, 0),IR(19877, 27)/* PayloadNodeSparseArrayAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5100,IR(10, 1),IR(19904, 25)/* PayloadNodeArraySizeAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5105,IR(0, 0),IR(19929, 28)/* PayloadDispatchIndirectAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5124,IR(10, 1),IR(19957, 17)/* ArrayStrideIdEXT */,IR(0, 0),IR(44, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5125,IR(10, 1),IR(19974, 12)/* OffsetIdEXT */,IR(0, 0),IR(44, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5145,IR(0, 0),IR(19986, 14)/* UTFEncodedKHR */,IR(0, 0),IR(132, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5248,IR(0, 0),IR(20000, 19)/* OverrideCoverageNV */,IR(0, 0),IR(133, 1),IR(78, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5250,IR(0, 0),IR(20019, 14)/* PassthroughNV */,IR(0, 0),IR(134, 1),IR(79, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5252,IR(0, 0),IR(20033, 19)/* ViewportRelativeNV */,IR(0, 0),IR(100, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5256,IR(0, 1),IR(20052, 28)/* SecondaryViewportRelativeNV */,IR(0, 0),IR(48, 1),IR(14, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5271,IR(0, 0),IR(20080, 16)/* PerPrimitiveEXT */,IR(78, 1),IR(135, 2),IR(212, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5272,IR(0, 0),IR(20111, 10)/* PerViewNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5273,IR(0, 0),IR(20121, 10)/* PerTaskNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5285,IR(0, 0),IR(20131, 13)/* PerVertexKHR */,IR(79, 1),IR(53, 1),IR(19, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5300,IR(0, 0),IR(20156, 11)/* NonUniform */,IR(80, 1),IR(103, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5355,IR(0, 0),IR(20181, 16)/* RestrictPointer */,IR(81, 1),IR(2, 1),IR(0, 2),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5356,IR(0, 0),IR(20216, 15)/* AliasedPointer */,IR(82, 1),IR(2, 1),IR(0, 2),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5358,IR(0, 1),IR(20249, 15)/* MemberOffsetNV */,IR(0, 0),IR(137, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5386,IR(0, 0),IR(20264, 30)/* HitObjectShaderRecordBufferNV */,IR(0, 0),IR(138, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5389,IR(0, 0),IR(20294, 31)/* HitObjectShaderRecordBufferEXT */,IR(0, 0),IR(139, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5397,IR(0, 1),IR(20325, 7)/* BankNV */,IR(0, 0),IR(137, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5398,IR(0, 0),IR(20332, 18)/* BindlessSamplerNV */,IR(0, 0),IR(140, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5399,IR(0, 0),IR(20350, 16)/* BindlessImageNV */,IR(0, 0),IR(140, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5400,IR(0, 0),IR(20366, 15)/* BoundSamplerNV */,IR(0, 0),IR(140, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5401,IR(0, 0),IR(20381, 13)/* BoundImageNV */,IR(0, 0),IR(140, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5440,IR(0, 0),IR(20394, 30)/* CooperativeMatrixTransposeEXT */,IR(0, 0),IR(141, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5599,IR(0, 1),IR(20424, 14)/* SIMTCallINTEL */,IR(0, 0),IR(142, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5602,IR(0, 0),IR(20438, 26)/* ReferencedIndirectlyINTEL */,IR(0, 0),IR(143, 1),IR(117, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5607,IR(11, 1),IR(20464, 13)/* ClobberINTEL */,IR(0, 0),IR(144, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5608,IR(0, 0),IR(20477, 17)/* SideEffectsINTEL */,IR(0, 0),IR(144, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5624,IR(0, 0),IR(20494, 27)/* VectorComputeVariableINTEL */,IR(0, 0),IR(142, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5625,IR(0, 1),IR(20521, 21)/* FuncParamIOKindINTEL */,IR(0, 0),IR(142, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5626,IR(0, 0),IR(20542, 27)/* VectorComputeFunctionINTEL */,IR(0, 0),IR(142, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5627,IR(0, 0),IR(20569, 15)/* StackCallINTEL */,IR(0, 0),IR(142, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5628,IR(0, 1),IR(20584, 26)/* GlobalVariableOffsetINTEL */,IR(0, 0),IR(142, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5634,IR(10, 1),IR(20610, 14)/* CounterBuffer */,IR(83, 1),IR(1, 0),IR(214, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5635,IR(11, 1),IR(20648, 13)/* UserSemantic */,IR(84, 1),IR(1, 0),IR(214, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5636,IR(11, 1),IR(20680, 15)/* UserTypeGOOGLE */,IR(0, 0),IR(1, 0),IR(215, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5822,IR(12, 2),IR(20695, 26)/* FunctionRoundingModeINTEL */,IR(0, 0),IR(145, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5823,IR(14, 2),IR(20752, 24)/* FunctionDenormModeINTEL */,IR(0, 0),IR(145, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5825,IR(0, 0),IR(20776, 15)/* RegisterALTERA */,IR(85, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5826,IR(11, 1),IR(20805, 13)/* MemoryALTERA */,IR(86, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5827,IR(0, 1),IR(20830, 15)/* NumbanksALTERA */,IR(87, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5828,IR(0, 1),IR(20859, 16)/* BankwidthALTERA */,IR(88, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5829,IR(0, 1),IR(20890, 23)/* MaxPrivateCopiesALTERA */,IR(89, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5830,IR(0, 0),IR(20935, 17)/* SinglepumpALTERA */,IR(90, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5831,IR(0, 0),IR(20968, 17)/* DoublepumpALTERA */,IR(91, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5832,IR(0, 1),IR(21001, 20)/* MaxReplicatesALTERA */,IR(92, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5833,IR(0, 0),IR(21040, 21)/* SimpleDualPortALTERA */,IR(93, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5834,IR(16, 2),IR(21081, 12)/* MergeALTERA */,IR(94, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5835,IR(18, 1),IR(21146, 15)/* BankBitsALTERA */,IR(95, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5836,IR(0, 1),IR(21175, 21)/* ForcePow2DepthALTERA */,IR(96, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5883,IR(0, 1),IR(21216, 17)/* StridesizeALTERA */,IR(97, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5884,IR(0, 1),IR(21249, 15)/* WordsizeALTERA */,IR(98, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5885,IR(0, 0),IR(21278, 19)/* TrueDualPortALTERA */,IR(99, 1),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5899,IR(0, 0),IR(21315, 20)/* BurstCoalesceALTERA */,IR(100, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5900,IR(0, 1),IR(21354, 16)/* CacheSizeALTERA */,IR(101, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5901,IR(0, 0),IR(21385, 29)/* DontStaticallyCoalesceALTERA */,IR(102, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5902,IR(0, 1),IR(21442, 15)/* PrefetchALTERA */,IR(103, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5905,IR(0, 0),IR(21471, 18)/* StallEnableALTERA */,IR(104, 1),IR(113, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5907,IR(0, 0),IR(21506, 26)/* FuseLoopsInFunctionALTERA */,IR(105, 1),IR(148, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5909,IR(1, 2),IR(21557, 20)/* MathOpDSPModeALTERA */,IR(106, 1),IR(149, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5914,IR(10, 1),IR(21596, 16)/* AliasScopeINTEL */,IR(0, 0),IR(150, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5915,IR(10, 1),IR(21612, 13)/* NoAliasINTEL */,IR(0, 0),IR(150, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5917,IR(0, 1),IR(21625, 25)/* InitiationIntervalALTERA */,IR(107, 1),IR(151, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5918,IR(0, 1),IR(21674, 21)/* MaxConcurrencyALTERA */,IR(108, 1),IR(151, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5919,IR(0, 1),IR(21715, 21)/* PipelineEnableALTERA */,IR(109, 1),IR(151, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5921,IR(0, 1),IR(21756, 21)/* BufferLocationALTERA */,IR(110, 1),IR(152, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5944,IR(0, 1),IR(21797, 20)/* IOPipeStorageALTERA */,IR(111, 1),IR(153, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6080,IR(19, 2),IR(21870, 31)/* FunctionFloatingPointModeINTEL */,IR(0, 0),IR(145, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6085,IR(0, 0),IR(21901, 25)/* SingleElementVectorINTEL */,IR(0, 0),IR(142, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6087,IR(0, 0),IR(21926, 35)/* VectorComputeCallableFunctionINTEL */,IR(0, 0),IR(142, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6140,IR(0, 0),IR(21961, 18)/* MediaBlockIOINTEL */,IR(0, 0),IR(142, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6151,IR(0, 0),IR(21979, 16)/* StallFreeALTERA */,IR(112, 1),IR(154, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6170,IR(21, 1),IR(22041, 26)/* FPMaxErrorDecorationINTEL */,IR(0, 0),IR(155, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6172,IR(0, 1),IR(22067, 26)/* LatencyControlLabelALTERA */,IR(113, 1),IR(156, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6173,IR(22, 3),IR(22118, 31)/* LatencyControlConstraintALTERA */,IR(114, 1),IR(156, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6175,IR(0, 0),IR(22179, 28)/* ConduitKernelArgumentALTERA */,IR(115, 1),IR(157, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6176,IR(0, 0),IR(22234, 32)/* RegisterMapKernelArgumentALTERA */,IR(116, 1),IR(157, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6177,IR(0, 1),IR(22297, 34)/* MMHostInterfaceAddressWidthALTERA */,IR(117, 1),IR(157, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6178,IR(0, 1),IR(22364, 31)/* MMHostInterfaceDataWidthALTERA */,IR(118, 1),IR(157, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6179,IR(0, 1),IR(22425, 29)/* MMHostInterfaceLatencyALTERA */,IR(119, 1),IR(157, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6180,IR(25, 1),IR(22516, 35)/* MMHostInterfaceReadWriteModeALTERA */,IR(120, 1),IR(157, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6181,IR(0, 1),IR(22585, 30)/* MMHostInterfaceMaxBurstALTERA */,IR(121, 1),IR(157, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6182,IR(0, 1),IR(22644, 33)/* MMHostInterfaceWaitRequestALTERA */,IR(122, 1),IR(157, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6183,IR(0, 0),IR(22709, 27)/* StableKernelArgumentALTERA */,IR(123, 1),IR(157, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6188,IR(26, 2),IR(22801, 16)/* HostAccessINTEL */,IR(0, 0),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6190,IR(28, 1),IR(22864, 15)/* InitModeALTERA */,IR(124, 1),IR(159, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6191,IR(0, 1),IR(22893, 29)/* ImplementInRegisterMapALTERA */,IR(125, 1),IR(159, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6247,IR(10, 1),IR(22950, 17)/* ConditionalINTEL */,IR(0, 0),IR(118, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6442,IR(29, 2),IR(23003, 22)/* CacheControlLoadINTEL */,IR(0, 0),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6443,IR(31, 2),IR(23062, 23)/* CacheControlStoreINTEL */,IR(0, 0),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {7040,IR(0, 1),IR(17677, 17)/* IntrinsicSAMSUNG */,IR(0, 0),IR(161, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {0,IR(0, 0),IR(23085, 3)/* 1D */,IR(0, 0),IR(75, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {1,IR(0, 0),IR(23088, 3)/* 2D */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {2,IR(0, 0),IR(23091, 3)/* 3D */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {3,IR(0, 0),IR(23094, 5)/* Cube */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {4,IR(0, 0),IR(23099, 5)/* Rect */,IR(0, 0),IR(74, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {5,IR(0, 0),IR(23104, 7)/* Buffer */,IR(0, 0),IR(76, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {6,IR(0, 0),IR(23111, 12)/* SubpassData */,IR(0, 0),IR(101, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {4173,IR(0, 0),IR(23123, 17)/* TileImageDataEXT */,IR(0, 0),IR(162, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {0,IR(0, 1),IR(23140, 12)/* Invocations */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {1,IR(0, 0),IR(23152, 13)/* SpacingEqual */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {2,IR(0, 0),IR(23165, 22)/* SpacingFractionalEven */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {3,IR(0, 0),IR(23187, 21)/* SpacingFractionalOdd */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4,IR(0, 0),IR(23208, 14)/* VertexOrderCw */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5,IR(0, 0),IR(23222, 15)/* VertexOrderCcw */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6,IR(0, 0),IR(23237, 19)/* PixelCenterInteger */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {7,IR(0, 0),IR(23256, 16)/* OriginUpperLeft */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {8,IR(0, 0),IR(23272, 16)/* OriginLowerLeft */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {9,IR(0, 0),IR(23288, 19)/* EarlyFragmentTests */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {10,IR(0, 0),IR(23307, 10)/* PointMode */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {11,IR(0, 0),IR(23317, 4)/* Xfb */,IR(0, 0),IR(129, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {12,IR(0, 0),IR(23321, 15)/* DepthReplacing */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {14,IR(0, 0),IR(23336, 13)/* DepthGreater */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {15,IR(0, 0),IR(23349, 10)/* DepthLess */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {16,IR(0, 0),IR(23359, 15)/* DepthUnchanged */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {17,IR(22, 3),IR(23374, 10)/* LocalSize */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {18,IR(22, 3),IR(23384, 14)/* LocalSizeHint */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {19,IR(0, 0),IR(23398, 12)/* InputPoints */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {20,IR(0, 0),IR(23410, 11)/* InputLines */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {21,IR(0, 0),IR(23421, 20)/* InputLinesAdjacency */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {22,IR(0, 0),IR(23441, 10)/* Triangles */,IR(0, 0),IR(12, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {23,IR(0, 0),IR(23451, 24)/* InputTrianglesAdjacency */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {24,IR(0, 0),IR(23475, 6)/* Quads */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {25,IR(0, 0),IR(23481, 9)/* Isolines */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {26,IR(0, 1),IR(23490, 15)/* OutputVertices */,IR(0, 0),IR(163, 4),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {27,IR(0, 0),IR(23505, 13)/* OutputPoints */,IR(0, 0),IR(167, 3),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {28,IR(0, 0),IR(23518, 16)/* OutputLineStrip */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {29,IR(0, 0),IR(23534, 20)/* OutputTriangleStrip */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {30,IR(0, 1),IR(23554, 12)/* VecTypeHint */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {31,IR(0, 0),IR(23566, 15)/* ContractionOff */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {33,IR(0, 0),IR(23581, 12)/* Initializer */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {34,IR(0, 0),IR(23593, 10)/* Finalizer */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {35,IR(0, 1),IR(7079, 13)/* SubgroupSize */,IR(0, 0),IR(170, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {36,IR(0, 1),IR(23603, 22)/* SubgroupsPerWorkgroup */,IR(0, 0),IR(170, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {37,IR(10, 1),IR(23625, 24)/* SubgroupsPerWorkgroupId */,IR(0, 0),IR(170, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,2),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {38,IR(33, 3),IR(23649, 12)/* LocalSizeId */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,2),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {39,IR(33, 3),IR(23661, 16)/* LocalSizeHintId */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,2),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4169,IR(0, 0),IR(23677, 34)/* NonCoherentColorAttachmentReadEXT */,IR(0, 0),IR(162, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4170,IR(0, 0),IR(23711, 34)/* NonCoherentDepthAttachmentReadEXT */,IR(0, 0),IR(171, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4171,IR(0, 0),IR(23745, 36)/* NonCoherentStencilAttachmentReadEXT */,IR(0, 0),IR(172, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4421,IR(0, 0),IR(23781, 30)/* SubgroupUniformControlFlowKHR */,IR(0, 0),IR(3, 1),IR(216, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4446,IR(0, 0),IR(23811, 18)/* PostDepthCoverage */,IR(0, 0),IR(173, 1),IR(46, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4459,IR(0, 1),IR(11540, 15)/* DenormPreserve */,IR(0, 0),IR(174, 1),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4460,IR(0, 1),IR(11555, 18)/* DenormFlushToZero */,IR(0, 0),IR(175, 1),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4461,IR(0, 1),IR(11573, 25)/* SignedZeroInfNanPreserve */,IR(0, 0),IR(176, 1),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4462,IR(0, 1),IR(11598, 16)/* RoundingModeRTE */,IR(0, 0),IR(177, 1),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4463,IR(0, 1),IR(11614, 16)/* RoundingModeRTZ */,IR(0, 0),IR(178, 1),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4489,IR(0, 0),IR(23829, 34)/* NonCoherentTileAttachmentReadQCOM */,IR(0, 0),IR(41, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4490,IR(22, 3),IR(23863, 20)/* TileShadingRateQCOM */,IR(0, 0),IR(41, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4507,IR(0, 0),IR(23883, 21)/* SubgroupSizeHalfQCOM */,IR(0, 0),IR(179, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4508,IR(0, 0),IR(23904, 21)/* SubgroupSizeFullQCOM */,IR(0, 0),IR(179, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5017,IR(0, 0),IR(23925, 29)/* EarlyAndLateFragmentTestsAMD */,IR(0, 0),IR(3, 1),IR(217, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5027,IR(0, 0),IR(23954, 23)/* StencilRefReplacingEXT */,IR(0, 0),IR(42, 1),IR(11, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5069,IR(0, 0),IR(23977, 15)/* CoalescingAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5070,IR(10, 1),IR(23992, 15)/* IsApiEntryAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5071,IR(10, 1),IR(24007, 21)/* MaxNodeRecursionAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5072,IR(33, 3),IR(24028, 24)/* StaticNumWorkgroupsAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5073,IR(10, 1),IR(7972, 16)/* ShaderIndexAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5077,IR(33, 3),IR(24052, 21)/* MaxNumWorkgroupsAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5079,IR(0, 0),IR(24073, 28)/* StencilRefUnchangedFrontAMD */,IR(0, 0),IR(42, 1),IR(218, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5080,IR(0, 0),IR(24101, 26)/* StencilRefGreaterFrontAMD */,IR(0, 0),IR(42, 1),IR(218, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5081,IR(0, 0),IR(24127, 23)/* StencilRefLessFrontAMD */,IR(0, 0),IR(42, 1),IR(218, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5082,IR(0, 0),IR(24150, 27)/* StencilRefUnchangedBackAMD */,IR(0, 0),IR(42, 1),IR(218, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5083,IR(0, 0),IR(24177, 25)/* StencilRefGreaterBackAMD */,IR(0, 0),IR(42, 1),IR(218, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5084,IR(0, 0),IR(24202, 22)/* StencilRefLessBackAMD */,IR(0, 0),IR(42, 1),IR(218, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5088,IR(0, 0),IR(24224, 19)/* QuadDerivativesKHR */,IR(0, 0),IR(180, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5089,IR(0, 0),IR(24243, 20)/* RequireFullQuadsKHR */,IR(0, 0),IR(180, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5102,IR(36, 2),IR(24263, 20)/* SharesInputWithAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5157,IR(0, 0),IR(24283, 20)/* ArithmeticPoisonKHR */,IR(0, 0),IR(181, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5269,IR(0, 0),IR(24303, 15)/* OutputLinesEXT */,IR(126, 1),IR(135, 2),IR(212, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5270,IR(0, 1),IR(24332, 20)/* OutputPrimitivesEXT */,IR(127, 1),IR(135, 2),IR(212, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5289,IR(0, 0),IR(24371, 24)/* DerivativeGroupQuadsKHR */,IR(128, 1),IR(182, 1),IR(85, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5290,IR(0, 0),IR(24418, 25)/* DerivativeGroupLinearKHR */,IR(129, 1),IR(183, 1),IR(85, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5298,IR(0, 0),IR(24467, 19)/* OutputTrianglesEXT */,IR(130, 1),IR(135, 2),IR(212, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5366,IR(0, 0),IR(24504, 25)/* PixelInterlockOrderedEXT */,IR(0, 0),IR(184, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5367,IR(0, 0),IR(24529, 27)/* PixelInterlockUnorderedEXT */,IR(0, 0),IR(184, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5368,IR(0, 0),IR(24556, 26)/* SampleInterlockOrderedEXT */,IR(0, 0),IR(185, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5369,IR(0, 0),IR(24582, 28)/* SampleInterlockUnorderedEXT */,IR(0, 0),IR(185, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5370,IR(0, 0),IR(24610, 31)/* ShadingRateInterlockOrderedEXT */,IR(0, 0),IR(186, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5371,IR(0, 0),IR(24641, 33)/* ShadingRateInterlockUnorderedEXT */,IR(0, 0),IR(186, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5427,IR(0, 0),IR(14111, 23)/* Shader64BitIndexingEXT */,IR(0, 0),IR(187, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5618,IR(0, 1),IR(24674, 27)/* SharedLocalMemorySizeINTEL */,IR(0, 0),IR(142, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5620,IR(0, 1),IR(24701, 21)/* RoundingModeRTPINTEL */,IR(0, 0),IR(188, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5621,IR(0, 1),IR(24722, 21)/* RoundingModeRTNINTEL */,IR(0, 0),IR(188, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5622,IR(0, 1),IR(24743, 26)/* FloatingPointModeALTINTEL */,IR(0, 0),IR(188, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5623,IR(0, 1),IR(24769, 27)/* FloatingPointModeIEEEINTEL */,IR(0, 0),IR(188, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5893,IR(22, 3),IR(24796, 22)/* MaxWorkgroupSizeINTEL */,IR(0, 0),IR(189, 1),IR(134, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5894,IR(0, 1),IR(24818, 16)/* MaxWorkDimINTEL */,IR(0, 0),IR(189, 1),IR(134, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5895,IR(0, 0),IR(24834, 20)/* NoGlobalOffsetINTEL */,IR(0, 0),IR(189, 1),IR(134, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5896,IR(0, 1),IR(24854, 22)/* NumSIMDWorkitemsINTEL */,IR(0, 0),IR(114, 1),IR(134, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5903,IR(0, 1),IR(24876, 28)/* SchedulerTargetFmaxMhzINTEL */,IR(0, 0),IR(114, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6023,IR(0, 0),IR(24904, 24)/* MaximallyReconvergesKHR */,IR(0, 0),IR(3, 1),IR(220, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6028,IR(36, 2),IR(24928, 18)/* FPFastMathDefault */,IR(0, 0),IR(190, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6031,IR(10, 1),IR(24946, 21)/* OpacityMicromapIdKHR */,IR(0, 0),IR(191, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6154,IR(0, 1),IR(24967, 24)/* StreamingInterfaceINTEL */,IR(0, 0),IR(114, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6160,IR(0, 1),IR(24991, 26)/* RegisterMapInterfaceINTEL */,IR(0, 0),IR(192, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6417,IR(0, 1),IR(25017, 23)/* NamedBarrierCountINTEL */,IR(0, 0),IR(142, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6461,IR(0, 1),IR(25040, 22)/* MaximumRegistersINTEL */,IR(0, 0),IR(193, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6462,IR(10, 1),IR(25062, 24)/* MaximumRegistersIdINTEL */,IR(0, 0),IR(193, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6463,IR(38, 1),IR(25137, 27)/* NamedMaximumRegistersINTEL */,IR(0, 0),IR(193, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {0,IR(0, 0),IR(25164, 7)/* Vertex */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {1,IR(0, 0),IR(25171, 20)/* TessellationControl */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {2,IR(0, 0),IR(25191, 23)/* TessellationEvaluation */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {3,IR(0, 0),IR(6560, 9)/* Geometry */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {4,IR(0, 0),IR(18229, 9)/* Fragment */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5,IR(0, 0),IR(25214, 10)/* GLCompute */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {6,IR(0, 0),IR(6251, 7)/* Kernel */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5267,IR(0, 0),IR(25224, 7)/* TaskNV */,IR(0, 0),IR(52, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5268,IR(0, 0),IR(25231, 7)/* MeshNV */,IR(0, 0),IR(52, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5313,IR(0, 0),IR(25238, 17)/* RayGenerationKHR */,IR(131, 1),IR(56, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5314,IR(0, 0),IR(25271, 16)/* IntersectionKHR */,IR(132, 1),IR(56, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5315,IR(0, 0),IR(25302, 10)/* AnyHitKHR */,IR(133, 1),IR(56, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5316,IR(0, 0),IR(25321, 14)/* ClosestHitKHR */,IR(134, 1),IR(56, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5317,IR(0, 0),IR(25348, 8)/* MissKHR */,IR(135, 1),IR(56, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5318,IR(0, 0),IR(25363, 12)/* CallableKHR */,IR(136, 1),IR(56, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5364,IR(0, 0),IR(25386, 8)/* TaskEXT */,IR(0, 0),IR(55, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5365,IR(0, 0),IR(25394, 8)/* MeshEXT */,IR(0, 0),IR(55, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {0,IR(0, 0),IR(25402, 9)/* Preserve */,IR(0, 0),IR(145, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPDENORM_MODE
  {1,IR(0, 0),IR(25411, 12)/* FlushToZero */,IR(0, 0),IR(145, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPDENORM_MODE
  {0,IR(0, 0),IR(25423, 12)/* BFloat16KHR */,IR(0, 0),IR(92, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4214,IR(0, 0),IR(25435, 14)/* Float8E4M3EXT */,IR(0, 0),IR(122, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4215,IR(0, 0),IR(25449, 14)/* Float8E5M2EXT */,IR(0, 0),IR(122, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4223,IR(0, 0),IR(25463, 14)/* Float6E2M3EXT */,IR(0, 0),IR(194, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4224,IR(0, 0),IR(25477, 14)/* Float6E3M2EXT */,IR(0, 0),IR(194, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4225,IR(0, 0),IR(25491, 14)/* Float4E2M1EXT */,IR(0, 0),IR(195, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4226,IR(0, 0),IR(11035, 22)/* Float8UnsignedE8M0EXT */,IR(0, 0),IR(196, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4227,IR(0, 0),IR(11057, 10)/* MXInt8EXT */,IR(0, 0),IR(197, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {0,IR(0, 0),IR(25505, 5)/* IEEE */,IR(0, 0),IR(145, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPOPERATION_MODE
  {1,IR(0, 0),IR(25510, 4)/* ALT */,IR(0, 0),IR(145, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPOPERATION_MODE
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {1,IR(0, 0),IR(25514, 7)/* NotNaN */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {2,IR(0, 0),IR(25521, 7)/* NotInf */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {4,IR(0, 0),IR(25528, 4)/* NSZ */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {8,IR(0, 0),IR(25532, 11)/* AllowRecip */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {16,IR(0, 0),IR(25543, 5)/* Fast */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {65536,IR(0, 0),IR(25548, 14)/* AllowContract */,IR(137, 1),IR(198, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {131072,IR(0, 0),IR(25585, 13)/* AllowReassoc */,IR(138, 1),IR(198, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {262144,IR(0, 0),IR(25616, 15)/* AllowTransform */,IR(0, 0),IR(190, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {0,IR(0, 0),IR(25631, 4)/* RTE */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {1,IR(0, 0),IR(25635, 4)/* RTZ */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {2,IR(0, 0),IR(25639, 4)/* RTP */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {3,IR(0, 0),IR(25643, 4)/* RTN */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {1,IR(0, 0),IR(25647, 16)/* Vertical2Pixels */,IR(0, 0),IR(38, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {2,IR(0, 0),IR(25663, 16)/* Vertical4Pixels */,IR(0, 0),IR(38, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {4,IR(0, 0),IR(25679, 18)/* Horizontal2Pixels */,IR(0, 0),IR(38, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {8,IR(0, 0),IR(25697, 18)/* Horizontal4Pixels */,IR(0, 0),IR(38, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {1,IR(0, 0),IR(25715, 7)/* Inline */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {2,IR(0, 0),IR(25722, 11)/* DontInline */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {4,IR(0, 0),IR(25733, 5)/* Pure */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {8,IR(0, 0),IR(25738, 6)/* Const */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {65536,IR(0, 0),IR(16320, 11)/* OptNoneEXT */,IR(71, 1),IR(200, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {0,IR(0, 0),IR(25744, 5)/* Zext */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {1,IR(0, 0),IR(25749, 5)/* Sext */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {2,IR(0, 0),IR(25754, 6)/* ByVal */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {3,IR(0, 0),IR(25760, 5)/* Sret */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {4,IR(0, 0),IR(25765, 8)/* NoAlias */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {5,IR(0, 0),IR(25773, 10)/* NoCapture */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {6,IR(0, 0),IR(25783, 8)/* NoWrite */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {7,IR(0, 0),IR(25791, 12)/* NoReadWrite */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {5940,IR(0, 0),IR(25803, 21)/* RuntimeAlignedALTERA */,IR(139, 1),IR(201, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {0,IR(0, 0),IR(25844, 14)/* Gather4x1QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GATHER_MODES
  {1,IR(0, 0),IR(25858, 12)/* GatherDQCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GATHER_MODES
  {2,IR(0, 0),IR(25870, 13)/* GatherH2QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GATHER_MODES
  {3,IR(0, 0),IR(25883, 13)/* GatherV2QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GATHER_MODES
  {0,IR(0, 0),IR(25896, 7)/* Reduce */,IR(0, 0),IR(202, 3),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {1,IR(0, 0),IR(25903, 14)/* InclusiveScan */,IR(0, 0),IR(202, 3),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {2,IR(0, 0),IR(25917, 14)/* ExclusiveScan */,IR(0, 0),IR(202, 3),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {3,IR(0, 0),IR(25931, 16)/* ClusteredReduce */,IR(0, 0),IR(205, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {6,IR(0, 0),IR(25947, 21)/* PartitionedReduceEXT */,IR(140, 1),IR(206, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {7,IR(0, 0),IR(25988, 28)/* PartitionedInclusiveScanEXT */,IR(141, 1),IR(206, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {8,IR(0, 0),IR(26043, 28)/* PartitionedExclusiveScanEXT */,IR(142, 1),IR(206, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {0,IR(0, 0),IR(26098, 10)/* NoneINTEL */,IR(0, 0),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {1,IR(0, 0),IR(26108, 10)/* ReadINTEL */,IR(0, 0),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {2,IR(0, 0),IR(26118, 11)/* WriteINTEL */,IR(0, 0),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {3,IR(0, 0),IR(26129, 15)/* ReadWriteINTEL */,IR(0, 0),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {1,IR(10, 1),IR(26144, 5)/* Bias */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {2,IR(10, 1),IR(26149, 4)/* Lod */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {4,IR(36, 2),IR(26153, 5)/* Grad */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {8,IR(10, 1),IR(26158, 12)/* ConstOffset */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {16,IR(10, 1),IR(19232, 7)/* Offset */,IR(0, 0),IR(207, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {32,IR(10, 1),IR(26170, 13)/* ConstOffsets */,IR(0, 0),IR(207, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {64,IR(10, 1),IR(19029, 7)/* Sample */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {128,IR(10, 1),IR(10303, 7)/* MinLod */,IR(0, 0),IR(208, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {256,IR(4, 1),IR(26183, 19)/* MakeTexelAvailable */,IR(143, 1),IR(209, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {512,IR(4, 1),IR(26224, 17)/* MakeTexelVisible */,IR(144, 1),IR(209, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {1024,IR(0, 0),IR(26261, 16)/* NonPrivateTexel */,IR(145, 1),IR(209, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {2048,IR(0, 0),IR(26296, 14)/* VolatileTexel */,IR(146, 1),IR(209, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {4096,IR(0, 0),IR(26327, 11)/* SignExtend */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {8192,IR(0, 0),IR(26338, 11)/* ZeroExtend */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {16384,IR(0, 0),IR(26349, 12)/* Nontemporal */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {65536,IR(10, 1),IR(26361, 8)/* Offsets */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {0,IR(0, 0),IR(26369, 10)/* SnormInt8 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {1,IR(0, 0),IR(26379, 11)/* SnormInt16 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {2,IR(0, 0),IR(26390, 10)/* UnormInt8 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {3,IR(0, 0),IR(26400, 11)/* UnormInt16 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {4,IR(0, 0),IR(26411, 14)/* UnormShort565 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {5,IR(0, 0),IR(26425, 14)/* UnormShort555 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {6,IR(0, 0),IR(26439, 15)/* UnormInt101010 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {7,IR(0, 0),IR(26454, 11)/* SignedInt8 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {8,IR(0, 0),IR(26465, 12)/* SignedInt16 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {9,IR(0, 0),IR(26477, 12)/* SignedInt32 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {10,IR(0, 0),IR(26489, 13)/* UnsignedInt8 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {11,IR(0, 0),IR(26502, 14)/* UnsignedInt16 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {12,IR(0, 0),IR(26516, 14)/* UnsignedInt32 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {13,IR(0, 0),IR(26530, 10)/* HalfFloat */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {14,IR(0, 0),IR(17722, 6)/* Float */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {15,IR(0, 0),IR(26540, 11)/* UnormInt24 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {16,IR(0, 0),IR(26551, 17)/* UnormInt101010_2 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {17,IR(0, 0),IR(26568, 16)/* UnormInt10X6EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {19,IR(0, 0),IR(26584, 20)/* UnsignedIntRaw10EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {20,IR(0, 0),IR(26604, 20)/* UnsignedIntRaw12EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {21,IR(0, 0),IR(26624, 20)/* UnormInt2_101010EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {22,IR(0, 0),IR(26644, 19)/* UnsignedInt10X6EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {23,IR(0, 0),IR(26663, 19)/* UnsignedInt12X4EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {24,IR(0, 0),IR(26682, 19)/* UnsignedInt14X2EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {25,IR(0, 0),IR(26701, 16)/* UnormInt12X4EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {26,IR(0, 0),IR(26717, 16)/* UnormInt14X2EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {0,IR(0, 0),IR(26733, 2)/* R */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {1,IR(0, 0),IR(26735, 2)/* A */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {2,IR(0, 0),IR(26737, 3)/* RG */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {3,IR(0, 0),IR(26740, 3)/* RA */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {4,IR(0, 0),IR(26743, 4)/* RGB */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {5,IR(0, 0),IR(26747, 5)/* RGBA */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {6,IR(0, 0),IR(26752, 5)/* BGRA */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {7,IR(0, 0),IR(26757, 5)/* ARGB */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {8,IR(0, 0),IR(26762, 10)/* Intensity */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {9,IR(0, 0),IR(26772, 10)/* Luminance */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {10,IR(0, 0),IR(26782, 3)/* Rx */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {11,IR(0, 0),IR(26785, 4)/* RGx */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {12,IR(0, 0),IR(26789, 5)/* RGBx */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {13,IR(0, 0),IR(26794, 6)/* Depth */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {14,IR(0, 0),IR(26800, 13)/* DepthStencil */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {15,IR(0, 0),IR(26813, 5)/* sRGB */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {16,IR(0, 0),IR(26818, 6)/* sRGBx */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {17,IR(0, 0),IR(26824, 6)/* sRGBA */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {18,IR(0, 0),IR(26830, 6)/* sBGRA */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {19,IR(0, 0),IR(26836, 5)/* ABGR */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {0,IR(0, 0),IR(26841, 28)/* InitOnDeviceReprogramALTERA */,IR(147, 1),IR(159, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER
  {1,IR(0, 0),IR(26896, 24)/* InitOnDeviceResetALTERA */,IR(148, 1),IR(159, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER
  {0,IR(0, 0),IR(26943, 7)/* NoWait */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS
  {1,IR(0, 0),IR(26950, 11)/* WaitKernel */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS
  {2,IR(0, 0),IR(26961, 14)/* WaitWorkGroup */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO
  {1,IR(0, 0),IR(26975, 12)/* CmdExecTime */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS
  {1,IR(0, 0),IR(26987, 13)/* MayUsePrintf */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS
  {0,IR(0, 0),IR(27000, 7)/* Export */,IR(0, 0),IR(96, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_LINKAGE_TYPE
  {1,IR(0, 0),IR(27007, 7)/* Import */,IR(0, 0),IR(96, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_LINKAGE_TYPE
  {2,IR(0, 0),IR(27014, 12)/* LinkOnceODR */,IR(0, 0),IR(96, 1),IR(221, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LINKAGE_TYPE
  {3,IR(0, 0),IR(27026, 8)/* WeakAMD */,IR(0, 0),IR(210, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LINKAGE_TYPE
  {0,IR(0, 0),IR(27034, 14)/* UncachedINTEL */,IR(0, 0),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {1,IR(0, 0),IR(27048, 12)/* CachedINTEL */,IR(0, 0),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {2,IR(0, 0),IR(27060, 15)/* StreamingINTEL */,IR(0, 0),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {3,IR(0, 0),IR(27075, 25)/* InvalidateAfterReadINTEL */,IR(0, 0),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {4,IR(0, 0),IR(27100, 17)/* ConstCachedINTEL */,IR(0, 0),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {1,IR(0, 0),IR(27117, 7)/* Unroll */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {2,IR(0, 0),IR(27124, 11)/* DontUnroll */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {4,IR(0, 0),IR(27135, 19)/* DependencyInfinite */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {8,IR(0, 1),IR(27154, 17)/* DependencyLength */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {16,IR(0, 1),IR(27171, 14)/* MinIterations */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {32,IR(0, 1),IR(27185, 14)/* MaxIterations */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {64,IR(0, 1),IR(27199, 18)/* IterationMultiple */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {128,IR(0, 1),IR(27217, 10)/* PeelCount */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {256,IR(0, 1),IR(27227, 13)/* PartialCount */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {65536,IR(0, 1),IR(21625, 25)/* InitiationIntervalALTERA */,IR(107, 1),IR(211, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {131072,IR(0, 1),IR(21674, 21)/* MaxConcurrencyALTERA */,IR(108, 1),IR(211, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {262144,IR(0, 1),IR(27240, 22)/* DependencyArrayALTERA */,IR(149, 1),IR(211, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {524288,IR(0, 1),IR(21715, 21)/* PipelineEnableALTERA */,IR(109, 1),IR(211, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {1048576,IR(0, 1),IR(27283, 19)/* LoopCoalesceALTERA */,IR(150, 1),IR(211, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {2097152,IR(0, 1),IR(27320, 22)/* MaxInterleavingALTERA */,IR(151, 1),IR(211, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {4194304,IR(0, 1),IR(27363, 27)/* SpeculatedIterationsALTERA */,IR(152, 1),IR(211, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {8388608,IR(0, 0),IR(27416, 15)/* NoFusionALTERA */,IR(153, 1),IR(211, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {16777216,IR(0, 1),IR(27445, 16)/* LoopCountALTERA */,IR(154, 1),IR(211, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {33554432,IR(0, 1),IR(27476, 27)/* MaxReinvocationDelayALTERA */,IR(155, 1),IR(211, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {268435456,IR(0, 1),IR(11902, 23)/* MultipleWaitQueuesQCOM */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {1,IR(0, 0),IR(27529, 29)/* MatrixASignedComponentsINTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {2,IR(0, 0),IR(27558, 29)/* MatrixBSignedComponentsINTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {4,IR(0, 0),IR(27587, 21)/* MatrixCBFloat16INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {8,IR(0, 0),IR(27608, 26)/* MatrixResultBFloat16INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {16,IR(0, 0),IR(27634, 23)/* MatrixAPackedInt8INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {32,IR(0, 0),IR(27657, 23)/* MatrixBPackedInt8INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {64,IR(0, 0),IR(27680, 23)/* MatrixAPackedInt4INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {128,IR(0, 0),IR(27703, 23)/* MatrixBPackedInt4INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {256,IR(0, 0),IR(27726, 17)/* MatrixATF32INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {512,IR(0, 0),IR(27743, 17)/* MatrixBTF32INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {1024,IR(0, 0),IR(27760, 26)/* MatrixAPackedFloat16INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {2048,IR(0, 0),IR(27786, 26)/* MatrixBPackedFloat16INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {4096,IR(0, 0),IR(27812, 27)/* MatrixAPackedBFloat16INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {8192,IR(0, 0),IR(27839, 27)/* MatrixBPackedBFloat16INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {16384,IR(0, 0),IR(27866, 29)/* MatrixAPackedFloat8E4M3INTEL */,IR(0, 0),IR(212, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {32768,IR(0, 0),IR(27895, 29)/* MatrixBPackedFloat8E4M3INTEL */,IR(0, 0),IR(212, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {65536,IR(0, 0),IR(27924, 29)/* MatrixAPackedFloat8E5M2INTEL */,IR(0, 0),IR(212, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {131072,IR(0, 0),IR(27953, 29)/* MatrixBPackedFloat8E5M2INTEL */,IR(0, 0),IR(212, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {262144,IR(0, 0),IR(27982, 29)/* MatrixAPackedFloat4E2M1INTEL */,IR(0, 0),IR(213, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {524288,IR(0, 0),IR(28011, 29)/* MatrixBPackedFloat4E2M1INTEL */,IR(0, 0),IR(213, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {1,IR(0, 0),IR(19063, 9)/* Volatile */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {2,IR(0, 1),IR(28040, 8)/* Aligned */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {4,IR(0, 0),IR(26349, 12)/* Nontemporal */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {8,IR(4, 1),IR(28048, 21)/* MakePointerAvailable */,IR(156, 1),IR(209, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {16,IR(4, 1),IR(28093, 19)/* MakePointerVisible */,IR(157, 1),IR(209, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {32,IR(0, 0),IR(28134, 18)/* NonPrivatePointer */,IR(158, 1),IR(209, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {65536,IR(10, 1),IR(28173, 20)/* AliasScopeINTELMask */,IR(0, 0),IR(150, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {131072,IR(10, 1),IR(28193, 17)/* NoAliasINTELMask */,IR(0, 0),IR(150, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {0,IR(0, 0),IR(28210, 7)/* Simple */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_MODEL
  {1,IR(0, 0),IR(28217, 8)/* GLSL450 */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_MODEL
  {2,IR(0, 0),IR(28225, 7)/* OpenCL */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_MODEL
  {3,IR(0, 0),IR(28232, 7)/* Vulkan */,IR(159, 1),IR(209, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_MODEL
  {0,IR(0, 0),IR(28249, 8)/* Relaxed */,IR(160, 1),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {2,IR(0, 0),IR(28257, 8)/* Acquire */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {4,IR(0, 0),IR(28265, 8)/* Release */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {8,IR(0, 0),IR(28273, 15)/* AcquireRelease */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {16,IR(0, 0),IR(28288, 23)/* SequentiallyConsistent */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {64,IR(0, 0),IR(28311, 14)/* UniformMemory */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {128,IR(0, 0),IR(28325, 15)/* SubgroupMemory */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {256,IR(0, 0),IR(28340, 16)/* WorkgroupMemory */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {512,IR(0, 0),IR(28356, 21)/* CrossWorkgroupMemory */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {1024,IR(0, 0),IR(28377, 20)/* AtomicCounterMemory */,IR(0, 0),IR(85, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {2048,IR(0, 0),IR(28397, 12)/* ImageMemory */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {4096,IR(0, 0),IR(28409, 13)/* OutputMemory */,IR(161, 1),IR(209, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {8192,IR(0, 0),IR(28438, 14)/* MakeAvailable */,IR(162, 1),IR(209, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {16384,IR(0, 0),IR(28469, 12)/* MakeVisible */,IR(163, 1),IR(209, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {32768,IR(0, 0),IR(19063, 9)/* Volatile */,IR(0, 0),IR(209, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {0,IR(0, 0),IR(28496, 10)/* AutoINTEL */,IR(0, 0),IR(193, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_NAMED_MAXIMUM_NUMBER_OF_REGISTERS
  {0,IR(0, 0),IR(28506, 5)/* WRAP */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_OVERFLOW_MODES
  {1,IR(0, 0),IR(28511, 4)/* SAT */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_OVERFLOW_MODES
  {2,IR(0, 0),IR(28515, 9)/* SAT_ZERO */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_OVERFLOW_MODES
  {3,IR(0, 0),IR(28524, 8)/* SAT_SYM */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_OVERFLOW_MODES
  {0,IR(0, 0),IR(28532, 25)/* PackedVectorFormat4x8Bit */,IR(164, 1),IR(1, 0),IR(160, 1),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_PACKED_VECTOR_FORMAT
  {0,IR(0, 0),IR(28585, 4)/* TRN */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {1,IR(0, 0),IR(28589, 9)/* TRN_ZERO */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {2,IR(0, 0),IR(28598, 4)/* RND */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {3,IR(0, 0),IR(28602, 9)/* RND_ZERO */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {4,IR(0, 0),IR(28611, 8)/* RND_INF */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {5,IR(0, 0),IR(28619, 12)/* RND_MIN_INF */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {6,IR(0, 0),IR(28631, 9)/* RND_CONV */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {7,IR(0, 0),IR(28640, 13)/* RND_CONV_ODD */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS
  {1,IR(0, 0),IR(28653, 25)/* RobustnessPerComponentNV */,IR(0, 0),IR(215, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS
  {2,IR(0, 0),IR(28678, 23)/* RobustnessPerElementNV */,IR(0, 0),IR(215, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS
  {0,IR(0, 0),IR(18577, 8)/* NoneKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {1,IR(0, 0),IR(28701, 10)/* OpaqueKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {2,IR(0, 0),IR(28711, 12)/* NoOpaqueKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {4,IR(0, 0),IR(28723, 23)/* TerminateOnFirstHitKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {8,IR(0, 0),IR(28746, 24)/* SkipClosestHitShaderKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {16,IR(0, 0),IR(28770, 27)/* CullBackFacingTrianglesKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {32,IR(0, 0),IR(28797, 28)/* CullFrontFacingTrianglesKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {64,IR(0, 0),IR(28825, 14)/* CullOpaqueKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {128,IR(0, 0),IR(28839, 16)/* CullNoOpaqueKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {256,IR(0, 0),IR(28855, 17)/* SkipTrianglesKHR */,IR(165, 1),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {512,IR(0, 0),IR(28896, 13)/* SkipAABBsKHR */,IR(0, 0),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {1024,IR(0, 0),IR(28909, 30)/* ForceOpacityMicromap2StateKHR */,IR(166, 1),IR(217, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {0,IR(0, 0),IR(28969, 41)/* RayQueryCandidateIntersectionTriangleKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE
  {1,IR(0, 0),IR(29010, 37)/* RayQueryCandidateIntersectionAABBKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE
  {0,IR(0, 0),IR(29047, 37)/* RayQueryCommittedIntersectionNoneKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE
  {1,IR(0, 0),IR(29084, 41)/* RayQueryCommittedIntersectionTriangleKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE
  {2,IR(0, 0),IR(29125, 42)/* RayQueryCommittedIntersectionGeneratedKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE
  {0,IR(0, 0),IR(29167, 33)/* RayQueryCandidateIntersectionKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION
  {1,IR(0, 0),IR(29200, 33)/* RayQueryCommittedIntersectionKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {1,IR(0, 0),IR(29233, 12)/* ClampToEdge */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {2,IR(0, 0),IR(29245, 6)/* Clamp */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {3,IR(0, 0),IR(29251, 7)/* Repeat */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {4,IR(0, 0),IR(29258, 15)/* RepeatMirrored */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {0,IR(0, 0),IR(29273, 8)/* Nearest */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE
  {1,IR(0, 0),IR(29281, 7)/* Linear */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE
  {0,IR(0, 0),IR(29288, 8)/* Unknown */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {1,IR(0, 0),IR(29296, 8)/* Rgba32f */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {2,IR(0, 0),IR(29304, 8)/* Rgba16f */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {3,IR(0, 0),IR(29312, 5)/* R32f */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4,IR(0, 0),IR(29317, 6)/* Rgba8 */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {5,IR(0, 0),IR(29323, 11)/* Rgba8Snorm */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {6,IR(0, 0),IR(29334, 6)/* Rg32f */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {7,IR(0, 0),IR(29340, 6)/* Rg16f */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {8,IR(0, 0),IR(29346, 13)/* R11fG11fB10f */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {9,IR(0, 0),IR(29359, 5)/* R16f */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {10,IR(0, 0),IR(29364, 7)/* Rgba16 */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {11,IR(0, 0),IR(29371, 8)/* Rgb10A2 */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {12,IR(0, 0),IR(29379, 5)/* Rg16 */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {13,IR(0, 0),IR(29384, 4)/* Rg8 */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {14,IR(0, 0),IR(29388, 4)/* R16 */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {15,IR(0, 0),IR(29392, 3)/* R8 */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {16,IR(0, 0),IR(29395, 12)/* Rgba16Snorm */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {17,IR(0, 0),IR(29407, 10)/* Rg16Snorm */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {18,IR(0, 0),IR(29417, 9)/* Rg8Snorm */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {19,IR(0, 0),IR(29426, 9)/* R16Snorm */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {20,IR(0, 0),IR(29435, 8)/* R8Snorm */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {21,IR(0, 0),IR(29443, 8)/* Rgba32i */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {22,IR(0, 0),IR(29451, 8)/* Rgba16i */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {23,IR(0, 0),IR(29459, 7)/* Rgba8i */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {24,IR(0, 0),IR(29466, 5)/* R32i */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {25,IR(0, 0),IR(29471, 6)/* Rg32i */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {26,IR(0, 0),IR(29477, 6)/* Rg16i */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {27,IR(0, 0),IR(29483, 5)/* Rg8i */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {28,IR(0, 0),IR(29488, 5)/* R16i */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {29,IR(0, 0),IR(29493, 4)/* R8i */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {30,IR(0, 0),IR(29497, 9)/* Rgba32ui */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {31,IR(0, 0),IR(29506, 9)/* Rgba16ui */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {32,IR(0, 0),IR(29515, 8)/* Rgba8ui */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {33,IR(0, 0),IR(29523, 6)/* R32ui */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {34,IR(0, 0),IR(29529, 10)/* Rgb10a2ui */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {35,IR(0, 0),IR(29539, 7)/* Rg32ui */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {36,IR(0, 0),IR(29546, 7)/* Rg16ui */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {37,IR(0, 0),IR(29553, 6)/* Rg8ui */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {38,IR(0, 0),IR(29559, 6)/* R16ui */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {39,IR(0, 0),IR(29565, 5)/* R8ui */,IR(0, 0),IR(218, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {40,IR(0, 0),IR(29570, 6)/* R64ui */,IR(0, 0),IR(219, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {41,IR(0, 0),IR(29576, 5)/* R64i */,IR(0, 0),IR(219, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4510,IR(0, 0),IR(29581, 9)/* NV12QCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4511,IR(0, 0),IR(29590, 10)/* NV12YQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4512,IR(0, 0),IR(29600, 11)/* NV12UVQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4513,IR(0, 0),IR(29611, 9)/* P010QCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4514,IR(0, 0),IR(29620, 10)/* P010YQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4515,IR(0, 0),IR(29630, 11)/* P010UVQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4516,IR(0, 0),IR(29641, 9)/* TP10QCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4517,IR(0, 0),IR(29650, 10)/* TP10YQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4518,IR(0, 0),IR(29660, 11)/* TP10UVQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4519,IR(0, 0),IR(29671, 17)/* UNORM_MIPI10QCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4520,IR(0, 0),IR(29688, 17)/* UNORM_MIPI12QCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4521,IR(0, 0),IR(29705, 20)/* UNSIGNED_MIPI10QCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4522,IR(0, 0),IR(29725, 20)/* UNSIGNED_MIPI12QCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4523,IR(0, 0),IR(29745, 19)/* CompressedRGBAQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4524,IR(0, 0),IR(29764, 19)/* CompressedRGBxQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4525,IR(0, 0),IR(29783, 19)/* CompressedNV12QCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4526,IR(0, 0),IR(29802, 20)/* CompressedNV12YQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4527,IR(0, 0),IR(29822, 21)/* CompressedNV12UVQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4528,IR(0, 0),IR(29843, 19)/* CompressedP010QCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4529,IR(0, 0),IR(29862, 20)/* CompressedP010YQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4530,IR(0, 0),IR(29882, 21)/* CompressedP010UVQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4531,IR(0, 0),IR(29903, 19)/* CompressedTP10QCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4532,IR(0, 0),IR(29922, 20)/* CompressedTP10YQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4533,IR(0, 0),IR(29942, 21)/* CompressedTP10UVQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4534,IR(0, 0),IR(29963, 21)/* CompressedNV124RQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4535,IR(0, 0),IR(29984, 22)/* CompressedNV124RYQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4536,IR(0, 0),IR(30006, 23)/* CompressedNV124RUVQCOM */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {0,IR(0, 0),IR(30029, 12)/* CrossDevice */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {1,IR(0, 0),IR(30041, 7)/* Device */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {2,IR(0, 0),IR(30048, 10)/* Workgroup */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {3,IR(0, 0),IR(30058, 9)/* Subgroup */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {4,IR(0, 0),IR(30067, 11)/* Invocation */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {5,IR(0, 0),IR(30078, 12)/* QueueFamily */,IR(167, 1),IR(209, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {6,IR(0, 0),IR(30105, 14)/* ShaderCallKHR */,IR(0, 0),IR(62, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SELECTION_CONTROL
  {1,IR(0, 0),IR(30119, 8)/* Flatten */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SELECTION_CONTROL
  {2,IR(0, 0),IR(30127, 12)/* DontFlatten */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SELECTION_CONTROL
  {1,IR(0, 0),IR(30139, 29)/* IdentifierPossibleDuplicates */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_BUILD_IDENTIFIER_FLAGS
  {0,IR(0, 0),IR(17694, 12)/* Unspecified */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {1,IR(0, 0),IR(17706, 8)/* Address */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {2,IR(0, 0),IR(17714, 8)/* Boolean */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {3,IR(0, 0),IR(17722, 6)/* Float */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {4,IR(0, 0),IR(17728, 7)/* Signed */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {5,IR(0, 0),IR(17735, 11)/* SignedChar */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {6,IR(0, 0),IR(17746, 9)/* Unsigned */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {7,IR(0, 0),IR(17755, 13)/* UnsignedChar */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {0,IR(0, 0),IR(17768, 6)/* Class */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE
  {1,IR(0, 0),IR(17774, 10)/* Structure */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE
  {2,IR(0, 0),IR(17784, 6)/* Union */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE
  {0,IR(0, 0),IR(17790, 15)/* ImportedModule */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY
  {1,IR(0, 0),IR(17805, 20)/* ImportedDeclaration */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {1,IR(0, 0),IR(17830, 16)/* FlagIsProtected */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {2,IR(0, 0),IR(17846, 14)/* FlagIsPrivate */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {3,IR(0, 0),IR(17860, 13)/* FlagIsPublic */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {4,IR(0, 0),IR(17873, 12)/* FlagIsLocal */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {8,IR(0, 0),IR(17885, 17)/* FlagIsDefinition */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {16,IR(0, 0),IR(17902, 12)/* FlagFwdDecl */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {32,IR(0, 0),IR(17914, 15)/* FlagArtificial */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {64,IR(0, 0),IR(17929, 13)/* FlagExplicit */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {128,IR(0, 0),IR(17942, 15)/* FlagPrototyped */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {256,IR(0, 0),IR(17957, 18)/* FlagObjectPointer */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {512,IR(0, 0),IR(17975, 17)/* FlagStaticMember */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {1024,IR(0, 0),IR(17992, 21)/* FlagIndirectVariable */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {2048,IR(0, 0),IR(18013, 20)/* FlagLValueReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {4096,IR(0, 0),IR(18033, 20)/* FlagRValueReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {8192,IR(0, 0),IR(18053, 16)/* FlagIsOptimized */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {16384,IR(0, 0),IR(18069, 16)/* FlagIsEnumClass */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {32768,IR(0, 0),IR(18085, 20)/* FlagTypePassByValue */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {65536,IR(0, 0),IR(18105, 24)/* FlagTypePassByReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {131072,IR(0, 0),IR(30168, 26)/* FlagUnknownPhysicalLayout */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {0,IR(0, 0),IR(18129, 6)/* Deref */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {1,IR(0, 0),IR(18135, 5)/* Plus */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {2,IR(0, 0),IR(18140, 6)/* Minus */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {3,IR(10, 1),IR(18179, 11)/* PlusUconst */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {4,IR(36, 2),IR(18190, 9)/* BitPiece */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {5,IR(0, 0),IR(18199, 5)/* Swap */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {6,IR(0, 0),IR(18204, 7)/* Xderef */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {7,IR(0, 0),IR(18211, 11)/* StackValue */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {8,IR(10, 1),IR(18222, 7)/* Constu */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {9,IR(36, 2),IR(18229, 9)/* Fragment */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {0,IR(0, 0),IR(18238, 10)/* ConstType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {1,IR(0, 0),IR(18248, 13)/* VolatileType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {2,IR(0, 0),IR(18261, 13)/* RestrictType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {3,IR(0, 0),IR(18274, 11)/* AtomicType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {0,IR(0, 0),IR(29288, 8)/* Unknown */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {1,IR(0, 0),IR(30194, 5)/* ESSL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {2,IR(0, 0),IR(30199, 5)/* GLSL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {3,IR(0, 0),IR(30204, 9)/* OpenCL_C */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {4,IR(0, 0),IR(30213, 11)/* OpenCL_CPP */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {5,IR(0, 0),IR(30224, 5)/* HLSL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {6,IR(0, 0),IR(30229, 15)/* CPP_for_OpenCL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {7,IR(0, 0),IR(30244, 5)/* SYCL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {8,IR(0, 0),IR(30249, 7)/* HERO_C */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {9,IR(0, 0),IR(30256, 5)/* NZSL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {10,IR(0, 0),IR(30261, 5)/* WGSL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {11,IR(0, 0),IR(30266, 6)/* Slang */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {12,IR(0, 0),IR(30272, 4)/* Zig */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {13,IR(0, 0),IR(30276, 5)/* Rust */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {14,IR(0, 0),IR(30281, 5)/* Pred */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {15,IR(0, 0),IR(30286, 9)/* ApilaJai */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {0,IR(0, 0),IR(30295, 16)/* UniformConstant */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {1,IR(0, 0),IR(30311, 6)/* Input */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {2,IR(0, 0),IR(19114, 8)/* Uniform */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {3,IR(0, 0),IR(30317, 7)/* Output */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {4,IR(0, 0),IR(30048, 10)/* Workgroup */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5,IR(0, 0),IR(30324, 15)/* CrossWorkgroup */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {6,IR(0, 0),IR(30339, 8)/* Private */,IR(0, 0),IR(221, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {7,IR(0, 0),IR(30347, 9)/* Function */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {8,IR(0, 0),IR(30356, 8)/* Generic */,IR(0, 0),IR(223, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {9,IR(0, 0),IR(30364, 13)/* PushConstant */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {10,IR(0, 0),IR(30377, 14)/* AtomicCounter */,IR(0, 0),IR(85, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {11,IR(0, 0),IR(30391, 6)/* Image */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {12,IR(0, 0),IR(30397, 14)/* StorageBuffer */,IR(0, 0),IR(3, 1),IR(222, 2),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {4172,IR(0, 0),IR(30411, 13)/* TileImageEXT */,IR(0, 0),IR(162, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {4491,IR(0, 0),IR(30424, 19)/* TileAttachmentQCOM */,IR(0, 0),IR(41, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5068,IR(0, 0),IR(30443, 16)/* NodePayloadAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5328,IR(0, 0),IR(30459, 16)/* CallableDataKHR */,IR(168, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5329,IR(0, 0),IR(30490, 24)/* IncomingCallableDataKHR */,IR(169, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5338,IR(0, 0),IR(30537, 14)/* RayPayloadKHR */,IR(170, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5339,IR(0, 0),IR(30564, 16)/* HitAttributeKHR */,IR(171, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5342,IR(0, 0),IR(30595, 22)/* IncomingRayPayloadKHR */,IR(172, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5343,IR(0, 0),IR(30638, 22)/* ShaderRecordBufferKHR */,IR(173, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5349,IR(0, 0),IR(30681, 22)/* PhysicalStorageBuffer */,IR(174, 1),IR(2, 1),IR(0, 2),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5385,IR(0, 0),IR(30728, 21)/* HitObjectAttributeNV */,IR(0, 0),IR(138, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5402,IR(0, 0),IR(30749, 24)/* TaskPayloadWorkgroupEXT */,IR(0, 0),IR(55, 1),IR(23, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5411,IR(0, 0),IR(30773, 22)/* HitObjectAttributeEXT */,IR(0, 0),IR(139, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5605,IR(0, 0),IR(30795, 17)/* CodeSectionINTEL */,IR(0, 0),IR(224, 1),IR(117, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5936,IR(0, 0),IR(30812, 17)/* DeviceOnlyALTERA */,IR(175, 1),IR(225, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5937,IR(0, 0),IR(30845, 15)/* HostOnlyALTERA */,IR(176, 1),IR(225, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {0,IR(0, 0),IR(27034, 14)/* UncachedINTEL */,IR(0, 0),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {1,IR(0, 0),IR(30874, 18)/* WriteThroughINTEL */,IR(0, 0),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {2,IR(0, 0),IR(30892, 15)/* WriteBackINTEL */,IR(0, 0),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {3,IR(0, 0),IR(27060, 15)/* StreamingINTEL */,IR(0, 0),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {0,IR(0, 0),IR(17825, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {1,IR(10, 1),IR(30907, 11)/* TensorView */,IR(0, 0),IR(226, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {2,IR(10, 1),IR(30918, 11)/* DecodeFunc */,IR(0, 0),IR(110, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {4,IR(10, 1),IR(30929, 17)/* DecodeVectorFunc */,IR(0, 0),IR(227, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {0,IR(0, 0),IR(30946, 10)/* Undefined */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {1,IR(0, 0),IR(19072, 9)/* Constant */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {2,IR(0, 0),IR(29233, 12)/* ClampToEdge */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {3,IR(0, 0),IR(29251, 7)/* Repeat */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {4,IR(0, 0),IR(29258, 15)/* RepeatMirrored */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {0,IR(0, 0),IR(30956, 8)/* NoneARM */,IR(0, 0),IR(228, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {1,IR(0, 0),IR(30964, 15)/* NontemporalARM */,IR(0, 0),IR(228, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {2,IR(10, 1),IR(30979, 20)/* OutOfBoundsValueARM */,IR(0, 0),IR(228, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {4,IR(10, 1),IR(30999, 24)/* MakeElementAvailableARM */,IR(0, 0),IR(228, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {8,IR(10, 1),IR(31023, 22)/* MakeElementVisibleARM */,IR(0, 0),IR(228, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {16,IR(0, 0),IR(31045, 21)/* NonPrivateElementARM */,IR(0, 0),IR(228, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_OPERANDS
}};

// Maps an operand kind to possible operands for that kind.
// The result is an IndexRange into kOperandsByValue, and the operands
// are sorted by value within that span.
// An optional variant of a kind maps to the details for the corresponding
// concrete operand kind.
IndexRange OperandByValueRangeForKind(spv_operand_type_t type) {
  switch(type) {
    case SPV_OPERAND_TYPE_ACCESS_QUALIFIER: return IR(0, 3);
    case SPV_OPERAND_TYPE_ACCESS_SHAPE: return IR(3, 4);
    case SPV_OPERAND_TYPE_ADDRESSING_MODEL: return IR(7, 4);
    case SPV_OPERAND_TYPE_BUILT_IN: return IR(11, 130);
    case SPV_OPERAND_TYPE_CAPABILITY: return IR(141, 321);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING: return IR(462, 8);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE: return IR(470, 3);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY: return IR(473, 2);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS: return IR(475, 19);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION: return IR(494, 10);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER: return IR(504, 4);
    case SPV_OPERAND_TYPE_COMPONENT_TYPE: return IR(508, 15);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT: return IR(523, 4);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS: return IR(527, 6);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE: return IR(533, 3);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE: return IR(536, 3);
    case SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT: return IR(539, 4);
    case SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING: return IR(543, 8);
    case SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE: return IR(551, 3);
    case SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS: return IR(554, 16);
    case SPV_OPERAND_TYPE_DEBUG_OPERATION: return IR(570, 9);
    case SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER: return IR(579, 3);
    case SPV_OPERAND_TYPE_DECORATION: return IR(582, 152);
    case SPV_OPERAND_TYPE_DIMENSIONALITY: return IR(734, 8);
    case SPV_OPERAND_TYPE_EXECUTION_MODE: return IR(742, 101);
    case SPV_OPERAND_TYPE_EXECUTION_MODEL: return IR(843, 17);
    case SPV_OPERAND_TYPE_FPDENORM_MODE: return IR(860, 2);
    case SPV_OPERAND_TYPE_FPENCODING: return IR(862, 8);
    case SPV_OPERAND_TYPE_FPOPERATION_MODE: return IR(870, 2);
    case SPV_OPERAND_TYPE_FP_FAST_MATH_MODE: return IR(872, 9);
    case SPV_OPERAND_TYPE_FP_ROUNDING_MODE: return IR(881, 4);
    case SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE: return IR(885, 4);
    case SPV_OPERAND_TYPE_FUNCTION_CONTROL: return IR(889, 6);
    case SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE: return IR(895, 9);
    case SPV_OPERAND_TYPE_GATHER_MODES: return IR(904, 4);
    case SPV_OPERAND_TYPE_GROUP_OPERATION: return IR(908, 7);
    case SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER: return IR(915, 4);
    case SPV_OPERAND_TYPE_IMAGE: return IR(919, 17);
    case SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE: return IR(936, 26);
    case SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER: return IR(962, 20);
    case SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER: return IR(982, 2);
    case SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS: return IR(984, 3);
    case SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO: return IR(987, 2);
    case SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS: return IR(989, 2);
    case SPV_OPERAND_TYPE_LINKAGE_TYPE: return IR(991, 4);
    case SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL: return IR(995, 5);
    case SPV_OPERAND_TYPE_LOOP_CONTROL: return IR(1000, 21);
    case SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS: return IR(1021, 21);
    case SPV_OPERAND_TYPE_MEMORY_ACCESS: return IR(1042, 9);
    case SPV_OPERAND_TYPE_MEMORY_MODEL: return IR(1051, 4);
    case SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID: return IR(1055, 15);
    case SPV_OPERAND_TYPE_NAMED_MAXIMUM_NUMBER_OF_REGISTERS: return IR(1070, 1);
    case SPV_OPERAND_TYPE_OVERFLOW_MODES: return IR(1071, 4);
    case SPV_OPERAND_TYPE_PACKED_VECTOR_FORMAT: return IR(1075, 1);
    case SPV_OPERAND_TYPE_QUANTIZATION_MODES: return IR(1076, 8);
    case SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS: return IR(1084, 3);
    case SPV_OPERAND_TYPE_RAY_FLAGS: return IR(1087, 12);
    case SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE: return IR(1099, 2);
    case SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE: return IR(1101, 3);
    case SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION: return IR(1104, 2);
    case SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE: return IR(1106, 5);
    case SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE: return IR(1111, 2);
    case SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT: return IR(1113, 69);
    case SPV_OPERAND_TYPE_SCOPE_ID: return IR(1182, 7);
    case SPV_OPERAND_TYPE_SELECTION_CONTROL: return IR(1189, 3);
    case SPV_OPERAND_TYPE_SHDEBUG100_BUILD_IDENTIFIER_FLAGS: return IR(1192, 1);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING: return IR(1193, 8);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE: return IR(1201, 3);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY: return IR(1204, 2);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS: return IR(1206, 20);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION: return IR(1226, 10);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER: return IR(1236, 4);
    case SPV_OPERAND_TYPE_SOURCE_LANGUAGE: return IR(1240, 16);
    case SPV_OPERAND_TYPE_STORAGE_CLASS: return IR(1256, 29);
    case SPV_OPERAND_TYPE_STORE_CACHE_CONTROL: return IR(1285, 4);
    case SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS: return IR(1289, 4);
    case SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE: return IR(1293, 5);
    case SPV_OPERAND_TYPE_TENSOR_OPERANDS: return IR(1298, 6);
    case SPV_OPERAND_TYPE_OPTIONAL_IMAGE: return IR(919, 17);
    case SPV_OPERAND_TYPE_OPTIONAL_ACCESS_QUALIFIER: return IR(0, 3);
    case SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS: return IR(1042, 9);
    case SPV_OPERAND_TYPE_OPTIONAL_PACKED_VECTOR_FORMAT: return IR(1075, 1);
    case SPV_OPERAND_TYPE_OPTIONAL_COOPERATIVE_MATRIX_OPERANDS: return IR(527, 6);
    case SPV_OPERAND_TYPE_OPTIONAL_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS: return IR(1021, 21);
    case SPV_OPERAND_TYPE_OPTIONAL_RAW_ACCESS_CHAIN_OPERANDS: return IR(1084, 3);
    case SPV_OPERAND_TYPE_OPTIONAL_FPENCODING: return IR(862, 8);
    case SPV_OPERAND_TYPE_OPTIONAL_TENSOR_OPERANDS: return IR(1298, 6);
    case SPV_OPERAND_TYPE_OPTIONAL_CAPABILITY: return IR(141, 321);
    default: break;
  }
  return IR(0,0);
}

// Operand names and index into kOperandsByValue, ordered by (operand kind, name)
// The fields in order are:
//   name, either the primary name or an alias, indexing into kStrings
//   index into the kOperandsByValue array
static const std::array<NameIndex, 1485> kOperandNames{{
  {IR(6242, 9), 0}, // 0 ReadOnly in SPV_OPERAND_TYPE_ACCESS_QUALIFIER
  {IR(6268, 10), 2}, // 1 ReadWrite in SPV_OPERAND_TYPE_ACCESS_QUALIFIER
  {IR(6258, 10), 1}, // 2 WriteOnly in SPV_OPERAND_TYPE_ACCESS_QUALIFIER
  {IR(6278, 19), 3}, // 3 AccessShape2x1QCOM in SPV_OPERAND_TYPE_ACCESS_SHAPE
  {IR(6335, 19), 6}, // 4 AccessShape2x2QCOM in SPV_OPERAND_TYPE_ACCESS_SHAPE
  {IR(6297, 19), 4}, // 5 AccessShape3x1QCOM in SPV_OPERAND_TYPE_ACCESS_SHAPE
  {IR(6316, 19), 5}, // 6 AccessShape4x1QCOM in SPV_OPERAND_TYPE_ACCESS_SHAPE
  {IR(6354, 8), 7}, // 7 Logical in SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {IR(6362, 11), 8}, // 8 Physical32 in SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {IR(6383, 11), 9}, // 9 Physical64 in SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {IR(6394, 24), 10}, // 10 PhysicalStorageBuffer64 in SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {IR(6418, 27), 10}, // 11 PhysicalStorageBuffer64EXT in SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {IR(8444, 13), 99}, // 12 BaryCoordKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8457, 12), 99}, // 13 BaryCoordNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7723, 20), 72}, // 14 BaryCoordNoPerspAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7743, 28), 73}, // 15 BaryCoordNoPerspCentroidAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8492, 20), 100}, // 16 BaryCoordNoPerspKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8512, 19), 100}, // 17 BaryCoordNoPerspNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7771, 26), 74}, // 18 BaryCoordNoPerspSampleAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7868, 22), 78}, // 19 BaryCoordPullModelAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7797, 19), 75}, // 20 BaryCoordSmoothAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7816, 27), 76}, // 21 BaryCoordSmoothCentroidAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7843, 25), 77}, // 22 BaryCoordSmoothSampleAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7527, 13), 63}, // 23 BaseInstance in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7501, 11), 62}, // 24 BaseVertex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6502, 13), 13}, // 25 ClipDistance in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8351, 22), 94}, // 26 ClipDistancePerViewNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9650, 12), 138}, // 27 ClusterIDNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7265, 13), 53}, // 28 CoreCountARM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7239, 10), 52}, // 29 CoreIDARM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7278, 13), 54}, // 30 CoreMaxIDARM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6515, 13), 14}, // 31 CullDistance in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8373, 22), 95}, // 32 CullDistancePerViewNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9703, 12), 139}, // 33 CullMaskKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8699, 17), 106}, // 34 CullPrimitiveEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9103, 17), 120}, // 35 CurrentRayTimeNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9730, 33), 140}, // 36 DeviceBarrierExecutionValidINTEL in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9763, 24), 140}, // 37 DeviceBarrierValidINTEL in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7597, 12), 66}, // 38 DeviceIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7540, 10), 64}, // 39 DrawIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7029, 22), 41}, // 40 EnqueuedWorkgroupSize in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6799, 10), 25}, // 41 FragCoord in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6885, 10), 31}, // 42 FragDepth in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8577, 23), 102}, // 43 FragInvocationCountEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8531, 12), 101}, // 44 FragSizeEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7890, 18), 79}, // 45 FragStencilRefEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8543, 15), 101}, // 46 FragmentSizeNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6820, 12), 27}, // 47 FrontFacing in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8263, 16), 90}, // 48 FullyCoveredEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6970, 19), 37}, // 49 GlobalInvocationId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7064, 15), 43}, // 50 GlobalLinearId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7051, 13), 42}, // 51 GlobalOffset in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7018, 11), 40}, // 52 GlobalSize in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6895, 17), 32}, // 53 HelperInvocation in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8037, 21), 84}, // 54 HitInstanceLevelAMDX in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9405, 11), 127}, // 55 HitIsLSSNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9363, 14), 126}, // 56 HitIsSphereNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9585, 33), 135}, // 57 HitKindBackFacingMicroTriangleNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9551, 34), 134}, // 58 HitKindFrontFacingMicroTriangleNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9082, 11), 119}, // 59 HitKindKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9093, 10), 119}, // 60 HitKindNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9533, 18), 133}, // 61 HitLSSPositionsNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9636, 14), 137}, // 62 HitLSSRadiiNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9267, 37), 123}, // 63 HitMicroTriangleVertexBarycentricsNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9200, 34), 122}, // 64 HitMicroTriangleVertexPositionsNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9455, 20), 128}, // 65 HitSpherePositionNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9618, 18), 136}, // 66 HitSphereRadiusNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9075, 7), 118}, // 67 HitTNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9143, 30), 121}, // 68 HitTriangleVertexPositionsKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9304, 20), 124}, // 69 IncomingRayFlagsKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9324, 19), 124}, // 70 IncomingRayFlagsNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8964, 23), 115}, // 71 InstanceCustomIndexKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8987, 22), 115}, // 72 InstanceCustomIndexNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6537, 11), 16}, // 73 InstanceId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7225, 14), 51}, // 74 InstanceIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6638, 13), 18}, // 75 InvocationId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8600, 22), 102}, // 76 InvocationsPerPixelNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8716, 12), 107}, // 77 LaunchIdKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8728, 11), 107}, // 78 LaunchIdNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8739, 14), 108}, // 79 LaunchSizeKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8753, 13), 108}, // 80 LaunchSizeNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6651, 6), 19}, // 81 Layer in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8395, 15), 96}, // 82 LayerPerViewNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6952, 18), 36}, // 83 LocalInvocationId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6989, 21), 38}, // 84 LocalInvocationIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8410, 16), 97}, // 85 MeshViewCountNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8426, 18), 98}, // 86 MeshViewIndicesNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7155, 21), 47}, // 87 NumEnqueuedSubgroups in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7142, 13), 46}, // 88 NumSubgroups in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6912, 14), 33}, // 89 NumWorkgroups in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8879, 22), 112}, // 90 ObjectRayDirectionKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8901, 21), 112}, // 91 ObjectRayDirectionNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8842, 19), 111}, // 92 ObjectRayOriginKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8861, 18), 111}, // 93 ObjectRayOriginNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9009, 17), 116}, // 94 ObjectToWorldKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9026, 16), 116}, // 95 ObjectToWorldNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6785, 14), 24}, // 96 PatchVertices in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6809, 11), 26}, // 97 PointCoord in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6492, 10), 12}, // 98 PointSize in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6476, 9), 11}, // 99 Position in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8203, 18), 88}, // 100 PositionPerViewNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8315, 17), 92}, // 101 PrimitiveCountNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6548, 12), 17}, // 102 PrimitiveId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8332, 19), 93}, // 103 PrimitiveIndicesNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8647, 24), 104}, // 104 PrimitiveLineIndicesEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8622, 25), 103}, // 105 PrimitivePointIndicesEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7550, 24), 65}, // 106 PrimitiveShadingRateKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8671, 28), 105}, // 107 PrimitiveTriangleIndicesEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9343, 20), 125}, // 108 RayGeometryIndexKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8943, 11), 114}, // 109 RayTmaxKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8954, 10), 114}, // 110 RayTmaxNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8922, 11), 113}, // 111 RayTminKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8933, 10), 113}, // 112 RayTminNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7925, 29), 80}, // 113 RemainingRecursionLevelsAMDX in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8021, 16), 83}, // 114 ResourceHeapEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9507, 10), 130}, // 115 SMCountNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9526, 7), 132}, // 116 SMIDNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6832, 9), 28}, // 117 SampleId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6874, 11), 30}, // 118 SampleMask in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6859, 15), 29}, // 119 SamplePosition in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7988, 15), 82}, // 120 SamplerHeapEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8140, 20), 86}, // 121 SecondaryPositionNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8179, 24), 87}, // 122 SecondaryViewportMaskNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7972, 16), 81}, // 123 ShaderIndexAMDX in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7641, 15), 68}, // 124 ShadingRateKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7314, 15), 57}, // 125 SubgroupEqMask in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7329, 18), 57}, // 126 SubgroupEqMaskKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7369, 15), 58}, // 127 SubgroupGeMask in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7384, 18), 58}, // 128 SubgroupGeMaskKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7402, 15), 59}, // 129 SubgroupGtMask in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7417, 18), 59}, // 130 SubgroupGtMaskKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7176, 11), 48}, // 131 SubgroupId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7435, 15), 60}, // 132 SubgroupLeMask in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7450, 18), 60}, // 133 SubgroupLeMaskKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7187, 26), 49}, // 134 SubgroupLocalInvocationId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7468, 15), 61}, // 135 SubgroupLtMask in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7483, 18), 61}, // 136 SubgroupLtMaskKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7126, 16), 45}, // 137 SubgroupMaxSize in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7079, 13), 44}, // 138 SubgroupSize in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8303, 12), 91}, // 139 TaskCountNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6775, 10), 23}, // 140 TessCoord in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6760, 15), 22}, // 141 TessLevelInner in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6745, 15), 21}, // 142 TessLevelOuter in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7705, 18), 71}, // 143 TileApronSizeQCOM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7687, 18), 70}, // 144 TileDimensionQCOM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7656, 15), 69}, // 145 TileOffsetQCOM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6528, 9), 15}, // 146 VertexId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7213, 12), 50}, // 147 VertexIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7621, 10), 67}, // 148 ViewIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6697, 14), 20}, // 149 ViewportIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8104, 15), 85}, // 150 ViewportMaskNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8241, 22), 89}, // 151 ViewportMaskPerViewNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7291, 10), 55}, // 152 WarpIDARM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9517, 9), 131}, // 153 WarpIDNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7301, 13), 56}, // 154 WarpMaxIDARM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9475, 13), 129}, // 155 WarpsPerSMNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7010, 8), 39}, // 156 WorkDim in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6940, 12), 35}, // 157 WorkgroupId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6926, 14), 34}, // 158 WorkgroupSize in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8801, 21), 110}, // 159 WorldRayDirectionKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8822, 20), 110}, // 160 WorldRayDirectionNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8766, 18), 109}, // 161 WorldRayOriginKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8784, 17), 109}, // 162 WorldRayOriginNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9042, 17), 117}, // 163 WorldToObjectKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9059, 16), 117}, // 164 WorldToObjectNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(12203, 9), 283}, // 165 AbortKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6373, 10), 145}, // 166 Addresses in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15691, 35), 392}, // 167 ArbitraryPrecisionFixedPointALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15726, 34), 392}, // 168 ArbitraryPrecisionFixedPointINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15163, 38), 380}, // 169 ArbitraryPrecisionFloatingPointALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15201, 37), 380}, // 170 ArbitraryPrecisionFloatingPointINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15098, 33), 379}, // 171 ArbitraryPrecisionIntegersALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15131, 32), 379}, // 172 ArbitraryPrecisionIntegersINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16443, 19), 418}, // 173 ArithmeticFenceEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14736, 9), 365}, // 174 AsmINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17235, 23), 443}, // 175 AtomicBFloat16AddINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17352, 29), 448}, // 176 AtomicBFloat16LoadStoreINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17258, 26), 444}, // 177 AtomicBFloat16MinMaxINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16344, 20), 414}, // 178 AtomicFloat16AddEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14791, 23), 368}, // 179 AtomicFloat16MinMaxEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14037, 22), 337}, // 180 AtomicFloat16VectorNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16260, 20), 410}, // 181 AtomicFloat32AddEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14745, 23), 366}, // 182 AtomicFloat32MinMaxEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16280, 20), 411}, // 183 AtomicFloat64AddEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14768, 23), 367}, // 184 AtomicFloat64MinMaxEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17302, 32), 446}, // 185 AtomicInt16CompareExchangeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9959, 14), 161}, // 186 AtomicStorage in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11416, 17), 242}, // 187 AtomicStorageOps in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16989, 22), 434}, // 188 BFloat16ArithmeticEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16385, 24), 416}, // 189 BFloat16ConversionINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12174, 29), 282}, // 190 BFloat16CooperativeMatrixKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12152, 22), 281}, // 191 BFloat16DotProductKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11840, 19), 263}, // 192 BFloat16MulAddQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12136, 16), 280}, // 193 BFloat16TypeKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17532, 20), 456}, // 194 BindlessImagesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13974, 18), 334}, // 195 BindlessTextureNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16155, 16), 405}, // 196 BitInstructions in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11067, 18), 226}, // 197 BitcastExtractEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15893, 20), 396}, // 198 BlockingPipesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15913, 19), 396}, // 199 BlockingPipesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17493, 19), 454}, // 200 CacheControlsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6502, 13), 171}, // 201 ClipDistance in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13576, 32), 322}, // 202 ComputeDerivativeGroupLinearKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13608, 31), 322}, // 203 ComputeDerivativeGroupLinearNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12426, 31), 301}, // 204 ComputeDerivativeGroupQuadsKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12457, 30), 301}, // 205 ComputeDerivativeGroupQuadsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12212, 16), 285}, // 206 ConstantDataKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14375, 30), 350}, // 207 CooperativeMatrixBlockLoadsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11785, 32), 261}, // 208 CooperativeMatrixConversionQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14134, 32), 345}, // 209 CooperativeMatrixConversionsEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14227, 31), 347}, // 210 CooperativeMatrixConversionsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14486, 32), 355}, // 211 CooperativeMatrixDecodeVectorNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14433, 34), 353}, // 212 CooperativeMatrixGetCoordinateEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10994, 21), 403}, // 213 CooperativeMatrixKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10929, 28), 219}, // 214 CooperativeMatrixLayoutsARM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13664, 20), 324}, // 215 CooperativeMatrixNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14258, 41), 348}, // 216 CooperativeMatrixPerElementOperationsEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14299, 40), 348}, // 217 CooperativeMatrixPerElementOperationsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14166, 31), 346}, // 218 CooperativeMatrixReductionsEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14197, 30), 346}, // 219 CooperativeMatrixReductionsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14339, 36), 349}, // 220 CooperativeMatrixTensorAddressingNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14017, 20), 336}, // 221 CooperativeVectorNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14405, 28), 351}, // 222 CooperativeVectorTrainingNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7249, 16), 211}, // 223 CoreBuiltinsARM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6515, 13), 172}, // 224 CullDistance in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16364, 21), 415}, // 225 DebugInfoModuleINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13787, 25), 329}, // 226 DemoteToHelperInvocation in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13812, 28), 329}, // 227 DemoteToHelperInvocationEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11555, 18), 248}, // 228 DenormFlushToZero in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11540, 15), 247}, // 229 DenormPreserve in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10406, 18), 190}, // 230 DerivativeControl in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8003, 18), 284}, // 231 DescriptorHeapEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9787, 19), 425}, // 232 DeviceBarrierINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9930, 14), 159}, // 233 DeviceEnqueue in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7609, 12), 238}, // 234 DeviceGroup in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13840, 23), 330}, // 235 DisplacementMicromapNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16106, 11), 401}, // 236 DotProduct in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17618, 27), 459}, // 237 DotProductBFloat16AccVALVE in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17585, 33), 458}, // 238 DotProductFloat16AccFloat16VALVE in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17552, 33), 457}, // 239 DotProductFloat16AccFloat32VALVE in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17645, 32), 460}, // 240 DotProductFloat8AccFloat32VALVE in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16000, 22), 399}, // 241 DotProductInput4x8Bit in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16022, 25), 399}, // 242 DotProductInput4x8BitKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16047, 28), 400}, // 243 DotProductInput4x8BitPacked in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16075, 31), 400}, // 244 DotProductInput4x8BitPackedKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15959, 19), 398}, // 245 DotProductInputAll in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15978, 22), 398}, // 246 DotProductInputAllKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16117, 14), 401}, // 247 DotProductKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7512, 15), 229}, // 248 DrawParameters in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14848, 16), 371}, // 249 ExpectAssumeKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16211, 7), 408}, // 250 FMAKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15078, 20), 378}, // 251 FPFastMathModeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16651, 29), 424}, // 252 FPGAArgumentInterfacesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16680, 28), 424}, // 253 FPGAArgumentInterfacesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15642, 25), 391}, // 254 FPGABufferLocationALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15667, 24), 391}, // 255 FPGABufferLocationINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15410, 28), 386}, // 256 FPGAClusterAttributesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15438, 27), 386}, // 257 FPGAClusterAttributesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16462, 30), 419}, // 258 FPGAClusterAttributesV2ALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16492, 29), 419}, // 259 FPGAClusterAttributesV2INTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15494, 21), 388}, // 260 FPGADSPControlALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15515, 20), 388}, // 261 FPGADSPControlINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15561, 41), 390}, // 262 FPGAInvocationPipeliningAttributesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15602, 40), 390}, // 263 FPGAInvocationPipeliningAttributesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15335, 26), 384}, // 264 FPGAKernelAttributesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16521, 28), 420}, // 265 FPGAKernelAttributesv2INTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16602, 25), 423}, // 266 FPGALatencyControlALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16627, 24), 423}, // 267 FPGALatencyControlINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15268, 23), 382}, // 268 FPGALoopControlsALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15291, 22), 382}, // 269 FPGALoopControlsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15361, 25), 385}, // 270 FPGAMemoryAccessesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15386, 24), 385}, // 271 FPGAMemoryAccessesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15025, 27), 377}, // 272 FPGAMemoryAttributesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15052, 26), 377}, // 273 FPGAMemoryAttributesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15932, 14), 397}, // 274 FPGARegALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15946, 13), 397}, // 275 FPGARegINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16586, 16), 422}, // 276 FPMaxErrorINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9844, 8), 150}, // 277 Float16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9830, 14), 149}, // 278 Float16Buffer in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11976, 16), 269}, // 279 Float16ImageAMD in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11025, 10), 223}, // 280 Float4EXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16873, 36), 430}, // 281 Float4MatrixMultiplyAccumulateINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9852, 8), 151}, // 282 Float64 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11015, 10), 222}, // 283 Float6EXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10967, 27), 221}, // 284 Float8CooperativeMatrixEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10957, 10), 220}, // 285 Float8EXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16837, 36), 429}, // 286 Float8MatrixMultiplyAccumulateINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11035, 22), 224}, // 287 Float8UnsignedE8M0EXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16196, 15), 407}, // 288 FloatControls2 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16909, 26), 431}, // 289 FloatConversionsFToFINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16935, 26), 432}, // 290 FloatConversionsFToSINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14644, 23), 361}, // 291 FloatingPointModeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8469, 23), 300}, // 292 FragmentBarycentricKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12404, 22), 300}, // 293 FragmentBarycentricNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8558, 19), 302}, // 294 FragmentDensityEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8279, 24), 296}, // 295 FragmentFullyCoveredEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12014, 16), 271}, // 296 FragmentMaskAMD in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13755, 32), 328}, // 297 FragmentShaderPixelInterlockEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13684, 33), 325}, // 298 FragmentShaderSampleInterlockEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13717, 38), 326}, // 299 FragmentShaderShadingRateInterlockEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7574, 23), 227}, // 300 FragmentShadingRateKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14999, 26), 376}, // 301 FunctionFloatControlINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14690, 22), 363}, // 302 FunctionPointersINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17213, 22), 442}, // 303 FunctionVariantsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10251, 15), 177}, // 304 GenericPointer in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6560, 9), 143}, // 305 Geometry in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10001, 18), 164}, // 306 GeometryPointSize in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12332, 28), 291}, // 307 GeometryShaderPassthroughNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10464, 16), 193}, // 308 GeometryStreams in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16738, 36), 427}, // 309 GlobalVariableFPGADecorationsALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16774, 35), 427}, // 310 GlobalVariableFPGADecorationsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16708, 30), 426}, // 311 GlobalVariableHostAccessINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10920, 9), 218}, // 312 GraphARM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7092, 16), 200}, // 313 GroupNonUniform in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10603, 26), 202}, // 314 GroupNonUniformArithmetic in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7347, 22), 203}, // 315 GroupNonUniformBallot in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10683, 25), 206}, // 316 GroupNonUniformClustered in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12501, 30), 303}, // 317 GroupNonUniformPartitionedEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12531, 29), 303}, // 318 GroupNonUniformPartitionedNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10708, 20), 207}, // 319 GroupNonUniformQuad in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16171, 25), 406}, // 320 GroupNonUniformRotateKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10629, 23), 204}, // 321 GroupNonUniformShuffle in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10652, 31), 205}, // 322 GroupNonUniformShuffleRelative in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10583, 20), 201}, // 323 GroupNonUniformVote in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17415, 26), 451}, // 324 GroupUniformArithmeticKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9923, 7), 158}, // 325 Groups in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15866, 14), 395}, // 326 IOPipesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15880, 13), 395}, // 327 IOPipesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10320, 8), 183}, // 328 Image1D in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9879, 11), 154}, // 329 ImageBasic in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10342, 12), 186}, // 330 ImageBuffer in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10197, 15), 173}, // 331 ImageCubeArray in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12387, 17), 298}, // 332 ImageFootprintNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11992, 22), 270}, // 333 ImageGatherBiasLodAMD in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10019, 20), 165}, // 334 ImageGatherExtended in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11947, 29), 268}, // 335 ImageGatherExtendedModesQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11925, 22), 267}, // 336 ImageGatherLinearQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10354, 13), 187}, // 337 ImageMSArray in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9905, 12), 156}, // 338 ImageMipmap in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10395, 11), 189}, // 339 ImageQuery in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9890, 15), 155}, // 340 ImageReadWrite in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12030, 21), 273}, // 341 ImageReadWriteLodAMD in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10229, 10), 175}, // 342 ImageRect in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14712, 24), 364}, // 343 IndirectReferencesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10271, 16), 179}, // 344 InputAttachment in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12646, 36), 306}, // 345 InputAttachmentArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12682, 39), 306}, // 346 InputAttachmentArrayDynamicIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13187, 39), 313}, // 347 InputAttachmentArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13226, 42), 313}, // 348 InputAttachmentArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9973, 6), 162}, // 349 Int16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17334, 18), 447}, // 350 Int16AtomicsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12109, 27), 279}, // 351 Int4CooperativeMatrixINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12095, 14), 278}, // 352 Int4TypeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9860, 6), 152}, // 353 Int64 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9866, 13), 153}, // 354 Int64Atomics in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12051, 14), 274}, // 355 Int64ImageEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10266, 5), 178}, // 356 Int8 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14667, 23), 362}, // 357 IntegerFunctions2INTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10424, 22), 191}, // 358 InterpolationFunction in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17677, 17), 461}, // 359 IntrinsicSAMSUNG in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6251, 7), 147}, // 360 Kernel in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15313, 22), 383}, // 361 KernelAttributesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9813, 8), 146}, // 362 Linkage in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9944, 15), 160}, // 363 LiteralSampler in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16300, 20), 412}, // 364 LongCompositesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14097, 14), 343}, // 365 LongVectorEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15465, 15), 387}, // 366 LoopFuseALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15480, 14), 387}, // 367 LoopFuseINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11057, 10), 225}, // 368 MXInt8EXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17468, 25), 453}, // 369 MaskedGatherScatterINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9806, 7), 141}, // 370 Matrix in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15535, 26), 389}, // 371 MemoryAccessAliasingINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6623, 15), 299}, // 372 MeshShadingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6609, 14), 297}, // 373 MeshShadingNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10303, 7), 181}, // 374 MinLod in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7631, 10), 239}, // 375 MultiView in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6711, 14), 196}, // 376 MultiViewport in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11902, 23), 266}, // 377 MultipleWaitQueuesQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10558, 13), 198}, // 378 NamedBarrier in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16320, 11), 413}, // 379 OptNoneEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16331, 13), 413}, // 380 OptNoneINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17404, 11), 450}, // 381 PauseINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8221, 20), 295}, // 382 PerViewAttributesNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6445, 31), 321}, // 383 PhysicalStorageBufferAddresses in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13542, 34), 321}, // 384 PhysicalStorageBufferAddressesEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10571, 12), 199}, // 385 PipeStorage in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9917, 6), 157}, // 386 Pipes in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12228, 16), 286}, // 387 PoisonFreezeKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17284, 18), 445}, // 388 PredicatedIOINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14077, 20), 342}, // 389 PushConstantBanksNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12080, 15), 277}, // 390 QuadControlKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14059, 18), 339}, // 391 RawAccessChainsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9715, 15), 402}, // 392 RayCullMaskKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11653, 12), 253}, // 393 RayQueryKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12259, 44), 289}, // 394 RayQueryMultiLevelAccelerationStructureAMDX in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13992, 25), 335}, // 395 RayQueryPositionFetchKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11630, 23), 252}, // 396 RayQueryProvisionalKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9662, 41), 352}, // 397 RayTracingClusterAccelerationStructureNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9234, 33), 338}, // 398 RayTracingDisplacementMicromapNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6595, 14), 256}, // 399 RayTracingKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9416, 39), 341}, // 400 RayTracingLinearSweptSpheresGeometryNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9120, 23), 318}, // 401 RayTracingMotionBlurNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8058, 46), 288}, // 402 RayTracingMultiLevelAccelerationStructureAMDX in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6582, 13), 317}, // 403 RayTracingNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13892, 29), 331}, // 404 RayTracingOpacityMicromapEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16218, 42), 409}, // 405 RayTracingOpacityMicromapExecutionModeKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13863, 29), 331}, // 406 RayTracingOpacityMicromapKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9173, 27), 316}, // 407 RayTracingPositionFetchKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13639, 25), 323}, // 408 RayTracingProvisionalKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9377, 28), 340}, // 409 RayTracingSpheresGeometryNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11684, 32), 255}, // 410 RayTraversalPrimitiveCullingKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17512, 20), 455}, // 411 RegisterLimitsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16131, 24), 404}, // 412 ReplicatedCompositesEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14623, 21), 360}, // 413 RoundToInfinityINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17381, 23), 449}, // 414 RoundedDivideSqrtINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11598, 16), 250}, // 415 RoundingModeRTE in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11614, 16), 251}, // 416 RoundingModeRTZ in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15807, 30), 394}, // 417 RuntimeAlignedAttributeALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15837, 29), 394}, // 418 RuntimeAlignedAttributeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12597, 23), 305}, // 419 RuntimeDescriptorArray in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12620, 26), 305}, // 420 RuntimeDescriptorArrayEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12303, 29), 290}, // 421 SampleMaskOverrideCoverageNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11433, 28), 243}, // 422 SampleMaskPostDepthCoverage in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6841, 18), 174}, // 423 SampleRateShading in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10310, 10), 182}, // 424 Sampled1D in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10328, 14), 185}, // 425 SampledBuffer in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10212, 17), 184}, // 426 SampledCubeArray in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10097, 33), 168}, // 427 SampledImageArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12960, 36), 310}, // 428 SampledImageArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12996, 39), 310}, // 429 SampledImageArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10239, 12), 176}, // 430 SampledRect in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6485, 7), 142}, // 431 Shader in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14111, 23), 344}, // 432 Shader64BitIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12065, 15), 275}, // 433 ShaderClockKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7954, 18), 276}, // 434 ShaderEnqueueAMDX in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13947, 27), 333}, // 435 ShaderInvocationReorderEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13921, 26), 332}, // 436 ShaderInvocationReorderNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6657, 12), 208}, // 437 ShaderLayer in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12560, 17), 304}, // 438 ShaderNonUniform in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12577, 20), 304}, // 439 ShaderNonUniformEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9488, 19), 327}, // 440 ShaderSMBuiltinsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8160, 19), 294}, // 441 ShaderStereoViewNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6725, 20), 209}, // 442 ShaderViewportIndex in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6669, 28), 292}, // 443 ShaderViewportIndexLayerEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12360, 27), 292}, // 444 ShaderViewportIndexLayerNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8119, 21), 293}, // 445 ShaderViewportMaskNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12487, 14), 302}, // 446 ShadingRateNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11573, 25), 249}, // 447 SignedZeroInfNanPreserve in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10287, 16), 180}, // 448 SparseResidency in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17192, 21), 441}, // 449 SpecConditionalINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16409, 16), 417}, // 450 SplitBarrierEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16425, 18), 417}, // 451 SplitBarrierINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7908, 17), 272}, // 452 StencilExportEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11221, 25), 234}, // 453 StorageBuffer16BitAccess in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11461, 24), 244}, // 454 StorageBuffer8BitAccess in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10130, 34), 169}, // 455 StorageBufferArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13035, 37), 311}, // 456 StorageBufferArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13072, 40), 311}, // 457 StorageBufferArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10164, 33), 170}, // 458 StorageImageArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13112, 36), 312}, // 459 StorageImageArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13148, 39), 312}, // 460 StorageImageArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10367, 28), 188}, // 461 StorageImageExtendedFormats in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10039, 24), 166}, // 462 StorageImageMultisample in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10480, 30), 194}, // 463 StorageImageReadWithoutFormat in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10510, 31), 195}, // 464 StorageImageWriteWithoutFormat in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11348, 21), 237}, // 465 StorageInputOutput16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11326, 22), 236}, // 466 StoragePushConstant16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11519, 21), 246}, // 467 StoragePushConstant8 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10843, 37), 216}, // 468 StorageTensorArrayDynamicIndexingARM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10880, 40), 217}, // 469 StorageTensorArrayNonUniformIndexingARM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12802, 39), 308}, // 470 StorageTexelBufferArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12841, 42), 308}, // 471 StorageTexelBufferArrayDynamicIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13355, 42), 315}, // 472 StorageTexelBufferArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13397, 45), 315}, // 473 StorageTexelBufferArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11309, 17), 235}, // 474 StorageUniform16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11246, 28), 234}, // 475 StorageUniformBufferBlock16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17011, 23), 435}, // 476 Subgroup2DBlockIOINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17034, 30), 436}, // 477 Subgroup2DBlockTransformINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17064, 30), 437}, // 478 Subgroup2DBlockTransposeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14935, 39), 374}, // 479 SubgroupAvcMotionEstimationChromaINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14864, 33), 372}, // 480 SubgroupAvcMotionEstimationINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14897, 38), 373}, // 481 SubgroupAvcMotionEstimationIntraINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7108, 18), 228}, // 482 SubgroupBallotKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16809, 28), 428}, // 483 SubgroupBitcastShuffleINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14539, 27), 357}, // 484 SubgroupBufferBlockIOINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16961, 28), 433}, // 485 SubgroupBufferPrefetchINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10541, 17), 197}, // 486 SubgroupDispatch in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14566, 26), 358}, // 487 SubgroupImageBlockIOINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14592, 31), 359}, // 488 SubgroupImageMediaBlockIOINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17094, 38), 438}, // 489 SubgroupMatrixMultiplyAccumulateINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14518, 21), 356}, // 490 SubgroupShuffleINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11859, 17), 264}, // 491 SubgroupSizeQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11205, 16), 233}, // 492 SubgroupVoteKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16549, 19), 421}, // 493 TaskSequenceALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16568, 18), 421}, // 494 TaskSequenceINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14467, 19), 354}, // 495 TensorAddressingNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17441, 27), 452}, // 496 TensorFloat32RoundingINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10832, 11), 215}, // 497 TensorsARM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17132, 28), 439}, // 498 TernaryBitwiseFunctionINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6569, 13), 144}, // 499 Tessellation in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9979, 22), 163}, // 500 TessellationPointSize in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11817, 23), 262}, // 501 TextureBlockMatch2QCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11763, 22), 259}, // 502 TextureBlockMatchQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11742, 21), 258}, // 503 TextureBoxFilterQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11716, 26), 257}, // 504 TextureSampleWeightedQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10746, 28), 212}, // 505 TileImageColorReadAccessEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10774, 28), 213}, // 506 TileImageDepthReadAccessEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10802, 30), 214}, // 507 TileImageStencilReadAccessEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7671, 16), 260}, // 508 TileShadingQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10446, 18), 192}, // 509 TransformFeedback in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15760, 24), 393}, // 510 USMStorageClassesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15784, 23), 393}, // 511 USMStorageClassesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11274, 35), 235}, // 512 UniformAndStorageBuffer16BitAccess in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11485, 34), 245}, // 513 UniformAndStorageBuffer8BitAccess in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10063, 34), 167}, // 514 UniformBufferArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12883, 37), 309}, // 515 UniformBufferArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12920, 40), 309}, // 516 UniformBufferArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10728, 18), 210}, // 517 UniformDecoration in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12721, 39), 307}, // 518 UniformTexelBufferArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12760, 42), 307}, // 519 UniformTexelBufferArrayDynamicIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13268, 42), 314}, // 520 UniformTexelBufferArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13310, 45), 314}, // 521 UniformTexelBufferArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15238, 30), 381}, // 522 UnstructuredLoopControlsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11665, 19), 254}, // 523 UntypedPointersKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17160, 32), 440}, // 524 UntypedVariableLengthArrayINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14974, 25), 375}, // 525 VariableLengthArrayINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11399, 17), 241}, // 526 VariablePointers in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11369, 30), 240}, // 527 VariablePointersStorageBuffer in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9821, 9), 148}, // 528 Vector16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14833, 15), 370}, // 529 VectorAnyINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14814, 19), 369}, // 530 VectorComputeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11876, 26), 265}, // 531 VectorImageOperationsQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13442, 18), 319}, // 532 VulkanMemoryModel in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13481, 29), 320}, // 533 VulkanMemoryModelDeviceScope in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13510, 32), 320}, // 534 VulkanMemoryModelDeviceScopeKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13460, 21), 319}, // 535 VulkanMemoryModelKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12244, 15), 287}, // 536 WeakLinkageAMD in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11161, 44), 232}, // 537 WorkgroupMemoryExplicitLayout16BitAccessKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11118, 43), 231}, // 538 WorkgroupMemoryExplicitLayout8BitAccessKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11085, 33), 230}, // 539 WorkgroupMemoryExplicitLayoutKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17706, 8), 463}, // 540 Address in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17714, 8), 464}, // 541 Boolean in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17722, 6), 465}, // 542 Float in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17728, 7), 466}, // 543 Signed in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17735, 11), 467}, // 544 SignedChar in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17746, 9), 468}, // 545 Unsigned in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17755, 13), 469}, // 546 UnsignedChar in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17694, 12), 462}, // 547 Unspecified in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17768, 6), 470}, // 548 Class in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE
  {IR(17774, 10), 471}, // 549 Structure in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE
  {IR(17784, 6), 472}, // 550 Union in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE
  {IR(17805, 20), 474}, // 551 ImportedDeclaration in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY
  {IR(17790, 15), 473}, // 552 ImportedModule in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY
  {IR(17914, 15), 482}, // 553 FlagArtificial in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17929, 13), 483}, // 554 FlagExplicit in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17902, 12), 481}, // 555 FlagFwdDecl in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17992, 21), 487}, // 556 FlagIndirectVariable in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17885, 17), 480}, // 557 FlagIsDefinition in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18069, 16), 491}, // 558 FlagIsEnumClass in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17873, 12), 479}, // 559 FlagIsLocal in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18053, 16), 490}, // 560 FlagIsOptimized in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17846, 14), 477}, // 561 FlagIsPrivate in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17830, 16), 476}, // 562 FlagIsProtected in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17860, 13), 478}, // 563 FlagIsPublic in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18013, 20), 488}, // 564 FlagLValueReference in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17957, 18), 485}, // 565 FlagObjectPointer in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17942, 15), 484}, // 566 FlagPrototyped in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18033, 20), 489}, // 567 FlagRValueReference in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17975, 17), 486}, // 568 FlagStaticMember in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18105, 24), 493}, // 569 FlagTypePassByReference in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18085, 20), 492}, // 570 FlagTypePassByValue in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17825, 5), 475}, // 571 None in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18190, 9), 498}, // 572 BitPiece in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18222, 7), 502}, // 573 Constu in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18129, 6), 494}, // 574 Deref in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18229, 9), 503}, // 575 Fragment in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18140, 6), 496}, // 576 Minus in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18135, 5), 495}, // 577 Plus in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18179, 11), 497}, // 578 PlusUconst in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18211, 11), 501}, // 579 StackValue in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18199, 5), 499}, // 580 Swap in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18204, 7), 500}, // 581 Xderef in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18274, 11), 507}, // 582 AtomicType in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18238, 10), 504}, // 583 ConstType in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18261, 13), 506}, // 584 RestrictType in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18248, 13), 505}, // 585 VolatileType in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18285, 10), 508}, // 586 Float16NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18295, 10), 509}, // 587 Float32NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18305, 10), 510}, // 588 Float64NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18473, 12), 521}, // 589 FloatE4M3NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18485, 12), 522}, // 590 FloatE5M2NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18328, 14), 512}, // 591 SignedInt16NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18342, 14), 513}, // 592 SignedInt32NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18356, 14), 514}, // 593 SignedInt64NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18315, 13), 511}, // 594 SignedInt8NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18433, 19), 519}, // 595 SignedInt8PackedNV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18385, 16), 516}, // 596 UnsignedInt16NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18401, 16), 517}, // 597 UnsignedInt32NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18417, 16), 518}, // 598 UnsignedInt64NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18370, 15), 515}, // 599 UnsignedInt8NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18452, 21), 520}, // 600 UnsignedInt8PackedNV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18549, 28), 526}, // 601 ColumnBlockedInterleavedARM in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {IR(18509, 15), 524}, // 602 ColumnMajorKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {IR(18524, 25), 525}, // 603 RowBlockedInterleavedARM in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {IR(18497, 12), 523}, // 604 RowMajorKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {IR(18585, 27), 528}, // 605 MatrixASignedComponentsKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {IR(18612, 27), 529}, // 606 MatrixBSignedComponentsKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {IR(18639, 27), 530}, // 607 MatrixCSignedComponentsKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {IR(18666, 32), 531}, // 608 MatrixResultSignedComponentsKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {IR(18577, 8), 527}, // 609 NoneKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {IR(18698, 26), 532}, // 610 SaturatingAccumulationKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {IR(18735, 4), 535}, // 611 2x2 in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE
  {IR(18728, 7), 534}, // 612 Column in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE
  {IR(18724, 4), 533}, // 613 Row in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE
  {IR(18739, 11), 536}, // 614 MatrixAKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE
  {IR(18761, 21), 538}, // 615 MatrixAccumulatorKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE
  {IR(18750, 11), 537}, // 616 MatrixBKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE
  {IR(18793, 14), 540}, // 617 ColumnMajorNV in SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {IR(18807, 21), 541}, // 618 InferencingOptimalNV in SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {IR(18782, 11), 539}, // 619 RowMajorNV in SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {IR(18828, 18), 542}, // 620 TrainingOptimalNV in SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {IR(17706, 8), 544}, // 621 Address in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17714, 8), 545}, // 622 Boolean in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17722, 6), 546}, // 623 Float in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17728, 7), 547}, // 624 Signed in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17735, 11), 548}, // 625 SignedChar in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17746, 9), 549}, // 626 Unsigned in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17755, 13), 550}, // 627 UnsignedChar in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17694, 12), 543}, // 628 Unspecified in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17768, 6), 551}, // 629 Class in SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE
  {IR(17774, 10), 552}, // 630 Structure in SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE
  {IR(17784, 6), 553}, // 631 Union in SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE
  {IR(17914, 15), 561}, // 632 FlagArtificial in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17929, 13), 562}, // 633 FlagExplicit in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17902, 12), 560}, // 634 FlagFwdDecl in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17992, 21), 566}, // 635 FlagIndirectVariable in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17885, 17), 559}, // 636 FlagIsDefinition in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17873, 12), 558}, // 637 FlagIsLocal in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18053, 16), 569}, // 638 FlagIsOptimized in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17846, 14), 556}, // 639 FlagIsPrivate in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17830, 16), 555}, // 640 FlagIsProtected in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17860, 13), 557}, // 641 FlagIsPublic in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18013, 20), 567}, // 642 FlagLValueReference in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17957, 18), 564}, // 643 FlagObjectPointer in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17942, 15), 563}, // 644 FlagPrototyped in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18033, 20), 568}, // 645 FlagRValueReference in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17975, 17), 565}, // 646 FlagStaticMember in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17825, 5), 554}, // 647 None in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18190, 9), 574}, // 648 BitPiece in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18222, 7), 578}, // 649 Constu in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18129, 6), 570}, // 650 Deref in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18140, 6), 572}, // 651 Minus in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18135, 5), 571}, // 652 Plus in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18179, 11), 573}, // 653 PlusUconst in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18211, 11), 577}, // 654 StackValue in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18199, 5), 575}, // 655 Swap in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18204, 7), 576}, // 656 Xderef in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18238, 10), 579}, // 657 ConstType in SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER
  {IR(18261, 13), 581}, // 658 RestrictType in SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER
  {IR(18248, 13), 580}, // 659 VolatileType in SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER
  {IR(21596, 16), 703}, // 660 AliasScopeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19055, 8), 601}, // 661 Aliased in SPV_OPERAND_TYPE_DECORATION
  {IR(20216, 15), 657}, // 662 AliasedPointer in SPV_OPERAND_TYPE_DECORATION
  {IR(20231, 18), 657}, // 663 AliasedPointerEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(19533, 10), 625}, // 664 Alignment in SPV_OPERAND_TYPE_DECORATION
  {IR(19577, 12), 627}, // 665 AlignmentId in SPV_OPERAND_TYPE_DECORATION
  {IR(18906, 12), 588}, // 666 ArrayStride in SPV_OPERAND_TYPE_DECORATION
  {IR(19957, 17), 644}, // 667 ArrayStrideIdEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(21146, 15), 691}, // 668 BankBitsALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21161, 14), 691}, // 669 BankBitsINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20325, 7), 661}, // 670 BankNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20859, 16), 684}, // 671 BankwidthALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(20875, 15), 684}, // 672 BankwidthINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19210, 8), 614}, // 673 Binding in SPV_OPERAND_TYPE_DECORATION
  {IR(20350, 16), 663}, // 674 BindlessImageNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20332, 18), 662}, // 675 BindlessSamplerNV in SPV_OPERAND_TYPE_DECORATION
  {IR(18870, 6), 584}, // 676 Block in SPV_OPERAND_TYPE_DECORATION
  {IR(19717, 22), 634}, // 677 BlockMatchSamplerQCOM in SPV_OPERAND_TYPE_DECORATION
  {IR(19695, 22), 633}, // 678 BlockMatchTextureQCOM in SPV_OPERAND_TYPE_DECORATION
  {IR(20381, 13), 665}, // 679 BoundImageNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20366, 15), 664}, // 680 BoundSamplerNV in SPV_OPERAND_TYPE_DECORATION
  {IR(18876, 12), 585}, // 681 BufferBlock in SPV_OPERAND_TYPE_DECORATION
  {IR(21756, 21), 708}, // 682 BufferLocationALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21777, 20), 708}, // 683 BufferLocationINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(18987, 8), 593}, // 684 BuiltIn in SPV_OPERAND_TYPE_DECORATION
  {IR(21315, 20), 696}, // 685 BurstCoalesceALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21335, 19), 696}, // 686 BurstCoalesceINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(18953, 8), 592}, // 687 CPacked in SPV_OPERAND_TYPE_DECORATION
  {IR(23003, 22), 731}, // 688 CacheControlLoadINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(23062, 23), 732}, // 689 CacheControlStoreINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21354, 16), 697}, // 690 CacheSizeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21370, 15), 697}, // 691 CacheSizeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19020, 9), 597}, // 692 Centroid in SPV_OPERAND_TYPE_DECORATION
  {IR(20464, 13), 669}, // 693 ClobberINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19081, 9), 604}, // 694 Coherent in SPV_OPERAND_TYPE_DECORATION
  {IR(18897, 9), 587}, // 695 ColMajor in SPV_OPERAND_TYPE_DECORATION
  {IR(19194, 10), 612}, // 696 Component in SPV_OPERAND_TYPE_DECORATION
  {IR(22950, 17), 730}, // 697 ConditionalINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22179, 28), 718}, // 698 ConduitKernelArgumentALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22207, 27), 718}, // 699 ConduitKernelArgumentINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19072, 9), 603}, // 700 Constant in SPV_OPERAND_TYPE_DECORATION
  {IR(20394, 30), 666}, // 701 CooperativeMatrixTransposeEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(20610, 14), 676}, // 702 CounterBuffer in SPV_OPERAND_TYPE_DECORATION
  {IR(19218, 14), 615}, // 703 DescriptorSet in SPV_OPERAND_TYPE_DECORATION
  {IR(21385, 29), 698}, // 704 DontStaticallyCoalesceALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21414, 28), 698}, // 705 DontStaticallyCoalesceINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20968, 17), 687}, // 706 DoublepumpALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(20985, 16), 687}, // 707 DoublepumpINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19739, 18), 635}, // 708 ExplicitInterpAMD in SPV_OPERAND_TYPE_DECORATION
  {IR(19403, 15), 621}, // 709 FPFastMathMode in SPV_OPERAND_TYPE_DECORATION
  {IR(22041, 26), 715}, // 710 FPMaxErrorDecorationINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19353, 15), 620}, // 711 FPRoundingMode in SPV_OPERAND_TYPE_DECORATION
  {IR(19009, 5), 595}, // 712 Flat in SPV_OPERAND_TYPE_DECORATION
  {IR(21175, 21), 692}, // 713 ForcePow2DepthALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21196, 20), 692}, // 714 ForcePow2DepthINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19305, 14), 619}, // 715 FuncParamAttr in SPV_OPERAND_TYPE_DECORATION
  {IR(20521, 21), 672}, // 716 FuncParamIOKindINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20752, 24), 680}, // 717 FunctionDenormModeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21870, 31), 710}, // 718 FunctionFloatingPointModeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20695, 26), 679}, // 719 FunctionRoundingModeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21506, 26), 701}, // 720 FuseLoopsInFunctionALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21532, 25), 701}, // 721 FuseLoopsInFunctionINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(18942, 11), 591}, // 722 GLSLPacked in SPV_OPERAND_TYPE_DECORATION
  {IR(18931, 11), 590}, // 723 GLSLShared in SPV_OPERAND_TYPE_DECORATION
  {IR(20584, 26), 675}, // 724 GlobalVariableOffsetINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20294, 31), 660}, // 725 HitObjectShaderRecordBufferEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(20264, 30), 659}, // 726 HitObjectShaderRecordBufferNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20624, 24), 676}, // 727 HlslCounterBufferGOOGLE in SPV_OPERAND_TYPE_DECORATION
  {IR(20661, 19), 677}, // 728 HlslSemanticGOOGLE in SPV_OPERAND_TYPE_DECORATION
  {IR(22801, 16), 727}, // 729 HostAccessINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21797, 20), 709}, // 730 IOPipeStorageALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21817, 19), 709}, // 731 IOPipeStorageINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22893, 29), 729}, // 732 ImplementInRegisterMapALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22922, 28), 729}, // 733 ImplementInRegisterMapINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19204, 6), 613}, // 734 Index in SPV_OPERAND_TYPE_DECORATION
  {IR(22864, 15), 728}, // 735 InitModeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22879, 14), 728}, // 736 InitModeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21625, 25), 705}, // 737 InitiationIntervalALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21650, 24), 705}, // 738 InitiationIntervalINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19512, 21), 624}, // 739 InputAttachmentIndex in SPV_OPERAND_TYPE_DECORATION
  {IR(17677, 17), 733}, // 740 IntrinsicSAMSUNG in SPV_OPERAND_TYPE_DECORATION
  {IR(19036, 10), 599}, // 741 Invariant in SPV_OPERAND_TYPE_DECORATION
  {IR(22118, 31), 717}, // 742 LatencyControlConstraintALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22149, 30), 717}, // 743 LatencyControlConstraintINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22067, 26), 716}, // 744 LatencyControlLabelALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22093, 25), 716}, // 745 LatencyControlLabelINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19480, 18), 622}, // 746 LinkageAttributes in SPV_OPERAND_TYPE_DECORATION
  {IR(19185, 9), 611}, // 747 Location in SPV_OPERAND_TYPE_DECORATION
  {IR(22297, 34), 720}, // 748 MMHostInterfaceAddressWidthALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22331, 33), 720}, // 749 MMHostInterfaceAddressWidthINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22364, 31), 721}, // 750 MMHostInterfaceDataWidthALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22395, 30), 721}, // 751 MMHostInterfaceDataWidthINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22425, 29), 722}, // 752 MMHostInterfaceLatencyALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22454, 28), 722}, // 753 MMHostInterfaceLatencyINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22585, 30), 724}, // 754 MMHostInterfaceMaxBurstALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22615, 29), 724}, // 755 MMHostInterfaceMaxBurstINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22516, 35), 723}, // 756 MMHostInterfaceReadWriteModeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22551, 34), 723}, // 757 MMHostInterfaceReadWriteModeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22644, 33), 725}, // 758 MMHostInterfaceWaitRequestALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22677, 32), 725}, // 759 MMHostInterfaceWaitRequestINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21557, 20), 702}, // 760 MathOpDSPModeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21577, 19), 702}, // 761 MathOpDSPModeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(18918, 13), 589}, // 762 MatrixStride in SPV_OPERAND_TYPE_DECORATION
  {IR(19543, 14), 626}, // 763 MaxByteOffset in SPV_OPERAND_TYPE_DECORATION
  {IR(19589, 16), 628}, // 764 MaxByteOffsetId in SPV_OPERAND_TYPE_DECORATION
  {IR(21674, 21), 706}, // 765 MaxConcurrencyALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21695, 20), 706}, // 766 MaxConcurrencyINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20890, 23), 685}, // 767 MaxPrivateCopiesALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(20913, 22), 685}, // 768 MaxPrivateCopiesINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21001, 20), 688}, // 769 MaxReplicatesALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21021, 19), 688}, // 770 MaxReplicatesINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21961, 18), 713}, // 771 MediaBlockIOINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20249, 15), 658}, // 772 MemberOffsetNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20805, 13), 682}, // 773 MemoryALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(20818, 12), 682}, // 774 MemoryINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21081, 12), 690}, // 775 MergeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21093, 11), 690}, // 776 MergeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21612, 13), 704}, // 777 NoAliasINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19498, 14), 623}, // 778 NoContraction in SPV_OPERAND_TYPE_DECORATION
  {IR(18995, 14), 594}, // 779 NoPerspective in SPV_OPERAND_TYPE_DECORATION
  {IR(19649, 13), 630}, // 780 NoSignedWrap in SPV_OPERAND_TYPE_DECORATION
  {IR(19662, 15), 631}, // 781 NoUnsignedWrap in SPV_OPERAND_TYPE_DECORATION
  {IR(19789, 20), 637}, // 782 NodeMaxPayloadsAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(19757, 32), 636}, // 783 NodeSharesPayloadLimitsWithAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(19102, 12), 606}, // 784 NonReadable in SPV_OPERAND_TYPE_DECORATION
  {IR(20156, 11), 655}, // 785 NonUniform in SPV_OPERAND_TYPE_DECORATION
  {IR(20167, 14), 655}, // 786 NonUniformEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(19090, 12), 605}, // 787 NonWritable in SPV_OPERAND_TYPE_DECORATION
  {IR(20830, 15), 683}, // 788 NumbanksALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(20845, 14), 683}, // 789 NumbanksINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19232, 7), 616}, // 790 Offset in SPV_OPERAND_TYPE_DECORATION
  {IR(19974, 12), 645}, // 791 OffsetIdEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(20000, 19), 647}, // 792 OverrideCoverageNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20019, 14), 648}, // 793 PassthroughNV in SPV_OPERAND_TYPE_DECORATION
  {IR(19014, 6), 596}, // 794 Patch in SPV_OPERAND_TYPE_DECORATION
  {IR(19929, 28), 643}, // 795 PayloadDispatchIndirectAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(19904, 25), 642}, // 796 PayloadNodeArraySizeAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(19852, 25), 640}, // 797 PayloadNodeBaseIndexAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(19832, 20), 639}, // 798 PayloadNodeNameAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(19877, 27), 641}, // 799 PayloadNodeSparseArrayAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(20080, 16), 651}, // 800 PerPrimitiveEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(20096, 15), 651}, // 801 PerPrimitiveNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20121, 10), 653}, // 802 PerTaskNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20131, 13), 654}, // 803 PerVertexKHR in SPV_OPERAND_TYPE_DECORATION
  {IR(20144, 12), 654}, // 804 PerVertexNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20111, 10), 652}, // 805 PerViewNV in SPV_OPERAND_TYPE_DECORATION
  {IR(21715, 21), 707}, // 806 PipelineEnableALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21736, 20), 707}, // 807 PipelineEnableINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21442, 15), 699}, // 808 PrefetchALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21457, 14), 699}, // 809 PrefetchINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20438, 26), 668}, // 810 ReferencedIndirectlyINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20776, 15), 681}, // 811 RegisterALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(20791, 14), 681}, // 812 RegisterINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22234, 32), 719}, // 813 RegisterMapKernelArgumentALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22266, 31), 719}, // 814 RegisterMapKernelArgumentINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(18846, 17), 582}, // 815 RelaxedPrecision in SPV_OPERAND_TYPE_DECORATION
  {IR(19046, 9), 600}, // 816 Restrict in SPV_OPERAND_TYPE_DECORATION
  {IR(20181, 16), 656}, // 817 RestrictPointer in SPV_OPERAND_TYPE_DECORATION
  {IR(20197, 19), 656}, // 818 RestrictPointerEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(18888, 9), 586}, // 819 RowMajor in SPV_OPERAND_TYPE_DECORATION
  {IR(20424, 14), 667}, // 820 SIMTCallINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19029, 7), 598}, // 821 Sample in SPV_OPERAND_TYPE_DECORATION
  {IR(19158, 20), 609}, // 822 SaturatedConversion in SPV_OPERAND_TYPE_DECORATION
  {IR(19605, 44), 629}, // 823 SaturatedToLargestFloat8NormalConversionEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(20052, 28), 650}, // 824 SecondaryViewportRelativeNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20477, 17), 670}, // 825 SideEffectsINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21040, 21), 689}, // 826 SimpleDualPortALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21061, 20), 689}, // 827 SimpleDualPortINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21901, 25), 711}, // 828 SingleElementVectorINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20935, 17), 686}, // 829 SinglepumpALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(20952, 16), 686}, // 830 SinglepumpINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(18863, 7), 583}, // 831 SpecId in SPV_OPERAND_TYPE_DECORATION
  {IR(22709, 27), 726}, // 832 StableKernelArgumentALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22736, 26), 726}, // 833 StableKernelArgumentINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20569, 15), 674}, // 834 StackCallINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21471, 18), 700}, // 835 StallEnableALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21489, 17), 700}, // 836 StallEnableINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21979, 16), 714}, // 837 StallFreeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21995, 15), 714}, // 838 StallFreeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19178, 7), 610}, // 839 Stream in SPV_OPERAND_TYPE_DECORATION
  {IR(21216, 17), 693}, // 840 StridesizeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21233, 16), 693}, // 841 StridesizeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19809, 23), 638}, // 842 TrackFinishWritingAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(21278, 19), 695}, // 843 TrueDualPortALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21297, 18), 695}, // 844 TrueDualPortINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19986, 14), 646}, // 845 UTFEncodedKHR in SPV_OPERAND_TYPE_DECORATION
  {IR(19114, 8), 607}, // 846 Uniform in SPV_OPERAND_TYPE_DECORATION
  {IR(19148, 10), 608}, // 847 UniformId in SPV_OPERAND_TYPE_DECORATION
  {IR(20648, 13), 677}, // 848 UserSemantic in SPV_OPERAND_TYPE_DECORATION
  {IR(20680, 15), 678}, // 849 UserTypeGOOGLE in SPV_OPERAND_TYPE_DECORATION
  {IR(21926, 35), 712}, // 850 VectorComputeCallableFunctionINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20542, 27), 673}, // 851 VectorComputeFunctionINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20494, 27), 671}, // 852 VectorComputeVariableINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20033, 19), 649}, // 853 ViewportRelativeNV in SPV_OPERAND_TYPE_DECORATION
  {IR(19063, 9), 602}, // 854 Volatile in SPV_OPERAND_TYPE_DECORATION
  {IR(19677, 18), 632}, // 855 WeightTextureQCOM in SPV_OPERAND_TYPE_DECORATION
  {IR(21249, 15), 694}, // 856 WordsizeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21264, 14), 694}, // 857 WordsizeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19239, 10), 617}, // 858 XfbBuffer in SPV_OPERAND_TYPE_DECORATION
  {IR(19249, 10), 618}, // 859 XfbStride in SPV_OPERAND_TYPE_DECORATION
  {IR(23085, 3), 734}, // 860 1D in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23088, 3), 735}, // 861 2D in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23091, 3), 736}, // 862 3D in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23104, 7), 739}, // 863 Buffer in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23094, 5), 737}, // 864 Cube in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23099, 5), 738}, // 865 Rect in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23111, 12), 740}, // 866 SubpassData in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23123, 17), 741}, // 867 TileImageDataEXT in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(24283, 20), 811}, // 868 ArithmeticPoisonKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23977, 15), 796}, // 869 CoalescingAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23566, 15), 772}, // 870 ContractionOff in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(11555, 18), 786}, // 871 DenormFlushToZero in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(11540, 15), 785}, // 872 DenormPreserve in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23336, 13), 755}, // 873 DepthGreater in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23349, 10), 756}, // 874 DepthLess in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23321, 15), 754}, // 875 DepthReplacing in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23359, 15), 757}, // 876 DepthUnchanged in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24418, 25), 815}, // 877 DerivativeGroupLinearKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24443, 24), 815}, // 878 DerivativeGroupLinearNV in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24371, 24), 814}, // 879 DerivativeGroupQuadsKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24395, 23), 814}, // 880 DerivativeGroupQuadsNV in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23925, 29), 794}, // 881 EarlyAndLateFragmentTestsAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23288, 19), 751}, // 882 EarlyFragmentTests in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24928, 18), 835}, // 883 FPFastMathDefault in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23593, 10), 774}, // 884 Finalizer in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24743, 26), 827}, // 885 FloatingPointModeALTINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24769, 27), 828}, // 886 FloatingPointModeIEEEINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23581, 12), 773}, // 887 Initializer in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23410, 11), 761}, // 888 InputLines in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23421, 20), 762}, // 889 InputLinesAdjacency in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23398, 12), 760}, // 890 InputPoints in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23451, 24), 764}, // 891 InputTrianglesAdjacency in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23140, 12), 742}, // 892 Invocations in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23992, 15), 797}, // 893 IsApiEntryAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23481, 9), 766}, // 894 Isolines in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23374, 10), 758}, // 895 LocalSize in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23384, 14), 759}, // 896 LocalSizeHint in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23661, 16), 779}, // 897 LocalSizeHintId in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23649, 12), 778}, // 898 LocalSizeId in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24007, 21), 798}, // 899 MaxNodeRecursionAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24052, 21), 801}, // 900 MaxNumWorkgroupsAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24818, 16), 830}, // 901 MaxWorkDimINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24796, 22), 829}, // 902 MaxWorkgroupSizeINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24904, 24), 834}, // 903 MaximallyReconvergesKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25040, 22), 840}, // 904 MaximumRegistersINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25062, 24), 841}, // 905 MaximumRegistersIdINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25017, 23), 839}, // 906 NamedBarrierCountINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25137, 27), 842}, // 907 NamedMaximumRegistersINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24834, 20), 831}, // 908 NoGlobalOffsetINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23677, 34), 780}, // 909 NonCoherentColorAttachmentReadEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23711, 34), 781}, // 910 NonCoherentDepthAttachmentReadEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23745, 36), 782}, // 911 NonCoherentStencilAttachmentReadEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23829, 34), 790}, // 912 NonCoherentTileAttachmentReadQCOM in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24854, 22), 832}, // 913 NumSIMDWorkitemsINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24946, 21), 836}, // 914 OpacityMicromapIdKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23272, 16), 750}, // 915 OriginLowerLeft in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23256, 16), 749}, // 916 OriginUpperLeft in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23518, 16), 769}, // 917 OutputLineStrip in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24303, 15), 812}, // 918 OutputLinesEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24318, 14), 812}, // 919 OutputLinesNV in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23505, 13), 768}, // 920 OutputPoints in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24332, 20), 813}, // 921 OutputPrimitivesEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24352, 19), 813}, // 922 OutputPrimitivesNV in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23534, 20), 770}, // 923 OutputTriangleStrip in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24467, 19), 816}, // 924 OutputTrianglesEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24486, 18), 816}, // 925 OutputTrianglesNV in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23490, 15), 767}, // 926 OutputVertices in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23237, 19), 748}, // 927 PixelCenterInteger in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24504, 25), 817}, // 928 PixelInterlockOrderedEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24529, 27), 818}, // 929 PixelInterlockUnorderedEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23307, 10), 752}, // 930 PointMode in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23811, 18), 784}, // 931 PostDepthCoverage in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24224, 19), 808}, // 932 QuadDerivativesKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23475, 6), 765}, // 933 Quads in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24991, 26), 838}, // 934 RegisterMapInterfaceINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24243, 20), 809}, // 935 RequireFullQuadsKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(11598, 16), 788}, // 936 RoundingModeRTE in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24722, 21), 826}, // 937 RoundingModeRTNINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24701, 21), 825}, // 938 RoundingModeRTPINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(11614, 16), 789}, // 939 RoundingModeRTZ in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24556, 26), 819}, // 940 SampleInterlockOrderedEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24582, 28), 820}, // 941 SampleInterlockUnorderedEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24876, 28), 833}, // 942 SchedulerTargetFmaxMhzINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(14111, 23), 823}, // 943 Shader64BitIndexingEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(7972, 16), 800}, // 944 ShaderIndexAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24610, 31), 821}, // 945 ShadingRateInterlockOrderedEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24641, 33), 822}, // 946 ShadingRateInterlockUnorderedEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24674, 27), 824}, // 947 SharedLocalMemorySizeINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24263, 20), 810}, // 948 SharesInputWithAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(11573, 25), 787}, // 949 SignedZeroInfNanPreserve in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23152, 13), 743}, // 950 SpacingEqual in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23165, 22), 744}, // 951 SpacingFractionalEven in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23187, 21), 745}, // 952 SpacingFractionalOdd in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24028, 24), 799}, // 953 StaticNumWorkgroupsAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24177, 25), 806}, // 954 StencilRefGreaterBackAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24101, 26), 803}, // 955 StencilRefGreaterFrontAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24202, 22), 807}, // 956 StencilRefLessBackAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24127, 23), 804}, // 957 StencilRefLessFrontAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23954, 23), 795}, // 958 StencilRefReplacingEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24150, 27), 805}, // 959 StencilRefUnchangedBackAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24073, 28), 802}, // 960 StencilRefUnchangedFrontAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24967, 24), 837}, // 961 StreamingInterfaceINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(7079, 13), 775}, // 962 SubgroupSize in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23904, 21), 793}, // 963 SubgroupSizeFullQCOM in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23883, 21), 792}, // 964 SubgroupSizeHalfQCOM in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23781, 30), 783}, // 965 SubgroupUniformControlFlowKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23603, 22), 776}, // 966 SubgroupsPerWorkgroup in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23625, 24), 777}, // 967 SubgroupsPerWorkgroupId in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23863, 20), 791}, // 968 TileShadingRateQCOM in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23441, 10), 763}, // 969 Triangles in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23554, 12), 771}, // 970 VecTypeHint in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23222, 15), 747}, // 971 VertexOrderCcw in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23208, 14), 746}, // 972 VertexOrderCw in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23317, 4), 753}, // 973 Xfb in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25302, 10), 854}, // 974 AnyHitKHR in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25312, 9), 854}, // 975 AnyHitNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25363, 12), 857}, // 976 CallableKHR in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25375, 11), 857}, // 977 CallableNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25321, 14), 855}, // 978 ClosestHitKHR in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25335, 13), 855}, // 979 ClosestHitNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(18229, 9), 847}, // 980 Fragment in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25214, 10), 848}, // 981 GLCompute in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(6560, 9), 846}, // 982 Geometry in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25271, 16), 853}, // 983 IntersectionKHR in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25287, 15), 853}, // 984 IntersectionNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(6251, 7), 849}, // 985 Kernel in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25394, 8), 859}, // 986 MeshEXT in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25231, 7), 851}, // 987 MeshNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25348, 8), 856}, // 988 MissKHR in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25356, 7), 856}, // 989 MissNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25238, 17), 852}, // 990 RayGenerationKHR in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25255, 16), 852}, // 991 RayGenerationNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25386, 8), 858}, // 992 TaskEXT in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25224, 7), 850}, // 993 TaskNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25171, 20), 844}, // 994 TessellationControl in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25191, 23), 845}, // 995 TessellationEvaluation in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25164, 7), 843}, // 996 Vertex in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25411, 12), 861}, // 997 FlushToZero in SPV_OPERAND_TYPE_FPDENORM_MODE
  {IR(25402, 9), 860}, // 998 Preserve in SPV_OPERAND_TYPE_FPDENORM_MODE
  {IR(25423, 12), 862}, // 999 BFloat16KHR in SPV_OPERAND_TYPE_FPENCODING
  {IR(25491, 14), 867}, // 1000 Float4E2M1EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(25463, 14), 865}, // 1001 Float6E2M3EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(25477, 14), 866}, // 1002 Float6E3M2EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(25435, 14), 863}, // 1003 Float8E4M3EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(25449, 14), 864}, // 1004 Float8E5M2EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(11035, 22), 868}, // 1005 Float8UnsignedE8M0EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(11057, 10), 869}, // 1006 MXInt8EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(25510, 4), 871}, // 1007 ALT in SPV_OPERAND_TYPE_FPOPERATION_MODE
  {IR(25505, 5), 870}, // 1008 IEEE in SPV_OPERAND_TYPE_FPOPERATION_MODE
  {IR(25548, 14), 878}, // 1009 AllowContract in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(25562, 23), 878}, // 1010 AllowContractFastINTEL in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(25585, 13), 879}, // 1011 AllowReassoc in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(25598, 18), 879}, // 1012 AllowReassocINTEL in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(25532, 11), 876}, // 1013 AllowRecip in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(25616, 15), 880}, // 1014 AllowTransform in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(25543, 5), 877}, // 1015 Fast in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(25528, 4), 875}, // 1016 NSZ in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(17825, 5), 872}, // 1017 None in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(25521, 7), 874}, // 1018 NotInf in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(25514, 7), 873}, // 1019 NotNaN in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(25631, 4), 881}, // 1020 RTE in SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {IR(25643, 4), 884}, // 1021 RTN in SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {IR(25639, 4), 883}, // 1022 RTP in SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {IR(25635, 4), 882}, // 1023 RTZ in SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {IR(25679, 18), 887}, // 1024 Horizontal2Pixels in SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {IR(25697, 18), 888}, // 1025 Horizontal4Pixels in SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {IR(25647, 16), 885}, // 1026 Vertical2Pixels in SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {IR(25663, 16), 886}, // 1027 Vertical4Pixels in SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {IR(25738, 6), 893}, // 1028 Const in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(25722, 11), 891}, // 1029 DontInline in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(25715, 7), 890}, // 1030 Inline in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(17825, 5), 889}, // 1031 None in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(16320, 11), 894}, // 1032 OptNoneEXT in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(16331, 13), 894}, // 1033 OptNoneINTEL in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(25733, 5), 892}, // 1034 Pure in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(25754, 6), 897}, // 1035 ByVal in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(25765, 8), 899}, // 1036 NoAlias in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(25773, 10), 900}, // 1037 NoCapture in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(25791, 12), 902}, // 1038 NoReadWrite in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(25783, 8), 901}, // 1039 NoWrite in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(25803, 21), 903}, // 1040 RuntimeAlignedALTERA in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(25824, 20), 903}, // 1041 RuntimeAlignedINTEL in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(25749, 5), 896}, // 1042 Sext in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(25760, 5), 898}, // 1043 Sret in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(25744, 5), 895}, // 1044 Zext in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(25844, 14), 904}, // 1045 Gather4x1QCOM in SPV_OPERAND_TYPE_GATHER_MODES
  {IR(25858, 12), 905}, // 1046 GatherDQCOM in SPV_OPERAND_TYPE_GATHER_MODES
  {IR(25870, 13), 906}, // 1047 GatherH2QCOM in SPV_OPERAND_TYPE_GATHER_MODES
  {IR(25883, 13), 907}, // 1048 GatherV2QCOM in SPV_OPERAND_TYPE_GATHER_MODES
  {IR(25931, 16), 911}, // 1049 ClusteredReduce in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(25917, 14), 910}, // 1050 ExclusiveScan in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(25903, 14), 909}, // 1051 InclusiveScan in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26043, 28), 914}, // 1052 PartitionedExclusiveScanEXT in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26071, 27), 914}, // 1053 PartitionedExclusiveScanNV in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(25988, 28), 913}, // 1054 PartitionedInclusiveScanEXT in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26016, 27), 913}, // 1055 PartitionedInclusiveScanNV in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(25947, 21), 912}, // 1056 PartitionedReduceEXT in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(25968, 20), 912}, // 1057 PartitionedReduceNV in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(25896, 7), 908}, // 1058 Reduce in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26098, 10), 915}, // 1059 NoneINTEL in SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {IR(26108, 10), 916}, // 1060 ReadINTEL in SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {IR(26129, 15), 918}, // 1061 ReadWriteINTEL in SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {IR(26118, 11), 917}, // 1062 WriteINTEL in SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {IR(26144, 5), 920}, // 1063 Bias in SPV_OPERAND_TYPE_IMAGE
  {IR(26158, 12), 923}, // 1064 ConstOffset in SPV_OPERAND_TYPE_IMAGE
  {IR(26170, 13), 925}, // 1065 ConstOffsets in SPV_OPERAND_TYPE_IMAGE
  {IR(26153, 5), 922}, // 1066 Grad in SPV_OPERAND_TYPE_IMAGE
  {IR(26149, 4), 921}, // 1067 Lod in SPV_OPERAND_TYPE_IMAGE
  {IR(26183, 19), 928}, // 1068 MakeTexelAvailable in SPV_OPERAND_TYPE_IMAGE
  {IR(26202, 22), 928}, // 1069 MakeTexelAvailableKHR in SPV_OPERAND_TYPE_IMAGE
  {IR(26224, 17), 929}, // 1070 MakeTexelVisible in SPV_OPERAND_TYPE_IMAGE
  {IR(26241, 20), 929}, // 1071 MakeTexelVisibleKHR in SPV_OPERAND_TYPE_IMAGE
  {IR(10303, 7), 927}, // 1072 MinLod in SPV_OPERAND_TYPE_IMAGE
  {IR(26261, 16), 930}, // 1073 NonPrivateTexel in SPV_OPERAND_TYPE_IMAGE
  {IR(26277, 19), 930}, // 1074 NonPrivateTexelKHR in SPV_OPERAND_TYPE_IMAGE
  {IR(17825, 5), 919}, // 1075 None in SPV_OPERAND_TYPE_IMAGE
  {IR(26349, 12), 934}, // 1076 Nontemporal in SPV_OPERAND_TYPE_IMAGE
  {IR(19232, 7), 924}, // 1077 Offset in SPV_OPERAND_TYPE_IMAGE
  {IR(26361, 8), 935}, // 1078 Offsets in SPV_OPERAND_TYPE_IMAGE
  {IR(19029, 7), 926}, // 1079 Sample in SPV_OPERAND_TYPE_IMAGE
  {IR(26327, 11), 932}, // 1080 SignExtend in SPV_OPERAND_TYPE_IMAGE
  {IR(26296, 14), 931}, // 1081 VolatileTexel in SPV_OPERAND_TYPE_IMAGE
  {IR(26310, 17), 931}, // 1082 VolatileTexelKHR in SPV_OPERAND_TYPE_IMAGE
  {IR(26338, 11), 933}, // 1083 ZeroExtend in SPV_OPERAND_TYPE_IMAGE
  {IR(17722, 6), 950}, // 1084 Float in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26530, 10), 949}, // 1085 HalfFloat in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26465, 12), 944}, // 1086 SignedInt16 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26477, 12), 945}, // 1087 SignedInt32 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26454, 11), 943}, // 1088 SignedInt8 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26379, 11), 937}, // 1089 SnormInt16 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26369, 10), 936}, // 1090 SnormInt8 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26439, 15), 942}, // 1091 UnormInt101010 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26551, 17), 952}, // 1092 UnormInt101010_2 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26568, 16), 953}, // 1093 UnormInt10X6EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26701, 16), 960}, // 1094 UnormInt12X4EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26717, 16), 961}, // 1095 UnormInt14X2EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26400, 11), 939}, // 1096 UnormInt16 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26540, 11), 951}, // 1097 UnormInt24 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26624, 20), 956}, // 1098 UnormInt2_101010EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26390, 10), 938}, // 1099 UnormInt8 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26425, 14), 941}, // 1100 UnormShort555 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26411, 14), 940}, // 1101 UnormShort565 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26644, 19), 957}, // 1102 UnsignedInt10X6EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26663, 19), 958}, // 1103 UnsignedInt12X4EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26682, 19), 959}, // 1104 UnsignedInt14X2EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26502, 14), 947}, // 1105 UnsignedInt16 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26516, 14), 948}, // 1106 UnsignedInt32 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26489, 13), 946}, // 1107 UnsignedInt8 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26584, 20), 954}, // 1108 UnsignedIntRaw10EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26604, 20), 955}, // 1109 UnsignedIntRaw12EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26735, 2), 963}, // 1110 A in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26836, 5), 981}, // 1111 ABGR in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26757, 5), 969}, // 1112 ARGB in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26752, 5), 968}, // 1113 BGRA in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26794, 6), 975}, // 1114 Depth in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26800, 13), 976}, // 1115 DepthStencil in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26762, 10), 970}, // 1116 Intensity in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26772, 10), 971}, // 1117 Luminance in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26733, 2), 962}, // 1118 R in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26740, 3), 965}, // 1119 RA in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26737, 3), 964}, // 1120 RG in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26743, 4), 966}, // 1121 RGB in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26747, 5), 967}, // 1122 RGBA in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26789, 5), 974}, // 1123 RGBx in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26785, 4), 973}, // 1124 RGx in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26782, 3), 972}, // 1125 Rx in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26830, 6), 980}, // 1126 sBGRA in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26813, 5), 977}, // 1127 sRGB in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26824, 6), 979}, // 1128 sRGBA in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26818, 6), 978}, // 1129 sRGBx in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(26841, 28), 982}, // 1130 InitOnDeviceReprogramALTERA in SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER
  {IR(26869, 27), 982}, // 1131 InitOnDeviceReprogramINTEL in SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER
  {IR(26896, 24), 983}, // 1132 InitOnDeviceResetALTERA in SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER
  {IR(26920, 23), 983}, // 1133 InitOnDeviceResetINTEL in SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER
  {IR(26943, 7), 984}, // 1134 NoWait in SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS
  {IR(26950, 11), 985}, // 1135 WaitKernel in SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS
  {IR(26961, 14), 986}, // 1136 WaitWorkGroup in SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS
  {IR(26975, 12), 988}, // 1137 CmdExecTime in SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO
  {IR(17825, 5), 987}, // 1138 None in SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO
  {IR(26987, 13), 990}, // 1139 MayUsePrintf in SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS
  {IR(17825, 5), 989}, // 1140 None in SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS
  {IR(27000, 7), 991}, // 1141 Export in SPV_OPERAND_TYPE_LINKAGE_TYPE
  {IR(27007, 7), 992}, // 1142 Import in SPV_OPERAND_TYPE_LINKAGE_TYPE
  {IR(27014, 12), 993}, // 1143 LinkOnceODR in SPV_OPERAND_TYPE_LINKAGE_TYPE
  {IR(27026, 8), 994}, // 1144 WeakAMD in SPV_OPERAND_TYPE_LINKAGE_TYPE
  {IR(27048, 12), 996}, // 1145 CachedINTEL in SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {IR(27100, 17), 999}, // 1146 ConstCachedINTEL in SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {IR(27075, 25), 998}, // 1147 InvalidateAfterReadINTEL in SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {IR(27060, 15), 997}, // 1148 StreamingINTEL in SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {IR(27034, 14), 995}, // 1149 UncachedINTEL in SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {IR(27240, 22), 1012}, // 1150 DependencyArrayALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27262, 21), 1012}, // 1151 DependencyArrayINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27135, 19), 1003}, // 1152 DependencyInfinite in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27154, 17), 1004}, // 1153 DependencyLength in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27124, 11), 1002}, // 1154 DontUnroll in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(21625, 25), 1010}, // 1155 InitiationIntervalALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(21650, 24), 1010}, // 1156 InitiationIntervalINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27199, 18), 1007}, // 1157 IterationMultiple in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27283, 19), 1014}, // 1158 LoopCoalesceALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27302, 18), 1014}, // 1159 LoopCoalesceINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27445, 16), 1018}, // 1160 LoopCountALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27461, 15), 1018}, // 1161 LoopCountINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(21674, 21), 1011}, // 1162 MaxConcurrencyALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(21695, 20), 1011}, // 1163 MaxConcurrencyINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27320, 22), 1015}, // 1164 MaxInterleavingALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27342, 21), 1015}, // 1165 MaxInterleavingINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27185, 14), 1006}, // 1166 MaxIterations in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27476, 27), 1019}, // 1167 MaxReinvocationDelayALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27503, 26), 1019}, // 1168 MaxReinvocationDelayINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27171, 14), 1005}, // 1169 MinIterations in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(11902, 23), 1020}, // 1170 MultipleWaitQueuesQCOM in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27416, 15), 1017}, // 1171 NoFusionALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27431, 14), 1017}, // 1172 NoFusionINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(17825, 5), 1000}, // 1173 None in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27227, 13), 1009}, // 1174 PartialCount in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27217, 10), 1008}, // 1175 PeelCount in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(21715, 21), 1013}, // 1176 PipelineEnableALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(21736, 20), 1013}, // 1177 PipelineEnableINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27363, 27), 1016}, // 1178 SpeculatedIterationsALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27390, 26), 1016}, // 1179 SpeculatedIterationsINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27117, 7), 1001}, // 1180 Unroll in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27812, 27), 1034}, // 1181 MatrixAPackedBFloat16INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27760, 26), 1032}, // 1182 MatrixAPackedFloat16INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27982, 29), 1040}, // 1183 MatrixAPackedFloat4E2M1INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27866, 29), 1036}, // 1184 MatrixAPackedFloat8E4M3INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27924, 29), 1038}, // 1185 MatrixAPackedFloat8E5M2INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27680, 23), 1028}, // 1186 MatrixAPackedInt4INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27634, 23), 1026}, // 1187 MatrixAPackedInt8INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27529, 29), 1022}, // 1188 MatrixASignedComponentsINTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27726, 17), 1030}, // 1189 MatrixATF32INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27839, 27), 1035}, // 1190 MatrixBPackedBFloat16INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27786, 26), 1033}, // 1191 MatrixBPackedFloat16INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28011, 29), 1041}, // 1192 MatrixBPackedFloat4E2M1INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27895, 29), 1037}, // 1193 MatrixBPackedFloat8E4M3INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27953, 29), 1039}, // 1194 MatrixBPackedFloat8E5M2INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27703, 23), 1029}, // 1195 MatrixBPackedInt4INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27657, 23), 1027}, // 1196 MatrixBPackedInt8INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27558, 29), 1023}, // 1197 MatrixBSignedComponentsINTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27743, 17), 1031}, // 1198 MatrixBTF32INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27587, 21), 1024}, // 1199 MatrixCBFloat16INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(27608, 26), 1025}, // 1200 MatrixResultBFloat16INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(17825, 5), 1021}, // 1201 None in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28173, 20), 1049}, // 1202 AliasScopeINTELMask in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28040, 8), 1044}, // 1203 Aligned in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28048, 21), 1046}, // 1204 MakePointerAvailable in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28069, 24), 1046}, // 1205 MakePointerAvailableKHR in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28093, 19), 1047}, // 1206 MakePointerVisible in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28112, 22), 1047}, // 1207 MakePointerVisibleKHR in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28193, 17), 1050}, // 1208 NoAliasINTELMask in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28134, 18), 1048}, // 1209 NonPrivatePointer in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28152, 21), 1048}, // 1210 NonPrivatePointerKHR in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(17825, 5), 1042}, // 1211 None in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(26349, 12), 1045}, // 1212 Nontemporal in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(19063, 9), 1043}, // 1213 Volatile in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28217, 8), 1052}, // 1214 GLSL450 in SPV_OPERAND_TYPE_MEMORY_MODEL
  {IR(28225, 7), 1053}, // 1215 OpenCL in SPV_OPERAND_TYPE_MEMORY_MODEL
  {IR(28210, 7), 1051}, // 1216 Simple in SPV_OPERAND_TYPE_MEMORY_MODEL
  {IR(28232, 7), 1054}, // 1217 Vulkan in SPV_OPERAND_TYPE_MEMORY_MODEL
  {IR(28239, 10), 1054}, // 1218 VulkanKHR in SPV_OPERAND_TYPE_MEMORY_MODEL
  {IR(28257, 8), 1056}, // 1219 Acquire in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28273, 15), 1058}, // 1220 AcquireRelease in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28377, 20), 1064}, // 1221 AtomicCounterMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28356, 21), 1063}, // 1222 CrossWorkgroupMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28397, 12), 1065}, // 1223 ImageMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28438, 14), 1067}, // 1224 MakeAvailable in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28452, 17), 1067}, // 1225 MakeAvailableKHR in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28469, 12), 1068}, // 1226 MakeVisible in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28481, 15), 1068}, // 1227 MakeVisibleKHR in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(17825, 5), 1055}, // 1228 None in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28409, 13), 1066}, // 1229 OutputMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28422, 16), 1066}, // 1230 OutputMemoryKHR in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28249, 8), 1055}, // 1231 Relaxed in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28265, 8), 1057}, // 1232 Release in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28288, 23), 1059}, // 1233 SequentiallyConsistent in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28325, 15), 1061}, // 1234 SubgroupMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28311, 14), 1060}, // 1235 UniformMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(19063, 9), 1069}, // 1236 Volatile in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28340, 16), 1062}, // 1237 WorkgroupMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28496, 10), 1070}, // 1238 AutoINTEL in SPV_OPERAND_TYPE_NAMED_MAXIMUM_NUMBER_OF_REGISTERS
  {IR(28511, 4), 1072}, // 1239 SAT in SPV_OPERAND_TYPE_OVERFLOW_MODES
  {IR(28524, 8), 1074}, // 1240 SAT_SYM in SPV_OPERAND_TYPE_OVERFLOW_MODES
  {IR(28515, 9), 1073}, // 1241 SAT_ZERO in SPV_OPERAND_TYPE_OVERFLOW_MODES
  {IR(28506, 5), 1071}, // 1242 WRAP in SPV_OPERAND_TYPE_OVERFLOW_MODES
  {IR(28532, 25), 1075}, // 1243 PackedVectorFormat4x8Bit in SPV_OPERAND_TYPE_PACKED_VECTOR_FORMAT
  {IR(28557, 28), 1075}, // 1244 PackedVectorFormat4x8BitKHR in SPV_OPERAND_TYPE_PACKED_VECTOR_FORMAT
  {IR(28598, 4), 1078}, // 1245 RND in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(28631, 9), 1082}, // 1246 RND_CONV in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(28640, 13), 1083}, // 1247 RND_CONV_ODD in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(28611, 8), 1080}, // 1248 RND_INF in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(28619, 12), 1081}, // 1249 RND_MIN_INF in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(28602, 9), 1079}, // 1250 RND_ZERO in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(28585, 4), 1076}, // 1251 TRN in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(28589, 9), 1077}, // 1252 TRN_ZERO in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(17825, 5), 1084}, // 1253 None in SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS
  {IR(28653, 25), 1085}, // 1254 RobustnessPerComponentNV in SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS
  {IR(28678, 23), 1086}, // 1255 RobustnessPerElementNV in SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS
  {IR(28770, 27), 1092}, // 1256 CullBackFacingTrianglesKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(28797, 28), 1093}, // 1257 CullFrontFacingTrianglesKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(28839, 16), 1095}, // 1258 CullNoOpaqueKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(28825, 14), 1094}, // 1259 CullOpaqueKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(28939, 30), 1098}, // 1260 ForceOpacityMicromap2StateEXT in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(28909, 30), 1098}, // 1261 ForceOpacityMicromap2StateKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(28711, 12), 1089}, // 1262 NoOpaqueKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(18577, 8), 1087}, // 1263 NoneKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(28701, 10), 1088}, // 1264 OpaqueKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(28896, 13), 1097}, // 1265 SkipAABBsKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(28872, 24), 1096}, // 1266 SkipBuiltinPrimitivesNV in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(28746, 24), 1091}, // 1267 SkipClosestHitShaderKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(28855, 17), 1096}, // 1268 SkipTrianglesKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(28723, 23), 1090}, // 1269 TerminateOnFirstHitKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29010, 37), 1100}, // 1270 RayQueryCandidateIntersectionAABBKHR in SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE
  {IR(28969, 41), 1099}, // 1271 RayQueryCandidateIntersectionTriangleKHR in SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE
  {IR(29125, 42), 1103}, // 1272 RayQueryCommittedIntersectionGeneratedKHR in SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE
  {IR(29047, 37), 1101}, // 1273 RayQueryCommittedIntersectionNoneKHR in SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE
  {IR(29084, 41), 1102}, // 1274 RayQueryCommittedIntersectionTriangleKHR in SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE
  {IR(29167, 33), 1104}, // 1275 RayQueryCandidateIntersectionKHR in SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION
  {IR(29200, 33), 1105}, // 1276 RayQueryCommittedIntersectionKHR in SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION
  {IR(29245, 6), 1108}, // 1277 Clamp in SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {IR(29233, 12), 1107}, // 1278 ClampToEdge in SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {IR(17825, 5), 1106}, // 1279 None in SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {IR(29251, 7), 1109}, // 1280 Repeat in SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {IR(29258, 15), 1110}, // 1281 RepeatMirrored in SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {IR(29281, 7), 1112}, // 1282 Linear in SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE
  {IR(29273, 8), 1111}, // 1283 Nearest in SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE
  {IR(29963, 21), 1179}, // 1284 CompressedNV124RQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30006, 23), 1181}, // 1285 CompressedNV124RUVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29984, 22), 1180}, // 1286 CompressedNV124RYQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29783, 19), 1170}, // 1287 CompressedNV12QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29822, 21), 1172}, // 1288 CompressedNV12UVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29802, 20), 1171}, // 1289 CompressedNV12YQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29843, 19), 1173}, // 1290 CompressedP010QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29882, 21), 1175}, // 1291 CompressedP010UVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29862, 20), 1174}, // 1292 CompressedP010YQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29745, 19), 1168}, // 1293 CompressedRGBAQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29764, 19), 1169}, // 1294 CompressedRGBxQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29903, 19), 1176}, // 1295 CompressedTP10QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29942, 21), 1178}, // 1296 CompressedTP10UVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29922, 20), 1177}, // 1297 CompressedTP10YQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29581, 9), 1155}, // 1298 NV12QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29600, 11), 1157}, // 1299 NV12UVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29590, 10), 1156}, // 1300 NV12YQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29611, 9), 1158}, // 1301 P010QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29630, 11), 1160}, // 1302 P010UVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29620, 10), 1159}, // 1303 P010YQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29346, 13), 1121}, // 1304 R11fG11fB10f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29388, 4), 1127}, // 1305 R16 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29426, 9), 1132}, // 1306 R16Snorm in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29359, 5), 1122}, // 1307 R16f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29488, 5), 1141}, // 1308 R16i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29559, 6), 1151}, // 1309 R16ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29312, 5), 1116}, // 1310 R32f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29466, 5), 1137}, // 1311 R32i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29523, 6), 1146}, // 1312 R32ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29576, 5), 1154}, // 1313 R64i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29570, 6), 1153}, // 1314 R64ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29392, 3), 1128}, // 1315 R8 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29435, 8), 1133}, // 1316 R8Snorm in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29493, 4), 1142}, // 1317 R8i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29565, 5), 1152}, // 1318 R8ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29379, 5), 1125}, // 1319 Rg16 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29407, 10), 1130}, // 1320 Rg16Snorm in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29340, 6), 1120}, // 1321 Rg16f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29477, 6), 1139}, // 1322 Rg16i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29546, 7), 1149}, // 1323 Rg16ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29334, 6), 1119}, // 1324 Rg32f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29471, 6), 1138}, // 1325 Rg32i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29539, 7), 1148}, // 1326 Rg32ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29384, 4), 1126}, // 1327 Rg8 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29417, 9), 1131}, // 1328 Rg8Snorm in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29483, 5), 1140}, // 1329 Rg8i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29553, 6), 1150}, // 1330 Rg8ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29371, 8), 1124}, // 1331 Rgb10A2 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29529, 10), 1147}, // 1332 Rgb10a2ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29364, 7), 1123}, // 1333 Rgba16 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29395, 12), 1129}, // 1334 Rgba16Snorm in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29304, 8), 1115}, // 1335 Rgba16f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29451, 8), 1135}, // 1336 Rgba16i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29506, 9), 1144}, // 1337 Rgba16ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29296, 8), 1114}, // 1338 Rgba32f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29443, 8), 1134}, // 1339 Rgba32i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29497, 9), 1143}, // 1340 Rgba32ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29317, 6), 1117}, // 1341 Rgba8 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29323, 11), 1118}, // 1342 Rgba8Snorm in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29459, 7), 1136}, // 1343 Rgba8i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29515, 8), 1145}, // 1344 Rgba8ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29641, 9), 1161}, // 1345 TP10QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29660, 11), 1163}, // 1346 TP10UVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29650, 10), 1162}, // 1347 TP10YQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29671, 17), 1164}, // 1348 UNORM_MIPI10QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29688, 17), 1165}, // 1349 UNORM_MIPI12QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29705, 20), 1166}, // 1350 UNSIGNED_MIPI10QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29725, 20), 1167}, // 1351 UNSIGNED_MIPI12QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29288, 8), 1113}, // 1352 Unknown in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30029, 12), 1182}, // 1353 CrossDevice in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30041, 7), 1183}, // 1354 Device in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30067, 11), 1186}, // 1355 Invocation in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30078, 12), 1187}, // 1356 QueueFamily in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30090, 15), 1187}, // 1357 QueueFamilyKHR in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30105, 14), 1188}, // 1358 ShaderCallKHR in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30058, 9), 1185}, // 1359 Subgroup in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30048, 10), 1184}, // 1360 Workgroup in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30127, 12), 1191}, // 1361 DontFlatten in SPV_OPERAND_TYPE_SELECTION_CONTROL
  {IR(30119, 8), 1190}, // 1362 Flatten in SPV_OPERAND_TYPE_SELECTION_CONTROL
  {IR(17825, 5), 1189}, // 1363 None in SPV_OPERAND_TYPE_SELECTION_CONTROL
  {IR(30139, 29), 1192}, // 1364 IdentifierPossibleDuplicates in SPV_OPERAND_TYPE_SHDEBUG100_BUILD_IDENTIFIER_FLAGS
  {IR(17706, 8), 1194}, // 1365 Address in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17714, 8), 1195}, // 1366 Boolean in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17722, 6), 1196}, // 1367 Float in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17728, 7), 1197}, // 1368 Signed in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17735, 11), 1198}, // 1369 SignedChar in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17746, 9), 1199}, // 1370 Unsigned in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17755, 13), 1200}, // 1371 UnsignedChar in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17694, 12), 1193}, // 1372 Unspecified in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17768, 6), 1201}, // 1373 Class in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE
  {IR(17774, 10), 1202}, // 1374 Structure in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE
  {IR(17784, 6), 1203}, // 1375 Union in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE
  {IR(17805, 20), 1205}, // 1376 ImportedDeclaration in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY
  {IR(17790, 15), 1204}, // 1377 ImportedModule in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY
  {IR(17914, 15), 1213}, // 1378 FlagArtificial in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17929, 13), 1214}, // 1379 FlagExplicit in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17902, 12), 1212}, // 1380 FlagFwdDecl in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17992, 21), 1218}, // 1381 FlagIndirectVariable in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17885, 17), 1211}, // 1382 FlagIsDefinition in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18069, 16), 1222}, // 1383 FlagIsEnumClass in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17873, 12), 1210}, // 1384 FlagIsLocal in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18053, 16), 1221}, // 1385 FlagIsOptimized in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17846, 14), 1208}, // 1386 FlagIsPrivate in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17830, 16), 1207}, // 1387 FlagIsProtected in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17860, 13), 1209}, // 1388 FlagIsPublic in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18013, 20), 1219}, // 1389 FlagLValueReference in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17957, 18), 1216}, // 1390 FlagObjectPointer in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17942, 15), 1215}, // 1391 FlagPrototyped in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18033, 20), 1220}, // 1392 FlagRValueReference in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17975, 17), 1217}, // 1393 FlagStaticMember in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18105, 24), 1224}, // 1394 FlagTypePassByReference in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18085, 20), 1223}, // 1395 FlagTypePassByValue in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(30168, 26), 1225}, // 1396 FlagUnknownPhysicalLayout in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17825, 5), 1206}, // 1397 None in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18190, 9), 1230}, // 1398 BitPiece in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18222, 7), 1234}, // 1399 Constu in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18129, 6), 1226}, // 1400 Deref in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18229, 9), 1235}, // 1401 Fragment in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18140, 6), 1228}, // 1402 Minus in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18135, 5), 1227}, // 1403 Plus in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18179, 11), 1229}, // 1404 PlusUconst in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18211, 11), 1233}, // 1405 StackValue in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18199, 5), 1231}, // 1406 Swap in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18204, 7), 1232}, // 1407 Xderef in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18274, 11), 1239}, // 1408 AtomicType in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18238, 10), 1236}, // 1409 ConstType in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18261, 13), 1238}, // 1410 RestrictType in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18248, 13), 1237}, // 1411 VolatileType in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(30286, 9), 1255}, // 1412 ApilaJai in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30229, 15), 1246}, // 1413 CPP_for_OpenCL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30194, 5), 1241}, // 1414 ESSL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30199, 5), 1242}, // 1415 GLSL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30249, 7), 1248}, // 1416 HERO_C in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30224, 5), 1245}, // 1417 HLSL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30256, 5), 1249}, // 1418 NZSL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30204, 9), 1243}, // 1419 OpenCL_C in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30213, 11), 1244}, // 1420 OpenCL_CPP in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30281, 5), 1254}, // 1421 Pred in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30276, 5), 1253}, // 1422 Rust in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30244, 5), 1247}, // 1423 SYCL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30266, 6), 1251}, // 1424 Slang in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(29288, 8), 1240}, // 1425 Unknown in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30261, 5), 1250}, // 1426 WGSL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30272, 4), 1252}, // 1427 Zig in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30377, 14), 1266}, // 1428 AtomicCounter in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30459, 16), 1272}, // 1429 CallableDataKHR in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30475, 15), 1272}, // 1430 CallableDataNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30795, 17), 1282}, // 1431 CodeSectionINTEL in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30324, 15), 1261}, // 1432 CrossWorkgroup in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30812, 17), 1283}, // 1433 DeviceOnlyALTERA in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30829, 16), 1283}, // 1434 DeviceOnlyINTEL in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30347, 9), 1263}, // 1435 Function in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30356, 8), 1264}, // 1436 Generic in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30564, 16), 1275}, // 1437 HitAttributeKHR in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30580, 15), 1275}, // 1438 HitAttributeNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30773, 22), 1281}, // 1439 HitObjectAttributeEXT in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30728, 21), 1279}, // 1440 HitObjectAttributeNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30845, 15), 1284}, // 1441 HostOnlyALTERA in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30860, 14), 1284}, // 1442 HostOnlyINTEL in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30391, 6), 1267}, // 1443 Image in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30490, 24), 1273}, // 1444 IncomingCallableDataKHR in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30514, 23), 1273}, // 1445 IncomingCallableDataNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30595, 22), 1276}, // 1446 IncomingRayPayloadKHR in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30617, 21), 1276}, // 1447 IncomingRayPayloadNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30311, 6), 1257}, // 1448 Input in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30443, 16), 1271}, // 1449 NodePayloadAMDX in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30317, 7), 1259}, // 1450 Output in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30681, 22), 1278}, // 1451 PhysicalStorageBuffer in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30703, 25), 1278}, // 1452 PhysicalStorageBufferEXT in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30339, 8), 1262}, // 1453 Private in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30364, 13), 1265}, // 1454 PushConstant in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30537, 14), 1274}, // 1455 RayPayloadKHR in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30551, 13), 1274}, // 1456 RayPayloadNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30638, 22), 1277}, // 1457 ShaderRecordBufferKHR in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30660, 21), 1277}, // 1458 ShaderRecordBufferNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30397, 14), 1268}, // 1459 StorageBuffer in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30749, 24), 1280}, // 1460 TaskPayloadWorkgroupEXT in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30424, 19), 1270}, // 1461 TileAttachmentQCOM in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30411, 13), 1269}, // 1462 TileImageEXT in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(19114, 8), 1258}, // 1463 Uniform in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30295, 16), 1256}, // 1464 UniformConstant in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30048, 10), 1260}, // 1465 Workgroup in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(27060, 15), 1288}, // 1466 StreamingINTEL in SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {IR(27034, 14), 1285}, // 1467 UncachedINTEL in SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {IR(30892, 15), 1287}, // 1468 WriteBackINTEL in SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {IR(30874, 18), 1286}, // 1469 WriteThroughINTEL in SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {IR(30918, 11), 1291}, // 1470 DecodeFunc in SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {IR(30929, 17), 1292}, // 1471 DecodeVectorFunc in SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {IR(17825, 5), 1289}, // 1472 None in SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {IR(30907, 11), 1290}, // 1473 TensorView in SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {IR(29233, 12), 1295}, // 1474 ClampToEdge in SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {IR(19072, 9), 1294}, // 1475 Constant in SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {IR(29251, 7), 1296}, // 1476 Repeat in SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {IR(29258, 15), 1297}, // 1477 RepeatMirrored in SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {IR(30946, 10), 1293}, // 1478 Undefined in SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {IR(30999, 24), 1301}, // 1479 MakeElementAvailableARM in SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {IR(31023, 22), 1302}, // 1480 MakeElementVisibleARM in SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {IR(31045, 21), 1303}, // 1481 NonPrivateElementARM in SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {IR(30956, 8), 1298}, // 1482 NoneARM in SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {IR(30964, 15), 1299}, // 1483 NontemporalARM in SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {IR(30979, 20), 1300}, // 1484 OutOfBoundsValueARM in SPV_OPERAND_TYPE_TENSOR_OPERANDS
}};

IndexRange OperandNameRangeForKind(spv_operand_type_t type) {
  switch(type) {
    case SPV_OPERAND_TYPE_ACCESS_QUALIFIER: return IR(0, 3);
    case SPV_OPERAND_TYPE_ACCESS_SHAPE: return IR(3, 4);
    case SPV_OPERAND_TYPE_ADDRESSING_MODEL: return IR(7, 5);
    case SPV_OPERAND_TYPE_BUILT_IN: return IR(12, 153);
    case SPV_OPERAND_TYPE_CAPABILITY: return IR(165, 375);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING: return IR(540, 8);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE: return IR(548, 3);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY: return IR(551, 2);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS: return IR(553, 19);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION: return IR(572, 10);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER: return IR(582, 4);
    case SPV_OPERAND_TYPE_COMPONENT_TYPE: return IR(586, 15);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT: return IR(601, 4);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS: return IR(605, 6);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE: return IR(611, 3);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE: return IR(614, 3);
    case SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT: return IR(617, 4);
    case SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING: return IR(621, 8);
    case SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE: return IR(629, 3);
    case SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS: return IR(632, 16);
    case SPV_OPERAND_TYPE_DEBUG_OPERATION: return IR(648, 9);
    case SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER: return IR(657, 3);
    case SPV_OPERAND_TYPE_DECORATION: return IR(660, 200);
    case SPV_OPERAND_TYPE_DIMENSIONALITY: return IR(860, 8);
    case SPV_OPERAND_TYPE_EXECUTION_MODE: return IR(868, 106);
    case SPV_OPERAND_TYPE_EXECUTION_MODEL: return IR(974, 23);
    case SPV_OPERAND_TYPE_FPDENORM_MODE: return IR(997, 2);
    case SPV_OPERAND_TYPE_FPENCODING: return IR(999, 8);
    case SPV_OPERAND_TYPE_FPOPERATION_MODE: return IR(1007, 2);
    case SPV_OPERAND_TYPE_FP_FAST_MATH_MODE: return IR(1009, 11);
    case SPV_OPERAND_TYPE_FP_ROUNDING_MODE: return IR(1020, 4);
    case SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE: return IR(1024, 4);
    case SPV_OPERAND_TYPE_FUNCTION_CONTROL: return IR(1028, 7);
    case SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE: return IR(1035, 10);
    case SPV_OPERAND_TYPE_GATHER_MODES: return IR(1045, 4);
    case SPV_OPERAND_TYPE_GROUP_OPERATION: return IR(1049, 10);
    case SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER: return IR(1059, 4);
    case SPV_OPERAND_TYPE_IMAGE: return IR(1063, 21);
    case SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE: return IR(1084, 26);
    case SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER: return IR(1110, 20);
    case SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER: return IR(1130, 4);
    case SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS: return IR(1134, 3);
    case SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO: return IR(1137, 2);
    case SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS: return IR(1139, 2);
    case SPV_OPERAND_TYPE_LINKAGE_TYPE: return IR(1141, 4);
    case SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL: return IR(1145, 5);
    case SPV_OPERAND_TYPE_LOOP_CONTROL: return IR(1150, 31);
    case SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS: return IR(1181, 21);
    case SPV_OPERAND_TYPE_MEMORY_ACCESS: return IR(1202, 12);
    case SPV_OPERAND_TYPE_MEMORY_MODEL: return IR(1214, 5);
    case SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID: return IR(1219, 19);
    case SPV_OPERAND_TYPE_NAMED_MAXIMUM_NUMBER_OF_REGISTERS: return IR(1238, 1);
    case SPV_OPERAND_TYPE_OVERFLOW_MODES: return IR(1239, 4);
    case SPV_OPERAND_TYPE_PACKED_VECTOR_FORMAT: return IR(1243, 2);
    case SPV_OPERAND_TYPE_QUANTIZATION_MODES: return IR(1245, 8);
    case SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS: return IR(1253, 3);
    case SPV_OPERAND_TYPE_RAY_FLAGS: return IR(1256, 14);
    case SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE: return IR(1270, 2);
    case SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE: return IR(1272, 3);
    case SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION: return IR(1275, 2);
    case SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE: return IR(1277, 5);
    case SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE: return IR(1282, 2);
    case SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT: return IR(1284, 69);
    case SPV_OPERAND_TYPE_SCOPE_ID: return IR(1353, 8);
    case SPV_OPERAND_TYPE_SELECTION_CONTROL: return IR(1361, 3);
    case SPV_OPERAND_TYPE_SHDEBUG100_BUILD_IDENTIFIER_FLAGS: return IR(1364, 1);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING: return IR(1365, 8);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE: return IR(1373, 3);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY: return IR(1376, 2);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS: return IR(1378, 20);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION: return IR(1398, 10);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER: return IR(1408, 4);
    case SPV_OPERAND_TYPE_SOURCE_LANGUAGE: return IR(1412, 16);
    case SPV_OPERAND_TYPE_STORAGE_CLASS: return IR(1428, 38);
    case SPV_OPERAND_TYPE_STORE_CACHE_CONTROL: return IR(1466, 4);
    case SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS: return IR(1470, 4);
    case SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE: return IR(1474, 5);
    case SPV_OPERAND_TYPE_TENSOR_OPERANDS: return IR(1479, 6);
    case SPV_OPERAND_TYPE_OPTIONAL_IMAGE: return IR(1063, 21);
    case SPV_OPERAND_TYPE_OPTIONAL_ACCESS_QUALIFIER: return IR(0, 3);
    case SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS: return IR(1202, 12);
    case SPV_OPERAND_TYPE_OPTIONAL_PACKED_VECTOR_FORMAT: return IR(1243, 2);
    case SPV_OPERAND_TYPE_OPTIONAL_COOPERATIVE_MATRIX_OPERANDS: return IR(605, 6);
    case SPV_OPERAND_TYPE_OPTIONAL_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS: return IR(1181, 21);
    case SPV_OPERAND_TYPE_OPTIONAL_RAW_ACCESS_CHAIN_OPERANDS: return IR(1253, 3);
    case SPV_OPERAND_TYPE_OPTIONAL_FPENCODING: return IR(999, 8);
    case SPV_OPERAND_TYPE_OPTIONAL_TENSOR_OPERANDS: return IR(1479, 6);
    case SPV_OPERAND_TYPE_OPTIONAL_CAPABILITY: return IR(165, 375);
    default: break;
  }
  return IR(0,0);
}

// Instruction descriptions, ordered by opcode.
// The fields in order are:
//   opcode
//   a boolean indicating if the instruction produces a result ID
//   a boolean indicating if the instruction result ID has a type
//   operands, an IndexRange into kOperandSpans
//   opcode name (without the 'Op' prefix), a character-counting IndexRange into kStrings
//   aliases, an IndexRange into kAliasSpans
//   capabilities, an IndexRange into kCapabilitySpans
//   extensions, as an IndexRange into kExtensionSpans
//   version, first version of SPIR-V that has it
//   lastVersion, last version of SPIR-V that has it
static const std::array<InstructionDesc, 893> kInstructionDesc{{
  {spv::Op::OpNop, false, false, IR(0, 0), IR(31066, 4), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpUndef, true, true, IR(39, 2), IR(31122, 6), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpSourceContinued, false, false, IR(11, 1), IR(31128, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpSource, false, false, IR(41, 4), IR(31247, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpSourceExtension, false, false, IR(11, 1), IR(31254, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpName, false, false, IR(45, 2), IR(31270, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpMemberName, false, false, IR(47, 3), IR(31275, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpString, true, false, IR(50, 2), IR(31286, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpLine, false, false, IR(52, 3), IR(31293, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpExtension, false, false, IR(11, 1), IR(31298, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kExtension},
  {spv::Op::OpExtInstImport, true, false, IR(50, 2), IR(31308, 14), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kExtension},
  {spv::Op::OpExtInst, true, true, IR(55, 4), IR(31368, 8), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kExtension},
  {spv::Op::OpMemoryModel, false, false, IR(59, 2), IR(31440, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpEntryPoint, false, false, IR(61, 4), IR(31514, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpExecutionMode, false, false, IR(65, 2), IR(31557, 14), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpCapability, false, false, IR(67, 1), IR(31599, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpTypeVoid, true, false, IR(68, 1), IR(31610, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeBool, true, false, IR(68, 1), IR(31619, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeInt, true, false, IR(69, 3), IR(31628, 8), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeFloat, true, false, IR(72, 3), IR(31673, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeVector, true, false, IR(75, 3), IR(31683, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeMatrix, true, false, IR(75, 3), IR(31694, 11), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeImage, true, false, IR(78, 9), IR(31818, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeSampler, true, false, IR(68, 1), IR(31828, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeSampledImage, true, false, IR(87, 2), IR(31840, 17), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeArray, true, false, IR(89, 3), IR(31857, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeRuntimeArray, true, false, IR(87, 2), IR(31867, 17), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeStruct, true, false, IR(92, 2), IR(31884, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeOpaque, true, false, IR(50, 2), IR(31895, 11), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypePointer, true, false, IR(94, 3), IR(31937, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeFunction, true, false, IR(97, 3), IR(31949, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeEvent, true, false, IR(68, 1), IR(31962, 10), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeDeviceEvent, true, false, IR(68, 1), IR(31972, 16), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeReserveId, true, false, IR(68, 1), IR(31988, 14), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeQueue, true, false, IR(68, 1), IR(32002, 10), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypePipe, true, false, IR(100, 2), IR(32012, 9), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeForwardPointer, false, false, IR(102, 2), IR(32021, 19), IR(0, 0), IR(229, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpConstantTrue, true, true, IR(39, 2), IR(32040, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConstantFalse, true, true, IR(39, 2), IR(32053, 14), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConstant, true, true, IR(104, 3), IR(19072, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConstantComposite, true, true, IR(107, 3), IR(32105, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConstantSampler, true, true, IR(110, 5), IR(32201, 16), IR(0, 0), IR(231, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConstantNull, true, true, IR(39, 2), IR(32217, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantTrue, true, true, IR(39, 2), IR(32230, 17), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantFalse, true, true, IR(39, 2), IR(32247, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstant, true, true, IR(104, 3), IR(32265, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantComposite, true, true, IR(107, 3), IR(32278, 22), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantOp, true, true, IR(115, 3), IR(32341, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpFunction, true, true, IR(118, 4), IR(30347, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kFunction},
  {spv::Op::OpFunctionParameter, true, true, IR(39, 2), IR(32390, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kFunction},
  {spv::Op::OpFunctionEnd, false, false, IR(0, 0), IR(32408, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kFunction},
  {spv::Op::OpFunctionCall, true, true, IR(122, 4), IR(32420, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kFunction},
  {spv::Op::OpVariable, true, true, IR(126, 4), IR(32433, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpImageTexelPointer, true, true, IR(130, 5), IR(32442, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpLoad, true, true, IR(135, 4), IR(32500, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpStore, false, false, IR(139, 3), IR(32505, 6), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCopyMemory, false, false, IR(142, 4), IR(32511, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCopyMemorySized, false, false, IR(146, 5), IR(32522, 16), IR(0, 0), IR(232, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpAccessChain, true, true, IR(122, 4), IR(32538, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpInBoundsAccessChain, true, true, IR(122, 4), IR(32550, 20), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpPtrAccessChain, true, true, IR(151, 5), IR(32570, 15), IR(0, 0), IR(234, 4), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpArrayLength, true, true, IR(156, 4), IR(32585, 12), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpGenericPtrMemSemantics, true, true, IR(160, 3), IR(32597, 23), IR(0, 0), IR(223, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpInBoundsPtrAccessChain, true, true, IR(151, 5), IR(32620, 23), IR(0, 0), IR(1, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpDecorate, false, false, IR(163, 2), IR(32671, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpMemberDecorate, false, false, IR(165, 3), IR(32680, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpDecorationGroup, true, false, IR(68, 1), IR(32695, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpGroupDecorate, false, false, IR(168, 2), IR(32711, 14), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpGroupMemberDecorate, false, false, IR(170, 2), IR(32770, 20), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpVectorExtractDynamic, true, true, IR(172, 4), IR(32790, 21), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpVectorInsertDynamic, true, true, IR(130, 5), IR(32811, 20), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpVectorShuffle, true, true, IR(176, 5), IR(32831, 14), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpCompositeConstruct, true, true, IR(107, 3), IR(32845, 19), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpCompositeExtract, true, true, IR(181, 4), IR(32864, 17), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpCompositeInsert, true, true, IR(176, 5), IR(32881, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpCopyObject, true, true, IR(160, 3), IR(32897, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpTranspose, true, true, IR(160, 3), IR(32908, 10), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpSampledImage, true, true, IR(172, 4), IR(32918, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleImplicitLod, true, true, IR(185, 5), IR(32963, 23), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleExplicitLod, true, true, IR(190, 5), IR(33009, 23), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleDrefImplicitLod, true, true, IR(195, 6), IR(33032, 27), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleDrefExplicitLod, true, true, IR(201, 6), IR(33059, 27), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleProjImplicitLod, true, true, IR(185, 5), IR(33086, 27), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleProjExplicitLod, true, true, IR(190, 5), IR(33113, 27), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleProjDrefImplicitLod, true, true, IR(195, 6), IR(33140, 31), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleProjDrefExplicitLod, true, true, IR(201, 6), IR(33171, 31), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageFetch, true, true, IR(185, 5), IR(33202, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageGather, true, true, IR(195, 6), IR(33213, 12), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageDrefGather, true, true, IR(195, 6), IR(33225, 16), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageRead, true, true, IR(185, 5), IR(33241, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageWrite, false, false, IR(207, 4), IR(33251, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImage, true, true, IR(160, 3), IR(30391, 6), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQueryFormat, true, true, IR(160, 3), IR(33262, 17), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQueryOrder, true, true, IR(160, 3), IR(33279, 16), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQuerySizeLod, true, true, IR(172, 4), IR(33295, 18), IR(0, 0), IR(238, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQuerySize, true, true, IR(160, 3), IR(33313, 15), IR(0, 0), IR(238, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQueryLod, true, true, IR(172, 4), IR(33328, 14), IR(0, 0), IR(240, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQueryLevels, true, true, IR(160, 3), IR(33342, 17), IR(0, 0), IR(238, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQuerySamples, true, true, IR(160, 3), IR(33359, 18), IR(0, 0), IR(238, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpConvertFToU, true, true, IR(160, 3), IR(33377, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertFToS, true, true, IR(160, 3), IR(33389, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertSToF, true, true, IR(160, 3), IR(33401, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertUToF, true, true, IR(160, 3), IR(33413, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpUConvert, true, true, IR(160, 3), IR(33425, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpSConvert, true, true, IR(160, 3), IR(33434, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpFConvert, true, true, IR(160, 3), IR(33443, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpQuantizeToF16, true, true, IR(160, 3), IR(33452, 14), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertPtrToU, true, true, IR(160, 3), IR(33466, 14), IR(0, 0), IR(229, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpSatConvertSToU, true, true, IR(160, 3), IR(33480, 15), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpSatConvertUToS, true, true, IR(160, 3), IR(33495, 15), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertUToPtr, true, true, IR(160, 3), IR(33510, 14), IR(0, 0), IR(229, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpPtrCastToGeneric, true, true, IR(160, 3), IR(33524, 17), IR(0, 0), IR(223, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpGenericCastToPtr, true, true, IR(160, 3), IR(33541, 17), IR(0, 0), IR(223, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpGenericCastToPtrExplicit, true, true, IR(211, 4), IR(33558, 25), IR(0, 0), IR(223, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpBitcast, true, true, IR(160, 3), IR(33583, 8), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpSNegate, true, true, IR(160, 3), IR(33591, 8), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFNegate, true, true, IR(160, 3), IR(33599, 8), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpIAdd, true, true, IR(172, 4), IR(33607, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFAdd, true, true, IR(172, 4), IR(33612, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpISub, true, true, IR(172, 4), IR(33617, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFSub, true, true, IR(172, 4), IR(33622, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpIMul, true, true, IR(172, 4), IR(33627, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFMul, true, true, IR(172, 4), IR(33632, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpUDiv, true, true, IR(172, 4), IR(33637, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSDiv, true, true, IR(172, 4), IR(33642, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFDiv, true, true, IR(172, 4), IR(33647, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpUMod, true, true, IR(172, 4), IR(33652, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSRem, true, true, IR(172, 4), IR(33657, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSMod, true, true, IR(172, 4), IR(33662, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFRem, true, true, IR(172, 4), IR(33667, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFMod, true, true, IR(172, 4), IR(33672, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpVectorTimesScalar, true, true, IR(172, 4), IR(33677, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpMatrixTimesScalar, true, true, IR(172, 4), IR(33695, 18), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpVectorTimesMatrix, true, true, IR(172, 4), IR(33713, 18), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpMatrixTimesVector, true, true, IR(172, 4), IR(33731, 18), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpMatrixTimesMatrix, true, true, IR(172, 4), IR(33749, 18), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpOuterProduct, true, true, IR(172, 4), IR(33767, 13), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpDot, true, true, IR(172, 4), IR(33780, 4), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpIAddCarry, true, true, IR(172, 4), IR(33784, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpISubBorrow, true, true, IR(172, 4), IR(33794, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpUMulExtended, true, true, IR(172, 4), IR(33805, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSMulExtended, true, true, IR(172, 4), IR(33818, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpAny, true, true, IR(160, 3), IR(33831, 4), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpAll, true, true, IR(160, 3), IR(33835, 4), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpIsNan, true, true, IR(160, 3), IR(33839, 6), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpIsInf, true, true, IR(160, 3), IR(33845, 6), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpIsFinite, true, true, IR(160, 3), IR(33851, 9), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpIsNormal, true, true, IR(160, 3), IR(33860, 9), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpSignBitSet, true, true, IR(160, 3), IR(33869, 11), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpLessOrGreater, true, true, IR(172, 4), IR(33880, 14), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), SPV_SPIRV_VERSION_WORD(1,5), PrintingClass::kRelational_and_Logical},
  {spv::Op::OpOrdered, true, true, IR(172, 4), IR(33894, 8), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpUnordered, true, true, IR(172, 4), IR(33902, 10), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpLogicalEqual, true, true, IR(172, 4), IR(33912, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpLogicalNotEqual, true, true, IR(172, 4), IR(33925, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpLogicalOr, true, true, IR(172, 4), IR(33941, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpLogicalAnd, true, true, IR(172, 4), IR(33951, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpLogicalNot, true, true, IR(160, 3), IR(33962, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpSelect, true, true, IR(130, 5), IR(33973, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpIEqual, true, true, IR(172, 4), IR(33980, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpINotEqual, true, true, IR(172, 4), IR(33987, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpUGreaterThan, true, true, IR(172, 4), IR(33997, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpSGreaterThan, true, true, IR(172, 4), IR(34010, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpUGreaterThanEqual, true, true, IR(172, 4), IR(34023, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpSGreaterThanEqual, true, true, IR(172, 4), IR(34041, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpULessThan, true, true, IR(172, 4), IR(34059, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpSLessThan, true, true, IR(172, 4), IR(34069, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpULessThanEqual, true, true, IR(172, 4), IR(34079, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpSLessThanEqual, true, true, IR(172, 4), IR(34094, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFOrdEqual, true, true, IR(172, 4), IR(34109, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFUnordEqual, true, true, IR(172, 4), IR(34119, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFOrdNotEqual, true, true, IR(172, 4), IR(34131, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFUnordNotEqual, true, true, IR(172, 4), IR(34144, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFOrdLessThan, true, true, IR(172, 4), IR(34159, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFUnordLessThan, true, true, IR(172, 4), IR(34172, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFOrdGreaterThan, true, true, IR(172, 4), IR(34187, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFUnordGreaterThan, true, true, IR(172, 4), IR(34203, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFOrdLessThanEqual, true, true, IR(172, 4), IR(34221, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFUnordLessThanEqual, true, true, IR(172, 4), IR(34239, 20), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFOrdGreaterThanEqual, true, true, IR(172, 4), IR(34259, 21), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFUnordGreaterThanEqual, true, true, IR(172, 4), IR(34280, 23), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpShiftRightLogical, true, true, IR(172, 4), IR(34303, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpShiftRightArithmetic, true, true, IR(172, 4), IR(34321, 21), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpShiftLeftLogical, true, true, IR(172, 4), IR(34342, 17), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitwiseOr, true, true, IR(172, 4), IR(34359, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitwiseXor, true, true, IR(172, 4), IR(34369, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitwiseAnd, true, true, IR(172, 4), IR(34380, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpNot, true, true, IR(160, 3), IR(34391, 4), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitFieldInsert, true, true, IR(215, 6), IR(34395, 15), IR(0, 0), IR(241, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitFieldSExtract, true, true, IR(130, 5), IR(34410, 17), IR(0, 0), IR(241, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitFieldUExtract, true, true, IR(130, 5), IR(34427, 17), IR(0, 0), IR(241, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitReverse, true, true, IR(160, 3), IR(34444, 11), IR(0, 0), IR(241, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitCount, true, true, IR(160, 3), IR(34455, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpDPdx, true, true, IR(160, 3), IR(34464, 5), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpDPdy, true, true, IR(160, 3), IR(34469, 5), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpFwidth, true, true, IR(160, 3), IR(34474, 7), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpDPdxFine, true, true, IR(160, 3), IR(34481, 9), IR(0, 0), IR(243, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpDPdyFine, true, true, IR(160, 3), IR(34490, 9), IR(0, 0), IR(243, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpFwidthFine, true, true, IR(160, 3), IR(34499, 11), IR(0, 0), IR(243, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpDPdxCoarse, true, true, IR(160, 3), IR(34510, 11), IR(0, 0), IR(243, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpDPdyCoarse, true, true, IR(160, 3), IR(34521, 11), IR(0, 0), IR(243, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpFwidthCoarse, true, true, IR(160, 3), IR(34532, 13), IR(0, 0), IR(243, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpEmitVertex, false, false, IR(0, 0), IR(34545, 11), IR(0, 0), IR(72, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPrimitive},
  {spv::Op::OpEndPrimitive, false, false, IR(0, 0), IR(34556, 13), IR(0, 0), IR(72, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPrimitive},
  {spv::Op::OpEmitStreamVertex, false, false, IR(10, 1), IR(34569, 17), IR(0, 0), IR(128, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPrimitive},
  {spv::Op::OpEndStreamPrimitive, false, false, IR(10, 1), IR(34586, 19), IR(0, 0), IR(128, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPrimitive},
  {spv::Op::OpControlBarrier, false, false, IR(221, 3), IR(34642, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBarrier},
  {spv::Op::OpMemoryBarrier, false, false, IR(224, 2), IR(34657, 14), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBarrier},
  {spv::Op::OpAtomicLoad, true, true, IR(226, 5), IR(34671, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicStore, false, false, IR(231, 4), IR(34682, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicExchange, true, true, IR(235, 6), IR(34694, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicCompareExchange, true, true, IR(241, 8), IR(34709, 22), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicCompareExchangeWeak, true, true, IR(241, 8), IR(34731, 26), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), SPV_SPIRV_VERSION_WORD(1,3), PrintingClass::kAtomic},
  {spv::Op::OpAtomicIIncrement, true, true, IR(226, 5), IR(34757, 17), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicIDecrement, true, true, IR(226, 5), IR(34774, 17), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicIAdd, true, true, IR(235, 6), IR(34791, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicISub, true, true, IR(235, 6), IR(34802, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicSMin, true, true, IR(235, 6), IR(34813, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicUMin, true, true, IR(235, 6), IR(34824, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicSMax, true, true, IR(235, 6), IR(34835, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicUMax, true, true, IR(235, 6), IR(34846, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicAnd, true, true, IR(235, 6), IR(34857, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicOr, true, true, IR(235, 6), IR(34867, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicXor, true, true, IR(235, 6), IR(34876, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpPhi, true, true, IR(107, 3), IR(34886, 4), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpLoopMerge, false, false, IR(249, 3), IR(34920, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpSelectionMerge, false, false, IR(252, 2), IR(34965, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpLabel, true, false, IR(68, 1), IR(34980, 6), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpBranch, false, false, IR(10, 1), IR(34986, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpBranchConditional, false, false, IR(254, 4), IR(34993, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpSwitch, false, false, IR(258, 3), IR(35056, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpKill, false, false, IR(0, 0), IR(35063, 5), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpReturn, false, false, IR(0, 0), IR(35068, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpReturnValue, false, false, IR(10, 1), IR(35075, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpUnreachable, false, false, IR(0, 0), IR(35087, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpLifetimeStart, false, false, IR(261, 2), IR(35099, 14), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpLifetimeStop, false, false, IR(261, 2), IR(35113, 13), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpGroupAsyncCopy, true, true, IR(263, 8), IR(35126, 15), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupWaitEvents, false, false, IR(271, 3), IR(35141, 16), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupAll, true, true, IR(274, 4), IR(35157, 9), IR(0, 0), IR(244, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupAny, true, true, IR(274, 4), IR(35166, 9), IR(0, 0), IR(244, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupBroadcast, true, true, IR(278, 5), IR(35175, 15), IR(0, 0), IR(244, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupIAdd, true, true, IR(283, 5), IR(35223, 10), IR(0, 0), IR(244, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFAdd, true, true, IR(283, 5), IR(35233, 10), IR(0, 0), IR(244, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFMin, true, true, IR(283, 5), IR(35243, 10), IR(0, 0), IR(244, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupUMin, true, true, IR(283, 5), IR(35253, 10), IR(0, 0), IR(244, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupSMin, true, true, IR(283, 5), IR(35263, 10), IR(0, 0), IR(244, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFMax, true, true, IR(283, 5), IR(35273, 10), IR(0, 0), IR(244, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupUMax, true, true, IR(283, 5), IR(35283, 10), IR(0, 0), IR(244, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupSMax, true, true, IR(283, 5), IR(35293, 10), IR(0, 0), IR(244, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpReadPipe, true, true, IR(215, 6), IR(35303, 9), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpWritePipe, true, true, IR(215, 6), IR(35312, 10), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpReservedReadPipe, true, true, IR(288, 8), IR(35322, 17), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpReservedWritePipe, true, true, IR(288, 8), IR(35339, 18), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpReserveReadPipePackets, true, true, IR(215, 6), IR(35357, 23), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpReserveWritePipePackets, true, true, IR(215, 6), IR(35380, 24), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpCommitReadPipe, false, false, IR(296, 4), IR(35404, 15), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpCommitWritePipe, false, false, IR(296, 4), IR(35419, 16), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpIsValidReserveId, true, true, IR(160, 3), IR(35435, 17), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGetNumPipePackets, true, true, IR(130, 5), IR(35452, 18), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGetMaxPipePackets, true, true, IR(130, 5), IR(35470, 18), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGroupReserveReadPipePackets, true, true, IR(300, 7), IR(35488, 28), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGroupReserveWritePipePackets, true, true, IR(300, 7), IR(35516, 29), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGroupCommitReadPipe, false, false, IR(307, 5), IR(35545, 20), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGroupCommitWritePipe, false, false, IR(307, 5), IR(35565, 21), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpEnqueueMarker, true, true, IR(215, 6), IR(35586, 14), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpEnqueueKernel, true, true, IR(312, 13), IR(35600, 14), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpGetKernelNDrangeSubGroupCount, true, true, IR(325, 7), IR(35614, 30), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpGetKernelNDrangeMaxSubGroupSize, true, true, IR(325, 7), IR(35644, 32), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpGetKernelWorkGroupSize, true, true, IR(215, 6), IR(35676, 23), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpGetKernelPreferredWorkGroupSizeMultiple, true, true, IR(215, 6), IR(35699, 40), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpRetainEvent, false, false, IR(10, 1), IR(35739, 12), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpReleaseEvent, false, false, IR(10, 1), IR(35751, 13), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpCreateUserEvent, true, true, IR(39, 2), IR(35764, 16), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpIsValidEvent, true, true, IR(160, 3), IR(35780, 13), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpSetUserEventStatus, false, false, IR(36, 2), IR(35793, 19), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpCaptureEventProfilingInfo, false, false, IR(33, 3), IR(35812, 26), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpGetDefaultQueue, true, true, IR(39, 2), IR(35838, 16), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpBuildNDRange, true, true, IR(130, 5), IR(35854, 13), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpImageSparseSampleImplicitLod, true, true, IR(185, 5), IR(35867, 29), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleExplicitLod, true, true, IR(190, 5), IR(35896, 29), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleDrefImplicitLod, true, true, IR(195, 6), IR(35925, 33), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleDrefExplicitLod, true, true, IR(201, 6), IR(35958, 33), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleProjImplicitLod, true, true, IR(185, 5), IR(35991, 33), IR(0, 0), IR(245, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleProjExplicitLod, true, true, IR(190, 5), IR(36024, 33), IR(0, 0), IR(245, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleProjDrefImplicitLod, true, true, IR(195, 6), IR(36057, 37), IR(0, 0), IR(245, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleProjDrefExplicitLod, true, true, IR(201, 6), IR(36094, 37), IR(0, 0), IR(245, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseFetch, true, true, IR(185, 5), IR(36131, 17), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseGather, true, true, IR(195, 6), IR(36148, 18), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseDrefGather, true, true, IR(195, 6), IR(36166, 22), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseTexelsResident, true, true, IR(160, 3), IR(36188, 26), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpNoLine, false, false, IR(0, 0), IR(36214, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpAtomicFlagTestAndSet, true, true, IR(226, 5), IR(36221, 21), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicFlagClear, false, false, IR(332, 3), IR(36242, 16), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpImageSparseRead, true, true, IR(185, 5), IR(36258, 16), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpSizeOf, true, true, IR(160, 3), IR(36274, 7), IR(0, 0), IR(1, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpTypePipeStorage, true, false, IR(68, 1), IR(36281, 16), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpConstantPipeStorage, true, true, IR(335, 5), IR(36297, 20), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpCreatePipeFromPipeStorage, true, true, IR(160, 3), IR(36317, 26), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGetKernelLocalSizeForSubgroupCount, true, true, IR(325, 7), IR(36343, 35), IR(0, 0), IR(170, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpGetKernelMaxNumSubgroups, true, true, IR(215, 6), IR(36378, 25), IR(0, 0), IR(170, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpTypeNamedBarrier, true, false, IR(68, 1), IR(36403, 17), IR(0, 0), IR(247, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpNamedBarrierInitialize, true, true, IR(160, 3), IR(36420, 23), IR(0, 0), IR(247, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kBarrier},
  {spv::Op::OpMemoryNamedBarrier, false, false, IR(332, 3), IR(36443, 19), IR(0, 0), IR(247, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kBarrier},
  {spv::Op::OpModuleProcessed, false, false, IR(11, 1), IR(36462, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpExecutionModeId, false, false, IR(65, 2), IR(36478, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,2), 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpDecorateId, false, false, IR(163, 2), IR(36494, 11), IR(0, 0), IR(1, 0), IR(214, 1), SPV_SPIRV_VERSION_WORD(1,2), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpGroupNonUniformElect, true, true, IR(340, 3), IR(36505, 21), IR(0, 0), IR(79, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformAll, true, true, IR(274, 4), IR(36526, 19), IR(0, 0), IR(248, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformAny, true, true, IR(274, 4), IR(36545, 19), IR(0, 0), IR(248, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformAllEqual, true, true, IR(274, 4), IR(36564, 24), IR(0, 0), IR(248, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBroadcast, true, true, IR(278, 5), IR(36588, 25), IR(0, 0), IR(249, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBroadcastFirst, true, true, IR(274, 4), IR(36613, 30), IR(0, 0), IR(249, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBallot, true, true, IR(274, 4), IR(7347, 22), IR(0, 0), IR(249, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformInverseBallot, true, true, IR(274, 4), IR(36643, 29), IR(0, 0), IR(249, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBallotBitExtract, true, true, IR(278, 5), IR(36672, 32), IR(0, 0), IR(249, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBallotBitCount, true, true, IR(283, 5), IR(36704, 30), IR(0, 0), IR(249, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBallotFindLSB, true, true, IR(274, 4), IR(36734, 29), IR(0, 0), IR(249, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBallotFindMSB, true, true, IR(274, 4), IR(36763, 29), IR(0, 0), IR(249, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformShuffle, true, true, IR(278, 5), IR(10629, 23), IR(0, 0), IR(250, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformShuffleXor, true, true, IR(278, 5), IR(36792, 26), IR(0, 0), IR(250, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformShuffleUp, true, true, IR(278, 5), IR(36818, 25), IR(0, 0), IR(251, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformShuffleDown, true, true, IR(278, 5), IR(36843, 27), IR(0, 0), IR(251, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformIAdd, true, true, IR(343, 6), IR(36870, 20), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformFAdd, true, true, IR(343, 6), IR(36890, 20), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformIMul, true, true, IR(343, 6), IR(36910, 20), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformFMul, true, true, IR(343, 6), IR(36930, 20), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformSMin, true, true, IR(343, 6), IR(36950, 20), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformUMin, true, true, IR(343, 6), IR(36970, 20), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformFMin, true, true, IR(343, 6), IR(36990, 20), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformSMax, true, true, IR(343, 6), IR(37010, 20), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformUMax, true, true, IR(343, 6), IR(37030, 20), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformFMax, true, true, IR(343, 6), IR(37050, 20), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBitwiseAnd, true, true, IR(343, 6), IR(37070, 26), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBitwiseOr, true, true, IR(343, 6), IR(37096, 25), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBitwiseXor, true, true, IR(343, 6), IR(37121, 26), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformLogicalAnd, true, true, IR(343, 6), IR(37147, 26), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformLogicalOr, true, true, IR(343, 6), IR(37173, 25), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformLogicalXor, true, true, IR(343, 6), IR(37198, 26), IR(0, 0), IR(252, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformQuadBroadcast, true, true, IR(278, 5), IR(37224, 29), IR(0, 0), IR(255, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformQuadSwap, true, true, IR(278, 5), IR(37253, 24), IR(0, 0), IR(255, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpCopyLogical, true, true, IR(160, 3), IR(37277, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,4), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpPtrEqual, true, true, IR(172, 4), IR(37289, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,4), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpPtrNotEqual, true, true, IR(172, 4), IR(37298, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,4), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpPtrDiff, true, true, IR(172, 4), IR(37310, 8), IR(0, 0), IR(256, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,4), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpColorAttachmentReadEXT, true, true, IR(349, 4), IR(37318, 23), IR(0, 0), IR(162, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpDepthAttachmentReadEXT, true, true, IR(353, 3), IR(37341, 23), IR(0, 0), IR(171, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpStencilAttachmentReadEXT, true, true, IR(353, 3), IR(37364, 25), IR(0, 0), IR(172, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpTypeTensorARM, true, false, IR(356, 4), IR(37389, 14), IR(0, 0), IR(228, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTensorReadARM, true, true, IR(360, 5), IR(37445, 14), IR(0, 0), IR(228, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kTensor},
  {spv::Op::OpTensorWriteARM, false, false, IR(365, 4), IR(37459, 15), IR(0, 0), IR(228, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kTensor},
  {spv::Op::OpTensorQuerySizeARM, true, true, IR(172, 4), IR(37474, 19), IR(0, 0), IR(228, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kTensor},
  {spv::Op::OpGraphConstantARM, true, true, IR(369, 3), IR(37493, 17), IR(0, 0), IR(259, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGraph},
  {spv::Op::OpGraphEntryPointARM, false, false, IR(372, 3), IR(37510, 19), IR(0, 0), IR(259, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGraph},
  {spv::Op::OpGraphARM, true, true, IR(39, 2), IR(10920, 9), IR(0, 0), IR(259, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGraph},
  {spv::Op::OpGraphInputARM, true, true, IR(122, 4), IR(37529, 14), IR(0, 0), IR(259, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGraph},
  {spv::Op::OpGraphSetOutputARM, false, false, IR(375, 3), IR(37543, 18), IR(0, 0), IR(259, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGraph},
  {spv::Op::OpGraphEndARM, false, false, IR(0, 0), IR(37561, 12), IR(0, 0), IR(259, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGraph},
  {spv::Op::OpTypeGraphARM, true, false, IR(378, 3), IR(37573, 13), IR(0, 0), IR(259, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpBitcastExtractEXT, true, true, IR(172, 4), IR(11067, 18), IR(0, 0), IR(260, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpTerminateInvocation, false, false, IR(0, 0), IR(37586, 20), IR(0, 0), IR(3, 1), IR(224, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpTypeUntypedPointerKHR, true, false, IR(381, 2), IR(37606, 22), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpUntypedVariableKHR, true, true, IR(383, 5), IR(37628, 19), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpUntypedAccessChainKHR, true, true, IR(151, 5), IR(37647, 22), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpUntypedInBoundsAccessChainKHR, true, true, IR(151, 5), IR(37669, 30), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpSubgroupBallotKHR, true, true, IR(160, 3), IR(7108, 18), IR(0, 0), IR(261, 1), IR(2, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupFirstInvocationKHR, true, true, IR(160, 3), IR(37699, 27), IR(0, 0), IR(261, 1), IR(2, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpUntypedPtrAccessChainKHR, true, true, IR(388, 6), IR(37726, 25), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpUntypedInBoundsPtrAccessChainKHR, true, true, IR(388, 6), IR(37751, 33), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpUntypedArrayLengthKHR, true, true, IR(394, 5), IR(37784, 22), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpUntypedPrefetchKHR, false, false, IR(399, 5), IR(37806, 19), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpFmaKHR, true, true, IR(130, 5), IR(37825, 7), IR(0, 0), IR(262, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSubgroupAllKHR, true, true, IR(160, 3), IR(37832, 15), IR(0, 0), IR(263, 1), IR(42, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupAnyKHR, true, true, IR(160, 3), IR(37847, 15), IR(0, 0), IR(263, 1), IR(42, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupAllEqualKHR, true, true, IR(160, 3), IR(37862, 20), IR(0, 0), IR(263, 1), IR(42, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupNonUniformRotateKHR, true, true, IR(404, 6), IR(16171, 25), IR(0, 0), IR(264, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupReadInvocationKHR, true, true, IR(172, 4), IR(37882, 26), IR(0, 0), IR(261, 1), IR(2, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpExtInstWithForwardRefsKHR, true, true, IR(410, 5), IR(37908, 26), IR(0, 0), IR(1, 0), IR(225, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kExtension},
  {spv::Op::OpUntypedGroupAsyncCopyKHR, true, true, IR(415, 11), IR(37934, 25), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpTraceRayKHR, false, false, IR(426, 11), IR(37959, 12), IR(0, 0), IR(62, 1), IR(28, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpExecuteCallableKHR, false, false, IR(36, 2), IR(37971, 19), IR(0, 0), IR(62, 1), IR(28, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConvertUToAccelerationStructureKHR, true, true, IR(160, 3), IR(37990, 35), IR(0, 0), IR(265, 2), IR(226, 2), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIgnoreIntersectionKHR, false, false, IR(0, 0), IR(38025, 22), IR(0, 0), IR(62, 1), IR(28, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTerminateRayKHR, false, false, IR(0, 0), IR(38047, 16), IR(0, 0), IR(62, 1), IR(28, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpSDot, true, true, IR(437, 5), IR(38110, 5), IR(177, 1), IR(267, 1), IR(160, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpUDot, true, true, IR(437, 5), IR(38123, 5), IR(178, 1), IR(267, 1), IR(160, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSUDot, true, true, IR(437, 5), IR(38136, 6), IR(179, 1), IR(267, 1), IR(160, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSDotAccSat, true, true, IR(442, 6), IR(38151, 11), IR(180, 1), IR(267, 1), IR(160, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpUDotAccSat, true, true, IR(442, 6), IR(38176, 11), IR(181, 1), IR(267, 1), IR(160, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSUDotAccSat, true, true, IR(442, 6), IR(38201, 12), IR(182, 1), IR(267, 1), IR(160, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpTypeCooperativeMatrixKHR, true, false, IR(448, 6), IR(38228, 25), IR(0, 0), IR(89, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpCooperativeMatrixLoadKHR, true, true, IR(454, 6), IR(38253, 25), IR(0, 0), IR(89, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCooperativeMatrixStoreKHR, false, false, IR(460, 5), IR(38278, 26), IR(0, 0), IR(89, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCooperativeMatrixMulAddKHR, true, true, IR(465, 6), IR(38358, 27), IR(0, 0), IR(89, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpCooperativeMatrixLengthKHR, true, true, IR(160, 3), IR(38385, 27), IR(0, 0), IR(89, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpConstantCompositeReplicateEXT, true, true, IR(160, 3), IR(38412, 30), IR(0, 0), IR(268, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantCompositeReplicateEXT, true, true, IR(160, 3), IR(38442, 34), IR(0, 0), IR(268, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpCompositeConstructReplicateEXT, true, true, IR(160, 3), IR(38476, 31), IR(0, 0), IR(268, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpTypeRayQueryKHR, true, false, IR(68, 1), IR(38507, 16), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpRayQueryInitializeKHR, false, false, IR(471, 8), IR(38523, 22), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryTerminateKHR, false, false, IR(10, 1), IR(38545, 21), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGenerateIntersectionKHR, false, false, IR(36, 2), IR(38566, 32), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryConfirmIntersectionKHR, false, false, IR(10, 1), IR(38598, 31), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryProceedKHR, true, true, IR(160, 3), IR(38629, 19), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionTypeKHR, true, true, IR(172, 4), IR(38648, 31), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpImageSampleWeightedQCOM, true, true, IR(130, 5), IR(38679, 24), IR(0, 0), IR(269, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageBoxFilterQCOM, true, true, IR(130, 5), IR(38703, 19), IR(0, 0), IR(270, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageBlockMatchSSDQCOM, true, true, IR(325, 7), IR(38722, 23), IR(0, 0), IR(271, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageBlockMatchSADQCOM, true, true, IR(325, 7), IR(38745, 23), IR(0, 0), IR(271, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpBitCastArrayQCOM, true, true, IR(160, 3), IR(38768, 17), IR(0, 0), IR(272, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpImageBlockMatchWindowSSDQCOM, true, true, IR(325, 7), IR(38785, 29), IR(0, 0), IR(273, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageBlockMatchWindowSADQCOM, true, true, IR(325, 7), IR(38814, 29), IR(0, 0), IR(273, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageBlockMatchGatherSSDQCOM, true, true, IR(325, 7), IR(38843, 29), IR(0, 0), IR(273, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageBlockMatchGatherSADQCOM, true, true, IR(325, 7), IR(38872, 29), IR(0, 0), IR(273, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpBFloat16MulAddQCOM, true, true, IR(130, 5), IR(11840, 19), IR(0, 0), IR(274, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpImageVectorReadQCOM, true, true, IR(479, 6), IR(38931, 20), IR(0, 0), IR(220, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageVectorWriteQCOM, false, false, IR(485, 6), IR(38951, 21), IR(0, 0), IR(220, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpCompositeConstructCoopMatQCOM, true, true, IR(160, 3), IR(38972, 30), IR(0, 0), IR(272, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpCompositeExtractCoopMatQCOM, true, true, IR(160, 3), IR(39002, 28), IR(0, 0), IR(272, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpExtractSubArrayQCOM, true, true, IR(172, 4), IR(39030, 20), IR(0, 0), IR(272, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpImageGatherQCOM, true, true, IR(491, 7), IR(39050, 16), IR(0, 0), IR(275, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpGroupIAddNonUniformAMD, true, true, IR(283, 5), IR(39066, 23), IR(0, 0), IR(244, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFAddNonUniformAMD, true, true, IR(283, 5), IR(39089, 23), IR(0, 0), IR(244, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFMinNonUniformAMD, true, true, IR(283, 5), IR(39112, 23), IR(0, 0), IR(244, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupUMinNonUniformAMD, true, true, IR(283, 5), IR(39135, 23), IR(0, 0), IR(244, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupSMinNonUniformAMD, true, true, IR(283, 5), IR(39158, 23), IR(0, 0), IR(244, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFMaxNonUniformAMD, true, true, IR(283, 5), IR(39181, 23), IR(0, 0), IR(244, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupUMaxNonUniformAMD, true, true, IR(283, 5), IR(39204, 23), IR(0, 0), IR(244, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupSMaxNonUniformAMD, true, true, IR(283, 5), IR(39227, 23), IR(0, 0), IR(244, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpFragmentMaskFetchAMD, true, true, IR(172, 4), IR(39250, 21), IR(0, 0), IR(277, 1), IR(64, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpFragmentFetchAMD, true, true, IR(130, 5), IR(39271, 17), IR(0, 0), IR(277, 1), IR(64, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpReadClockKHR, true, true, IR(340, 3), IR(39288, 13), IR(0, 0), IR(278, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpAllocateNodePayloadsAMDX, true, true, IR(278, 5), IR(39301, 25), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpEnqueueNodePayloadsAMDX, false, false, IR(10, 1), IR(39326, 24), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTypeNodePayloadArrayAMDX, true, false, IR(87, 2), IR(39350, 25), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpFinishWritingNodePayloadAMDX, true, true, IR(160, 3), IR(39375, 29), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpNodePayloadArrayLengthAMDX, true, true, IR(160, 3), IR(39404, 27), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIsNodePayloadValidAMDX, true, true, IR(172, 4), IR(39431, 23), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConstantStringAMDX, true, false, IR(50, 2), IR(39454, 19), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpSpecConstantStringAMDX, true, false, IR(50, 2), IR(39473, 23), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpGroupNonUniformQuadAllKHR, true, true, IR(160, 3), IR(39496, 26), IR(0, 0), IR(180, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformQuadAnyKHR, true, true, IR(160, 3), IR(39522, 26), IR(0, 0), IR(180, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpTypeBufferEXT, true, false, IR(381, 2), IR(39548, 14), IR(0, 0), IR(44, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpBufferPointerEXT, true, true, IR(160, 3), IR(39562, 17), IR(0, 0), IR(44, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpAbortKHR, false, false, IR(36, 2), IR(12203, 9), IR(0, 0), IR(279, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpUntypedImageTexelPointerEXT, true, true, IR(215, 6), IR(39579, 28), IR(0, 0), IR(44, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpMemberDecorateIdEXT, false, false, IR(165, 3), IR(39607, 20), IR(0, 0), IR(44, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpConstantSizeOfEXT, true, true, IR(160, 3), IR(39627, 18), IR(0, 0), IR(44, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConstantDataKHR, true, true, IR(498, 3), IR(12212, 16), IR(0, 0), IR(132, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantDataKHR, true, true, IR(498, 3), IR(39645, 20), IR(0, 0), IR(132, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpPoisonKHR, true, true, IR(39, 2), IR(39665, 10), IR(0, 0), IR(181, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpFreezeKHR, true, true, IR(160, 3), IR(39675, 10), IR(0, 0), IR(181, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpGetInstanceCustomIndexAtLevelAMDX, true, true, IR(160, 3), IR(39685, 34), IR(0, 0), IR(45, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpGetInstanceIdAtLevelAMDX, true, true, IR(160, 3), IR(39719, 25), IR(0, 0), IR(45, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpGetObjectToWorldAtLevelAMDX, true, true, IR(160, 3), IR(39744, 28), IR(0, 0), IR(45, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpGetWorldToObjectAtLevelAMDX, true, true, IR(160, 3), IR(39772, 28), IR(0, 0), IR(45, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionInstanceLevelAMDX, true, true, IR(172, 4), IR(39800, 41), IR(0, 0), IR(280, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionInstanceCustomIndexAtLevelAMDX, true, true, IR(130, 5), IR(39841, 54), IR(0, 0), IR(280, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionInstanceIdAtLevelAMDX, true, true, IR(130, 5), IR(39895, 45), IR(0, 0), IR(280, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionObjectToWorldAtLevelAMDX, true, true, IR(130, 5), IR(39940, 48), IR(0, 0), IR(280, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionWorldToObjectAtLevelAMDX, true, true, IR(130, 5), IR(39988, 48), IR(0, 0), IR(280, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordHitMotionNV, false, false, IR(501, 14), IR(40036, 27), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordHitWithIndexMotionNV, false, false, IR(515, 13), IR(40063, 36), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordMissMotionNV, false, false, IR(528, 7), IR(40099, 28), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetWorldToObjectNV, true, true, IR(160, 3), IR(40127, 28), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetObjectToWorldNV, true, true, IR(160, 3), IR(40155, 28), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetObjectRayDirectionNV, true, true, IR(160, 3), IR(40183, 33), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetObjectRayOriginNV, true, true, IR(160, 3), IR(40216, 30), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectTraceRayMotionNV, false, false, IR(515, 13), IR(40246, 26), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetShaderRecordBufferHandleNV, true, true, IR(160, 3), IR(40272, 39), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetShaderBindingTableRecordIndexNV, true, true, IR(160, 3), IR(40311, 44), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordEmptyNV, false, false, IR(10, 1), IR(40355, 23), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectTraceRayNV, false, false, IR(535, 12), IR(40378, 20), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordHitNV, false, false, IR(515, 13), IR(40398, 21), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordHitWithIndexNV, false, false, IR(535, 12), IR(40419, 30), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordMissNV, false, false, IR(547, 6), IR(40449, 22), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectExecuteShaderNV, false, false, IR(36, 2), IR(40471, 25), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetCurrentTimeNV, true, true, IR(160, 3), IR(40496, 26), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetAttributesNV, false, false, IR(36, 2), IR(40522, 25), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetHitKindNV, true, true, IR(160, 3), IR(40547, 22), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetPrimitiveIndexNV, true, true, IR(160, 3), IR(40569, 29), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetGeometryIndexNV, true, true, IR(160, 3), IR(40598, 28), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetInstanceIdNV, true, true, IR(160, 3), IR(40626, 25), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetInstanceCustomIndexNV, true, true, IR(160, 3), IR(40651, 34), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetWorldRayDirectionNV, true, true, IR(160, 3), IR(40685, 32), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetWorldRayOriginNV, true, true, IR(160, 3), IR(40717, 29), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetRayTMaxNV, true, true, IR(160, 3), IR(40746, 22), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetRayTMinNV, true, true, IR(160, 3), IR(40768, 22), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsEmptyNV, true, true, IR(160, 3), IR(40790, 19), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsHitNV, true, true, IR(160, 3), IR(40809, 17), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsMissNV, true, true, IR(160, 3), IR(40826, 18), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpReorderThreadWithHitObjectNV, false, false, IR(553, 3), IR(40844, 29), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpReorderThreadWithHintNV, false, false, IR(36, 2), IR(40873, 24), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTypeHitObjectNV, true, false, IR(68, 1), IR(40897, 16), IR(0, 0), IR(138, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpImageSampleFootprintNV, true, true, IR(491, 7), IR(40913, 23), IR(0, 0), IR(281, 1), IR(84, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpTypeVectorIdEXT, true, false, IR(89, 3), IR(40936, 16), IR(183, 1), IR(282, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpCooperativeVectorMatrixMulNV, true, true, IR(556, 13), IR(40976, 29), IR(0, 0), IR(284, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeVectorOuterProductAccumulateNV, false, false, IR(569, 7), IR(41005, 42), IR(0, 0), IR(285, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeVectorReduceSumAccumulateNV, false, false, IR(33, 3), IR(41047, 39), IR(0, 0), IR(285, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeVectorMatrixMulAddNV, true, true, IR(576, 16), IR(41086, 32), IR(0, 0), IR(284, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeMatrixConvertUseEXT, true, true, IR(160, 3), IR(41118, 31), IR(184, 1), IR(286, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpEmitMeshTasksEXT, false, false, IR(592, 4), IR(41176, 17), IR(0, 0), IR(55, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpSetMeshOutputsEXT, false, false, IR(36, 2), IR(41193, 18), IR(0, 0), IR(55, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpGroupNonUniformPartitionEXT, true, true, IR(160, 3), IR(41211, 28), IR(185, 1), IR(206, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpWritePackedPrimitiveIndices4x8NV, false, false, IR(36, 2), IR(41266, 33), IR(0, 0), IR(52, 1), IR(18, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpFetchMicroTriangleVertexPositionNV, true, true, IR(325, 7), IR(41299, 35), IR(0, 0), IR(288, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpFetchMicroTriangleVertexBarycentricNV, true, true, IR(325, 7), IR(41334, 38), IR(0, 0), IR(288, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeVectorLoadNV, true, true, IR(596, 5), IR(41372, 24), IR(0, 0), IR(284, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCooperativeVectorStoreNV, false, false, IR(601, 4), IR(41396, 25), IR(0, 0), IR(284, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpHitObjectRecordFromQueryEXT, false, false, IR(605, 5), IR(41421, 28), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordMissEXT, false, false, IR(528, 7), IR(41449, 23), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordMissMotionEXT, false, false, IR(471, 8), IR(41472, 29), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetIntersectionTriangleVertexPositionsEXT, true, true, IR(160, 3), IR(41501, 51), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetRayFlagsEXT, true, true, IR(160, 3), IR(41552, 24), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectSetShaderBindingTableRecordIndexEXT, false, false, IR(36, 2), IR(41576, 45), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectReorderExecuteShaderEXT, false, false, IR(610, 4), IR(41621, 33), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectTraceReorderExecuteEXT, false, false, IR(614, 14), IR(41654, 32), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectTraceMotionReorderExecuteEXT, false, false, IR(628, 15), IR(41686, 38), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTypeHitObjectEXT, true, false, IR(68, 1), IR(41724, 17), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpReorderThreadWithHintEXT, false, false, IR(36, 2), IR(41741, 25), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpReorderThreadWithHitObjectEXT, false, false, IR(553, 3), IR(41766, 30), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectTraceRayEXT, false, false, IR(535, 12), IR(41796, 21), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectTraceRayMotionEXT, false, false, IR(515, 13), IR(41817, 27), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordEmptyEXT, false, false, IR(10, 1), IR(41844, 24), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectExecuteShaderEXT, false, false, IR(36, 2), IR(41868, 26), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetCurrentTimeEXT, true, true, IR(160, 3), IR(41894, 27), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetAttributesEXT, false, false, IR(36, 2), IR(41921, 26), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetHitKindEXT, true, true, IR(160, 3), IR(41947, 23), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetPrimitiveIndexEXT, true, true, IR(160, 3), IR(41970, 30), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetGeometryIndexEXT, true, true, IR(160, 3), IR(42000, 29), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetInstanceIdEXT, true, true, IR(160, 3), IR(42029, 26), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetInstanceCustomIndexEXT, true, true, IR(160, 3), IR(42055, 35), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetObjectRayOriginEXT, true, true, IR(160, 3), IR(42090, 31), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetObjectRayDirectionEXT, true, true, IR(160, 3), IR(42121, 34), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetWorldRayDirectionEXT, true, true, IR(160, 3), IR(42155, 33), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetWorldRayOriginEXT, true, true, IR(160, 3), IR(42188, 30), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetObjectToWorldEXT, true, true, IR(160, 3), IR(42218, 29), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetWorldToObjectEXT, true, true, IR(160, 3), IR(42247, 29), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetRayTMaxEXT, true, true, IR(160, 3), IR(42276, 23), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpReportIntersectionKHR, true, true, IR(172, 4), IR(42299, 22), IR(186, 1), IR(56, 2), IR(24, 2), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIgnoreIntersectionNV, false, false, IR(0, 0), IR(42342, 21), IR(0, 0), IR(58, 1), IR(26, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTerminateRayNV, false, false, IR(0, 0), IR(42363, 15), IR(0, 0), IR(58, 1), IR(26, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTraceNV, false, false, IR(426, 11), IR(42378, 8), IR(0, 0), IR(58, 1), IR(26, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTraceMotionNV, false, false, IR(535, 12), IR(42386, 14), IR(0, 0), IR(59, 1), IR(27, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTraceRayMotionNV, false, false, IR(535, 12), IR(42400, 17), IR(0, 0), IR(59, 1), IR(27, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionTriangleVertexPositionsKHR, true, true, IR(172, 4), IR(42417, 50), IR(0, 0), IR(289, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTypeAccelerationStructureKHR, true, false, IR(68, 1), IR(42467, 29), IR(187, 1), IR(290, 4), IR(228, 4), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpExecuteCallableNV, false, false, IR(36, 2), IR(42524, 18), IR(0, 0), IR(58, 1), IR(26, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionClusterIdNV, true, true, IR(172, 4), IR(42542, 35), IR(188, 1), IR(66, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetClusterIdNV, true, true, IR(160, 3), IR(42600, 24), IR(0, 0), IR(66, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetRayTMinEXT, true, true, IR(160, 3), IR(42624, 23), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetShaderBindingTableRecordIndexEXT, true, true, IR(160, 3), IR(42647, 45), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetShaderRecordBufferHandleEXT, true, true, IR(160, 3), IR(42692, 40), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsEmptyEXT, true, true, IR(160, 3), IR(42732, 20), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsHitEXT, true, true, IR(160, 3), IR(42752, 18), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsMissEXT, true, true, IR(160, 3), IR(42770, 19), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTypeCooperativeMatrixNV, true, false, IR(643, 5), IR(42789, 24), IR(0, 0), IR(294, 1), IR(92, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpCooperativeMatrixLoadNV, true, true, IR(648, 6), IR(42813, 24), IR(0, 0), IR(294, 1), IR(92, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeMatrixStoreNV, false, false, IR(654, 5), IR(42837, 25), IR(0, 0), IR(294, 1), IR(92, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeMatrixMulAddNV, true, true, IR(130, 5), IR(42862, 26), IR(0, 0), IR(294, 1), IR(92, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeMatrixLengthNV, true, true, IR(160, 3), IR(42888, 26), IR(0, 0), IR(294, 1), IR(92, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeMatrixGetCoordinateEXT, true, true, IR(172, 4), IR(14433, 34), IR(0, 0), IR(295, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpBeginInvocationInterlockEXT, false, false, IR(0, 0), IR(42914, 28), IR(0, 0), IR(296, 3), IR(93, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpEndInvocationInterlockEXT, false, false, IR(0, 0), IR(42942, 26), IR(0, 0), IR(296, 3), IR(93, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeMatrixReduceEXT, true, true, IR(659, 5), IR(43011, 27), IR(189, 1), IR(299, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kFunction},
  {spv::Op::OpCooperativeMatrixLoadTensorNV, true, true, IR(664, 7), IR(43139, 30), IR(0, 0), IR(226, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCooperativeMatrixStoreTensorNV, false, false, IR(671, 5), IR(43169, 31), IR(0, 0), IR(226, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCooperativeMatrixPerElementOpEXT, true, true, IR(151, 5), IR(43200, 33), IR(190, 1), IR(300, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kFunction},
  {spv::Op::OpTypeTensorLayoutNV, true, false, IR(89, 3), IR(43265, 19), IR(0, 0), IR(301, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeTensorViewNV, true, false, IR(676, 4), IR(43284, 17), IR(0, 0), IR(301, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpCreateTensorLayoutNV, true, true, IR(39, 2), IR(43301, 21), IR(0, 0), IR(301, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorLayoutSetDimensionNV, true, true, IR(122, 4), IR(43322, 27), IR(0, 0), IR(301, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorLayoutSetStrideNV, true, true, IR(122, 4), IR(43349, 24), IR(0, 0), IR(301, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorLayoutSliceNV, true, true, IR(122, 4), IR(43373, 20), IR(0, 0), IR(301, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorLayoutSetClampValueNV, true, true, IR(172, 4), IR(43393, 28), IR(0, 0), IR(301, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCreateTensorViewNV, true, true, IR(39, 2), IR(43421, 19), IR(0, 0), IR(301, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorViewSetDimensionNV, true, true, IR(122, 4), IR(43440, 25), IR(0, 0), IR(301, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorViewSetStrideNV, true, true, IR(122, 4), IR(43465, 22), IR(0, 0), IR(301, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpDemoteToHelperInvocation, false, false, IR(0, 0), IR(13787, 25), IR(47, 1), IR(302, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpIsHelperInvocationEXT, true, true, IR(39, 2), IR(43487, 22), IR(0, 0), IR(302, 1), IR(94, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorViewSetClipNV, true, true, IR(325, 7), IR(43509, 20), IR(0, 0), IR(301, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorLayoutSetBlockSizeNV, true, true, IR(122, 4), IR(43529, 27), IR(0, 0), IR(301, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeMatrixTransposeNV, true, true, IR(160, 3), IR(43556, 29), IR(0, 0), IR(303, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertUToImageNV, true, true, IR(160, 3), IR(43585, 18), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConvertUToSamplerNV, true, true, IR(160, 3), IR(43603, 20), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConvertImageToUNV, true, true, IR(160, 3), IR(43623, 18), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConvertSamplerToUNV, true, true, IR(160, 3), IR(43641, 20), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConvertUToSampledImageNV, true, true, IR(160, 3), IR(43661, 25), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConvertSampledImageToUNV, true, true, IR(160, 3), IR(43686, 25), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpSamplerImageAddressingModeNV, false, false, IR(0, 1), IR(43711, 29), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRawAccessChainNV, true, true, IR(680, 7), IR(43792, 17), IR(0, 0), IR(215, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpRayQueryGetIntersectionSpherePositionNV, true, true, IR(172, 4), IR(43809, 40), IR(0, 0), IR(63, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionSphereRadiusNV, true, true, IR(172, 4), IR(43849, 38), IR(0, 0), IR(63, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionLSSPositionsNV, true, true, IR(172, 4), IR(43887, 38), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionLSSRadiiNV, true, true, IR(172, 4), IR(43925, 34), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionLSSHitValueNV, true, true, IR(172, 4), IR(43959, 37), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetSpherePositionNV, true, true, IR(160, 3), IR(43996, 29), IR(0, 0), IR(63, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetSphereRadiusNV, true, true, IR(160, 3), IR(44025, 27), IR(0, 0), IR(63, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetLSSPositionsNV, true, true, IR(160, 3), IR(44052, 27), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetLSSRadiiNV, true, true, IR(160, 3), IR(44079, 23), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsSphereHitNV, true, true, IR(160, 3), IR(44102, 23), IR(0, 0), IR(63, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsLSSHitNV, true, true, IR(160, 3), IR(44125, 20), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryIsSphereHitNV, true, true, IR(172, 4), IR(44145, 22), IR(0, 0), IR(63, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryIsLSSHitNV, true, true, IR(172, 4), IR(44167, 19), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpSubgroupShuffleINTEL, true, true, IR(172, 4), IR(14518, 21), IR(0, 0), IR(304, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupShuffleDownINTEL, true, true, IR(130, 5), IR(44186, 25), IR(0, 0), IR(304, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupShuffleUpINTEL, true, true, IR(130, 5), IR(44211, 23), IR(0, 0), IR(304, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupShuffleXorINTEL, true, true, IR(172, 4), IR(44234, 24), IR(0, 0), IR(304, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupBlockReadINTEL, true, true, IR(160, 3), IR(44258, 23), IR(0, 0), IR(305, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupBlockWriteINTEL, false, false, IR(36, 2), IR(44281, 24), IR(0, 0), IR(305, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupImageBlockReadINTEL, true, true, IR(172, 4), IR(44305, 28), IR(0, 0), IR(306, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupImageBlockWriteINTEL, false, false, IR(33, 3), IR(44333, 29), IR(0, 0), IR(306, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupImageMediaBlockReadINTEL, true, true, IR(215, 6), IR(44362, 33), IR(0, 0), IR(307, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupImageMediaBlockWriteINTEL, false, false, IR(687, 5), IR(44395, 34), IR(0, 0), IR(307, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpUCountLeadingZerosINTEL, true, true, IR(160, 3), IR(44429, 24), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpUCountTrailingZerosINTEL, true, true, IR(160, 3), IR(44453, 25), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpAbsISubINTEL, true, true, IR(172, 4), IR(44478, 13), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpAbsUSubINTEL, true, true, IR(172, 4), IR(44491, 13), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIAddSatINTEL, true, true, IR(172, 4), IR(44504, 13), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpUAddSatINTEL, true, true, IR(172, 4), IR(44517, 13), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIAverageINTEL, true, true, IR(172, 4), IR(44530, 14), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpUAverageINTEL, true, true, IR(172, 4), IR(44544, 14), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIAverageRoundedINTEL, true, true, IR(172, 4), IR(44558, 21), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpUAverageRoundedINTEL, true, true, IR(172, 4), IR(44579, 21), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpISubSatINTEL, true, true, IR(172, 4), IR(44600, 13), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpUSubSatINTEL, true, true, IR(172, 4), IR(44613, 13), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIMul32x16INTEL, true, true, IR(172, 4), IR(44626, 15), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpUMul32x16INTEL, true, true, IR(172, 4), IR(44641, 15), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConstantFunctionPointerINTEL, true, true, IR(160, 3), IR(44656, 29), IR(0, 0), IR(224, 1), IR(117, 1), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFunctionPointerCallINTEL, true, true, IR(107, 3), IR(44685, 25), IR(0, 0), IR(224, 1), IR(117, 1), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpAsmTargetINTEL, true, false, IR(50, 2), IR(44710, 15), IR(0, 0), IR(144, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpAsmINTEL, true, true, IR(692, 6), IR(14736, 9), IR(0, 0), IR(144, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpAsmCallINTEL, true, true, IR(122, 4), IR(44725, 13), IR(0, 0), IR(144, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpAtomicFMinEXT, true, true, IR(235, 6), IR(44738, 14), IR(0, 0), IR(309, 4), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicFMaxEXT, true, true, IR(235, 6), IR(44752, 14), IR(0, 0), IR(309, 4), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAssumeTrueKHR, false, false, IR(10, 1), IR(44766, 14), IR(0, 0), IR(313, 1), IR(121, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpExpectKHR, true, true, IR(172, 4), IR(44780, 10), IR(0, 0), IR(313, 1), IR(121, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpDecorateString, false, false, IR(163, 2), IR(44790, 15), IR(191, 1), IR(1, 0), IR(232, 2), SPV_SPIRV_VERSION_WORD(1,4), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpMemberDecorateString, false, false, IR(165, 3), IR(44826, 21), IR(192, 1), IR(1, 0), IR(232, 2), SPV_SPIRV_VERSION_WORD(1,4), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpVmeImageINTEL, true, true, IR(172, 4), IR(44874, 14), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeVmeImageINTEL, true, false, IR(87, 2), IR(44888, 18), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcImePayloadINTEL, true, false, IR(68, 1), IR(44906, 23), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcRefPayloadINTEL, true, false, IR(68, 1), IR(44929, 23), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcSicPayloadINTEL, true, false, IR(68, 1), IR(44952, 23), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcMcePayloadINTEL, true, false, IR(68, 1), IR(44975, 23), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcMceResultINTEL, true, false, IR(68, 1), IR(44998, 22), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcImeResultINTEL, true, false, IR(68, 1), IR(45020, 22), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcImeResultSingleReferenceStreamoutINTEL, true, false, IR(68, 1), IR(45042, 46), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcImeResultDualReferenceStreamoutINTEL, true, false, IR(68, 1), IR(45088, 44), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcImeSingleReferenceStreaminINTEL, true, false, IR(68, 1), IR(45132, 39), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcImeDualReferenceStreaminINTEL, true, false, IR(68, 1), IR(45171, 37), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcRefResultINTEL, true, false, IR(68, 1), IR(45208, 22), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcSicResultINTEL, true, false, IR(68, 1), IR(45230, 22), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultInterBaseMultiReferencePenaltyINTEL, true, true, IR(172, 4), IR(45252, 60), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetInterBaseMultiReferencePenaltyINTEL, true, true, IR(172, 4), IR(45312, 53), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultInterShapePenaltyINTEL, true, true, IR(172, 4), IR(45365, 47), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetInterShapePenaltyINTEL, true, true, IR(172, 4), IR(45412, 40), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultInterDirectionPenaltyINTEL, true, true, IR(172, 4), IR(45452, 51), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetInterDirectionPenaltyINTEL, true, true, IR(172, 4), IR(45503, 44), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultIntraLumaShapePenaltyINTEL, true, true, IR(172, 4), IR(45547, 51), IR(0, 0), IR(315, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultInterMotionVectorCostTableINTEL, true, true, IR(172, 4), IR(45598, 56), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultHighPenaltyCostTableINTEL, true, true, IR(39, 2), IR(45654, 50), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultMediumPenaltyCostTableINTEL, true, true, IR(39, 2), IR(45704, 52), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultLowPenaltyCostTableINTEL, true, true, IR(39, 2), IR(45756, 49), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetMotionVectorCostFunctionINTEL, true, true, IR(215, 6), IR(45805, 47), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultIntraLumaModePenaltyINTEL, true, true, IR(172, 4), IR(45852, 50), IR(0, 0), IR(315, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultNonDcLumaIntraPenaltyINTEL, true, true, IR(39, 2), IR(45902, 51), IR(0, 0), IR(315, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultIntraChromaModeBasePenaltyINTEL, true, true, IR(39, 2), IR(45953, 56), IR(0, 0), IR(317, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetAcOnlyHaarINTEL, true, true, IR(160, 3), IR(46009, 33), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetSourceInterlacedFieldPolarityINTEL, true, true, IR(172, 4), IR(46042, 52), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetSingleReferenceInterlacedFieldPolarityINTEL, true, true, IR(172, 4), IR(46094, 61), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetDualReferenceInterlacedFieldPolaritiesINTEL, true, true, IR(130, 5), IR(46155, 61), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceConvertToImePayloadINTEL, true, true, IR(160, 3), IR(46216, 39), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceConvertToImeResultINTEL, true, true, IR(160, 3), IR(46255, 38), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceConvertToRefPayloadINTEL, true, true, IR(160, 3), IR(46293, 39), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceConvertToRefResultINTEL, true, true, IR(160, 3), IR(46332, 38), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceConvertToSicPayloadINTEL, true, true, IR(160, 3), IR(46370, 39), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceConvertToSicResultINTEL, true, true, IR(160, 3), IR(46409, 38), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetMotionVectorsINTEL, true, true, IR(160, 3), IR(46447, 36), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterDistortionsINTEL, true, true, IR(160, 3), IR(46483, 39), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetBestInterDistortionsINTEL, true, true, IR(160, 3), IR(46522, 43), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterMajorShapeINTEL, true, true, IR(160, 3), IR(46565, 38), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterMinorShapeINTEL, true, true, IR(160, 3), IR(46603, 38), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterDirectionsINTEL, true, true, IR(160, 3), IR(46641, 38), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterMotionVectorCountINTEL, true, true, IR(160, 3), IR(46679, 45), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterReferenceIdsINTEL, true, true, IR(160, 3), IR(46724, 40), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterReferenceInterlacedFieldPolaritiesINTEL, true, true, IR(130, 5), IR(46764, 62), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeInitializeINTEL, true, true, IR(130, 5), IR(46826, 30), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeSetSingleReferenceINTEL, true, true, IR(130, 5), IR(46856, 38), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeSetDualReferenceINTEL, true, true, IR(215, 6), IR(46894, 36), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeRefWindowSizeINTEL, true, true, IR(172, 4), IR(46930, 33), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeAdjustRefOffsetINTEL, true, true, IR(215, 6), IR(46963, 35), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeConvertToMcePayloadINTEL, true, true, IR(160, 3), IR(46998, 39), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeSetMaxMotionVectorCountINTEL, true, true, IR(172, 4), IR(47037, 43), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeSetUnidirectionalMixDisableINTEL, true, true, IR(160, 3), IR(47080, 47), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeSetEarlySearchTerminationThresholdINTEL, true, true, IR(172, 4), IR(47127, 54), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeSetWeightedSadINTEL, true, true, IR(172, 4), IR(47181, 34), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithSingleReferenceINTEL, true, true, IR(130, 5), IR(47215, 47), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithDualReferenceINTEL, true, true, IR(215, 6), IR(47262, 45), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithSingleReferenceStreaminINTEL, true, true, IR(215, 6), IR(47307, 55), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithDualReferenceStreaminINTEL, true, true, IR(325, 7), IR(47362, 53), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithSingleReferenceStreamoutINTEL, true, true, IR(130, 5), IR(47415, 56), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithDualReferenceStreamoutINTEL, true, true, IR(215, 6), IR(47471, 54), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithSingleReferenceStreaminoutINTEL, true, true, IR(215, 6), IR(47525, 58), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithDualReferenceStreaminoutINTEL, true, true, IR(325, 7), IR(47583, 56), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeConvertToMceResultINTEL, true, true, IR(160, 3), IR(47639, 38), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetSingleReferenceStreaminINTEL, true, true, IR(160, 3), IR(47677, 46), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetDualReferenceStreaminINTEL, true, true, IR(160, 3), IR(47723, 44), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeStripSingleReferenceStreamoutINTEL, true, true, IR(160, 3), IR(47767, 49), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeStripDualReferenceStreamoutINTEL, true, true, IR(160, 3), IR(47816, 47), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetStreamoutSingleReferenceMajorShapeMotionVectorsINTEL, true, true, IR(172, 4), IR(47863, 70), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetStreamoutSingleReferenceMajorShapeDistortionsINTEL, true, true, IR(172, 4), IR(47933, 68), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetStreamoutSingleReferenceMajorShapeReferenceIdsINTEL, true, true, IR(172, 4), IR(48001, 69), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetStreamoutDualReferenceMajorShapeMotionVectorsINTEL, true, true, IR(130, 5), IR(48070, 68), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetStreamoutDualReferenceMajorShapeDistortionsINTEL, true, true, IR(130, 5), IR(48138, 66), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetStreamoutDualReferenceMajorShapeReferenceIdsINTEL, true, true, IR(130, 5), IR(48204, 67), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetBorderReachedINTEL, true, true, IR(172, 4), IR(48271, 36), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetTruncatedSearchIndicationINTEL, true, true, IR(160, 3), IR(48307, 48), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetUnidirectionalEarlySearchTerminationINTEL, true, true, IR(160, 3), IR(48355, 59), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetWeightingPatternMinimumMotionVectorINTEL, true, true, IR(160, 3), IR(48414, 58), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetWeightingPatternMinimumDistortionINTEL, true, true, IR(160, 3), IR(48472, 56), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcFmeInitializeINTEL, true, true, IR(698, 9), IR(48528, 30), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcBmeInitializeINTEL, true, true, IR(707, 10), IR(48558, 30), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefConvertToMcePayloadINTEL, true, true, IR(160, 3), IR(48588, 39), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefSetBidirectionalMixDisableINTEL, true, true, IR(160, 3), IR(48627, 46), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefSetBilinearFilterEnableINTEL, true, true, IR(160, 3), IR(48673, 43), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefEvaluateWithSingleReferenceINTEL, true, true, IR(130, 5), IR(48716, 47), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefEvaluateWithDualReferenceINTEL, true, true, IR(215, 6), IR(48763, 45), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefEvaluateWithMultiReferenceINTEL, true, true, IR(130, 5), IR(48808, 46), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefEvaluateWithMultiReferenceInterlacedINTEL, true, true, IR(215, 6), IR(48854, 56), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefConvertToMceResultINTEL, true, true, IR(160, 3), IR(48910, 38), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicInitializeINTEL, true, true, IR(160, 3), IR(48948, 30), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicConfigureSkcINTEL, true, true, IR(288, 8), IR(48978, 32), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicConfigureIpeLumaINTEL, true, true, IR(707, 10), IR(49010, 36), IR(0, 0), IR(315, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicConfigureIpeLumaChromaINTEL, true, true, IR(717, 13), IR(49046, 42), IR(0, 0), IR(317, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetMotionVectorMaskINTEL, true, true, IR(172, 4), IR(49088, 39), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicConvertToMcePayloadINTEL, true, true, IR(160, 3), IR(49127, 39), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicSetIntraLumaShapePenaltyINTEL, true, true, IR(172, 4), IR(49166, 44), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicSetIntraLumaModeCostFunctionINTEL, true, true, IR(215, 6), IR(49210, 48), IR(0, 0), IR(315, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicSetIntraChromaModeCostFunctionINTEL, true, true, IR(172, 4), IR(49258, 50), IR(0, 0), IR(317, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicSetBilinearFilterEnableINTEL, true, true, IR(160, 3), IR(49308, 43), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicSetSkcForwardTransformEnableINTEL, true, true, IR(172, 4), IR(49351, 48), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicSetBlockBasedRawSkipSadINTEL, true, true, IR(172, 4), IR(49399, 43), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicEvaluateIpeINTEL, true, true, IR(172, 4), IR(49442, 31), IR(0, 0), IR(315, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicEvaluateWithSingleReferenceINTEL, true, true, IR(130, 5), IR(49473, 47), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicEvaluateWithDualReferenceINTEL, true, true, IR(215, 6), IR(49520, 45), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicEvaluateWithMultiReferenceINTEL, true, true, IR(130, 5), IR(49565, 46), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicEvaluateWithMultiReferenceInterlacedINTEL, true, true, IR(215, 6), IR(49611, 56), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicConvertToMceResultINTEL, true, true, IR(160, 3), IR(49667, 38), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetIpeLumaShapeINTEL, true, true, IR(160, 3), IR(49705, 35), IR(0, 0), IR(315, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetBestIpeLumaDistortionINTEL, true, true, IR(160, 3), IR(49740, 44), IR(0, 0), IR(315, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetBestIpeChromaDistortionINTEL, true, true, IR(160, 3), IR(49784, 46), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetPackedIpeLumaModesINTEL, true, true, IR(160, 3), IR(49830, 41), IR(0, 0), IR(315, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetIpeChromaModeINTEL, true, true, IR(160, 3), IR(49871, 36), IR(0, 0), IR(317, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetPackedSkcLumaCountThresholdINTEL, true, true, IR(160, 3), IR(49907, 50), IR(0, 0), IR(315, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetPackedSkcLumaSumThresholdINTEL, true, true, IR(160, 3), IR(49957, 48), IR(0, 0), IR(315, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetInterRawSadsINTEL, true, true, IR(160, 3), IR(50005, 35), IR(0, 0), IR(314, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpVariableLengthArrayINTEL, true, true, IR(160, 3), IR(14974, 25), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpSaveMemoryINTEL, true, true, IR(39, 2), IR(50040, 16), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpRestoreMemoryINTEL, false, false, IR(10, 1), IR(50056, 19), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpArbitraryFloatSinCosPiALTERA, true, true, IR(730, 8), IR(50075, 29), IR(193, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatCastALTERA, true, true, IR(730, 8), IR(50132, 25), IR(194, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatCastFromIntALTERA, true, true, IR(730, 8), IR(50181, 32), IR(195, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatCastToIntALTERA, true, true, IR(730, 8), IR(50244, 30), IR(196, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatAddALTERA, true, true, IR(738, 10), IR(50303, 24), IR(197, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatSubALTERA, true, true, IR(738, 10), IR(50350, 24), IR(198, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatMulALTERA, true, true, IR(738, 10), IR(50397, 24), IR(199, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatDivALTERA, true, true, IR(738, 10), IR(50444, 24), IR(200, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatGTALTERA, true, true, IR(748, 6), IR(50491, 23), IR(201, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatGEALTERA, true, true, IR(748, 6), IR(50536, 23), IR(202, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatLTALTERA, true, true, IR(748, 6), IR(50581, 23), IR(203, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatLEALTERA, true, true, IR(748, 6), IR(50626, 23), IR(204, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatEQALTERA, true, true, IR(748, 6), IR(50671, 23), IR(205, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatRecipALTERA, true, true, IR(730, 8), IR(50716, 26), IR(206, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatRSqrtALTERA, true, true, IR(730, 8), IR(50767, 26), IR(207, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatCbrtALTERA, true, true, IR(730, 8), IR(50818, 25), IR(208, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatHypotALTERA, true, true, IR(738, 10), IR(50867, 26), IR(209, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatSqrtALTERA, true, true, IR(730, 8), IR(50918, 25), IR(210, 1), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatLogINTEL, true, true, IR(730, 8), IR(50967, 23), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatLog2INTEL, true, true, IR(730, 8), IR(50990, 24), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatLog10INTEL, true, true, IR(730, 8), IR(51014, 25), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatLog1pINTEL, true, true, IR(730, 8), IR(51039, 25), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatExpINTEL, true, true, IR(730, 8), IR(51064, 23), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatExp2INTEL, true, true, IR(730, 8), IR(51087, 24), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatExp10INTEL, true, true, IR(730, 8), IR(51111, 25), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatExpm1INTEL, true, true, IR(730, 8), IR(51136, 25), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatSinINTEL, true, true, IR(730, 8), IR(51161, 23), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatCosINTEL, true, true, IR(730, 8), IR(51184, 23), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatSinCosINTEL, true, true, IR(730, 8), IR(51207, 26), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatSinPiINTEL, true, true, IR(730, 8), IR(51233, 25), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatCosPiINTEL, true, true, IR(730, 8), IR(51258, 25), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatASinINTEL, true, true, IR(730, 8), IR(51283, 24), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatASinPiINTEL, true, true, IR(730, 8), IR(51307, 26), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatACosINTEL, true, true, IR(730, 8), IR(51333, 24), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatACosPiINTEL, true, true, IR(730, 8), IR(51357, 26), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatATanINTEL, true, true, IR(730, 8), IR(51383, 24), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatATanPiINTEL, true, true, IR(730, 8), IR(51407, 26), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatATan2INTEL, true, true, IR(738, 10), IR(51433, 25), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatPowINTEL, true, true, IR(738, 10), IR(51458, 23), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatPowRINTEL, true, true, IR(738, 10), IR(51481, 24), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatPowNINTEL, true, true, IR(738, 10), IR(51505, 24), IR(0, 0), IR(320, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpLoopControlINTEL, false, false, IR(18, 1), IR(51529, 17), IR(0, 0), IR(321, 1), IR(131, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpAliasDomainDeclINTEL, true, false, IR(68, 1), IR(51546, 21), IR(0, 0), IR(150, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpAliasScopeDeclINTEL, true, false, IR(87, 2), IR(51567, 20), IR(0, 0), IR(150, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpAliasScopeListDeclINTEL, true, false, IR(92, 2), IR(51587, 24), IR(0, 0), IR(150, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpFixedSqrtALTERA, true, true, IR(730, 8), IR(51611, 16), IR(211, 1), IR(214, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedRecipALTERA, true, true, IR(730, 8), IR(51642, 17), IR(212, 1), IR(214, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedRsqrtALTERA, true, true, IR(730, 8), IR(51675, 17), IR(213, 1), IR(214, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedSinALTERA, true, true, IR(730, 8), IR(51708, 15), IR(214, 1), IR(214, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedCosALTERA, true, true, IR(730, 8), IR(51737, 15), IR(215, 1), IR(214, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedSinCosALTERA, true, true, IR(730, 8), IR(51766, 18), IR(216, 1), IR(214, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedSinPiALTERA, true, true, IR(730, 8), IR(51801, 17), IR(217, 1), IR(214, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedCosPiALTERA, true, true, IR(730, 8), IR(51834, 17), IR(218, 1), IR(214, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedSinCosPiALTERA, true, true, IR(730, 8), IR(51867, 20), IR(219, 1), IR(214, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedLogALTERA, true, true, IR(730, 8), IR(51906, 15), IR(220, 1), IR(214, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedExpALTERA, true, true, IR(730, 8), IR(51935, 15), IR(221, 1), IR(214, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpPtrCastToCrossWorkgroupALTERA, true, true, IR(160, 3), IR(51964, 30), IR(222, 1), IR(225, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpCrossWorkgroupCastToPtrALTERA, true, true, IR(160, 3), IR(52023, 30), IR(223, 1), IR(225, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpReadPipeBlockingALTERA, false, false, IR(296, 4), IR(52082, 23), IR(224, 1), IR(322, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpWritePipeBlockingALTERA, false, false, IR(296, 4), IR(52127, 24), IR(225, 1), IR(322, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFPGARegALTERA, true, true, IR(160, 3), IR(15932, 14), IR(66, 1), IR(323, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpRayQueryGetRayTMinKHR, true, true, IR(160, 3), IR(52174, 22), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetRayFlagsKHR, true, true, IR(160, 3), IR(52196, 23), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionTKHR, true, true, IR(172, 4), IR(52219, 28), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionInstanceCustomIndexKHR, true, true, IR(172, 4), IR(52247, 46), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionInstanceIdKHR, true, true, IR(172, 4), IR(52293, 37), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionInstanceShaderBindingTableRecordOffsetKHR, true, true, IR(172, 4), IR(52330, 65), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionGeometryIndexKHR, true, true, IR(172, 4), IR(52395, 40), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionPrimitiveIndexKHR, true, true, IR(172, 4), IR(52435, 41), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionBarycentricsKHR, true, true, IR(172, 4), IR(52476, 39), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionFrontFaceKHR, true, true, IR(172, 4), IR(52515, 36), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionCandidateAABBOpaqueKHR, true, true, IR(160, 3), IR(52551, 46), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionObjectRayDirectionKHR, true, true, IR(172, 4), IR(52597, 45), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionObjectRayOriginKHR, true, true, IR(172, 4), IR(52642, 42), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetWorldRayDirectionKHR, true, true, IR(160, 3), IR(52684, 32), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetWorldRayOriginKHR, true, true, IR(160, 3), IR(52716, 29), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionObjectToWorldKHR, true, true, IR(172, 4), IR(52745, 40), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionWorldToObjectKHR, true, true, IR(172, 4), IR(52785, 40), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpAtomicFAddEXT, true, true, IR(235, 6), IR(52825, 14), IR(0, 0), IR(324, 4), IR(168, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpTypeBufferSurfaceINTEL, true, false, IR(100, 2), IR(52839, 23), IR(0, 0), IR(142, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeStructContinuedINTEL, false, false, IR(754, 1), IR(52862, 25), IR(0, 0), IR(328, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpConstantCompositeContinuedINTEL, false, false, IR(754, 1), IR(52887, 32), IR(0, 0), IR(328, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantCompositeContinuedINTEL, false, false, IR(754, 1), IR(52919, 36), IR(0, 0), IR(328, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpCompositeConstructContinuedINTEL, false, false, IR(754, 1), IR(52955, 33), IR(0, 0), IR(328, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpConvertFToBF16INTEL, true, true, IR(160, 3), IR(52988, 20), IR(0, 0), IR(329, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertBF16ToFINTEL, true, true, IR(160, 3), IR(53008, 20), IR(0, 0), IR(329, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpControlBarrierArriveEXT, false, false, IR(221, 3), IR(53028, 24), IR(226, 1), IR(330, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kBarrier},
  {spv::Op::OpControlBarrierWaitEXT, false, false, IR(221, 3), IR(53078, 22), IR(227, 1), IR(330, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kBarrier},
  {spv::Op::OpArithmeticFenceEXT, true, true, IR(160, 3), IR(16443, 19), IR(0, 0), IR(331, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpTaskSequenceCreateALTERA, true, true, IR(755, 7), IR(53124, 25), IR(228, 1), IR(332, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTaskSequenceAsyncALTERA, false, false, IR(168, 2), IR(53173, 24), IR(229, 1), IR(332, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTaskSequenceGetALTERA, true, true, IR(160, 3), IR(53220, 22), IR(230, 1), IR(332, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTaskSequenceReleaseALTERA, false, false, IR(10, 1), IR(53263, 26), IR(231, 1), IR(332, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeTaskSequenceALTERA, true, false, IR(68, 1), IR(53314, 23), IR(232, 1), IR(332, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupBitcastShuffleINTEL, true, true, IR(160, 3), IR(16809, 28), IR(0, 0), IR(333, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpStochasticRoundFToFINTEL, true, true, IR(762, 5), IR(53359, 25), IR(0, 0), IR(334, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpClampStochasticRoundFToSINTEL, true, true, IR(762, 5), IR(53384, 30), IR(0, 0), IR(335, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpSubgroupBlockPrefetchINTEL, false, false, IR(139, 3), IR(53414, 27), IR(0, 0), IR(336, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroup2DBlockLoadINTEL, false, false, IR(767, 10), IR(53441, 25), IR(0, 0), IR(115, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroup2DBlockLoadTransformINTEL, false, false, IR(767, 10), IR(53466, 34), IR(0, 0), IR(337, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroup2DBlockLoadTransposeINTEL, false, false, IR(767, 10), IR(53500, 34), IR(0, 0), IR(338, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroup2DBlockPrefetchINTEL, false, false, IR(777, 9), IR(53534, 29), IR(0, 0), IR(115, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroup2DBlockStoreINTEL, false, false, IR(767, 10), IR(53563, 26), IR(0, 0), IR(115, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupMatrixMultiplyAccumulateINTEL, true, true, IR(786, 7), IR(17094, 38), IR(0, 0), IR(339, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpBitwiseFunctionINTEL, true, true, IR(215, 6), IR(53651, 21), IR(0, 0), IR(340, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpUntypedVariableLengthArrayINTEL, true, true, IR(172, 4), IR(17160, 32), IR(0, 0), IR(341, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpConditionalExtensionINTEL, false, false, IR(45, 2), IR(53672, 26), IR(0, 0), IR(118, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kExtension},
  {spv::Op::OpConditionalEntryPointINTEL, false, false, IR(793, 5), IR(53698, 27), IR(0, 0), IR(118, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpConditionalCapabilityINTEL, false, false, IR(798, 2), IR(53725, 27), IR(0, 0), IR(118, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpSpecConstantTargetINTEL, true, true, IR(800, 4), IR(53752, 24), IR(0, 0), IR(342, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantArchitectureINTEL, true, true, IR(804, 6), IR(53776, 30), IR(0, 0), IR(342, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantCapabilitiesINTEL, true, true, IR(810, 3), IR(53843, 30), IR(0, 0), IR(342, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConditionalCopyObjectINTEL, true, true, IR(107, 3), IR(53873, 27), IR(0, 0), IR(118, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpPredicatedLoadINTEL, true, true, IR(648, 6), IR(53900, 20), IR(0, 0), IR(343, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpPredicatedStoreINTEL, false, false, IR(601, 4), IR(53920, 21), IR(0, 0), IR(343, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpPauseINTEL, false, false, IR(10, 1), IR(17404, 11), IR(0, 0), IR(344, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpGroupIMulKHR, true, true, IR(283, 5), IR(53941, 13), IR(0, 0), IR(345, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFMulKHR, true, true, IR(283, 5), IR(53954, 13), IR(0, 0), IR(345, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupBitwiseAndKHR, true, true, IR(283, 5), IR(53967, 19), IR(0, 0), IR(345, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupBitwiseOrKHR, true, true, IR(283, 5), IR(53986, 18), IR(0, 0), IR(345, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupBitwiseXorKHR, true, true, IR(283, 5), IR(54004, 19), IR(0, 0), IR(345, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupLogicalAndKHR, true, true, IR(283, 5), IR(54023, 19), IR(0, 0), IR(345, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupLogicalOrKHR, true, true, IR(283, 5), IR(54042, 18), IR(0, 0), IR(345, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupLogicalXorKHR, true, true, IR(283, 5), IR(54060, 19), IR(0, 0), IR(345, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpClampConvertFToSINTEL, true, true, IR(160, 3), IR(54079, 22), IR(0, 0), IR(335, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpRoundFToTF32INTEL, true, true, IR(160, 3), IR(54101, 18), IR(0, 0), IR(346, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpMaskedGatherINTEL, true, true, IR(813, 6), IR(54119, 18), IR(0, 0), IR(347, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpMaskedScatterINTEL, false, false, IR(819, 4), IR(54137, 19), IR(0, 0), IR(347, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpConvertHandleToImageINTEL, true, true, IR(160, 3), IR(54156, 26), IR(0, 0), IR(348, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpConvertHandleToSamplerINTEL, true, true, IR(160, 3), IR(54182, 28), IR(0, 0), IR(348, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpConvertHandleToSampledImageINTEL, true, true, IR(160, 3), IR(54210, 33), IR(0, 0), IR(348, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpFDot2MixAcc32VALVE, true, true, IR(130, 5), IR(54243, 19), IR(0, 0), IR(349, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpFDot2MixAcc16VALVE, true, true, IR(130, 5), IR(54262, 19), IR(0, 0), IR(351, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpFDot4MixAcc32VALVE, true, true, IR(130, 5), IR(54281, 19), IR(0, 0), IR(353, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
}};

// Opcode strings (without the 'Op' prefix) and opcode values, ordered by name.
// The fields in order are:
//   name, either the primary name or an alias, indexing into kStrings
//   index into kInstructionDesc
static const std::array<NameIndex, 951> kInstructionNames{{
  {IR(12203, 9), 443}, // 0 AbortKHR
  {IR(44478, 13), 615}, // 1 AbsISubINTEL
  {IR(44491, 13), 616}, // 2 AbsUSubINTEL
  {IR(32538, 12), 58}, // 3 AccessChain
  {IR(51546, 21), 801}, // 4 AliasDomainDeclINTEL
  {IR(51567, 20), 802}, // 5 AliasScopeDeclINTEL
  {IR(51587, 24), 803}, // 6 AliasScopeListDeclINTEL
  {IR(33835, 4), 143}, // 7 All
  {IR(39301, 25), 431}, // 8 AllocateNodePayloadsAMDX
  {IR(33831, 4), 142}, // 9 Any
  {IR(51333, 24), 792}, // 10 ArbitraryFloatACosINTEL
  {IR(51357, 26), 793}, // 11 ArbitraryFloatACosPiINTEL
  {IR(51283, 24), 790}, // 12 ArbitraryFloatASinINTEL
  {IR(51307, 26), 791}, // 13 ArbitraryFloatASinPiINTEL
  {IR(51433, 25), 796}, // 14 ArbitraryFloatATan2INTEL
  {IR(51383, 24), 794}, // 15 ArbitraryFloatATanINTEL
  {IR(51407, 26), 795}, // 16 ArbitraryFloatATanPiINTEL
  {IR(50303, 24), 763}, // 17 ArbitraryFloatAddALTERA
  {IR(50327, 23), 763}, // 18 ArbitraryFloatAddINTEL
  {IR(50132, 25), 760}, // 19 ArbitraryFloatCastALTERA
  {IR(50181, 32), 761}, // 20 ArbitraryFloatCastFromIntALTERA
  {IR(50213, 31), 761}, // 21 ArbitraryFloatCastFromIntINTEL
  {IR(50157, 24), 760}, // 22 ArbitraryFloatCastINTEL
  {IR(50244, 30), 762}, // 23 ArbitraryFloatCastToIntALTERA
  {IR(50274, 29), 762}, // 24 ArbitraryFloatCastToIntINTEL
  {IR(50818, 25), 774}, // 25 ArbitraryFloatCbrtALTERA
  {IR(50843, 24), 774}, // 26 ArbitraryFloatCbrtINTEL
  {IR(51184, 23), 786}, // 27 ArbitraryFloatCosINTEL
  {IR(51258, 25), 789}, // 28 ArbitraryFloatCosPiINTEL
  {IR(50444, 24), 766}, // 29 ArbitraryFloatDivALTERA
  {IR(50468, 23), 766}, // 30 ArbitraryFloatDivINTEL
  {IR(50671, 23), 771}, // 31 ArbitraryFloatEQALTERA
  {IR(50694, 22), 771}, // 32 ArbitraryFloatEQINTEL
  {IR(51111, 25), 783}, // 33 ArbitraryFloatExp10INTEL
  {IR(51087, 24), 782}, // 34 ArbitraryFloatExp2INTEL
  {IR(51064, 23), 781}, // 35 ArbitraryFloatExpINTEL
  {IR(51136, 25), 784}, // 36 ArbitraryFloatExpm1INTEL
  {IR(50536, 23), 768}, // 37 ArbitraryFloatGEALTERA
  {IR(50559, 22), 768}, // 38 ArbitraryFloatGEINTEL
  {IR(50491, 23), 767}, // 39 ArbitraryFloatGTALTERA
  {IR(50514, 22), 767}, // 40 ArbitraryFloatGTINTEL
  {IR(50867, 26), 775}, // 41 ArbitraryFloatHypotALTERA
  {IR(50893, 25), 775}, // 42 ArbitraryFloatHypotINTEL
  {IR(50626, 23), 770}, // 43 ArbitraryFloatLEALTERA
  {IR(50649, 22), 770}, // 44 ArbitraryFloatLEINTEL
  {IR(50581, 23), 769}, // 45 ArbitraryFloatLTALTERA
  {IR(50604, 22), 769}, // 46 ArbitraryFloatLTINTEL
  {IR(51014, 25), 779}, // 47 ArbitraryFloatLog10INTEL
  {IR(51039, 25), 780}, // 48 ArbitraryFloatLog1pINTEL
  {IR(50990, 24), 778}, // 49 ArbitraryFloatLog2INTEL
  {IR(50967, 23), 777}, // 50 ArbitraryFloatLogINTEL
  {IR(50397, 24), 765}, // 51 ArbitraryFloatMulALTERA
  {IR(50421, 23), 765}, // 52 ArbitraryFloatMulINTEL
  {IR(51458, 23), 797}, // 53 ArbitraryFloatPowINTEL
  {IR(51505, 24), 799}, // 54 ArbitraryFloatPowNINTEL
  {IR(51481, 24), 798}, // 55 ArbitraryFloatPowRINTEL
  {IR(50767, 26), 773}, // 56 ArbitraryFloatRSqrtALTERA
  {IR(50793, 25), 773}, // 57 ArbitraryFloatRSqrtINTEL
  {IR(50716, 26), 772}, // 58 ArbitraryFloatRecipALTERA
  {IR(50742, 25), 772}, // 59 ArbitraryFloatRecipINTEL
  {IR(51207, 26), 787}, // 60 ArbitraryFloatSinCosINTEL
  {IR(50075, 29), 759}, // 61 ArbitraryFloatSinCosPiALTERA
  {IR(50104, 28), 759}, // 62 ArbitraryFloatSinCosPiINTEL
  {IR(51161, 23), 785}, // 63 ArbitraryFloatSinINTEL
  {IR(51233, 25), 788}, // 64 ArbitraryFloatSinPiINTEL
  {IR(50918, 25), 776}, // 65 ArbitraryFloatSqrtALTERA
  {IR(50943, 24), 776}, // 66 ArbitraryFloatSqrtINTEL
  {IR(50350, 24), 764}, // 67 ArbitraryFloatSubALTERA
  {IR(50374, 23), 764}, // 68 ArbitraryFloatSubINTEL
  {IR(16443, 19), 847}, // 69 ArithmeticFenceEXT
  {IR(32585, 12), 61}, // 70 ArrayLength
  {IR(44725, 13), 631}, // 71 AsmCallINTEL
  {IR(14736, 9), 630}, // 72 AsmINTEL
  {IR(44710, 15), 629}, // 73 AsmTargetINTEL
  {IR(44766, 14), 634}, // 74 AssumeTrueKHR
  {IR(34857, 10), 220}, // 75 AtomicAnd
  {IR(34709, 22), 210}, // 76 AtomicCompareExchange
  {IR(34731, 26), 211}, // 77 AtomicCompareExchangeWeak
  {IR(34694, 15), 209}, // 78 AtomicExchange
  {IR(52825, 14), 837}, // 79 AtomicFAddEXT
  {IR(44752, 14), 633}, // 80 AtomicFMaxEXT
  {IR(44738, 14), 632}, // 81 AtomicFMinEXT
  {IR(36242, 16), 292}, // 82 AtomicFlagClear
  {IR(36221, 21), 291}, // 83 AtomicFlagTestAndSet
  {IR(34791, 11), 214}, // 84 AtomicIAdd
  {IR(34774, 17), 213}, // 85 AtomicIDecrement
  {IR(34757, 17), 212}, // 86 AtomicIIncrement
  {IR(34802, 11), 215}, // 87 AtomicISub
  {IR(34671, 11), 207}, // 88 AtomicLoad
  {IR(34867, 9), 221}, // 89 AtomicOr
  {IR(34835, 11), 218}, // 90 AtomicSMax
  {IR(34813, 11), 216}, // 91 AtomicSMin
  {IR(34682, 12), 208}, // 92 AtomicStore
  {IR(34846, 11), 219}, // 93 AtomicUMax
  {IR(34824, 11), 217}, // 94 AtomicUMin
  {IR(34876, 10), 222}, // 95 AtomicXor
  {IR(11840, 19), 413}, // 96 BFloat16MulAddQCOM
  {IR(42914, 28), 561}, // 97 BeginInvocationInterlockEXT
  {IR(38768, 17), 408}, // 98 BitCastArrayQCOM
  {IR(34455, 9), 191}, // 99 BitCount
  {IR(34395, 15), 187}, // 100 BitFieldInsert
  {IR(34410, 17), 188}, // 101 BitFieldSExtract
  {IR(34427, 17), 189}, // 102 BitFieldUExtract
  {IR(34444, 11), 190}, // 103 BitReverse
  {IR(33583, 8), 114}, // 104 Bitcast
  {IR(11067, 18), 358}, // 105 BitcastExtractEXT
  {IR(34380, 11), 185}, // 106 BitwiseAnd
  {IR(53651, 21), 863}, // 107 BitwiseFunctionINTEL
  {IR(34359, 10), 183}, // 108 BitwiseOr
  {IR(34369, 11), 184}, // 109 BitwiseXor
  {IR(34986, 7), 227}, // 110 Branch
  {IR(34993, 18), 228}, // 111 BranchConditional
  {IR(39562, 17), 442}, // 112 BufferPointerEXT
  {IR(35854, 13), 277}, // 113 BuildNDRange
  {IR(31599, 11), 15}, // 114 Capability
  {IR(35812, 26), 275}, // 115 CaptureEventProfilingInfo
  {IR(54079, 22), 883}, // 116 ClampConvertFToSINTEL
  {IR(53384, 30), 855}, // 117 ClampStochasticRoundFToSINTEL
  {IR(37318, 23), 344}, // 118 ColorAttachmentReadEXT
  {IR(35404, 15), 255}, // 119 CommitReadPipe
  {IR(35419, 16), 256}, // 120 CommitWritePipe
  {IR(32845, 19), 72}, // 121 CompositeConstruct
  {IR(52955, 33), 842}, // 122 CompositeConstructContinuedINTEL
  {IR(38972, 30), 416}, // 123 CompositeConstructCoopMatQCOM
  {IR(38476, 31), 396}, // 124 CompositeConstructReplicateEXT
  {IR(32864, 17), 73}, // 125 CompositeExtract
  {IR(39002, 28), 417}, // 126 CompositeExtractCoopMatQCOM
  {IR(32881, 16), 74}, // 127 CompositeInsert
  {IR(53725, 27), 867}, // 128 ConditionalCapabilityINTEL
  {IR(53873, 27), 871}, // 129 ConditionalCopyObjectINTEL
  {IR(53698, 27), 866}, // 130 ConditionalEntryPointINTEL
  {IR(53672, 26), 865}, // 131 ConditionalExtensionINTEL
  {IR(19072, 9), 39}, // 132 Constant
  {IR(32105, 18), 40}, // 133 ConstantComposite
  {IR(52887, 32), 840}, // 134 ConstantCompositeContinuedINTEL
  {IR(38412, 30), 394}, // 135 ConstantCompositeReplicateEXT
  {IR(12212, 16), 447}, // 136 ConstantDataKHR
  {IR(32053, 14), 38}, // 137 ConstantFalse
  {IR(44656, 29), 627}, // 138 ConstantFunctionPointerINTEL
  {IR(32217, 13), 42}, // 139 ConstantNull
  {IR(36297, 20), 296}, // 140 ConstantPipeStorage
  {IR(32201, 16), 41}, // 141 ConstantSampler
  {IR(39627, 18), 446}, // 142 ConstantSizeOfEXT
  {IR(39454, 19), 437}, // 143 ConstantStringAMDX
  {IR(32040, 13), 37}, // 144 ConstantTrue
  {IR(34642, 15), 205}, // 145 ControlBarrier
  {IR(53028, 24), 845}, // 146 ControlBarrierArriveEXT
  {IR(53052, 26), 845}, // 147 ControlBarrierArriveINTEL
  {IR(53078, 22), 846}, // 148 ControlBarrierWaitEXT
  {IR(53100, 24), 846}, // 149 ControlBarrierWaitINTEL
  {IR(53008, 20), 844}, // 150 ConvertBF16ToFINTEL
  {IR(52988, 20), 843}, // 151 ConvertFToBF16INTEL
  {IR(33389, 12), 100}, // 152 ConvertFToS
  {IR(33377, 12), 99}, // 153 ConvertFToU
  {IR(54156, 26), 887}, // 154 ConvertHandleToImageINTEL
  {IR(54210, 33), 889}, // 155 ConvertHandleToSampledImageINTEL
  {IR(54182, 28), 888}, // 156 ConvertHandleToSamplerINTEL
  {IR(43623, 18), 584}, // 157 ConvertImageToUNV
  {IR(33466, 14), 107}, // 158 ConvertPtrToU
  {IR(33401, 12), 101}, // 159 ConvertSToF
  {IR(43686, 25), 587}, // 160 ConvertSampledImageToUNV
  {IR(43641, 20), 585}, // 161 ConvertSamplerToUNV
  {IR(37990, 35), 380}, // 162 ConvertUToAccelerationStructureKHR
  {IR(33413, 12), 102}, // 163 ConvertUToF
  {IR(43585, 18), 582}, // 164 ConvertUToImageNV
  {IR(33510, 14), 110}, // 165 ConvertUToPtr
  {IR(43661, 25), 586}, // 166 ConvertUToSampledImageNV
  {IR(43603, 20), 583}, // 167 ConvertUToSamplerNV
  {IR(41149, 27), 499}, // 168 CooperativeMatrixConvertNV
  {IR(41118, 31), 499}, // 169 CooperativeMatrixConvertUseEXT
  {IR(14433, 34), 560}, // 170 CooperativeMatrixGetCoordinateEXT
  {IR(38385, 27), 393}, // 171 CooperativeMatrixLengthKHR
  {IR(42888, 26), 559}, // 172 CooperativeMatrixLengthNV
  {IR(38253, 25), 390}, // 173 CooperativeMatrixLoadKHR
  {IR(42813, 24), 556}, // 174 CooperativeMatrixLoadNV
  {IR(43139, 30), 564}, // 175 CooperativeMatrixLoadTensorNV
  {IR(38358, 27), 392}, // 176 CooperativeMatrixMulAddKHR
  {IR(42862, 26), 558}, // 177 CooperativeMatrixMulAddNV
  {IR(43200, 33), 566}, // 178 CooperativeMatrixPerElementOpEXT
  {IR(43233, 32), 566}, // 179 CooperativeMatrixPerElementOpNV
  {IR(43011, 27), 563}, // 180 CooperativeMatrixReduceEXT
  {IR(43038, 26), 563}, // 181 CooperativeMatrixReduceNV
  {IR(38278, 26), 391}, // 182 CooperativeMatrixStoreKHR
  {IR(42837, 25), 557}, // 183 CooperativeMatrixStoreNV
  {IR(43169, 31), 565}, // 184 CooperativeMatrixStoreTensorNV
  {IR(43556, 29), 581}, // 185 CooperativeMatrixTransposeNV
  {IR(41372, 24), 506}, // 186 CooperativeVectorLoadNV
  {IR(41086, 32), 498}, // 187 CooperativeVectorMatrixMulAddNV
  {IR(40976, 29), 495}, // 188 CooperativeVectorMatrixMulNV
  {IR(41005, 42), 496}, // 189 CooperativeVectorOuterProductAccumulateNV
  {IR(41047, 39), 497}, // 190 CooperativeVectorReduceSumAccumulateNV
  {IR(41396, 25), 507}, // 191 CooperativeVectorStoreNV
  {IR(37277, 12), 340}, // 192 CopyLogical
  {IR(32511, 11), 56}, // 193 CopyMemory
  {IR(32522, 16), 57}, // 194 CopyMemorySized
  {IR(32897, 11), 75}, // 195 CopyObject
  {IR(36317, 26), 297}, // 196 CreatePipeFromPipeStorage
  {IR(43301, 21), 569}, // 197 CreateTensorLayoutNV
  {IR(43421, 19), 574}, // 198 CreateTensorViewNV
  {IR(35764, 16), 272}, // 199 CreateUserEvent
  {IR(52023, 30), 816}, // 200 CrossWorkgroupCastToPtrALTERA
  {IR(52053, 29), 816}, // 201 CrossWorkgroupCastToPtrINTEL
  {IR(34464, 5), 192}, // 202 DPdx
  {IR(34510, 11), 198}, // 203 DPdxCoarse
  {IR(34481, 9), 195}, // 204 DPdxFine
  {IR(34469, 5), 193}, // 205 DPdy
  {IR(34521, 11), 199}, // 206 DPdyCoarse
  {IR(34490, 9), 196}, // 207 DPdyFine
  {IR(32671, 9), 64}, // 208 Decorate
  {IR(36494, 11), 305}, // 209 DecorateId
  {IR(44790, 15), 636}, // 210 DecorateString
  {IR(44805, 21), 636}, // 211 DecorateStringGOOGLE
  {IR(32695, 16), 66}, // 212 DecorationGroup
  {IR(13787, 25), 577}, // 213 DemoteToHelperInvocation
  {IR(13812, 28), 577}, // 214 DemoteToHelperInvocationEXT
  {IR(37341, 23), 345}, // 215 DepthAttachmentReadEXT
  {IR(33780, 4), 137}, // 216 Dot
  {IR(41176, 17), 500}, // 217 EmitMeshTasksEXT
  {IR(34569, 17), 203}, // 218 EmitStreamVertex
  {IR(34545, 11), 201}, // 219 EmitVertex
  {IR(42942, 26), 562}, // 220 EndInvocationInterlockEXT
  {IR(34556, 13), 202}, // 221 EndPrimitive
  {IR(34586, 19), 204}, // 222 EndStreamPrimitive
  {IR(35600, 14), 265}, // 223 EnqueueKernel
  {IR(35586, 14), 264}, // 224 EnqueueMarker
  {IR(39326, 24), 432}, // 225 EnqueueNodePayloadsAMDX
  {IR(31514, 11), 13}, // 226 EntryPoint
  {IR(37971, 19), 379}, // 227 ExecuteCallableKHR
  {IR(42524, 18), 546}, // 228 ExecuteCallableNV
  {IR(31557, 14), 14}, // 229 ExecutionMode
  {IR(36478, 16), 304}, // 230 ExecutionModeId
  {IR(44780, 10), 635}, // 231 ExpectKHR
  {IR(31368, 8), 11}, // 232 ExtInst
  {IR(31308, 14), 10}, // 233 ExtInstImport
  {IR(37908, 26), 376}, // 234 ExtInstWithForwardRefsKHR
  {IR(31298, 10), 9}, // 235 Extension
  {IR(39030, 20), 418}, // 236 ExtractSubArrayQCOM
  {IR(33612, 5), 118}, // 237 FAdd
  {IR(33443, 9), 105}, // 238 FConvert
  {IR(33647, 5), 125}, // 239 FDiv
  {IR(54262, 19), 891}, // 240 FDot2MixAcc16VALVE
  {IR(54243, 19), 890}, // 241 FDot2MixAcc32VALVE
  {IR(54281, 19), 892}, // 242 FDot4MixAcc32VALVE
  {IR(33672, 5), 130}, // 243 FMod
  {IR(33632, 5), 122}, // 244 FMul
  {IR(33599, 8), 116}, // 245 FNegate
  {IR(34109, 10), 168}, // 246 FOrdEqual
  {IR(34187, 16), 174}, // 247 FOrdGreaterThan
  {IR(34259, 21), 178}, // 248 FOrdGreaterThanEqual
  {IR(34159, 13), 172}, // 249 FOrdLessThan
  {IR(34221, 18), 176}, // 250 FOrdLessThanEqual
  {IR(34131, 13), 170}, // 251 FOrdNotEqual
  {IR(15932, 14), 819}, // 252 FPGARegALTERA
  {IR(15946, 13), 819}, // 253 FPGARegINTEL
  {IR(33667, 5), 129}, // 254 FRem
  {IR(33622, 5), 120}, // 255 FSub
  {IR(34119, 12), 169}, // 256 FUnordEqual
  {IR(34203, 18), 175}, // 257 FUnordGreaterThan
  {IR(34280, 23), 179}, // 258 FUnordGreaterThanEqual
  {IR(34172, 15), 173}, // 259 FUnordLessThan
  {IR(34239, 20), 177}, // 260 FUnordLessThanEqual
  {IR(34144, 15), 171}, // 261 FUnordNotEqual
  {IR(41334, 38), 505}, // 262 FetchMicroTriangleVertexBarycentricNV
  {IR(41299, 35), 504}, // 263 FetchMicroTriangleVertexPositionNV
  {IR(39375, 29), 434}, // 264 FinishWritingNodePayloadAMDX
  {IR(51737, 15), 808}, // 265 FixedCosALTERA
  {IR(51752, 14), 808}, // 266 FixedCosINTEL
  {IR(51834, 17), 811}, // 267 FixedCosPiALTERA
  {IR(51851, 16), 811}, // 268 FixedCosPiINTEL
  {IR(51935, 15), 814}, // 269 FixedExpALTERA
  {IR(51950, 14), 814}, // 270 FixedExpINTEL
  {IR(51906, 15), 813}, // 271 FixedLogALTERA
  {IR(51921, 14), 813}, // 272 FixedLogINTEL
  {IR(51642, 17), 805}, // 273 FixedRecipALTERA
  {IR(51659, 16), 805}, // 274 FixedRecipINTEL
  {IR(51675, 17), 806}, // 275 FixedRsqrtALTERA
  {IR(51692, 16), 806}, // 276 FixedRsqrtINTEL
  {IR(51708, 15), 807}, // 277 FixedSinALTERA
  {IR(51766, 18), 809}, // 278 FixedSinCosALTERA
  {IR(51784, 17), 809}, // 279 FixedSinCosINTEL
  {IR(51867, 20), 812}, // 280 FixedSinCosPiALTERA
  {IR(51887, 19), 812}, // 281 FixedSinCosPiINTEL
  {IR(51723, 14), 807}, // 282 FixedSinINTEL
  {IR(51801, 17), 810}, // 283 FixedSinPiALTERA
  {IR(51818, 16), 810}, // 284 FixedSinPiINTEL
  {IR(51611, 16), 804}, // 285 FixedSqrtALTERA
  {IR(51627, 15), 804}, // 286 FixedSqrtINTEL
  {IR(37825, 7), 370}, // 287 FmaKHR
  {IR(39271, 17), 429}, // 288 FragmentFetchAMD
  {IR(39250, 21), 428}, // 289 FragmentMaskFetchAMD
  {IR(39675, 10), 450}, // 290 FreezeKHR
  {IR(30347, 9), 48}, // 291 Function
  {IR(32420, 13), 51}, // 292 FunctionCall
  {IR(32408, 12), 50}, // 293 FunctionEnd
  {IR(32390, 18), 49}, // 294 FunctionParameter
  {IR(44685, 25), 628}, // 295 FunctionPointerCallINTEL
  {IR(34474, 7), 194}, // 296 Fwidth
  {IR(34532, 13), 200}, // 297 FwidthCoarse
  {IR(34499, 11), 197}, // 298 FwidthFine
  {IR(33541, 17), 112}, // 299 GenericCastToPtr
  {IR(33558, 25), 113}, // 300 GenericCastToPtrExplicit
  {IR(32597, 23), 62}, // 301 GenericPtrMemSemantics
  {IR(35838, 16), 276}, // 302 GetDefaultQueue
  {IR(39685, 34), 451}, // 303 GetInstanceCustomIndexAtLevelAMDX
  {IR(39719, 25), 452}, // 304 GetInstanceIdAtLevelAMDX
  {IR(36343, 35), 298}, // 305 GetKernelLocalSizeForSubgroupCount
  {IR(36378, 25), 299}, // 306 GetKernelMaxNumSubgroups
  {IR(35644, 32), 267}, // 307 GetKernelNDrangeMaxSubGroupSize
  {IR(35614, 30), 266}, // 308 GetKernelNDrangeSubGroupCount
  {IR(35699, 40), 269}, // 309 GetKernelPreferredWorkGroupSizeMultiple
  {IR(35676, 23), 268}, // 310 GetKernelWorkGroupSize
  {IR(35470, 18), 259}, // 311 GetMaxPipePackets
  {IR(35452, 18), 258}, // 312 GetNumPipePackets
  {IR(39744, 28), 453}, // 313 GetObjectToWorldAtLevelAMDX
  {IR(39772, 28), 454}, // 314 GetWorldToObjectAtLevelAMDX
  {IR(10920, 9), 353}, // 315 GraphARM
  {IR(37493, 17), 351}, // 316 GraphConstantARM
  {IR(37561, 12), 356}, // 317 GraphEndARM
  {IR(37510, 19), 352}, // 318 GraphEntryPointARM
  {IR(37529, 14), 354}, // 319 GraphInputARM
  {IR(37543, 18), 355}, // 320 GraphSetOutputARM
  {IR(35157, 9), 238}, // 321 GroupAll
  {IR(35166, 9), 239}, // 322 GroupAny
  {IR(35126, 15), 236}, // 323 GroupAsyncCopy
  {IR(53967, 19), 877}, // 324 GroupBitwiseAndKHR
  {IR(53986, 18), 878}, // 325 GroupBitwiseOrKHR
  {IR(54004, 19), 879}, // 326 GroupBitwiseXorKHR
  {IR(35175, 15), 240}, // 327 GroupBroadcast
  {IR(35545, 20), 262}, // 328 GroupCommitReadPipe
  {IR(35565, 21), 263}, // 329 GroupCommitWritePipe
  {IR(32711, 14), 67}, // 330 GroupDecorate
  {IR(35233, 10), 242}, // 331 GroupFAdd
  {IR(39089, 23), 421}, // 332 GroupFAddNonUniformAMD
  {IR(35273, 10), 246}, // 333 GroupFMax
  {IR(39181, 23), 425}, // 334 GroupFMaxNonUniformAMD
  {IR(35243, 10), 243}, // 335 GroupFMin
  {IR(39112, 23), 422}, // 336 GroupFMinNonUniformAMD
  {IR(53954, 13), 876}, // 337 GroupFMulKHR
  {IR(35223, 10), 241}, // 338 GroupIAdd
  {IR(39066, 23), 420}, // 339 GroupIAddNonUniformAMD
  {IR(53941, 13), 875}, // 340 GroupIMulKHR
  {IR(54023, 19), 880}, // 341 GroupLogicalAndKHR
  {IR(54042, 18), 881}, // 342 GroupLogicalOrKHR
  {IR(54060, 19), 882}, // 343 GroupLogicalXorKHR
  {IR(32770, 20), 68}, // 344 GroupMemberDecorate
  {IR(36526, 19), 307}, // 345 GroupNonUniformAll
  {IR(36564, 24), 309}, // 346 GroupNonUniformAllEqual
  {IR(36545, 19), 308}, // 347 GroupNonUniformAny
  {IR(7347, 22), 312}, // 348 GroupNonUniformBallot
  {IR(36704, 30), 315}, // 349 GroupNonUniformBallotBitCount
  {IR(36672, 32), 314}, // 350 GroupNonUniformBallotBitExtract
  {IR(36734, 29), 316}, // 351 GroupNonUniformBallotFindLSB
  {IR(36763, 29), 317}, // 352 GroupNonUniformBallotFindMSB
  {IR(37070, 26), 332}, // 353 GroupNonUniformBitwiseAnd
  {IR(37096, 25), 333}, // 354 GroupNonUniformBitwiseOr
  {IR(37121, 26), 334}, // 355 GroupNonUniformBitwiseXor
  {IR(36588, 25), 310}, // 356 GroupNonUniformBroadcast
  {IR(36613, 30), 311}, // 357 GroupNonUniformBroadcastFirst
  {IR(36505, 21), 306}, // 358 GroupNonUniformElect
  {IR(36890, 20), 323}, // 359 GroupNonUniformFAdd
  {IR(37050, 20), 331}, // 360 GroupNonUniformFMax
  {IR(36990, 20), 328}, // 361 GroupNonUniformFMin
  {IR(36930, 20), 325}, // 362 GroupNonUniformFMul
  {IR(36870, 20), 322}, // 363 GroupNonUniformIAdd
  {IR(36910, 20), 324}, // 364 GroupNonUniformIMul
  {IR(36643, 29), 313}, // 365 GroupNonUniformInverseBallot
  {IR(37147, 26), 335}, // 366 GroupNonUniformLogicalAnd
  {IR(37173, 25), 336}, // 367 GroupNonUniformLogicalOr
  {IR(37198, 26), 337}, // 368 GroupNonUniformLogicalXor
  {IR(41211, 28), 502}, // 369 GroupNonUniformPartitionEXT
  {IR(41239, 27), 502}, // 370 GroupNonUniformPartitionNV
  {IR(39496, 26), 439}, // 371 GroupNonUniformQuadAllKHR
  {IR(39522, 26), 440}, // 372 GroupNonUniformQuadAnyKHR
  {IR(37224, 29), 338}, // 373 GroupNonUniformQuadBroadcast
  {IR(37253, 24), 339}, // 374 GroupNonUniformQuadSwap
  {IR(16171, 25), 374}, // 375 GroupNonUniformRotateKHR
  {IR(37010, 20), 329}, // 376 GroupNonUniformSMax
  {IR(36950, 20), 326}, // 377 GroupNonUniformSMin
  {IR(10629, 23), 318}, // 378 GroupNonUniformShuffle
  {IR(36843, 27), 321}, // 379 GroupNonUniformShuffleDown
  {IR(36818, 25), 320}, // 380 GroupNonUniformShuffleUp
  {IR(36792, 26), 319}, // 381 GroupNonUniformShuffleXor
  {IR(37030, 20), 330}, // 382 GroupNonUniformUMax
  {IR(36970, 20), 327}, // 383 GroupNonUniformUMin
  {IR(35488, 28), 260}, // 384 GroupReserveReadPipePackets
  {IR(35516, 29), 261}, // 385 GroupReserveWritePipePackets
  {IR(35293, 10), 248}, // 386 GroupSMax
  {IR(39227, 23), 427}, // 387 GroupSMaxNonUniformAMD
  {IR(35263, 10), 245}, // 388 GroupSMin
  {IR(39158, 23), 424}, // 389 GroupSMinNonUniformAMD
  {IR(35283, 10), 247}, // 390 GroupUMax
  {IR(39204, 23), 426}, // 391 GroupUMaxNonUniformAMD
  {IR(35253, 10), 244}, // 392 GroupUMin
  {IR(39135, 23), 423}, // 393 GroupUMinNonUniformAMD
  {IR(35141, 16), 237}, // 394 GroupWaitEvents
  {IR(41868, 26), 523}, // 395 HitObjectExecuteShaderEXT
  {IR(40471, 25), 475}, // 396 HitObjectExecuteShaderNV
  {IR(41921, 26), 525}, // 397 HitObjectGetAttributesEXT
  {IR(40522, 25), 477}, // 398 HitObjectGetAttributesNV
  {IR(42600, 24), 548}, // 399 HitObjectGetClusterIdNV
  {IR(41894, 27), 524}, // 400 HitObjectGetCurrentTimeEXT
  {IR(40496, 26), 476}, // 401 HitObjectGetCurrentTimeNV
  {IR(42000, 29), 528}, // 402 HitObjectGetGeometryIndexEXT
  {IR(40598, 28), 480}, // 403 HitObjectGetGeometryIndexNV
  {IR(41947, 23), 526}, // 404 HitObjectGetHitKindEXT
  {IR(40547, 22), 478}, // 405 HitObjectGetHitKindNV
  {IR(42055, 35), 530}, // 406 HitObjectGetInstanceCustomIndexEXT
  {IR(40651, 34), 482}, // 407 HitObjectGetInstanceCustomIndexNV
  {IR(42029, 26), 529}, // 408 HitObjectGetInstanceIdEXT
  {IR(40626, 25), 481}, // 409 HitObjectGetInstanceIdNV
  {IR(41501, 51), 511}, // 410 HitObjectGetIntersectionTriangleVertexPositionsEXT
  {IR(44052, 27), 597}, // 411 HitObjectGetLSSPositionsNV
  {IR(44079, 23), 598}, // 412 HitObjectGetLSSRadiiNV
  {IR(42121, 34), 532}, // 413 HitObjectGetObjectRayDirectionEXT
  {IR(40183, 33), 465}, // 414 HitObjectGetObjectRayDirectionNV
  {IR(42090, 31), 531}, // 415 HitObjectGetObjectRayOriginEXT
  {IR(40216, 30), 466}, // 416 HitObjectGetObjectRayOriginNV
  {IR(42218, 29), 535}, // 417 HitObjectGetObjectToWorldEXT
  {IR(40155, 28), 464}, // 418 HitObjectGetObjectToWorldNV
  {IR(41970, 30), 527}, // 419 HitObjectGetPrimitiveIndexEXT
  {IR(40569, 29), 479}, // 420 HitObjectGetPrimitiveIndexNV
  {IR(41552, 24), 512}, // 421 HitObjectGetRayFlagsEXT
  {IR(42276, 23), 537}, // 422 HitObjectGetRayTMaxEXT
  {IR(40746, 22), 485}, // 423 HitObjectGetRayTMaxNV
  {IR(42624, 23), 549}, // 424 HitObjectGetRayTMinEXT
  {IR(40768, 22), 486}, // 425 HitObjectGetRayTMinNV
  {IR(42647, 45), 550}, // 426 HitObjectGetShaderBindingTableRecordIndexEXT
  {IR(40311, 44), 469}, // 427 HitObjectGetShaderBindingTableRecordIndexNV
  {IR(42692, 40), 551}, // 428 HitObjectGetShaderRecordBufferHandleEXT
  {IR(40272, 39), 468}, // 429 HitObjectGetShaderRecordBufferHandleNV
  {IR(43996, 29), 595}, // 430 HitObjectGetSpherePositionNV
  {IR(44025, 27), 596}, // 431 HitObjectGetSphereRadiusNV
  {IR(42155, 33), 533}, // 432 HitObjectGetWorldRayDirectionEXT
  {IR(40685, 32), 483}, // 433 HitObjectGetWorldRayDirectionNV
  {IR(42188, 30), 534}, // 434 HitObjectGetWorldRayOriginEXT
  {IR(40717, 29), 484}, // 435 HitObjectGetWorldRayOriginNV
  {IR(42247, 29), 536}, // 436 HitObjectGetWorldToObjectEXT
  {IR(40127, 28), 463}, // 437 HitObjectGetWorldToObjectNV
  {IR(42732, 20), 552}, // 438 HitObjectIsEmptyEXT
  {IR(40790, 19), 487}, // 439 HitObjectIsEmptyNV
  {IR(42752, 18), 553}, // 440 HitObjectIsHitEXT
  {IR(40809, 17), 488}, // 441 HitObjectIsHitNV
  {IR(44125, 20), 600}, // 442 HitObjectIsLSSHitNV
  {IR(42770, 19), 554}, // 443 HitObjectIsMissEXT
  {IR(40826, 18), 489}, // 444 HitObjectIsMissNV
  {IR(44102, 23), 599}, // 445 HitObjectIsSphereHitNV
  {IR(41844, 24), 522}, // 446 HitObjectRecordEmptyEXT
  {IR(40355, 23), 470}, // 447 HitObjectRecordEmptyNV
  {IR(41421, 28), 508}, // 448 HitObjectRecordFromQueryEXT
  {IR(40036, 27), 460}, // 449 HitObjectRecordHitMotionNV
  {IR(40398, 21), 472}, // 450 HitObjectRecordHitNV
  {IR(40063, 36), 461}, // 451 HitObjectRecordHitWithIndexMotionNV
  {IR(40419, 30), 473}, // 452 HitObjectRecordHitWithIndexNV
  {IR(41449, 23), 509}, // 453 HitObjectRecordMissEXT
  {IR(41472, 29), 510}, // 454 HitObjectRecordMissMotionEXT
  {IR(40099, 28), 462}, // 455 HitObjectRecordMissMotionNV
  {IR(40449, 22), 474}, // 456 HitObjectRecordMissNV
  {IR(41621, 33), 514}, // 457 HitObjectReorderExecuteShaderEXT
  {IR(41576, 45), 513}, // 458 HitObjectSetShaderBindingTableRecordIndexEXT
  {IR(41686, 38), 516}, // 459 HitObjectTraceMotionReorderExecuteEXT
  {IR(41796, 21), 520}, // 460 HitObjectTraceRayEXT
  {IR(41817, 27), 521}, // 461 HitObjectTraceRayMotionEXT
  {IR(40246, 26), 467}, // 462 HitObjectTraceRayMotionNV
  {IR(40378, 20), 471}, // 463 HitObjectTraceRayNV
  {IR(41654, 32), 515}, // 464 HitObjectTraceReorderExecuteEXT
  {IR(33607, 5), 117}, // 465 IAdd
  {IR(33784, 10), 138}, // 466 IAddCarry
  {IR(44504, 13), 617}, // 467 IAddSatINTEL
  {IR(44530, 14), 619}, // 468 IAverageINTEL
  {IR(44558, 21), 621}, // 469 IAverageRoundedINTEL
  {IR(33980, 7), 158}, // 470 IEqual
  {IR(33627, 5), 121}, // 471 IMul
  {IR(44626, 15), 625}, // 472 IMul32x16INTEL
  {IR(33987, 10), 159}, // 473 INotEqual
  {IR(33617, 5), 119}, // 474 ISub
  {IR(33794, 11), 139}, // 475 ISubBorrow
  {IR(44600, 13), 623}, // 476 ISubSatINTEL
  {IR(38025, 22), 381}, // 477 IgnoreIntersectionKHR
  {IR(42342, 21), 539}, // 478 IgnoreIntersectionNV
  {IR(30391, 6), 91}, // 479 Image
  {IR(38872, 29), 412}, // 480 ImageBlockMatchGatherSADQCOM
  {IR(38843, 29), 411}, // 481 ImageBlockMatchGatherSSDQCOM
  {IR(38745, 23), 407}, // 482 ImageBlockMatchSADQCOM
  {IR(38722, 23), 406}, // 483 ImageBlockMatchSSDQCOM
  {IR(38814, 29), 410}, // 484 ImageBlockMatchWindowSADQCOM
  {IR(38785, 29), 409}, // 485 ImageBlockMatchWindowSSDQCOM
  {IR(38703, 19), 405}, // 486 ImageBoxFilterQCOM
  {IR(33225, 16), 88}, // 487 ImageDrefGather
  {IR(33202, 11), 86}, // 488 ImageFetch
  {IR(33213, 12), 87}, // 489 ImageGather
  {IR(39050, 16), 419}, // 490 ImageGatherQCOM
  {IR(33262, 17), 92}, // 491 ImageQueryFormat
  {IR(33342, 17), 97}, // 492 ImageQueryLevels
  {IR(33328, 14), 96}, // 493 ImageQueryLod
  {IR(33279, 16), 93}, // 494 ImageQueryOrder
  {IR(33359, 18), 98}, // 495 ImageQuerySamples
  {IR(33313, 15), 95}, // 496 ImageQuerySize
  {IR(33295, 18), 94}, // 497 ImageQuerySizeLod
  {IR(33241, 10), 89}, // 498 ImageRead
  {IR(33059, 27), 81}, // 499 ImageSampleDrefExplicitLod
  {IR(33032, 27), 80}, // 500 ImageSampleDrefImplicitLod
  {IR(33009, 23), 79}, // 501 ImageSampleExplicitLod
  {IR(40913, 23), 493}, // 502 ImageSampleFootprintNV
  {IR(32963, 23), 78}, // 503 ImageSampleImplicitLod
  {IR(33171, 31), 85}, // 504 ImageSampleProjDrefExplicitLod
  {IR(33140, 31), 84}, // 505 ImageSampleProjDrefImplicitLod
  {IR(33113, 27), 83}, // 506 ImageSampleProjExplicitLod
  {IR(33086, 27), 82}, // 507 ImageSampleProjImplicitLod
  {IR(38679, 24), 404}, // 508 ImageSampleWeightedQCOM
  {IR(36166, 22), 288}, // 509 ImageSparseDrefGather
  {IR(36131, 17), 286}, // 510 ImageSparseFetch
  {IR(36148, 18), 287}, // 511 ImageSparseGather
  {IR(36258, 16), 293}, // 512 ImageSparseRead
  {IR(35958, 33), 281}, // 513 ImageSparseSampleDrefExplicitLod
  {IR(35925, 33), 280}, // 514 ImageSparseSampleDrefImplicitLod
  {IR(35896, 29), 279}, // 515 ImageSparseSampleExplicitLod
  {IR(35867, 29), 278}, // 516 ImageSparseSampleImplicitLod
  {IR(36094, 37), 285}, // 517 ImageSparseSampleProjDrefExplicitLod
  {IR(36057, 37), 284}, // 518 ImageSparseSampleProjDrefImplicitLod
  {IR(36024, 33), 283}, // 519 ImageSparseSampleProjExplicitLod
  {IR(35991, 33), 282}, // 520 ImageSparseSampleProjImplicitLod
  {IR(36188, 26), 289}, // 521 ImageSparseTexelsResident
  {IR(32442, 18), 53}, // 522 ImageTexelPointer
  {IR(38931, 20), 414}, // 523 ImageVectorReadQCOM
  {IR(38951, 21), 415}, // 524 ImageVectorWriteQCOM
  {IR(33251, 11), 90}, // 525 ImageWrite
  {IR(32550, 20), 59}, // 526 InBoundsAccessChain
  {IR(32620, 23), 63}, // 527 InBoundsPtrAccessChain
  {IR(33851, 9), 146}, // 528 IsFinite
  {IR(43487, 22), 578}, // 529 IsHelperInvocationEXT
  {IR(33845, 6), 145}, // 530 IsInf
  {IR(33839, 6), 144}, // 531 IsNan
  {IR(39431, 23), 436}, // 532 IsNodePayloadValidAMDX
  {IR(33860, 9), 147}, // 533 IsNormal
  {IR(35780, 13), 273}, // 534 IsValidEvent
  {IR(35435, 17), 257}, // 535 IsValidReserveId
  {IR(35063, 5), 230}, // 536 Kill
  {IR(34980, 6), 226}, // 537 Label
  {IR(33880, 14), 149}, // 538 LessOrGreater
  {IR(35099, 14), 234}, // 539 LifetimeStart
  {IR(35113, 13), 235}, // 540 LifetimeStop
  {IR(31293, 5), 8}, // 541 Line
  {IR(32500, 5), 54}, // 542 Load
  {IR(33951, 11), 155}, // 543 LogicalAnd
  {IR(33912, 13), 152}, // 544 LogicalEqual
  {IR(33962, 11), 156}, // 545 LogicalNot
  {IR(33925, 16), 153}, // 546 LogicalNotEqual
  {IR(33941, 10), 154}, // 547 LogicalOr
  {IR(51529, 17), 800}, // 548 LoopControlINTEL
  {IR(34920, 10), 224}, // 549 LoopMerge
  {IR(54119, 18), 885}, // 550 MaskedGatherINTEL
  {IR(54137, 19), 886}, // 551 MaskedScatterINTEL
  {IR(33749, 18), 135}, // 552 MatrixTimesMatrix
  {IR(33695, 18), 132}, // 553 MatrixTimesScalar
  {IR(33731, 18), 134}, // 554 MatrixTimesVector
  {IR(32680, 15), 65}, // 555 MemberDecorate
  {IR(39607, 20), 445}, // 556 MemberDecorateIdEXT
  {IR(44826, 21), 637}, // 557 MemberDecorateString
  {IR(44847, 27), 637}, // 558 MemberDecorateStringGOOGLE
  {IR(31275, 11), 6}, // 559 MemberName
  {IR(34657, 14), 206}, // 560 MemoryBarrier
  {IR(31440, 12), 12}, // 561 MemoryModel
  {IR(36443, 19), 302}, // 562 MemoryNamedBarrier
  {IR(36462, 16), 303}, // 563 ModuleProcessed
  {IR(31270, 5), 5}, // 564 Name
  {IR(36420, 23), 301}, // 565 NamedBarrierInitialize
  {IR(36214, 7), 290}, // 566 NoLine
  {IR(39404, 27), 435}, // 567 NodePayloadArrayLengthAMDX
  {IR(31066, 4), 0}, // 568 Nop
  {IR(34391, 4), 186}, // 569 Not
  {IR(33894, 8), 150}, // 570 Ordered
  {IR(33767, 13), 136}, // 571 OuterProduct
  {IR(17404, 11), 874}, // 572 PauseINTEL
  {IR(34886, 4), 223}, // 573 Phi
  {IR(39665, 10), 449}, // 574 PoisonKHR
  {IR(53900, 20), 872}, // 575 PredicatedLoadINTEL
  {IR(53920, 21), 873}, // 576 PredicatedStoreINTEL
  {IR(32570, 15), 60}, // 577 PtrAccessChain
  {IR(51964, 30), 815}, // 578 PtrCastToCrossWorkgroupALTERA
  {IR(51994, 29), 815}, // 579 PtrCastToCrossWorkgroupINTEL
  {IR(33524, 17), 111}, // 580 PtrCastToGeneric
  {IR(37310, 8), 343}, // 581 PtrDiff
  {IR(37289, 9), 341}, // 582 PtrEqual
  {IR(37298, 12), 342}, // 583 PtrNotEqual
  {IR(33452, 14), 106}, // 584 QuantizeToF16
  {IR(43792, 17), 589}, // 585 RawAccessChainNV
  {IR(38598, 31), 401}, // 586 RayQueryConfirmIntersectionKHR
  {IR(38566, 32), 400}, // 587 RayQueryGenerateIntersectionKHR
  {IR(42577, 23), 547}, // 588 RayQueryGetClusterIdNV
  {IR(52476, 39), 828}, // 589 RayQueryGetIntersectionBarycentricsKHR
  {IR(52551, 46), 830}, // 590 RayQueryGetIntersectionCandidateAABBOpaqueKHR
  {IR(42542, 35), 547}, // 591 RayQueryGetIntersectionClusterIdNV
  {IR(52515, 36), 829}, // 592 RayQueryGetIntersectionFrontFaceKHR
  {IR(52395, 40), 826}, // 593 RayQueryGetIntersectionGeometryIndexKHR
  {IR(39841, 54), 456}, // 594 RayQueryGetIntersectionInstanceCustomIndexAtLevelAMDX
  {IR(52247, 46), 823}, // 595 RayQueryGetIntersectionInstanceCustomIndexKHR
  {IR(39895, 45), 457}, // 596 RayQueryGetIntersectionInstanceIdAtLevelAMDX
  {IR(52293, 37), 824}, // 597 RayQueryGetIntersectionInstanceIdKHR
  {IR(39800, 41), 455}, // 598 RayQueryGetIntersectionInstanceLevelAMDX
  {IR(52330, 65), 825}, // 599 RayQueryGetIntersectionInstanceShaderBindingTableRecordOffsetKHR
  {IR(43959, 37), 594}, // 600 RayQueryGetIntersectionLSSHitValueNV
  {IR(43887, 38), 592}, // 601 RayQueryGetIntersectionLSSPositionsNV
  {IR(43925, 34), 593}, // 602 RayQueryGetIntersectionLSSRadiiNV
  {IR(52597, 45), 831}, // 603 RayQueryGetIntersectionObjectRayDirectionKHR
  {IR(52642, 42), 832}, // 604 RayQueryGetIntersectionObjectRayOriginKHR
  {IR(39940, 48), 458}, // 605 RayQueryGetIntersectionObjectToWorldAtLevelAMDX
  {IR(52745, 40), 835}, // 606 RayQueryGetIntersectionObjectToWorldKHR
  {IR(52435, 41), 827}, // 607 RayQueryGetIntersectionPrimitiveIndexKHR
  {IR(43809, 40), 590}, // 608 RayQueryGetIntersectionSpherePositionNV
  {IR(43849, 38), 591}, // 609 RayQueryGetIntersectionSphereRadiusNV
  {IR(52219, 28), 822}, // 610 RayQueryGetIntersectionTKHR
  {IR(42417, 50), 544}, // 611 RayQueryGetIntersectionTriangleVertexPositionsKHR
  {IR(38648, 31), 403}, // 612 RayQueryGetIntersectionTypeKHR
  {IR(39988, 48), 459}, // 613 RayQueryGetIntersectionWorldToObjectAtLevelAMDX
  {IR(52785, 40), 836}, // 614 RayQueryGetIntersectionWorldToObjectKHR
  {IR(52196, 23), 821}, // 615 RayQueryGetRayFlagsKHR
  {IR(52174, 22), 820}, // 616 RayQueryGetRayTMinKHR
  {IR(52684, 32), 833}, // 617 RayQueryGetWorldRayDirectionKHR
  {IR(52716, 29), 834}, // 618 RayQueryGetWorldRayOriginKHR
  {IR(38523, 22), 398}, // 619 RayQueryInitializeKHR
  {IR(44167, 19), 602}, // 620 RayQueryIsLSSHitNV
  {IR(44145, 22), 601}, // 621 RayQueryIsSphereHitNV
  {IR(38629, 19), 402}, // 622 RayQueryProceedKHR
  {IR(38545, 21), 399}, // 623 RayQueryTerminateKHR
  {IR(39288, 13), 430}, // 624 ReadClockKHR
  {IR(35303, 9), 249}, // 625 ReadPipe
  {IR(52082, 23), 817}, // 626 ReadPipeBlockingALTERA
  {IR(52105, 22), 817}, // 627 ReadPipeBlockingINTEL
  {IR(35751, 13), 271}, // 628 ReleaseEvent
  {IR(41741, 25), 518}, // 629 ReorderThreadWithHintEXT
  {IR(40873, 24), 491}, // 630 ReorderThreadWithHintNV
  {IR(41766, 30), 519}, // 631 ReorderThreadWithHitObjectEXT
  {IR(40844, 29), 490}, // 632 ReorderThreadWithHitObjectNV
  {IR(42299, 22), 538}, // 633 ReportIntersectionKHR
  {IR(42321, 21), 538}, // 634 ReportIntersectionNV
  {IR(35357, 23), 253}, // 635 ReserveReadPipePackets
  {IR(35380, 24), 254}, // 636 ReserveWritePipePackets
  {IR(35322, 17), 251}, // 637 ReservedReadPipe
  {IR(35339, 18), 252}, // 638 ReservedWritePipe
  {IR(50056, 19), 758}, // 639 RestoreMemoryINTEL
  {IR(35739, 12), 270}, // 640 RetainEvent
  {IR(35068, 7), 231}, // 641 Return
  {IR(35075, 12), 232}, // 642 ReturnValue
  {IR(54101, 18), 884}, // 643 RoundFToTF32INTEL
  {IR(33434, 9), 104}, // 644 SConvert
  {IR(33642, 5), 124}, // 645 SDiv
  {IR(38110, 5), 383}, // 646 SDot
  {IR(38151, 11), 386}, // 647 SDotAccSat
  {IR(38162, 14), 386}, // 648 SDotAccSatKHR
  {IR(38115, 8), 383}, // 649 SDotKHR
  {IR(34010, 13), 161}, // 650 SGreaterThan
  {IR(34041, 18), 163}, // 651 SGreaterThanEqual
  {IR(34069, 10), 165}, // 652 SLessThan
  {IR(34094, 15), 167}, // 653 SLessThanEqual
  {IR(33662, 5), 128}, // 654 SMod
  {IR(33818, 13), 141}, // 655 SMulExtended
  {IR(33591, 8), 115}, // 656 SNegate
  {IR(33657, 5), 127}, // 657 SRem
  {IR(38136, 6), 385}, // 658 SUDot
  {IR(38201, 12), 388}, // 659 SUDotAccSat
  {IR(38213, 15), 388}, // 660 SUDotAccSatKHR
  {IR(38142, 9), 385}, // 661 SUDotKHR
  {IR(32918, 13), 77}, // 662 SampledImage
  {IR(43711, 29), 588}, // 663 SamplerImageAddressingModeNV
  {IR(33480, 15), 108}, // 664 SatConvertSToU
  {IR(33495, 15), 109}, // 665 SatConvertUToS
  {IR(50040, 16), 757}, // 666 SaveMemoryINTEL
  {IR(33973, 7), 157}, // 667 Select
  {IR(34965, 15), 225}, // 668 SelectionMerge
  {IR(41193, 18), 501}, // 669 SetMeshOutputsEXT
  {IR(35793, 19), 274}, // 670 SetUserEventStatus
  {IR(34342, 17), 182}, // 671 ShiftLeftLogical
  {IR(34321, 21), 181}, // 672 ShiftRightArithmetic
  {IR(34303, 18), 180}, // 673 ShiftRightLogical
  {IR(33869, 11), 148}, // 674 SignBitSet
  {IR(36274, 7), 294}, // 675 SizeOf
  {IR(31247, 7), 3}, // 676 Source
  {IR(31128, 16), 2}, // 677 SourceContinued
  {IR(31254, 16), 4}, // 678 SourceExtension
  {IR(32265, 13), 45}, // 679 SpecConstant
  {IR(53776, 30), 869}, // 680 SpecConstantArchitectureINTEL
  {IR(53843, 30), 870}, // 681 SpecConstantCapabilitiesINTEL
  {IR(32278, 22), 46}, // 682 SpecConstantComposite
  {IR(52919, 36), 841}, // 683 SpecConstantCompositeContinuedINTEL
  {IR(38442, 34), 395}, // 684 SpecConstantCompositeReplicateEXT
  {IR(39645, 20), 448}, // 685 SpecConstantDataKHR
  {IR(32247, 18), 44}, // 686 SpecConstantFalse
  {IR(32341, 15), 47}, // 687 SpecConstantOp
  {IR(39473, 23), 438}, // 688 SpecConstantStringAMDX
  {IR(53752, 24), 868}, // 689 SpecConstantTargetINTEL
  {IR(32230, 17), 43}, // 690 SpecConstantTrue
  {IR(37364, 25), 346}, // 691 StencilAttachmentReadEXT
  {IR(53359, 25), 854}, // 692 StochasticRoundFToFINTEL
  {IR(32505, 6), 55}, // 693 Store
  {IR(31286, 7), 7}, // 694 String
  {IR(53441, 25), 857}, // 695 Subgroup2DBlockLoadINTEL
  {IR(53466, 34), 858}, // 696 Subgroup2DBlockLoadTransformINTEL
  {IR(53500, 34), 859}, // 697 Subgroup2DBlockLoadTransposeINTEL
  {IR(53534, 29), 860}, // 698 Subgroup2DBlockPrefetchINTEL
  {IR(53563, 26), 861}, // 699 Subgroup2DBlockStoreINTEL
  {IR(37862, 20), 373}, // 700 SubgroupAllEqualKHR
  {IR(37832, 15), 371}, // 701 SubgroupAllKHR
  {IR(37847, 15), 372}, // 702 SubgroupAnyKHR
  {IR(48558, 30), 721}, // 703 SubgroupAvcBmeInitializeINTEL
  {IR(48528, 30), 720}, // 704 SubgroupAvcFmeInitializeINTEL
  {IR(46963, 35), 690}, // 705 SubgroupAvcImeAdjustRefOffsetINTEL
  {IR(46998, 39), 691}, // 706 SubgroupAvcImeConvertToMcePayloadINTEL
  {IR(47639, 38), 704}, // 707 SubgroupAvcImeConvertToMceResultINTEL
  {IR(47262, 45), 697}, // 708 SubgroupAvcImeEvaluateWithDualReferenceINTEL
  {IR(47362, 53), 699}, // 709 SubgroupAvcImeEvaluateWithDualReferenceStreaminINTEL
  {IR(47583, 56), 703}, // 710 SubgroupAvcImeEvaluateWithDualReferenceStreaminoutINTEL
  {IR(47471, 54), 701}, // 711 SubgroupAvcImeEvaluateWithDualReferenceStreamoutINTEL
  {IR(47215, 47), 696}, // 712 SubgroupAvcImeEvaluateWithSingleReferenceINTEL
  {IR(47307, 55), 698}, // 713 SubgroupAvcImeEvaluateWithSingleReferenceStreaminINTEL
  {IR(47525, 58), 702}, // 714 SubgroupAvcImeEvaluateWithSingleReferenceStreaminoutINTEL
  {IR(47415, 56), 700}, // 715 SubgroupAvcImeEvaluateWithSingleReferenceStreamoutINTEL
  {IR(48271, 36), 715}, // 716 SubgroupAvcImeGetBorderReachedINTEL
  {IR(47723, 44), 706}, // 717 SubgroupAvcImeGetDualReferenceStreaminINTEL
  {IR(47677, 46), 705}, // 718 SubgroupAvcImeGetSingleReferenceStreaminINTEL
  {IR(48138, 66), 713}, // 719 SubgroupAvcImeGetStreamoutDualReferenceMajorShapeDistortionsINTEL
  {IR(48070, 68), 712}, // 720 SubgroupAvcImeGetStreamoutDualReferenceMajorShapeMotionVectorsINTEL
  {IR(48204, 67), 714}, // 721 SubgroupAvcImeGetStreamoutDualReferenceMajorShapeReferenceIdsINTEL
  {IR(47933, 68), 710}, // 722 SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeDistortionsINTEL
  {IR(47863, 70), 709}, // 723 SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeMotionVectorsINTEL
  {IR(48001, 69), 711}, // 724 SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeReferenceIdsINTEL
  {IR(48307, 48), 716}, // 725 SubgroupAvcImeGetTruncatedSearchIndicationINTEL
  {IR(48355, 59), 717}, // 726 SubgroupAvcImeGetUnidirectionalEarlySearchTerminationINTEL
  {IR(48472, 56), 719}, // 727 SubgroupAvcImeGetWeightingPatternMinimumDistortionINTEL
  {IR(48414, 58), 718}, // 728 SubgroupAvcImeGetWeightingPatternMinimumMotionVectorINTEL
  {IR(46826, 30), 686}, // 729 SubgroupAvcImeInitializeINTEL
  {IR(46930, 33), 689}, // 730 SubgroupAvcImeRefWindowSizeINTEL
  {IR(46894, 36), 688}, // 731 SubgroupAvcImeSetDualReferenceINTEL
  {IR(47127, 54), 694}, // 732 SubgroupAvcImeSetEarlySearchTerminationThresholdINTEL
  {IR(47037, 43), 692}, // 733 SubgroupAvcImeSetMaxMotionVectorCountINTEL
  {IR(46856, 38), 687}, // 734 SubgroupAvcImeSetSingleReferenceINTEL
  {IR(47080, 47), 693}, // 735 SubgroupAvcImeSetUnidirectionalMixDisableINTEL
  {IR(47181, 34), 695}, // 736 SubgroupAvcImeSetWeightedSadINTEL
  {IR(47816, 47), 708}, // 737 SubgroupAvcImeStripDualReferenceStreamoutINTEL
  {IR(47767, 49), 707}, // 738 SubgroupAvcImeStripSingleReferenceStreamoutINTEL
  {IR(46216, 39), 671}, // 739 SubgroupAvcMceConvertToImePayloadINTEL
  {IR(46255, 38), 672}, // 740 SubgroupAvcMceConvertToImeResultINTEL
  {IR(46293, 39), 673}, // 741 SubgroupAvcMceConvertToRefPayloadINTEL
  {IR(46332, 38), 674}, // 742 SubgroupAvcMceConvertToRefResultINTEL
  {IR(46370, 39), 675}, // 743 SubgroupAvcMceConvertToSicPayloadINTEL
  {IR(46409, 38), 676}, // 744 SubgroupAvcMceConvertToSicResultINTEL
  {IR(46522, 43), 679}, // 745 SubgroupAvcMceGetBestInterDistortionsINTEL
  {IR(45654, 50), 660}, // 746 SubgroupAvcMceGetDefaultHighPenaltyCostTableINTEL
  {IR(45252, 60), 652}, // 747 SubgroupAvcMceGetDefaultInterBaseMultiReferencePenaltyINTEL
  {IR(45452, 51), 656}, // 748 SubgroupAvcMceGetDefaultInterDirectionPenaltyINTEL
  {IR(45598, 56), 659}, // 749 SubgroupAvcMceGetDefaultInterMotionVectorCostTableINTEL
  {IR(45365, 47), 654}, // 750 SubgroupAvcMceGetDefaultInterShapePenaltyINTEL
  {IR(45953, 56), 666}, // 751 SubgroupAvcMceGetDefaultIntraChromaModeBasePenaltyINTEL
  {IR(45852, 50), 664}, // 752 SubgroupAvcMceGetDefaultIntraLumaModePenaltyINTEL
  {IR(45547, 51), 658}, // 753 SubgroupAvcMceGetDefaultIntraLumaShapePenaltyINTEL
  {IR(45756, 49), 662}, // 754 SubgroupAvcMceGetDefaultLowPenaltyCostTableINTEL
  {IR(45704, 52), 661}, // 755 SubgroupAvcMceGetDefaultMediumPenaltyCostTableINTEL
  {IR(45902, 51), 665}, // 756 SubgroupAvcMceGetDefaultNonDcLumaIntraPenaltyINTEL
  {IR(46641, 38), 682}, // 757 SubgroupAvcMceGetInterDirectionsINTEL
  {IR(46483, 39), 678}, // 758 SubgroupAvcMceGetInterDistortionsINTEL
  {IR(46565, 38), 680}, // 759 SubgroupAvcMceGetInterMajorShapeINTEL
  {IR(46603, 38), 681}, // 760 SubgroupAvcMceGetInterMinorShapeINTEL
  {IR(46679, 45), 683}, // 761 SubgroupAvcMceGetInterMotionVectorCountINTEL
  {IR(46724, 40), 684}, // 762 SubgroupAvcMceGetInterReferenceIdsINTEL
  {IR(46764, 62), 685}, // 763 SubgroupAvcMceGetInterReferenceInterlacedFieldPolaritiesINTEL
  {IR(46447, 36), 677}, // 764 SubgroupAvcMceGetMotionVectorsINTEL
  {IR(46009, 33), 667}, // 765 SubgroupAvcMceSetAcOnlyHaarINTEL
  {IR(46155, 61), 670}, // 766 SubgroupAvcMceSetDualReferenceInterlacedFieldPolaritiesINTEL
  {IR(45312, 53), 653}, // 767 SubgroupAvcMceSetInterBaseMultiReferencePenaltyINTEL
  {IR(45503, 44), 657}, // 768 SubgroupAvcMceSetInterDirectionPenaltyINTEL
  {IR(45412, 40), 655}, // 769 SubgroupAvcMceSetInterShapePenaltyINTEL
  {IR(45805, 47), 663}, // 770 SubgroupAvcMceSetMotionVectorCostFunctionINTEL
  {IR(46094, 61), 669}, // 771 SubgroupAvcMceSetSingleReferenceInterlacedFieldPolarityINTEL
  {IR(46042, 52), 668}, // 772 SubgroupAvcMceSetSourceInterlacedFieldPolarityINTEL
  {IR(48588, 39), 722}, // 773 SubgroupAvcRefConvertToMcePayloadINTEL
  {IR(48910, 38), 729}, // 774 SubgroupAvcRefConvertToMceResultINTEL
  {IR(48763, 45), 726}, // 775 SubgroupAvcRefEvaluateWithDualReferenceINTEL
  {IR(48808, 46), 727}, // 776 SubgroupAvcRefEvaluateWithMultiReferenceINTEL
  {IR(48854, 56), 728}, // 777 SubgroupAvcRefEvaluateWithMultiReferenceInterlacedINTEL
  {IR(48716, 47), 725}, // 778 SubgroupAvcRefEvaluateWithSingleReferenceINTEL
  {IR(48627, 46), 723}, // 779 SubgroupAvcRefSetBidirectionalMixDisableINTEL
  {IR(48673, 43), 724}, // 780 SubgroupAvcRefSetBilinearFilterEnableINTEL
  {IR(49046, 42), 733}, // 781 SubgroupAvcSicConfigureIpeLumaChromaINTEL
  {IR(49010, 36), 732}, // 782 SubgroupAvcSicConfigureIpeLumaINTEL
  {IR(48978, 32), 731}, // 783 SubgroupAvcSicConfigureSkcINTEL
  {IR(49127, 39), 735}, // 784 SubgroupAvcSicConvertToMcePayloadINTEL
  {IR(49667, 38), 747}, // 785 SubgroupAvcSicConvertToMceResultINTEL
  {IR(49442, 31), 742}, // 786 SubgroupAvcSicEvaluateIpeINTEL
  {IR(49520, 45), 744}, // 787 SubgroupAvcSicEvaluateWithDualReferenceINTEL
  {IR(49565, 46), 745}, // 788 SubgroupAvcSicEvaluateWithMultiReferenceINTEL
  {IR(49611, 56), 746}, // 789 SubgroupAvcSicEvaluateWithMultiReferenceInterlacedINTEL
  {IR(49473, 47), 743}, // 790 SubgroupAvcSicEvaluateWithSingleReferenceINTEL
  {IR(49784, 46), 750}, // 791 SubgroupAvcSicGetBestIpeChromaDistortionINTEL
  {IR(49740, 44), 749}, // 792 SubgroupAvcSicGetBestIpeLumaDistortionINTEL
  {IR(50005, 35), 755}, // 793 SubgroupAvcSicGetInterRawSadsINTEL
  {IR(49871, 36), 752}, // 794 SubgroupAvcSicGetIpeChromaModeINTEL
  {IR(49705, 35), 748}, // 795 SubgroupAvcSicGetIpeLumaShapeINTEL
  {IR(49088, 39), 734}, // 796 SubgroupAvcSicGetMotionVectorMaskINTEL
  {IR(49830, 41), 751}, // 797 SubgroupAvcSicGetPackedIpeLumaModesINTEL
  {IR(49907, 50), 753}, // 798 SubgroupAvcSicGetPackedSkcLumaCountThresholdINTEL
  {IR(49957, 48), 754}, // 799 SubgroupAvcSicGetPackedSkcLumaSumThresholdINTEL
  {IR(48948, 30), 730}, // 800 SubgroupAvcSicInitializeINTEL
  {IR(49308, 43), 739}, // 801 SubgroupAvcSicSetBilinearFilterEnableINTEL
  {IR(49399, 43), 741}, // 802 SubgroupAvcSicSetBlockBasedRawSkipSadINTEL
  {IR(49258, 50), 738}, // 803 SubgroupAvcSicSetIntraChromaModeCostFunctionINTEL
  {IR(49210, 48), 737}, // 804 SubgroupAvcSicSetIntraLumaModeCostFunctionINTEL
  {IR(49166, 44), 736}, // 805 SubgroupAvcSicSetIntraLumaShapePenaltyINTEL
  {IR(49351, 48), 740}, // 806 SubgroupAvcSicSetSkcForwardTransformEnableINTEL
  {IR(7108, 18), 364}, // 807 SubgroupBallotKHR
  {IR(16809, 28), 853}, // 808 SubgroupBitcastShuffleINTEL
  {IR(53414, 27), 856}, // 809 SubgroupBlockPrefetchINTEL
  {IR(44258, 23), 607}, // 810 SubgroupBlockReadINTEL
  {IR(44281, 24), 608}, // 811 SubgroupBlockWriteINTEL
  {IR(37699, 27), 365}, // 812 SubgroupFirstInvocationKHR
  {IR(44305, 28), 609}, // 813 SubgroupImageBlockReadINTEL
  {IR(44333, 29), 610}, // 814 SubgroupImageBlockWriteINTEL
  {IR(44362, 33), 611}, // 815 SubgroupImageMediaBlockReadINTEL
  {IR(44395, 34), 612}, // 816 SubgroupImageMediaBlockWriteINTEL
  {IR(17094, 38), 862}, // 817 SubgroupMatrixMultiplyAccumulateINTEL
  {IR(37882, 26), 375}, // 818 SubgroupReadInvocationKHR
  {IR(44186, 25), 604}, // 819 SubgroupShuffleDownINTEL
  {IR(14518, 21), 603}, // 820 SubgroupShuffleINTEL
  {IR(44211, 23), 605}, // 821 SubgroupShuffleUpINTEL
  {IR(44234, 24), 606}, // 822 SubgroupShuffleXorINTEL
  {IR(35056, 7), 229}, // 823 Switch
  {IR(53173, 24), 849}, // 824 TaskSequenceAsyncALTERA
  {IR(53197, 23), 849}, // 825 TaskSequenceAsyncINTEL
  {IR(53124, 25), 848}, // 826 TaskSequenceCreateALTERA
  {IR(53149, 24), 848}, // 827 TaskSequenceCreateINTEL
  {IR(53220, 22), 850}, // 828 TaskSequenceGetALTERA
  {IR(53242, 21), 850}, // 829 TaskSequenceGetINTEL
  {IR(53263, 26), 851}, // 830 TaskSequenceReleaseALTERA
  {IR(53289, 25), 851}, // 831 TaskSequenceReleaseINTEL
  {IR(43529, 27), 580}, // 832 TensorLayoutSetBlockSizeNV
  {IR(43393, 28), 573}, // 833 TensorLayoutSetClampValueNV
  {IR(43322, 27), 570}, // 834 TensorLayoutSetDimensionNV
  {IR(43349, 24), 571}, // 835 TensorLayoutSetStrideNV
  {IR(43373, 20), 572}, // 836 TensorLayoutSliceNV
  {IR(37474, 19), 350}, // 837 TensorQuerySizeARM
  {IR(37445, 14), 348}, // 838 TensorReadARM
  {IR(43509, 20), 579}, // 839 TensorViewSetClipNV
  {IR(43440, 25), 575}, // 840 TensorViewSetDimensionNV
  {IR(43465, 22), 576}, // 841 TensorViewSetStrideNV
  {IR(37459, 15), 349}, // 842 TensorWriteARM
  {IR(37586, 20), 359}, // 843 TerminateInvocation
  {IR(38047, 16), 382}, // 844 TerminateRayKHR
  {IR(42363, 15), 540}, // 845 TerminateRayNV
  {IR(42386, 14), 542}, // 846 TraceMotionNV
  {IR(42378, 8), 541}, // 847 TraceNV
  {IR(37959, 12), 378}, // 848 TraceRayKHR
  {IR(42400, 17), 543}, // 849 TraceRayMotionNV
  {IR(32908, 10), 76}, // 850 Transpose
  {IR(42467, 29), 545}, // 851 TypeAccelerationStructureKHR
  {IR(42496, 28), 545}, // 852 TypeAccelerationStructureNV
  {IR(31857, 10), 25}, // 853 TypeArray
  {IR(45171, 37), 649}, // 854 TypeAvcImeDualReferenceStreaminINTEL
  {IR(44906, 23), 640}, // 855 TypeAvcImePayloadINTEL
  {IR(45088, 44), 647}, // 856 TypeAvcImeResultDualReferenceStreamoutINTEL
  {IR(45020, 22), 645}, // 857 TypeAvcImeResultINTEL
  {IR(45042, 46), 646}, // 858 TypeAvcImeResultSingleReferenceStreamoutINTEL
  {IR(45132, 39), 648}, // 859 TypeAvcImeSingleReferenceStreaminINTEL
  {IR(44975, 23), 643}, // 860 TypeAvcMcePayloadINTEL
  {IR(44998, 22), 644}, // 861 TypeAvcMceResultINTEL
  {IR(44929, 23), 641}, // 862 TypeAvcRefPayloadINTEL
  {IR(45208, 22), 650}, // 863 TypeAvcRefResultINTEL
  {IR(44952, 23), 642}, // 864 TypeAvcSicPayloadINTEL
  {IR(45230, 22), 651}, // 865 TypeAvcSicResultINTEL
  {IR(31619, 9), 17}, // 866 TypeBool
  {IR(39548, 14), 441}, // 867 TypeBufferEXT
  {IR(52839, 23), 838}, // 868 TypeBufferSurfaceINTEL
  {IR(38228, 25), 389}, // 869 TypeCooperativeMatrixKHR
  {IR(42789, 24), 555}, // 870 TypeCooperativeMatrixNV
  {IR(40952, 24), 494}, // 871 TypeCooperativeVectorNV
  {IR(31972, 16), 32}, // 872 TypeDeviceEvent
  {IR(31962, 10), 31}, // 873 TypeEvent
  {IR(31673, 10), 19}, // 874 TypeFloat
  {IR(32021, 19), 36}, // 875 TypeForwardPointer
  {IR(31949, 13), 30}, // 876 TypeFunction
  {IR(37573, 13), 357}, // 877 TypeGraphARM
  {IR(41724, 17), 517}, // 878 TypeHitObjectEXT
  {IR(40897, 16), 492}, // 879 TypeHitObjectNV
  {IR(31818, 10), 22}, // 880 TypeImage
  {IR(31628, 8), 18}, // 881 TypeInt
  {IR(31694, 11), 21}, // 882 TypeMatrix
  {IR(36403, 17), 300}, // 883 TypeNamedBarrier
  {IR(39350, 25), 433}, // 884 TypeNodePayloadArrayAMDX
  {IR(31895, 11), 28}, // 885 TypeOpaque
  {IR(32012, 9), 35}, // 886 TypePipe
  {IR(36281, 16), 295}, // 887 TypePipeStorage
  {IR(31937, 12), 29}, // 888 TypePointer
  {IR(32002, 10), 34}, // 889 TypeQueue
  {IR(38507, 16), 397}, // 890 TypeRayQueryKHR
  {IR(31988, 14), 33}, // 891 TypeReserveId
  {IR(31867, 17), 26}, // 892 TypeRuntimeArray
  {IR(31840, 17), 24}, // 893 TypeSampledImage
  {IR(31828, 12), 23}, // 894 TypeSampler
  {IR(31884, 11), 27}, // 895 TypeStruct
  {IR(52862, 25), 839}, // 896 TypeStructContinuedINTEL
  {IR(53314, 23), 852}, // 897 TypeTaskSequenceALTERA
  {IR(53337, 22), 852}, // 898 TypeTaskSequenceINTEL
  {IR(37389, 14), 347}, // 899 TypeTensorARM
  {IR(43265, 19), 567}, // 900 TypeTensorLayoutNV
  {IR(43284, 17), 568}, // 901 TypeTensorViewNV
  {IR(37606, 22), 360}, // 902 TypeUntypedPointerKHR
  {IR(31683, 11), 20}, // 903 TypeVector
  {IR(40936, 16), 494}, // 904 TypeVectorIdEXT
  {IR(44888, 18), 639}, // 905 TypeVmeImageINTEL
  {IR(31610, 9), 16}, // 906 TypeVoid
  {IR(44517, 13), 618}, // 907 UAddSatINTEL
  {IR(44544, 14), 620}, // 908 UAverageINTEL
  {IR(44579, 21), 622}, // 909 UAverageRoundedINTEL
  {IR(33425, 9), 103}, // 910 UConvert
  {IR(44429, 24), 613}, // 911 UCountLeadingZerosINTEL
  {IR(44453, 25), 614}, // 912 UCountTrailingZerosINTEL
  {IR(33637, 5), 123}, // 913 UDiv
  {IR(38123, 5), 384}, // 914 UDot
  {IR(38176, 11), 387}, // 915 UDotAccSat
  {IR(38187, 14), 387}, // 916 UDotAccSatKHR
  {IR(38128, 8), 384}, // 917 UDotKHR
  {IR(33997, 13), 160}, // 918 UGreaterThan
  {IR(34023, 18), 162}, // 919 UGreaterThanEqual
  {IR(34059, 10), 164}, // 920 ULessThan
  {IR(34079, 15), 166}, // 921 ULessThanEqual
  {IR(33652, 5), 126}, // 922 UMod
  {IR(44641, 15), 626}, // 923 UMul32x16INTEL
  {IR(33805, 13), 140}, // 924 UMulExtended
  {IR(44613, 13), 624}, // 925 USubSatINTEL
  {IR(31122, 6), 1}, // 926 Undef
  {IR(33902, 10), 151}, // 927 Unordered
  {IR(35087, 12), 233}, // 928 Unreachable
  {IR(37647, 22), 362}, // 929 UntypedAccessChainKHR
  {IR(37784, 22), 368}, // 930 UntypedArrayLengthKHR
  {IR(37934, 25), 377}, // 931 UntypedGroupAsyncCopyKHR
  {IR(39579, 28), 444}, // 932 UntypedImageTexelPointerEXT
  {IR(37669, 30), 363}, // 933 UntypedInBoundsAccessChainKHR
  {IR(37751, 33), 367}, // 934 UntypedInBoundsPtrAccessChainKHR
  {IR(37806, 19), 369}, // 935 UntypedPrefetchKHR
  {IR(37726, 25), 366}, // 936 UntypedPtrAccessChainKHR
  {IR(37628, 19), 361}, // 937 UntypedVariableKHR
  {IR(17160, 32), 864}, // 938 UntypedVariableLengthArrayINTEL
  {IR(32433, 9), 52}, // 939 Variable
  {IR(14974, 25), 756}, // 940 VariableLengthArrayINTEL
  {IR(32790, 21), 69}, // 941 VectorExtractDynamic
  {IR(32811, 20), 70}, // 942 VectorInsertDynamic
  {IR(32831, 14), 71}, // 943 VectorShuffle
  {IR(33713, 18), 133}, // 944 VectorTimesMatrix
  {IR(33677, 18), 131}, // 945 VectorTimesScalar
  {IR(44874, 14), 638}, // 946 VmeImageINTEL
  {IR(41266, 33), 503}, // 947 WritePackedPrimitiveIndices4x8NV
  {IR(35312, 10), 250}, // 948 WritePipe
  {IR(52127, 24), 818}, // 949 WritePipeBlockingALTERA
  {IR(52151, 23), 818}, // 950 WritePipeBlockingINTEL
}};

// Extended instruction descriptions, ordered by (extinst enum, opcode value).
// The fields in order are:
//   enum value
//   operands, an IndexRange into kOperandSpans
//   name, a character-counting IndexRange into kStrings
//   capabilities, an IndexRange into kCapabilitySpans
static const std::array<ExtInstDesc, 501> kExtInstByValue{{
    {0,IR(823, 2),IR(54300, 5),IR(1, 0)}, // CALL in arm_experimental_ml_operations
    {0,IR(825, 10),IR(54305, 8),IR(1, 0)}, // MIN_SAD in arm_motion_engine_100
    {1,IR(825, 10),IR(54313, 13),IR(1, 0)}, // MIN_SAD_COST in arm_motion_engine_100
    {2,IR(471, 8),IR(54326, 8),IR(1, 0)}, // RAW_SAD in arm_motion_engine_100
    {0,IR(0, 0),IR(54334, 14),IR(1, 0)}, // DebugInfoNone in debuginfo
    {1,IR(52, 3),IR(54348, 21),IR(1, 0)}, // DebugCompilationUnit in debuginfo
    {2,IR(835, 3),IR(54421, 15),IR(1, 0)}, // DebugTypeBasic in debuginfo
    {3,IR(838, 3),IR(54470, 17),IR(1, 0)}, // DebugTypePointer in debuginfo
    {4,IR(841, 2),IR(54525, 19),IR(1, 0)}, // DebugTypeQualifier in debuginfo
    {5,IR(168, 2),IR(54544, 15),IR(1, 0)}, // DebugTypeArray in debuginfo
    {6,IR(261, 2),IR(54559, 16),IR(1, 0)}, // DebugTypeVector in debuginfo
    {7,IR(843, 6),IR(54575, 13),IR(1, 0)}, // DebugTypedef in debuginfo
    {8,IR(168, 2),IR(54588, 18),IR(1, 0)}, // DebugTypeFunction in debuginfo
    {9,IR(849, 9),IR(54606, 14),IR(1, 0)}, // DebugTypeEnum in debuginfo
    {10,IR(858, 9),IR(54658, 19),IR(1, 0)}, // DebugTypeComposite in debuginfo
    {11,IR(867, 10),IR(54677, 16),IR(1, 0)}, // DebugTypeMember in debuginfo
    {12,IR(877, 5),IR(54693, 21),IR(1, 0)}, // DebugTypeInheritance in debuginfo
    {13,IR(36, 2),IR(54714, 21),IR(1, 0)}, // DebugTypePtrToMember in debuginfo
    {14,IR(168, 2),IR(54735, 18),IR(1, 0)}, // DebugTypeTemplate in debuginfo
    {15,IR(882, 6),IR(54753, 27),IR(1, 0)}, // DebugTypeTemplateParameter in debuginfo
    {16,IR(888, 5),IR(54780, 35),IR(1, 0)}, // DebugTypeTemplateTemplateParameter in debuginfo
    {17,IR(893, 5),IR(54815, 31),IR(1, 0)}, // DebugTypeTemplateParameterPack in debuginfo
    {18,IR(867, 10),IR(54846, 20),IR(1, 0)}, // DebugGlobalVariable in debuginfo
    {19,IR(898, 8),IR(54866, 25),IR(1, 0)}, // DebugFunctionDeclaration in debuginfo
    {20,IR(906, 11),IR(54891, 14),IR(1, 0)}, // DebugFunction in debuginfo
    {21,IR(917, 5),IR(54905, 18),IR(1, 0)}, // DebugLexicalBlock in debuginfo
    {22,IR(922, 3),IR(54923, 31),IR(1, 0)}, // DebugLexicalBlockDiscriminator in debuginfo
    {23,IR(925, 2),IR(54954, 11),IR(1, 0)}, // DebugScope in debuginfo
    {24,IR(0, 0),IR(54965, 13),IR(1, 0)}, // DebugNoScope in debuginfo
    {25,IR(927, 3),IR(54978, 15),IR(1, 0)}, // DebugInlinedAt in debuginfo
    {26,IR(930, 7),IR(55035, 19),IR(1, 0)}, // DebugLocalVariable in debuginfo
    {27,IR(36, 2),IR(55054, 21),IR(1, 0)}, // DebugInlinedVariable in debuginfo
    {28,IR(33, 3),IR(55075, 13),IR(1, 0)}, // DebugDeclare in debuginfo
    {29,IR(375, 3),IR(55088, 11),IR(1, 0)}, // DebugValue in debuginfo
    {30,IR(937, 2),IR(55132, 15),IR(1, 0)}, // DebugOperation in debuginfo
    {31,IR(754, 1),IR(55147, 16),IR(1, 0)}, // DebugExpression in debuginfo
    {32,IR(939, 4),IR(55163, 14),IR(1, 0)}, // DebugMacroDef in debuginfo
    {33,IR(922, 3),IR(55177, 16),IR(1, 0)}, // DebugMacroUndef in debuginfo
    {1,IR(10, 1),IR(55193, 6),IR(1, 0)}, // Round in glsl_std_450
    {2,IR(10, 1),IR(55199, 10),IR(1, 0)}, // RoundEven in glsl_std_450
    {3,IR(10, 1),IR(55209, 6),IR(1, 0)}, // Trunc in glsl_std_450
    {4,IR(10, 1),IR(55215, 5),IR(1, 0)}, // FAbs in glsl_std_450
    {5,IR(10, 1),IR(55220, 5),IR(1, 0)}, // SAbs in glsl_std_450
    {6,IR(10, 1),IR(55225, 6),IR(1, 0)}, // FSign in glsl_std_450
    {7,IR(10, 1),IR(55231, 6),IR(1, 0)}, // SSign in glsl_std_450
    {8,IR(10, 1),IR(55237, 6),IR(1, 0)}, // Floor in glsl_std_450
    {9,IR(10, 1),IR(55243, 5),IR(1, 0)}, // Ceil in glsl_std_450
    {10,IR(10, 1),IR(55248, 6),IR(1, 0)}, // Fract in glsl_std_450
    {11,IR(10, 1),IR(55254, 8),IR(1, 0)}, // Radians in glsl_std_450
    {12,IR(10, 1),IR(55262, 8),IR(1, 0)}, // Degrees in glsl_std_450
    {13,IR(10, 1),IR(55270, 4),IR(1, 0)}, // Sin in glsl_std_450
    {14,IR(10, 1),IR(55274, 4),IR(1, 0)}, // Cos in glsl_std_450
    {15,IR(10, 1),IR(55278, 4),IR(1, 0)}, // Tan in glsl_std_450
    {16,IR(10, 1),IR(55282, 5),IR(1, 0)}, // Asin in glsl_std_450
    {17,IR(10, 1),IR(55287, 5),IR(1, 0)}, // Acos in glsl_std_450
    {18,IR(10, 1),IR(55292, 5),IR(1, 0)}, // Atan in glsl_std_450
    {19,IR(10, 1),IR(55297, 5),IR(1, 0)}, // Sinh in glsl_std_450
    {20,IR(10, 1),IR(55302, 5),IR(1, 0)}, // Cosh in glsl_std_450
    {21,IR(10, 1),IR(55307, 5),IR(1, 0)}, // Tanh in glsl_std_450
    {22,IR(10, 1),IR(55312, 6),IR(1, 0)}, // Asinh in glsl_std_450
    {23,IR(10, 1),IR(55318, 6),IR(1, 0)}, // Acosh in glsl_std_450
    {24,IR(10, 1),IR(55324, 6),IR(1, 0)}, // Atanh in glsl_std_450
    {25,IR(36, 2),IR(55330, 6),IR(1, 0)}, // Atan2 in glsl_std_450
    {26,IR(36, 2),IR(55336, 4),IR(1, 0)}, // Pow in glsl_std_450
    {27,IR(10, 1),IR(55340, 4),IR(1, 0)}, // Exp in glsl_std_450
    {28,IR(10, 1),IR(55344, 4),IR(1, 0)}, // Log in glsl_std_450
    {29,IR(10, 1),IR(55348, 5),IR(1, 0)}, // Exp2 in glsl_std_450
    {30,IR(10, 1),IR(55353, 5),IR(1, 0)}, // Log2 in glsl_std_450
    {31,IR(10, 1),IR(55358, 5),IR(1, 0)}, // Sqrt in glsl_std_450
    {32,IR(10, 1),IR(55363, 12),IR(1, 0)}, // InverseSqrt in glsl_std_450
    {33,IR(10, 1),IR(55375, 12),IR(1, 0)}, // Determinant in glsl_std_450
    {34,IR(10, 1),IR(55387, 14),IR(1, 0)}, // MatrixInverse in glsl_std_450
    {35,IR(36, 2),IR(55401, 5),IR(1, 0)}, // Modf in glsl_std_450
    {36,IR(10, 1),IR(55406, 11),IR(1, 0)}, // ModfStruct in glsl_std_450
    {37,IR(36, 2),IR(55417, 5),IR(1, 0)}, // FMin in glsl_std_450
    {38,IR(36, 2),IR(55422, 5),IR(1, 0)}, // UMin in glsl_std_450
    {39,IR(36, 2),IR(55427, 5),IR(1, 0)}, // SMin in glsl_std_450
    {40,IR(36, 2),IR(55432, 5),IR(1, 0)}, // FMax in glsl_std_450
    {41,IR(36, 2),IR(55437, 5),IR(1, 0)}, // UMax in glsl_std_450
    {42,IR(36, 2),IR(55442, 5),IR(1, 0)}, // SMax in glsl_std_450
    {43,IR(33, 3),IR(55447, 7),IR(1, 0)}, // FClamp in glsl_std_450
    {44,IR(33, 3),IR(55454, 7),IR(1, 0)}, // UClamp in glsl_std_450
    {45,IR(33, 3),IR(55461, 7),IR(1, 0)}, // SClamp in glsl_std_450
    {46,IR(33, 3),IR(55468, 5),IR(1, 0)}, // FMix in glsl_std_450
    {47,IR(33, 3),IR(55473, 5),IR(1, 0)}, // IMix in glsl_std_450
    {48,IR(36, 2),IR(55478, 5),IR(1, 0)}, // Step in glsl_std_450
    {49,IR(33, 3),IR(55483, 11),IR(1, 0)}, // SmoothStep in glsl_std_450
    {50,IR(33, 3),IR(55494, 4),IR(1, 0)}, // Fma in glsl_std_450
    {51,IR(36, 2),IR(55498, 6),IR(1, 0)}, // Frexp in glsl_std_450
    {52,IR(10, 1),IR(55504, 12),IR(1, 0)}, // FrexpStruct in glsl_std_450
    {53,IR(36, 2),IR(55516, 6),IR(1, 0)}, // Ldexp in glsl_std_450
    {54,IR(10, 1),IR(55522, 13),IR(1, 0)}, // PackSnorm4x8 in glsl_std_450
    {55,IR(10, 1),IR(55535, 13),IR(1, 0)}, // PackUnorm4x8 in glsl_std_450
    {56,IR(10, 1),IR(55548, 14),IR(1, 0)}, // PackSnorm2x16 in glsl_std_450
    {57,IR(10, 1),IR(55562, 14),IR(1, 0)}, // PackUnorm2x16 in glsl_std_450
    {58,IR(10, 1),IR(55576, 13),IR(1, 0)}, // PackHalf2x16 in glsl_std_450
    {59,IR(10, 1),IR(55589, 15),IR(354, 1)}, // PackDouble2x32 in glsl_std_450
    {60,IR(10, 1),IR(55604, 16),IR(1, 0)}, // UnpackSnorm2x16 in glsl_std_450
    {61,IR(10, 1),IR(55620, 16),IR(1, 0)}, // UnpackUnorm2x16 in glsl_std_450
    {62,IR(10, 1),IR(55636, 15),IR(1, 0)}, // UnpackHalf2x16 in glsl_std_450
    {63,IR(10, 1),IR(55651, 15),IR(1, 0)}, // UnpackSnorm4x8 in glsl_std_450
    {64,IR(10, 1),IR(55666, 15),IR(1, 0)}, // UnpackUnorm4x8 in glsl_std_450
    {65,IR(10, 1),IR(55681, 17),IR(354, 1)}, // UnpackDouble2x32 in glsl_std_450
    {66,IR(10, 1),IR(55698, 7),IR(1, 0)}, // Length in glsl_std_450
    {67,IR(36, 2),IR(55705, 9),IR(1, 0)}, // Distance in glsl_std_450
    {68,IR(36, 2),IR(55714, 6),IR(1, 0)}, // Cross in glsl_std_450
    {69,IR(10, 1),IR(55720, 10),IR(1, 0)}, // Normalize in glsl_std_450
    {70,IR(33, 3),IR(55730, 12),IR(1, 0)}, // FaceForward in glsl_std_450
    {71,IR(36, 2),IR(55742, 8),IR(1, 0)}, // Reflect in glsl_std_450
    {72,IR(33, 3),IR(55750, 8),IR(1, 0)}, // Refract in glsl_std_450
    {73,IR(10, 1),IR(55758, 9),IR(1, 0)}, // FindILsb in glsl_std_450
    {74,IR(10, 1),IR(55767, 9),IR(1, 0)}, // FindSMsb in glsl_std_450
    {75,IR(10, 1),IR(55776, 9),IR(1, 0)}, // FindUMsb in glsl_std_450
    {76,IR(10, 1),IR(55785, 22),IR(355, 1)}, // InterpolateAtCentroid in glsl_std_450
    {77,IR(36, 2),IR(55807, 20),IR(355, 1)}, // InterpolateAtSample in glsl_std_450
    {78,IR(36, 2),IR(55827, 20),IR(355, 1)}, // InterpolateAtOffset in glsl_std_450
    {79,IR(36, 2),IR(55847, 5),IR(1, 0)}, // NMin in glsl_std_450
    {80,IR(36, 2),IR(55852, 5),IR(1, 0)}, // NMax in glsl_std_450
    {81,IR(33, 3),IR(55857, 7),IR(1, 0)}, // NClamp in glsl_std_450
    {1,IR(399, 5),IR(6251, 7),IR(1, 0)}, // Kernel in nonsemantic_clspvreflection
    {2,IR(943, 5),IR(55864, 13),IR(1, 0)}, // ArgumentInfo in nonsemantic_clspvreflection
    {3,IR(605, 5),IR(55877, 22),IR(1, 0)}, // ArgumentStorageBuffer in nonsemantic_clspvreflection
    {4,IR(605, 5),IR(55899, 16),IR(1, 0)}, // ArgumentUniform in nonsemantic_clspvreflection
    {5,IR(569, 7),IR(55915, 25),IR(1, 0)}, // ArgumentPodStorageBuffer in nonsemantic_clspvreflection
    {6,IR(569, 7),IR(55940, 19),IR(1, 0)}, // ArgumentPodUniform in nonsemantic_clspvreflection
    {7,IR(605, 5),IR(55959, 24),IR(1, 0)}, // ArgumentPodPushConstant in nonsemantic_clspvreflection
    {8,IR(605, 5),IR(55983, 21),IR(1, 0)}, // ArgumentSampledImage in nonsemantic_clspvreflection
    {9,IR(605, 5),IR(56004, 21),IR(1, 0)}, // ArgumentStorageImage in nonsemantic_clspvreflection
    {10,IR(605, 5),IR(56025, 16),IR(1, 0)}, // ArgumentSampler in nonsemantic_clspvreflection
    {11,IR(605, 5),IR(56041, 18),IR(1, 0)}, // ArgumentWorkgroup in nonsemantic_clspvreflection
    {12,IR(33, 3),IR(56059, 26),IR(1, 0)}, // SpecConstantWorkgroupSize in nonsemantic_clspvreflection
    {13,IR(33, 3),IR(56085, 25),IR(1, 0)}, // SpecConstantGlobalOffset in nonsemantic_clspvreflection
    {14,IR(10, 1),IR(56110, 20),IR(1, 0)}, // SpecConstantWorkDim in nonsemantic_clspvreflection
    {15,IR(36, 2),IR(56130, 25),IR(1, 0)}, // PushConstantGlobalOffset in nonsemantic_clspvreflection
    {16,IR(36, 2),IR(56155, 30),IR(1, 0)}, // PushConstantEnqueuedLocalSize in nonsemantic_clspvreflection
    {17,IR(36, 2),IR(56185, 23),IR(1, 0)}, // PushConstantGlobalSize in nonsemantic_clspvreflection
    {18,IR(36, 2),IR(56208, 25),IR(1, 0)}, // PushConstantRegionOffset in nonsemantic_clspvreflection
    {19,IR(36, 2),IR(56233, 26),IR(1, 0)}, // PushConstantNumWorkgroups in nonsemantic_clspvreflection
    {20,IR(36, 2),IR(56259, 30),IR(1, 0)}, // PushConstantRegionGroupOffset in nonsemantic_clspvreflection
    {21,IR(33, 3),IR(56289, 26),IR(1, 0)}, // ConstantDataStorageBuffer in nonsemantic_clspvreflection
    {22,IR(33, 3),IR(56315, 20),IR(1, 0)}, // ConstantDataUniform in nonsemantic_clspvreflection
    {23,IR(33, 3),IR(9944, 15),IR(1, 0)}, // LiteralSampler in nonsemantic_clspvreflection
    {24,IR(296, 4),IR(56335, 30),IR(1, 0)}, // PropertyRequiredWorkgroupSize in nonsemantic_clspvreflection
    {25,IR(10, 1),IR(56365, 28),IR(1, 0)}, // SpecConstantSubgroupMaxSize in nonsemantic_clspvreflection
    {26,IR(605, 5),IR(56393, 28),IR(1, 0)}, // ArgumentPointerPushConstant in nonsemantic_clspvreflection
    {27,IR(569, 7),IR(56421, 23),IR(1, 0)}, // ArgumentPointerUniform in nonsemantic_clspvreflection
    {28,IR(33, 3),IR(56444, 35),IR(1, 0)}, // ProgramScopeVariablesStorageBuffer in nonsemantic_clspvreflection
    {29,IR(33, 3),IR(56479, 38),IR(1, 0)}, // ProgramScopeVariablePointerRelocation in nonsemantic_clspvreflection
    {30,IR(296, 4),IR(56517, 42),IR(1, 0)}, // ImageArgumentInfoChannelOrderPushConstant in nonsemantic_clspvreflection
    {31,IR(296, 4),IR(56559, 45),IR(1, 0)}, // ImageArgumentInfoChannelDataTypePushConstant in nonsemantic_clspvreflection
    {32,IR(547, 6),IR(56604, 37),IR(1, 0)}, // ImageArgumentInfoChannelOrderUniform in nonsemantic_clspvreflection
    {33,IR(547, 6),IR(56641, 40),IR(1, 0)}, // ImageArgumentInfoChannelDataTypeUniform in nonsemantic_clspvreflection
    {34,IR(605, 5),IR(56681, 27),IR(1, 0)}, // ArgumentStorageTexelBuffer in nonsemantic_clspvreflection
    {35,IR(605, 5),IR(56708, 27),IR(1, 0)}, // ArgumentUniformTexelBuffer in nonsemantic_clspvreflection
    {36,IR(33, 3),IR(56735, 32),IR(1, 0)}, // ConstantDataPointerPushConstant in nonsemantic_clspvreflection
    {37,IR(33, 3),IR(56767, 40),IR(1, 0)}, // ProgramScopeVariablePointerPushConstant in nonsemantic_clspvreflection
    {38,IR(375, 3),IR(56807, 11),IR(1, 0)}, // PrintfInfo in nonsemantic_clspvreflection
    {39,IR(33, 3),IR(56818, 26),IR(1, 0)}, // PrintfBufferStorageBuffer in nonsemantic_clspvreflection
    {40,IR(33, 3),IR(56844, 32),IR(1, 0)}, // PrintfBufferPointerPushConstant in nonsemantic_clspvreflection
    {41,IR(296, 4),IR(56876, 34),IR(1, 0)}, // NormalizedSamplerMaskPushConstant in nonsemantic_clspvreflection
    {42,IR(36, 2),IR(56910, 22),IR(1, 0)}, // WorkgroupVariableSize in nonsemantic_clspvreflection
    {1,IR(168, 2),IR(56932, 12),IR(1, 0)}, // DebugPrintf in nonsemantic_debugprintf
    {1,IR(36, 2),IR(56944, 11),IR(1, 0)}, // DebugGraph in nonsemantic_graph_debuginfo
    {2,IR(375, 3),IR(55132, 15),IR(1, 0)}, // DebugOperation in nonsemantic_graph_debuginfo
    {3,IR(948, 3),IR(56955, 12),IR(1, 0)}, // DebugTensor in nonsemantic_graph_debuginfo
    {0,IR(0, 0),IR(54334, 14),IR(1, 0)}, // DebugInfoNone in nonsemantic_shader_debuginfo
    {1,IR(296, 4),IR(54348, 21),IR(1, 0)}, // DebugCompilationUnit in nonsemantic_shader_debuginfo
    {2,IR(605, 5),IR(54421, 15),IR(1, 0)}, // DebugTypeBasic in nonsemantic_shader_debuginfo
    {3,IR(33, 3),IR(54470, 17),IR(1, 0)}, // DebugTypePointer in nonsemantic_shader_debuginfo
    {4,IR(36, 2),IR(54525, 19),IR(1, 0)}, // DebugTypeQualifier in nonsemantic_shader_debuginfo
    {5,IR(168, 2),IR(54544, 15),IR(1, 0)}, // DebugTypeArray in nonsemantic_shader_debuginfo
    {6,IR(36, 2),IR(54559, 16),IR(1, 0)}, // DebugTypeVector in nonsemantic_shader_debuginfo
    {7,IR(547, 6),IR(54575, 13),IR(1, 0)}, // DebugTypedef in nonsemantic_shader_debuginfo
    {8,IR(375, 3),IR(54588, 18),IR(1, 0)}, // DebugTypeFunction in nonsemantic_shader_debuginfo
    {9,IR(951, 9),IR(54606, 14),IR(1, 0)}, // DebugTypeEnum in nonsemantic_shader_debuginfo
    {10,IR(960, 10),IR(54658, 19),IR(1, 0)}, // DebugTypeComposite in nonsemantic_shader_debuginfo
    {11,IR(970, 9),IR(54677, 16),IR(1, 0)}, // DebugTypeMember in nonsemantic_shader_debuginfo
    {12,IR(296, 4),IR(54693, 21),IR(1, 0)}, // DebugTypeInheritance in nonsemantic_shader_debuginfo
    {13,IR(36, 2),IR(54714, 21),IR(1, 0)}, // DebugTypePtrToMember in nonsemantic_shader_debuginfo
    {14,IR(168, 2),IR(54735, 18),IR(1, 0)}, // DebugTypeTemplate in nonsemantic_shader_debuginfo
    {15,IR(547, 6),IR(54753, 27),IR(1, 0)}, // DebugTypeTemplateParameter in nonsemantic_shader_debuginfo
    {16,IR(687, 5),IR(54780, 35),IR(1, 0)}, // DebugTypeTemplateTemplateParameter in nonsemantic_shader_debuginfo
    {17,IR(979, 5),IR(54815, 31),IR(1, 0)}, // DebugTypeTemplateParameterPack in nonsemantic_shader_debuginfo
    {18,IR(825, 10),IR(54846, 20),IR(1, 0)}, // DebugGlobalVariable in nonsemantic_shader_debuginfo
    {19,IR(471, 8),IR(54866, 25),IR(1, 0)}, // DebugFunctionDeclaration in nonsemantic_shader_debuginfo
    {20,IR(825, 10),IR(54891, 14),IR(1, 0)}, // DebugFunction in nonsemantic_shader_debuginfo
    {21,IR(605, 5),IR(54905, 18),IR(1, 0)}, // DebugLexicalBlock in nonsemantic_shader_debuginfo
    {22,IR(33, 3),IR(54923, 31),IR(1, 0)}, // DebugLexicalBlockDiscriminator in nonsemantic_shader_debuginfo
    {23,IR(925, 2),IR(54954, 11),IR(1, 0)}, // DebugScope in nonsemantic_shader_debuginfo
    {24,IR(0, 0),IR(54965, 13),IR(1, 0)}, // DebugNoScope in nonsemantic_shader_debuginfo
    {25,IR(948, 3),IR(54978, 15),IR(1, 0)}, // DebugInlinedAt in nonsemantic_shader_debuginfo
    {26,IR(984, 8),IR(55035, 19),IR(1, 0)}, // DebugLocalVariable in nonsemantic_shader_debuginfo
    {27,IR(36, 2),IR(55054, 21),IR(1, 0)}, // DebugInlinedVariable in nonsemantic_shader_debuginfo
    {28,IR(992, 4),IR(55075, 13),IR(1, 0)}, // DebugDeclare in nonsemantic_shader_debuginfo
    {29,IR(992, 4),IR(55088, 11),IR(1, 0)}, // DebugValue in nonsemantic_shader_debuginfo
    {30,IR(168, 2),IR(55132, 15),IR(1, 0)}, // DebugOperation in nonsemantic_shader_debuginfo
    {31,IR(754, 1),IR(55147, 16),IR(1, 0)}, // DebugExpression in nonsemantic_shader_debuginfo
    {32,IR(592, 4),IR(55163, 14),IR(1, 0)}, // DebugMacroDef in nonsemantic_shader_debuginfo
    {33,IR(33, 3),IR(55177, 16),IR(1, 0)}, // DebugMacroUndef in nonsemantic_shader_debuginfo
    {34,IR(528, 7),IR(56967, 20),IR(1, 0)}, // DebugImportedEntity in nonsemantic_shader_debuginfo
    {35,IR(925, 2),IR(56987, 12),IR(1, 0)}, // DebugSource in nonsemantic_shader_debuginfo
    {101,IR(36, 2),IR(56999, 24),IR(1, 0)}, // DebugFunctionDefinition in nonsemantic_shader_debuginfo
    {102,IR(10, 1),IR(57023, 21),IR(1, 0)}, // DebugSourceContinued in nonsemantic_shader_debuginfo
    {103,IR(687, 5),IR(57044, 10),IR(1, 0)}, // DebugLine in nonsemantic_shader_debuginfo
    {104,IR(0, 0),IR(57054, 12),IR(1, 0)}, // DebugNoLine in nonsemantic_shader_debuginfo
    {105,IR(36, 2),IR(57066, 21),IR(1, 0)}, // DebugBuildIdentifier in nonsemantic_shader_debuginfo
    {106,IR(10, 1),IR(57087, 17),IR(1, 0)}, // DebugStoragePath in nonsemantic_shader_debuginfo
    {107,IR(605, 5),IR(57104, 16),IR(1, 0)}, // DebugEntryPoint in nonsemantic_shader_debuginfo
    {108,IR(33, 3),IR(57120, 16),IR(1, 0)}, // DebugTypeMatrix in nonsemantic_shader_debuginfo
    {109,IR(36, 2),IR(57136, 21),IR(1, 0)}, // DebugTypeVectorIdEXT in nonsemantic_shader_debuginfo
    {110,IR(687, 5),IR(57157, 30),IR(1, 0)}, // DebugTypeCooperativeMatrixKHR in nonsemantic_shader_debuginfo
    {1,IR(777, 9),IR(57187, 14),IR(1, 0)}, // Configuration in nonsemantic_vkspreflection
    {2,IR(10, 1),IR(57201, 13),IR(1, 0)}, // StartCounter in nonsemantic_vkspreflection
    {3,IR(10, 1),IR(57214, 12),IR(1, 0)}, // StopCounter in nonsemantic_vkspreflection
    {4,IR(296, 4),IR(57226, 14),IR(1, 0)}, // PushConstants in nonsemantic_vkspreflection
    {5,IR(33, 3),IR(57240, 23),IR(1, 0)}, // SpecializationMapEntry in nonsemantic_vkspreflection
    {6,IR(996, 15),IR(57263, 20),IR(1, 0)}, // DescriptorSetBuffer in nonsemantic_vkspreflection
    {7,IR(1011, 33),IR(57283, 19),IR(1, 0)}, // DescriptorSetImage in nonsemantic_vkspreflection
    {8,IR(1044, 19),IR(57302, 21),IR(1, 0)}, // DescriptorSetSampler in nonsemantic_vkspreflection
    {0,IR(0, 0),IR(54334, 14),IR(1, 0)}, // DebugInfoNone in opencl_debuginfo_100
    {1,IR(1063, 4),IR(54348, 21),IR(1, 0)}, // DebugCompilationUnit in opencl_debuginfo_100
    {2,IR(1067, 3),IR(54421, 15),IR(1, 0)}, // DebugTypeBasic in opencl_debuginfo_100
    {3,IR(1070, 3),IR(54470, 17),IR(1, 0)}, // DebugTypePointer in opencl_debuginfo_100
    {4,IR(1073, 2),IR(54525, 19),IR(1, 0)}, // DebugTypeQualifier in opencl_debuginfo_100
    {5,IR(168, 2),IR(54544, 15),IR(1, 0)}, // DebugTypeArray in opencl_debuginfo_100
    {6,IR(261, 2),IR(54559, 16),IR(1, 0)}, // DebugTypeVector in opencl_debuginfo_100
    {7,IR(843, 6),IR(54575, 13),IR(1, 0)}, // DebugTypedef in opencl_debuginfo_100
    {8,IR(1075, 3),IR(54588, 18),IR(1, 0)}, // DebugTypeFunction in opencl_debuginfo_100
    {9,IR(1078, 9),IR(54606, 14),IR(1, 0)}, // DebugTypeEnum in opencl_debuginfo_100
    {10,IR(1087, 10),IR(54658, 19),IR(1, 0)}, // DebugTypeComposite in opencl_debuginfo_100
    {11,IR(1097, 10),IR(54677, 16),IR(1, 0)}, // DebugTypeMember in opencl_debuginfo_100
    {12,IR(1107, 5),IR(54693, 21),IR(1, 0)}, // DebugTypeInheritance in opencl_debuginfo_100
    {13,IR(36, 2),IR(54714, 21),IR(1, 0)}, // DebugTypePtrToMember in opencl_debuginfo_100
    {14,IR(168, 2),IR(54735, 18),IR(1, 0)}, // DebugTypeTemplate in opencl_debuginfo_100
    {15,IR(882, 6),IR(54753, 27),IR(1, 0)}, // DebugTypeTemplateParameter in opencl_debuginfo_100
    {16,IR(888, 5),IR(54780, 35),IR(1, 0)}, // DebugTypeTemplateTemplateParameter in opencl_debuginfo_100
    {17,IR(893, 5),IR(54815, 31),IR(1, 0)}, // DebugTypeTemplateParameterPack in opencl_debuginfo_100
    {18,IR(1097, 10),IR(54846, 20),IR(1, 0)}, // DebugGlobalVariable in opencl_debuginfo_100
    {19,IR(1112, 8),IR(54866, 25),IR(1, 0)}, // DebugFunctionDeclaration in opencl_debuginfo_100
    {20,IR(1120, 11),IR(54891, 14),IR(1, 0)}, // DebugFunction in opencl_debuginfo_100
    {21,IR(917, 5),IR(54905, 18),IR(1, 0)}, // DebugLexicalBlock in opencl_debuginfo_100
    {22,IR(922, 3),IR(54923, 31),IR(1, 0)}, // DebugLexicalBlockDiscriminator in opencl_debuginfo_100
    {23,IR(925, 2),IR(54954, 11),IR(1, 0)}, // DebugScope in opencl_debuginfo_100
    {24,IR(0, 0),IR(54965, 13),IR(1, 0)}, // DebugNoScope in opencl_debuginfo_100
    {25,IR(927, 3),IR(54978, 15),IR(1, 0)}, // DebugInlinedAt in opencl_debuginfo_100
    {26,IR(1131, 8),IR(55035, 19),IR(1, 0)}, // DebugLocalVariable in opencl_debuginfo_100
    {27,IR(36, 2),IR(55054, 21),IR(1, 0)}, // DebugInlinedVariable in opencl_debuginfo_100
    {28,IR(33, 3),IR(55075, 13),IR(1, 0)}, // DebugDeclare in opencl_debuginfo_100
    {29,IR(992, 4),IR(55088, 11),IR(1, 0)}, // DebugValue in opencl_debuginfo_100
    {30,IR(1139, 2),IR(55132, 15),IR(1, 0)}, // DebugOperation in opencl_debuginfo_100
    {31,IR(754, 1),IR(55147, 16),IR(1, 0)}, // DebugExpression in opencl_debuginfo_100
    {32,IR(939, 4),IR(55163, 14),IR(1, 0)}, // DebugMacroDef in opencl_debuginfo_100
    {33,IR(922, 3),IR(55177, 16),IR(1, 0)}, // DebugMacroUndef in opencl_debuginfo_100
    {34,IR(1141, 7),IR(56967, 20),IR(1, 0)}, // DebugImportedEntity in opencl_debuginfo_100
    {35,IR(925, 2),IR(56987, 12),IR(1, 0)}, // DebugSource in opencl_debuginfo_100
    {36,IR(1148, 8),IR(57623, 17),IR(1, 0)}, // DebugModuleINTEL in opencl_debuginfo_100
    {0,IR(10, 1),IR(57640, 5),IR(1, 0)}, // acos in opencl_std_100
    {1,IR(10, 1),IR(57645, 6),IR(1, 0)}, // acosh in opencl_std_100
    {2,IR(10, 1),IR(57651, 7),IR(1, 0)}, // acospi in opencl_std_100
    {3,IR(10, 1),IR(57658, 5),IR(1, 0)}, // asin in opencl_std_100
    {4,IR(10, 1),IR(57663, 6),IR(1, 0)}, // asinh in opencl_std_100
    {5,IR(10, 1),IR(57669, 7),IR(1, 0)}, // asinpi in opencl_std_100
    {6,IR(10, 1),IR(57676, 5),IR(1, 0)}, // atan in opencl_std_100
    {7,IR(36, 2),IR(57681, 6),IR(1, 0)}, // atan2 in opencl_std_100
    {8,IR(10, 1),IR(57687, 6),IR(1, 0)}, // atanh in opencl_std_100
    {9,IR(10, 1),IR(57693, 7),IR(1, 0)}, // atanpi in opencl_std_100
    {10,IR(36, 2),IR(57700, 8),IR(1, 0)}, // atan2pi in opencl_std_100
    {11,IR(10, 1),IR(57708, 5),IR(1, 0)}, // cbrt in opencl_std_100
    {12,IR(10, 1),IR(57713, 5),IR(1, 0)}, // ceil in opencl_std_100
    {13,IR(36, 2),IR(57718, 9),IR(1, 0)}, // copysign in opencl_std_100
    {14,IR(10, 1),IR(57727, 4),IR(1, 0)}, // cos in opencl_std_100
    {15,IR(10, 1),IR(57731, 5),IR(1, 0)}, // cosh in opencl_std_100
    {16,IR(10, 1),IR(57736, 6),IR(1, 0)}, // cospi in opencl_std_100
    {17,IR(10, 1),IR(57742, 5),IR(1, 0)}, // erfc in opencl_std_100
    {18,IR(10, 1),IR(57747, 4),IR(1, 0)}, // erf in opencl_std_100
    {19,IR(10, 1),IR(57751, 4),IR(1, 0)}, // exp in opencl_std_100
    {20,IR(10, 1),IR(57755, 5),IR(1, 0)}, // exp2 in opencl_std_100
    {21,IR(10, 1),IR(57760, 6),IR(1, 0)}, // exp10 in opencl_std_100
    {22,IR(10, 1),IR(57766, 6),IR(1, 0)}, // expm1 in opencl_std_100
    {23,IR(10, 1),IR(57772, 5),IR(1, 0)}, // fabs in opencl_std_100
    {24,IR(36, 2),IR(57777, 5),IR(1, 0)}, // fdim in opencl_std_100
    {25,IR(10, 1),IR(57782, 6),IR(1, 0)}, // floor in opencl_std_100
    {26,IR(33, 3),IR(57788, 4),IR(1, 0)}, // fma in opencl_std_100
    {27,IR(36, 2),IR(57792, 5),IR(1, 0)}, // fmax in opencl_std_100
    {28,IR(36, 2),IR(57797, 5),IR(1, 0)}, // fmin in opencl_std_100
    {29,IR(36, 2),IR(57802, 5),IR(1, 0)}, // fmod in opencl_std_100
    {30,IR(36, 2),IR(57807, 6),IR(1, 0)}, // fract in opencl_std_100
    {31,IR(36, 2),IR(57813, 6),IR(1, 0)}, // frexp in opencl_std_100
    {32,IR(36, 2),IR(57819, 6),IR(1, 0)}, // hypot in opencl_std_100
    {33,IR(10, 1),IR(57825, 6),IR(1, 0)}, // ilogb in opencl_std_100
    {34,IR(36, 2),IR(57831, 6),IR(1, 0)}, // ldexp in opencl_std_100
    {35,IR(10, 1),IR(57837, 7),IR(1, 0)}, // lgamma in opencl_std_100
    {36,IR(36, 2),IR(57844, 9),IR(1, 0)}, // lgamma_r in opencl_std_100
    {37,IR(10, 1),IR(57853, 4),IR(1, 0)}, // log in opencl_std_100
    {38,IR(10, 1),IR(57857, 5),IR(1, 0)}, // log2 in opencl_std_100
    {39,IR(10, 1),IR(57862, 6),IR(1, 0)}, // log10 in opencl_std_100
    {40,IR(10, 1),IR(57868, 6),IR(1, 0)}, // log1p in opencl_std_100
    {41,IR(10, 1),IR(57874, 5),IR(1, 0)}, // logb in opencl_std_100
    {42,IR(33, 3),IR(57879, 4),IR(1, 0)}, // mad in opencl_std_100
    {43,IR(36, 2),IR(57883, 7),IR(1, 0)}, // maxmag in opencl_std_100
    {44,IR(36, 2),IR(57890, 7),IR(1, 0)}, // minmag in opencl_std_100
    {45,IR(36, 2),IR(57897, 5),IR(1, 0)}, // modf in opencl_std_100
    {46,IR(10, 1),IR(57902, 4),IR(1, 0)}, // nan in opencl_std_100
    {47,IR(36, 2),IR(57906, 10),IR(1, 0)}, // nextafter in opencl_std_100
    {48,IR(36, 2),IR(57916, 4),IR(1, 0)}, // pow in opencl_std_100
    {49,IR(36, 2),IR(57920, 5),IR(1, 0)}, // pown in opencl_std_100
    {50,IR(36, 2),IR(57925, 5),IR(1, 0)}, // powr in opencl_std_100
    {51,IR(36, 2),IR(57930, 10),IR(1, 0)}, // remainder in opencl_std_100
    {52,IR(33, 3),IR(57940, 7),IR(1, 0)}, // remquo in opencl_std_100
    {53,IR(10, 1),IR(57947, 5),IR(1, 0)}, // rint in opencl_std_100
    {54,IR(36, 2),IR(57952, 6),IR(1, 0)}, // rootn in opencl_std_100
    {55,IR(10, 1),IR(57958, 6),IR(1, 0)}, // round in opencl_std_100
    {56,IR(10, 1),IR(57964, 6),IR(1, 0)}, // rsqrt in opencl_std_100
    {57,IR(10, 1),IR(57970, 4),IR(1, 0)}, // sin in opencl_std_100
    {58,IR(36, 2),IR(57974, 7),IR(1, 0)}, // sincos in opencl_std_100
    {59,IR(10, 1),IR(57981, 5),IR(1, 0)}, // sinh in opencl_std_100
    {60,IR(10, 1),IR(57986, 6),IR(1, 0)}, // sinpi in opencl_std_100
    {61,IR(10, 1),IR(57992, 5),IR(1, 0)}, // sqrt in opencl_std_100
    {62,IR(10, 1),IR(57997, 4),IR(1, 0)}, // tan in opencl_std_100
    {63,IR(10, 1),IR(58001, 5),IR(1, 0)}, // tanh in opencl_std_100
    {64,IR(10, 1),IR(58006, 6),IR(1, 0)}, // tanpi in opencl_std_100
    {65,IR(10, 1),IR(58012, 7),IR(1, 0)}, // tgamma in opencl_std_100
    {66,IR(10, 1),IR(58019, 6),IR(1, 0)}, // trunc in opencl_std_100
    {67,IR(10, 1),IR(58025, 9),IR(1, 0)}, // half_cos in opencl_std_100
    {68,IR(36, 2),IR(58034, 12),IR(1, 0)}, // half_divide in opencl_std_100
    {69,IR(10, 1),IR(58046, 9),IR(1, 0)}, // half_exp in opencl_std_100
    {70,IR(10, 1),IR(58055, 10),IR(1, 0)}, // half_exp2 in opencl_std_100
    {71,IR(10, 1),IR(58065, 11),IR(1, 0)}, // half_exp10 in opencl_std_100
    {72,IR(10, 1),IR(58076, 9),IR(1, 0)}, // half_log in opencl_std_100
    {73,IR(10, 1),IR(58085, 10),IR(1, 0)}, // half_log2 in opencl_std_100
    {74,IR(10, 1),IR(58095, 11),IR(1, 0)}, // half_log10 in opencl_std_100
    {75,IR(36, 2),IR(58106, 10),IR(1, 0)}, // half_powr in opencl_std_100
    {76,IR(10, 1),IR(58116, 11),IR(1, 0)}, // half_recip in opencl_std_100
    {77,IR(10, 1),IR(58127, 11),IR(1, 0)}, // half_rsqrt in opencl_std_100
    {78,IR(10, 1),IR(58138, 9),IR(1, 0)}, // half_sin in opencl_std_100
    {79,IR(10, 1),IR(58147, 10),IR(1, 0)}, // half_sqrt in opencl_std_100
    {80,IR(10, 1),IR(58157, 9),IR(1, 0)}, // half_tan in opencl_std_100
    {81,IR(10, 1),IR(58166, 11),IR(1, 0)}, // native_cos in opencl_std_100
    {82,IR(36, 2),IR(58177, 14),IR(1, 0)}, // native_divide in opencl_std_100
    {83,IR(10, 1),IR(58191, 11),IR(1, 0)}, // native_exp in opencl_std_100
    {84,IR(10, 1),IR(58202, 12),IR(1, 0)}, // native_exp2 in opencl_std_100
    {85,IR(10, 1),IR(58214, 13),IR(1, 0)}, // native_exp10 in opencl_std_100
    {86,IR(10, 1),IR(58227, 11),IR(1, 0)}, // native_log in opencl_std_100
    {87,IR(10, 1),IR(58238, 12),IR(1, 0)}, // native_log2 in opencl_std_100
    {88,IR(10, 1),IR(58250, 13),IR(1, 0)}, // native_log10 in opencl_std_100
    {89,IR(36, 2),IR(58263, 12),IR(1, 0)}, // native_powr in opencl_std_100
    {90,IR(10, 1),IR(58275, 13),IR(1, 0)}, // native_recip in opencl_std_100
    {91,IR(10, 1),IR(58288, 13),IR(1, 0)}, // native_rsqrt in opencl_std_100
    {92,IR(10, 1),IR(58301, 11),IR(1, 0)}, // native_sin in opencl_std_100
    {93,IR(10, 1),IR(58312, 12),IR(1, 0)}, // native_sqrt in opencl_std_100
    {94,IR(10, 1),IR(58324, 11),IR(1, 0)}, // native_tan in opencl_std_100
    {95,IR(33, 3),IR(58335, 7),IR(1, 0)}, // fclamp in opencl_std_100
    {96,IR(10, 1),IR(58342, 8),IR(1, 0)}, // degrees in opencl_std_100
    {97,IR(36, 2),IR(58350, 12),IR(1, 0)}, // fmax_common in opencl_std_100
    {98,IR(36, 2),IR(58362, 12),IR(1, 0)}, // fmin_common in opencl_std_100
    {99,IR(33, 3),IR(58374, 4),IR(1, 0)}, // mix in opencl_std_100
    {100,IR(10, 1),IR(58378, 8),IR(1, 0)}, // radians in opencl_std_100
    {101,IR(36, 2),IR(58386, 5),IR(1, 0)}, // step in opencl_std_100
    {102,IR(33, 3),IR(58391, 11),IR(1, 0)}, // smoothstep in opencl_std_100
    {103,IR(10, 1),IR(58402, 5),IR(1, 0)}, // sign in opencl_std_100
    {104,IR(36, 2),IR(58407, 6),IR(1, 0)}, // cross in opencl_std_100
    {105,IR(36, 2),IR(58413, 9),IR(1, 0)}, // distance in opencl_std_100
    {106,IR(10, 1),IR(58422, 7),IR(1, 0)}, // length in opencl_std_100
    {107,IR(10, 1),IR(58429, 10),IR(1, 0)}, // normalize in opencl_std_100
    {108,IR(36, 2),IR(58439, 14),IR(1, 0)}, // fast_distance in opencl_std_100
    {109,IR(10, 1),IR(58453, 12),IR(1, 0)}, // fast_length in opencl_std_100
    {110,IR(10, 1),IR(58465, 15),IR(1, 0)}, // fast_normalize in opencl_std_100
    {141,IR(10, 1),IR(58480, 6),IR(1, 0)}, // s_abs in opencl_std_100
    {142,IR(36, 2),IR(58486, 11),IR(1, 0)}, // s_abs_diff in opencl_std_100
    {143,IR(36, 2),IR(58497, 10),IR(1, 0)}, // s_add_sat in opencl_std_100
    {144,IR(36, 2),IR(58507, 10),IR(1, 0)}, // u_add_sat in opencl_std_100
    {145,IR(36, 2),IR(58517, 7),IR(1, 0)}, // s_hadd in opencl_std_100
    {146,IR(36, 2),IR(58524, 7),IR(1, 0)}, // u_hadd in opencl_std_100
    {147,IR(36, 2),IR(58531, 8),IR(1, 0)}, // s_rhadd in opencl_std_100
    {148,IR(36, 2),IR(58539, 8),IR(1, 0)}, // u_rhadd in opencl_std_100
    {149,IR(33, 3),IR(58547, 8),IR(1, 0)}, // s_clamp in opencl_std_100
    {150,IR(33, 3),IR(58555, 8),IR(1, 0)}, // u_clamp in opencl_std_100
    {151,IR(10, 1),IR(58563, 4),IR(1, 0)}, // clz in opencl_std_100
    {152,IR(10, 1),IR(58567, 4),IR(1, 0)}, // ctz in opencl_std_100
    {153,IR(33, 3),IR(58571, 9),IR(1, 0)}, // s_mad_hi in opencl_std_100
    {154,IR(33, 3),IR(58580, 10),IR(1, 0)}, // u_mad_sat in opencl_std_100
    {155,IR(33, 3),IR(58590, 10),IR(1, 0)}, // s_mad_sat in opencl_std_100
    {156,IR(36, 2),IR(58600, 6),IR(1, 0)}, // s_max in opencl_std_100
    {157,IR(36, 2),IR(58606, 6),IR(1, 0)}, // u_max in opencl_std_100
    {158,IR(36, 2),IR(58612, 6),IR(1, 0)}, // s_min in opencl_std_100
    {159,IR(36, 2),IR(58618, 6),IR(1, 0)}, // u_min in opencl_std_100
    {160,IR(36, 2),IR(58624, 9),IR(1, 0)}, // s_mul_hi in opencl_std_100
    {161,IR(36, 2),IR(58633, 7),IR(1, 0)}, // rotate in opencl_std_100
    {162,IR(36, 2),IR(58640, 10),IR(1, 0)}, // s_sub_sat in opencl_std_100
    {163,IR(36, 2),IR(58650, 10),IR(1, 0)}, // u_sub_sat in opencl_std_100
    {164,IR(36, 2),IR(58660, 11),IR(1, 0)}, // u_upsample in opencl_std_100
    {165,IR(36, 2),IR(58671, 11),IR(1, 0)}, // s_upsample in opencl_std_100
    {166,IR(10, 1),IR(58682, 9),IR(1, 0)}, // popcount in opencl_std_100
    {167,IR(33, 3),IR(58691, 8),IR(1, 0)}, // s_mad24 in opencl_std_100
    {168,IR(33, 3),IR(58699, 8),IR(1, 0)}, // u_mad24 in opencl_std_100
    {169,IR(36, 2),IR(58707, 8),IR(1, 0)}, // s_mul24 in opencl_std_100
    {170,IR(36, 2),IR(58715, 8),IR(1, 0)}, // u_mul24 in opencl_std_100
    {171,IR(1156, 3),IR(58723, 7),IR(1, 0)}, // vloadn in opencl_std_100
    {172,IR(33, 3),IR(58730, 8),IR(1, 0)}, // vstoren in opencl_std_100
    {173,IR(36, 2),IR(58738, 11),IR(1, 0)}, // vload_half in opencl_std_100
    {174,IR(1156, 3),IR(58749, 12),IR(1, 0)}, // vload_halfn in opencl_std_100
    {175,IR(33, 3),IR(58761, 12),IR(1, 0)}, // vstore_half in opencl_std_100
    {176,IR(1159, 4),IR(58773, 14),IR(1, 0)}, // vstore_half_r in opencl_std_100
    {177,IR(33, 3),IR(58787, 13),IR(1, 0)}, // vstore_halfn in opencl_std_100
    {178,IR(1159, 4),IR(58800, 15),IR(1, 0)}, // vstore_halfn_r in opencl_std_100
    {179,IR(1156, 3),IR(58815, 13),IR(1, 0)}, // vloada_halfn in opencl_std_100
    {180,IR(33, 3),IR(58828, 14),IR(1, 0)}, // vstorea_halfn in opencl_std_100
    {181,IR(1159, 4),IR(58842, 16),IR(1, 0)}, // vstorea_halfn_r in opencl_std_100
    {182,IR(36, 2),IR(58858, 8),IR(1, 0)}, // shuffle in opencl_std_100
    {183,IR(33, 3),IR(58866, 9),IR(1, 0)}, // shuffle2 in opencl_std_100
    {184,IR(168, 2),IR(58875, 7),IR(1, 0)}, // printf in opencl_std_100
    {185,IR(36, 2),IR(58882, 9),IR(1, 0)}, // prefetch in opencl_std_100
    {186,IR(33, 3),IR(58891, 10),IR(1, 0)}, // bitselect in opencl_std_100
    {187,IR(33, 3),IR(58901, 7),IR(1, 0)}, // select in opencl_std_100
    {201,IR(10, 1),IR(58908, 6),IR(1, 0)}, // u_abs in opencl_std_100
    {202,IR(36, 2),IR(58914, 11),IR(1, 0)}, // u_abs_diff in opencl_std_100
    {203,IR(36, 2),IR(58925, 9),IR(1, 0)}, // u_mul_hi in opencl_std_100
    {204,IR(33, 3),IR(58934, 9),IR(1, 0)}, // u_mad_hi in opencl_std_100
    {1,IR(10, 1),IR(58943, 17),IR(1, 0)}, // CubeFaceIndexAMD in spv_amd_gcn_shader
    {2,IR(10, 1),IR(58960, 17),IR(1, 0)}, // CubeFaceCoordAMD in spv_amd_gcn_shader
    {3,IR(0, 0),IR(58977, 8),IR(1, 0)}, // TimeAMD in spv_amd_gcn_shader
    {1,IR(36, 2),IR(58985, 22),IR(1, 0)}, // SwizzleInvocationsAMD in spv_amd_shader_ballot
    {2,IR(36, 2),IR(59007, 28),IR(1, 0)}, // SwizzleInvocationsMaskedAMD in spv_amd_shader_ballot
    {3,IR(33, 3),IR(59035, 19),IR(1, 0)}, // WriteInvocationAMD in spv_amd_shader_ballot
    {4,IR(10, 1),IR(59054, 9),IR(1, 0)}, // MbcntAMD in spv_amd_shader_ballot
    {1,IR(36, 2),IR(59063, 23),IR(1, 0)}, // InterpolateAtVertexAMD in spv_amd_shader_explicit_vertex_parameter
    {1,IR(33, 3),IR(59086, 9),IR(1, 0)}, // FMin3AMD in spv_amd_shader_trinary_minmax
    {2,IR(33, 3),IR(59095, 9),IR(1, 0)}, // UMin3AMD in spv_amd_shader_trinary_minmax
    {3,IR(33, 3),IR(59104, 9),IR(1, 0)}, // SMin3AMD in spv_amd_shader_trinary_minmax
    {4,IR(33, 3),IR(59113, 9),IR(1, 0)}, // FMax3AMD in spv_amd_shader_trinary_minmax
    {5,IR(33, 3),IR(59122, 9),IR(1, 0)}, // UMax3AMD in spv_amd_shader_trinary_minmax
    {6,IR(33, 3),IR(59131, 9),IR(1, 0)}, // SMax3AMD in spv_amd_shader_trinary_minmax
    {7,IR(33, 3),IR(59140, 9),IR(1, 0)}, // FMid3AMD in spv_amd_shader_trinary_minmax
    {8,IR(33, 3),IR(59149, 9),IR(1, 0)}, // UMid3AMD in spv_amd_shader_trinary_minmax
    {9,IR(33, 3),IR(59158, 9),IR(1, 0)}, // SMid3AMD in spv_amd_shader_trinary_minmax
    {0,IR(33, 3),IR(59167, 7),IR(1, 0)}, // ARGMAX in tosa_001000_1
    {1,IR(528, 7),IR(59174, 11),IR(1, 0)}, // AVG_POOL2D in tosa_001000_1
    {2,IR(767, 10),IR(59185, 7),IR(1, 0)}, // CONV2D in tosa_001000_1
    {3,IR(767, 10),IR(59192, 7),IR(1, 0)}, // CONV3D in tosa_001000_1
    {4,IR(767, 10),IR(59199, 17),IR(1, 0)}, // DEPTHWISE_CONV2D in tosa_001000_1
    {5,IR(296, 4),IR(59216, 6),IR(1, 0)}, // FFT2D in tosa_001000_1
    {6,IR(296, 4),IR(59222, 7),IR(1, 0)}, // MATMUL in tosa_001000_1
    {7,IR(687, 5),IR(59229, 11),IR(1, 0)}, // MAX_POOL2D in tosa_001000_1
    {8,IR(36, 2),IR(59240, 7),IR(1, 0)}, // RFFT2D in tosa_001000_1
    {9,IR(777, 9),IR(59247, 17),IR(1, 0)}, // TRANSPOSE_CONV2D in tosa_001000_1
    {10,IR(296, 4),IR(59264, 6),IR(1, 0)}, // CLAMP in tosa_001000_1
    {11,IR(10, 1),IR(59270, 4),IR(1, 0)}, // ERF in tosa_001000_1
    {12,IR(10, 1),IR(59274, 8),IR(1, 0)}, // SIGMOID in tosa_001000_1
    {13,IR(10, 1),IR(59282, 5),IR(1, 0)}, // TANH in tosa_001000_1
    {14,IR(36, 2),IR(59287, 4),IR(1, 0)}, // ADD in tosa_001000_1
    {15,IR(33, 3),IR(59291, 23),IR(1, 0)}, // ARITHMETIC_RIGHT_SHIFT in tosa_001000_1
    {16,IR(36, 2),IR(59314, 12),IR(1, 0)}, // BITWISE_AND in tosa_001000_1
    {17,IR(36, 2),IR(59326, 11),IR(1, 0)}, // BITWISE_OR in tosa_001000_1
    {18,IR(36, 2),IR(59337, 12),IR(1, 0)}, // BITWISE_XOR in tosa_001000_1
    {19,IR(36, 2),IR(59349, 7),IR(1, 0)}, // INTDIV in tosa_001000_1
    {20,IR(36, 2),IR(59356, 12),IR(1, 0)}, // LOGICAL_AND in tosa_001000_1
    {21,IR(36, 2),IR(59368, 19),IR(1, 0)}, // LOGICAL_LEFT_SHIFT in tosa_001000_1
    {22,IR(36, 2),IR(59387, 20),IR(1, 0)}, // LOGICAL_RIGHT_SHIFT in tosa_001000_1
    {23,IR(36, 2),IR(59407, 11),IR(1, 0)}, // LOGICAL_OR in tosa_001000_1
    {24,IR(36, 2),IR(59418, 12),IR(1, 0)}, // LOGICAL_XOR in tosa_001000_1
    {25,IR(33, 3),IR(59430, 8),IR(1, 0)}, // MAXIMUM in tosa_001000_1
    {26,IR(33, 3),IR(59438, 8),IR(1, 0)}, // MINIMUM in tosa_001000_1
    {27,IR(33, 3),IR(59446, 4),IR(1, 0)}, // MUL in tosa_001000_1
    {28,IR(36, 2),IR(59450, 4),IR(1, 0)}, // POW in tosa_001000_1
    {29,IR(36, 2),IR(59454, 4),IR(1, 0)}, // SUB in tosa_001000_1
    {30,IR(36, 2),IR(59458, 6),IR(1, 0)}, // TABLE in tosa_001000_1
    {31,IR(10, 1),IR(59464, 4),IR(1, 0)}, // ABS in tosa_001000_1
    {32,IR(10, 1),IR(59468, 12),IR(1, 0)}, // BITWISE_NOT in tosa_001000_1
    {33,IR(10, 1),IR(59480, 5),IR(1, 0)}, // CEIL in tosa_001000_1
    {34,IR(10, 1),IR(59485, 4),IR(1, 0)}, // CLZ in tosa_001000_1
    {35,IR(10, 1),IR(59489, 4),IR(1, 0)}, // COS in tosa_001000_1
    {36,IR(10, 1),IR(59493, 4),IR(1, 0)}, // EXP in tosa_001000_1
    {37,IR(10, 1),IR(59497, 6),IR(1, 0)}, // FLOOR in tosa_001000_1
    {38,IR(10, 1),IR(59503, 4),IR(1, 0)}, // LOG in tosa_001000_1
    {39,IR(10, 1),IR(59507, 12),IR(1, 0)}, // LOGICAL_NOT in tosa_001000_1
    {40,IR(33, 3),IR(59519, 7),IR(1, 0)}, // NEGATE in tosa_001000_1
    {41,IR(10, 1),IR(59526, 11),IR(1, 0)}, // RECIPROCAL in tosa_001000_1
    {42,IR(10, 1),IR(59537, 6),IR(1, 0)}, // RSQRT in tosa_001000_1
    {43,IR(10, 1),IR(59543, 4),IR(1, 0)}, // SIN in tosa_001000_1
    {44,IR(33, 3),IR(59547, 7),IR(1, 0)}, // SELECT in tosa_001000_1
    {45,IR(36, 2),IR(59554, 6),IR(1, 0)}, // EQUAL in tosa_001000_1
    {46,IR(36, 2),IR(59560, 8),IR(1, 0)}, // GREATER in tosa_001000_1
    {47,IR(36, 2),IR(59568, 14),IR(1, 0)}, // GREATER_EQUAL in tosa_001000_1
    {48,IR(36, 2),IR(59582, 11),IR(1, 0)}, // REDUCE_ALL in tosa_001000_1
    {49,IR(36, 2),IR(59593, 11),IR(1, 0)}, // REDUCE_ANY in tosa_001000_1
    {50,IR(33, 3),IR(59604, 11),IR(1, 0)}, // REDUCE_MAX in tosa_001000_1
    {51,IR(33, 3),IR(59615, 11),IR(1, 0)}, // REDUCE_MIN in tosa_001000_1
    {52,IR(36, 2),IR(59626, 15),IR(1, 0)}, // REDUCE_PRODUCT in tosa_001000_1
    {53,IR(36, 2),IR(59641, 11),IR(1, 0)}, // REDUCE_SUM in tosa_001000_1
    {54,IR(168, 2),IR(59652, 7),IR(1, 0)}, // CONCAT in tosa_001000_1
    {55,IR(33, 3),IR(59659, 4),IR(1, 0)}, // PAD in tosa_001000_1
    {56,IR(36, 2),IR(59663, 8),IR(1, 0)}, // RESHAPE in tosa_001000_1
    {57,IR(36, 2),IR(59671, 8),IR(1, 0)}, // REVERSE in tosa_001000_1
    {58,IR(33, 3),IR(59679, 6),IR(1, 0)}, // SLICE in tosa_001000_1
    {59,IR(36, 2),IR(59685, 5),IR(1, 0)}, // TILE in tosa_001000_1
    {60,IR(36, 2),IR(59690, 10),IR(1, 0)}, // TRANSPOSE in tosa_001000_1
    {61,IR(36, 2),IR(59700, 7),IR(1, 0)}, // GATHER in tosa_001000_1
    {62,IR(33, 3),IR(59707, 8),IR(1, 0)}, // SCATTER in tosa_001000_1
    {63,IR(687, 5),IR(59715, 7),IR(1, 0)}, // RESIZE in tosa_001000_1
    {64,IR(10, 1),IR(59722, 5),IR(1, 0)}, // CAST in tosa_001000_1
    {65,IR(767, 10),IR(59727, 8),IR(1, 0)}, // RESCALE in tosa_001000_1
}};

IndexRange ExtInstByValueRangeForKind(spv_ext_inst_type_t type) {
  switch(type) {
    case SPV_EXT_INST_TYPE_ARM_EXPERIMENTAL_ML_OPERATIONS: return IR(0, 1);
    case SPV_EXT_INST_TYPE_ARM_MOTION_ENGINE_100: return IR(1, 3);
    case SPV_EXT_INST_TYPE_DEBUGINFO: return IR(4, 34);
    case SPV_EXT_INST_TYPE_GLSL_STD_450: return IR(38, 81);
    case SPV_EXT_INST_TYPE_NONSEMANTIC_CLSPVREFLECTION: return IR(119, 42);
    case SPV_EXT_INST_TYPE_NONSEMANTIC_DEBUGPRINTF: return IR(161, 1);
    case SPV_EXT_INST_TYPE_NONSEMANTIC_GRAPH_DEBUGINFO: return IR(162, 3);
    case SPV_EXT_INST_TYPE_NONSEMANTIC_SHADER_DEBUGINFO_100: return IR(165, 46);
    case SPV_EXT_INST_TYPE_NONSEMANTIC_VKSPREFLECTION: return IR(211, 8);
    case SPV_EXT_INST_TYPE_OPENCL_DEBUGINFO_100: return IR(219, 37);
    case SPV_EXT_INST_TYPE_OPENCL_STD: return IR(256, 162);
    case SPV_EXT_INST_TYPE_SPV_AMD_GCN_SHADER: return IR(418, 3);
    case SPV_EXT_INST_TYPE_SPV_AMD_SHADER_BALLOT: return IR(421, 4);
    case SPV_EXT_INST_TYPE_SPV_AMD_SHADER_EXPLICIT_VERTEX_PARAMETER: return IR(425, 1);
    case SPV_EXT_INST_TYPE_SPV_AMD_SHADER_TRINARY_MINMAX: return IR(426, 9);
    case SPV_EXT_INST_TYPE_TOSA_001000_1: return IR(435, 66);
    default: break;
  }
  return IR(0,0);
}

// Extended instruction opcode names sorted by extended instruction kind, then opcode name.
// The fields in order are:
//   name
//   index into kExtInstByValue
static const std::array<NameIndex, 501> kExtInstNames{{
    {IR(54300, 5), 0}, // CALL in arm_experimental_ml_operations
    {IR(54305, 8), 1}, // MIN_SAD in arm_motion_engine_100
    {IR(54313, 13), 2}, // MIN_SAD_COST in arm_motion_engine_100
    {IR(54326, 8), 3}, // RAW_SAD in arm_motion_engine_100
    {IR(54348, 21), 5}, // DebugCompilationUnit in debuginfo
    {IR(55075, 13), 32}, // DebugDeclare in debuginfo
    {IR(55147, 16), 35}, // DebugExpression in debuginfo
    {IR(54891, 14), 24}, // DebugFunction in debuginfo
    {IR(54866, 25), 23}, // DebugFunctionDeclaration in debuginfo
    {IR(54846, 20), 22}, // DebugGlobalVariable in debuginfo
    {IR(54334, 14), 4}, // DebugInfoNone in debuginfo
    {IR(54978, 15), 29}, // DebugInlinedAt in debuginfo
    {IR(55054, 21), 31}, // DebugInlinedVariable in debuginfo
    {IR(54905, 18), 25}, // DebugLexicalBlock in debuginfo
    {IR(54923, 31), 26}, // DebugLexicalBlockDiscriminator in debuginfo
    {IR(55035, 19), 30}, // DebugLocalVariable in debuginfo
    {IR(55163, 14), 36}, // DebugMacroDef in debuginfo
    {IR(55177, 16), 37}, // DebugMacroUndef in debuginfo
    {IR(54965, 13), 28}, // DebugNoScope in debuginfo
    {IR(55132, 15), 34}, // DebugOperation in debuginfo
    {IR(54954, 11), 27}, // DebugScope in debuginfo
    {IR(54544, 15), 9}, // DebugTypeArray in debuginfo
    {IR(54421, 15), 6}, // DebugTypeBasic in debuginfo
    {IR(54658, 19), 14}, // DebugTypeComposite in debuginfo
    {IR(54606, 14), 13}, // DebugTypeEnum in debuginfo
    {IR(54588, 18), 12}, // DebugTypeFunction in debuginfo
    {IR(54693, 21), 16}, // DebugTypeInheritance in debuginfo
    {IR(54677, 16), 15}, // DebugTypeMember in debuginfo
    {IR(54470, 17), 7}, // DebugTypePointer in debuginfo
    {IR(54714, 21), 17}, // DebugTypePtrToMember in debuginfo
    {IR(54525, 19), 8}, // DebugTypeQualifier in debuginfo
    {IR(54735, 18), 18}, // DebugTypeTemplate in debuginfo
    {IR(54753, 27), 19}, // DebugTypeTemplateParameter in debuginfo
    {IR(54815, 31), 21}, // DebugTypeTemplateParameterPack in debuginfo
    {IR(54780, 35), 20}, // DebugTypeTemplateTemplateParameter in debuginfo
    {IR(54559, 16), 10}, // DebugTypeVector in debuginfo
    {IR(54575, 13), 11}, // DebugTypedef in debuginfo
    {IR(55088, 11), 33}, // DebugValue in debuginfo
    {IR(55287, 5), 54}, // Acos in glsl_std_450
    {IR(55318, 6), 60}, // Acosh in glsl_std_450
    {IR(55282, 5), 53}, // Asin in glsl_std_450
    {IR(55312, 6), 59}, // Asinh in glsl_std_450
    {IR(55292, 5), 55}, // Atan in glsl_std_450
    {IR(55330, 6), 62}, // Atan2 in glsl_std_450
    {IR(55324, 6), 61}, // Atanh in glsl_std_450
    {IR(55243, 5), 46}, // Ceil in glsl_std_450
    {IR(55274, 4), 51}, // Cos in glsl_std_450
    {IR(55302, 5), 57}, // Cosh in glsl_std_450
    {IR(55714, 6), 105}, // Cross in glsl_std_450
    {IR(55262, 8), 49}, // Degrees in glsl_std_450
    {IR(55375, 12), 70}, // Determinant in glsl_std_450
    {IR(55705, 9), 104}, // Distance in glsl_std_450
    {IR(55340, 4), 64}, // Exp in glsl_std_450
    {IR(55348, 5), 66}, // Exp2 in glsl_std_450
    {IR(55215, 5), 41}, // FAbs in glsl_std_450
    {IR(55447, 7), 80}, // FClamp in glsl_std_450
    {IR(55432, 5), 77}, // FMax in glsl_std_450
    {IR(55417, 5), 74}, // FMin in glsl_std_450
    {IR(55468, 5), 83}, // FMix in glsl_std_450
    {IR(55225, 6), 43}, // FSign in glsl_std_450
    {IR(55730, 12), 107}, // FaceForward in glsl_std_450
    {IR(55758, 9), 110}, // FindILsb in glsl_std_450
    {IR(55767, 9), 111}, // FindSMsb in glsl_std_450
    {IR(55776, 9), 112}, // FindUMsb in glsl_std_450
    {IR(55237, 6), 45}, // Floor in glsl_std_450
    {IR(55494, 4), 87}, // Fma in glsl_std_450
    {IR(55248, 6), 47}, // Fract in glsl_std_450
    {IR(55498, 6), 88}, // Frexp in glsl_std_450
    {IR(55504, 12), 89}, // FrexpStruct in glsl_std_450
    {IR(55473, 5), 84}, // IMix in glsl_std_450
    {IR(55785, 22), 113}, // InterpolateAtCentroid in glsl_std_450
    {IR(55827, 20), 115}, // InterpolateAtOffset in glsl_std_450
    {IR(55807, 20), 114}, // InterpolateAtSample in glsl_std_450
    {IR(55363, 12), 69}, // InverseSqrt in glsl_std_450
    {IR(55516, 6), 90}, // Ldexp in glsl_std_450
    {IR(55698, 7), 103}, // Length in glsl_std_450
    {IR(55344, 4), 65}, // Log in glsl_std_450
    {IR(55353, 5), 67}, // Log2 in glsl_std_450
    {IR(55387, 14), 71}, // MatrixInverse in glsl_std_450
    {IR(55401, 5), 72}, // Modf in glsl_std_450
    {IR(55406, 11), 73}, // ModfStruct in glsl_std_450
    {IR(55857, 7), 118}, // NClamp in glsl_std_450
    {IR(55852, 5), 117}, // NMax in glsl_std_450
    {IR(55847, 5), 116}, // NMin in glsl_std_450
    {IR(55720, 10), 106}, // Normalize in glsl_std_450
    {IR(55589, 15), 96}, // PackDouble2x32 in glsl_std_450
    {IR(55576, 13), 95}, // PackHalf2x16 in glsl_std_450
    {IR(55548, 14), 93}, // PackSnorm2x16 in glsl_std_450
    {IR(55522, 13), 91}, // PackSnorm4x8 in glsl_std_450
    {IR(55562, 14), 94}, // PackUnorm2x16 in glsl_std_450
    {IR(55535, 13), 92}, // PackUnorm4x8 in glsl_std_450
    {IR(55336, 4), 63}, // Pow in glsl_std_450
    {IR(55254, 8), 48}, // Radians in glsl_std_450
    {IR(55742, 8), 108}, // Reflect in glsl_std_450
    {IR(55750, 8), 109}, // Refract in glsl_std_450
    {IR(55193, 6), 38}, // Round in glsl_std_450
    {IR(55199, 10), 39}, // RoundEven in glsl_std_450
    {IR(55220, 5), 42}, // SAbs in glsl_std_450
    {IR(55461, 7), 82}, // SClamp in glsl_std_450
    {IR(55442, 5), 79}, // SMax in glsl_std_450
    {IR(55427, 5), 76}, // SMin in glsl_std_450
    {IR(55231, 6), 44}, // SSign in glsl_std_450
    {IR(55270, 4), 50}, // Sin in glsl_std_450
    {IR(55297, 5), 56}, // Sinh in glsl_std_450
    {IR(55483, 11), 86}, // SmoothStep in glsl_std_450
    {IR(55358, 5), 68}, // Sqrt in glsl_std_450
    {IR(55478, 5), 85}, // Step in glsl_std_450
    {IR(55278, 4), 52}, // Tan in glsl_std_450
    {IR(55307, 5), 58}, // Tanh in glsl_std_450
    {IR(55209, 6), 40}, // Trunc in glsl_std_450
    {IR(55454, 7), 81}, // UClamp in glsl_std_450
    {IR(55437, 5), 78}, // UMax in glsl_std_450
    {IR(55422, 5), 75}, // UMin in glsl_std_450
    {IR(55681, 17), 102}, // UnpackDouble2x32 in glsl_std_450
    {IR(55636, 15), 99}, // UnpackHalf2x16 in glsl_std_450
    {IR(55604, 16), 97}, // UnpackSnorm2x16 in glsl_std_450
    {IR(55651, 15), 100}, // UnpackSnorm4x8 in glsl_std_450
    {IR(55620, 16), 98}, // UnpackUnorm2x16 in glsl_std_450
    {IR(55666, 15), 101}, // UnpackUnorm4x8 in glsl_std_450
    {IR(55864, 13), 120}, // ArgumentInfo in nonsemantic_clspvreflection
    {IR(55959, 24), 125}, // ArgumentPodPushConstant in nonsemantic_clspvreflection
    {IR(55915, 25), 123}, // ArgumentPodStorageBuffer in nonsemantic_clspvreflection
    {IR(55940, 19), 124}, // ArgumentPodUniform in nonsemantic_clspvreflection
    {IR(56393, 28), 144}, // ArgumentPointerPushConstant in nonsemantic_clspvreflection
    {IR(56421, 23), 145}, // ArgumentPointerUniform in nonsemantic_clspvreflection
    {IR(55983, 21), 126}, // ArgumentSampledImage in nonsemantic_clspvreflection
    {IR(56025, 16), 128}, // ArgumentSampler in nonsemantic_clspvreflection
    {IR(55877, 22), 121}, // ArgumentStorageBuffer in nonsemantic_clspvreflection
    {IR(56004, 21), 127}, // ArgumentStorageImage in nonsemantic_clspvreflection
    {IR(56681, 27), 152}, // ArgumentStorageTexelBuffer in nonsemantic_clspvreflection
    {IR(55899, 16), 122}, // ArgumentUniform in nonsemantic_clspvreflection
    {IR(56708, 27), 153}, // ArgumentUniformTexelBuffer in nonsemantic_clspvreflection
    {IR(56041, 18), 129}, // ArgumentWorkgroup in nonsemantic_clspvreflection
    {IR(56735, 32), 154}, // ConstantDataPointerPushConstant in nonsemantic_clspvreflection
    {IR(56289, 26), 139}, // ConstantDataStorageBuffer in nonsemantic_clspvreflection
    {IR(56315, 20), 140}, // ConstantDataUniform in nonsemantic_clspvreflection
    {IR(56559, 45), 149}, // ImageArgumentInfoChannelDataTypePushConstant in nonsemantic_clspvreflection
    {IR(56641, 40), 151}, // ImageArgumentInfoChannelDataTypeUniform in nonsemantic_clspvreflection
    {IR(56517, 42), 148}, // ImageArgumentInfoChannelOrderPushConstant in nonsemantic_clspvreflection
    {IR(56604, 37), 150}, // ImageArgumentInfoChannelOrderUniform in nonsemantic_clspvreflection
    {IR(6251, 7), 119}, // Kernel in nonsemantic_clspvreflection
    {IR(9944, 15), 141}, // LiteralSampler in nonsemantic_clspvreflection
    {IR(56876, 34), 159}, // NormalizedSamplerMaskPushConstant in nonsemantic_clspvreflection
    {IR(56844, 32), 158}, // PrintfBufferPointerPushConstant in nonsemantic_clspvreflection
    {IR(56818, 26), 157}, // PrintfBufferStorageBuffer in nonsemantic_clspvreflection
    {IR(56807, 11), 156}, // PrintfInfo in nonsemantic_clspvreflection
    {IR(56767, 40), 155}, // ProgramScopeVariablePointerPushConstant in nonsemantic_clspvreflection
    {IR(56479, 38), 147}, // ProgramScopeVariablePointerRelocation in nonsemantic_clspvreflection
    {IR(56444, 35), 146}, // ProgramScopeVariablesStorageBuffer in nonsemantic_clspvreflection
    {IR(56335, 30), 142}, // PropertyRequiredWorkgroupSize in nonsemantic_clspvreflection
    {IR(56155, 30), 134}, // PushConstantEnqueuedLocalSize in nonsemantic_clspvreflection
    {IR(56130, 25), 133}, // PushConstantGlobalOffset in nonsemantic_clspvreflection
    {IR(56185, 23), 135}, // PushConstantGlobalSize in nonsemantic_clspvreflection
    {IR(56233, 26), 137}, // PushConstantNumWorkgroups in nonsemantic_clspvreflection
    {IR(56259, 30), 138}, // PushConstantRegionGroupOffset in nonsemantic_clspvreflection
    {IR(56208, 25), 136}, // PushConstantRegionOffset in nonsemantic_clspvreflection
    {IR(56085, 25), 131}, // SpecConstantGlobalOffset in nonsemantic_clspvreflection
    {IR(56365, 28), 143}, // SpecConstantSubgroupMaxSize in nonsemantic_clspvreflection
    {IR(56110, 20), 132}, // SpecConstantWorkDim in nonsemantic_clspvreflection
    {IR(56059, 26), 130}, // SpecConstantWorkgroupSize in nonsemantic_clspvreflection
    {IR(56910, 22), 160}, // WorkgroupVariableSize in nonsemantic_clspvreflection
    {IR(56932, 12), 161}, // DebugPrintf in nonsemantic_debugprintf
    {IR(56944, 11), 162}, // DebugGraph in nonsemantic_graph_debuginfo
    {IR(55132, 15), 163}, // DebugOperation in nonsemantic_graph_debuginfo
    {IR(56955, 12), 164}, // DebugTensor in nonsemantic_graph_debuginfo
    {IR(57066, 21), 205}, // DebugBuildIdentifier in nonsemantic_shader_debuginfo
    {IR(54348, 21), 166}, // DebugCompilationUnit in nonsemantic_shader_debuginfo
    {IR(55075, 13), 193}, // DebugDeclare in nonsemantic_shader_debuginfo
    {IR(57104, 16), 207}, // DebugEntryPoint in nonsemantic_shader_debuginfo
    {IR(55147, 16), 196}, // DebugExpression in nonsemantic_shader_debuginfo
    {IR(54891, 14), 185}, // DebugFunction in nonsemantic_shader_debuginfo
    {IR(54866, 25), 184}, // DebugFunctionDeclaration in nonsemantic_shader_debuginfo
    {IR(56999, 24), 201}, // DebugFunctionDefinition in nonsemantic_shader_debuginfo
    {IR(54846, 20), 183}, // DebugGlobalVariable in nonsemantic_shader_debuginfo
    {IR(56967, 20), 199}, // DebugImportedEntity in nonsemantic_shader_debuginfo
    {IR(54334, 14), 165}, // DebugInfoNone in nonsemantic_shader_debuginfo
    {IR(54978, 15), 190}, // DebugInlinedAt in nonsemantic_shader_debuginfo
    {IR(55054, 21), 192}, // DebugInlinedVariable in nonsemantic_shader_debuginfo
    {IR(54905, 18), 186}, // DebugLexicalBlock in nonsemantic_shader_debuginfo
    {IR(54923, 31), 187}, // DebugLexicalBlockDiscriminator in nonsemantic_shader_debuginfo
    {IR(57044, 10), 203}, // DebugLine in nonsemantic_shader_debuginfo
    {IR(55035, 19), 191}, // DebugLocalVariable in nonsemantic_shader_debuginfo
    {IR(55163, 14), 197}, // DebugMacroDef in nonsemantic_shader_debuginfo
    {IR(55177, 16), 198}, // DebugMacroUndef in nonsemantic_shader_debuginfo
    {IR(57054, 12), 204}, // DebugNoLine in nonsemantic_shader_debuginfo
    {IR(54965, 13), 189}, // DebugNoScope in nonsemantic_shader_debuginfo
    {IR(55132, 15), 195}, // DebugOperation in nonsemantic_shader_debuginfo
    {IR(54954, 11), 188}, // DebugScope in nonsemantic_shader_debuginfo
    {IR(56987, 12), 200}, // DebugSource in nonsemantic_shader_debuginfo
    {IR(57023, 21), 202}, // DebugSourceContinued in nonsemantic_shader_debuginfo
    {IR(57087, 17), 206}, // DebugStoragePath in nonsemantic_shader_debuginfo
    {IR(54544, 15), 170}, // DebugTypeArray in nonsemantic_shader_debuginfo
    {IR(54421, 15), 167}, // DebugTypeBasic in nonsemantic_shader_debuginfo
    {IR(54658, 19), 175}, // DebugTypeComposite in nonsemantic_shader_debuginfo
    {IR(57157, 30), 210}, // DebugTypeCooperativeMatrixKHR in nonsemantic_shader_debuginfo
    {IR(54606, 14), 174}, // DebugTypeEnum in nonsemantic_shader_debuginfo
    {IR(54588, 18), 173}, // DebugTypeFunction in nonsemantic_shader_debuginfo
    {IR(54693, 21), 177}, // DebugTypeInheritance in nonsemantic_shader_debuginfo
    {IR(57120, 16), 208}, // DebugTypeMatrix in nonsemantic_shader_debuginfo
    {IR(54677, 16), 176}, // DebugTypeMember in nonsemantic_shader_debuginfo
    {IR(54470, 17), 168}, // DebugTypePointer in nonsemantic_shader_debuginfo
    {IR(54714, 21), 178}, // DebugTypePtrToMember in nonsemantic_shader_debuginfo
    {IR(54525, 19), 169}, // DebugTypeQualifier in nonsemantic_shader_debuginfo
    {IR(54735, 18), 179}, // DebugTypeTemplate in nonsemantic_shader_debuginfo
    {IR(54753, 27), 180}, // DebugTypeTemplateParameter in nonsemantic_shader_debuginfo
    {IR(54815, 31), 182}, // DebugTypeTemplateParameterPack in nonsemantic_shader_debuginfo
    {IR(54780, 35), 181}, // DebugTypeTemplateTemplateParameter in nonsemantic_shader_debuginfo
    {IR(54559, 16), 171}, // DebugTypeVector in nonsemantic_shader_debuginfo
    {IR(57136, 21), 209}, // DebugTypeVectorIdEXT in nonsemantic_shader_debuginfo
    {IR(54575, 13), 172}, // DebugTypedef in nonsemantic_shader_debuginfo
    {IR(55088, 11), 194}, // DebugValue in nonsemantic_shader_debuginfo
    {IR(57187, 14), 211}, // Configuration in nonsemantic_vkspreflection
    {IR(57263, 20), 216}, // DescriptorSetBuffer in nonsemantic_vkspreflection
    {IR(57283, 19), 217}, // DescriptorSetImage in nonsemantic_vkspreflection
    {IR(57302, 21), 218}, // DescriptorSetSampler in nonsemantic_vkspreflection
    {IR(57226, 14), 214}, // PushConstants in nonsemantic_vkspreflection
    {IR(57240, 23), 215}, // SpecializationMapEntry in nonsemantic_vkspreflection
    {IR(57201, 13), 212}, // StartCounter in nonsemantic_vkspreflection
    {IR(57214, 12), 213}, // StopCounter in nonsemantic_vkspreflection
    {IR(54348, 21), 220}, // DebugCompilationUnit in opencl_debuginfo_100
    {IR(55075, 13), 247}, // DebugDeclare in opencl_debuginfo_100
    {IR(55147, 16), 250}, // DebugExpression in opencl_debuginfo_100
    {IR(54891, 14), 239}, // DebugFunction in opencl_debuginfo_100
    {IR(54866, 25), 238}, // DebugFunctionDeclaration in opencl_debuginfo_100
    {IR(54846, 20), 237}, // DebugGlobalVariable in opencl_debuginfo_100
    {IR(56967, 20), 253}, // DebugImportedEntity in opencl_debuginfo_100
    {IR(54334, 14), 219}, // DebugInfoNone in opencl_debuginfo_100
    {IR(54978, 15), 244}, // DebugInlinedAt in opencl_debuginfo_100
    {IR(55054, 21), 246}, // DebugInlinedVariable in opencl_debuginfo_100
    {IR(54905, 18), 240}, // DebugLexicalBlock in opencl_debuginfo_100
    {IR(54923, 31), 241}, // DebugLexicalBlockDiscriminator in opencl_debuginfo_100
    {IR(55035, 19), 245}, // DebugLocalVariable in opencl_debuginfo_100
    {IR(55163, 14), 251}, // DebugMacroDef in opencl_debuginfo_100
    {IR(55177, 16), 252}, // DebugMacroUndef in opencl_debuginfo_100
    {IR(57623, 17), 255}, // DebugModuleINTEL in opencl_debuginfo_100
    {IR(54965, 13), 243}, // DebugNoScope in opencl_debuginfo_100
    {IR(55132, 15), 249}, // DebugOperation in opencl_debuginfo_100
    {IR(54954, 11), 242}, // DebugScope in opencl_debuginfo_100
    {IR(56987, 12), 254}, // DebugSource in opencl_debuginfo_100
    {IR(54544, 15), 224}, // DebugTypeArray in opencl_debuginfo_100
    {IR(54421, 15), 221}, // DebugTypeBasic in opencl_debuginfo_100
    {IR(54658, 19), 229}, // DebugTypeComposite in opencl_debuginfo_100
    {IR(54606, 14), 228}, // DebugTypeEnum in opencl_debuginfo_100
    {IR(54588, 18), 227}, // DebugTypeFunction in opencl_debuginfo_100
    {IR(54693, 21), 231}, // DebugTypeInheritance in opencl_debuginfo_100
    {IR(54677, 16), 230}, // DebugTypeMember in opencl_debuginfo_100
    {IR(54470, 17), 222}, // DebugTypePointer in opencl_debuginfo_100
    {IR(54714, 21), 232}, // DebugTypePtrToMember in opencl_debuginfo_100
    {IR(54525, 19), 223}, // DebugTypeQualifier in opencl_debuginfo_100
    {IR(54735, 18), 233}, // DebugTypeTemplate in opencl_debuginfo_100
    {IR(54753, 27), 234}, // DebugTypeTemplateParameter in opencl_debuginfo_100
    {IR(54815, 31), 236}, // DebugTypeTemplateParameterPack in opencl_debuginfo_100
    {IR(54780, 35), 235}, // DebugTypeTemplateTemplateParameter in opencl_debuginfo_100
    {IR(54559, 16), 225}, // DebugTypeVector in opencl_debuginfo_100
    {IR(54575, 13), 226}, // DebugTypedef in opencl_debuginfo_100
    {IR(55088, 11), 248}, // DebugValue in opencl_debuginfo_100
    {IR(57640, 5), 256}, // acos in opencl_std_100
    {IR(57645, 6), 257}, // acosh in opencl_std_100
    {IR(57651, 7), 258}, // acospi in opencl_std_100
    {IR(57658, 5), 259}, // asin in opencl_std_100
    {IR(57663, 6), 260}, // asinh in opencl_std_100
    {IR(57669, 7), 261}, // asinpi in opencl_std_100
    {IR(57676, 5), 262}, // atan in opencl_std_100
    {IR(57681, 6), 263}, // atan2 in opencl_std_100
    {IR(57700, 8), 266}, // atan2pi in opencl_std_100
    {IR(57687, 6), 264}, // atanh in opencl_std_100
    {IR(57693, 7), 265}, // atanpi in opencl_std_100
    {IR(58891, 10), 412}, // bitselect in opencl_std_100
    {IR(57708, 5), 267}, // cbrt in opencl_std_100
    {IR(57713, 5), 268}, // ceil in opencl_std_100
    {IR(58563, 4), 377}, // clz in opencl_std_100
    {IR(57718, 9), 269}, // copysign in opencl_std_100
    {IR(57727, 4), 270}, // cos in opencl_std_100
    {IR(57731, 5), 271}, // cosh in opencl_std_100
    {IR(57736, 6), 272}, // cospi in opencl_std_100
    {IR(58407, 6), 360}, // cross in opencl_std_100
    {IR(58567, 4), 378}, // ctz in opencl_std_100
    {IR(58342, 8), 352}, // degrees in opencl_std_100
    {IR(58413, 9), 361}, // distance in opencl_std_100
    {IR(57747, 4), 274}, // erf in opencl_std_100
    {IR(57742, 5), 273}, // erfc in opencl_std_100
    {IR(57751, 4), 275}, // exp in opencl_std_100
    {IR(57760, 6), 277}, // exp10 in opencl_std_100
    {IR(57755, 5), 276}, // exp2 in opencl_std_100
    {IR(57766, 6), 278}, // expm1 in opencl_std_100
    {IR(57772, 5), 279}, // fabs in opencl_std_100
    {IR(58439, 14), 364}, // fast_distance in opencl_std_100
    {IR(58453, 12), 365}, // fast_length in opencl_std_100
    {IR(58465, 15), 366}, // fast_normalize in opencl_std_100
    {IR(58335, 7), 351}, // fclamp in opencl_std_100
    {IR(57777, 5), 280}, // fdim in opencl_std_100
    {IR(57782, 6), 281}, // floor in opencl_std_100
    {IR(57788, 4), 282}, // fma in opencl_std_100
    {IR(57792, 5), 283}, // fmax in opencl_std_100
    {IR(58350, 12), 353}, // fmax_common in opencl_std_100
    {IR(57797, 5), 284}, // fmin in opencl_std_100
    {IR(58362, 12), 354}, // fmin_common in opencl_std_100
    {IR(57802, 5), 285}, // fmod in opencl_std_100
    {IR(57807, 6), 286}, // fract in opencl_std_100
    {IR(57813, 6), 287}, // frexp in opencl_std_100
    {IR(58025, 9), 323}, // half_cos in opencl_std_100
    {IR(58034, 12), 324}, // half_divide in opencl_std_100
    {IR(58046, 9), 325}, // half_exp in opencl_std_100
    {IR(58065, 11), 327}, // half_exp10 in opencl_std_100
    {IR(58055, 10), 326}, // half_exp2 in opencl_std_100
    {IR(58076, 9), 328}, // half_log in opencl_std_100
    {IR(58095, 11), 330}, // half_log10 in opencl_std_100
    {IR(58085, 10), 329}, // half_log2 in opencl_std_100
    {IR(58106, 10), 331}, // half_powr in opencl_std_100
    {IR(58116, 11), 332}, // half_recip in opencl_std_100
    {IR(58127, 11), 333}, // half_rsqrt in opencl_std_100
    {IR(58138, 9), 334}, // half_sin in opencl_std_100
    {IR(58147, 10), 335}, // half_sqrt in opencl_std_100
    {IR(58157, 9), 336}, // half_tan in opencl_std_100
    {IR(57819, 6), 288}, // hypot in opencl_std_100
    {IR(57825, 6), 289}, // ilogb in opencl_std_100
    {IR(57831, 6), 290}, // ldexp in opencl_std_100
    {IR(58422, 7), 362}, // length in opencl_std_100
    {IR(57837, 7), 291}, // lgamma in opencl_std_100
    {IR(57844, 9), 292}, // lgamma_r in opencl_std_100
    {IR(57853, 4), 293}, // log in opencl_std_100
    {IR(57862, 6), 295}, // log10 in opencl_std_100
    {IR(57868, 6), 296}, // log1p in opencl_std_100
    {IR(57857, 5), 294}, // log2 in opencl_std_100
    {IR(57874, 5), 297}, // logb in opencl_std_100
    {IR(57879, 4), 298}, // mad in opencl_std_100
    {IR(57883, 7), 299}, // maxmag in opencl_std_100
    {IR(57890, 7), 300}, // minmag in opencl_std_100
    {IR(58374, 4), 355}, // mix in opencl_std_100
    {IR(57897, 5), 301}, // modf in opencl_std_100
    {IR(57902, 4), 302}, // nan in opencl_std_100
    {IR(58166, 11), 337}, // native_cos in opencl_std_100
    {IR(58177, 14), 338}, // native_divide in opencl_std_100
    {IR(58191, 11), 339}, // native_exp in opencl_std_100
    {IR(58214, 13), 341}, // native_exp10 in opencl_std_100
    {IR(58202, 12), 340}, // native_exp2 in opencl_std_100
    {IR(58227, 11), 342}, // native_log in opencl_std_100
    {IR(58250, 13), 344}, // native_log10 in opencl_std_100
    {IR(58238, 12), 343}, // native_log2 in opencl_std_100
    {IR(58263, 12), 345}, // native_powr in opencl_std_100
    {IR(58275, 13), 346}, // native_recip in opencl_std_100
    {IR(58288, 13), 347}, // native_rsqrt in opencl_std_100
    {IR(58301, 11), 348}, // native_sin in opencl_std_100
    {IR(58312, 12), 349}, // native_sqrt in opencl_std_100
    {IR(58324, 11), 350}, // native_tan in opencl_std_100
    {IR(57906, 10), 303}, // nextafter in opencl_std_100
    {IR(58429, 10), 363}, // normalize in opencl_std_100
    {IR(58682, 9), 392}, // popcount in opencl_std_100
    {IR(57916, 4), 304}, // pow in opencl_std_100
    {IR(57920, 5), 305}, // pown in opencl_std_100
    {IR(57925, 5), 306}, // powr in opencl_std_100
    {IR(58882, 9), 411}, // prefetch in opencl_std_100
    {IR(58875, 7), 410}, // printf in opencl_std_100
    {IR(58378, 8), 356}, // radians in opencl_std_100
    {IR(57930, 10), 307}, // remainder in opencl_std_100
    {IR(57940, 7), 308}, // remquo in opencl_std_100
    {IR(57947, 5), 309}, // rint in opencl_std_100
    {IR(57952, 6), 310}, // rootn in opencl_std_100
    {IR(58633, 7), 387}, // rotate in opencl_std_100
    {IR(57958, 6), 311}, // round in opencl_std_100
    {IR(57964, 6), 312}, // rsqrt in opencl_std_100
    {IR(58480, 6), 367}, // s_abs in opencl_std_100
    {IR(58486, 11), 368}, // s_abs_diff in opencl_std_100
    {IR(58497, 10), 369}, // s_add_sat in opencl_std_100
    {IR(58547, 8), 375}, // s_clamp in opencl_std_100
    {IR(58517, 7), 371}, // s_hadd in opencl_std_100
    {IR(58691, 8), 393}, // s_mad24 in opencl_std_100
    {IR(58571, 9), 379}, // s_mad_hi in opencl_std_100
    {IR(58590, 10), 381}, // s_mad_sat in opencl_std_100
    {IR(58600, 6), 382}, // s_max in opencl_std_100
    {IR(58612, 6), 384}, // s_min in opencl_std_100
    {IR(58707, 8), 395}, // s_mul24 in opencl_std_100
    {IR(58624, 9), 386}, // s_mul_hi in opencl_std_100
    {IR(58531, 8), 373}, // s_rhadd in opencl_std_100
    {IR(58640, 10), 388}, // s_sub_sat in opencl_std_100
    {IR(58671, 11), 391}, // s_upsample in opencl_std_100
    {IR(58901, 7), 413}, // select in opencl_std_100
    {IR(58858, 8), 408}, // shuffle in opencl_std_100
    {IR(58866, 9), 409}, // shuffle2 in opencl_std_100
    {IR(58402, 5), 359}, // sign in opencl_std_100
    {IR(57970, 4), 313}, // sin in opencl_std_100
    {IR(57974, 7), 314}, // sincos in opencl_std_100
    {IR(57981, 5), 315}, // sinh in opencl_std_100
    {IR(57986, 6), 316}, // sinpi in opencl_std_100
    {IR(58391, 11), 358}, // smoothstep in opencl_std_100
    {IR(57992, 5), 317}, // sqrt in opencl_std_100
    {IR(58386, 5), 357}, // step in opencl_std_100
    {IR(57997, 4), 318}, // tan in opencl_std_100
    {IR(58001, 5), 319}, // tanh in opencl_std_100
    {IR(58006, 6), 320}, // tanpi in opencl_std_100
    {IR(58012, 7), 321}, // tgamma in opencl_std_100
    {IR(58019, 6), 322}, // trunc in opencl_std_100
    {IR(58908, 6), 414}, // u_abs in opencl_std_100
    {IR(58914, 11), 415}, // u_abs_diff in opencl_std_100
    {IR(58507, 10), 370}, // u_add_sat in opencl_std_100
    {IR(58555, 8), 376}, // u_clamp in opencl_std_100
    {IR(58524, 7), 372}, // u_hadd in opencl_std_100
    {IR(58699, 8), 394}, // u_mad24 in opencl_std_100
    {IR(58934, 9), 417}, // u_mad_hi in opencl_std_100
    {IR(58580, 10), 380}, // u_mad_sat in opencl_std_100
    {IR(58606, 6), 383}, // u_max in opencl_std_100
    {IR(58618, 6), 385}, // u_min in opencl_std_100
    {IR(58715, 8), 396}, // u_mul24 in opencl_std_100
    {IR(58925, 9), 416}, // u_mul_hi in opencl_std_100
    {IR(58539, 8), 374}, // u_rhadd in opencl_std_100
    {IR(58650, 10), 389}, // u_sub_sat in opencl_std_100
    {IR(58660, 11), 390}, // u_upsample in opencl_std_100
    {IR(58738, 11), 399}, // vload_half in opencl_std_100
    {IR(58749, 12), 400}, // vload_halfn in opencl_std_100
    {IR(58815, 13), 405}, // vloada_halfn in opencl_std_100
    {IR(58723, 7), 397}, // vloadn in opencl_std_100
    {IR(58761, 12), 401}, // vstore_half in opencl_std_100
    {IR(58773, 14), 402}, // vstore_half_r in opencl_std_100
    {IR(58787, 13), 403}, // vstore_halfn in opencl_std_100
    {IR(58800, 15), 404}, // vstore_halfn_r in opencl_std_100
    {IR(58828, 14), 406}, // vstorea_halfn in opencl_std_100
    {IR(58842, 16), 407}, // vstorea_halfn_r in opencl_std_100
    {IR(58730, 8), 398}, // vstoren in opencl_std_100
    {IR(58960, 17), 419}, // CubeFaceCoordAMD in spv_amd_gcn_shader
    {IR(58943, 17), 418}, // CubeFaceIndexAMD in spv_amd_gcn_shader
    {IR(58977, 8), 420}, // TimeAMD in spv_amd_gcn_shader
    {IR(59054, 9), 424}, // MbcntAMD in spv_amd_shader_ballot
    {IR(58985, 22), 421}, // SwizzleInvocationsAMD in spv_amd_shader_ballot
    {IR(59007, 28), 422}, // SwizzleInvocationsMaskedAMD in spv_amd_shader_ballot
    {IR(59035, 19), 423}, // WriteInvocationAMD in spv_amd_shader_ballot
    {IR(59063, 23), 425}, // InterpolateAtVertexAMD in spv_amd_shader_explicit_vertex_parameter
    {IR(59113, 9), 429}, // FMax3AMD in spv_amd_shader_trinary_minmax
    {IR(59140, 9), 432}, // FMid3AMD in spv_amd_shader_trinary_minmax
    {IR(59086, 9), 426}, // FMin3AMD in spv_amd_shader_trinary_minmax
    {IR(59131, 9), 431}, // SMax3AMD in spv_amd_shader_trinary_minmax
    {IR(59158, 9), 434}, // SMid3AMD in spv_amd_shader_trinary_minmax
    {IR(59104, 9), 428}, // SMin3AMD in spv_amd_shader_trinary_minmax
    {IR(59122, 9), 430}, // UMax3AMD in spv_amd_shader_trinary_minmax
    {IR(59149, 9), 433}, // UMid3AMD in spv_amd_shader_trinary_minmax
    {IR(59095, 9), 427}, // UMin3AMD in spv_amd_shader_trinary_minmax
    {IR(59464, 4), 466}, // ABS in tosa_001000_1
    {IR(59287, 4), 449}, // ADD in tosa_001000_1
    {IR(59167, 7), 435}, // ARGMAX in tosa_001000_1
    {IR(59291, 23), 450}, // ARITHMETIC_RIGHT_SHIFT in tosa_001000_1
    {IR(59174, 11), 436}, // AVG_POOL2D in tosa_001000_1
    {IR(59314, 12), 451}, // BITWISE_AND in tosa_001000_1
    {IR(59468, 12), 467}, // BITWISE_NOT in tosa_001000_1
    {IR(59326, 11), 452}, // BITWISE_OR in tosa_001000_1
    {IR(59337, 12), 453}, // BITWISE_XOR in tosa_001000_1
    {IR(59722, 5), 499}, // CAST in tosa_001000_1
    {IR(59480, 5), 468}, // CEIL in tosa_001000_1
    {IR(59264, 6), 445}, // CLAMP in tosa_001000_1
    {IR(59485, 4), 469}, // CLZ in tosa_001000_1
    {IR(59652, 7), 489}, // CONCAT in tosa_001000_1
    {IR(59185, 7), 437}, // CONV2D in tosa_001000_1
    {IR(59192, 7), 438}, // CONV3D in tosa_001000_1
    {IR(59489, 4), 470}, // COS in tosa_001000_1
    {IR(59199, 17), 439}, // DEPTHWISE_CONV2D in tosa_001000_1
    {IR(59554, 6), 480}, // EQUAL in tosa_001000_1
    {IR(59270, 4), 446}, // ERF in tosa_001000_1
    {IR(59493, 4), 471}, // EXP in tosa_001000_1
    {IR(59216, 6), 440}, // FFT2D in tosa_001000_1
    {IR(59497, 6), 472}, // FLOOR in tosa_001000_1
    {IR(59700, 7), 496}, // GATHER in tosa_001000_1
    {IR(59560, 8), 481}, // GREATER in tosa_001000_1
    {IR(59568, 14), 482}, // GREATER_EQUAL in tosa_001000_1
    {IR(59349, 7), 454}, // INTDIV in tosa_001000_1
    {IR(59503, 4), 473}, // LOG in tosa_001000_1
    {IR(59356, 12), 455}, // LOGICAL_AND in tosa_001000_1
    {IR(59368, 19), 456}, // LOGICAL_LEFT_SHIFT in tosa_001000_1
    {IR(59507, 12), 474}, // LOGICAL_NOT in tosa_001000_1
    {IR(59407, 11), 458}, // LOGICAL_OR in tosa_001000_1
    {IR(59387, 20), 457}, // LOGICAL_RIGHT_SHIFT in tosa_001000_1
    {IR(59418, 12), 459}, // LOGICAL_XOR in tosa_001000_1
    {IR(59222, 7), 441}, // MATMUL in tosa_001000_1
    {IR(59430, 8), 460}, // MAXIMUM in tosa_001000_1
    {IR(59229, 11), 442}, // MAX_POOL2D in tosa_001000_1
    {IR(59438, 8), 461}, // MINIMUM in tosa_001000_1
    {IR(59446, 4), 462}, // MUL in tosa_001000_1
    {IR(59519, 7), 475}, // NEGATE in tosa_001000_1
    {IR(59659, 4), 490}, // PAD in tosa_001000_1
    {IR(59450, 4), 463}, // POW in tosa_001000_1
    {IR(59526, 11), 476}, // RECIPROCAL in tosa_001000_1
    {IR(59582, 11), 483}, // REDUCE_ALL in tosa_001000_1
    {IR(59593, 11), 484}, // REDUCE_ANY in tosa_001000_1
    {IR(59604, 11), 485}, // REDUCE_MAX in tosa_001000_1
    {IR(59615, 11), 486}, // REDUCE_MIN in tosa_001000_1
    {IR(59626, 15), 487}, // REDUCE_PRODUCT in tosa_001000_1
    {IR(59641, 11), 488}, // REDUCE_SUM in tosa_001000_1
    {IR(59727, 8), 500}, // RESCALE in tosa_001000_1
    {IR(59663, 8), 491}, // RESHAPE in tosa_001000_1
    {IR(59715, 7), 498}, // RESIZE in tosa_001000_1
    {IR(59671, 8), 492}, // REVERSE in tosa_001000_1
    {IR(59240, 7), 443}, // RFFT2D in tosa_001000_1
    {IR(59537, 6), 477}, // RSQRT in tosa_001000_1
    {IR(59707, 8), 497}, // SCATTER in tosa_001000_1
    {IR(59547, 7), 479}, // SELECT in tosa_001000_1
    {IR(59274, 8), 447}, // SIGMOID in tosa_001000_1
    {IR(59543, 4), 478}, // SIN in tosa_001000_1
    {IR(59679, 6), 493}, // SLICE in tosa_001000_1
    {IR(59454, 4), 464}, // SUB in tosa_001000_1
    {IR(59458, 6), 465}, // TABLE in tosa_001000_1
    {IR(59282, 5), 448}, // TANH in tosa_001000_1
    {IR(59685, 5), 494}, // TILE in tosa_001000_1
    {IR(59690, 10), 495}, // TRANSPOSE in tosa_001000_1
    {IR(59247, 17), 444}, // TRANSPOSE_CONV2D in tosa_001000_1
}};

IndexRange ExtInstNameRangeForKind(spv_ext_inst_type_t type) {
  switch(type) {
    case SPV_EXT_INST_TYPE_ARM_EXPERIMENTAL_ML_OPERATIONS: return IR(0, 1);
    case SPV_EXT_INST_TYPE_ARM_MOTION_ENGINE_100: return IR(1, 3);
    case SPV_EXT_INST_TYPE_DEBUGINFO: return IR(4, 34);
    case SPV_EXT_INST_TYPE_GLSL_STD_450: return IR(38, 81);
    case SPV_EXT_INST_TYPE_NONSEMANTIC_CLSPVREFLECTION: return IR(119, 42);
    case SPV_EXT_INST_TYPE_NONSEMANTIC_DEBUGPRINTF: return IR(161, 1);
    case SPV_EXT_INST_TYPE_NONSEMANTIC_GRAPH_DEBUGINFO: return IR(162, 3);
    case SPV_EXT_INST_TYPE_NONSEMANTIC_SHADER_DEBUGINFO_100: return IR(165, 46);
    case SPV_EXT_INST_TYPE_NONSEMANTIC_VKSPREFLECTION: return IR(211, 8);
    case SPV_EXT_INST_TYPE_OPENCL_DEBUGINFO_100: return IR(219, 37);
    case SPV_EXT_INST_TYPE_OPENCL_STD: return IR(256, 162);
    case SPV_EXT_INST_TYPE_SPV_AMD_GCN_SHADER: return IR(418, 3);
    case SPV_EXT_INST_TYPE_SPV_AMD_SHADER_BALLOT: return IR(421, 4);
    case SPV_EXT_INST_TYPE_SPV_AMD_SHADER_EXPLICIT_VERTEX_PARAMETER: return IR(425, 1);
    case SPV_EXT_INST_TYPE_SPV_AMD_SHADER_TRINARY_MINMAX: return IR(426, 9);
    case SPV_EXT_INST_TYPE_TOSA_001000_1: return IR(435, 66);
    default: break;
  }
  return IR(0,0);
}

// Array of characters, referenced by IndexRanges elsewhere.
// Each IndexRange denotes a string.
static const char kStrings[] =
  "SPV_ALTERA_arbitrary_precision_fixed_point\0" // IR(0, 43)
  "SPV_ALTERA_arbitrary_precision_floating_point\0" // IR(43, 46)
  "SPV_ALTERA_arbitrary_precision_integers\0" // IR(89, 40)
  "SPV_ALTERA_blocking_pipes\0" // IR(129, 26)
  "SPV_ALTERA_fpga_argument_interfaces\0" // IR(155, 36)
  "SPV_ALTERA_fpga_buffer_location\0" // IR(191, 32)
  "SPV_ALTERA_fpga_cluster_attributes\0" // IR(223, 35)
  "SPV_ALTERA_fpga_dsp_control\0" // IR(258, 28)
  "SPV_ALTERA_fpga_invocation_pipelining_attributes\0" // IR(286, 49)
  "SPV_ALTERA_fpga_latency_control\0" // IR(335, 32)
  "SPV_ALTERA_fpga_loop_controls\0" // IR(367, 30)
  "SPV_ALTERA_fpga_memory_accesses\0" // IR(397, 32)
  "SPV_ALTERA_fpga_memory_attributes\0" // IR(429, 34)
  "SPV_ALTERA_fpga_reg\0" // IR(463, 20)
  "SPV_ALTERA_global_variable_fpga_decorations\0" // IR(483, 44)
  "SPV_ALTERA_io_pipes\0" // IR(527, 20)
  "SPV_ALTERA_loop_fuse\0" // IR(547, 21)
  "SPV_ALTERA_runtime_aligned\0" // IR(568, 27)
  "SPV_ALTERA_task_sequence\0" // IR(595, 25)
  "SPV_ALTERA_usm_storage_classes\0" // IR(620, 31)
  "SPV_AMDX_multi_level_acceleration_structure\0" // IR(651, 44)
  "SPV_AMDX_shader_enqueue\0" // IR(695, 24)
  "SPV_AMD_gcn_shader\0" // IR(719, 19)
  "SPV_AMD_gpu_shader_half_float\0" // IR(738, 30)
  "SPV_AMD_gpu_shader_half_float_fetch\0" // IR(768, 36)
  "SPV_AMD_gpu_shader_int16\0" // IR(804, 25)
  "SPV_AMD_shader_ballot\0" // IR(829, 22)
  "SPV_AMD_shader_early_and_late_fragment_tests\0" // IR(851, 45)
  "SPV_AMD_shader_explicit_vertex_parameter\0" // IR(896, 41)
  "SPV_AMD_shader_fragment_mask\0" // IR(937, 29)
  "SPV_AMD_shader_image_load_store_lod\0" // IR(966, 36)
  "SPV_AMD_shader_trinary_minmax\0" // IR(1002, 30)
  "SPV_AMD_texture_gather_bias_lod\0" // IR(1032, 32)
  "SPV_AMD_weak_linkage\0" // IR(1064, 21)
  "SPV_ARM_cooperative_matrix_layouts\0" // IR(1085, 35)
  "SPV_ARM_core_builtins\0" // IR(1120, 22)
  "SPV_ARM_graph\0" // IR(1142, 14)
  "SPV_ARM_tensors\0" // IR(1156, 16)
  "SPV_EXT_arithmetic_fence\0" // IR(1172, 25)
  "SPV_EXT_bfloat16_arithmetic\0" // IR(1197, 28)
  "SPV_EXT_cooperative_matrix_maintenance1\0" // IR(1225, 40)
  "SPV_EXT_demote_to_helper_invocation\0" // IR(1265, 36)
  "SPV_EXT_descriptor_heap\0" // IR(1301, 24)
  "SPV_EXT_descriptor_indexing\0" // IR(1325, 28)
  "SPV_EXT_float8\0" // IR(1353, 15)
  "SPV_EXT_fragment_fully_covered\0" // IR(1368, 31)
  "SPV_EXT_fragment_invocation_density\0" // IR(1399, 36)
  "SPV_EXT_fragment_shader_interlock\0" // IR(1435, 34)
  "SPV_EXT_long_vector\0" // IR(1469, 20)
  "SPV_EXT_mesh_shader\0" // IR(1489, 20)
  "SPV_EXT_ocp_microscaling_types\0" // IR(1509, 31)
  "SPV_EXT_opacity_micromap\0" // IR(1540, 25)
  "SPV_EXT_optnone\0" // IR(1565, 16)
  "SPV_EXT_physical_storage_buffer\0" // IR(1581, 32)
  "SPV_EXT_relaxed_printf_string_address_space\0" // IR(1613, 44)
  "SPV_EXT_replicated_composites\0" // IR(1657, 30)
  "SPV_EXT_shader_64bit_indexing\0" // IR(1687, 30)
  "SPV_EXT_shader_atomic_float16_add\0" // IR(1717, 34)
  "SPV_EXT_shader_atomic_float_add\0" // IR(1751, 32)
  "SPV_EXT_shader_atomic_float_min_max\0" // IR(1783, 36)
  "SPV_EXT_shader_image_int64\0" // IR(1819, 27)
  "SPV_EXT_shader_invocation_reorder\0" // IR(1846, 34)
  "SPV_EXT_shader_stencil_export\0" // IR(1880, 30)
  "SPV_EXT_shader_subgroup_partitioned\0" // IR(1910, 36)
  "SPV_EXT_shader_tile_image\0" // IR(1946, 26)
  "SPV_EXT_shader_viewport_index_layer\0" // IR(1972, 36)
  "SPV_EXT_split_barrier\0" // IR(2008, 22)
  "SPV_GOOGLE_decorate_string\0" // IR(2030, 27)
  "SPV_GOOGLE_hlsl_functionality1\0" // IR(2057, 31)
  "SPV_GOOGLE_user_type\0" // IR(2088, 21)
  "SPV_INTEL_16bit_atomics\0" // IR(2109, 24)
  "SPV_INTEL_2d_block_io\0" // IR(2133, 22)
  "SPV_INTEL_arbitrary_precision_fixed_point\0" // IR(2155, 42)
  "SPV_INTEL_arbitrary_precision_floating_point\0" // IR(2197, 45)
  "SPV_INTEL_arbitrary_precision_integers\0" // IR(2242, 39)
  "SPV_INTEL_bfloat16_conversion\0" // IR(2281, 30)
  "SPV_INTEL_bindless_images\0" // IR(2311, 26)
  "SPV_INTEL_blocking_pipes\0" // IR(2337, 25)
  "SPV_INTEL_cache_controls\0" // IR(2362, 25)
  "SPV_INTEL_debug_module\0" // IR(2387, 23)
  "SPV_INTEL_device_barrier\0" // IR(2410, 25)
  "SPV_INTEL_device_side_avc_motion_estimation\0" // IR(2435, 44)
  "SPV_INTEL_float_controls2\0" // IR(2479, 26)
  "SPV_INTEL_fp_conversions\0" // IR(2505, 25)
  "SPV_INTEL_fp_fast_math_mode\0" // IR(2530, 28)
  "SPV_INTEL_fp_max_error\0" // IR(2558, 23)
  "SPV_INTEL_fpga_argument_interfaces\0" // IR(2581, 35)
  "SPV_INTEL_fpga_buffer_location\0" // IR(2616, 31)
  "SPV_INTEL_fpga_cluster_attributes\0" // IR(2647, 34)
  "SPV_INTEL_fpga_dsp_control\0" // IR(2681, 27)
  "SPV_INTEL_fpga_invocation_pipelining_attributes\0" // IR(2708, 48)
  "SPV_INTEL_fpga_latency_control\0" // IR(2756, 31)
  "SPV_INTEL_fpga_loop_controls\0" // IR(2787, 29)
  "SPV_INTEL_fpga_memory_accesses\0" // IR(2816, 31)
  "SPV_INTEL_fpga_memory_attributes\0" // IR(2847, 33)
  "SPV_INTEL_fpga_reg\0" // IR(2880, 19)
  "SPV_INTEL_function_pointers\0" // IR(2899, 28)
  "SPV_INTEL_function_variants\0" // IR(2927, 28)
  "SPV_INTEL_global_variable_fpga_decorations\0" // IR(2955, 43)
  "SPV_INTEL_global_variable_host_access\0" // IR(2998, 38)
  "SPV_INTEL_inline_assembly\0" // IR(3036, 26)
  "SPV_INTEL_int4\0" // IR(3062, 15)
  "SPV_INTEL_io_pipes\0" // IR(3077, 19)
  "SPV_INTEL_kernel_attributes\0" // IR(3096, 28)
  "SPV_INTEL_long_composites\0" // IR(3124, 26)
  "SPV_INTEL_loop_fuse\0" // IR(3150, 20)
  "SPV_INTEL_masked_gather_scatter\0" // IR(3170, 32)
  "SPV_INTEL_maximum_registers\0" // IR(3202, 28)
  "SPV_INTEL_media_block_io\0" // IR(3230, 25)
  "SPV_INTEL_memory_access_aliasing\0" // IR(3255, 33)
  "SPV_INTEL_optnone\0" // IR(3288, 18)
  "SPV_INTEL_pause\0" // IR(3306, 16)
  "SPV_INTEL_predicated_io\0" // IR(3322, 24)
  "SPV_INTEL_rounded_divide_sqrt\0" // IR(3346, 30)
  "SPV_INTEL_runtime_aligned\0" // IR(3376, 26)
  "SPV_INTEL_shader_integer_functions2\0" // IR(3402, 36)
  "SPV_INTEL_split_barrier\0" // IR(3438, 24)
  "SPV_INTEL_subgroup_bitcast_shuffle\0" // IR(3462, 35)
  "SPV_INTEL_subgroup_buffer_prefetch\0" // IR(3497, 35)
  "SPV_INTEL_subgroup_matrix_multiply_accumulate\0" // IR(3532, 46)
  "SPV_INTEL_subgroup_matrix_multiply_accumulate_float4\0" // IR(3578, 53)
  "SPV_INTEL_subgroup_matrix_multiply_accumulate_float8\0" // IR(3631, 53)
  "SPV_INTEL_subgroups\0" // IR(3684, 20)
  "SPV_INTEL_task_sequence\0" // IR(3704, 24)
  "SPV_INTEL_tensor_float32_conversion\0" // IR(3728, 36)
  "SPV_INTEL_ternary_bitwise_function\0" // IR(3764, 35)
  "SPV_INTEL_unstructured_loop_controls\0" // IR(3799, 37)
  "SPV_INTEL_usm_storage_classes\0" // IR(3836, 30)
  "SPV_INTEL_variable_length_array\0" // IR(3866, 32)
  "SPV_INTEL_vector_compute\0" // IR(3898, 25)
  "SPV_KHR_16bit_storage\0" // IR(3923, 22)
  "SPV_KHR_8bit_storage\0" // IR(3945, 21)
  "SPV_KHR_abort\0" // IR(3966, 14)
  "SPV_KHR_bfloat16\0" // IR(3980, 17)
  "SPV_KHR_bit_instructions\0" // IR(3997, 25)
  "SPV_KHR_compute_shader_derivatives\0" // IR(4022, 35)
  "SPV_KHR_constant_data\0" // IR(4057, 22)
  "SPV_KHR_cooperative_matrix\0" // IR(4079, 27)
  "SPV_KHR_device_group\0" // IR(4106, 21)
  "SPV_KHR_expect_assume\0" // IR(4127, 22)
  "SPV_KHR_float_controls\0" // IR(4149, 23)
  "SPV_KHR_float_controls2\0" // IR(4172, 24)
  "SPV_KHR_fma\0" // IR(4196, 12)
  "SPV_KHR_fragment_shader_barycentric\0" // IR(4208, 36)
  "SPV_KHR_fragment_shading_rate\0" // IR(4244, 30)
  "SPV_KHR_integer_dot_product\0" // IR(4274, 28)
  "SPV_KHR_linkonce_odr\0" // IR(4302, 21)
  "SPV_KHR_maximal_reconvergence\0" // IR(4323, 30)
  "SPV_KHR_multiview\0" // IR(4353, 18)
  "SPV_KHR_no_integer_wrap_decoration\0" // IR(4371, 35)
  "SPV_KHR_non_semantic_info\0" // IR(4406, 26)
  "SPV_KHR_opacity_micromap\0" // IR(4432, 25)
  "SPV_KHR_physical_storage_buffer\0" // IR(4457, 32)
  "SPV_KHR_poison_freeze\0" // IR(4489, 22)
  "SPV_KHR_post_depth_coverage\0" // IR(4511, 28)
  "SPV_KHR_quad_control\0" // IR(4539, 21)
  "SPV_KHR_ray_cull_mask\0" // IR(4560, 22)
  "SPV_KHR_ray_query\0" // IR(4582, 18)
  "SPV_KHR_ray_tracing\0" // IR(4600, 20)
  "SPV_KHR_ray_tracing_position_fetch\0" // IR(4620, 35)
  "SPV_KHR_relaxed_extended_instruction\0" // IR(4655, 37)
  "SPV_KHR_shader_atomic_counter_ops\0" // IR(4692, 34)
  "SPV_KHR_shader_ballot\0" // IR(4726, 22)
  "SPV_KHR_shader_clock\0" // IR(4748, 21)
  "SPV_KHR_shader_draw_parameters\0" // IR(4769, 31)
  "SPV_KHR_storage_buffer_storage_class\0" // IR(4800, 37)
  "SPV_KHR_subgroup_rotate\0" // IR(4837, 24)
  "SPV_KHR_subgroup_uniform_control_flow\0" // IR(4861, 38)
  "SPV_KHR_subgroup_vote\0" // IR(4899, 22)
  "SPV_KHR_terminate_invocation\0" // IR(4921, 29)
  "SPV_KHR_uniform_group_instructions\0" // IR(4950, 35)
  "SPV_KHR_untyped_pointers\0" // IR(4985, 25)
  "SPV_KHR_variable_pointers\0" // IR(5010, 26)
  "SPV_KHR_vulkan_memory_model\0" // IR(5036, 28)
  "SPV_KHR_workgroup_memory_explicit_layout\0" // IR(5064, 41)
  "SPV_NVX_multiview_per_view_attributes\0" // IR(5105, 38)
  "SPV_NV_bindless_texture\0" // IR(5143, 24)
  "SPV_NV_cluster_acceleration_structure\0" // IR(5167, 38)
  "SPV_NV_compute_shader_derivatives\0" // IR(5205, 34)
  "SPV_NV_cooperative_matrix\0" // IR(5239, 26)
  "SPV_NV_cooperative_matrix2\0" // IR(5265, 27)
  "SPV_NV_cooperative_matrix_decode_vector\0" // IR(5292, 40)
  "SPV_NV_cooperative_vector\0" // IR(5332, 26)
  "SPV_NV_displacement_micromap\0" // IR(5358, 29)
  "SPV_NV_fragment_shader_barycentric\0" // IR(5387, 35)
  "SPV_NV_geometry_shader_passthrough\0" // IR(5422, 35)
  "SPV_NV_linear_swept_spheres\0" // IR(5457, 28)
  "SPV_NV_mesh_shader\0" // IR(5485, 19)
  "SPV_NV_push_constant_bank\0" // IR(5504, 26)
  "SPV_NV_raw_access_chains\0" // IR(5530, 25)
  "SPV_NV_ray_tracing\0" // IR(5555, 19)
  "SPV_NV_ray_tracing_motion_blur\0" // IR(5574, 31)
  "SPV_NV_sample_mask_override_coverage\0" // IR(5605, 37)
  "SPV_NV_shader_atomic_fp16_vector\0" // IR(5642, 33)
  "SPV_NV_shader_image_footprint\0" // IR(5675, 30)
  "SPV_NV_shader_invocation_reorder\0" // IR(5705, 33)
  "SPV_NV_shader_sm_builtins\0" // IR(5738, 26)
  "SPV_NV_shader_subgroup_partitioned\0" // IR(5764, 35)
  "SPV_NV_shading_rate\0" // IR(5799, 20)
  "SPV_NV_stereo_view_rendering\0" // IR(5819, 29)
  "SPV_NV_tensor_addressing\0" // IR(5848, 25)
  "SPV_NV_viewport_array2\0" // IR(5873, 23)
  "SPV_QCOM_bfloat16_muladd\0" // IR(5896, 25)
  "SPV_QCOM_cooperative_matrix_conversion\0" // IR(5921, 39)
  "SPV_QCOM_image_processing\0" // IR(5960, 26)
  "SPV_QCOM_image_processing2\0" // IR(5986, 27)
  "SPV_QCOM_image_processing3\0" // IR(6013, 27)
  "SPV_QCOM_image_vector_read_write\0" // IR(6040, 33)
  "SPV_QCOM_multiple_wait_queues\0" // IR(6073, 30)
  "SPV_QCOM_subgroup_size\0" // IR(6103, 23)
  "SPV_QCOM_tile_shading\0" // IR(6126, 22)
  "SPV_SAMSUNG_intrinsic\0" // IR(6148, 22)
  "SPV_VALIDATOR_ignore_type_decl_unique\0" // IR(6170, 38)
  "SPV_VALVE_mixed_float_dot_product\0" // IR(6208, 34)
  "ReadOnly\0" // IR(6242, 9)
  "Kernel\0" // IR(6251, 7)
  "WriteOnly\0" // IR(6258, 10)
  "ReadWrite\0" // IR(6268, 10)
  "AccessShape2x1QCOM\0" // IR(6278, 19)
  "AccessShape3x1QCOM\0" // IR(6297, 19)
  "AccessShape4x1QCOM\0" // IR(6316, 19)
  "AccessShape2x2QCOM\0" // IR(6335, 19)
  "Logical\0" // IR(6354, 8)
  "Physical32\0" // IR(6362, 11)
  "Addresses\0" // IR(6373, 10)
  "Physical64\0" // IR(6383, 11)
  "PhysicalStorageBuffer64\0" // IR(6394, 24)
  "PhysicalStorageBuffer64EXT\0" // IR(6418, 27)
  "PhysicalStorageBufferAddresses\0" // IR(6445, 31)
  "Position\0" // IR(6476, 9)
  "Shader\0" // IR(6485, 7)
  "PointSize\0" // IR(6492, 10)
  "ClipDistance\0" // IR(6502, 13)
  "CullDistance\0" // IR(6515, 13)
  "VertexId\0" // IR(6528, 9)
  "InstanceId\0" // IR(6537, 11)
  "PrimitiveId\0" // IR(6548, 12)
  "Geometry\0" // IR(6560, 9)
  "Tessellation\0" // IR(6569, 13)
  "RayTracingNV\0" // IR(6582, 13)
  "RayTracingKHR\0" // IR(6595, 14)
  "MeshShadingNV\0" // IR(6609, 14)
  "MeshShadingEXT\0" // IR(6623, 15)
  "InvocationId\0" // IR(6638, 13)
  "Layer\0" // IR(6651, 6)
  "ShaderLayer\0" // IR(6657, 12)
  "ShaderViewportIndexLayerEXT\0" // IR(6669, 28)
  "ViewportIndex\0" // IR(6697, 14)
  "MultiViewport\0" // IR(6711, 14)
  "ShaderViewportIndex\0" // IR(6725, 20)
  "TessLevelOuter\0" // IR(6745, 15)
  "TessLevelInner\0" // IR(6760, 15)
  "TessCoord\0" // IR(6775, 10)
  "PatchVertices\0" // IR(6785, 14)
  "FragCoord\0" // IR(6799, 10)
  "PointCoord\0" // IR(6809, 11)
  "FrontFacing\0" // IR(6820, 12)
  "SampleId\0" // IR(6832, 9)
  "SampleRateShading\0" // IR(6841, 18)
  "SamplePosition\0" // IR(6859, 15)
  "SampleMask\0" // IR(6874, 11)
  "FragDepth\0" // IR(6885, 10)
  "HelperInvocation\0" // IR(6895, 17)
  "NumWorkgroups\0" // IR(6912, 14)
  "WorkgroupSize\0" // IR(6926, 14)
  "WorkgroupId\0" // IR(6940, 12)
  "LocalInvocationId\0" // IR(6952, 18)
  "GlobalInvocationId\0" // IR(6970, 19)
  "LocalInvocationIndex\0" // IR(6989, 21)
  "WorkDim\0" // IR(7010, 8)
  "GlobalSize\0" // IR(7018, 11)
  "EnqueuedWorkgroupSize\0" // IR(7029, 22)
  "GlobalOffset\0" // IR(7051, 13)
  "GlobalLinearId\0" // IR(7064, 15)
  "SubgroupSize\0" // IR(7079, 13)
  "GroupNonUniform\0" // IR(7092, 16)
  "SubgroupBallotKHR\0" // IR(7108, 18)
  "SubgroupMaxSize\0" // IR(7126, 16)
  "NumSubgroups\0" // IR(7142, 13)
  "NumEnqueuedSubgroups\0" // IR(7155, 21)
  "SubgroupId\0" // IR(7176, 11)
  "SubgroupLocalInvocationId\0" // IR(7187, 26)
  "VertexIndex\0" // IR(7213, 12)
  "InstanceIndex\0" // IR(7225, 14)
  "CoreIDARM\0" // IR(7239, 10)
  "CoreBuiltinsARM\0" // IR(7249, 16)
  "CoreCountARM\0" // IR(7265, 13)
  "CoreMaxIDARM\0" // IR(7278, 13)
  "WarpIDARM\0" // IR(7291, 10)
  "WarpMaxIDARM\0" // IR(7301, 13)
  "SubgroupEqMask\0" // IR(7314, 15)
  "SubgroupEqMaskKHR\0" // IR(7329, 18)
  "GroupNonUniformBallot\0" // IR(7347, 22)
  "SubgroupGeMask\0" // IR(7369, 15)
  "SubgroupGeMaskKHR\0" // IR(7384, 18)
  "SubgroupGtMask\0" // IR(7402, 15)
  "SubgroupGtMaskKHR\0" // IR(7417, 18)
  "SubgroupLeMask\0" // IR(7435, 15)
  "SubgroupLeMaskKHR\0" // IR(7450, 18)
  "SubgroupLtMask\0" // IR(7468, 15)
  "SubgroupLtMaskKHR\0" // IR(7483, 18)
  "BaseVertex\0" // IR(7501, 11)
  "DrawParameters\0" // IR(7512, 15)
  "BaseInstance\0" // IR(7527, 13)
  "DrawIndex\0" // IR(7540, 10)
  "PrimitiveShadingRateKHR\0" // IR(7550, 24)
  "FragmentShadingRateKHR\0" // IR(7574, 23)
  "DeviceIndex\0" // IR(7597, 12)
  "DeviceGroup\0" // IR(7609, 12)
  "ViewIndex\0" // IR(7621, 10)
  "MultiView\0" // IR(7631, 10)
  "ShadingRateKHR\0" // IR(7641, 15)
  "TileOffsetQCOM\0" // IR(7656, 15)
  "TileShadingQCOM\0" // IR(7671, 16)
  "TileDimensionQCOM\0" // IR(7687, 18)
  "TileApronSizeQCOM\0" // IR(7705, 18)
  "BaryCoordNoPerspAMD\0" // IR(7723, 20)
  "BaryCoordNoPerspCentroidAMD\0" // IR(7743, 28)
  "BaryCoordNoPerspSampleAMD\0" // IR(7771, 26)
  "BaryCoordSmoothAMD\0" // IR(7797, 19)
  "BaryCoordSmoothCentroidAMD\0" // IR(7816, 27)
  "BaryCoordSmoothSampleAMD\0" // IR(7843, 25)
  "BaryCoordPullModelAMD\0" // IR(7868, 22)
  "FragStencilRefEXT\0" // IR(7890, 18)
  "StencilExportEXT\0" // IR(7908, 17)
  "RemainingRecursionLevelsAMDX\0" // IR(7925, 29)
  "ShaderEnqueueAMDX\0" // IR(7954, 18)
  "ShaderIndexAMDX\0" // IR(7972, 16)
  "SamplerHeapEXT\0" // IR(7988, 15)
  "DescriptorHeapEXT\0" // IR(8003, 18)
  "ResourceHeapEXT\0" // IR(8021, 16)
  "HitInstanceLevelAMDX\0" // IR(8037, 21)
  "RayTracingMultiLevelAccelerationStructureAMDX\0" // IR(8058, 46)
  "ViewportMaskNV\0" // IR(8104, 15)
  "ShaderViewportMaskNV\0" // IR(8119, 21)
  "SecondaryPositionNV\0" // IR(8140, 20)
  "ShaderStereoViewNV\0" // IR(8160, 19)
  "SecondaryViewportMaskNV\0" // IR(8179, 24)
  "PositionPerViewNV\0" // IR(8203, 18)
  "PerViewAttributesNV\0" // IR(8221, 20)
  "ViewportMaskPerViewNV\0" // IR(8241, 22)
  "FullyCoveredEXT\0" // IR(8263, 16)
  "FragmentFullyCoveredEXT\0" // IR(8279, 24)
  "TaskCountNV\0" // IR(8303, 12)
  "PrimitiveCountNV\0" // IR(8315, 17)
  "PrimitiveIndicesNV\0" // IR(8332, 19)
  "ClipDistancePerViewNV\0" // IR(8351, 22)
  "CullDistancePerViewNV\0" // IR(8373, 22)
  "LayerPerViewNV\0" // IR(8395, 15)
  "MeshViewCountNV\0" // IR(8410, 16)
  "MeshViewIndicesNV\0" // IR(8426, 18)
  "BaryCoordKHR\0" // IR(8444, 13)
  "BaryCoordNV\0" // IR(8457, 12)
  "FragmentBarycentricKHR\0" // IR(8469, 23)
  "BaryCoordNoPerspKHR\0" // IR(8492, 20)
  "BaryCoordNoPerspNV\0" // IR(8512, 19)
  "FragSizeEXT\0" // IR(8531, 12)
  "FragmentSizeNV\0" // IR(8543, 15)
  "FragmentDensityEXT\0" // IR(8558, 19)
  "FragInvocationCountEXT\0" // IR(8577, 23)
  "InvocationsPerPixelNV\0" // IR(8600, 22)
  "PrimitivePointIndicesEXT\0" // IR(8622, 25)
  "PrimitiveLineIndicesEXT\0" // IR(8647, 24)
  "PrimitiveTriangleIndicesEXT\0" // IR(8671, 28)
  "CullPrimitiveEXT\0" // IR(8699, 17)
  "LaunchIdKHR\0" // IR(8716, 12)
  "LaunchIdNV\0" // IR(8728, 11)
  "LaunchSizeKHR\0" // IR(8739, 14)
  "LaunchSizeNV\0" // IR(8753, 13)
  "WorldRayOriginKHR\0" // IR(8766, 18)
  "WorldRayOriginNV\0" // IR(8784, 17)
  "WorldRayDirectionKHR\0" // IR(8801, 21)
  "WorldRayDirectionNV\0" // IR(8822, 20)
  "ObjectRayOriginKHR\0" // IR(8842, 19)
  "ObjectRayOriginNV\0" // IR(8861, 18)
  "ObjectRayDirectionKHR\0" // IR(8879, 22)
  "ObjectRayDirectionNV\0" // IR(8901, 21)
  "RayTminKHR\0" // IR(8922, 11)
  "RayTminNV\0" // IR(8933, 10)
  "RayTmaxKHR\0" // IR(8943, 11)
  "RayTmaxNV\0" // IR(8954, 10)
  "InstanceCustomIndexKHR\0" // IR(8964, 23)
  "InstanceCustomIndexNV\0" // IR(8987, 22)
  "ObjectToWorldKHR\0" // IR(9009, 17)
  "ObjectToWorldNV\0" // IR(9026, 16)
  "WorldToObjectKHR\0" // IR(9042, 17)
  "WorldToObjectNV\0" // IR(9059, 16)
  "HitTNV\0" // IR(9075, 7)
  "HitKindKHR\0" // IR(9082, 11)
  "HitKindNV\0" // IR(9093, 10)
  "CurrentRayTimeNV\0" // IR(9103, 17)
  "RayTracingMotionBlurNV\0" // IR(9120, 23)
  "HitTriangleVertexPositionsKHR\0" // IR(9143, 30)
  "RayTracingPositionFetchKHR\0" // IR(9173, 27)
  "HitMicroTriangleVertexPositionsNV\0" // IR(9200, 34)
  "RayTracingDisplacementMicromapNV\0" // IR(9234, 33)
  "HitMicroTriangleVertexBarycentricsNV\0" // IR(9267, 37)
  "IncomingRayFlagsKHR\0" // IR(9304, 20)
  "IncomingRayFlagsNV\0" // IR(9324, 19)
  "RayGeometryIndexKHR\0" // IR(9343, 20)
  "HitIsSphereNV\0" // IR(9363, 14)
  "RayTracingSpheresGeometryNV\0" // IR(9377, 28)
  "HitIsLSSNV\0" // IR(9405, 11)
  "RayTracingLinearSweptSpheresGeometryNV\0" // IR(9416, 39)
  "HitSpherePositionNV\0" // IR(9455, 20)
  "WarpsPerSMNV\0" // IR(9475, 13)
  "ShaderSMBuiltinsNV\0" // IR(9488, 19)
  "SMCountNV\0" // IR(9507, 10)
  "WarpIDNV\0" // IR(9517, 9)
  "SMIDNV\0" // IR(9526, 7)
  "HitLSSPositionsNV\0" // IR(9533, 18)
  "HitKindFrontFacingMicroTriangleNV\0" // IR(9551, 34)
  "HitKindBackFacingMicroTriangleNV\0" // IR(9585, 33)
  "HitSphereRadiusNV\0" // IR(9618, 18)
  "HitLSSRadiiNV\0" // IR(9636, 14)
  "ClusterIDNV\0" // IR(9650, 12)
  "RayTracingClusterAccelerationStructureNV\0" // IR(9662, 41)
  "CullMaskKHR\0" // IR(9703, 12)
  "RayCullMaskKHR\0" // IR(9715, 15)
  "DeviceBarrierExecutionValidINTEL\0" // IR(9730, 33)
  "DeviceBarrierValidINTEL\0" // IR(9763, 24)
  "DeviceBarrierINTEL\0" // IR(9787, 19)
  "Matrix\0" // IR(9806, 7)
  "Linkage\0" // IR(9813, 8)
  "Vector16\0" // IR(9821, 9)
  "Float16Buffer\0" // IR(9830, 14)
  "Float16\0" // IR(9844, 8)
  "Float64\0" // IR(9852, 8)
  "Int64\0" // IR(9860, 6)
  "Int64Atomics\0" // IR(9866, 13)
  "ImageBasic\0" // IR(9879, 11)
  "ImageReadWrite\0" // IR(9890, 15)
  "ImageMipmap\0" // IR(9905, 12)
  "Pipes\0" // IR(9917, 6)
  "Groups\0" // IR(9923, 7)
  "DeviceEnqueue\0" // IR(9930, 14)
  "LiteralSampler\0" // IR(9944, 15)
  "AtomicStorage\0" // IR(9959, 14)
  "Int16\0" // IR(9973, 6)
  "TessellationPointSize\0" // IR(9979, 22)
  "GeometryPointSize\0" // IR(10001, 18)
  "ImageGatherExtended\0" // IR(10019, 20)
  "StorageImageMultisample\0" // IR(10039, 24)
  "UniformBufferArrayDynamicIndexing\0" // IR(10063, 34)
  "SampledImageArrayDynamicIndexing\0" // IR(10097, 33)
  "StorageBufferArrayDynamicIndexing\0" // IR(10130, 34)
  "StorageImageArrayDynamicIndexing\0" // IR(10164, 33)
  "ImageCubeArray\0" // IR(10197, 15)
  "SampledCubeArray\0" // IR(10212, 17)
  "ImageRect\0" // IR(10229, 10)
  "SampledRect\0" // IR(10239, 12)
  "GenericPointer\0" // IR(10251, 15)
  "Int8\0" // IR(10266, 5)
  "InputAttachment\0" // IR(10271, 16)
  "SparseResidency\0" // IR(10287, 16)
  "MinLod\0" // IR(10303, 7)
  "Sampled1D\0" // IR(10310, 10)
  "Image1D\0" // IR(10320, 8)
  "SampledBuffer\0" // IR(10328, 14)
  "ImageBuffer\0" // IR(10342, 12)
  "ImageMSArray\0" // IR(10354, 13)
  "StorageImageExtendedFormats\0" // IR(10367, 28)
  "ImageQuery\0" // IR(10395, 11)
  "DerivativeControl\0" // IR(10406, 18)
  "InterpolationFunction\0" // IR(10424, 22)
  "TransformFeedback\0" // IR(10446, 18)
  "GeometryStreams\0" // IR(10464, 16)
  "StorageImageReadWithoutFormat\0" // IR(10480, 30)
  "StorageImageWriteWithoutFormat\0" // IR(10510, 31)
  "SubgroupDispatch\0" // IR(10541, 17)
  "NamedBarrier\0" // IR(10558, 13)
  "PipeStorage\0" // IR(10571, 12)
  "GroupNonUniformVote\0" // IR(10583, 20)
  "GroupNonUniformArithmetic\0" // IR(10603, 26)
  "GroupNonUniformShuffle\0" // IR(10629, 23)
  "GroupNonUniformShuffleRelative\0" // IR(10652, 31)
  "GroupNonUniformClustered\0" // IR(10683, 25)
  "GroupNonUniformQuad\0" // IR(10708, 20)
  "UniformDecoration\0" // IR(10728, 18)
  "TileImageColorReadAccessEXT\0" // IR(10746, 28)
  "TileImageDepthReadAccessEXT\0" // IR(10774, 28)
  "TileImageStencilReadAccessEXT\0" // IR(10802, 30)
  "TensorsARM\0" // IR(10832, 11)
  "StorageTensorArrayDynamicIndexingARM\0" // IR(10843, 37)
  "StorageTensorArrayNonUniformIndexingARM\0" // IR(10880, 40)
  "GraphARM\0" // IR(10920, 9)
  "CooperativeMatrixLayoutsARM\0" // IR(10929, 28)
  "Float8EXT\0" // IR(10957, 10)
  "Float8CooperativeMatrixEXT\0" // IR(10967, 27)
  "CooperativeMatrixKHR\0" // IR(10994, 21)
  "Float6EXT\0" // IR(11015, 10)
  "Float4EXT\0" // IR(11025, 10)
  "Float8UnsignedE8M0EXT\0" // IR(11035, 22)
  "MXInt8EXT\0" // IR(11057, 10)
  "BitcastExtractEXT\0" // IR(11067, 18)
  "WorkgroupMemoryExplicitLayoutKHR\0" // IR(11085, 33)
  "WorkgroupMemoryExplicitLayout8BitAccessKHR\0" // IR(11118, 43)
  "WorkgroupMemoryExplicitLayout16BitAccessKHR\0" // IR(11161, 44)
  "SubgroupVoteKHR\0" // IR(11205, 16)
  "StorageBuffer16BitAccess\0" // IR(11221, 25)
  "StorageUniformBufferBlock16\0" // IR(11246, 28)
  "UniformAndStorageBuffer16BitAccess\0" // IR(11274, 35)
  "StorageUniform16\0" // IR(11309, 17)
  "StoragePushConstant16\0" // IR(11326, 22)
  "StorageInputOutput16\0" // IR(11348, 21)
  "VariablePointersStorageBuffer\0" // IR(11369, 30)
  "VariablePointers\0" // IR(11399, 17)
  "AtomicStorageOps\0" // IR(11416, 17)
  "SampleMaskPostDepthCoverage\0" // IR(11433, 28)
  "StorageBuffer8BitAccess\0" // IR(11461, 24)
  "UniformAndStorageBuffer8BitAccess\0" // IR(11485, 34)
  "StoragePushConstant8\0" // IR(11519, 21)
  "DenormPreserve\0" // IR(11540, 15)
  "DenormFlushToZero\0" // IR(11555, 18)
  "SignedZeroInfNanPreserve\0" // IR(11573, 25)
  "RoundingModeRTE\0" // IR(11598, 16)
  "RoundingModeRTZ\0" // IR(11614, 16)
  "RayQueryProvisionalKHR\0" // IR(11630, 23)
  "RayQueryKHR\0" // IR(11653, 12)
  "UntypedPointersKHR\0" // IR(11665, 19)
  "RayTraversalPrimitiveCullingKHR\0" // IR(11684, 32)
  "TextureSampleWeightedQCOM\0" // IR(11716, 26)
  "TextureBoxFilterQCOM\0" // IR(11742, 21)
  "TextureBlockMatchQCOM\0" // IR(11763, 22)
  "CooperativeMatrixConversionQCOM\0" // IR(11785, 32)
  "TextureBlockMatch2QCOM\0" // IR(11817, 23)
  "BFloat16MulAddQCOM\0" // IR(11840, 19)
  "SubgroupSizeQCOM\0" // IR(11859, 17)
  "VectorImageOperationsQCOM\0" // IR(11876, 26)
  "MultipleWaitQueuesQCOM\0" // IR(11902, 23)
  "ImageGatherLinearQCOM\0" // IR(11925, 22)
  "ImageGatherExtendedModesQCOM\0" // IR(11947, 29)
  "Float16ImageAMD\0" // IR(11976, 16)
  "ImageGatherBiasLodAMD\0" // IR(11992, 22)
  "FragmentMaskAMD\0" // IR(12014, 16)
  "ImageReadWriteLodAMD\0" // IR(12030, 21)
  "Int64ImageEXT\0" // IR(12051, 14)
  "ShaderClockKHR\0" // IR(12065, 15)
  "QuadControlKHR\0" // IR(12080, 15)
  "Int4TypeINTEL\0" // IR(12095, 14)
  "Int4CooperativeMatrixINTEL\0" // IR(12109, 27)
  "BFloat16TypeKHR\0" // IR(12136, 16)
  "BFloat16DotProductKHR\0" // IR(12152, 22)
  "BFloat16CooperativeMatrixKHR\0" // IR(12174, 29)
  "AbortKHR\0" // IR(12203, 9)
  "ConstantDataKHR\0" // IR(12212, 16)
  "PoisonFreezeKHR\0" // IR(12228, 16)
  "WeakLinkageAMD\0" // IR(12244, 15)
  "RayQueryMultiLevelAccelerationStructureAMDX\0" // IR(12259, 44)
  "SampleMaskOverrideCoverageNV\0" // IR(12303, 29)
  "GeometryShaderPassthroughNV\0" // IR(12332, 28)
  "ShaderViewportIndexLayerNV\0" // IR(12360, 27)
  "ImageFootprintNV\0" // IR(12387, 17)
  "FragmentBarycentricNV\0" // IR(12404, 22)
  "ComputeDerivativeGroupQuadsKHR\0" // IR(12426, 31)
  "ComputeDerivativeGroupQuadsNV\0" // IR(12457, 30)
  "ShadingRateNV\0" // IR(12487, 14)
  "GroupNonUniformPartitionedEXT\0" // IR(12501, 30)
  "GroupNonUniformPartitionedNV\0" // IR(12531, 29)
  "ShaderNonUniform\0" // IR(12560, 17)
  "ShaderNonUniformEXT\0" // IR(12577, 20)
  "RuntimeDescriptorArray\0" // IR(12597, 23)
  "RuntimeDescriptorArrayEXT\0" // IR(12620, 26)
  "InputAttachmentArrayDynamicIndexing\0" // IR(12646, 36)
  "InputAttachmentArrayDynamicIndexingEXT\0" // IR(12682, 39)
  "UniformTexelBufferArrayDynamicIndexing\0" // IR(12721, 39)
  "UniformTexelBufferArrayDynamicIndexingEXT\0" // IR(12760, 42)
  "StorageTexelBufferArrayDynamicIndexing\0" // IR(12802, 39)
  "StorageTexelBufferArrayDynamicIndexingEXT\0" // IR(12841, 42)
  "UniformBufferArrayNonUniformIndexing\0" // IR(12883, 37)
  "UniformBufferArrayNonUniformIndexingEXT\0" // IR(12920, 40)
  "SampledImageArrayNonUniformIndexing\0" // IR(12960, 36)
  "SampledImageArrayNonUniformIndexingEXT\0" // IR(12996, 39)
  "StorageBufferArrayNonUniformIndexing\0" // IR(13035, 37)
  "StorageBufferArrayNonUniformIndexingEXT\0" // IR(13072, 40)
  "StorageImageArrayNonUniformIndexing\0" // IR(13112, 36)
  "StorageImageArrayNonUniformIndexingEXT\0" // IR(13148, 39)
  "InputAttachmentArrayNonUniformIndexing\0" // IR(13187, 39)
  "InputAttachmentArrayNonUniformIndexingEXT\0" // IR(13226, 42)
  "UniformTexelBufferArrayNonUniformIndexing\0" // IR(13268, 42)
  "UniformTexelBufferArrayNonUniformIndexingEXT\0" // IR(13310, 45)
  "StorageTexelBufferArrayNonUniformIndexing\0" // IR(13355, 42)
  "StorageTexelBufferArrayNonUniformIndexingEXT\0" // IR(13397, 45)
  "VulkanMemoryModel\0" // IR(13442, 18)
  "VulkanMemoryModelKHR\0" // IR(13460, 21)
  "VulkanMemoryModelDeviceScope\0" // IR(13481, 29)
  "VulkanMemoryModelDeviceScopeKHR\0" // IR(13510, 32)
  "PhysicalStorageBufferAddressesEXT\0" // IR(13542, 34)
  "ComputeDerivativeGroupLinearKHR\0" // IR(13576, 32)
  "ComputeDerivativeGroupLinearNV\0" // IR(13608, 31)
  "RayTracingProvisionalKHR\0" // IR(13639, 25)
  "CooperativeMatrixNV\0" // IR(13664, 20)
  "FragmentShaderSampleInterlockEXT\0" // IR(13684, 33)
  "FragmentShaderShadingRateInterlockEXT\0" // IR(13717, 38)
  "FragmentShaderPixelInterlockEXT\0" // IR(13755, 32)
  "DemoteToHelperInvocation\0" // IR(13787, 25)
  "DemoteToHelperInvocationEXT\0" // IR(13812, 28)
  "DisplacementMicromapNV\0" // IR(13840, 23)
  "RayTracingOpacityMicromapKHR\0" // IR(13863, 29)
  "RayTracingOpacityMicromapEXT\0" // IR(13892, 29)
  "ShaderInvocationReorderNV\0" // IR(13921, 26)
  "ShaderInvocationReorderEXT\0" // IR(13947, 27)
  "BindlessTextureNV\0" // IR(13974, 18)
  "RayQueryPositionFetchKHR\0" // IR(13992, 25)
  "CooperativeVectorNV\0" // IR(14017, 20)
  "AtomicFloat16VectorNV\0" // IR(14037, 22)
  "RawAccessChainsNV\0" // IR(14059, 18)
  "PushConstantBanksNV\0" // IR(14077, 20)
  "LongVectorEXT\0" // IR(14097, 14)
  "Shader64BitIndexingEXT\0" // IR(14111, 23)
  "CooperativeMatrixConversionsEXT\0" // IR(14134, 32)
  "CooperativeMatrixReductionsEXT\0" // IR(14166, 31)
  "CooperativeMatrixReductionsNV\0" // IR(14197, 30)
  "CooperativeMatrixConversionsNV\0" // IR(14227, 31)
  "CooperativeMatrixPerElementOperationsEXT\0" // IR(14258, 41)
  "CooperativeMatrixPerElementOperationsNV\0" // IR(14299, 40)
  "CooperativeMatrixTensorAddressingNV\0" // IR(14339, 36)
  "CooperativeMatrixBlockLoadsNV\0" // IR(14375, 30)
  "CooperativeVectorTrainingNV\0" // IR(14405, 28)
  "CooperativeMatrixGetCoordinateEXT\0" // IR(14433, 34)
  "TensorAddressingNV\0" // IR(14467, 19)
  "CooperativeMatrixDecodeVectorNV\0" // IR(14486, 32)
  "SubgroupShuffleINTEL\0" // IR(14518, 21)
  "SubgroupBufferBlockIOINTEL\0" // IR(14539, 27)
  "SubgroupImageBlockIOINTEL\0" // IR(14566, 26)
  "SubgroupImageMediaBlockIOINTEL\0" // IR(14592, 31)
  "RoundToInfinityINTEL\0" // IR(14623, 21)
  "FloatingPointModeINTEL\0" // IR(14644, 23)
  "IntegerFunctions2INTEL\0" // IR(14667, 23)
  "FunctionPointersINTEL\0" // IR(14690, 22)
  "IndirectReferencesINTEL\0" // IR(14712, 24)
  "AsmINTEL\0" // IR(14736, 9)
  "AtomicFloat32MinMaxEXT\0" // IR(14745, 23)
  "AtomicFloat64MinMaxEXT\0" // IR(14768, 23)
  "AtomicFloat16MinMaxEXT\0" // IR(14791, 23)
  "VectorComputeINTEL\0" // IR(14814, 19)
  "VectorAnyINTEL\0" // IR(14833, 15)
  "ExpectAssumeKHR\0" // IR(14848, 16)
  "SubgroupAvcMotionEstimationINTEL\0" // IR(14864, 33)
  "SubgroupAvcMotionEstimationIntraINTEL\0" // IR(14897, 38)
  "SubgroupAvcMotionEstimationChromaINTEL\0" // IR(14935, 39)
  "VariableLengthArrayINTEL\0" // IR(14974, 25)
  "FunctionFloatControlINTEL\0" // IR(14999, 26)
  "FPGAMemoryAttributesALTERA\0" // IR(15025, 27)
  "FPGAMemoryAttributesINTEL\0" // IR(15052, 26)
  "FPFastMathModeINTEL\0" // IR(15078, 20)
  "ArbitraryPrecisionIntegersALTERA\0" // IR(15098, 33)
  "ArbitraryPrecisionIntegersINTEL\0" // IR(15131, 32)
  "ArbitraryPrecisionFloatingPointALTERA\0" // IR(15163, 38)
  "ArbitraryPrecisionFloatingPointINTEL\0" // IR(15201, 37)
  "UnstructuredLoopControlsINTEL\0" // IR(15238, 30)
  "FPGALoopControlsALTERA\0" // IR(15268, 23)
  "FPGALoopControlsINTEL\0" // IR(15291, 22)
  "KernelAttributesINTEL\0" // IR(15313, 22)
  "FPGAKernelAttributesINTEL\0" // IR(15335, 26)
  "FPGAMemoryAccessesALTERA\0" // IR(15361, 25)
  "FPGAMemoryAccessesINTEL\0" // IR(15386, 24)
  "FPGAClusterAttributesALTERA\0" // IR(15410, 28)
  "FPGAClusterAttributesINTEL\0" // IR(15438, 27)
  "LoopFuseALTERA\0" // IR(15465, 15)
  "LoopFuseINTEL\0" // IR(15480, 14)
  "FPGADSPControlALTERA\0" // IR(15494, 21)
  "FPGADSPControlINTEL\0" // IR(15515, 20)
  "MemoryAccessAliasingINTEL\0" // IR(15535, 26)
  "FPGAInvocationPipeliningAttributesALTERA\0" // IR(15561, 41)
  "FPGAInvocationPipeliningAttributesINTEL\0" // IR(15602, 40)
  "FPGABufferLocationALTERA\0" // IR(15642, 25)
  "FPGABufferLocationINTEL\0" // IR(15667, 24)
  "ArbitraryPrecisionFixedPointALTERA\0" // IR(15691, 35)
  "ArbitraryPrecisionFixedPointINTEL\0" // IR(15726, 34)
  "USMStorageClassesALTERA\0" // IR(15760, 24)
  "USMStorageClassesINTEL\0" // IR(15784, 23)
  "RuntimeAlignedAttributeALTERA\0" // IR(15807, 30)
  "RuntimeAlignedAttributeINTEL\0" // IR(15837, 29)
  "IOPipesALTERA\0" // IR(15866, 14)
  "IOPipesINTEL\0" // IR(15880, 13)
  "BlockingPipesALTERA\0" // IR(15893, 20)
  "BlockingPipesINTEL\0" // IR(15913, 19)
  "FPGARegALTERA\0" // IR(15932, 14)
  "FPGARegINTEL\0" // IR(15946, 13)
  "DotProductInputAll\0" // IR(15959, 19)
  "DotProductInputAllKHR\0" // IR(15978, 22)
  "DotProductInput4x8Bit\0" // IR(16000, 22)
  "DotProductInput4x8BitKHR\0" // IR(16022, 25)
  "DotProductInput4x8BitPacked\0" // IR(16047, 28)
  "DotProductInput4x8BitPackedKHR\0" // IR(16075, 31)
  "DotProduct\0" // IR(16106, 11)
  "DotProductKHR\0" // IR(16117, 14)
  "ReplicatedCompositesEXT\0" // IR(16131, 24)
  "BitInstructions\0" // IR(16155, 16)
  "GroupNonUniformRotateKHR\0" // IR(16171, 25)
  "FloatControls2\0" // IR(16196, 15)
  "FMAKHR\0" // IR(16211, 7)
  "RayTracingOpacityMicromapExecutionModeKHR\0" // IR(16218, 42)
  "AtomicFloat32AddEXT\0" // IR(16260, 20)
  "AtomicFloat64AddEXT\0" // IR(16280, 20)
  "LongCompositesINTEL\0" // IR(16300, 20)
  "OptNoneEXT\0" // IR(16320, 11)
  "OptNoneINTEL\0" // IR(16331, 13)
  "AtomicFloat16AddEXT\0" // IR(16344, 20)
  "DebugInfoModuleINTEL\0" // IR(16364, 21)
  "BFloat16ConversionINTEL\0" // IR(16385, 24)
  "SplitBarrierEXT\0" // IR(16409, 16)
  "SplitBarrierINTEL\0" // IR(16425, 18)
  "ArithmeticFenceEXT\0" // IR(16443, 19)
  "FPGAClusterAttributesV2ALTERA\0" // IR(16462, 30)
  "FPGAClusterAttributesV2INTEL\0" // IR(16492, 29)
  "FPGAKernelAttributesv2INTEL\0" // IR(16521, 28)
  "TaskSequenceALTERA\0" // IR(16549, 19)
  "TaskSequenceINTEL\0" // IR(16568, 18)
  "FPMaxErrorINTEL\0" // IR(16586, 16)
  "FPGALatencyControlALTERA\0" // IR(16602, 25)
  "FPGALatencyControlINTEL\0" // IR(16627, 24)
  "FPGAArgumentInterfacesALTERA\0" // IR(16651, 29)
  "FPGAArgumentInterfacesINTEL\0" // IR(16680, 28)
  "GlobalVariableHostAccessINTEL\0" // IR(16708, 30)
  "GlobalVariableFPGADecorationsALTERA\0" // IR(16738, 36)
  "GlobalVariableFPGADecorationsINTEL\0" // IR(16774, 35)
  "SubgroupBitcastShuffleINTEL\0" // IR(16809, 28)
  "Float8MatrixMultiplyAccumulateINTEL\0" // IR(16837, 36)
  "Float4MatrixMultiplyAccumulateINTEL\0" // IR(16873, 36)
  "FloatConversionsFToFINTEL\0" // IR(16909, 26)
  "FloatConversionsFToSINTEL\0" // IR(16935, 26)
  "SubgroupBufferPrefetchINTEL\0" // IR(16961, 28)
  "BFloat16ArithmeticEXT\0" // IR(16989, 22)
  "Subgroup2DBlockIOINTEL\0" // IR(17011, 23)
  "Subgroup2DBlockTransformINTEL\0" // IR(17034, 30)
  "Subgroup2DBlockTransposeINTEL\0" // IR(17064, 30)
  "SubgroupMatrixMultiplyAccumulateINTEL\0" // IR(17094, 38)
  "TernaryBitwiseFunctionINTEL\0" // IR(17132, 28)
  "UntypedVariableLengthArrayINTEL\0" // IR(17160, 32)
  "SpecConditionalINTEL\0" // IR(17192, 21)
  "FunctionVariantsINTEL\0" // IR(17213, 22)
  "AtomicBFloat16AddINTEL\0" // IR(17235, 23)
  "AtomicBFloat16MinMaxINTEL\0" // IR(17258, 26)
  "PredicatedIOINTEL\0" // IR(17284, 18)
  "AtomicInt16CompareExchangeINTEL\0" // IR(17302, 32)
  "Int16AtomicsINTEL\0" // IR(17334, 18)
  "AtomicBFloat16LoadStoreINTEL\0" // IR(17352, 29)
  "RoundedDivideSqrtINTEL\0" // IR(17381, 23)
  "PauseINTEL\0" // IR(17404, 11)
  "GroupUniformArithmeticKHR\0" // IR(17415, 26)
  "TensorFloat32RoundingINTEL\0" // IR(17441, 27)
  "MaskedGatherScatterINTEL\0" // IR(17468, 25)
  "CacheControlsINTEL\0" // IR(17493, 19)
  "RegisterLimitsINTEL\0" // IR(17512, 20)
  "BindlessImagesINTEL\0" // IR(17532, 20)
  "DotProductFloat16AccFloat32VALVE\0" // IR(17552, 33)
  "DotProductFloat16AccFloat16VALVE\0" // IR(17585, 33)
  "DotProductBFloat16AccVALVE\0" // IR(17618, 27)
  "DotProductFloat8AccFloat32VALVE\0" // IR(17645, 32)
  "IntrinsicSAMSUNG\0" // IR(17677, 17)
  "Unspecified\0" // IR(17694, 12)
  "Address\0" // IR(17706, 8)
  "Boolean\0" // IR(17714, 8)
  "Float\0" // IR(17722, 6)
  "Signed\0" // IR(17728, 7)
  "SignedChar\0" // IR(17735, 11)
  "Unsigned\0" // IR(17746, 9)
  "UnsignedChar\0" // IR(17755, 13)
  "Class\0" // IR(17768, 6)
  "Structure\0" // IR(17774, 10)
  "Union\0" // IR(17784, 6)
  "ImportedModule\0" // IR(17790, 15)
  "ImportedDeclaration\0" // IR(17805, 20)
  "None\0" // IR(17825, 5)
  "FlagIsProtected\0" // IR(17830, 16)
  "FlagIsPrivate\0" // IR(17846, 14)
  "FlagIsPublic\0" // IR(17860, 13)
  "FlagIsLocal\0" // IR(17873, 12)
  "FlagIsDefinition\0" // IR(17885, 17)
  "FlagFwdDecl\0" // IR(17902, 12)
  "FlagArtificial\0" // IR(17914, 15)
  "FlagExplicit\0" // IR(17929, 13)
  "FlagPrototyped\0" // IR(17942, 15)
  "FlagObjectPointer\0" // IR(17957, 18)
  "FlagStaticMember\0" // IR(17975, 17)
  "FlagIndirectVariable\0" // IR(17992, 21)
  "FlagLValueReference\0" // IR(18013, 20)
  "FlagRValueReference\0" // IR(18033, 20)
  "FlagIsOptimized\0" // IR(18053, 16)
  "FlagIsEnumClass\0" // IR(18069, 16)
  "FlagTypePassByValue\0" // IR(18085, 20)
  "FlagTypePassByReference\0" // IR(18105, 24)
  "Deref\0" // IR(18129, 6)
  "Plus\0" // IR(18135, 5)
  "Minus\0" // IR(18140, 6)
  "SPV_OPERAND_TYPE_LITERAL_INTEGER\0" // IR(18146, 33)
  "PlusUconst\0" // IR(18179, 11)
  "BitPiece\0" // IR(18190, 9)
  "Swap\0" // IR(18199, 5)
  "Xderef\0" // IR(18204, 7)
  "StackValue\0" // IR(18211, 11)
  "Constu\0" // IR(18222, 7)
  "Fragment\0" // IR(18229, 9)
  "ConstType\0" // IR(18238, 10)
  "VolatileType\0" // IR(18248, 13)
  "RestrictType\0" // IR(18261, 13)
  "AtomicType\0" // IR(18274, 11)
  "Float16NV\0" // IR(18285, 10)
  "Float32NV\0" // IR(18295, 10)
  "Float64NV\0" // IR(18305, 10)
  "SignedInt8NV\0" // IR(18315, 13)
  "SignedInt16NV\0" // IR(18328, 14)
  "SignedInt32NV\0" // IR(18342, 14)
  "SignedInt64NV\0" // IR(18356, 14)
  "UnsignedInt8NV\0" // IR(18370, 15)
  "UnsignedInt16NV\0" // IR(18385, 16)
  "UnsignedInt32NV\0" // IR(18401, 16)
  "UnsignedInt64NV\0" // IR(18417, 16)
  "SignedInt8PackedNV\0" // IR(18433, 19)
  "UnsignedInt8PackedNV\0" // IR(18452, 21)
  "FloatE4M3NV\0" // IR(18473, 12)
  "FloatE5M2NV\0" // IR(18485, 12)
  "RowMajorKHR\0" // IR(18497, 12)
  "ColumnMajorKHR\0" // IR(18509, 15)
  "RowBlockedInterleavedARM\0" // IR(18524, 25)
  "ColumnBlockedInterleavedARM\0" // IR(18549, 28)
  "NoneKHR\0" // IR(18577, 8)
  "MatrixASignedComponentsKHR\0" // IR(18585, 27)
  "MatrixBSignedComponentsKHR\0" // IR(18612, 27)
  "MatrixCSignedComponentsKHR\0" // IR(18639, 27)
  "MatrixResultSignedComponentsKHR\0" // IR(18666, 32)
  "SaturatingAccumulationKHR\0" // IR(18698, 26)
  "Row\0" // IR(18724, 4)
  "Column\0" // IR(18728, 7)
  "2x2\0" // IR(18735, 4)
  "MatrixAKHR\0" // IR(18739, 11)
  "MatrixBKHR\0" // IR(18750, 11)
  "MatrixAccumulatorKHR\0" // IR(18761, 21)
  "RowMajorNV\0" // IR(18782, 11)
  "ColumnMajorNV\0" // IR(18793, 14)
  "InferencingOptimalNV\0" // IR(18807, 21)
  "TrainingOptimalNV\0" // IR(18828, 18)
  "RelaxedPrecision\0" // IR(18846, 17)
  "SpecId\0" // IR(18863, 7)
  "Block\0" // IR(18870, 6)
  "BufferBlock\0" // IR(18876, 12)
  "RowMajor\0" // IR(18888, 9)
  "ColMajor\0" // IR(18897, 9)
  "ArrayStride\0" // IR(18906, 12)
  "MatrixStride\0" // IR(18918, 13)
  "GLSLShared\0" // IR(18931, 11)
  "GLSLPacked\0" // IR(18942, 11)
  "CPacked\0" // IR(18953, 8)
  "SPV_OPERAND_TYPE_BUILT_IN\0" // IR(18961, 26)
  "BuiltIn\0" // IR(18987, 8)
  "NoPerspective\0" // IR(18995, 14)
  "Flat\0" // IR(19009, 5)
  "Patch\0" // IR(19014, 6)
  "Centroid\0" // IR(19020, 9)
  "Sample\0" // IR(19029, 7)
  "Invariant\0" // IR(19036, 10)
  "Restrict\0" // IR(19046, 9)
  "Aliased\0" // IR(19055, 8)
  "Volatile\0" // IR(19063, 9)
  "Constant\0" // IR(19072, 9)
  "Coherent\0" // IR(19081, 9)
  "NonWritable\0" // IR(19090, 12)
  "NonReadable\0" // IR(19102, 12)
  "Uniform\0" // IR(19114, 8)
  "SPV_OPERAND_TYPE_SCOPE_ID\0" // IR(19122, 26)
  "UniformId\0" // IR(19148, 10)
  "SaturatedConversion\0" // IR(19158, 20)
  "Stream\0" // IR(19178, 7)
  "Location\0" // IR(19185, 9)
  "Component\0" // IR(19194, 10)
  "Index\0" // IR(19204, 6)
  "Binding\0" // IR(19210, 8)
  "DescriptorSet\0" // IR(19218, 14)
  "Offset\0" // IR(19232, 7)
  "XfbBuffer\0" // IR(19239, 10)
  "XfbStride\0" // IR(19249, 10)
  "SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE\0" // IR(19259, 46)
  "FuncParamAttr\0" // IR(19305, 14)
  "SPV_OPERAND_TYPE_FP_ROUNDING_MODE\0" // IR(19319, 34)
  "FPRoundingMode\0" // IR(19353, 15)
  "SPV_OPERAND_TYPE_FP_FAST_MATH_MODE\0" // IR(19368, 35)
  "FPFastMathMode\0" // IR(19403, 15)
  "SPV_OPERAND_TYPE_LITERAL_STRING\0" // IR(19418, 32)
  "SPV_OPERAND_TYPE_LINKAGE_TYPE\0" // IR(19450, 30)
  "LinkageAttributes\0" // IR(19480, 18)
  "NoContraction\0" // IR(19498, 14)
  "InputAttachmentIndex\0" // IR(19512, 21)
  "Alignment\0" // IR(19533, 10)
  "MaxByteOffset\0" // IR(19543, 14)
  "SPV_OPERAND_TYPE_ID\0" // IR(19557, 20)
  "AlignmentId\0" // IR(19577, 12)
  "MaxByteOffsetId\0" // IR(19589, 16)
  "SaturatedToLargestFloat8NormalConversionEXT\0" // IR(19605, 44)
  "NoSignedWrap\0" // IR(19649, 13)
  "NoUnsignedWrap\0" // IR(19662, 15)
  "WeightTextureQCOM\0" // IR(19677, 18)
  "BlockMatchTextureQCOM\0" // IR(19695, 22)
  "BlockMatchSamplerQCOM\0" // IR(19717, 22)
  "ExplicitInterpAMD\0" // IR(19739, 18)
  "NodeSharesPayloadLimitsWithAMDX\0" // IR(19757, 32)
  "NodeMaxPayloadsAMDX\0" // IR(19789, 20)
  "TrackFinishWritingAMDX\0" // IR(19809, 23)
  "PayloadNodeNameAMDX\0" // IR(19832, 20)
  "PayloadNodeBaseIndexAMDX\0" // IR(19852, 25)
  "PayloadNodeSparseArrayAMDX\0" // IR(19877, 27)
  "PayloadNodeArraySizeAMDX\0" // IR(19904, 25)
  "PayloadDispatchIndirectAMDX\0" // IR(19929, 28)
  "ArrayStrideIdEXT\0" // IR(19957, 17)
  "OffsetIdEXT\0" // IR(19974, 12)
  "UTFEncodedKHR\0" // IR(19986, 14)
  "OverrideCoverageNV\0" // IR(20000, 19)
  "PassthroughNV\0" // IR(20019, 14)
  "ViewportRelativeNV\0" // IR(20033, 19)
  "SecondaryViewportRelativeNV\0" // IR(20052, 28)
  "PerPrimitiveEXT\0" // IR(20080, 16)
  "PerPrimitiveNV\0" // IR(20096, 15)
  "PerViewNV\0" // IR(20111, 10)
  "PerTaskNV\0" // IR(20121, 10)
  "PerVertexKHR\0" // IR(20131, 13)
  "PerVertexNV\0" // IR(20144, 12)
  "NonUniform\0" // IR(20156, 11)
  "NonUniformEXT\0" // IR(20167, 14)
  "RestrictPointer\0" // IR(20181, 16)
  "RestrictPointerEXT\0" // IR(20197, 19)
  "AliasedPointer\0" // IR(20216, 15)
  "AliasedPointerEXT\0" // IR(20231, 18)
  "MemberOffsetNV\0" // IR(20249, 15)
  "HitObjectShaderRecordBufferNV\0" // IR(20264, 30)
  "HitObjectShaderRecordBufferEXT\0" // IR(20294, 31)
  "BankNV\0" // IR(20325, 7)
  "BindlessSamplerNV\0" // IR(20332, 18)
  "BindlessImageNV\0" // IR(20350, 16)
  "BoundSamplerNV\0" // IR(20366, 15)
  "BoundImageNV\0" // IR(20381, 13)
  "CooperativeMatrixTransposeEXT\0" // IR(20394, 30)
  "SIMTCallINTEL\0" // IR(20424, 14)
  "ReferencedIndirectlyINTEL\0" // IR(20438, 26)
  "ClobberINTEL\0" // IR(20464, 13)
  "SideEffectsINTEL\0" // IR(20477, 17)
  "VectorComputeVariableINTEL\0" // IR(20494, 27)
  "FuncParamIOKindINTEL\0" // IR(20521, 21)
  "VectorComputeFunctionINTEL\0" // IR(20542, 27)
  "StackCallINTEL\0" // IR(20569, 15)
  "GlobalVariableOffsetINTEL\0" // IR(20584, 26)
  "CounterBuffer\0" // IR(20610, 14)
  "HlslCounterBufferGOOGLE\0" // IR(20624, 24)
  "UserSemantic\0" // IR(20648, 13)
  "HlslSemanticGOOGLE\0" // IR(20661, 19)
  "UserTypeGOOGLE\0" // IR(20680, 15)
  "FunctionRoundingModeINTEL\0" // IR(20695, 26)
  "SPV_OPERAND_TYPE_FPDENORM_MODE\0" // IR(20721, 31)
  "FunctionDenormModeINTEL\0" // IR(20752, 24)
  "RegisterALTERA\0" // IR(20776, 15)
  "RegisterINTEL\0" // IR(20791, 14)
  "MemoryALTERA\0" // IR(20805, 13)
  "MemoryINTEL\0" // IR(20818, 12)
  "NumbanksALTERA\0" // IR(20830, 15)
  "NumbanksINTEL\0" // IR(20845, 14)
  "BankwidthALTERA\0" // IR(20859, 16)
  "BankwidthINTEL\0" // IR(20875, 15)
  "MaxPrivateCopiesALTERA\0" // IR(20890, 23)
  "MaxPrivateCopiesINTEL\0" // IR(20913, 22)
  "SinglepumpALTERA\0" // IR(20935, 17)
  "SinglepumpINTEL\0" // IR(20952, 16)
  "DoublepumpALTERA\0" // IR(20968, 17)
  "DoublepumpINTEL\0" // IR(20985, 16)
  "MaxReplicatesALTERA\0" // IR(21001, 20)
  "MaxReplicatesINTEL\0" // IR(21021, 19)
  "SimpleDualPortALTERA\0" // IR(21040, 21)
  "SimpleDualPortINTEL\0" // IR(21061, 20)
  "MergeALTERA\0" // IR(21081, 12)
  "MergeINTEL\0" // IR(21093, 11)
  "SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER\0" // IR(21104, 42)
  "BankBitsALTERA\0" // IR(21146, 15)
  "BankBitsINTEL\0" // IR(21161, 14)
  "ForcePow2DepthALTERA\0" // IR(21175, 21)
  "ForcePow2DepthINTEL\0" // IR(21196, 20)
  "StridesizeALTERA\0" // IR(21216, 17)
  "StridesizeINTEL\0" // IR(21233, 16)
  "WordsizeALTERA\0" // IR(21249, 15)
  "WordsizeINTEL\0" // IR(21264, 14)
  "TrueDualPortALTERA\0" // IR(21278, 19)
  "TrueDualPortINTEL\0" // IR(21297, 18)
  "BurstCoalesceALTERA\0" // IR(21315, 20)
  "BurstCoalesceINTEL\0" // IR(21335, 19)
  "CacheSizeALTERA\0" // IR(21354, 16)
  "CacheSizeINTEL\0" // IR(21370, 15)
  "DontStaticallyCoalesceALTERA\0" // IR(21385, 29)
  "DontStaticallyCoalesceINTEL\0" // IR(21414, 28)
  "PrefetchALTERA\0" // IR(21442, 15)
  "PrefetchINTEL\0" // IR(21457, 14)
  "StallEnableALTERA\0" // IR(21471, 18)
  "StallEnableINTEL\0" // IR(21489, 17)
  "FuseLoopsInFunctionALTERA\0" // IR(21506, 26)
  "FuseLoopsInFunctionINTEL\0" // IR(21532, 25)
  "MathOpDSPModeALTERA\0" // IR(21557, 20)
  "MathOpDSPModeINTEL\0" // IR(21577, 19)
  "AliasScopeINTEL\0" // IR(21596, 16)
  "NoAliasINTEL\0" // IR(21612, 13)
  "InitiationIntervalALTERA\0" // IR(21625, 25)
  "InitiationIntervalINTEL\0" // IR(21650, 24)
  "MaxConcurrencyALTERA\0" // IR(21674, 21)
  "MaxConcurrencyINTEL\0" // IR(21695, 20)
  "PipelineEnableALTERA\0" // IR(21715, 21)
  "PipelineEnableINTEL\0" // IR(21736, 20)
  "BufferLocationALTERA\0" // IR(21756, 21)
  "BufferLocationINTEL\0" // IR(21777, 20)
  "IOPipeStorageALTERA\0" // IR(21797, 20)
  "IOPipeStorageINTEL\0" // IR(21817, 19)
  "SPV_OPERAND_TYPE_FPOPERATION_MODE\0" // IR(21836, 34)
  "FunctionFloatingPointModeINTEL\0" // IR(21870, 31)
  "SingleElementVectorINTEL\0" // IR(21901, 25)
  "VectorComputeCallableFunctionINTEL\0" // IR(21926, 35)
  "MediaBlockIOINTEL\0" // IR(21961, 18)
  "StallFreeALTERA\0" // IR(21979, 16)
  "StallFreeINTEL\0" // IR(21995, 15)
  "SPV_OPERAND_TYPE_LITERAL_FLOAT\0" // IR(22010, 31)
  "FPMaxErrorDecorationINTEL\0" // IR(22041, 26)
  "LatencyControlLabelALTERA\0" // IR(22067, 26)
  "LatencyControlLabelINTEL\0" // IR(22093, 25)
  "LatencyControlConstraintALTERA\0" // IR(22118, 31)
  "LatencyControlConstraintINTEL\0" // IR(22149, 30)
  "ConduitKernelArgumentALTERA\0" // IR(22179, 28)
  "ConduitKernelArgumentINTEL\0" // IR(22207, 27)
  "RegisterMapKernelArgumentALTERA\0" // IR(22234, 32)
  "RegisterMapKernelArgumentINTEL\0" // IR(22266, 31)
  "MMHostInterfaceAddressWidthALTERA\0" // IR(22297, 34)
  "MMHostInterfaceAddressWidthINTEL\0" // IR(22331, 33)
  "MMHostInterfaceDataWidthALTERA\0" // IR(22364, 31)
  "MMHostInterfaceDataWidthINTEL\0" // IR(22395, 30)
  "MMHostInterfaceLatencyALTERA\0" // IR(22425, 29)
  "MMHostInterfaceLatencyINTEL\0" // IR(22454, 28)
  "SPV_OPERAND_TYPE_ACCESS_QUALIFIER\0" // IR(22482, 34)
  "MMHostInterfaceReadWriteModeALTERA\0" // IR(22516, 35)
  "MMHostInterfaceReadWriteModeINTEL\0" // IR(22551, 34)
  "MMHostInterfaceMaxBurstALTERA\0" // IR(22585, 30)
  "MMHostInterfaceMaxBurstINTEL\0" // IR(22615, 29)
  "MMHostInterfaceWaitRequestALTERA\0" // IR(22644, 33)
  "MMHostInterfaceWaitRequestINTEL\0" // IR(22677, 32)
  "StableKernelArgumentALTERA\0" // IR(22709, 27)
  "StableKernelArgumentINTEL\0" // IR(22736, 26)
  "SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER\0" // IR(22762, 39)
  "HostAccessINTEL\0" // IR(22801, 16)
  "SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER\0" // IR(22817, 47)
  "InitModeALTERA\0" // IR(22864, 15)
  "InitModeINTEL\0" // IR(22879, 14)
  "ImplementInRegisterMapALTERA\0" // IR(22893, 29)
  "ImplementInRegisterMapINTEL\0" // IR(22922, 28)
  "ConditionalINTEL\0" // IR(22950, 17)
  "SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL\0" // IR(22967, 36)
  "CacheControlLoadINTEL\0" // IR(23003, 22)
  "SPV_OPERAND_TYPE_STORE_CACHE_CONTROL\0" // IR(23025, 37)
  "CacheControlStoreINTEL\0" // IR(23062, 23)
  "1D\0" // IR(23085, 3)
  "2D\0" // IR(23088, 3)
  "3D\0" // IR(23091, 3)
  "Cube\0" // IR(23094, 5)
  "Rect\0" // IR(23099, 5)
  "Buffer\0" // IR(23104, 7)
  "SubpassData\0" // IR(23111, 12)
  "TileImageDataEXT\0" // IR(23123, 17)
  "Invocations\0" // IR(23140, 12)
  "SpacingEqual\0" // IR(23152, 13)
  "SpacingFractionalEven\0" // IR(23165, 22)
  "SpacingFractionalOdd\0" // IR(23187, 21)
  "VertexOrderCw\0" // IR(23208, 14)
  "VertexOrderCcw\0" // IR(23222, 15)
  "PixelCenterInteger\0" // IR(23237, 19)
  "OriginUpperLeft\0" // IR(23256, 16)
  "OriginLowerLeft\0" // IR(23272, 16)
  "EarlyFragmentTests\0" // IR(23288, 19)
  "PointMode\0" // IR(23307, 10)
  "Xfb\0" // IR(23317, 4)
  "DepthReplacing\0" // IR(23321, 15)
  "DepthGreater\0" // IR(23336, 13)
  "DepthLess\0" // IR(23349, 10)
  "DepthUnchanged\0" // IR(23359, 15)
  "LocalSize\0" // IR(23374, 10)
  "LocalSizeHint\0" // IR(23384, 14)
  "InputPoints\0" // IR(23398, 12)
  "InputLines\0" // IR(23410, 11)
  "InputLinesAdjacency\0" // IR(23421, 20)
  "Triangles\0" // IR(23441, 10)
  "InputTrianglesAdjacency\0" // IR(23451, 24)
  "Quads\0" // IR(23475, 6)
  "Isolines\0" // IR(23481, 9)
  "OutputVertices\0" // IR(23490, 15)
  "OutputPoints\0" // IR(23505, 13)
  "OutputLineStrip\0" // IR(23518, 16)
  "OutputTriangleStrip\0" // IR(23534, 20)
  "VecTypeHint\0" // IR(23554, 12)
  "ContractionOff\0" // IR(23566, 15)
  "Initializer\0" // IR(23581, 12)
  "Finalizer\0" // IR(23593, 10)
  "SubgroupsPerWorkgroup\0" // IR(23603, 22)
  "SubgroupsPerWorkgroupId\0" // IR(23625, 24)
  "LocalSizeId\0" // IR(23649, 12)
  "LocalSizeHintId\0" // IR(23661, 16)
  "NonCoherentColorAttachmentReadEXT\0" // IR(23677, 34)
  "NonCoherentDepthAttachmentReadEXT\0" // IR(23711, 34)
  "NonCoherentStencilAttachmentReadEXT\0" // IR(23745, 36)
  "SubgroupUniformControlFlowKHR\0" // IR(23781, 30)
  "PostDepthCoverage\0" // IR(23811, 18)
  "NonCoherentTileAttachmentReadQCOM\0" // IR(23829, 34)
  "TileShadingRateQCOM\0" // IR(23863, 20)
  "SubgroupSizeHalfQCOM\0" // IR(23883, 21)
  "SubgroupSizeFullQCOM\0" // IR(23904, 21)
  "EarlyAndLateFragmentTestsAMD\0" // IR(23925, 29)
  "StencilRefReplacingEXT\0" // IR(23954, 23)
  "CoalescingAMDX\0" // IR(23977, 15)
  "IsApiEntryAMDX\0" // IR(23992, 15)
  "MaxNodeRecursionAMDX\0" // IR(24007, 21)
  "StaticNumWorkgroupsAMDX\0" // IR(24028, 24)
  "MaxNumWorkgroupsAMDX\0" // IR(24052, 21)
  "StencilRefUnchangedFrontAMD\0" // IR(24073, 28)
  "StencilRefGreaterFrontAMD\0" // IR(24101, 26)
  "StencilRefLessFrontAMD\0" // IR(24127, 23)
  "StencilRefUnchangedBackAMD\0" // IR(24150, 27)
  "StencilRefGreaterBackAMD\0" // IR(24177, 25)
  "StencilRefLessBackAMD\0" // IR(24202, 22)
  "QuadDerivativesKHR\0" // IR(24224, 19)
  "RequireFullQuadsKHR\0" // IR(24243, 20)
  "SharesInputWithAMDX\0" // IR(24263, 20)
  "ArithmeticPoisonKHR\0" // IR(24283, 20)
  "OutputLinesEXT\0" // IR(24303, 15)
  "OutputLinesNV\0" // IR(24318, 14)
  "OutputPrimitivesEXT\0" // IR(24332, 20)
  "OutputPrimitivesNV\0" // IR(24352, 19)
  "DerivativeGroupQuadsKHR\0" // IR(24371, 24)
  "DerivativeGroupQuadsNV\0" // IR(24395, 23)
  "DerivativeGroupLinearKHR\0" // IR(24418, 25)
  "DerivativeGroupLinearNV\0" // IR(24443, 24)
  "OutputTrianglesEXT\0" // IR(24467, 19)
  "OutputTrianglesNV\0" // IR(24486, 18)
  "PixelInterlockOrderedEXT\0" // IR(24504, 25)
  "PixelInterlockUnorderedEXT\0" // IR(24529, 27)
  "SampleInterlockOrderedEXT\0" // IR(24556, 26)
  "SampleInterlockUnorderedEXT\0" // IR(24582, 28)
  "ShadingRateInterlockOrderedEXT\0" // IR(24610, 31)
  "ShadingRateInterlockUnorderedEXT\0" // IR(24641, 33)
  "SharedLocalMemorySizeINTEL\0" // IR(24674, 27)
  "RoundingModeRTPINTEL\0" // IR(24701, 21)
  "RoundingModeRTNINTEL\0" // IR(24722, 21)
  "FloatingPointModeALTINTEL\0" // IR(24743, 26)
  "FloatingPointModeIEEEINTEL\0" // IR(24769, 27)
  "MaxWorkgroupSizeINTEL\0" // IR(24796, 22)
  "MaxWorkDimINTEL\0" // IR(24818, 16)
  "NoGlobalOffsetINTEL\0" // IR(24834, 20)
  "NumSIMDWorkitemsINTEL\0" // IR(24854, 22)
  "SchedulerTargetFmaxMhzINTEL\0" // IR(24876, 28)
  "MaximallyReconvergesKHR\0" // IR(24904, 24)
  "FPFastMathDefault\0" // IR(24928, 18)
  "OpacityMicromapIdKHR\0" // IR(24946, 21)
  "StreamingInterfaceINTEL\0" // IR(24967, 24)
  "RegisterMapInterfaceINTEL\0" // IR(24991, 26)
  "NamedBarrierCountINTEL\0" // IR(25017, 23)
  "MaximumRegistersINTEL\0" // IR(25040, 22)
  "MaximumRegistersIdINTEL\0" // IR(25062, 24)
  "SPV_OPERAND_TYPE_NAMED_MAXIMUM_NUMBER_OF_REGISTERS\0" // IR(25086, 51)
  "NamedMaximumRegistersINTEL\0" // IR(25137, 27)
  "Vertex\0" // IR(25164, 7)
  "TessellationControl\0" // IR(25171, 20)
  "TessellationEvaluation\0" // IR(25191, 23)
  "GLCompute\0" // IR(25214, 10)
  "TaskNV\0" // IR(25224, 7)
  "MeshNV\0" // IR(25231, 7)
  "RayGenerationKHR\0" // IR(25238, 17)
  "RayGenerationNV\0" // IR(25255, 16)
  "IntersectionKHR\0" // IR(25271, 16)
  "IntersectionNV\0" // IR(25287, 15)
  "AnyHitKHR\0" // IR(25302, 10)
  "AnyHitNV\0" // IR(25312, 9)
  "ClosestHitKHR\0" // IR(25321, 14)
  "ClosestHitNV\0" // IR(25335, 13)
  "MissKHR\0" // IR(25348, 8)
  "MissNV\0" // IR(25356, 7)
  "CallableKHR\0" // IR(25363, 12)
  "CallableNV\0" // IR(25375, 11)
  "TaskEXT\0" // IR(25386, 8)
  "MeshEXT\0" // IR(25394, 8)
  "Preserve\0" // IR(25402, 9)
  "FlushToZero\0" // IR(25411, 12)
  "BFloat16KHR\0" // IR(25423, 12)
  "Float8E4M3EXT\0" // IR(25435, 14)
  "Float8E5M2EXT\0" // IR(25449, 14)
  "Float6E2M3EXT\0" // IR(25463, 14)
  "Float6E3M2EXT\0" // IR(25477, 14)
  "Float4E2M1EXT\0" // IR(25491, 14)
  "IEEE\0" // IR(25505, 5)
  "ALT\0" // IR(25510, 4)
  "NotNaN\0" // IR(25514, 7)
  "NotInf\0" // IR(25521, 7)
  "NSZ\0" // IR(25528, 4)
  "AllowRecip\0" // IR(25532, 11)
  "Fast\0" // IR(25543, 5)
  "AllowContract\0" // IR(25548, 14)
  "AllowContractFastINTEL\0" // IR(25562, 23)
  "AllowReassoc\0" // IR(25585, 13)
  "AllowReassocINTEL\0" // IR(25598, 18)
  "AllowTransform\0" // IR(25616, 15)
  "RTE\0" // IR(25631, 4)
  "RTZ\0" // IR(25635, 4)
  "RTP\0" // IR(25639, 4)
  "RTN\0" // IR(25643, 4)
  "Vertical2Pixels\0" // IR(25647, 16)
  "Vertical4Pixels\0" // IR(25663, 16)
  "Horizontal2Pixels\0" // IR(25679, 18)
  "Horizontal4Pixels\0" // IR(25697, 18)
  "Inline\0" // IR(25715, 7)
  "DontInline\0" // IR(25722, 11)
  "Pure\0" // IR(25733, 5)
  "Const\0" // IR(25738, 6)
  "Zext\0" // IR(25744, 5)
  "Sext\0" // IR(25749, 5)
  "ByVal\0" // IR(25754, 6)
  "Sret\0" // IR(25760, 5)
  "NoAlias\0" // IR(25765, 8)
  "NoCapture\0" // IR(25773, 10)
  "NoWrite\0" // IR(25783, 8)
  "NoReadWrite\0" // IR(25791, 12)
  "RuntimeAlignedALTERA\0" // IR(25803, 21)
  "RuntimeAlignedINTEL\0" // IR(25824, 20)
  "Gather4x1QCOM\0" // IR(25844, 14)
  "GatherDQCOM\0" // IR(25858, 12)
  "GatherH2QCOM\0" // IR(25870, 13)
  "GatherV2QCOM\0" // IR(25883, 13)
  "Reduce\0" // IR(25896, 7)
  "InclusiveScan\0" // IR(25903, 14)
  "ExclusiveScan\0" // IR(25917, 14)
  "ClusteredReduce\0" // IR(25931, 16)
  "PartitionedReduceEXT\0" // IR(25947, 21)
  "PartitionedReduceNV\0" // IR(25968, 20)
  "PartitionedInclusiveScanEXT\0" // IR(25988, 28)
  "PartitionedInclusiveScanNV\0" // IR(26016, 27)
  "PartitionedExclusiveScanEXT\0" // IR(26043, 28)
  "PartitionedExclusiveScanNV\0" // IR(26071, 27)
  "NoneINTEL\0" // IR(26098, 10)
  "ReadINTEL\0" // IR(26108, 10)
  "WriteINTEL\0" // IR(26118, 11)
  "ReadWriteINTEL\0" // IR(26129, 15)
  "Bias\0" // IR(26144, 5)
  "Lod\0" // IR(26149, 4)
  "Grad\0" // IR(26153, 5)
  "ConstOffset\0" // IR(26158, 12)
  "ConstOffsets\0" // IR(26170, 13)
  "MakeTexelAvailable\0" // IR(26183, 19)
  "MakeTexelAvailableKHR\0" // IR(26202, 22)
  "MakeTexelVisible\0" // IR(26224, 17)
  "MakeTexelVisibleKHR\0" // IR(26241, 20)
  "NonPrivateTexel\0" // IR(26261, 16)
  "NonPrivateTexelKHR\0" // IR(26277, 19)
  "VolatileTexel\0" // IR(26296, 14)
  "VolatileTexelKHR\0" // IR(26310, 17)
  "SignExtend\0" // IR(26327, 11)
  "ZeroExtend\0" // IR(26338, 11)
  "Nontemporal\0" // IR(26349, 12)
  "Offsets\0" // IR(26361, 8)
  "SnormInt8\0" // IR(26369, 10)
  "SnormInt16\0" // IR(26379, 11)
  "UnormInt8\0" // IR(26390, 10)
  "UnormInt16\0" // IR(26400, 11)
  "UnormShort565\0" // IR(26411, 14)
  "UnormShort555\0" // IR(26425, 14)
  "UnormInt101010\0" // IR(26439, 15)
  "SignedInt8\0" // IR(26454, 11)
  "SignedInt16\0" // IR(26465, 12)
  "SignedInt32\0" // IR(26477, 12)
  "UnsignedInt8\0" // IR(26489, 13)
  "UnsignedInt16\0" // IR(26502, 14)
  "UnsignedInt32\0" // IR(26516, 14)
  "HalfFloat\0" // IR(26530, 10)
  "UnormInt24\0" // IR(26540, 11)
  "UnormInt101010_2\0" // IR(26551, 17)
  "UnormInt10X6EXT\0" // IR(26568, 16)
  "UnsignedIntRaw10EXT\0" // IR(26584, 20)
  "UnsignedIntRaw12EXT\0" // IR(26604, 20)
  "UnormInt2_101010EXT\0" // IR(26624, 20)
  "UnsignedInt10X6EXT\0" // IR(26644, 19)
  "UnsignedInt12X4EXT\0" // IR(26663, 19)
  "UnsignedInt14X2EXT\0" // IR(26682, 19)
  "UnormInt12X4EXT\0" // IR(26701, 16)
  "UnormInt14X2EXT\0" // IR(26717, 16)
  "R\0" // IR(26733, 2)
  "A\0" // IR(26735, 2)
  "RG\0" // IR(26737, 3)
  "RA\0" // IR(26740, 3)
  "RGB\0" // IR(26743, 4)
  "RGBA\0" // IR(26747, 5)
  "BGRA\0" // IR(26752, 5)
  "ARGB\0" // IR(26757, 5)
  "Intensity\0" // IR(26762, 10)
  "Luminance\0" // IR(26772, 10)
  "Rx\0" // IR(26782, 3)
  "RGx\0" // IR(26785, 4)
  "RGBx\0" // IR(26789, 5)
  "Depth\0" // IR(26794, 6)
  "DepthStencil\0" // IR(26800, 13)
  "sRGB\0" // IR(26813, 5)
  "sRGBx\0" // IR(26818, 6)
  "sRGBA\0" // IR(26824, 6)
  "sBGRA\0" // IR(26830, 6)
  "ABGR\0" // IR(26836, 5)
  "InitOnDeviceReprogramALTERA\0" // IR(26841, 28)
  "InitOnDeviceReprogramINTEL\0" // IR(26869, 27)
  "InitOnDeviceResetALTERA\0" // IR(26896, 24)
  "InitOnDeviceResetINTEL\0" // IR(26920, 23)
  "NoWait\0" // IR(26943, 7)
  "WaitKernel\0" // IR(26950, 11)
  "WaitWorkGroup\0" // IR(26961, 14)
  "CmdExecTime\0" // IR(26975, 12)
  "MayUsePrintf\0" // IR(26987, 13)
  "Export\0" // IR(27000, 7)
  "Import\0" // IR(27007, 7)
  "LinkOnceODR\0" // IR(27014, 12)
  "WeakAMD\0" // IR(27026, 8)
  "UncachedINTEL\0" // IR(27034, 14)
  "CachedINTEL\0" // IR(27048, 12)
  "StreamingINTEL\0" // IR(27060, 15)
  "InvalidateAfterReadINTEL\0" // IR(27075, 25)
  "ConstCachedINTEL\0" // IR(27100, 17)
  "Unroll\0" // IR(27117, 7)
  "DontUnroll\0" // IR(27124, 11)
  "DependencyInfinite\0" // IR(27135, 19)
  "DependencyLength\0" // IR(27154, 17)
  "MinIterations\0" // IR(27171, 14)
  "MaxIterations\0" // IR(27185, 14)
  "IterationMultiple\0" // IR(27199, 18)
  "PeelCount\0" // IR(27217, 10)
  "PartialCount\0" // IR(27227, 13)
  "DependencyArrayALTERA\0" // IR(27240, 22)
  "DependencyArrayINTEL\0" // IR(27262, 21)
  "LoopCoalesceALTERA\0" // IR(27283, 19)
  "LoopCoalesceINTEL\0" // IR(27302, 18)
  "MaxInterleavingALTERA\0" // IR(27320, 22)
  "MaxInterleavingINTEL\0" // IR(27342, 21)
  "SpeculatedIterationsALTERA\0" // IR(27363, 27)
  "SpeculatedIterationsINTEL\0" // IR(27390, 26)
  "NoFusionALTERA\0" // IR(27416, 15)
  "NoFusionINTEL\0" // IR(27431, 14)
  "LoopCountALTERA\0" // IR(27445, 16)
  "LoopCountINTEL\0" // IR(27461, 15)
  "MaxReinvocationDelayALTERA\0" // IR(27476, 27)
  "MaxReinvocationDelayINTEL\0" // IR(27503, 26)
  "MatrixASignedComponentsINTEL\0" // IR(27529, 29)
  "MatrixBSignedComponentsINTEL\0" // IR(27558, 29)
  "MatrixCBFloat16INTEL\0" // IR(27587, 21)
  "MatrixResultBFloat16INTEL\0" // IR(27608, 26)
  "MatrixAPackedInt8INTEL\0" // IR(27634, 23)
  "MatrixBPackedInt8INTEL\0" // IR(27657, 23)
  "MatrixAPackedInt4INTEL\0" // IR(27680, 23)
  "MatrixBPackedInt4INTEL\0" // IR(27703, 23)
  "MatrixATF32INTEL\0" // IR(27726, 17)
  "MatrixBTF32INTEL\0" // IR(27743, 17)
  "MatrixAPackedFloat16INTEL\0" // IR(27760, 26)
  "MatrixBPackedFloat16INTEL\0" // IR(27786, 26)
  "MatrixAPackedBFloat16INTEL\0" // IR(27812, 27)
  "MatrixBPackedBFloat16INTEL\0" // IR(27839, 27)
  "MatrixAPackedFloat8E4M3INTEL\0" // IR(27866, 29)
  "MatrixBPackedFloat8E4M3INTEL\0" // IR(27895, 29)
  "MatrixAPackedFloat8E5M2INTEL\0" // IR(27924, 29)
  "MatrixBPackedFloat8E5M2INTEL\0" // IR(27953, 29)
  "MatrixAPackedFloat4E2M1INTEL\0" // IR(27982, 29)
  "MatrixBPackedFloat4E2M1INTEL\0" // IR(28011, 29)
  "Aligned\0" // IR(28040, 8)
  "MakePointerAvailable\0" // IR(28048, 21)
  "MakePointerAvailableKHR\0" // IR(28069, 24)
  "MakePointerVisible\0" // IR(28093, 19)
  "MakePointerVisibleKHR\0" // IR(28112, 22)
  "NonPrivatePointer\0" // IR(28134, 18)
  "NonPrivatePointerKHR\0" // IR(28152, 21)
  "AliasScopeINTELMask\0" // IR(28173, 20)
  "NoAliasINTELMask\0" // IR(28193, 17)
  "Simple\0" // IR(28210, 7)
  "GLSL450\0" // IR(28217, 8)
  "OpenCL\0" // IR(28225, 7)
  "Vulkan\0" // IR(28232, 7)
  "VulkanKHR\0" // IR(28239, 10)
  "Relaxed\0" // IR(28249, 8)
  "Acquire\0" // IR(28257, 8)
  "Release\0" // IR(28265, 8)
  "AcquireRelease\0" // IR(28273, 15)
  "SequentiallyConsistent\0" // IR(28288, 23)
  "UniformMemory\0" // IR(28311, 14)
  "SubgroupMemory\0" // IR(28325, 15)
  "WorkgroupMemory\0" // IR(28340, 16)
  "CrossWorkgroupMemory\0" // IR(28356, 21)
  "AtomicCounterMemory\0" // IR(28377, 20)
  "ImageMemory\0" // IR(28397, 12)
  "OutputMemory\0" // IR(28409, 13)
  "OutputMemoryKHR\0" // IR(28422, 16)
  "MakeAvailable\0" // IR(28438, 14)
  "MakeAvailableKHR\0" // IR(28452, 17)
  "MakeVisible\0" // IR(28469, 12)
  "MakeVisibleKHR\0" // IR(28481, 15)
  "AutoINTEL\0" // IR(28496, 10)
  "WRAP\0" // IR(28506, 5)
  "SAT\0" // IR(28511, 4)
  "SAT_ZERO\0" // IR(28515, 9)
  "SAT_SYM\0" // IR(28524, 8)
  "PackedVectorFormat4x8Bit\0" // IR(28532, 25)
  "PackedVectorFormat4x8BitKHR\0" // IR(28557, 28)
  "TRN\0" // IR(28585, 4)
  "TRN_ZERO\0" // IR(28589, 9)
  "RND\0" // IR(28598, 4)
  "RND_ZERO\0" // IR(28602, 9)
  "RND_INF\0" // IR(28611, 8)
  "RND_MIN_INF\0" // IR(28619, 12)
  "RND_CONV\0" // IR(28631, 9)
  "RND_CONV_ODD\0" // IR(28640, 13)
  "RobustnessPerComponentNV\0" // IR(28653, 25)
  "RobustnessPerElementNV\0" // IR(28678, 23)
  "OpaqueKHR\0" // IR(28701, 10)
  "NoOpaqueKHR\0" // IR(28711, 12)
  "TerminateOnFirstHitKHR\0" // IR(28723, 23)
  "SkipClosestHitShaderKHR\0" // IR(28746, 24)
  "CullBackFacingTrianglesKHR\0" // IR(28770, 27)
  "CullFrontFacingTrianglesKHR\0" // IR(28797, 28)
  "CullOpaqueKHR\0" // IR(28825, 14)
  "CullNoOpaqueKHR\0" // IR(28839, 16)
  "SkipTrianglesKHR\0" // IR(28855, 17)
  "SkipBuiltinPrimitivesNV\0" // IR(28872, 24)
  "SkipAABBsKHR\0" // IR(28896, 13)
  "ForceOpacityMicromap2StateKHR\0" // IR(28909, 30)
  "ForceOpacityMicromap2StateEXT\0" // IR(28939, 30)
  "RayQueryCandidateIntersectionTriangleKHR\0" // IR(28969, 41)
  "RayQueryCandidateIntersectionAABBKHR\0" // IR(29010, 37)
  "RayQueryCommittedIntersectionNoneKHR\0" // IR(29047, 37)
  "RayQueryCommittedIntersectionTriangleKHR\0" // IR(29084, 41)
  "RayQueryCommittedIntersectionGeneratedKHR\0" // IR(29125, 42)
  "RayQueryCandidateIntersectionKHR\0" // IR(29167, 33)
  "RayQueryCommittedIntersectionKHR\0" // IR(29200, 33)
  "ClampToEdge\0" // IR(29233, 12)
  "Clamp\0" // IR(29245, 6)
  "Repeat\0" // IR(29251, 7)
  "RepeatMirrored\0" // IR(29258, 15)
  "Nearest\0" // IR(29273, 8)
  "Linear\0" // IR(29281, 7)
  "Unknown\0" // IR(29288, 8)
  "Rgba32f\0" // IR(29296, 8)
  "Rgba16f\0" // IR(29304, 8)
  "R32f\0" // IR(29312, 5)
  "Rgba8\0" // IR(29317, 6)
  "Rgba8Snorm\0" // IR(29323, 11)
  "Rg32f\0" // IR(29334, 6)
  "Rg16f\0" // IR(29340, 6)
  "R11fG11fB10f\0" // IR(29346, 13)
  "R16f\0" // IR(29359, 5)
  "Rgba16\0" // IR(29364, 7)
  "Rgb10A2\0" // IR(29371, 8)
  "Rg16\0" // IR(29379, 5)
  "Rg8\0" // IR(29384, 4)
  "R16\0" // IR(29388, 4)
  "R8\0" // IR(29392, 3)
  "Rgba16Snorm\0" // IR(29395, 12)
  "Rg16Snorm\0" // IR(29407, 10)
  "Rg8Snorm\0" // IR(29417, 9)
  "R16Snorm\0" // IR(29426, 9)
  "R8Snorm\0" // IR(29435, 8)
  "Rgba32i\0" // IR(29443, 8)
  "Rgba16i\0" // IR(29451, 8)
  "Rgba8i\0" // IR(29459, 7)
  "R32i\0" // IR(29466, 5)
  "Rg32i\0" // IR(29471, 6)
  "Rg16i\0" // IR(29477, 6)
  "Rg8i\0" // IR(29483, 5)
  "R16i\0" // IR(29488, 5)
  "R8i\0" // IR(29493, 4)
  "Rgba32ui\0" // IR(29497, 9)
  "Rgba16ui\0" // IR(29506, 9)
  "Rgba8ui\0" // IR(29515, 8)
  "R32ui\0" // IR(29523, 6)
  "Rgb10a2ui\0" // IR(29529, 10)
  "Rg32ui\0" // IR(29539, 7)
  "Rg16ui\0" // IR(29546, 7)
  "Rg8ui\0" // IR(29553, 6)
  "R16ui\0" // IR(29559, 6)
  "R8ui\0" // IR(29565, 5)
  "R64ui\0" // IR(29570, 6)
  "R64i\0" // IR(29576, 5)
  "NV12QCOM\0" // IR(29581, 9)
  "NV12YQCOM\0" // IR(29590, 10)
  "NV12UVQCOM\0" // IR(29600, 11)
  "P010QCOM\0" // IR(29611, 9)
  "P010YQCOM\0" // IR(29620, 10)
  "P010UVQCOM\0" // IR(29630, 11)
  "TP10QCOM\0" // IR(29641, 9)
  "TP10YQCOM\0" // IR(29650, 10)
  "TP10UVQCOM\0" // IR(29660, 11)
  "UNORM_MIPI10QCOM\0" // IR(29671, 17)
  "UNORM_MIPI12QCOM\0" // IR(29688, 17)
  "UNSIGNED_MIPI10QCOM\0" // IR(29705, 20)
  "UNSIGNED_MIPI12QCOM\0" // IR(29725, 20)
  "CompressedRGBAQCOM\0" // IR(29745, 19)
  "CompressedRGBxQCOM\0" // IR(29764, 19)
  "CompressedNV12QCOM\0" // IR(29783, 19)
  "CompressedNV12YQCOM\0" // IR(29802, 20)
  "CompressedNV12UVQCOM\0" // IR(29822, 21)
  "CompressedP010QCOM\0" // IR(29843, 19)
  "CompressedP010YQCOM\0" // IR(29862, 20)
  "CompressedP010UVQCOM\0" // IR(29882, 21)
  "CompressedTP10QCOM\0" // IR(29903, 19)
  "CompressedTP10YQCOM\0" // IR(29922, 20)
  "CompressedTP10UVQCOM\0" // IR(29942, 21)
  "CompressedNV124RQCOM\0" // IR(29963, 21)
  "CompressedNV124RYQCOM\0" // IR(29984, 22)
  "CompressedNV124RUVQCOM\0" // IR(30006, 23)
  "CrossDevice\0" // IR(30029, 12)
  "Device\0" // IR(30041, 7)
  "Workgroup\0" // IR(30048, 10)
  "Subgroup\0" // IR(30058, 9)
  "Invocation\0" // IR(30067, 11)
  "QueueFamily\0" // IR(30078, 12)
  "QueueFamilyKHR\0" // IR(30090, 15)
  "ShaderCallKHR\0" // IR(30105, 14)
  "Flatten\0" // IR(30119, 8)
  "DontFlatten\0" // IR(30127, 12)
  "IdentifierPossibleDuplicates\0" // IR(30139, 29)
  "FlagUnknownPhysicalLayout\0" // IR(30168, 26)
  "ESSL\0" // IR(30194, 5)
  "GLSL\0" // IR(30199, 5)
  "OpenCL_C\0" // IR(30204, 9)
  "OpenCL_CPP\0" // IR(30213, 11)
  "HLSL\0" // IR(30224, 5)
  "CPP_for_OpenCL\0" // IR(30229, 15)
  "SYCL\0" // IR(30244, 5)
  "HERO_C\0" // IR(30249, 7)
  "NZSL\0" // IR(30256, 5)
  "WGSL\0" // IR(30261, 5)
  "Slang\0" // IR(30266, 6)
  "Zig\0" // IR(30272, 4)
  "Rust\0" // IR(30276, 5)
  "Pred\0" // IR(30281, 5)
  "ApilaJai\0" // IR(30286, 9)
  "UniformConstant\0" // IR(30295, 16)
  "Input\0" // IR(30311, 6)
  "Output\0" // IR(30317, 7)
  "CrossWorkgroup\0" // IR(30324, 15)
  "Private\0" // IR(30339, 8)
  "Function\0" // IR(30347, 9)
  "Generic\0" // IR(30356, 8)
  "PushConstant\0" // IR(30364, 13)
  "AtomicCounter\0" // IR(30377, 14)
  "Image\0" // IR(30391, 6)
  "StorageBuffer\0" // IR(30397, 14)
  "TileImageEXT\0" // IR(30411, 13)
  "TileAttachmentQCOM\0" // IR(30424, 19)
  "NodePayloadAMDX\0" // IR(30443, 16)
  "CallableDataKHR\0" // IR(30459, 16)
  "CallableDataNV\0" // IR(30475, 15)
  "IncomingCallableDataKHR\0" // IR(30490, 24)
  "IncomingCallableDataNV\0" // IR(30514, 23)
  "RayPayloadKHR\0" // IR(30537, 14)
  "RayPayloadNV\0" // IR(30551, 13)
  "HitAttributeKHR\0" // IR(30564, 16)
  "HitAttributeNV\0" // IR(30580, 15)
  "IncomingRayPayloadKHR\0" // IR(30595, 22)
  "IncomingRayPayloadNV\0" // IR(30617, 21)
  "ShaderRecordBufferKHR\0" // IR(30638, 22)
  "ShaderRecordBufferNV\0" // IR(30660, 21)
  "PhysicalStorageBuffer\0" // IR(30681, 22)
  "PhysicalStorageBufferEXT\0" // IR(30703, 25)
  "HitObjectAttributeNV\0" // IR(30728, 21)
  "TaskPayloadWorkgroupEXT\0" // IR(30749, 24)
  "HitObjectAttributeEXT\0" // IR(30773, 22)
  "CodeSectionINTEL\0" // IR(30795, 17)
  "DeviceOnlyALTERA\0" // IR(30812, 17)
  "DeviceOnlyINTEL\0" // IR(30829, 16)
  "HostOnlyALTERA\0" // IR(30845, 15)
  "HostOnlyINTEL\0" // IR(30860, 14)
  "WriteThroughINTEL\0" // IR(30874, 18)
  "WriteBackINTEL\0" // IR(30892, 15)
  "TensorView\0" // IR(30907, 11)
  "DecodeFunc\0" // IR(30918, 11)
  "DecodeVectorFunc\0" // IR(30929, 17)
  "Undefined\0" // IR(30946, 10)
  "NoneARM\0" // IR(30956, 8)
  "NontemporalARM\0" // IR(30964, 15)
  "OutOfBoundsValueARM\0" // IR(30979, 20)
  "MakeElementAvailableARM\0" // IR(30999, 24)
  "MakeElementVisibleARM\0" // IR(31023, 22)
  "NonPrivateElementARM\0" // IR(31045, 21)
  "Nop\0" // IR(31066, 4)
  "SPV_OPERAND_TYPE_TYPE_ID\0" // IR(31070, 25)
  "SPV_OPERAND_TYPE_RESULT_ID\0" // IR(31095, 27)
  "Undef\0" // IR(31122, 6)
  "SourceContinued\0" // IR(31128, 16)
  "SPV_OPERAND_TYPE_SOURCE_LANGUAGE\0" // IR(31144, 33)
  "SPV_OPERAND_TYPE_OPTIONAL_ID\0" // IR(31177, 29)
  "SPV_OPERAND_TYPE_OPTIONAL_LITERAL_STRING\0" // IR(31206, 41)
  "Source\0" // IR(31247, 7)
  "SourceExtension\0" // IR(31254, 16)
  "Name\0" // IR(31270, 5)
  "MemberName\0" // IR(31275, 11)
  "String\0" // IR(31286, 7)
  "Line\0" // IR(31293, 5)
  "Extension\0" // IR(31298, 10)
  "ExtInstImport\0" // IR(31308, 14)
  "SPV_OPERAND_TYPE_EXTENSION_INSTRUCTION_NUMBER\0" // IR(31322, 46)
  "ExtInst\0" // IR(31368, 8)
  "SPV_OPERAND_TYPE_ADDRESSING_MODEL\0" // IR(31376, 34)
  "SPV_OPERAND_TYPE_MEMORY_MODEL\0" // IR(31410, 30)
  "MemoryModel\0" // IR(31440, 12)
  "SPV_OPERAND_TYPE_EXECUTION_MODEL\0" // IR(31452, 33)
  "SPV_OPERAND_TYPE_VARIABLE_ID\0" // IR(31485, 29)
  "EntryPoint\0" // IR(31514, 11)
  "SPV_OPERAND_TYPE_EXECUTION_MODE\0" // IR(31525, 32)
  "ExecutionMode\0" // IR(31557, 14)
  "SPV_OPERAND_TYPE_CAPABILITY\0" // IR(31571, 28)
  "Capability\0" // IR(31599, 11)
  "TypeVoid\0" // IR(31610, 9)
  "TypeBool\0" // IR(31619, 9)
  "TypeInt\0" // IR(31628, 8)
  "SPV_OPERAND_TYPE_OPTIONAL_FPENCODING\0" // IR(31636, 37)
  "TypeFloat\0" // IR(31673, 10)
  "TypeVector\0" // IR(31683, 11)
  "TypeMatrix\0" // IR(31694, 11)
  "SPV_OPERAND_TYPE_DIMENSIONALITY\0" // IR(31705, 32)
  "SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT\0" // IR(31737, 38)
  "SPV_OPERAND_TYPE_OPTIONAL_ACCESS_QUALIFIER\0" // IR(31775, 43)
  "TypeImage\0" // IR(31818, 10)
  "TypeSampler\0" // IR(31828, 12)
  "TypeSampledImage\0" // IR(31840, 17)
  "TypeArray\0" // IR(31857, 10)
  "TypeRuntimeArray\0" // IR(31867, 17)
  "TypeStruct\0" // IR(31884, 11)
  "TypeOpaque\0" // IR(31895, 11)
  "SPV_OPERAND_TYPE_STORAGE_CLASS\0" // IR(31906, 31)
  "TypePointer\0" // IR(31937, 12)
  "TypeFunction\0" // IR(31949, 13)
  "TypeEvent\0" // IR(31962, 10)
  "TypeDeviceEvent\0" // IR(31972, 16)
  "TypeReserveId\0" // IR(31988, 14)
  "TypeQueue\0" // IR(32002, 10)
  "TypePipe\0" // IR(32012, 9)
  "TypeForwardPointer\0" // IR(32021, 19)
  "ConstantTrue\0" // IR(32040, 13)
  "ConstantFalse\0" // IR(32053, 14)
  "SPV_OPERAND_TYPE_TYPED_LITERAL_NUMBER\0" // IR(32067, 38)
  "ConstantComposite\0" // IR(32105, 18)
  "SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE\0" // IR(32123, 41)
  "SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE\0" // IR(32164, 37)
  "ConstantSampler\0" // IR(32201, 16)
  "ConstantNull\0" // IR(32217, 13)
  "SpecConstantTrue\0" // IR(32230, 17)
  "SpecConstantFalse\0" // IR(32247, 18)
  "SpecConstant\0" // IR(32265, 13)
  "SpecConstantComposite\0" // IR(32278, 22)
  "SPV_OPERAND_TYPE_SPEC_CONSTANT_OP_NUMBER\0" // IR(32300, 41)
  "SpecConstantOp\0" // IR(32341, 15)
  "SPV_OPERAND_TYPE_FUNCTION_CONTROL\0" // IR(32356, 34)
  "FunctionParameter\0" // IR(32390, 18)
  "FunctionEnd\0" // IR(32408, 12)
  "FunctionCall\0" // IR(32420, 13)
  "Variable\0" // IR(32433, 9)
  "ImageTexelPointer\0" // IR(32442, 18)
  "SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS\0" // IR(32460, 40)
  "Load\0" // IR(32500, 5)
  "Store\0" // IR(32505, 6)
  "CopyMemory\0" // IR(32511, 11)
  "CopyMemorySized\0" // IR(32522, 16)
  "AccessChain\0" // IR(32538, 12)
  "InBoundsAccessChain\0" // IR(32550, 20)
  "PtrAccessChain\0" // IR(32570, 15)
  "ArrayLength\0" // IR(32585, 12)
  "GenericPtrMemSemantics\0" // IR(32597, 23)
  "InBoundsPtrAccessChain\0" // IR(32620, 23)
  "SPV_OPERAND_TYPE_DECORATION\0" // IR(32643, 28)
  "Decorate\0" // IR(32671, 9)
  "MemberDecorate\0" // IR(32680, 15)
  "DecorationGroup\0" // IR(32695, 16)
  "GroupDecorate\0" // IR(32711, 14)
  "SPV_OPERAND_TYPE_VARIABLE_ID_LITERAL_INTEGER\0" // IR(32725, 45)
  "GroupMemberDecorate\0" // IR(32770, 20)
  "VectorExtractDynamic\0" // IR(32790, 21)
  "VectorInsertDynamic\0" // IR(32811, 20)
  "VectorShuffle\0" // IR(32831, 14)
  "CompositeConstruct\0" // IR(32845, 19)
  "CompositeExtract\0" // IR(32864, 17)
  "CompositeInsert\0" // IR(32881, 16)
  "CopyObject\0" // IR(32897, 11)
  "Transpose\0" // IR(32908, 10)
  "SampledImage\0" // IR(32918, 13)
  "SPV_OPERAND_TYPE_OPTIONAL_IMAGE\0" // IR(32931, 32)
  "ImageSampleImplicitLod\0" // IR(32963, 23)
  "SPV_OPERAND_TYPE_IMAGE\0" // IR(32986, 23)
  "ImageSampleExplicitLod\0" // IR(33009, 23)
  "ImageSampleDrefImplicitLod\0" // IR(33032, 27)
  "ImageSampleDrefExplicitLod\0" // IR(33059, 27)
  "ImageSampleProjImplicitLod\0" // IR(33086, 27)
  "ImageSampleProjExplicitLod\0" // IR(33113, 27)
  "ImageSampleProjDrefImplicitLod\0" // IR(33140, 31)
  "ImageSampleProjDrefExplicitLod\0" // IR(33171, 31)
  "ImageFetch\0" // IR(33202, 11)
  "ImageGather\0" // IR(33213, 12)
  "ImageDrefGather\0" // IR(33225, 16)
  "ImageRead\0" // IR(33241, 10)
  "ImageWrite\0" // IR(33251, 11)
  "ImageQueryFormat\0" // IR(33262, 17)
  "ImageQueryOrder\0" // IR(33279, 16)
  "ImageQuerySizeLod\0" // IR(33295, 18)
  "ImageQuerySize\0" // IR(33313, 15)
  "ImageQueryLod\0" // IR(33328, 14)
  "ImageQueryLevels\0" // IR(33342, 17)
  "ImageQuerySamples\0" // IR(33359, 18)
  "ConvertFToU\0" // IR(33377, 12)
  "ConvertFToS\0" // IR(33389, 12)
  "ConvertSToF\0" // IR(33401, 12)
  "ConvertUToF\0" // IR(33413, 12)
  "UConvert\0" // IR(33425, 9)
  "SConvert\0" // IR(33434, 9)
  "FConvert\0" // IR(33443, 9)
  "QuantizeToF16\0" // IR(33452, 14)
  "ConvertPtrToU\0" // IR(33466, 14)
  "SatConvertSToU\0" // IR(33480, 15)
  "SatConvertUToS\0" // IR(33495, 15)
  "ConvertUToPtr\0" // IR(33510, 14)
  "PtrCastToGeneric\0" // IR(33524, 17)
  "GenericCastToPtr\0" // IR(33541, 17)
  "GenericCastToPtrExplicit\0" // IR(33558, 25)
  "Bitcast\0" // IR(33583, 8)
  "SNegate\0" // IR(33591, 8)
  "FNegate\0" // IR(33599, 8)
  "IAdd\0" // IR(33607, 5)
  "FAdd\0" // IR(33612, 5)
  "ISub\0" // IR(33617, 5)
  "FSub\0" // IR(33622, 5)
  "IMul\0" // IR(33627, 5)
  "FMul\0" // IR(33632, 5)
  "UDiv\0" // IR(33637, 5)
  "SDiv\0" // IR(33642, 5)
  "FDiv\0" // IR(33647, 5)
  "UMod\0" // IR(33652, 5)
  "SRem\0" // IR(33657, 5)
  "SMod\0" // IR(33662, 5)
  "FRem\0" // IR(33667, 5)
  "FMod\0" // IR(33672, 5)
  "VectorTimesScalar\0" // IR(33677, 18)
  "MatrixTimesScalar\0" // IR(33695, 18)
  "VectorTimesMatrix\0" // IR(33713, 18)
  "MatrixTimesVector\0" // IR(33731, 18)
  "MatrixTimesMatrix\0" // IR(33749, 18)
  "OuterProduct\0" // IR(33767, 13)
  "Dot\0" // IR(33780, 4)
  "IAddCarry\0" // IR(33784, 10)
  "ISubBorrow\0" // IR(33794, 11)
  "UMulExtended\0" // IR(33805, 13)
  "SMulExtended\0" // IR(33818, 13)
  "Any\0" // IR(33831, 4)
  "All\0" // IR(33835, 4)
  "IsNan\0" // IR(33839, 6)
  "IsInf\0" // IR(33845, 6)
  "IsFinite\0" // IR(33851, 9)
  "IsNormal\0" // IR(33860, 9)
  "SignBitSet\0" // IR(33869, 11)
  "LessOrGreater\0" // IR(33880, 14)
  "Ordered\0" // IR(33894, 8)
  "Unordered\0" // IR(33902, 10)
  "LogicalEqual\0" // IR(33912, 13)
  "LogicalNotEqual\0" // IR(33925, 16)
  "LogicalOr\0" // IR(33941, 10)
  "LogicalAnd\0" // IR(33951, 11)
  "LogicalNot\0" // IR(33962, 11)
  "Select\0" // IR(33973, 7)
  "IEqual\0" // IR(33980, 7)
  "INotEqual\0" // IR(33987, 10)
  "UGreaterThan\0" // IR(33997, 13)
  "SGreaterThan\0" // IR(34010, 13)
  "UGreaterThanEqual\0" // IR(34023, 18)
  "SGreaterThanEqual\0" // IR(34041, 18)
  "ULessThan\0" // IR(34059, 10)
  "SLessThan\0" // IR(34069, 10)
  "ULessThanEqual\0" // IR(34079, 15)
  "SLessThanEqual\0" // IR(34094, 15)
  "FOrdEqual\0" // IR(34109, 10)
  "FUnordEqual\0" // IR(34119, 12)
  "FOrdNotEqual\0" // IR(34131, 13)
  "FUnordNotEqual\0" // IR(34144, 15)
  "FOrdLessThan\0" // IR(34159, 13)
  "FUnordLessThan\0" // IR(34172, 15)
  "FOrdGreaterThan\0" // IR(34187, 16)
  "FUnordGreaterThan\0" // IR(34203, 18)
  "FOrdLessThanEqual\0" // IR(34221, 18)
  "FUnordLessThanEqual\0" // IR(34239, 20)
  "FOrdGreaterThanEqual\0" // IR(34259, 21)
  "FUnordGreaterThanEqual\0" // IR(34280, 23)
  "ShiftRightLogical\0" // IR(34303, 18)
  "ShiftRightArithmetic\0" // IR(34321, 21)
  "ShiftLeftLogical\0" // IR(34342, 17)
  "BitwiseOr\0" // IR(34359, 10)
  "BitwiseXor\0" // IR(34369, 11)
  "BitwiseAnd\0" // IR(34380, 11)
  "Not\0" // IR(34391, 4)
  "BitFieldInsert\0" // IR(34395, 15)
  "BitFieldSExtract\0" // IR(34410, 17)
  "BitFieldUExtract\0" // IR(34427, 17)
  "BitReverse\0" // IR(34444, 11)
  "BitCount\0" // IR(34455, 9)
  "DPdx\0" // IR(34464, 5)
  "DPdy\0" // IR(34469, 5)
  "Fwidth\0" // IR(34474, 7)
  "DPdxFine\0" // IR(34481, 9)
  "DPdyFine\0" // IR(34490, 9)
  "FwidthFine\0" // IR(34499, 11)
  "DPdxCoarse\0" // IR(34510, 11)
  "DPdyCoarse\0" // IR(34521, 11)
  "FwidthCoarse\0" // IR(34532, 13)
  "EmitVertex\0" // IR(34545, 11)
  "EndPrimitive\0" // IR(34556, 13)
  "EmitStreamVertex\0" // IR(34569, 17)
  "EndStreamPrimitive\0" // IR(34586, 19)
  "SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID\0" // IR(34605, 37)
  "ControlBarrier\0" // IR(34642, 15)
  "MemoryBarrier\0" // IR(34657, 14)
  "AtomicLoad\0" // IR(34671, 11)
  "AtomicStore\0" // IR(34682, 12)
  "AtomicExchange\0" // IR(34694, 15)
  "AtomicCompareExchange\0" // IR(34709, 22)
  "AtomicCompareExchangeWeak\0" // IR(34731, 26)
  "AtomicIIncrement\0" // IR(34757, 17)
  "AtomicIDecrement\0" // IR(34774, 17)
  "AtomicIAdd\0" // IR(34791, 11)
  "AtomicISub\0" // IR(34802, 11)
  "AtomicSMin\0" // IR(34813, 11)
  "AtomicUMin\0" // IR(34824, 11)
  "AtomicSMax\0" // IR(34835, 11)
  "AtomicUMax\0" // IR(34846, 11)
  "AtomicAnd\0" // IR(34857, 10)
  "AtomicOr\0" // IR(34867, 9)
  "AtomicXor\0" // IR(34876, 10)
  "Phi\0" // IR(34886, 4)
  "SPV_OPERAND_TYPE_LOOP_CONTROL\0" // IR(34890, 30)
  "LoopMerge\0" // IR(34920, 10)
  "SPV_OPERAND_TYPE_SELECTION_CONTROL\0" // IR(34930, 35)
  "SelectionMerge\0" // IR(34965, 15)
  "Label\0" // IR(34980, 6)
  "Branch\0" // IR(34986, 7)
  "BranchConditional\0" // IR(34993, 18)
  "SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER_ID\0" // IR(35011, 45)
  "Switch\0" // IR(35056, 7)
  "Kill\0" // IR(35063, 5)
  "Return\0" // IR(35068, 7)
  "ReturnValue\0" // IR(35075, 12)
  "Unreachable\0" // IR(35087, 12)
  "LifetimeStart\0" // IR(35099, 14)
  "LifetimeStop\0" // IR(35113, 13)
  "GroupAsyncCopy\0" // IR(35126, 15)
  "GroupWaitEvents\0" // IR(35141, 16)
  "GroupAll\0" // IR(35157, 9)
  "GroupAny\0" // IR(35166, 9)
  "GroupBroadcast\0" // IR(35175, 15)
  "SPV_OPERAND_TYPE_GROUP_OPERATION\0" // IR(35190, 33)
  "GroupIAdd\0" // IR(35223, 10)
  "GroupFAdd\0" // IR(35233, 10)
  "GroupFMin\0" // IR(35243, 10)
  "GroupUMin\0" // IR(35253, 10)
  "GroupSMin\0" // IR(35263, 10)
  "GroupFMax\0" // IR(35273, 10)
  "GroupUMax\0" // IR(35283, 10)
  "GroupSMax\0" // IR(35293, 10)
  "ReadPipe\0" // IR(35303, 9)
  "WritePipe\0" // IR(35312, 10)
  "ReservedReadPipe\0" // IR(35322, 17)
  "ReservedWritePipe\0" // IR(35339, 18)
  "ReserveReadPipePackets\0" // IR(35357, 23)
  "ReserveWritePipePackets\0" // IR(35380, 24)
  "CommitReadPipe\0" // IR(35404, 15)
  "CommitWritePipe\0" // IR(35419, 16)
  "IsValidReserveId\0" // IR(35435, 17)
  "GetNumPipePackets\0" // IR(35452, 18)
  "GetMaxPipePackets\0" // IR(35470, 18)
  "GroupReserveReadPipePackets\0" // IR(35488, 28)
  "GroupReserveWritePipePackets\0" // IR(35516, 29)
  "GroupCommitReadPipe\0" // IR(35545, 20)
  "GroupCommitWritePipe\0" // IR(35565, 21)
  "EnqueueMarker\0" // IR(35586, 14)
  "EnqueueKernel\0" // IR(35600, 14)
  "GetKernelNDrangeSubGroupCount\0" // IR(35614, 30)
  "GetKernelNDrangeMaxSubGroupSize\0" // IR(35644, 32)
  "GetKernelWorkGroupSize\0" // IR(35676, 23)
  "GetKernelPreferredWorkGroupSizeMultiple\0" // IR(35699, 40)
  "RetainEvent\0" // IR(35739, 12)
  "ReleaseEvent\0" // IR(35751, 13)
  "CreateUserEvent\0" // IR(35764, 16)
  "IsValidEvent\0" // IR(35780, 13)
  "SetUserEventStatus\0" // IR(35793, 19)
  "CaptureEventProfilingInfo\0" // IR(35812, 26)
  "GetDefaultQueue\0" // IR(35838, 16)
  "BuildNDRange\0" // IR(35854, 13)
  "ImageSparseSampleImplicitLod\0" // IR(35867, 29)
  "ImageSparseSampleExplicitLod\0" // IR(35896, 29)
  "ImageSparseSampleDrefImplicitLod\0" // IR(35925, 33)
  "ImageSparseSampleDrefExplicitLod\0" // IR(35958, 33)
  "ImageSparseSampleProjImplicitLod\0" // IR(35991, 33)
  "ImageSparseSampleProjExplicitLod\0" // IR(36024, 33)
  "ImageSparseSampleProjDrefImplicitLod\0" // IR(36057, 37)
  "ImageSparseSampleProjDrefExplicitLod\0" // IR(36094, 37)
  "ImageSparseFetch\0" // IR(36131, 17)
  "ImageSparseGather\0" // IR(36148, 18)
  "ImageSparseDrefGather\0" // IR(36166, 22)
  "ImageSparseTexelsResident\0" // IR(36188, 26)
  "NoLine\0" // IR(36214, 7)
  "AtomicFlagTestAndSet\0" // IR(36221, 21)
  "AtomicFlagClear\0" // IR(36242, 16)
  "ImageSparseRead\0" // IR(36258, 16)
  "SizeOf\0" // IR(36274, 7)
  "TypePipeStorage\0" // IR(36281, 16)
  "ConstantPipeStorage\0" // IR(36297, 20)
  "CreatePipeFromPipeStorage\0" // IR(36317, 26)
  "GetKernelLocalSizeForSubgroupCount\0" // IR(36343, 35)
  "GetKernelMaxNumSubgroups\0" // IR(36378, 25)
  "TypeNamedBarrier\0" // IR(36403, 17)
  "NamedBarrierInitialize\0" // IR(36420, 23)
  "MemoryNamedBarrier\0" // IR(36443, 19)
  "ModuleProcessed\0" // IR(36462, 16)
  "ExecutionModeId\0" // IR(36478, 16)
  "DecorateId\0" // IR(36494, 11)
  "GroupNonUniformElect\0" // IR(36505, 21)
  "GroupNonUniformAll\0" // IR(36526, 19)
  "GroupNonUniformAny\0" // IR(36545, 19)
  "GroupNonUniformAllEqual\0" // IR(36564, 24)
  "GroupNonUniformBroadcast\0" // IR(36588, 25)
  "GroupNonUniformBroadcastFirst\0" // IR(36613, 30)
  "GroupNonUniformInverseBallot\0" // IR(36643, 29)
  "GroupNonUniformBallotBitExtract\0" // IR(36672, 32)
  "GroupNonUniformBallotBitCount\0" // IR(36704, 30)
  "GroupNonUniformBallotFindLSB\0" // IR(36734, 29)
  "GroupNonUniformBallotFindMSB\0" // IR(36763, 29)
  "GroupNonUniformShuffleXor\0" // IR(36792, 26)
  "GroupNonUniformShuffleUp\0" // IR(36818, 25)
  "GroupNonUniformShuffleDown\0" // IR(36843, 27)
  "GroupNonUniformIAdd\0" // IR(36870, 20)
  "GroupNonUniformFAdd\0" // IR(36890, 20)
  "GroupNonUniformIMul\0" // IR(36910, 20)
  "GroupNonUniformFMul\0" // IR(36930, 20)
  "GroupNonUniformSMin\0" // IR(36950, 20)
  "GroupNonUniformUMin\0" // IR(36970, 20)
  "GroupNonUniformFMin\0" // IR(36990, 20)
  "GroupNonUniformSMax\0" // IR(37010, 20)
  "GroupNonUniformUMax\0" // IR(37030, 20)
  "GroupNonUniformFMax\0" // IR(37050, 20)
  "GroupNonUniformBitwiseAnd\0" // IR(37070, 26)
  "GroupNonUniformBitwiseOr\0" // IR(37096, 25)
  "GroupNonUniformBitwiseXor\0" // IR(37121, 26)
  "GroupNonUniformLogicalAnd\0" // IR(37147, 26)
  "GroupNonUniformLogicalOr\0" // IR(37173, 25)
  "GroupNonUniformLogicalXor\0" // IR(37198, 26)
  "GroupNonUniformQuadBroadcast\0" // IR(37224, 29)
  "GroupNonUniformQuadSwap\0" // IR(37253, 24)
  "CopyLogical\0" // IR(37277, 12)
  "PtrEqual\0" // IR(37289, 9)
  "PtrNotEqual\0" // IR(37298, 12)
  "PtrDiff\0" // IR(37310, 8)
  "ColorAttachmentReadEXT\0" // IR(37318, 23)
  "DepthAttachmentReadEXT\0" // IR(37341, 23)
  "StencilAttachmentReadEXT\0" // IR(37364, 25)
  "TypeTensorARM\0" // IR(37389, 14)
  "SPV_OPERAND_TYPE_OPTIONAL_TENSOR_OPERANDS\0" // IR(37403, 42)
  "TensorReadARM\0" // IR(37445, 14)
  "TensorWriteARM\0" // IR(37459, 15)
  "TensorQuerySizeARM\0" // IR(37474, 19)
  "GraphConstantARM\0" // IR(37493, 17)
  "GraphEntryPointARM\0" // IR(37510, 19)
  "GraphInputARM\0" // IR(37529, 14)
  "GraphSetOutputARM\0" // IR(37543, 18)
  "GraphEndARM\0" // IR(37561, 12)
  "TypeGraphARM\0" // IR(37573, 13)
  "TerminateInvocation\0" // IR(37586, 20)
  "TypeUntypedPointerKHR\0" // IR(37606, 22)
  "UntypedVariableKHR\0" // IR(37628, 19)
  "UntypedAccessChainKHR\0" // IR(37647, 22)
  "UntypedInBoundsAccessChainKHR\0" // IR(37669, 30)
  "SubgroupFirstInvocationKHR\0" // IR(37699, 27)
  "UntypedPtrAccessChainKHR\0" // IR(37726, 25)
  "UntypedInBoundsPtrAccessChainKHR\0" // IR(37751, 33)
  "UntypedArrayLengthKHR\0" // IR(37784, 22)
  "UntypedPrefetchKHR\0" // IR(37806, 19)
  "FmaKHR\0" // IR(37825, 7)
  "SubgroupAllKHR\0" // IR(37832, 15)
  "SubgroupAnyKHR\0" // IR(37847, 15)
  "SubgroupAllEqualKHR\0" // IR(37862, 20)
  "SubgroupReadInvocationKHR\0" // IR(37882, 26)
  "ExtInstWithForwardRefsKHR\0" // IR(37908, 26)
  "UntypedGroupAsyncCopyKHR\0" // IR(37934, 25)
  "TraceRayKHR\0" // IR(37959, 12)
  "ExecuteCallableKHR\0" // IR(37971, 19)
  "ConvertUToAccelerationStructureKHR\0" // IR(37990, 35)
  "IgnoreIntersectionKHR\0" // IR(38025, 22)
  "TerminateRayKHR\0" // IR(38047, 16)
  "SPV_OPERAND_TYPE_OPTIONAL_PACKED_VECTOR_FORMAT\0" // IR(38063, 47)
  "SDot\0" // IR(38110, 5)
  "SDotKHR\0" // IR(38115, 8)
  "UDot\0" // IR(38123, 5)
  "UDotKHR\0" // IR(38128, 8)
  "SUDot\0" // IR(38136, 6)
  "SUDotKHR\0" // IR(38142, 9)
  "SDotAccSat\0" // IR(38151, 11)
  "SDotAccSatKHR\0" // IR(38162, 14)
  "UDotAccSat\0" // IR(38176, 11)
  "UDotAccSatKHR\0" // IR(38187, 14)
  "SUDotAccSat\0" // IR(38201, 12)
  "SUDotAccSatKHR\0" // IR(38213, 15)
  "TypeCooperativeMatrixKHR\0" // IR(38228, 25)
  "CooperativeMatrixLoadKHR\0" // IR(38253, 25)
  "CooperativeMatrixStoreKHR\0" // IR(38278, 26)
  "SPV_OPERAND_TYPE_OPTIONAL_COOPERATIVE_MATRIX_OPERANDS\0" // IR(38304, 54)
  "CooperativeMatrixMulAddKHR\0" // IR(38358, 27)
  "CooperativeMatrixLengthKHR\0" // IR(38385, 27)
  "ConstantCompositeReplicateEXT\0" // IR(38412, 30)
  "SpecConstantCompositeReplicateEXT\0" // IR(38442, 34)
  "CompositeConstructReplicateEXT\0" // IR(38476, 31)
  "TypeRayQueryKHR\0" // IR(38507, 16)
  "RayQueryInitializeKHR\0" // IR(38523, 22)
  "RayQueryTerminateKHR\0" // IR(38545, 21)
  "RayQueryGenerateIntersectionKHR\0" // IR(38566, 32)
  "RayQueryConfirmIntersectionKHR\0" // IR(38598, 31)
  "RayQueryProceedKHR\0" // IR(38629, 19)
  "RayQueryGetIntersectionTypeKHR\0" // IR(38648, 31)
  "ImageSampleWeightedQCOM\0" // IR(38679, 24)
  "ImageBoxFilterQCOM\0" // IR(38703, 19)
  "ImageBlockMatchSSDQCOM\0" // IR(38722, 23)
  "ImageBlockMatchSADQCOM\0" // IR(38745, 23)
  "BitCastArrayQCOM\0" // IR(38768, 17)
  "ImageBlockMatchWindowSSDQCOM\0" // IR(38785, 29)
  "ImageBlockMatchWindowSADQCOM\0" // IR(38814, 29)
  "ImageBlockMatchGatherSSDQCOM\0" // IR(38843, 29)
  "ImageBlockMatchGatherSADQCOM\0" // IR(38872, 29)
  "SPV_OPERAND_TYPE_ACCESS_SHAPE\0" // IR(38901, 30)
  "ImageVectorReadQCOM\0" // IR(38931, 20)
  "ImageVectorWriteQCOM\0" // IR(38951, 21)
  "CompositeConstructCoopMatQCOM\0" // IR(38972, 30)
  "CompositeExtractCoopMatQCOM\0" // IR(39002, 28)
  "ExtractSubArrayQCOM\0" // IR(39030, 20)
  "ImageGatherQCOM\0" // IR(39050, 16)
  "GroupIAddNonUniformAMD\0" // IR(39066, 23)
  "GroupFAddNonUniformAMD\0" // IR(39089, 23)
  "GroupFMinNonUniformAMD\0" // IR(39112, 23)
  "GroupUMinNonUniformAMD\0" // IR(39135, 23)
  "GroupSMinNonUniformAMD\0" // IR(39158, 23)
  "GroupFMaxNonUniformAMD\0" // IR(39181, 23)
  "GroupUMaxNonUniformAMD\0" // IR(39204, 23)
  "GroupSMaxNonUniformAMD\0" // IR(39227, 23)
  "FragmentMaskFetchAMD\0" // IR(39250, 21)
  "FragmentFetchAMD\0" // IR(39271, 17)
  "ReadClockKHR\0" // IR(39288, 13)
  "AllocateNodePayloadsAMDX\0" // IR(39301, 25)
  "EnqueueNodePayloadsAMDX\0" // IR(39326, 24)
  "TypeNodePayloadArrayAMDX\0" // IR(39350, 25)
  "FinishWritingNodePayloadAMDX\0" // IR(39375, 29)
  "NodePayloadArrayLengthAMDX\0" // IR(39404, 27)
  "IsNodePayloadValidAMDX\0" // IR(39431, 23)
  "ConstantStringAMDX\0" // IR(39454, 19)
  "SpecConstantStringAMDX\0" // IR(39473, 23)
  "GroupNonUniformQuadAllKHR\0" // IR(39496, 26)
  "GroupNonUniformQuadAnyKHR\0" // IR(39522, 26)
  "TypeBufferEXT\0" // IR(39548, 14)
  "BufferPointerEXT\0" // IR(39562, 17)
  "UntypedImageTexelPointerEXT\0" // IR(39579, 28)
  "MemberDecorateIdEXT\0" // IR(39607, 20)
  "ConstantSizeOfEXT\0" // IR(39627, 18)
  "SpecConstantDataKHR\0" // IR(39645, 20)
  "PoisonKHR\0" // IR(39665, 10)
  "FreezeKHR\0" // IR(39675, 10)
  "GetInstanceCustomIndexAtLevelAMDX\0" // IR(39685, 34)
  "GetInstanceIdAtLevelAMDX\0" // IR(39719, 25)
  "GetObjectToWorldAtLevelAMDX\0" // IR(39744, 28)
  "GetWorldToObjectAtLevelAMDX\0" // IR(39772, 28)
  "RayQueryGetIntersectionInstanceLevelAMDX\0" // IR(39800, 41)
  "RayQueryGetIntersectionInstanceCustomIndexAtLevelAMDX\0" // IR(39841, 54)
  "RayQueryGetIntersectionInstanceIdAtLevelAMDX\0" // IR(39895, 45)
  "RayQueryGetIntersectionObjectToWorldAtLevelAMDX\0" // IR(39940, 48)
  "RayQueryGetIntersectionWorldToObjectAtLevelAMDX\0" // IR(39988, 48)
  "HitObjectRecordHitMotionNV\0" // IR(40036, 27)
  "HitObjectRecordHitWithIndexMotionNV\0" // IR(40063, 36)
  "HitObjectRecordMissMotionNV\0" // IR(40099, 28)
  "HitObjectGetWorldToObjectNV\0" // IR(40127, 28)
  "HitObjectGetObjectToWorldNV\0" // IR(40155, 28)
  "HitObjectGetObjectRayDirectionNV\0" // IR(40183, 33)
  "HitObjectGetObjectRayOriginNV\0" // IR(40216, 30)
  "HitObjectTraceRayMotionNV\0" // IR(40246, 26)
  "HitObjectGetShaderRecordBufferHandleNV\0" // IR(40272, 39)
  "HitObjectGetShaderBindingTableRecordIndexNV\0" // IR(40311, 44)
  "HitObjectRecordEmptyNV\0" // IR(40355, 23)
  "HitObjectTraceRayNV\0" // IR(40378, 20)
  "HitObjectRecordHitNV\0" // IR(40398, 21)
  "HitObjectRecordHitWithIndexNV\0" // IR(40419, 30)
  "HitObjectRecordMissNV\0" // IR(40449, 22)
  "HitObjectExecuteShaderNV\0" // IR(40471, 25)
  "HitObjectGetCurrentTimeNV\0" // IR(40496, 26)
  "HitObjectGetAttributesNV\0" // IR(40522, 25)
  "HitObjectGetHitKindNV\0" // IR(40547, 22)
  "HitObjectGetPrimitiveIndexNV\0" // IR(40569, 29)
  "HitObjectGetGeometryIndexNV\0" // IR(40598, 28)
  "HitObjectGetInstanceIdNV\0" // IR(40626, 25)
  "HitObjectGetInstanceCustomIndexNV\0" // IR(40651, 34)
  "HitObjectGetWorldRayDirectionNV\0" // IR(40685, 32)
  "HitObjectGetWorldRayOriginNV\0" // IR(40717, 29)
  "HitObjectGetRayTMaxNV\0" // IR(40746, 22)
  "HitObjectGetRayTMinNV\0" // IR(40768, 22)
  "HitObjectIsEmptyNV\0" // IR(40790, 19)
  "HitObjectIsHitNV\0" // IR(40809, 17)
  "HitObjectIsMissNV\0" // IR(40826, 18)
  "ReorderThreadWithHitObjectNV\0" // IR(40844, 29)
  "ReorderThreadWithHintNV\0" // IR(40873, 24)
  "TypeHitObjectNV\0" // IR(40897, 16)
  "ImageSampleFootprintNV\0" // IR(40913, 23)
  "TypeVectorIdEXT\0" // IR(40936, 16)
  "TypeCooperativeVectorNV\0" // IR(40952, 24)
  "CooperativeVectorMatrixMulNV\0" // IR(40976, 29)
  "CooperativeVectorOuterProductAccumulateNV\0" // IR(41005, 42)
  "CooperativeVectorReduceSumAccumulateNV\0" // IR(41047, 39)
  "CooperativeVectorMatrixMulAddNV\0" // IR(41086, 32)
  "CooperativeMatrixConvertUseEXT\0" // IR(41118, 31)
  "CooperativeMatrixConvertNV\0" // IR(41149, 27)
  "EmitMeshTasksEXT\0" // IR(41176, 17)
  "SetMeshOutputsEXT\0" // IR(41193, 18)
  "GroupNonUniformPartitionEXT\0" // IR(41211, 28)
  "GroupNonUniformPartitionNV\0" // IR(41239, 27)
  "WritePackedPrimitiveIndices4x8NV\0" // IR(41266, 33)
  "FetchMicroTriangleVertexPositionNV\0" // IR(41299, 35)
  "FetchMicroTriangleVertexBarycentricNV\0" // IR(41334, 38)
  "CooperativeVectorLoadNV\0" // IR(41372, 24)
  "CooperativeVectorStoreNV\0" // IR(41396, 25)
  "HitObjectRecordFromQueryEXT\0" // IR(41421, 28)
  "HitObjectRecordMissEXT\0" // IR(41449, 23)
  "HitObjectRecordMissMotionEXT\0" // IR(41472, 29)
  "HitObjectGetIntersectionTriangleVertexPositionsEXT\0" // IR(41501, 51)
  "HitObjectGetRayFlagsEXT\0" // IR(41552, 24)
  "HitObjectSetShaderBindingTableRecordIndexEXT\0" // IR(41576, 45)
  "HitObjectReorderExecuteShaderEXT\0" // IR(41621, 33)
  "HitObjectTraceReorderExecuteEXT\0" // IR(41654, 32)
  "HitObjectTraceMotionReorderExecuteEXT\0" // IR(41686, 38)
  "TypeHitObjectEXT\0" // IR(41724, 17)
  "ReorderThreadWithHintEXT\0" // IR(41741, 25)
  "ReorderThreadWithHitObjectEXT\0" // IR(41766, 30)
  "HitObjectTraceRayEXT\0" // IR(41796, 21)
  "HitObjectTraceRayMotionEXT\0" // IR(41817, 27)
  "HitObjectRecordEmptyEXT\0" // IR(41844, 24)
  "HitObjectExecuteShaderEXT\0" // IR(41868, 26)
  "HitObjectGetCurrentTimeEXT\0" // IR(41894, 27)
  "HitObjectGetAttributesEXT\0" // IR(41921, 26)
  "HitObjectGetHitKindEXT\0" // IR(41947, 23)
  "HitObjectGetPrimitiveIndexEXT\0" // IR(41970, 30)
  "HitObjectGetGeometryIndexEXT\0" // IR(42000, 29)
  "HitObjectGetInstanceIdEXT\0" // IR(42029, 26)
  "HitObjectGetInstanceCustomIndexEXT\0" // IR(42055, 35)
  "HitObjectGetObjectRayOriginEXT\0" // IR(42090, 31)
  "HitObjectGetObjectRayDirectionEXT\0" // IR(42121, 34)
  "HitObjectGetWorldRayDirectionEXT\0" // IR(42155, 33)
  "HitObjectGetWorldRayOriginEXT\0" // IR(42188, 30)
  "HitObjectGetObjectToWorldEXT\0" // IR(42218, 29)
  "HitObjectGetWorldToObjectEXT\0" // IR(42247, 29)
  "HitObjectGetRayTMaxEXT\0" // IR(42276, 23)
  "ReportIntersectionKHR\0" // IR(42299, 22)
  "ReportIntersectionNV\0" // IR(42321, 21)
  "IgnoreIntersectionNV\0" // IR(42342, 21)
  "TerminateRayNV\0" // IR(42363, 15)
  "TraceNV\0" // IR(42378, 8)
  "TraceMotionNV\0" // IR(42386, 14)
  "TraceRayMotionNV\0" // IR(42400, 17)
  "RayQueryGetIntersectionTriangleVertexPositionsKHR\0" // IR(42417, 50)
  "TypeAccelerationStructureKHR\0" // IR(42467, 29)
  "TypeAccelerationStructureNV\0" // IR(42496, 28)
  "ExecuteCallableNV\0" // IR(42524, 18)
  "RayQueryGetIntersectionClusterIdNV\0" // IR(42542, 35)
  "RayQueryGetClusterIdNV\0" // IR(42577, 23)
  "HitObjectGetClusterIdNV\0" // IR(42600, 24)
  "HitObjectGetRayTMinEXT\0" // IR(42624, 23)
  "HitObjectGetShaderBindingTableRecordIndexEXT\0" // IR(42647, 45)
  "HitObjectGetShaderRecordBufferHandleEXT\0" // IR(42692, 40)
  "HitObjectIsEmptyEXT\0" // IR(42732, 20)
  "HitObjectIsHitEXT\0" // IR(42752, 18)
  "HitObjectIsMissEXT\0" // IR(42770, 19)
  "TypeCooperativeMatrixNV\0" // IR(42789, 24)
  "CooperativeMatrixLoadNV\0" // IR(42813, 24)
  "CooperativeMatrixStoreNV\0" // IR(42837, 25)
  "CooperativeMatrixMulAddNV\0" // IR(42862, 26)
  "CooperativeMatrixLengthNV\0" // IR(42888, 26)
  "BeginInvocationInterlockEXT\0" // IR(42914, 28)
  "EndInvocationInterlockEXT\0" // IR(42942, 26)
  "SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE\0" // IR(42968, 43)
  "CooperativeMatrixReduceEXT\0" // IR(43011, 27)
  "CooperativeMatrixReduceNV\0" // IR(43038, 26)
  "SPV_OPERAND_TYPE_MEMORY_ACCESS\0" // IR(43064, 31)
  "SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS\0" // IR(43095, 44)
  "CooperativeMatrixLoadTensorNV\0" // IR(43139, 30)
  "CooperativeMatrixStoreTensorNV\0" // IR(43169, 31)
  "CooperativeMatrixPerElementOpEXT\0" // IR(43200, 33)
  "CooperativeMatrixPerElementOpNV\0" // IR(43233, 32)
  "TypeTensorLayoutNV\0" // IR(43265, 19)
  "TypeTensorViewNV\0" // IR(43284, 17)
  "CreateTensorLayoutNV\0" // IR(43301, 21)
  "TensorLayoutSetDimensionNV\0" // IR(43322, 27)
  "TensorLayoutSetStrideNV\0" // IR(43349, 24)
  "TensorLayoutSliceNV\0" // IR(43373, 20)
  "TensorLayoutSetClampValueNV\0" // IR(43393, 28)
  "CreateTensorViewNV\0" // IR(43421, 19)
  "TensorViewSetDimensionNV\0" // IR(43440, 25)
  "TensorViewSetStrideNV\0" // IR(43465, 22)
  "IsHelperInvocationEXT\0" // IR(43487, 22)
  "TensorViewSetClipNV\0" // IR(43509, 20)
  "TensorLayoutSetBlockSizeNV\0" // IR(43529, 27)
  "CooperativeMatrixTransposeNV\0" // IR(43556, 29)
  "ConvertUToImageNV\0" // IR(43585, 18)
  "ConvertUToSamplerNV\0" // IR(43603, 20)
  "ConvertImageToUNV\0" // IR(43623, 18)
  "ConvertSamplerToUNV\0" // IR(43641, 20)
  "ConvertUToSampledImageNV\0" // IR(43661, 25)
  "ConvertSampledImageToUNV\0" // IR(43686, 25)
  "SamplerImageAddressingModeNV\0" // IR(43711, 29)
  "SPV_OPERAND_TYPE_OPTIONAL_RAW_ACCESS_CHAIN_OPERANDS\0" // IR(43740, 52)
  "RawAccessChainNV\0" // IR(43792, 17)
  "RayQueryGetIntersectionSpherePositionNV\0" // IR(43809, 40)
  "RayQueryGetIntersectionSphereRadiusNV\0" // IR(43849, 38)
  "RayQueryGetIntersectionLSSPositionsNV\0" // IR(43887, 38)
  "RayQueryGetIntersectionLSSRadiiNV\0" // IR(43925, 34)
  "RayQueryGetIntersectionLSSHitValueNV\0" // IR(43959, 37)
  "HitObjectGetSpherePositionNV\0" // IR(43996, 29)
  "HitObjectGetSphereRadiusNV\0" // IR(44025, 27)
  "HitObjectGetLSSPositionsNV\0" // IR(44052, 27)
  "HitObjectGetLSSRadiiNV\0" // IR(44079, 23)
  "HitObjectIsSphereHitNV\0" // IR(44102, 23)
  "HitObjectIsLSSHitNV\0" // IR(44125, 20)
  "RayQueryIsSphereHitNV\0" // IR(44145, 22)
  "RayQueryIsLSSHitNV\0" // IR(44167, 19)
  "SubgroupShuffleDownINTEL\0" // IR(44186, 25)
  "SubgroupShuffleUpINTEL\0" // IR(44211, 23)
  "SubgroupShuffleXorINTEL\0" // IR(44234, 24)
  "SubgroupBlockReadINTEL\0" // IR(44258, 23)
  "SubgroupBlockWriteINTEL\0" // IR(44281, 24)
  "SubgroupImageBlockReadINTEL\0" // IR(44305, 28)
  "SubgroupImageBlockWriteINTEL\0" // IR(44333, 29)
  "SubgroupImageMediaBlockReadINTEL\0" // IR(44362, 33)
  "SubgroupImageMediaBlockWriteINTEL\0" // IR(44395, 34)
  "UCountLeadingZerosINTEL\0" // IR(44429, 24)
  "UCountTrailingZerosINTEL\0" // IR(44453, 25)
  "AbsISubINTEL\0" // IR(44478, 13)
  "AbsUSubINTEL\0" // IR(44491, 13)
  "IAddSatINTEL\0" // IR(44504, 13)
  "UAddSatINTEL\0" // IR(44517, 13)
  "IAverageINTEL\0" // IR(44530, 14)
  "UAverageINTEL\0" // IR(44544, 14)
  "IAverageRoundedINTEL\0" // IR(44558, 21)
  "UAverageRoundedINTEL\0" // IR(44579, 21)
  "ISubSatINTEL\0" // IR(44600, 13)
  "USubSatINTEL\0" // IR(44613, 13)
  "IMul32x16INTEL\0" // IR(44626, 15)
  "UMul32x16INTEL\0" // IR(44641, 15)
  "ConstantFunctionPointerINTEL\0" // IR(44656, 29)
  "FunctionPointerCallINTEL\0" // IR(44685, 25)
  "AsmTargetINTEL\0" // IR(44710, 15)
  "AsmCallINTEL\0" // IR(44725, 13)
  "AtomicFMinEXT\0" // IR(44738, 14)
  "AtomicFMaxEXT\0" // IR(44752, 14)
  "AssumeTrueKHR\0" // IR(44766, 14)
  "ExpectKHR\0" // IR(44780, 10)
  "DecorateString\0" // IR(44790, 15)
  "DecorateStringGOOGLE\0" // IR(44805, 21)
  "MemberDecorateString\0" // IR(44826, 21)
  "MemberDecorateStringGOOGLE\0" // IR(44847, 27)
  "VmeImageINTEL\0" // IR(44874, 14)
  "TypeVmeImageINTEL\0" // IR(44888, 18)
  "TypeAvcImePayloadINTEL\0" // IR(44906, 23)
  "TypeAvcRefPayloadINTEL\0" // IR(44929, 23)
  "TypeAvcSicPayloadINTEL\0" // IR(44952, 23)
  "TypeAvcMcePayloadINTEL\0" // IR(44975, 23)
  "TypeAvcMceResultINTEL\0" // IR(44998, 22)
  "TypeAvcImeResultINTEL\0" // IR(45020, 22)
  "TypeAvcImeResultSingleReferenceStreamoutINTEL\0" // IR(45042, 46)
  "TypeAvcImeResultDualReferenceStreamoutINTEL\0" // IR(45088, 44)
  "TypeAvcImeSingleReferenceStreaminINTEL\0" // IR(45132, 39)
  "TypeAvcImeDualReferenceStreaminINTEL\0" // IR(45171, 37)
  "TypeAvcRefResultINTEL\0" // IR(45208, 22)
  "TypeAvcSicResultINTEL\0" // IR(45230, 22)
  "SubgroupAvcMceGetDefaultInterBaseMultiReferencePenaltyINTEL\0" // IR(45252, 60)
  "SubgroupAvcMceSetInterBaseMultiReferencePenaltyINTEL\0" // IR(45312, 53)
  "SubgroupAvcMceGetDefaultInterShapePenaltyINTEL\0" // IR(45365, 47)
  "SubgroupAvcMceSetInterShapePenaltyINTEL\0" // IR(45412, 40)
  "SubgroupAvcMceGetDefaultInterDirectionPenaltyINTEL\0" // IR(45452, 51)
  "SubgroupAvcMceSetInterDirectionPenaltyINTEL\0" // IR(45503, 44)
  "SubgroupAvcMceGetDefaultIntraLumaShapePenaltyINTEL\0" // IR(45547, 51)
  "SubgroupAvcMceGetDefaultInterMotionVectorCostTableINTEL\0" // IR(45598, 56)
  "SubgroupAvcMceGetDefaultHighPenaltyCostTableINTEL\0" // IR(45654, 50)
  "SubgroupAvcMceGetDefaultMediumPenaltyCostTableINTEL\0" // IR(45704, 52)
  "SubgroupAvcMceGetDefaultLowPenaltyCostTableINTEL\0" // IR(45756, 49)
  "SubgroupAvcMceSetMotionVectorCostFunctionINTEL\0" // IR(45805, 47)
  "SubgroupAvcMceGetDefaultIntraLumaModePenaltyINTEL\0" // IR(45852, 50)
  "SubgroupAvcMceGetDefaultNonDcLumaIntraPenaltyINTEL\0" // IR(45902, 51)
  "SubgroupAvcMceGetDefaultIntraChromaModeBasePenaltyINTEL\0" // IR(45953, 56)
  "SubgroupAvcMceSetAcOnlyHaarINTEL\0" // IR(46009, 33)
  "SubgroupAvcMceSetSourceInterlacedFieldPolarityINTEL\0" // IR(46042, 52)
  "SubgroupAvcMceSetSingleReferenceInterlacedFieldPolarityINTEL\0" // IR(46094, 61)
  "SubgroupAvcMceSetDualReferenceInterlacedFieldPolaritiesINTEL\0" // IR(46155, 61)
  "SubgroupAvcMceConvertToImePayloadINTEL\0" // IR(46216, 39)
  "SubgroupAvcMceConvertToImeResultINTEL\0" // IR(46255, 38)
  "SubgroupAvcMceConvertToRefPayloadINTEL\0" // IR(46293, 39)
  "SubgroupAvcMceConvertToRefResultINTEL\0" // IR(46332, 38)
  "SubgroupAvcMceConvertToSicPayloadINTEL\0" // IR(46370, 39)
  "SubgroupAvcMceConvertToSicResultINTEL\0" // IR(46409, 38)
  "SubgroupAvcMceGetMotionVectorsINTEL\0" // IR(46447, 36)
  "SubgroupAvcMceGetInterDistortionsINTEL\0" // IR(46483, 39)
  "SubgroupAvcMceGetBestInterDistortionsINTEL\0" // IR(46522, 43)
  "SubgroupAvcMceGetInterMajorShapeINTEL\0" // IR(46565, 38)
  "SubgroupAvcMceGetInterMinorShapeINTEL\0" // IR(46603, 38)
  "SubgroupAvcMceGetInterDirectionsINTEL\0" // IR(46641, 38)
  "SubgroupAvcMceGetInterMotionVectorCountINTEL\0" // IR(46679, 45)
  "SubgroupAvcMceGetInterReferenceIdsINTEL\0" // IR(46724, 40)
  "SubgroupAvcMceGetInterReferenceInterlacedFieldPolaritiesINTEL\0" // IR(46764, 62)
  "SubgroupAvcImeInitializeINTEL\0" // IR(46826, 30)
  "SubgroupAvcImeSetSingleReferenceINTEL\0" // IR(46856, 38)
  "SubgroupAvcImeSetDualReferenceINTEL\0" // IR(46894, 36)
  "SubgroupAvcImeRefWindowSizeINTEL\0" // IR(46930, 33)
  "SubgroupAvcImeAdjustRefOffsetINTEL\0" // IR(46963, 35)
  "SubgroupAvcImeConvertToMcePayloadINTEL\0" // IR(46998, 39)
  "SubgroupAvcImeSetMaxMotionVectorCountINTEL\0" // IR(47037, 43)
  "SubgroupAvcImeSetUnidirectionalMixDisableINTEL\0" // IR(47080, 47)
  "SubgroupAvcImeSetEarlySearchTerminationThresholdINTEL\0" // IR(47127, 54)
  "SubgroupAvcImeSetWeightedSadINTEL\0" // IR(47181, 34)
  "SubgroupAvcImeEvaluateWithSingleReferenceINTEL\0" // IR(47215, 47)
  "SubgroupAvcImeEvaluateWithDualReferenceINTEL\0" // IR(47262, 45)
  "SubgroupAvcImeEvaluateWithSingleReferenceStreaminINTEL\0" // IR(47307, 55)
  "SubgroupAvcImeEvaluateWithDualReferenceStreaminINTEL\0" // IR(47362, 53)
  "SubgroupAvcImeEvaluateWithSingleReferenceStreamoutINTEL\0" // IR(47415, 56)
  "SubgroupAvcImeEvaluateWithDualReferenceStreamoutINTEL\0" // IR(47471, 54)
  "SubgroupAvcImeEvaluateWithSingleReferenceStreaminoutINTEL\0" // IR(47525, 58)
  "SubgroupAvcImeEvaluateWithDualReferenceStreaminoutINTEL\0" // IR(47583, 56)
  "SubgroupAvcImeConvertToMceResultINTEL\0" // IR(47639, 38)
  "SubgroupAvcImeGetSingleReferenceStreaminINTEL\0" // IR(47677, 46)
  "SubgroupAvcImeGetDualReferenceStreaminINTEL\0" // IR(47723, 44)
  "SubgroupAvcImeStripSingleReferenceStreamoutINTEL\0" // IR(47767, 49)
  "SubgroupAvcImeStripDualReferenceStreamoutINTEL\0" // IR(47816, 47)
  "SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeMotionVectorsINTEL\0" // IR(47863, 70)
  "SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeDistortionsINTEL\0" // IR(47933, 68)
  "SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeReferenceIdsINTEL\0" // IR(48001, 69)
  "SubgroupAvcImeGetStreamoutDualReferenceMajorShapeMotionVectorsINTEL\0" // IR(48070, 68)
  "SubgroupAvcImeGetStreamoutDualReferenceMajorShapeDistortionsINTEL\0" // IR(48138, 66)
  "SubgroupAvcImeGetStreamoutDualReferenceMajorShapeReferenceIdsINTEL\0" // IR(48204, 67)
  "SubgroupAvcImeGetBorderReachedINTEL\0" // IR(48271, 36)
  "SubgroupAvcImeGetTruncatedSearchIndicationINTEL\0" // IR(48307, 48)
  "SubgroupAvcImeGetUnidirectionalEarlySearchTerminationINTEL\0" // IR(48355, 59)
  "SubgroupAvcImeGetWeightingPatternMinimumMotionVectorINTEL\0" // IR(48414, 58)
  "SubgroupAvcImeGetWeightingPatternMinimumDistortionINTEL\0" // IR(48472, 56)
  "SubgroupAvcFmeInitializeINTEL\0" // IR(48528, 30)
  "SubgroupAvcBmeInitializeINTEL\0" // IR(48558, 30)
  "SubgroupAvcRefConvertToMcePayloadINTEL\0" // IR(48588, 39)
  "SubgroupAvcRefSetBidirectionalMixDisableINTEL\0" // IR(48627, 46)
  "SubgroupAvcRefSetBilinearFilterEnableINTEL\0" // IR(48673, 43)
  "SubgroupAvcRefEvaluateWithSingleReferenceINTEL\0" // IR(48716, 47)
  "SubgroupAvcRefEvaluateWithDualReferenceINTEL\0" // IR(48763, 45)
  "SubgroupAvcRefEvaluateWithMultiReferenceINTEL\0" // IR(48808, 46)
  "SubgroupAvcRefEvaluateWithMultiReferenceInterlacedINTEL\0" // IR(48854, 56)
  "SubgroupAvcRefConvertToMceResultINTEL\0" // IR(48910, 38)
  "SubgroupAvcSicInitializeINTEL\0" // IR(48948, 30)
  "SubgroupAvcSicConfigureSkcINTEL\0" // IR(48978, 32)
  "SubgroupAvcSicConfigureIpeLumaINTEL\0" // IR(49010, 36)
  "SubgroupAvcSicConfigureIpeLumaChromaINTEL\0" // IR(49046, 42)
  "SubgroupAvcSicGetMotionVectorMaskINTEL\0" // IR(49088, 39)
  "SubgroupAvcSicConvertToMcePayloadINTEL\0" // IR(49127, 39)
  "SubgroupAvcSicSetIntraLumaShapePenaltyINTEL\0" // IR(49166, 44)
  "SubgroupAvcSicSetIntraLumaModeCostFunctionINTEL\0" // IR(49210, 48)
  "SubgroupAvcSicSetIntraChromaModeCostFunctionINTEL\0" // IR(49258, 50)
  "SubgroupAvcSicSetBilinearFilterEnableINTEL\0" // IR(49308, 43)
  "SubgroupAvcSicSetSkcForwardTransformEnableINTEL\0" // IR(49351, 48)
  "SubgroupAvcSicSetBlockBasedRawSkipSadINTEL\0" // IR(49399, 43)
  "SubgroupAvcSicEvaluateIpeINTEL\0" // IR(49442, 31)
  "SubgroupAvcSicEvaluateWithSingleReferenceINTEL\0" // IR(49473, 47)
  "SubgroupAvcSicEvaluateWithDualReferenceINTEL\0" // IR(49520, 45)
  "SubgroupAvcSicEvaluateWithMultiReferenceINTEL\0" // IR(49565, 46)
  "SubgroupAvcSicEvaluateWithMultiReferenceInterlacedINTEL\0" // IR(49611, 56)
  "SubgroupAvcSicConvertToMceResultINTEL\0" // IR(49667, 38)
  "SubgroupAvcSicGetIpeLumaShapeINTEL\0" // IR(49705, 35)
  "SubgroupAvcSicGetBestIpeLumaDistortionINTEL\0" // IR(49740, 44)
  "SubgroupAvcSicGetBestIpeChromaDistortionINTEL\0" // IR(49784, 46)
  "SubgroupAvcSicGetPackedIpeLumaModesINTEL\0" // IR(49830, 41)
  "SubgroupAvcSicGetIpeChromaModeINTEL\0" // IR(49871, 36)
  "SubgroupAvcSicGetPackedSkcLumaCountThresholdINTEL\0" // IR(49907, 50)
  "SubgroupAvcSicGetPackedSkcLumaSumThresholdINTEL\0" // IR(49957, 48)
  "SubgroupAvcSicGetInterRawSadsINTEL\0" // IR(50005, 35)
  "SaveMemoryINTEL\0" // IR(50040, 16)
  "RestoreMemoryINTEL\0" // IR(50056, 19)
  "ArbitraryFloatSinCosPiALTERA\0" // IR(50075, 29)
  "ArbitraryFloatSinCosPiINTEL\0" // IR(50104, 28)
  "ArbitraryFloatCastALTERA\0" // IR(50132, 25)
  "ArbitraryFloatCastINTEL\0" // IR(50157, 24)
  "ArbitraryFloatCastFromIntALTERA\0" // IR(50181, 32)
  "ArbitraryFloatCastFromIntINTEL\0" // IR(50213, 31)
  "ArbitraryFloatCastToIntALTERA\0" // IR(50244, 30)
  "ArbitraryFloatCastToIntINTEL\0" // IR(50274, 29)
  "ArbitraryFloatAddALTERA\0" // IR(50303, 24)
  "ArbitraryFloatAddINTEL\0" // IR(50327, 23)
  "ArbitraryFloatSubALTERA\0" // IR(50350, 24)
  "ArbitraryFloatSubINTEL\0" // IR(50374, 23)
  "ArbitraryFloatMulALTERA\0" // IR(50397, 24)
  "ArbitraryFloatMulINTEL\0" // IR(50421, 23)
  "ArbitraryFloatDivALTERA\0" // IR(50444, 24)
  "ArbitraryFloatDivINTEL\0" // IR(50468, 23)
  "ArbitraryFloatGTALTERA\0" // IR(50491, 23)
  "ArbitraryFloatGTINTEL\0" // IR(50514, 22)
  "ArbitraryFloatGEALTERA\0" // IR(50536, 23)
  "ArbitraryFloatGEINTEL\0" // IR(50559, 22)
  "ArbitraryFloatLTALTERA\0" // IR(50581, 23)
  "ArbitraryFloatLTINTEL\0" // IR(50604, 22)
  "ArbitraryFloatLEALTERA\0" // IR(50626, 23)
  "ArbitraryFloatLEINTEL\0" // IR(50649, 22)
  "ArbitraryFloatEQALTERA\0" // IR(50671, 23)
  "ArbitraryFloatEQINTEL\0" // IR(50694, 22)
  "ArbitraryFloatRecipALTERA\0" // IR(50716, 26)
  "ArbitraryFloatRecipINTEL\0" // IR(50742, 25)
  "ArbitraryFloatRSqrtALTERA\0" // IR(50767, 26)
  "ArbitraryFloatRSqrtINTEL\0" // IR(50793, 25)
  "ArbitraryFloatCbrtALTERA\0" // IR(50818, 25)
  "ArbitraryFloatCbrtINTEL\0" // IR(50843, 24)
  "ArbitraryFloatHypotALTERA\0" // IR(50867, 26)
  "ArbitraryFloatHypotINTEL\0" // IR(50893, 25)
  "ArbitraryFloatSqrtALTERA\0" // IR(50918, 25)
  "ArbitraryFloatSqrtINTEL\0" // IR(50943, 24)
  "ArbitraryFloatLogINTEL\0" // IR(50967, 23)
  "ArbitraryFloatLog2INTEL\0" // IR(50990, 24)
  "ArbitraryFloatLog10INTEL\0" // IR(51014, 25)
  "ArbitraryFloatLog1pINTEL\0" // IR(51039, 25)
  "ArbitraryFloatExpINTEL\0" // IR(51064, 23)
  "ArbitraryFloatExp2INTEL\0" // IR(51087, 24)
  "ArbitraryFloatExp10INTEL\0" // IR(51111, 25)
  "ArbitraryFloatExpm1INTEL\0" // IR(51136, 25)
  "ArbitraryFloatSinINTEL\0" // IR(51161, 23)
  "ArbitraryFloatCosINTEL\0" // IR(51184, 23)
  "ArbitraryFloatSinCosINTEL\0" // IR(51207, 26)
  "ArbitraryFloatSinPiINTEL\0" // IR(51233, 25)
  "ArbitraryFloatCosPiINTEL\0" // IR(51258, 25)
  "ArbitraryFloatASinINTEL\0" // IR(51283, 24)
  "ArbitraryFloatASinPiINTEL\0" // IR(51307, 26)
  "ArbitraryFloatACosINTEL\0" // IR(51333, 24)
  "ArbitraryFloatACosPiINTEL\0" // IR(51357, 26)
  "ArbitraryFloatATanINTEL\0" // IR(51383, 24)
  "ArbitraryFloatATanPiINTEL\0" // IR(51407, 26)
  "ArbitraryFloatATan2INTEL\0" // IR(51433, 25)
  "ArbitraryFloatPowINTEL\0" // IR(51458, 23)
  "ArbitraryFloatPowRINTEL\0" // IR(51481, 24)
  "ArbitraryFloatPowNINTEL\0" // IR(51505, 24)
  "LoopControlINTEL\0" // IR(51529, 17)
  "AliasDomainDeclINTEL\0" // IR(51546, 21)
  "AliasScopeDeclINTEL\0" // IR(51567, 20)
  "AliasScopeListDeclINTEL\0" // IR(51587, 24)
  "FixedSqrtALTERA\0" // IR(51611, 16)
  "FixedSqrtINTEL\0" // IR(51627, 15)
  "FixedRecipALTERA\0" // IR(51642, 17)
  "FixedRecipINTEL\0" // IR(51659, 16)
  "FixedRsqrtALTERA\0" // IR(51675, 17)
  "FixedRsqrtINTEL\0" // IR(51692, 16)
  "FixedSinALTERA\0" // IR(51708, 15)
  "FixedSinINTEL\0" // IR(51723, 14)
  "FixedCosALTERA\0" // IR(51737, 15)
  "FixedCosINTEL\0" // IR(51752, 14)
  "FixedSinCosALTERA\0" // IR(51766, 18)
  "FixedSinCosINTEL\0" // IR(51784, 17)
  "FixedSinPiALTERA\0" // IR(51801, 17)
  "FixedSinPiINTEL\0" // IR(51818, 16)
  "FixedCosPiALTERA\0" // IR(51834, 17)
  "FixedCosPiINTEL\0" // IR(51851, 16)
  "FixedSinCosPiALTERA\0" // IR(51867, 20)
  "FixedSinCosPiINTEL\0" // IR(51887, 19)
  "FixedLogALTERA\0" // IR(51906, 15)
  "FixedLogINTEL\0" // IR(51921, 14)
  "FixedExpALTERA\0" // IR(51935, 15)
  "FixedExpINTEL\0" // IR(51950, 14)
  "PtrCastToCrossWorkgroupALTERA\0" // IR(51964, 30)
  "PtrCastToCrossWorkgroupINTEL\0" // IR(51994, 29)
  "CrossWorkgroupCastToPtrALTERA\0" // IR(52023, 30)
  "CrossWorkgroupCastToPtrINTEL\0" // IR(52053, 29)
  "ReadPipeBlockingALTERA\0" // IR(52082, 23)
  "ReadPipeBlockingINTEL\0" // IR(52105, 22)
  "WritePipeBlockingALTERA\0" // IR(52127, 24)
  "WritePipeBlockingINTEL\0" // IR(52151, 23)
  "RayQueryGetRayTMinKHR\0" // IR(52174, 22)
  "RayQueryGetRayFlagsKHR\0" // IR(52196, 23)
  "RayQueryGetIntersectionTKHR\0" // IR(52219, 28)
  "RayQueryGetIntersectionInstanceCustomIndexKHR\0" // IR(52247, 46)
  "RayQueryGetIntersectionInstanceIdKHR\0" // IR(52293, 37)
  "RayQueryGetIntersectionInstanceShaderBindingTableRecordOffsetKHR\0" // IR(52330, 65)
  "RayQueryGetIntersectionGeometryIndexKHR\0" // IR(52395, 40)
  "RayQueryGetIntersectionPrimitiveIndexKHR\0" // IR(52435, 41)
  "RayQueryGetIntersectionBarycentricsKHR\0" // IR(52476, 39)
  "RayQueryGetIntersectionFrontFaceKHR\0" // IR(52515, 36)
  "RayQueryGetIntersectionCandidateAABBOpaqueKHR\0" // IR(52551, 46)
  "RayQueryGetIntersectionObjectRayDirectionKHR\0" // IR(52597, 45)
  "RayQueryGetIntersectionObjectRayOriginKHR\0" // IR(52642, 42)
  "RayQueryGetWorldRayDirectionKHR\0" // IR(52684, 32)
  "RayQueryGetWorldRayOriginKHR\0" // IR(52716, 29)
  "RayQueryGetIntersectionObjectToWorldKHR\0" // IR(52745, 40)
  "RayQueryGetIntersectionWorldToObjectKHR\0" // IR(52785, 40)
  "AtomicFAddEXT\0" // IR(52825, 14)
  "TypeBufferSurfaceINTEL\0" // IR(52839, 23)
  "TypeStructContinuedINTEL\0" // IR(52862, 25)
  "ConstantCompositeContinuedINTEL\0" // IR(52887, 32)
  "SpecConstantCompositeContinuedINTEL\0" // IR(52919, 36)
  "CompositeConstructContinuedINTEL\0" // IR(52955, 33)
  "ConvertFToBF16INTEL\0" // IR(52988, 20)
  "ConvertBF16ToFINTEL\0" // IR(53008, 20)
  "ControlBarrierArriveEXT\0" // IR(53028, 24)
  "ControlBarrierArriveINTEL\0" // IR(53052, 26)
  "ControlBarrierWaitEXT\0" // IR(53078, 22)
  "ControlBarrierWaitINTEL\0" // IR(53100, 24)
  "TaskSequenceCreateALTERA\0" // IR(53124, 25)
  "TaskSequenceCreateINTEL\0" // IR(53149, 24)
  "TaskSequenceAsyncALTERA\0" // IR(53173, 24)
  "TaskSequenceAsyncINTEL\0" // IR(53197, 23)
  "TaskSequenceGetALTERA\0" // IR(53220, 22)
  "TaskSequenceGetINTEL\0" // IR(53242, 21)
  "TaskSequenceReleaseALTERA\0" // IR(53263, 26)
  "TaskSequenceReleaseINTEL\0" // IR(53289, 25)
  "TypeTaskSequenceALTERA\0" // IR(53314, 23)
  "TypeTaskSequenceINTEL\0" // IR(53337, 22)
  "StochasticRoundFToFINTEL\0" // IR(53359, 25)
  "ClampStochasticRoundFToSINTEL\0" // IR(53384, 30)
  "SubgroupBlockPrefetchINTEL\0" // IR(53414, 27)
  "Subgroup2DBlockLoadINTEL\0" // IR(53441, 25)
  "Subgroup2DBlockLoadTransformINTEL\0" // IR(53466, 34)
  "Subgroup2DBlockLoadTransposeINTEL\0" // IR(53500, 34)
  "Subgroup2DBlockPrefetchINTEL\0" // IR(53534, 29)
  "Subgroup2DBlockStoreINTEL\0" // IR(53563, 26)
  "SPV_OPERAND_TYPE_OPTIONAL_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS\0" // IR(53589, 62)
  "BitwiseFunctionINTEL\0" // IR(53651, 21)
  "ConditionalExtensionINTEL\0" // IR(53672, 26)
  "ConditionalEntryPointINTEL\0" // IR(53698, 27)
  "ConditionalCapabilityINTEL\0" // IR(53725, 27)
  "SpecConstantTargetINTEL\0" // IR(53752, 24)
  "SpecConstantArchitectureINTEL\0" // IR(53776, 30)
  "SPV_OPERAND_TYPE_VARIABLE_CAPABILITY\0" // IR(53806, 37)
  "SpecConstantCapabilitiesINTEL\0" // IR(53843, 30)
  "ConditionalCopyObjectINTEL\0" // IR(53873, 27)
  "PredicatedLoadINTEL\0" // IR(53900, 20)
  "PredicatedStoreINTEL\0" // IR(53920, 21)
  "GroupIMulKHR\0" // IR(53941, 13)
  "GroupFMulKHR\0" // IR(53954, 13)
  "GroupBitwiseAndKHR\0" // IR(53967, 19)
  "GroupBitwiseOrKHR\0" // IR(53986, 18)
  "GroupBitwiseXorKHR\0" // IR(54004, 19)
  "GroupLogicalAndKHR\0" // IR(54023, 19)
  "GroupLogicalOrKHR\0" // IR(54042, 18)
  "GroupLogicalXorKHR\0" // IR(54060, 19)
  "ClampConvertFToSINTEL\0" // IR(54079, 22)
  "RoundFToTF32INTEL\0" // IR(54101, 18)
  "MaskedGatherINTEL\0" // IR(54119, 18)
  "MaskedScatterINTEL\0" // IR(54137, 19)
  "ConvertHandleToImageINTEL\0" // IR(54156, 26)
  "ConvertHandleToSamplerINTEL\0" // IR(54182, 28)
  "ConvertHandleToSampledImageINTEL\0" // IR(54210, 33)
  "FDot2MixAcc32VALVE\0" // IR(54243, 19)
  "FDot2MixAcc16VALVE\0" // IR(54262, 19)
  "FDot4MixAcc32VALVE\0" // IR(54281, 19)
  "CALL\0" // IR(54300, 5)
  "MIN_SAD\0" // IR(54305, 8)
  "MIN_SAD_COST\0" // IR(54313, 13)
  "RAW_SAD\0" // IR(54326, 8)
  "DebugInfoNone\0" // IR(54334, 14)
  "DebugCompilationUnit\0" // IR(54348, 21)
  "SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING\0" // IR(54369, 52)
  "DebugTypeBasic\0" // IR(54421, 15)
  "SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS\0" // IR(54436, 34)
  "DebugTypePointer\0" // IR(54470, 17)
  "SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER\0" // IR(54487, 38)
  "DebugTypeQualifier\0" // IR(54525, 19)
  "DebugTypeArray\0" // IR(54544, 15)
  "DebugTypeVector\0" // IR(54559, 16)
  "DebugTypedef\0" // IR(54575, 13)
  "DebugTypeFunction\0" // IR(54588, 18)
  "DebugTypeEnum\0" // IR(54606, 14)
  "SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE\0" // IR(54620, 38)
  "DebugTypeComposite\0" // IR(54658, 19)
  "DebugTypeMember\0" // IR(54677, 16)
  "DebugTypeInheritance\0" // IR(54693, 21)
  "DebugTypePtrToMember\0" // IR(54714, 21)
  "DebugTypeTemplate\0" // IR(54735, 18)
  "DebugTypeTemplateParameter\0" // IR(54753, 27)
  "DebugTypeTemplateTemplateParameter\0" // IR(54780, 35)
  "DebugTypeTemplateParameterPack\0" // IR(54815, 31)
  "DebugGlobalVariable\0" // IR(54846, 20)
  "DebugFunctionDeclaration\0" // IR(54866, 25)
  "DebugFunction\0" // IR(54891, 14)
  "DebugLexicalBlock\0" // IR(54905, 18)
  "DebugLexicalBlockDiscriminator\0" // IR(54923, 31)
  "DebugScope\0" // IR(54954, 11)
  "DebugNoScope\0" // IR(54965, 13)
  "DebugInlinedAt\0" // IR(54978, 15)
  "SPV_OPERAND_TYPE_OPTIONAL_LITERAL_INTEGER\0" // IR(54993, 42)
  "DebugLocalVariable\0" // IR(55035, 19)
  "DebugInlinedVariable\0" // IR(55054, 21)
  "DebugDeclare\0" // IR(55075, 13)
  "DebugValue\0" // IR(55088, 11)
  "SPV_OPERAND_TYPE_DEBUG_OPERATION\0" // IR(55099, 33)
  "DebugOperation\0" // IR(55132, 15)
  "DebugExpression\0" // IR(55147, 16)
  "DebugMacroDef\0" // IR(55163, 14)
  "DebugMacroUndef\0" // IR(55177, 16)
  "Round\0" // IR(55193, 6)
  "RoundEven\0" // IR(55199, 10)
  "Trunc\0" // IR(55209, 6)
  "FAbs\0" // IR(55215, 5)
  "SAbs\0" // IR(55220, 5)
  "FSign\0" // IR(55225, 6)
  "SSign\0" // IR(55231, 6)
  "Floor\0" // IR(55237, 6)
  "Ceil\0" // IR(55243, 5)
  "Fract\0" // IR(55248, 6)
  "Radians\0" // IR(55254, 8)
  "Degrees\0" // IR(55262, 8)
  "Sin\0" // IR(55270, 4)
  "Cos\0" // IR(55274, 4)
  "Tan\0" // IR(55278, 4)
  "Asin\0" // IR(55282, 5)
  "Acos\0" // IR(55287, 5)
  "Atan\0" // IR(55292, 5)
  "Sinh\0" // IR(55297, 5)
  "Cosh\0" // IR(55302, 5)
  "Tanh\0" // IR(55307, 5)
  "Asinh\0" // IR(55312, 6)
  "Acosh\0" // IR(55318, 6)
  "Atanh\0" // IR(55324, 6)
  "Atan2\0" // IR(55330, 6)
  "Pow\0" // IR(55336, 4)
  "Exp\0" // IR(55340, 4)
  "Log\0" // IR(55344, 4)
  "Exp2\0" // IR(55348, 5)
  "Log2\0" // IR(55353, 5)
  "Sqrt\0" // IR(55358, 5)
  "InverseSqrt\0" // IR(55363, 12)
  "Determinant\0" // IR(55375, 12)
  "MatrixInverse\0" // IR(55387, 14)
  "Modf\0" // IR(55401, 5)
  "ModfStruct\0" // IR(55406, 11)
  "FMin\0" // IR(55417, 5)
  "UMin\0" // IR(55422, 5)
  "SMin\0" // IR(55427, 5)
  "FMax\0" // IR(55432, 5)
  "UMax\0" // IR(55437, 5)
  "SMax\0" // IR(55442, 5)
  "FClamp\0" // IR(55447, 7)
  "UClamp\0" // IR(55454, 7)
  "SClamp\0" // IR(55461, 7)
  "FMix\0" // IR(55468, 5)
  "IMix\0" // IR(55473, 5)
  "Step\0" // IR(55478, 5)
  "SmoothStep\0" // IR(55483, 11)
  "Fma\0" // IR(55494, 4)
  "Frexp\0" // IR(55498, 6)
  "FrexpStruct\0" // IR(55504, 12)
  "Ldexp\0" // IR(55516, 6)
  "PackSnorm4x8\0" // IR(55522, 13)
  "PackUnorm4x8\0" // IR(55535, 13)
  "PackSnorm2x16\0" // IR(55548, 14)
  "PackUnorm2x16\0" // IR(55562, 14)
  "PackHalf2x16\0" // IR(55576, 13)
  "PackDouble2x32\0" // IR(55589, 15)
  "UnpackSnorm2x16\0" // IR(55604, 16)
  "UnpackUnorm2x16\0" // IR(55620, 16)
  "UnpackHalf2x16\0" // IR(55636, 15)
  "UnpackSnorm4x8\0" // IR(55651, 15)
  "UnpackUnorm4x8\0" // IR(55666, 15)
  "UnpackDouble2x32\0" // IR(55681, 17)
  "Length\0" // IR(55698, 7)
  "Distance\0" // IR(55705, 9)
  "Cross\0" // IR(55714, 6)
  "Normalize\0" // IR(55720, 10)
  "FaceForward\0" // IR(55730, 12)
  "Reflect\0" // IR(55742, 8)
  "Refract\0" // IR(55750, 8)
  "FindILsb\0" // IR(55758, 9)
  "FindSMsb\0" // IR(55767, 9)
  "FindUMsb\0" // IR(55776, 9)
  "InterpolateAtCentroid\0" // IR(55785, 22)
  "InterpolateAtSample\0" // IR(55807, 20)
  "InterpolateAtOffset\0" // IR(55827, 20)
  "NMin\0" // IR(55847, 5)
  "NMax\0" // IR(55852, 5)
  "NClamp\0" // IR(55857, 7)
  "ArgumentInfo\0" // IR(55864, 13)
  "ArgumentStorageBuffer\0" // IR(55877, 22)
  "ArgumentUniform\0" // IR(55899, 16)
  "ArgumentPodStorageBuffer\0" // IR(55915, 25)
  "ArgumentPodUniform\0" // IR(55940, 19)
  "ArgumentPodPushConstant\0" // IR(55959, 24)
  "ArgumentSampledImage\0" // IR(55983, 21)
  "ArgumentStorageImage\0" // IR(56004, 21)
  "ArgumentSampler\0" // IR(56025, 16)
  "ArgumentWorkgroup\0" // IR(56041, 18)
  "SpecConstantWorkgroupSize\0" // IR(56059, 26)
  "SpecConstantGlobalOffset\0" // IR(56085, 25)
  "SpecConstantWorkDim\0" // IR(56110, 20)
  "PushConstantGlobalOffset\0" // IR(56130, 25)
  "PushConstantEnqueuedLocalSize\0" // IR(56155, 30)
  "PushConstantGlobalSize\0" // IR(56185, 23)
  "PushConstantRegionOffset\0" // IR(56208, 25)
  "PushConstantNumWorkgroups\0" // IR(56233, 26)
  "PushConstantRegionGroupOffset\0" // IR(56259, 30)
  "ConstantDataStorageBuffer\0" // IR(56289, 26)
  "ConstantDataUniform\0" // IR(56315, 20)
  "PropertyRequiredWorkgroupSize\0" // IR(56335, 30)
  "SpecConstantSubgroupMaxSize\0" // IR(56365, 28)
  "ArgumentPointerPushConstant\0" // IR(56393, 28)
  "ArgumentPointerUniform\0" // IR(56421, 23)
  "ProgramScopeVariablesStorageBuffer\0" // IR(56444, 35)
  "ProgramScopeVariablePointerRelocation\0" // IR(56479, 38)
  "ImageArgumentInfoChannelOrderPushConstant\0" // IR(56517, 42)
  "ImageArgumentInfoChannelDataTypePushConstant\0" // IR(56559, 45)
  "ImageArgumentInfoChannelOrderUniform\0" // IR(56604, 37)
  "ImageArgumentInfoChannelDataTypeUniform\0" // IR(56641, 40)
  "ArgumentStorageTexelBuffer\0" // IR(56681, 27)
  "ArgumentUniformTexelBuffer\0" // IR(56708, 27)
  "ConstantDataPointerPushConstant\0" // IR(56735, 32)
  "ProgramScopeVariablePointerPushConstant\0" // IR(56767, 40)
  "PrintfInfo\0" // IR(56807, 11)
  "PrintfBufferStorageBuffer\0" // IR(56818, 26)
  "PrintfBufferPointerPushConstant\0" // IR(56844, 32)
  "NormalizedSamplerMaskPushConstant\0" // IR(56876, 34)
  "WorkgroupVariableSize\0" // IR(56910, 22)
  "DebugPrintf\0" // IR(56932, 12)
  "DebugGraph\0" // IR(56944, 11)
  "DebugTensor\0" // IR(56955, 12)
  "DebugImportedEntity\0" // IR(56967, 20)
  "DebugSource\0" // IR(56987, 12)
  "DebugFunctionDefinition\0" // IR(56999, 24)
  "DebugSourceContinued\0" // IR(57023, 21)
  "DebugLine\0" // IR(57044, 10)
  "DebugNoLine\0" // IR(57054, 12)
  "DebugBuildIdentifier\0" // IR(57066, 21)
  "DebugStoragePath\0" // IR(57087, 17)
  "DebugEntryPoint\0" // IR(57104, 16)
  "DebugTypeMatrix\0" // IR(57120, 16)
  "DebugTypeVectorIdEXT\0" // IR(57136, 21)
  "DebugTypeCooperativeMatrixKHR\0" // IR(57157, 30)
  "Configuration\0" // IR(57187, 14)
  "StartCounter\0" // IR(57201, 13)
  "StopCounter\0" // IR(57214, 12)
  "PushConstants\0" // IR(57226, 14)
  "SpecializationMapEntry\0" // IR(57240, 23)
  "DescriptorSetBuffer\0" // IR(57263, 20)
  "DescriptorSetImage\0" // IR(57283, 19)
  "DescriptorSetSampler\0" // IR(57302, 21)
  "SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING\0" // IR(57323, 63)
  "SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS\0" // IR(57386, 45)
  "SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER\0" // IR(57431, 49)
  "SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE\0" // IR(57480, 49)
  "SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION\0" // IR(57529, 44)
  "SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY\0" // IR(57573, 50)
  "DebugModuleINTEL\0" // IR(57623, 17)
  "acos\0" // IR(57640, 5)
  "acosh\0" // IR(57645, 6)
  "acospi\0" // IR(57651, 7)
  "asin\0" // IR(57658, 5)
  "asinh\0" // IR(57663, 6)
  "asinpi\0" // IR(57669, 7)
  "atan\0" // IR(57676, 5)
  "atan2\0" // IR(57681, 6)
  "atanh\0" // IR(57687, 6)
  "atanpi\0" // IR(57693, 7)
  "atan2pi\0" // IR(57700, 8)
  "cbrt\0" // IR(57708, 5)
  "ceil\0" // IR(57713, 5)
  "copysign\0" // IR(57718, 9)
  "cos\0" // IR(57727, 4)
  "cosh\0" // IR(57731, 5)
  "cospi\0" // IR(57736, 6)
  "erfc\0" // IR(57742, 5)
  "erf\0" // IR(57747, 4)
  "exp\0" // IR(57751, 4)
  "exp2\0" // IR(57755, 5)
  "exp10\0" // IR(57760, 6)
  "expm1\0" // IR(57766, 6)
  "fabs\0" // IR(57772, 5)
  "fdim\0" // IR(57777, 5)
  "floor\0" // IR(57782, 6)
  "fma\0" // IR(57788, 4)
  "fmax\0" // IR(57792, 5)
  "fmin\0" // IR(57797, 5)
  "fmod\0" // IR(57802, 5)
  "fract\0" // IR(57807, 6)
  "frexp\0" // IR(57813, 6)
  "hypot\0" // IR(57819, 6)
  "ilogb\0" // IR(57825, 6)
  "ldexp\0" // IR(57831, 6)
  "lgamma\0" // IR(57837, 7)
  "lgamma_r\0" // IR(57844, 9)
  "log\0" // IR(57853, 4)
  "log2\0" // IR(57857, 5)
  "log10\0" // IR(57862, 6)
  "log1p\0" // IR(57868, 6)
  "logb\0" // IR(57874, 5)
  "mad\0" // IR(57879, 4)
  "maxmag\0" // IR(57883, 7)
  "minmag\0" // IR(57890, 7)
  "modf\0" // IR(57897, 5)
  "nan\0" // IR(57902, 4)
  "nextafter\0" // IR(57906, 10)
  "pow\0" // IR(57916, 4)
  "pown\0" // IR(57920, 5)
  "powr\0" // IR(57925, 5)
  "remainder\0" // IR(57930, 10)
  "remquo\0" // IR(57940, 7)
  "rint\0" // IR(57947, 5)
  "rootn\0" // IR(57952, 6)
  "round\0" // IR(57958, 6)
  "rsqrt\0" // IR(57964, 6)
  "sin\0" // IR(57970, 4)
  "sincos\0" // IR(57974, 7)
  "sinh\0" // IR(57981, 5)
  "sinpi\0" // IR(57986, 6)
  "sqrt\0" // IR(57992, 5)
  "tan\0" // IR(57997, 4)
  "tanh\0" // IR(58001, 5)
  "tanpi\0" // IR(58006, 6)
  "tgamma\0" // IR(58012, 7)
  "trunc\0" // IR(58019, 6)
  "half_cos\0" // IR(58025, 9)
  "half_divide\0" // IR(58034, 12)
  "half_exp\0" // IR(58046, 9)
  "half_exp2\0" // IR(58055, 10)
  "half_exp10\0" // IR(58065, 11)
  "half_log\0" // IR(58076, 9)
  "half_log2\0" // IR(58085, 10)
  "half_log10\0" // IR(58095, 11)
  "half_powr\0" // IR(58106, 10)
  "half_recip\0" // IR(58116, 11)
  "half_rsqrt\0" // IR(58127, 11)
  "half_sin\0" // IR(58138, 9)
  "half_sqrt\0" // IR(58147, 10)
  "half_tan\0" // IR(58157, 9)
  "native_cos\0" // IR(58166, 11)
  "native_divide\0" // IR(58177, 14)
  "native_exp\0" // IR(58191, 11)
  "native_exp2\0" // IR(58202, 12)
  "native_exp10\0" // IR(58214, 13)
  "native_log\0" // IR(58227, 11)
  "native_log2\0" // IR(58238, 12)
  "native_log10\0" // IR(58250, 13)
  "native_powr\0" // IR(58263, 12)
  "native_recip\0" // IR(58275, 13)
  "native_rsqrt\0" // IR(58288, 13)
  "native_sin\0" // IR(58301, 11)
  "native_sqrt\0" // IR(58312, 12)
  "native_tan\0" // IR(58324, 11)
  "fclamp\0" // IR(58335, 7)
  "degrees\0" // IR(58342, 8)
  "fmax_common\0" // IR(58350, 12)
  "fmin_common\0" // IR(58362, 12)
  "mix\0" // IR(58374, 4)
  "radians\0" // IR(58378, 8)
  "step\0" // IR(58386, 5)
  "smoothstep\0" // IR(58391, 11)
  "sign\0" // IR(58402, 5)
  "cross\0" // IR(58407, 6)
  "distance\0" // IR(58413, 9)
  "length\0" // IR(58422, 7)
  "normalize\0" // IR(58429, 10)
  "fast_distance\0" // IR(58439, 14)
  "fast_length\0" // IR(58453, 12)
  "fast_normalize\0" // IR(58465, 15)
  "s_abs\0" // IR(58480, 6)
  "s_abs_diff\0" // IR(58486, 11)
  "s_add_sat\0" // IR(58497, 10)
  "u_add_sat\0" // IR(58507, 10)
  "s_hadd\0" // IR(58517, 7)
  "u_hadd\0" // IR(58524, 7)
  "s_rhadd\0" // IR(58531, 8)
  "u_rhadd\0" // IR(58539, 8)
  "s_clamp\0" // IR(58547, 8)
  "u_clamp\0" // IR(58555, 8)
  "clz\0" // IR(58563, 4)
  "ctz\0" // IR(58567, 4)
  "s_mad_hi\0" // IR(58571, 9)
  "u_mad_sat\0" // IR(58580, 10)
  "s_mad_sat\0" // IR(58590, 10)
  "s_max\0" // IR(58600, 6)
  "u_max\0" // IR(58606, 6)
  "s_min\0" // IR(58612, 6)
  "u_min\0" // IR(58618, 6)
  "s_mul_hi\0" // IR(58624, 9)
  "rotate\0" // IR(58633, 7)
  "s_sub_sat\0" // IR(58640, 10)
  "u_sub_sat\0" // IR(58650, 10)
  "u_upsample\0" // IR(58660, 11)
  "s_upsample\0" // IR(58671, 11)
  "popcount\0" // IR(58682, 9)
  "s_mad24\0" // IR(58691, 8)
  "u_mad24\0" // IR(58699, 8)
  "s_mul24\0" // IR(58707, 8)
  "u_mul24\0" // IR(58715, 8)
  "vloadn\0" // IR(58723, 7)
  "vstoren\0" // IR(58730, 8)
  "vload_half\0" // IR(58738, 11)
  "vload_halfn\0" // IR(58749, 12)
  "vstore_half\0" // IR(58761, 12)
  "vstore_half_r\0" // IR(58773, 14)
  "vstore_halfn\0" // IR(58787, 13)
  "vstore_halfn_r\0" // IR(58800, 15)
  "vloada_halfn\0" // IR(58815, 13)
  "vstorea_halfn\0" // IR(58828, 14)
  "vstorea_halfn_r\0" // IR(58842, 16)
  "shuffle\0" // IR(58858, 8)
  "shuffle2\0" // IR(58866, 9)
  "printf\0" // IR(58875, 7)
  "prefetch\0" // IR(58882, 9)
  "bitselect\0" // IR(58891, 10)
  "select\0" // IR(58901, 7)
  "u_abs\0" // IR(58908, 6)
  "u_abs_diff\0" // IR(58914, 11)
  "u_mul_hi\0" // IR(58925, 9)
  "u_mad_hi\0" // IR(58934, 9)
  "CubeFaceIndexAMD\0" // IR(58943, 17)
  "CubeFaceCoordAMD\0" // IR(58960, 17)
  "TimeAMD\0" // IR(58977, 8)
  "SwizzleInvocationsAMD\0" // IR(58985, 22)
  "SwizzleInvocationsMaskedAMD\0" // IR(59007, 28)
  "WriteInvocationAMD\0" // IR(59035, 19)
  "MbcntAMD\0" // IR(59054, 9)
  "InterpolateAtVertexAMD\0" // IR(59063, 23)
  "FMin3AMD\0" // IR(59086, 9)
  "UMin3AMD\0" // IR(59095, 9)
  "SMin3AMD\0" // IR(59104, 9)
  "FMax3AMD\0" // IR(59113, 9)
  "UMax3AMD\0" // IR(59122, 9)
  "SMax3AMD\0" // IR(59131, 9)
  "FMid3AMD\0" // IR(59140, 9)
  "UMid3AMD\0" // IR(59149, 9)
  "SMid3AMD\0" // IR(59158, 9)
  "ARGMAX\0" // IR(59167, 7)
  "AVG_POOL2D\0" // IR(59174, 11)
  "CONV2D\0" // IR(59185, 7)
  "CONV3D\0" // IR(59192, 7)
  "DEPTHWISE_CONV2D\0" // IR(59199, 17)
  "FFT2D\0" // IR(59216, 6)
  "MATMUL\0" // IR(59222, 7)
  "MAX_POOL2D\0" // IR(59229, 11)
  "RFFT2D\0" // IR(59240, 7)
  "TRANSPOSE_CONV2D\0" // IR(59247, 17)
  "CLAMP\0" // IR(59264, 6)
  "ERF\0" // IR(59270, 4)
  "SIGMOID\0" // IR(59274, 8)
  "TANH\0" // IR(59282, 5)
  "ADD\0" // IR(59287, 4)
  "ARITHMETIC_RIGHT_SHIFT\0" // IR(59291, 23)
  "BITWISE_AND\0" // IR(59314, 12)
  "BITWISE_OR\0" // IR(59326, 11)
  "BITWISE_XOR\0" // IR(59337, 12)
  "INTDIV\0" // IR(59349, 7)
  "LOGICAL_AND\0" // IR(59356, 12)
  "LOGICAL_LEFT_SHIFT\0" // IR(59368, 19)
  "LOGICAL_RIGHT_SHIFT\0" // IR(59387, 20)
  "LOGICAL_OR\0" // IR(59407, 11)
  "LOGICAL_XOR\0" // IR(59418, 12)
  "MAXIMUM\0" // IR(59430, 8)
  "MINIMUM\0" // IR(59438, 8)
  "MUL\0" // IR(59446, 4)
  "POW\0" // IR(59450, 4)
  "SUB\0" // IR(59454, 4)
  "TABLE\0" // IR(59458, 6)
  "ABS\0" // IR(59464, 4)
  "BITWISE_NOT\0" // IR(59468, 12)
  "CEIL\0" // IR(59480, 5)
  "CLZ\0" // IR(59485, 4)
  "COS\0" // IR(59489, 4)
  "EXP\0" // IR(59493, 4)
  "FLOOR\0" // IR(59497, 6)
  "LOG\0" // IR(59503, 4)
  "LOGICAL_NOT\0" // IR(59507, 12)
  "NEGATE\0" // IR(59519, 7)
  "RECIPROCAL\0" // IR(59526, 11)
  "RSQRT\0" // IR(59537, 6)
  "SIN\0" // IR(59543, 4)
  "SELECT\0" // IR(59547, 7)
  "EQUAL\0" // IR(59554, 6)
  "GREATER\0" // IR(59560, 8)
  "GREATER_EQUAL\0" // IR(59568, 14)
  "REDUCE_ALL\0" // IR(59582, 11)
  "REDUCE_ANY\0" // IR(59593, 11)
  "REDUCE_MAX\0" // IR(59604, 11)
  "REDUCE_MIN\0" // IR(59615, 11)
  "REDUCE_PRODUCT\0" // IR(59626, 15)
  "REDUCE_SUM\0" // IR(59641, 11)
  "CONCAT\0" // IR(59652, 7)
  "PAD\0" // IR(59659, 4)
  "RESHAPE\0" // IR(59663, 8)
  "REVERSE\0" // IR(59671, 8)
  "SLICE\0" // IR(59679, 6)
  "TILE\0" // IR(59685, 5)
  "TRANSPOSE\0" // IR(59690, 10)
  "GATHER\0" // IR(59700, 7)
  "SCATTER\0" // IR(59707, 8)
  "RESIZE\0" // IR(59715, 7)
  "CAST\0" // IR(59722, 5)
  "RESCALE\0" // IR(59727, 8)
;

// Array of IndexRanges, where each represents a string by referencing
// the kStrings table.
// This array contains all sequences of alias strings used in the grammar.
// This table is referenced by an IndexRange elsewhere, i.e. by the 'aliases'
// field of an instruction or operand description.
static const IndexRange kAliasSpans[] = {
  IR(6418, 27), // 0 PhysicalStorageBuffer64EXT
  IR(7329, 18), // 1 SubgroupEqMaskKHR
  IR(7384, 18), // 2 SubgroupGeMaskKHR
  IR(7417, 18), // 3 SubgroupGtMaskKHR
  IR(7450, 18), // 4 SubgroupLeMaskKHR
  IR(7483, 18), // 5 SubgroupLtMaskKHR
  IR(8457, 12), // 6 BaryCoordNV
  IR(8512, 19), // 7 BaryCoordNoPerspNV
  IR(8543, 15), // 8 FragmentSizeNV
  IR(8600, 22), // 9 InvocationsPerPixelNV
  IR(8728, 11), // 10 LaunchIdNV
  IR(8753, 13), // 11 LaunchSizeNV
  IR(8784, 17), // 12 WorldRayOriginNV
  IR(8822, 20), // 13 WorldRayDirectionNV
  IR(8861, 18), // 14 ObjectRayOriginNV
  IR(8901, 21), // 15 ObjectRayDirectionNV
  IR(8933, 10), // 16 RayTminNV
  IR(8954, 10), // 17 RayTmaxNV
  IR(8987, 22), // 18 InstanceCustomIndexNV
  IR(9026, 16), // 19 ObjectToWorldNV
  IR(9059, 16), // 20 WorldToObjectNV
  IR(9093, 10), // 21 HitKindNV
  IR(9324, 19), // 22 IncomingRayFlagsNV
  IR(9763, 24), // 23 DeviceBarrierValidINTEL
  IR(11246, 28), // 24 StorageUniformBufferBlock16
  IR(11309, 17), // 25 StorageUniform16
  IR(12360, 27), // 26 ShaderViewportIndexLayerNV
  IR(12404, 22), // 27 FragmentBarycentricNV
  IR(12457, 30), // 28 ComputeDerivativeGroupQuadsNV
  IR(12487, 14), // 29 ShadingRateNV
  IR(12531, 29), // 30 GroupNonUniformPartitionedNV
  IR(12577, 20), // 31 ShaderNonUniformEXT
  IR(12620, 26), // 32 RuntimeDescriptorArrayEXT
  IR(12682, 39), // 33 InputAttachmentArrayDynamicIndexingEXT
  IR(12760, 42), // 34 UniformTexelBufferArrayDynamicIndexingEXT
  IR(12841, 42), // 35 StorageTexelBufferArrayDynamicIndexingEXT
  IR(12920, 40), // 36 UniformBufferArrayNonUniformIndexingEXT
  IR(12996, 39), // 37 SampledImageArrayNonUniformIndexingEXT
  IR(13072, 40), // 38 StorageBufferArrayNonUniformIndexingEXT
  IR(13148, 39), // 39 StorageImageArrayNonUniformIndexingEXT
  IR(13226, 42), // 40 InputAttachmentArrayNonUniformIndexingEXT
  IR(13310, 45), // 41 UniformTexelBufferArrayNonUniformIndexingEXT
  IR(13397, 45), // 42 StorageTexelBufferArrayNonUniformIndexingEXT
  IR(13460, 21), // 43 VulkanMemoryModelKHR
  IR(13510, 32), // 44 VulkanMemoryModelDeviceScopeKHR
  IR(13542, 34), // 45 PhysicalStorageBufferAddressesEXT
  IR(13608, 31), // 46 ComputeDerivativeGroupLinearNV
  IR(13812, 28), // 47 DemoteToHelperInvocationEXT
  IR(13892, 29), // 48 RayTracingOpacityMicromapEXT
  IR(14197, 30), // 49 CooperativeMatrixReductionsNV
  IR(14299, 40), // 50 CooperativeMatrixPerElementOperationsNV
  IR(15052, 26), // 51 FPGAMemoryAttributesINTEL
  IR(15131, 32), // 52 ArbitraryPrecisionIntegersINTEL
  IR(15201, 37), // 53 ArbitraryPrecisionFloatingPointINTEL
  IR(15291, 22), // 54 FPGALoopControlsINTEL
  IR(15386, 24), // 55 FPGAMemoryAccessesINTEL
  IR(15438, 27), // 56 FPGAClusterAttributesINTEL
  IR(15480, 14), // 57 LoopFuseINTEL
  IR(15515, 20), // 58 FPGADSPControlINTEL
  IR(15602, 40), // 59 FPGAInvocationPipeliningAttributesINTEL
  IR(15667, 24), // 60 FPGABufferLocationINTEL
  IR(15726, 34), // 61 ArbitraryPrecisionFixedPointINTEL
  IR(15784, 23), // 62 USMStorageClassesINTEL
  IR(15837, 29), // 63 RuntimeAlignedAttributeINTEL
  IR(15880, 13), // 64 IOPipesINTEL
  IR(15913, 19), // 65 BlockingPipesINTEL
  IR(15946, 13), // 66 FPGARegINTEL
  IR(15978, 22), // 67 DotProductInputAllKHR
  IR(16022, 25), // 68 DotProductInput4x8BitKHR
  IR(16075, 31), // 69 DotProductInput4x8BitPackedKHR
  IR(16117, 14), // 70 DotProductKHR
  IR(16331, 13), // 71 OptNoneINTEL
  IR(16425, 18), // 72 SplitBarrierINTEL
  IR(16492, 29), // 73 FPGAClusterAttributesV2INTEL
  IR(16568, 18), // 74 TaskSequenceINTEL
  IR(16627, 24), // 75 FPGALatencyControlINTEL
  IR(16680, 28), // 76 FPGAArgumentInterfacesINTEL
  IR(16774, 35), // 77 GlobalVariableFPGADecorationsINTEL
  IR(20096, 15), // 78 PerPrimitiveNV
  IR(20144, 12), // 79 PerVertexNV
  IR(20167, 14), // 80 NonUniformEXT
  IR(20197, 19), // 81 RestrictPointerEXT
  IR(20231, 18), // 82 AliasedPointerEXT
  IR(20624, 24), // 83 HlslCounterBufferGOOGLE
  IR(20661, 19), // 84 HlslSemanticGOOGLE
  IR(20791, 14), // 85 RegisterINTEL
  IR(20818, 12), // 86 MemoryINTEL
  IR(20845, 14), // 87 NumbanksINTEL
  IR(20875, 15), // 88 BankwidthINTEL
  IR(20913, 22), // 89 MaxPrivateCopiesINTEL
  IR(20952, 16), // 90 SinglepumpINTEL
  IR(20985, 16), // 91 DoublepumpINTEL
  IR(21021, 19), // 92 MaxReplicatesINTEL
  IR(21061, 20), // 93 SimpleDualPortINTEL
  IR(21093, 11), // 94 MergeINTEL
  IR(21161, 14), // 95 BankBitsINTEL
  IR(21196, 20), // 96 ForcePow2DepthINTEL
  IR(21233, 16), // 97 StridesizeINTEL
  IR(21264, 14), // 98 WordsizeINTEL
  IR(21297, 18), // 99 TrueDualPortINTEL
  IR(21335, 19), // 100 BurstCoalesceINTEL
  IR(21370, 15), // 101 CacheSizeINTEL
  IR(21414, 28), // 102 DontStaticallyCoalesceINTEL
  IR(21457, 14), // 103 PrefetchINTEL
  IR(21489, 17), // 104 StallEnableINTEL
  IR(21532, 25), // 105 FuseLoopsInFunctionINTEL
  IR(21577, 19), // 106 MathOpDSPModeINTEL
  IR(21650, 24), // 107 InitiationIntervalINTEL
  IR(21695, 20), // 108 MaxConcurrencyINTEL
  IR(21736, 20), // 109 PipelineEnableINTEL
  IR(21777, 20), // 110 BufferLocationINTEL
  IR(21817, 19), // 111 IOPipeStorageINTEL
  IR(21995, 15), // 112 StallFreeINTEL
  IR(22093, 25), // 113 LatencyControlLabelINTEL
  IR(22149, 30), // 114 LatencyControlConstraintINTEL
  IR(22207, 27), // 115 ConduitKernelArgumentINTEL
  IR(22266, 31), // 116 RegisterMapKernelArgumentINTEL
  IR(22331, 33), // 117 MMHostInterfaceAddressWidthINTEL
  IR(22395, 30), // 118 MMHostInterfaceDataWidthINTEL
  IR(22454, 28), // 119 MMHostInterfaceLatencyINTEL
  IR(22551, 34), // 120 MMHostInterfaceReadWriteModeINTEL
  IR(22615, 29), // 121 MMHostInterfaceMaxBurstINTEL
  IR(22677, 32), // 122 MMHostInterfaceWaitRequestINTEL
  IR(22736, 26), // 123 StableKernelArgumentINTEL
  IR(22879, 14), // 124 InitModeINTEL
  IR(22922, 28), // 125 ImplementInRegisterMapINTEL
  IR(24318, 14), // 126 OutputLinesNV
  IR(24352, 19), // 127 OutputPrimitivesNV
  IR(24395, 23), // 128 DerivativeGroupQuadsNV
  IR(24443, 24), // 129 DerivativeGroupLinearNV
  IR(24486, 18), // 130 OutputTrianglesNV
  IR(25255, 16), // 131 RayGenerationNV
  IR(25287, 15), // 132 IntersectionNV
  IR(25312, 9), // 133 AnyHitNV
  IR(25335, 13), // 134 ClosestHitNV
  IR(25356, 7), // 135 MissNV
  IR(25375, 11), // 136 CallableNV
  IR(25562, 23), // 137 AllowContractFastINTEL
  IR(25598, 18), // 138 AllowReassocINTEL
  IR(25824, 20), // 139 RuntimeAlignedINTEL
  IR(25968, 20), // 140 PartitionedReduceNV
  IR(26016, 27), // 141 PartitionedInclusiveScanNV
  IR(26071, 27), // 142 PartitionedExclusiveScanNV
  IR(26202, 22), // 143 MakeTexelAvailableKHR
  IR(26241, 20), // 144 MakeTexelVisibleKHR
  IR(26277, 19), // 145 NonPrivateTexelKHR
  IR(26310, 17), // 146 VolatileTexelKHR
  IR(26869, 27), // 147 InitOnDeviceReprogramINTEL
  IR(26920, 23), // 148 InitOnDeviceResetINTEL
  IR(27262, 21), // 149 DependencyArrayINTEL
  IR(27302, 18), // 150 LoopCoalesceINTEL
  IR(27342, 21), // 151 MaxInterleavingINTEL
  IR(27390, 26), // 152 SpeculatedIterationsINTEL
  IR(27431, 14), // 153 NoFusionINTEL
  IR(27461, 15), // 154 LoopCountINTEL
  IR(27503, 26), // 155 MaxReinvocationDelayINTEL
  IR(28069, 24), // 156 MakePointerAvailableKHR
  IR(28112, 22), // 157 MakePointerVisibleKHR
  IR(28152, 21), // 158 NonPrivatePointerKHR
  IR(28239, 10), // 159 VulkanKHR
  IR(17825, 5), // 160 None
  IR(28422, 16), // 161 OutputMemoryKHR
  IR(28452, 17), // 162 MakeAvailableKHR
  IR(28481, 15), // 163 MakeVisibleKHR
  IR(28557, 28), // 164 PackedVectorFormat4x8BitKHR
  IR(28872, 24), // 165 SkipBuiltinPrimitivesNV
  IR(28939, 30), // 166 ForceOpacityMicromap2StateEXT
  IR(30090, 15), // 167 QueueFamilyKHR
  IR(30475, 15), // 168 CallableDataNV
  IR(30514, 23), // 169 IncomingCallableDataNV
  IR(30551, 13), // 170 RayPayloadNV
  IR(30580, 15), // 171 HitAttributeNV
  IR(30617, 21), // 172 IncomingRayPayloadNV
  IR(30660, 21), // 173 ShaderRecordBufferNV
  IR(30703, 25), // 174 PhysicalStorageBufferEXT
  IR(30829, 16), // 175 DeviceOnlyINTEL
  IR(30860, 14), // 176 HostOnlyINTEL
  IR(38115, 8), // 177 SDotKHR
  IR(38128, 8), // 178 UDotKHR
  IR(38142, 9), // 179 SUDotKHR
  IR(38162, 14), // 180 SDotAccSatKHR
  IR(38187, 14), // 181 UDotAccSatKHR
  IR(38213, 15), // 182 SUDotAccSatKHR
  IR(40952, 24), // 183 TypeCooperativeVectorNV
  IR(41149, 27), // 184 CooperativeMatrixConvertNV
  IR(41239, 27), // 185 GroupNonUniformPartitionNV
  IR(42321, 21), // 186 ReportIntersectionNV
  IR(42496, 28), // 187 TypeAccelerationStructureNV
  IR(42577, 23), // 188 RayQueryGetClusterIdNV
  IR(43038, 26), // 189 CooperativeMatrixReduceNV
  IR(43233, 32), // 190 CooperativeMatrixPerElementOpNV
  IR(44805, 21), // 191 DecorateStringGOOGLE
  IR(44847, 27), // 192 MemberDecorateStringGOOGLE
  IR(50104, 28), // 193 ArbitraryFloatSinCosPiINTEL
  IR(50157, 24), // 194 ArbitraryFloatCastINTEL
  IR(50213, 31), // 195 ArbitraryFloatCastFromIntINTEL
  IR(50274, 29), // 196 ArbitraryFloatCastToIntINTEL
  IR(50327, 23), // 197 ArbitraryFloatAddINTEL
  IR(50374, 23), // 198 ArbitraryFloatSubINTEL
  IR(50421, 23), // 199 ArbitraryFloatMulINTEL
  IR(50468, 23), // 200 ArbitraryFloatDivINTEL
  IR(50514, 22), // 201 ArbitraryFloatGTINTEL
  IR(50559, 22), // 202 ArbitraryFloatGEINTEL
  IR(50604, 22), // 203 ArbitraryFloatLTINTEL
  IR(50649, 22), // 204 ArbitraryFloatLEINTEL
  IR(50694, 22), // 205 ArbitraryFloatEQINTEL
  IR(50742, 25), // 206 ArbitraryFloatRecipINTEL
  IR(50793, 25), // 207 ArbitraryFloatRSqrtINTEL
  IR(50843, 24), // 208 ArbitraryFloatCbrtINTEL
  IR(50893, 25), // 209 ArbitraryFloatHypotINTEL
  IR(50943, 24), // 210 ArbitraryFloatSqrtINTEL
  IR(51627, 15), // 211 FixedSqrtINTEL
  IR(51659, 16), // 212 FixedRecipINTEL
  IR(51692, 16), // 213 FixedRsqrtINTEL
  IR(51723, 14), // 214 FixedSinINTEL
  IR(51752, 14), // 215 FixedCosINTEL
  IR(51784, 17), // 216 FixedSinCosINTEL
  IR(51818, 16), // 217 FixedSinPiINTEL
  IR(51851, 16), // 218 FixedCosPiINTEL
  IR(51887, 19), // 219 FixedSinCosPiINTEL
  IR(51921, 14), // 220 FixedLogINTEL
  IR(51950, 14), // 221 FixedExpINTEL
  IR(51994, 29), // 222 PtrCastToCrossWorkgroupINTEL
  IR(52053, 29), // 223 CrossWorkgroupCastToPtrINTEL
  IR(52105, 22), // 224 ReadPipeBlockingINTEL
  IR(52151, 23), // 225 WritePipeBlockingINTEL
  IR(53052, 26), // 226 ControlBarrierArriveINTEL
  IR(53100, 24), // 227 ControlBarrierWaitINTEL
  IR(53149, 24), // 228 TaskSequenceCreateINTEL
  IR(53197, 23), // 229 TaskSequenceAsyncINTEL
  IR(53242, 21), // 230 TaskSequenceGetINTEL
  IR(53289, 25), // 231 TaskSequenceReleaseINTEL
  IR(53337, 22), // 232 TypeTaskSequenceINTEL
};

// Array of capabilities, referenced by IndexRanges elsewhere.
// Contains all sequences of capabilities used in the grammar.
static const spv::Capability kCapabilitySpans[] = {
  spv::Capability::Kernel, // 0
  spv::Capability::Addresses, // 1
  spv::Capability::PhysicalStorageBufferAddresses, // 2
  spv::Capability::Shader, // 3
  spv::Capability::ClipDistance, // 4
  spv::Capability::CullDistance, // 5
  spv::Capability::Geometry, // 6
  spv::Capability::Tessellation, // 7
  spv::Capability::RayTracingNV, // 8
  spv::Capability::RayTracingKHR, // 9
  spv::Capability::MeshShadingNV, // 10
  spv::Capability::MeshShadingEXT, // 11
  spv::Capability::Geometry, // 12
  spv::Capability::Tessellation, // 13
  spv::Capability::Geometry, // 14
  spv::Capability::ShaderLayer, // 15
  spv::Capability::ShaderViewportIndexLayerEXT, // 16
  spv::Capability::MeshShadingNV, // 17
  spv::Capability::MeshShadingEXT, // 18
  spv::Capability::MultiViewport, // 19
  spv::Capability::ShaderViewportIndex, // 20
  spv::Capability::ShaderViewportIndexLayerEXT, // 21
  spv::Capability::MeshShadingNV, // 22
  spv::Capability::MeshShadingEXT, // 23
  spv::Capability::Tessellation, // 24
  spv::Capability::SampleRateShading, // 25
  spv::Capability::Kernel, // 26
  spv::Capability::GroupNonUniform, // 27
  spv::Capability::SubgroupBallotKHR, // 28
  spv::Capability::Kernel, // 29
  spv::Capability::GroupNonUniform, // 30
  spv::Capability::CoreBuiltinsARM, // 31
  spv::Capability::SubgroupBallotKHR, // 32
  spv::Capability::GroupNonUniformBallot, // 33
  spv::Capability::DrawParameters, // 34
  spv::Capability::DrawParameters, // 35
  spv::Capability::MeshShadingNV, // 36
  spv::Capability::MeshShadingEXT, // 37
  spv::Capability::FragmentShadingRateKHR, // 38
  spv::Capability::DeviceGroup, // 39
  spv::Capability::MultiView, // 40
  spv::Capability::TileShadingQCOM, // 41
  spv::Capability::StencilExportEXT, // 42
  spv::Capability::ShaderEnqueueAMDX, // 43
  spv::Capability::DescriptorHeapEXT, // 44
  spv::Capability::RayTracingMultiLevelAccelerationStructureAMDX, // 45
  spv::Capability::ShaderViewportMaskNV, // 46
  spv::Capability::MeshShadingNV, // 47
  spv::Capability::ShaderStereoViewNV, // 48
  spv::Capability::PerViewAttributesNV, // 49
  spv::Capability::MeshShadingNV, // 50
  spv::Capability::FragmentFullyCoveredEXT, // 51
  spv::Capability::MeshShadingNV, // 52
  spv::Capability::FragmentBarycentricKHR, // 53
  spv::Capability::FragmentDensityEXT, // 54
  spv::Capability::MeshShadingEXT, // 55
  spv::Capability::RayTracingNV, // 56
  spv::Capability::RayTracingKHR, // 57
  spv::Capability::RayTracingNV, // 58
  spv::Capability::RayTracingMotionBlurNV, // 59
  spv::Capability::RayTracingPositionFetchKHR, // 60
  spv::Capability::RayTracingDisplacementMicromapNV, // 61
  spv::Capability::RayTracingKHR, // 62
  spv::Capability::RayTracingSpheresGeometryNV, // 63
  spv::Capability::RayTracingLinearSweptSpheresGeometryNV, // 64
  spv::Capability::ShaderSMBuiltinsNV, // 65
  spv::Capability::RayTracingClusterAccelerationStructureNV, // 66
  spv::Capability::RayCullMaskKHR, // 67
  spv::Capability::DeviceBarrierINTEL, // 68
  spv::Capability::Matrix, // 69
  spv::Capability::Int64, // 70
  spv::Capability::ImageBasic, // 71
  spv::Capability::Geometry, // 72
  spv::Capability::SampledCubeArray, // 73
  spv::Capability::SampledRect, // 74
  spv::Capability::Sampled1D, // 75
  spv::Capability::SampledBuffer, // 76
  spv::Capability::DeviceEnqueue, // 77
  spv::Capability::Pipes, // 78
  spv::Capability::GroupNonUniform, // 79
  spv::Capability::Float8EXT, // 80
  spv::Capability::CooperativeMatrixKHR, // 81
  spv::Capability::WorkgroupMemoryExplicitLayoutKHR, // 82
  spv::Capability::StorageBuffer16BitAccess, // 83
  spv::Capability::VariablePointersStorageBuffer, // 84
  spv::Capability::AtomicStorage, // 85
  spv::Capability::StorageBuffer8BitAccess, // 86
  spv::Capability::RayQueryKHR, // 87
  spv::Capability::RayTracingKHR, // 88
  spv::Capability::CooperativeMatrixKHR, // 89
  spv::Capability::Int4TypeINTEL, // 90
  spv::Capability::CooperativeMatrixKHR, // 91
  spv::Capability::BFloat16TypeKHR, // 92
  spv::Capability::BFloat16TypeKHR, // 93
  spv::Capability::CooperativeMatrixKHR, // 94
  spv::Capability::UntypedPointersKHR, // 95
  spv::Capability::Linkage, // 96
  spv::Capability::RayQueryKHR, // 97
  spv::Capability::MultiViewport, // 98
  spv::Capability::ShaderViewportIndexLayerEXT, // 99
  spv::Capability::ShaderViewportMaskNV, // 100
  spv::Capability::InputAttachment, // 101
  spv::Capability::ImageBuffer, // 102
  spv::Capability::ShaderNonUniform, // 103
  spv::Capability::InputAttachment, // 104
  spv::Capability::ShaderNonUniform, // 105
  spv::Capability::SampledBuffer, // 106
  spv::Capability::ShaderNonUniform, // 107
  spv::Capability::ImageBuffer, // 108
  spv::Capability::ShaderNonUniform, // 109
  spv::Capability::CooperativeMatrixBlockLoadsNV, // 110
  spv::Capability::VectorAnyINTEL, // 111
  spv::Capability::Int8, // 112
  spv::Capability::FPGAClusterAttributesALTERA, // 113
  spv::Capability::FPGAKernelAttributesINTEL, // 114
  spv::Capability::Subgroup2DBlockIOINTEL, // 115
  spv::Capability::VariableLengthArrayINTEL, // 116
  spv::Capability::UntypedPointersKHR, // 117
  spv::Capability::SpecConditionalINTEL, // 118
  spv::Capability::Int16, // 119
  spv::Capability::AtomicInt16CompareExchangeINTEL, // 120
  spv::Capability::Float16, // 121
  spv::Capability::Float8EXT, // 122
  spv::Capability::CooperativeMatrixLayoutsARM, // 123
  spv::Capability::Shader, // 124
  spv::Capability::Kernel, // 125
  spv::Capability::Shader, // 126
  spv::Capability::UniformDecoration, // 127
  spv::Capability::GeometryStreams, // 128
  spv::Capability::TransformFeedback, // 129
  spv::Capability::Kernel, // 130
  spv::Capability::FloatControls2, // 131
  spv::Capability::ConstantDataKHR, // 132
  spv::Capability::SampleMaskOverrideCoverageNV, // 133
  spv::Capability::GeometryShaderPassthroughNV, // 134
  spv::Capability::MeshShadingNV, // 135
  spv::Capability::MeshShadingEXT, // 136
  spv::Capability::PushConstantBanksNV, // 137
  spv::Capability::ShaderInvocationReorderNV, // 138
  spv::Capability::ShaderInvocationReorderEXT, // 139
  spv::Capability::BindlessTextureNV, // 140
  spv::Capability::CooperativeMatrixConversionsEXT, // 141
  spv::Capability::VectorComputeINTEL, // 142
  spv::Capability::IndirectReferencesINTEL, // 143
  spv::Capability::AsmINTEL, // 144
  spv::Capability::FunctionFloatControlINTEL, // 145
  spv::Capability::FPGAMemoryAttributesALTERA, // 146
  spv::Capability::FPGAMemoryAccessesALTERA, // 147
  spv::Capability::LoopFuseALTERA, // 148
  spv::Capability::FPGADSPControlALTERA, // 149
  spv::Capability::MemoryAccessAliasingINTEL, // 150
  spv::Capability::FPGAInvocationPipeliningAttributesALTERA, // 151
  spv::Capability::FPGABufferLocationALTERA, // 152
  spv::Capability::IOPipesALTERA, // 153
  spv::Capability::FPGAClusterAttributesV2ALTERA, // 154
  spv::Capability::FPMaxErrorINTEL, // 155
  spv::Capability::FPGALatencyControlALTERA, // 156
  spv::Capability::FPGAArgumentInterfacesALTERA, // 157
  spv::Capability::GlobalVariableHostAccessINTEL, // 158
  spv::Capability::GlobalVariableFPGADecorationsALTERA, // 159
  spv::Capability::CacheControlsINTEL, // 160
  spv::Capability::IntrinsicSAMSUNG, // 161
  spv::Capability::TileImageColorReadAccessEXT, // 162
  spv::Capability::Geometry, // 163
  spv::Capability::Tessellation, // 164
  spv::Capability::MeshShadingNV, // 165
  spv::Capability::MeshShadingEXT, // 166
  spv::Capability::Geometry, // 167
  spv::Capability::MeshShadingNV, // 168
  spv::Capability::MeshShadingEXT, // 169
  spv::Capability::SubgroupDispatch, // 170
  spv::Capability::TileImageDepthReadAccessEXT, // 171
  spv::Capability::TileImageStencilReadAccessEXT, // 172
  spv::Capability::SampleMaskPostDepthCoverage, // 173
  spv::Capability::DenormPreserve, // 174
  spv::Capability::DenormFlushToZero, // 175
  spv::Capability::SignedZeroInfNanPreserve, // 176
  spv::Capability::RoundingModeRTE, // 177
  spv::Capability::RoundingModeRTZ, // 178
  spv::Capability::SubgroupSizeQCOM, // 179
  spv::Capability::QuadControlKHR, // 180
  spv::Capability::PoisonFreezeKHR, // 181
  spv::Capability::ComputeDerivativeGroupQuadsKHR, // 182
  spv::Capability::ComputeDerivativeGroupLinearKHR, // 183
  spv::Capability::FragmentShaderPixelInterlockEXT, // 184
  spv::Capability::FragmentShaderSampleInterlockEXT, // 185
  spv::Capability::FragmentShaderShadingRateInterlockEXT, // 186
  spv::Capability::Shader64BitIndexingEXT, // 187
  spv::Capability::RoundToInfinityINTEL, // 188
  spv::Capability::KernelAttributesINTEL, // 189
  spv::Capability::FloatControls2, // 190
  spv::Capability::RayTracingOpacityMicromapExecutionModeKHR, // 191
  spv::Capability::FPGAKernelAttributesv2INTEL, // 192
  spv::Capability::RegisterLimitsINTEL, // 193
  spv::Capability::Float6EXT, // 194
  spv::Capability::Float4EXT, // 195
  spv::Capability::Float8UnsignedE8M0EXT, // 196
  spv::Capability::MXInt8EXT, // 197
  spv::Capability::FloatControls2, // 198
  spv::Capability::FPFastMathModeINTEL, // 199
  spv::Capability::OptNoneEXT, // 200
  spv::Capability::RuntimeAlignedAttributeALTERA, // 201
  spv::Capability::Kernel, // 202
  spv::Capability::GroupNonUniformArithmetic, // 203
  spv::Capability::GroupNonUniformBallot, // 204
  spv::Capability::GroupNonUniformClustered, // 205
  spv::Capability::GroupNonUniformPartitionedEXT, // 206
  spv::Capability::ImageGatherExtended, // 207
  spv::Capability::MinLod, // 208
  spv::Capability::VulkanMemoryModel, // 209
  spv::Capability::WeakLinkageAMD, // 210
  spv::Capability::FPGALoopControlsALTERA, // 211
  spv::Capability::Float8MatrixMultiplyAccumulateINTEL, // 212
  spv::Capability::Float4MatrixMultiplyAccumulateINTEL, // 213
  spv::Capability::ArbitraryPrecisionFixedPointALTERA, // 214
  spv::Capability::RawAccessChainsNV, // 215
  spv::Capability::RayTraversalPrimitiveCullingKHR, // 216
  spv::Capability::RayTracingOpacityMicromapKHR, // 217
  spv::Capability::StorageImageExtendedFormats, // 218
  spv::Capability::Int64ImageEXT, // 219
  spv::Capability::VectorImageOperationsQCOM, // 220
  spv::Capability::Shader, // 221
  spv::Capability::VectorComputeINTEL, // 222
  spv::Capability::GenericPointer, // 223
  spv::Capability::FunctionPointersINTEL, // 224
  spv::Capability::USMStorageClassesALTERA, // 225
  spv::Capability::CooperativeMatrixTensorAddressingNV, // 226
  spv::Capability::CooperativeMatrixDecodeVectorNV, // 227
  spv::Capability::TensorsARM, // 228
  spv::Capability::Addresses, // 229
  spv::Capability::PhysicalStorageBufferAddresses, // 230
  spv::Capability::LiteralSampler, // 231
  spv::Capability::Addresses, // 232
  spv::Capability::UntypedPointersKHR, // 233
  spv::Capability::Addresses, // 234
  spv::Capability::VariablePointers, // 235
  spv::Capability::VariablePointersStorageBuffer, // 236
  spv::Capability::PhysicalStorageBufferAddresses, // 237
  spv::Capability::Kernel, // 238
  spv::Capability::ImageQuery, // 239
  spv::Capability::ImageQuery, // 240
  spv::Capability::Shader, // 241
  spv::Capability::BitInstructions, // 242
  spv::Capability::DerivativeControl, // 243
  spv::Capability::Groups, // 244
  spv::Capability::SparseResidency, // 245
  spv::Capability::PipeStorage, // 246
  spv::Capability::NamedBarrier, // 247
  spv::Capability::GroupNonUniformVote, // 248
  spv::Capability::GroupNonUniformBallot, // 249
  spv::Capability::GroupNonUniformShuffle, // 250
  spv::Capability::GroupNonUniformShuffleRelative, // 251
  spv::Capability::GroupNonUniformArithmetic, // 252
  spv::Capability::GroupNonUniformClustered, // 253
  spv::Capability::GroupNonUniformPartitionedEXT, // 254
  spv::Capability::GroupNonUniformQuad, // 255
  spv::Capability::Addresses, // 256
  spv::Capability::VariablePointers, // 257
  spv::Capability::VariablePointersStorageBuffer, // 258
  spv::Capability::GraphARM, // 259
  spv::Capability::BitcastExtractEXT, // 260
  spv::Capability::SubgroupBallotKHR, // 261
  spv::Capability::FMAKHR, // 262
  spv::Capability::SubgroupVoteKHR, // 263
  spv::Capability::GroupNonUniformRotateKHR, // 264
  spv::Capability::RayTracingKHR, // 265
  spv::Capability::RayQueryKHR, // 266
  spv::Capability::DotProduct, // 267
  spv::Capability::ReplicatedCompositesEXT, // 268
  spv::Capability::TextureSampleWeightedQCOM, // 269
  spv::Capability::TextureBoxFilterQCOM, // 270
  spv::Capability::TextureBlockMatchQCOM, // 271
  spv::Capability::CooperativeMatrixConversionQCOM, // 272
  spv::Capability::TextureBlockMatch2QCOM, // 273
  spv::Capability::BFloat16MulAddQCOM, // 274
  spv::Capability::ImageGatherLinearQCOM, // 275
  spv::Capability::ImageGatherExtendedModesQCOM, // 276
  spv::Capability::FragmentMaskAMD, // 277
  spv::Capability::ShaderClockKHR, // 278
  spv::Capability::AbortKHR, // 279
  spv::Capability::RayQueryMultiLevelAccelerationStructureAMDX, // 280
  spv::Capability::ImageFootprintNV, // 281
  spv::Capability::CooperativeVectorNV, // 282
  spv::Capability::LongVectorEXT, // 283
  spv::Capability::CooperativeVectorNV, // 284
  spv::Capability::CooperativeVectorTrainingNV, // 285
  spv::Capability::CooperativeMatrixConversionsEXT, // 286
  spv::Capability::CooperativeMatrixConversionsNV, // 287
  spv::Capability::DisplacementMicromapNV, // 288
  spv::Capability::RayQueryPositionFetchKHR, // 289
  spv::Capability::RayTracingNV, // 290
  spv::Capability::RayTracingKHR, // 291
  spv::Capability::RayQueryKHR, // 292
  spv::Capability::DisplacementMicromapNV, // 293
  spv::Capability::CooperativeMatrixNV, // 294
  spv::Capability::CooperativeMatrixGetCoordinateEXT, // 295
  spv::Capability::FragmentShaderSampleInterlockEXT, // 296
  spv::Capability::FragmentShaderPixelInterlockEXT, // 297
  spv::Capability::FragmentShaderShadingRateInterlockEXT, // 298
  spv::Capability::CooperativeMatrixReductionsEXT, // 299
  spv::Capability::CooperativeMatrixPerElementOperationsEXT, // 300
  spv::Capability::TensorAddressingNV, // 301
  spv::Capability::DemoteToHelperInvocation, // 302
  spv::Capability::CooperativeMatrixConversionsNV, // 303
  spv::Capability::SubgroupShuffleINTEL, // 304
  spv::Capability::SubgroupBufferBlockIOINTEL, // 305
  spv::Capability::SubgroupImageBlockIOINTEL, // 306
  spv::Capability::SubgroupImageMediaBlockIOINTEL, // 307
  spv::Capability::IntegerFunctions2INTEL, // 308
  spv::Capability::AtomicFloat16MinMaxEXT, // 309
  spv::Capability::AtomicFloat32MinMaxEXT, // 310
  spv::Capability::AtomicFloat64MinMaxEXT, // 311
  spv::Capability::AtomicFloat16VectorNV, // 312
  spv::Capability::ExpectAssumeKHR, // 313
  spv::Capability::SubgroupAvcMotionEstimationINTEL, // 314
  spv::Capability::SubgroupAvcMotionEstimationINTEL, // 315
  spv::Capability::SubgroupAvcMotionEstimationIntraINTEL, // 316
  spv::Capability::SubgroupAvcMotionEstimationINTEL, // 317
  spv::Capability::SubgroupAvcMotionEstimationChromaINTEL, // 318
  spv::Capability::VariableLengthArrayINTEL, // 319
  spv::Capability::ArbitraryPrecisionFloatingPointALTERA, // 320
  spv::Capability::UnstructuredLoopControlsINTEL, // 321
  spv::Capability::BlockingPipesALTERA, // 322
  spv::Capability::FPGARegALTERA, // 323
  spv::Capability::AtomicFloat16AddEXT, // 324
  spv::Capability::AtomicFloat32AddEXT, // 325
  spv::Capability::AtomicFloat64AddEXT, // 326
  spv::Capability::AtomicFloat16VectorNV, // 327
  spv::Capability::LongCompositesINTEL, // 328
  spv::Capability::BFloat16ConversionINTEL, // 329
  spv::Capability::SplitBarrierEXT, // 330
  spv::Capability::ArithmeticFenceEXT, // 331
  spv::Capability::TaskSequenceALTERA, // 332
  spv::Capability::SubgroupBitcastShuffleINTEL, // 333
  spv::Capability::FloatConversionsFToFINTEL, // 334
  spv::Capability::FloatConversionsFToSINTEL, // 335
  spv::Capability::SubgroupBufferPrefetchINTEL, // 336
  spv::Capability::Subgroup2DBlockTransformINTEL, // 337
  spv::Capability::Subgroup2DBlockTransposeINTEL, // 338
  spv::Capability::SubgroupMatrixMultiplyAccumulateINTEL, // 339
  spv::Capability::TernaryBitwiseFunctionINTEL, // 340
  spv::Capability::UntypedVariableLengthArrayINTEL, // 341
  spv::Capability::FunctionVariantsINTEL, // 342
  spv::Capability::PredicatedIOINTEL, // 343
  spv::Capability::PauseINTEL, // 344
  spv::Capability::GroupUniformArithmeticKHR, // 345
  spv::Capability::TensorFloat32RoundingINTEL, // 346
  spv::Capability::MaskedGatherScatterINTEL, // 347
  spv::Capability::BindlessImagesINTEL, // 348
  spv::Capability::DotProductFloat16AccFloat32VALVE, // 349
  spv::Capability::DotProductBFloat16AccVALVE, // 350
  spv::Capability::DotProductFloat16AccFloat16VALVE, // 351
  spv::Capability::DotProductBFloat16AccVALVE, // 352
  spv::Capability::DotProductFloat8AccFloat32VALVE, // 353
  spv::Capability::Float64, // 354
  spv::Capability::InterpolationFunction, // 355
};

// Array of extensions, referenced by IndexRanges elsewhere.
// Contains all sequences of extensions used in the grammar.
static const spvtools::Extension kExtensionSpans[] = {
  spvtools::Extension::kSPV_EXT_physical_storage_buffer, // 0
  spvtools::Extension::kSPV_KHR_physical_storage_buffer, // 1
  spvtools::Extension::kSPV_KHR_shader_ballot, // 2
  spvtools::Extension::kSPV_KHR_shader_draw_parameters, // 3
  spvtools::Extension::kSPV_KHR_shader_draw_parameters, // 4
  spvtools::Extension::kSPV_NV_mesh_shader, // 5
  spvtools::Extension::kSPV_EXT_mesh_shader, // 6
  spvtools::Extension::kSPV_KHR_fragment_shading_rate, // 7
  spvtools::Extension::kSPV_KHR_device_group, // 8
  spvtools::Extension::kSPV_KHR_multiview, // 9
  spvtools::Extension::kSPV_AMD_shader_explicit_vertex_parameter, // 10
  spvtools::Extension::kSPV_EXT_shader_stencil_export, // 11
  spvtools::Extension::kSPV_NV_viewport_array2, // 12
  spvtools::Extension::kSPV_NV_mesh_shader, // 13
  spvtools::Extension::kSPV_NV_stereo_view_rendering, // 14
  spvtools::Extension::kSPV_NVX_multiview_per_view_attributes, // 15
  spvtools::Extension::kSPV_NV_mesh_shader, // 16
  spvtools::Extension::kSPV_EXT_fragment_fully_covered, // 17
  spvtools::Extension::kSPV_NV_mesh_shader, // 18
  spvtools::Extension::kSPV_NV_fragment_shader_barycentric, // 19
  spvtools::Extension::kSPV_KHR_fragment_shader_barycentric, // 20
  spvtools::Extension::kSPV_EXT_fragment_invocation_density, // 21
  spvtools::Extension::kSPV_NV_shading_rate, // 22
  spvtools::Extension::kSPV_EXT_mesh_shader, // 23
  spvtools::Extension::kSPV_NV_ray_tracing, // 24
  spvtools::Extension::kSPV_KHR_ray_tracing, // 25
  spvtools::Extension::kSPV_NV_ray_tracing, // 26
  spvtools::Extension::kSPV_NV_ray_tracing_motion_blur, // 27
  spvtools::Extension::kSPV_KHR_ray_tracing, // 28
  spvtools::Extension::kSPV_NV_linear_swept_spheres, // 29
  spvtools::Extension::kSPV_NV_shader_sm_builtins, // 30
  spvtools::Extension::kSPV_NV_cluster_acceleration_structure, // 31
  spvtools::Extension::kSPV_KHR_ray_cull_mask, // 32
  spvtools::Extension::kSPV_AMD_shader_ballot, // 33
  spvtools::Extension::kSPV_ARM_core_builtins, // 34
  spvtools::Extension::kSPV_EXT_shader_tile_image, // 35
  spvtools::Extension::kSPV_ARM_tensors, // 36
  spvtools::Extension::kSPV_ARM_graph, // 37
  spvtools::Extension::kSPV_ARM_cooperative_matrix_layouts, // 38
  spvtools::Extension::kSPV_EXT_float8, // 39
  spvtools::Extension::kSPV_EXT_ocp_microscaling_types, // 40
  spvtools::Extension::kSPV_KHR_workgroup_memory_explicit_layout, // 41
  spvtools::Extension::kSPV_KHR_subgroup_vote, // 42
  spvtools::Extension::kSPV_KHR_16bit_storage, // 43
  spvtools::Extension::kSPV_KHR_variable_pointers, // 44
  spvtools::Extension::kSPV_KHR_shader_atomic_counter_ops, // 45
  spvtools::Extension::kSPV_KHR_post_depth_coverage, // 46
  spvtools::Extension::kSPV_KHR_8bit_storage, // 47
  spvtools::Extension::kSPV_KHR_float_controls, // 48
  spvtools::Extension::kSPV_KHR_ray_query, // 49
  spvtools::Extension::kSPV_KHR_untyped_pointers, // 50
  spvtools::Extension::kSPV_KHR_ray_query, // 51
  spvtools::Extension::kSPV_KHR_ray_tracing, // 52
  spvtools::Extension::kSPV_QCOM_image_processing, // 53
  spvtools::Extension::kSPV_QCOM_tile_shading, // 54
  spvtools::Extension::kSPV_QCOM_cooperative_matrix_conversion, // 55
  spvtools::Extension::kSPV_QCOM_image_processing2, // 56
  spvtools::Extension::kSPV_QCOM_bfloat16_muladd, // 57
  spvtools::Extension::kSPV_QCOM_subgroup_size, // 58
  spvtools::Extension::kSPV_QCOM_image_vector_read_write, // 59
  spvtools::Extension::kSPV_QCOM_multiple_wait_queues, // 60
  spvtools::Extension::kSPV_QCOM_image_processing3, // 61
  spvtools::Extension::kSPV_AMD_gpu_shader_half_float_fetch, // 62
  spvtools::Extension::kSPV_AMD_texture_gather_bias_lod, // 63
  spvtools::Extension::kSPV_AMD_shader_fragment_mask, // 64
  spvtools::Extension::kSPV_AMD_shader_image_load_store_lod, // 65
  spvtools::Extension::kSPV_EXT_shader_image_int64, // 66
  spvtools::Extension::kSPV_KHR_shader_clock, // 67
  spvtools::Extension::kSPV_AMDX_shader_enqueue, // 68
  spvtools::Extension::kSPV_KHR_quad_control, // 69
  spvtools::Extension::kSPV_INTEL_int4, // 70
  spvtools::Extension::kSPV_KHR_bfloat16, // 71
  spvtools::Extension::kSPV_KHR_abort, // 72
  spvtools::Extension::kSPV_EXT_descriptor_heap, // 73
  spvtools::Extension::kSPV_KHR_constant_data, // 74
  spvtools::Extension::kSPV_KHR_poison_freeze, // 75
  spvtools::Extension::kSPV_AMD_weak_linkage, // 76
  spvtools::Extension::kSPV_AMDX_multi_level_acceleration_structure, // 77
  spvtools::Extension::kSPV_NV_sample_mask_override_coverage, // 78
  spvtools::Extension::kSPV_NV_geometry_shader_passthrough, // 79
  spvtools::Extension::kSPV_EXT_shader_viewport_index_layer, // 80
  spvtools::Extension::kSPV_NV_viewport_array2, // 81
  spvtools::Extension::kSPV_NV_viewport_array2, // 82
  spvtools::Extension::kSPV_NVX_multiview_per_view_attributes, // 83
  spvtools::Extension::kSPV_NV_shader_image_footprint, // 84
  spvtools::Extension::kSPV_NV_compute_shader_derivatives, // 85
  spvtools::Extension::kSPV_KHR_compute_shader_derivatives, // 86
  spvtools::Extension::kSPV_NV_shader_subgroup_partitioned, // 87
  spvtools::Extension::kSPV_EXT_shader_subgroup_partitioned, // 88
  spvtools::Extension::kSPV_EXT_descriptor_indexing, // 89
  spvtools::Extension::kSPV_KHR_ray_tracing_position_fetch, // 90
  spvtools::Extension::kSPV_KHR_vulkan_memory_model, // 91
  spvtools::Extension::kSPV_NV_cooperative_matrix, // 92
  spvtools::Extension::kSPV_EXT_fragment_shader_interlock, // 93
  spvtools::Extension::kSPV_EXT_demote_to_helper_invocation, // 94
  spvtools::Extension::kSPV_NV_displacement_micromap, // 95
  spvtools::Extension::kSPV_KHR_opacity_micromap, // 96
  spvtools::Extension::kSPV_EXT_opacity_micromap, // 97
  spvtools::Extension::kSPV_NV_shader_invocation_reorder, // 98
  spvtools::Extension::kSPV_EXT_shader_invocation_reorder, // 99
  spvtools::Extension::kSPV_NV_bindless_texture, // 100
  spvtools::Extension::kSPV_NV_cooperative_vector, // 101
  spvtools::Extension::kSPV_NV_shader_atomic_fp16_vector, // 102
  spvtools::Extension::kSPV_NV_raw_access_chains, // 103
  spvtools::Extension::kSPV_NV_push_constant_bank, // 104
  spvtools::Extension::kSPV_EXT_long_vector, // 105
  spvtools::Extension::kSPV_EXT_shader_64bit_indexing, // 106
  spvtools::Extension::kSPV_EXT_cooperative_matrix_maintenance1, // 107
  spvtools::Extension::kSPV_EXT_cooperative_matrix_maintenance1, // 108
  spvtools::Extension::kSPV_NV_cooperative_matrix2, // 109
  spvtools::Extension::kSPV_NV_cooperative_matrix2, // 110
  spvtools::Extension::kSPV_NV_tensor_addressing, // 111
  spvtools::Extension::kSPV_NV_cooperative_matrix_decode_vector, // 112
  spvtools::Extension::kSPV_INTEL_subgroups, // 113
  spvtools::Extension::kSPV_INTEL_media_block_io, // 114
  spvtools::Extension::kSPV_INTEL_float_controls2, // 115
  spvtools::Extension::kSPV_INTEL_shader_integer_functions2, // 116
  spvtools::Extension::kSPV_INTEL_function_pointers, // 117
  spvtools::Extension::kSPV_INTEL_inline_assembly, // 118
  spvtools::Extension::kSPV_EXT_shader_atomic_float_min_max, // 119
  spvtools::Extension::kSPV_INTEL_vector_compute, // 120
  spvtools::Extension::kSPV_KHR_expect_assume, // 121
  spvtools::Extension::kSPV_INTEL_device_side_avc_motion_estimation, // 122
  spvtools::Extension::kSPV_INTEL_variable_length_array, // 123
  spvtools::Extension::kSPV_ALTERA_fpga_memory_attributes, // 124
  spvtools::Extension::kSPV_INTEL_fpga_memory_attributes, // 125
  spvtools::Extension::kSPV_INTEL_fp_fast_math_mode, // 126
  spvtools::Extension::kSPV_ALTERA_arbitrary_precision_integers, // 127
  spvtools::Extension::kSPV_INTEL_arbitrary_precision_integers, // 128
  spvtools::Extension::kSPV_ALTERA_arbitrary_precision_floating_point, // 129
  spvtools::Extension::kSPV_INTEL_arbitrary_precision_floating_point, // 130
  spvtools::Extension::kSPV_INTEL_unstructured_loop_controls, // 131
  spvtools::Extension::kSPV_ALTERA_fpga_loop_controls, // 132
  spvtools::Extension::kSPV_INTEL_fpga_loop_controls, // 133
  spvtools::Extension::kSPV_INTEL_kernel_attributes, // 134
  spvtools::Extension::kSPV_ALTERA_fpga_memory_accesses, // 135
  spvtools::Extension::kSPV_INTEL_fpga_memory_accesses, // 136
  spvtools::Extension::kSPV_ALTERA_fpga_cluster_attributes, // 137
  spvtools::Extension::kSPV_INTEL_fpga_cluster_attributes, // 138
  spvtools::Extension::kSPV_ALTERA_loop_fuse, // 139
  spvtools::Extension::kSPV_INTEL_loop_fuse, // 140
  spvtools::Extension::kSPV_ALTERA_fpga_dsp_control, // 141
  spvtools::Extension::kSPV_INTEL_fpga_dsp_control, // 142
  spvtools::Extension::kSPV_INTEL_memory_access_aliasing, // 143
  spvtools::Extension::kSPV_ALTERA_fpga_invocation_pipelining_attributes, // 144
  spvtools::Extension::kSPV_INTEL_fpga_invocation_pipelining_attributes, // 145
  spvtools::Extension::kSPV_ALTERA_fpga_buffer_location, // 146
  spvtools::Extension::kSPV_INTEL_fpga_buffer_location, // 147
  spvtools::Extension::kSPV_ALTERA_arbitrary_precision_fixed_point, // 148
  spvtools::Extension::kSPV_INTEL_arbitrary_precision_fixed_point, // 149
  spvtools::Extension::kSPV_ALTERA_usm_storage_classes, // 150
  spvtools::Extension::kSPV_INTEL_usm_storage_classes, // 151
  spvtools::Extension::kSPV_ALTERA_runtime_aligned, // 152
  spvtools::Extension::kSPV_INTEL_runtime_aligned, // 153
  spvtools::Extension::kSPV_ALTERA_io_pipes, // 154
  spvtools::Extension::kSPV_INTEL_io_pipes, // 155
  spvtools::Extension::kSPV_ALTERA_blocking_pipes, // 156
  spvtools::Extension::kSPV_INTEL_blocking_pipes, // 157
  spvtools::Extension::kSPV_ALTERA_fpga_reg, // 158
  spvtools::Extension::kSPV_INTEL_fpga_reg, // 159
  spvtools::Extension::kSPV_KHR_integer_dot_product, // 160
  spvtools::Extension::kSPV_KHR_cooperative_matrix, // 161
  spvtools::Extension::kSPV_EXT_replicated_composites, // 162
  spvtools::Extension::kSPV_KHR_bit_instructions, // 163
  spvtools::Extension::kSPV_KHR_subgroup_rotate, // 164
  spvtools::Extension::kSPV_KHR_float_controls2, // 165
  spvtools::Extension::kSPV_KHR_fma, // 166
  spvtools::Extension::kSPV_KHR_opacity_micromap, // 167
  spvtools::Extension::kSPV_EXT_shader_atomic_float_add, // 168
  spvtools::Extension::kSPV_INTEL_long_composites, // 169
  spvtools::Extension::kSPV_EXT_optnone, // 170
  spvtools::Extension::kSPV_INTEL_optnone, // 171
  spvtools::Extension::kSPV_EXT_shader_atomic_float16_add, // 172
  spvtools::Extension::kSPV_INTEL_debug_module, // 173
  spvtools::Extension::kSPV_INTEL_bfloat16_conversion, // 174
  spvtools::Extension::kSPV_EXT_split_barrier, // 175
  spvtools::Extension::kSPV_INTEL_split_barrier, // 176
  spvtools::Extension::kSPV_EXT_arithmetic_fence, // 177
  spvtools::Extension::kSPV_ALTERA_task_sequence, // 178
  spvtools::Extension::kSPV_INTEL_task_sequence, // 179
  spvtools::Extension::kSPV_INTEL_fp_max_error, // 180
  spvtools::Extension::kSPV_ALTERA_fpga_latency_control, // 181
  spvtools::Extension::kSPV_INTEL_fpga_latency_control, // 182
  spvtools::Extension::kSPV_ALTERA_fpga_argument_interfaces, // 183
  spvtools::Extension::kSPV_INTEL_fpga_argument_interfaces, // 184
  spvtools::Extension::kSPV_INTEL_device_barrier, // 185
  spvtools::Extension::kSPV_INTEL_global_variable_host_access, // 186
  spvtools::Extension::kSPV_ALTERA_global_variable_fpga_decorations, // 187
  spvtools::Extension::kSPV_INTEL_global_variable_fpga_decorations, // 188
  spvtools::Extension::kSPV_INTEL_subgroup_bitcast_shuffle, // 189
  spvtools::Extension::kSPV_INTEL_subgroup_matrix_multiply_accumulate_float8, // 190
  spvtools::Extension::kSPV_INTEL_subgroup_matrix_multiply_accumulate_float4, // 191
  spvtools::Extension::kSPV_INTEL_fp_conversions, // 192
  spvtools::Extension::kSPV_INTEL_subgroup_buffer_prefetch, // 193
  spvtools::Extension::kSPV_EXT_bfloat16_arithmetic, // 194
  spvtools::Extension::kSPV_INTEL_2d_block_io, // 195
  spvtools::Extension::kSPV_INTEL_subgroup_matrix_multiply_accumulate, // 196
  spvtools::Extension::kSPV_INTEL_ternary_bitwise_function, // 197
  spvtools::Extension::kSPV_INTEL_function_variants, // 198
  spvtools::Extension::kSPV_INTEL_16bit_atomics, // 199
  spvtools::Extension::kSPV_INTEL_predicated_io, // 200
  spvtools::Extension::kSPV_INTEL_rounded_divide_sqrt, // 201
  spvtools::Extension::kSPV_INTEL_pause, // 202
  spvtools::Extension::kSPV_KHR_uniform_group_instructions, // 203
  spvtools::Extension::kSPV_INTEL_tensor_float32_conversion, // 204
  spvtools::Extension::kSPV_INTEL_masked_gather_scatter, // 205
  spvtools::Extension::kSPV_INTEL_cache_controls, // 206
  spvtools::Extension::kSPV_INTEL_maximum_registers, // 207
  spvtools::Extension::kSPV_INTEL_bindless_images, // 208
  spvtools::Extension::kSPV_VALVE_mixed_float_dot_product, // 209
  spvtools::Extension::kSPV_SAMSUNG_intrinsic, // 210
  spvtools::Extension::kSPV_KHR_no_integer_wrap_decoration, // 211
  spvtools::Extension::kSPV_NV_mesh_shader, // 212
  spvtools::Extension::kSPV_EXT_mesh_shader, // 213
  spvtools::Extension::kSPV_GOOGLE_hlsl_functionality1, // 214
  spvtools::Extension::kSPV_GOOGLE_user_type, // 215
  spvtools::Extension::kSPV_KHR_subgroup_uniform_control_flow, // 216
  spvtools::Extension::kSPV_AMD_shader_early_and_late_fragment_tests, // 217
  spvtools::Extension::kSPV_AMD_shader_early_and_late_fragment_tests, // 218
  spvtools::Extension::kSPV_EXT_shader_stencil_export, // 219
  spvtools::Extension::kSPV_KHR_maximal_reconvergence, // 220
  spvtools::Extension::kSPV_KHR_linkonce_odr, // 221
  spvtools::Extension::kSPV_KHR_storage_buffer_storage_class, // 222
  spvtools::Extension::kSPV_KHR_variable_pointers, // 223
  spvtools::Extension::kSPV_KHR_terminate_invocation, // 224
  spvtools::Extension::kSPV_KHR_relaxed_extended_instruction, // 225
  spvtools::Extension::kSPV_KHR_ray_tracing, // 226
  spvtools::Extension::kSPV_KHR_ray_query, // 227
  spvtools::Extension::kSPV_NV_ray_tracing, // 228
  spvtools::Extension::kSPV_KHR_ray_tracing, // 229
  spvtools::Extension::kSPV_KHR_ray_query, // 230
  spvtools::Extension::kSPV_NV_displacement_micromap, // 231
  spvtools::Extension::kSPV_GOOGLE_decorate_string, // 232
  spvtools::Extension::kSPV_GOOGLE_hlsl_functionality1, // 233
};

// Array of operand types, referenced by IndexRanges elsewhere.
// Contains all sequences of operand types used in the grammar.
static const spv_operand_type_t kOperandSpans[] = {
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 0
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 2
  SPV_OPERAND_TYPE_BUILT_IN, // 3
  SPV_OPERAND_TYPE_SCOPE_ID, // 4
  SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE, // 5
  SPV_OPERAND_TYPE_FP_ROUNDING_MODE, // 6
  SPV_OPERAND_TYPE_FP_FAST_MATH_MODE, // 7
  SPV_OPERAND_TYPE_LITERAL_STRING, // 8
  SPV_OPERAND_TYPE_LINKAGE_TYPE, // 9
  SPV_OPERAND_TYPE_ID, // 10
  SPV_OPERAND_TYPE_LITERAL_STRING, // 11
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 12
  SPV_OPERAND_TYPE_FP_ROUNDING_MODE, // 13
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 14
  SPV_OPERAND_TYPE_FPDENORM_MODE, // 15
  SPV_OPERAND_TYPE_LITERAL_STRING, // 16
  SPV_OPERAND_TYPE_LITERAL_STRING, // 17
  SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER, // 18
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 19
  SPV_OPERAND_TYPE_FPOPERATION_MODE, // 20
  SPV_OPERAND_TYPE_LITERAL_FLOAT, // 21
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 22
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 23
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 24
  SPV_OPERAND_TYPE_ACCESS_QUALIFIER, // 25
  SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER, // 26
  SPV_OPERAND_TYPE_LITERAL_STRING, // 27
  SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER, // 28
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 29
  SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL, // 30
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 31
  SPV_OPERAND_TYPE_STORE_CACHE_CONTROL, // 32
  SPV_OPERAND_TYPE_ID, // 33
  SPV_OPERAND_TYPE_ID, // 34
  SPV_OPERAND_TYPE_ID, // 35
  SPV_OPERAND_TYPE_ID, // 36
  SPV_OPERAND_TYPE_ID, // 37
  SPV_OPERAND_TYPE_NAMED_MAXIMUM_NUMBER_OF_REGISTERS, // 38
  SPV_OPERAND_TYPE_TYPE_ID, // 39
  SPV_OPERAND_TYPE_RESULT_ID, // 40
  SPV_OPERAND_TYPE_SOURCE_LANGUAGE, // 41
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 42
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 43
  SPV_OPERAND_TYPE_OPTIONAL_LITERAL_STRING, // 44
  SPV_OPERAND_TYPE_ID, // 45
  SPV_OPERAND_TYPE_LITERAL_STRING, // 46
  SPV_OPERAND_TYPE_ID, // 47
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 48
  SPV_OPERAND_TYPE_LITERAL_STRING, // 49
  SPV_OPERAND_TYPE_RESULT_ID, // 50
  SPV_OPERAND_TYPE_LITERAL_STRING, // 51
  SPV_OPERAND_TYPE_ID, // 52
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 53
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 54
  SPV_OPERAND_TYPE_TYPE_ID, // 55
  SPV_OPERAND_TYPE_RESULT_ID, // 56
  SPV_OPERAND_TYPE_ID, // 57
  SPV_OPERAND_TYPE_EXTENSION_INSTRUCTION_NUMBER, // 58
  SPV_OPERAND_TYPE_ADDRESSING_MODEL, // 59
  SPV_OPERAND_TYPE_MEMORY_MODEL, // 60
  SPV_OPERAND_TYPE_EXECUTION_MODEL, // 61
  SPV_OPERAND_TYPE_ID, // 62
  SPV_OPERAND_TYPE_LITERAL_STRING, // 63
  SPV_OPERAND_TYPE_VARIABLE_ID, // 64
  SPV_OPERAND_TYPE_ID, // 65
  SPV_OPERAND_TYPE_EXECUTION_MODE, // 66
  SPV_OPERAND_TYPE_CAPABILITY, // 67
  SPV_OPERAND_TYPE_RESULT_ID, // 68
  SPV_OPERAND_TYPE_RESULT_ID, // 69
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 70
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 71
  SPV_OPERAND_TYPE_RESULT_ID, // 72
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 73
  SPV_OPERAND_TYPE_OPTIONAL_FPENCODING, // 74
  SPV_OPERAND_TYPE_RESULT_ID, // 75
  SPV_OPERAND_TYPE_ID, // 76
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 77
  SPV_OPERAND_TYPE_RESULT_ID, // 78
  SPV_OPERAND_TYPE_ID, // 79
  SPV_OPERAND_TYPE_DIMENSIONALITY, // 80
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 81
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 82
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 83
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 84
  SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT, // 85
  SPV_OPERAND_TYPE_OPTIONAL_ACCESS_QUALIFIER, // 86
  SPV_OPERAND_TYPE_RESULT_ID, // 87
  SPV_OPERAND_TYPE_ID, // 88
  SPV_OPERAND_TYPE_RESULT_ID, // 89
  SPV_OPERAND_TYPE_ID, // 90
  SPV_OPERAND_TYPE_ID, // 91
  SPV_OPERAND_TYPE_RESULT_ID, // 92
  SPV_OPERAND_TYPE_VARIABLE_ID, // 93
  SPV_OPERAND_TYPE_RESULT_ID, // 94
  SPV_OPERAND_TYPE_STORAGE_CLASS, // 95
  SPV_OPERAND_TYPE_ID, // 96
  SPV_OPERAND_TYPE_RESULT_ID, // 97
  SPV_OPERAND_TYPE_ID, // 98
  SPV_OPERAND_TYPE_VARIABLE_ID, // 99
  SPV_OPERAND_TYPE_RESULT_ID, // 100
  SPV_OPERAND_TYPE_ACCESS_QUALIFIER, // 101
  SPV_OPERAND_TYPE_ID, // 102
  SPV_OPERAND_TYPE_STORAGE_CLASS, // 103
  SPV_OPERAND_TYPE_TYPE_ID, // 104
  SPV_OPERAND_TYPE_RESULT_ID, // 105
  SPV_OPERAND_TYPE_TYPED_LITERAL_NUMBER, // 106
  SPV_OPERAND_TYPE_TYPE_ID, // 107
  SPV_OPERAND_TYPE_RESULT_ID, // 108
  SPV_OPERAND_TYPE_VARIABLE_ID, // 109
  SPV_OPERAND_TYPE_TYPE_ID, // 110
  SPV_OPERAND_TYPE_RESULT_ID, // 111
  SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE, // 112
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 113
  SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE, // 114
  SPV_OPERAND_TYPE_TYPE_ID, // 115
  SPV_OPERAND_TYPE_RESULT_ID, // 116
  SPV_OPERAND_TYPE_SPEC_CONSTANT_OP_NUMBER, // 117
  SPV_OPERAND_TYPE_TYPE_ID, // 118
  SPV_OPERAND_TYPE_RESULT_ID, // 119
  SPV_OPERAND_TYPE_FUNCTION_CONTROL, // 120
  SPV_OPERAND_TYPE_ID, // 121
  SPV_OPERAND_TYPE_TYPE_ID, // 122
  SPV_OPERAND_TYPE_RESULT_ID, // 123
  SPV_OPERAND_TYPE_ID, // 124
  SPV_OPERAND_TYPE_VARIABLE_ID, // 125
  SPV_OPERAND_TYPE_TYPE_ID, // 126
  SPV_OPERAND_TYPE_RESULT_ID, // 127
  SPV_OPERAND_TYPE_STORAGE_CLASS, // 128
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 129
  SPV_OPERAND_TYPE_TYPE_ID, // 130
  SPV_OPERAND_TYPE_RESULT_ID, // 131
  SPV_OPERAND_TYPE_ID, // 132
  SPV_OPERAND_TYPE_ID, // 133
  SPV_OPERAND_TYPE_ID, // 134
  SPV_OPERAND_TYPE_TYPE_ID, // 135
  SPV_OPERAND_TYPE_RESULT_ID, // 136
  SPV_OPERAND_TYPE_ID, // 137
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 138
  SPV_OPERAND_TYPE_ID, // 139
  SPV_OPERAND_TYPE_ID, // 140
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 141
  SPV_OPERAND_TYPE_ID, // 142
  SPV_OPERAND_TYPE_ID, // 143
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 144
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 145
  SPV_OPERAND_TYPE_ID, // 146
  SPV_OPERAND_TYPE_ID, // 147
  SPV_OPERAND_TYPE_ID, // 148
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 149
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 150
  SPV_OPERAND_TYPE_TYPE_ID, // 151
  SPV_OPERAND_TYPE_RESULT_ID, // 152
  SPV_OPERAND_TYPE_ID, // 153
  SPV_OPERAND_TYPE_ID, // 154
  SPV_OPERAND_TYPE_VARIABLE_ID, // 155
  SPV_OPERAND_TYPE_TYPE_ID, // 156
  SPV_OPERAND_TYPE_RESULT_ID, // 157
  SPV_OPERAND_TYPE_ID, // 158
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 159
  SPV_OPERAND_TYPE_TYPE_ID, // 160
  SPV_OPERAND_TYPE_RESULT_ID, // 161
  SPV_OPERAND_TYPE_ID, // 162
  SPV_OPERAND_TYPE_ID, // 163
  SPV_OPERAND_TYPE_DECORATION, // 164
  SPV_OPERAND_TYPE_ID, // 165
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 166
  SPV_OPERAND_TYPE_DECORATION, // 167
  SPV_OPERAND_TYPE_ID, // 168
  SPV_OPERAND_TYPE_VARIABLE_ID, // 169
  SPV_OPERAND_TYPE_ID, // 170
  SPV_OPERAND_TYPE_VARIABLE_ID_LITERAL_INTEGER, // 171
  SPV_OPERAND_TYPE_TYPE_ID, // 172
  SPV_OPERAND_TYPE_RESULT_ID, // 173
  SPV_OPERAND_TYPE_ID, // 174
  SPV_OPERAND_TYPE_ID, // 175
  SPV_OPERAND_TYPE_TYPE_ID, // 176
  SPV_OPERAND_TYPE_RESULT_ID, // 177
  SPV_OPERAND_TYPE_ID, // 178
  SPV_OPERAND_TYPE_ID, // 179
  SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER, // 180
  SPV_OPERAND_TYPE_TYPE_ID, // 181
  SPV_OPERAND_TYPE_RESULT_ID, // 182
  SPV_OPERAND_TYPE_ID, // 183
  SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER, // 184
  SPV_OPERAND_TYPE_TYPE_ID, // 185
  SPV_OPERAND_TYPE_RESULT_ID, // 186
  SPV_OPERAND_TYPE_ID, // 187
  SPV_OPERAND_TYPE_ID, // 188
  SPV_OPERAND_TYPE_OPTIONAL_IMAGE, // 189
  SPV_OPERAND_TYPE_TYPE_ID, // 190
  SPV_OPERAND_TYPE_RESULT_ID, // 191
  SPV_OPERAND_TYPE_ID, // 192
  SPV_OPERAND_TYPE_ID, // 193
  SPV_OPERAND_TYPE_IMAGE, // 194
  SPV_OPERAND_TYPE_TYPE_ID, // 195
  SPV_OPERAND_TYPE_RESULT_ID, // 196
  SPV_OPERAND_TYPE_ID, // 197
  SPV_OPERAND_TYPE_ID, // 198
  SPV_OPERAND_TYPE_ID, // 199
  SPV_OPERAND_TYPE_OPTIONAL_IMAGE, // 200
  SPV_OPERAND_TYPE_TYPE_ID, // 201
  SPV_OPERAND_TYPE_RESULT_ID, // 202
  SPV_OPERAND_TYPE_ID, // 203
  SPV_OPERAND_TYPE_ID, // 204
  SPV_OPERAND_TYPE_ID, // 205
  SPV_OPERAND_TYPE_IMAGE, // 206
  SPV_OPERAND_TYPE_ID, // 207
  SPV_OPERAND_TYPE_ID, // 208
  SPV_OPERAND_TYPE_ID, // 209
  SPV_OPERAND_TYPE_OPTIONAL_IMAGE, // 210
  SPV_OPERAND_TYPE_TYPE_ID, // 211
  SPV_OPERAND_TYPE_RESULT_ID, // 212
  SPV_OPERAND_TYPE_ID, // 213
  SPV_OPERAND_TYPE_STORAGE_CLASS, // 214
  SPV_OPERAND_TYPE_TYPE_ID, // 215
  SPV_OPERAND_TYPE_RESULT_ID, // 216
  SPV_OPERAND_TYPE_ID, // 217
  SPV_OPERAND_TYPE_ID, // 218
  SPV_OPERAND_TYPE_ID, // 219
  SPV_OPERAND_TYPE_ID, // 220
  SPV_OPERAND_TYPE_SCOPE_ID, // 221
  SPV_OPERAND_TYPE_SCOPE_ID, // 222
  SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID, // 223
  SPV_OPERAND_TYPE_SCOPE_ID, // 224
  SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID, // 225
  SPV_OPERAND_TYPE_TYPE_ID, // 226
  SPV_OPERAND_TYPE_RESULT_ID, // 227
  SPV_OPERAND_TYPE_ID, // 228
  SPV_OPERAND_TYPE_SCOPE_ID, // 229
  SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID, // 230
  SPV_OPERAND_TYPE_ID, // 231
  SPV_OPERAND_TYPE_SCOPE_ID, // 232
  SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID, // 233
  SPV_OPERAND_TYPE_ID, // 234
  SPV_OPERAND_TYPE_TYPE_ID, // 235
  SPV_OPERAND_TYPE_RESULT_ID, // 236
  SPV_OPERAND_TYPE_ID, // 237
  SPV_OPERAND_TYPE_SCOPE_ID, // 238
  SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID, // 239
  SPV_OPERAND_TYPE_ID, // 240
  SPV_OPERAND_TYPE_TYPE_ID, // 241
  SPV_OPERAND_TYPE_RESULT_ID, // 242
  SPV_OPERAND_TYPE_ID, // 243
  SPV_OPERAND_TYPE_SCOPE_ID, // 244
  SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID, // 245
  SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID, // 246
  SPV_OPERAND_TYPE_ID, // 247
  SPV_OPERAND_TYPE_ID, // 248
  SPV_OPERAND_TYPE_ID, // 249
  SPV_OPERAND_TYPE_ID, // 250
  SPV_OPERAND_TYPE_LOOP_CONTROL, // 251
  SPV_OPERAND_TYPE_ID, // 252
  SPV_OPERAND_TYPE_SELECTION_CONTROL, // 253
  SPV_OPERAND_TYPE_ID, // 254
  SPV_OPERAND_TYPE_ID, // 255
  SPV_OPERAND_TYPE_ID, // 256
  SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER, // 257
  SPV_OPERAND_TYPE_ID, // 258
  SPV_OPERAND_TYPE_ID, // 259
  SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER_ID, // 260
  SPV_OPERAND_TYPE_ID, // 261
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 262
  SPV_OPERAND_TYPE_TYPE_ID, // 263
  SPV_OPERAND_TYPE_RESULT_ID, // 264
  SPV_OPERAND_TYPE_SCOPE_ID, // 265
  SPV_OPERAND_TYPE_ID, // 266
  SPV_OPERAND_TYPE_ID, // 267
  SPV_OPERAND_TYPE_ID, // 268
  SPV_OPERAND_TYPE_ID, // 269
  SPV_OPERAND_TYPE_ID, // 270
  SPV_OPERAND_TYPE_SCOPE_ID, // 271
  SPV_OPERAND_TYPE_ID, // 272
  SPV_OPERAND_TYPE_ID, // 273
  SPV_OPERAND_TYPE_TYPE_ID, // 274
  SPV_OPERAND_TYPE_RESULT_ID, // 275
  SPV_OPERAND_TYPE_SCOPE_ID, // 276
  SPV_OPERAND_TYPE_ID, // 277
  SPV_OPERAND_TYPE_TYPE_ID, // 278
  SPV_OPERAND_TYPE_RESULT_ID, // 279
  SPV_OPERAND_TYPE_SCOPE_ID, // 280
  SPV_OPERAND_TYPE_ID, // 281
  SPV_OPERAND_TYPE_ID, // 282
  SPV_OPERAND_TYPE_TYPE_ID, // 283
  SPV_OPERAND_TYPE_RESULT_ID, // 284
  SPV_OPERAND_TYPE_SCOPE_ID, // 285
  SPV_OPERAND_TYPE_GROUP_OPERATION, // 286
  SPV_OPERAND_TYPE_ID, // 287
  SPV_OPERAND_TYPE_TYPE_ID, // 288
  SPV_OPERAND_TYPE_RESULT_ID, // 289
  SPV_OPERAND_TYPE_ID, // 290
  SPV_OPERAND_TYPE_ID, // 291
  SPV_OPERAND_TYPE_ID, // 292
  SPV_OPERAND_TYPE_ID, // 293
  SPV_OPERAND_TYPE_ID, // 294
  SPV_OPERAND_TYPE_ID, // 295
  SPV_OPERAND_TYPE_ID, // 296
  SPV_OPERAND_TYPE_ID, // 297
  SPV_OPERAND_TYPE_ID, // 298
  SPV_OPERAND_TYPE_ID, // 299
  SPV_OPERAND_TYPE_TYPE_ID, // 300
  SPV_OPERAND_TYPE_RESULT_ID, // 301
  SPV_OPERAND_TYPE_SCOPE_ID, // 302
  SPV_OPERAND_TYPE_ID, // 303
  SPV_OPERAND_TYPE_ID, // 304
  SPV_OPERAND_TYPE_ID, // 305
  SPV_OPERAND_TYPE_ID, // 306
  SPV_OPERAND_TYPE_SCOPE_ID, // 307
  SPV_OPERAND_TYPE_ID, // 308
  SPV_OPERAND_TYPE_ID, // 309
  SPV_OPERAND_TYPE_ID, // 310
  SPV_OPERAND_TYPE_ID, // 311
  SPV_OPERAND_TYPE_TYPE_ID, // 312
  SPV_OPERAND_TYPE_RESULT_ID, // 313
  SPV_OPERAND_TYPE_ID, // 314
  SPV_OPERAND_TYPE_ID, // 315
  SPV_OPERAND_TYPE_ID, // 316
  SPV_OPERAND_TYPE_ID, // 317
  SPV_OPERAND_TYPE_ID, // 318
  SPV_OPERAND_TYPE_ID, // 319
  SPV_OPERAND_TYPE_ID, // 320
  SPV_OPERAND_TYPE_ID, // 321
  SPV_OPERAND_TYPE_ID, // 322
  SPV_OPERAND_TYPE_ID, // 323
  SPV_OPERAND_TYPE_VARIABLE_ID, // 324
  SPV_OPERAND_TYPE_TYPE_ID, // 325
  SPV_OPERAND_TYPE_RESULT_ID, // 326
  SPV_OPERAND_TYPE_ID, // 327
  SPV_OPERAND_TYPE_ID, // 328
  SPV_OPERAND_TYPE_ID, // 329
  SPV_OPERAND_TYPE_ID, // 330
  SPV_OPERAND_TYPE_ID, // 331
  SPV_OPERAND_TYPE_ID, // 332
  SPV_OPERAND_TYPE_SCOPE_ID, // 333
  SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID, // 334
  SPV_OPERAND_TYPE_TYPE_ID, // 335
  SPV_OPERAND_TYPE_RESULT_ID, // 336
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 337
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 338
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 339
  SPV_OPERAND_TYPE_TYPE_ID, // 340
  SPV_OPERAND_TYPE_RESULT_ID, // 341
  SPV_OPERAND_TYPE_SCOPE_ID, // 342
  SPV_OPERAND_TYPE_TYPE_ID, // 343
  SPV_OPERAND_TYPE_RESULT_ID, // 344
  SPV_OPERAND_TYPE_SCOPE_ID, // 345
  SPV_OPERAND_TYPE_GROUP_OPERATION, // 346
  SPV_OPERAND_TYPE_ID, // 347
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 348
  SPV_OPERAND_TYPE_TYPE_ID, // 349
  SPV_OPERAND_TYPE_RESULT_ID, // 350
  SPV_OPERAND_TYPE_ID, // 351
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 352
  SPV_OPERAND_TYPE_TYPE_ID, // 353
  SPV_OPERAND_TYPE_RESULT_ID, // 354
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 355
  SPV_OPERAND_TYPE_RESULT_ID, // 356
  SPV_OPERAND_TYPE_ID, // 357
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 358
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 359
  SPV_OPERAND_TYPE_TYPE_ID, // 360
  SPV_OPERAND_TYPE_RESULT_ID, // 361
  SPV_OPERAND_TYPE_ID, // 362
  SPV_OPERAND_TYPE_ID, // 363
  SPV_OPERAND_TYPE_OPTIONAL_TENSOR_OPERANDS, // 364
  SPV_OPERAND_TYPE_ID, // 365
  SPV_OPERAND_TYPE_ID, // 366
  SPV_OPERAND_TYPE_ID, // 367
  SPV_OPERAND_TYPE_OPTIONAL_TENSOR_OPERANDS, // 368
  SPV_OPERAND_TYPE_TYPE_ID, // 369
  SPV_OPERAND_TYPE_RESULT_ID, // 370
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 371
  SPV_OPERAND_TYPE_ID, // 372
  SPV_OPERAND_TYPE_LITERAL_STRING, // 373
  SPV_OPERAND_TYPE_VARIABLE_ID, // 374
  SPV_OPERAND_TYPE_ID, // 375
  SPV_OPERAND_TYPE_ID, // 376
  SPV_OPERAND_TYPE_VARIABLE_ID, // 377
  SPV_OPERAND_TYPE_RESULT_ID, // 378
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 379
  SPV_OPERAND_TYPE_VARIABLE_ID, // 380
  SPV_OPERAND_TYPE_RESULT_ID, // 381
  SPV_OPERAND_TYPE_STORAGE_CLASS, // 382
  SPV_OPERAND_TYPE_TYPE_ID, // 383
  SPV_OPERAND_TYPE_RESULT_ID, // 384
  SPV_OPERAND_TYPE_STORAGE_CLASS, // 385
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 386
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 387
  SPV_OPERAND_TYPE_TYPE_ID, // 388
  SPV_OPERAND_TYPE_RESULT_ID, // 389
  SPV_OPERAND_TYPE_ID, // 390
  SPV_OPERAND_TYPE_ID, // 391
  SPV_OPERAND_TYPE_ID, // 392
  SPV_OPERAND_TYPE_VARIABLE_ID, // 393
  SPV_OPERAND_TYPE_TYPE_ID, // 394
  SPV_OPERAND_TYPE_RESULT_ID, // 395
  SPV_OPERAND_TYPE_ID, // 396
  SPV_OPERAND_TYPE_ID, // 397
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 398
  SPV_OPERAND_TYPE_ID, // 399
  SPV_OPERAND_TYPE_ID, // 400
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 401
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 402
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 403
  SPV_OPERAND_TYPE_TYPE_ID, // 404
  SPV_OPERAND_TYPE_RESULT_ID, // 405
  SPV_OPERAND_TYPE_SCOPE_ID, // 406
  SPV_OPERAND_TYPE_ID, // 407
  SPV_OPERAND_TYPE_ID, // 408
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 409
  SPV_OPERAND_TYPE_TYPE_ID, // 410
  SPV_OPERAND_TYPE_RESULT_ID, // 411
  SPV_OPERAND_TYPE_ID, // 412
  SPV_OPERAND_TYPE_EXTENSION_INSTRUCTION_NUMBER, // 413
  SPV_OPERAND_TYPE_VARIABLE_ID, // 414
  SPV_OPERAND_TYPE_TYPE_ID, // 415
  SPV_OPERAND_TYPE_RESULT_ID, // 416
  SPV_OPERAND_TYPE_ID, // 417
  SPV_OPERAND_TYPE_ID, // 418
  SPV_OPERAND_TYPE_ID, // 419
  SPV_OPERAND_TYPE_ID, // 420
  SPV_OPERAND_TYPE_ID, // 421
  SPV_OPERAND_TYPE_ID, // 422
  SPV_OPERAND_TYPE_ID, // 423
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 424
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 425
  SPV_OPERAND_TYPE_ID, // 426
  SPV_OPERAND_TYPE_ID, // 427
  SPV_OPERAND_TYPE_ID, // 428
  SPV_OPERAND_TYPE_ID, // 429
  SPV_OPERAND_TYPE_ID, // 430
  SPV_OPERAND_TYPE_ID, // 431
  SPV_OPERAND_TYPE_ID, // 432
  SPV_OPERAND_TYPE_ID, // 433
  SPV_OPERAND_TYPE_ID, // 434
  SPV_OPERAND_TYPE_ID, // 435
  SPV_OPERAND_TYPE_ID, // 436
  SPV_OPERAND_TYPE_TYPE_ID, // 437
  SPV_OPERAND_TYPE_RESULT_ID, // 438
  SPV_OPERAND_TYPE_ID, // 439
  SPV_OPERAND_TYPE_ID, // 440
  SPV_OPERAND_TYPE_OPTIONAL_PACKED_VECTOR_FORMAT, // 441
  SPV_OPERAND_TYPE_TYPE_ID, // 442
  SPV_OPERAND_TYPE_RESULT_ID, // 443
  SPV_OPERAND_TYPE_ID, // 444
  SPV_OPERAND_TYPE_ID, // 445
  SPV_OPERAND_TYPE_ID, // 446
  SPV_OPERAND_TYPE_OPTIONAL_PACKED_VECTOR_FORMAT, // 447
  SPV_OPERAND_TYPE_RESULT_ID, // 448
  SPV_OPERAND_TYPE_ID, // 449
  SPV_OPERAND_TYPE_SCOPE_ID, // 450
  SPV_OPERAND_TYPE_ID, // 451
  SPV_OPERAND_TYPE_ID, // 452
  SPV_OPERAND_TYPE_ID, // 453
  SPV_OPERAND_TYPE_TYPE_ID, // 454
  SPV_OPERAND_TYPE_RESULT_ID, // 455
  SPV_OPERAND_TYPE_ID, // 456
  SPV_OPERAND_TYPE_ID, // 457
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 458
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 459
  SPV_OPERAND_TYPE_ID, // 460
  SPV_OPERAND_TYPE_ID, // 461
  SPV_OPERAND_TYPE_ID, // 462
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 463
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 464
  SPV_OPERAND_TYPE_TYPE_ID, // 465
  SPV_OPERAND_TYPE_RESULT_ID, // 466
  SPV_OPERAND_TYPE_ID, // 467
  SPV_OPERAND_TYPE_ID, // 468
  SPV_OPERAND_TYPE_ID, // 469
  SPV_OPERAND_TYPE_OPTIONAL_COOPERATIVE_MATRIX_OPERANDS, // 470
  SPV_OPERAND_TYPE_ID, // 471
  SPV_OPERAND_TYPE_ID, // 472
  SPV_OPERAND_TYPE_ID, // 473
  SPV_OPERAND_TYPE_ID, // 474
  SPV_OPERAND_TYPE_ID, // 475
  SPV_OPERAND_TYPE_ID, // 476
  SPV_OPERAND_TYPE_ID, // 477
  SPV_OPERAND_TYPE_ID, // 478
  SPV_OPERAND_TYPE_TYPE_ID, // 479
  SPV_OPERAND_TYPE_RESULT_ID, // 480
  SPV_OPERAND_TYPE_ID, // 481
  SPV_OPERAND_TYPE_ID, // 482
  SPV_OPERAND_TYPE_ID, // 483
  SPV_OPERAND_TYPE_ACCESS_SHAPE, // 484
  SPV_OPERAND_TYPE_ID, // 485
  SPV_OPERAND_TYPE_ID, // 486
  SPV_OPERAND_TYPE_ACCESS_SHAPE, // 487
  SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT, // 488
  SPV_OPERAND_TYPE_ID, // 489
  SPV_OPERAND_TYPE_ID, // 490
  SPV_OPERAND_TYPE_TYPE_ID, // 491
  SPV_OPERAND_TYPE_RESULT_ID, // 492
  SPV_OPERAND_TYPE_ID, // 493
  SPV_OPERAND_TYPE_ID, // 494
  SPV_OPERAND_TYPE_ID, // 495
  SPV_OPERAND_TYPE_ID, // 496
  SPV_OPERAND_TYPE_OPTIONAL_IMAGE, // 497
  SPV_OPERAND_TYPE_TYPE_ID, // 498
  SPV_OPERAND_TYPE_RESULT_ID, // 499
  SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER, // 500
  SPV_OPERAND_TYPE_ID, // 501
  SPV_OPERAND_TYPE_ID, // 502
  SPV_OPERAND_TYPE_ID, // 503
  SPV_OPERAND_TYPE_ID, // 504
  SPV_OPERAND_TYPE_ID, // 505
  SPV_OPERAND_TYPE_ID, // 506
  SPV_OPERAND_TYPE_ID, // 507
  SPV_OPERAND_TYPE_ID, // 508
  SPV_OPERAND_TYPE_ID, // 509
  SPV_OPERAND_TYPE_ID, // 510
  SPV_OPERAND_TYPE_ID, // 511
  SPV_OPERAND_TYPE_ID, // 512
  SPV_OPERAND_TYPE_ID, // 513
  SPV_OPERAND_TYPE_ID, // 514
  SPV_OPERAND_TYPE_ID, // 515
  SPV_OPERAND_TYPE_ID, // 516
  SPV_OPERAND_TYPE_ID, // 517
  SPV_OPERAND_TYPE_ID, // 518
  SPV_OPERAND_TYPE_ID, // 519
  SPV_OPERAND_TYPE_ID, // 520
  SPV_OPERAND_TYPE_ID, // 521
  SPV_OPERAND_TYPE_ID, // 522
  SPV_OPERAND_TYPE_ID, // 523
  SPV_OPERAND_TYPE_ID, // 524
  SPV_OPERAND_TYPE_ID, // 525
  SPV_OPERAND_TYPE_ID, // 526
  SPV_OPERAND_TYPE_ID, // 527
  SPV_OPERAND_TYPE_ID, // 528
  SPV_OPERAND_TYPE_ID, // 529
  SPV_OPERAND_TYPE_ID, // 530
  SPV_OPERAND_TYPE_ID, // 531
  SPV_OPERAND_TYPE_ID, // 532
  SPV_OPERAND_TYPE_ID, // 533
  SPV_OPERAND_TYPE_ID, // 534
  SPV_OPERAND_TYPE_ID, // 535
  SPV_OPERAND_TYPE_ID, // 536
  SPV_OPERAND_TYPE_ID, // 537
  SPV_OPERAND_TYPE_ID, // 538
  SPV_OPERAND_TYPE_ID, // 539
  SPV_OPERAND_TYPE_ID, // 540
  SPV_OPERAND_TYPE_ID, // 541
  SPV_OPERAND_TYPE_ID, // 542
  SPV_OPERAND_TYPE_ID, // 543
  SPV_OPERAND_TYPE_ID, // 544
  SPV_OPERAND_TYPE_ID, // 545
  SPV_OPERAND_TYPE_ID, // 546
  SPV_OPERAND_TYPE_ID, // 547
  SPV_OPERAND_TYPE_ID, // 548
  SPV_OPERAND_TYPE_ID, // 549
  SPV_OPERAND_TYPE_ID, // 550
  SPV_OPERAND_TYPE_ID, // 551
  SPV_OPERAND_TYPE_ID, // 552
  SPV_OPERAND_TYPE_ID, // 553
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 554
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 555
  SPV_OPERAND_TYPE_TYPE_ID, // 556
  SPV_OPERAND_TYPE_RESULT_ID, // 557
  SPV_OPERAND_TYPE_ID, // 558
  SPV_OPERAND_TYPE_ID, // 559
  SPV_OPERAND_TYPE_ID, // 560
  SPV_OPERAND_TYPE_ID, // 561
  SPV_OPERAND_TYPE_ID, // 562
  SPV_OPERAND_TYPE_ID, // 563
  SPV_OPERAND_TYPE_ID, // 564
  SPV_OPERAND_TYPE_ID, // 565
  SPV_OPERAND_TYPE_ID, // 566
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 567
  SPV_OPERAND_TYPE_OPTIONAL_COOPERATIVE_MATRIX_OPERANDS, // 568
  SPV_OPERAND_TYPE_ID, // 569
  SPV_OPERAND_TYPE_ID, // 570
  SPV_OPERAND_TYPE_ID, // 571
  SPV_OPERAND_TYPE_ID, // 572
  SPV_OPERAND_TYPE_ID, // 573
  SPV_OPERAND_TYPE_ID, // 574
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 575
  SPV_OPERAND_TYPE_TYPE_ID, // 576
  SPV_OPERAND_TYPE_RESULT_ID, // 577
  SPV_OPERAND_TYPE_ID, // 578
  SPV_OPERAND_TYPE_ID, // 579
  SPV_OPERAND_TYPE_ID, // 580
  SPV_OPERAND_TYPE_ID, // 581
  SPV_OPERAND_TYPE_ID, // 582
  SPV_OPERAND_TYPE_ID, // 583
  SPV_OPERAND_TYPE_ID, // 584
  SPV_OPERAND_TYPE_ID, // 585
  SPV_OPERAND_TYPE_ID, // 586
  SPV_OPERAND_TYPE_ID, // 587
  SPV_OPERAND_TYPE_ID, // 588
  SPV_OPERAND_TYPE_ID, // 589
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 590
  SPV_OPERAND_TYPE_OPTIONAL_COOPERATIVE_MATRIX_OPERANDS, // 591
  SPV_OPERAND_TYPE_ID, // 592
  SPV_OPERAND_TYPE_ID, // 593
  SPV_OPERAND_TYPE_ID, // 594
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 595
  SPV_OPERAND_TYPE_TYPE_ID, // 596
  SPV_OPERAND_TYPE_RESULT_ID, // 597
  SPV_OPERAND_TYPE_ID, // 598
  SPV_OPERAND_TYPE_ID, // 599
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 600
  SPV_OPERAND_TYPE_ID, // 601
  SPV_OPERAND_TYPE_ID, // 602
  SPV_OPERAND_TYPE_ID, // 603
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 604
  SPV_OPERAND_TYPE_ID, // 605
  SPV_OPERAND_TYPE_ID, // 606
  SPV_OPERAND_TYPE_ID, // 607
  SPV_OPERAND_TYPE_ID, // 608
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 609
  SPV_OPERAND_TYPE_ID, // 610
  SPV_OPERAND_TYPE_ID, // 611
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 612
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 613
  SPV_OPERAND_TYPE_ID, // 614
  SPV_OPERAND_TYPE_ID, // 615
  SPV_OPERAND_TYPE_ID, // 616
  SPV_OPERAND_TYPE_ID, // 617
  SPV_OPERAND_TYPE_ID, // 618
  SPV_OPERAND_TYPE_ID, // 619
  SPV_OPERAND_TYPE_ID, // 620
  SPV_OPERAND_TYPE_ID, // 621
  SPV_OPERAND_TYPE_ID, // 622
  SPV_OPERAND_TYPE_ID, // 623
  SPV_OPERAND_TYPE_ID, // 624
  SPV_OPERAND_TYPE_ID, // 625
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 626
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 627
  SPV_OPERAND_TYPE_ID, // 628
  SPV_OPERAND_TYPE_ID, // 629
  SPV_OPERAND_TYPE_ID, // 630
  SPV_OPERAND_TYPE_ID, // 631
  SPV_OPERAND_TYPE_ID, // 632
  SPV_OPERAND_TYPE_ID, // 633
  SPV_OPERAND_TYPE_ID, // 634
  SPV_OPERAND_TYPE_ID, // 635
  SPV_OPERAND_TYPE_ID, // 636
  SPV_OPERAND_TYPE_ID, // 637
  SPV_OPERAND_TYPE_ID, // 638
  SPV_OPERAND_TYPE_ID, // 639
  SPV_OPERAND_TYPE_ID, // 640
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 641
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 642
  SPV_OPERAND_TYPE_RESULT_ID, // 643
  SPV_OPERAND_TYPE_ID, // 644
  SPV_OPERAND_TYPE_SCOPE_ID, // 645
  SPV_OPERAND_TYPE_ID, // 646
  SPV_OPERAND_TYPE_ID, // 647
  SPV_OPERAND_TYPE_TYPE_ID, // 648
  SPV_OPERAND_TYPE_RESULT_ID, // 649
  SPV_OPERAND_TYPE_ID, // 650
  SPV_OPERAND_TYPE_ID, // 651
  SPV_OPERAND_TYPE_ID, // 652
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 653
  SPV_OPERAND_TYPE_ID, // 654
  SPV_OPERAND_TYPE_ID, // 655
  SPV_OPERAND_TYPE_ID, // 656
  SPV_OPERAND_TYPE_ID, // 657
  SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, // 658
  SPV_OPERAND_TYPE_TYPE_ID, // 659
  SPV_OPERAND_TYPE_RESULT_ID, // 660
  SPV_OPERAND_TYPE_ID, // 661
  SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE, // 662
  SPV_OPERAND_TYPE_ID, // 663
  SPV_OPERAND_TYPE_TYPE_ID, // 664
  SPV_OPERAND_TYPE_RESULT_ID, // 665
  SPV_OPERAND_TYPE_ID, // 666
  SPV_OPERAND_TYPE_ID, // 667
  SPV_OPERAND_TYPE_ID, // 668
  SPV_OPERAND_TYPE_MEMORY_ACCESS, // 669
  SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS, // 670
  SPV_OPERAND_TYPE_ID, // 671
  SPV_OPERAND_TYPE_ID, // 672
  SPV_OPERAND_TYPE_ID, // 673
  SPV_OPERAND_TYPE_MEMORY_ACCESS, // 674
  SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS, // 675
  SPV_OPERAND_TYPE_RESULT_ID, // 676
  SPV_OPERAND_TYPE_ID, // 677
  SPV_OPERAND_TYPE_ID, // 678
  SPV_OPERAND_TYPE_VARIABLE_ID, // 679
  SPV_OPERAND_TYPE_TYPE_ID, // 680
  SPV_OPERAND_TYPE_RESULT_ID, // 681
  SPV_OPERAND_TYPE_ID, // 682
  SPV_OPERAND_TYPE_ID, // 683
  SPV_OPERAND_TYPE_ID, // 684
  SPV_OPERAND_TYPE_ID, // 685
  SPV_OPERAND_TYPE_OPTIONAL_RAW_ACCESS_CHAIN_OPERANDS, // 686
  SPV_OPERAND_TYPE_ID, // 687
  SPV_OPERAND_TYPE_ID, // 688
  SPV_OPERAND_TYPE_ID, // 689
  SPV_OPERAND_TYPE_ID, // 690
  SPV_OPERAND_TYPE_ID, // 691
  SPV_OPERAND_TYPE_TYPE_ID, // 692
  SPV_OPERAND_TYPE_RESULT_ID, // 693
  SPV_OPERAND_TYPE_ID, // 694
  SPV_OPERAND_TYPE_ID, // 695
  SPV_OPERAND_TYPE_LITERAL_STRING, // 696
  SPV_OPERAND_TYPE_LITERAL_STRING, // 697
  SPV_OPERAND_TYPE_TYPE_ID, // 698
  SPV_OPERAND_TYPE_RESULT_ID, // 699
  SPV_OPERAND_TYPE_ID, // 700
  SPV_OPERAND_TYPE_ID, // 701
  SPV_OPERAND_TYPE_ID, // 702
  SPV_OPERAND_TYPE_ID, // 703
  SPV_OPERAND_TYPE_ID, // 704
  SPV_OPERAND_TYPE_ID, // 705
  SPV_OPERAND_TYPE_ID, // 706
  SPV_OPERAND_TYPE_TYPE_ID, // 707
  SPV_OPERAND_TYPE_RESULT_ID, // 708
  SPV_OPERAND_TYPE_ID, // 709
  SPV_OPERAND_TYPE_ID, // 710
  SPV_OPERAND_TYPE_ID, // 711
  SPV_OPERAND_TYPE_ID, // 712
  SPV_OPERAND_TYPE_ID, // 713
  SPV_OPERAND_TYPE_ID, // 714
  SPV_OPERAND_TYPE_ID, // 715
  SPV_OPERAND_TYPE_ID, // 716
  SPV_OPERAND_TYPE_TYPE_ID, // 717
  SPV_OPERAND_TYPE_RESULT_ID, // 718
  SPV_OPERAND_TYPE_ID, // 719
  SPV_OPERAND_TYPE_ID, // 720
  SPV_OPERAND_TYPE_ID, // 721
  SPV_OPERAND_TYPE_ID, // 722
  SPV_OPERAND_TYPE_ID, // 723
  SPV_OPERAND_TYPE_ID, // 724
  SPV_OPERAND_TYPE_ID, // 725
  SPV_OPERAND_TYPE_ID, // 726
  SPV_OPERAND_TYPE_ID, // 727
  SPV_OPERAND_TYPE_ID, // 728
  SPV_OPERAND_TYPE_ID, // 729
  SPV_OPERAND_TYPE_TYPE_ID, // 730
  SPV_OPERAND_TYPE_RESULT_ID, // 731
  SPV_OPERAND_TYPE_ID, // 732
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 733
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 734
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 735
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 736
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 737
  SPV_OPERAND_TYPE_TYPE_ID, // 738
  SPV_OPERAND_TYPE_RESULT_ID, // 739
  SPV_OPERAND_TYPE_ID, // 740
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 741
  SPV_OPERAND_TYPE_ID, // 742
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 743
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 744
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 745
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 746
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 747
  SPV_OPERAND_TYPE_TYPE_ID, // 748
  SPV_OPERAND_TYPE_RESULT_ID, // 749
  SPV_OPERAND_TYPE_ID, // 750
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 751
  SPV_OPERAND_TYPE_ID, // 752
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 753
  SPV_OPERAND_TYPE_VARIABLE_ID, // 754
  SPV_OPERAND_TYPE_TYPE_ID, // 755
  SPV_OPERAND_TYPE_RESULT_ID, // 756
  SPV_OPERAND_TYPE_ID, // 757
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 758
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 759
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 760
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 761
  SPV_OPERAND_TYPE_TYPE_ID, // 762
  SPV_OPERAND_TYPE_RESULT_ID, // 763
  SPV_OPERAND_TYPE_ID, // 764
  SPV_OPERAND_TYPE_ID, // 765
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 766
  SPV_OPERAND_TYPE_ID, // 767
  SPV_OPERAND_TYPE_ID, // 768
  SPV_OPERAND_TYPE_ID, // 769
  SPV_OPERAND_TYPE_ID, // 770
  SPV_OPERAND_TYPE_ID, // 771
  SPV_OPERAND_TYPE_ID, // 772
  SPV_OPERAND_TYPE_ID, // 773
  SPV_OPERAND_TYPE_ID, // 774
  SPV_OPERAND_TYPE_ID, // 775
  SPV_OPERAND_TYPE_ID, // 776
  SPV_OPERAND_TYPE_ID, // 777
  SPV_OPERAND_TYPE_ID, // 778
  SPV_OPERAND_TYPE_ID, // 779
  SPV_OPERAND_TYPE_ID, // 780
  SPV_OPERAND_TYPE_ID, // 781
  SPV_OPERAND_TYPE_ID, // 782
  SPV_OPERAND_TYPE_ID, // 783
  SPV_OPERAND_TYPE_ID, // 784
  SPV_OPERAND_TYPE_ID, // 785
  SPV_OPERAND_TYPE_TYPE_ID, // 786
  SPV_OPERAND_TYPE_RESULT_ID, // 787
  SPV_OPERAND_TYPE_ID, // 788
  SPV_OPERAND_TYPE_ID, // 789
  SPV_OPERAND_TYPE_ID, // 790
  SPV_OPERAND_TYPE_ID, // 791
  SPV_OPERAND_TYPE_OPTIONAL_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS, // 792
  SPV_OPERAND_TYPE_ID, // 793
  SPV_OPERAND_TYPE_EXECUTION_MODEL, // 794
  SPV_OPERAND_TYPE_ID, // 795
  SPV_OPERAND_TYPE_LITERAL_STRING, // 796
  SPV_OPERAND_TYPE_VARIABLE_ID, // 797
  SPV_OPERAND_TYPE_ID, // 798
  SPV_OPERAND_TYPE_CAPABILITY, // 799
  SPV_OPERAND_TYPE_TYPE_ID, // 800
  SPV_OPERAND_TYPE_RESULT_ID, // 801
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 802
  SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER, // 803
  SPV_OPERAND_TYPE_TYPE_ID, // 804
  SPV_OPERAND_TYPE_RESULT_ID, // 805
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 806
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 807
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 808
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 809
  SPV_OPERAND_TYPE_TYPE_ID, // 810
  SPV_OPERAND_TYPE_RESULT_ID, // 811
  SPV_OPERAND_TYPE_VARIABLE_CAPABILITY, // 812
  SPV_OPERAND_TYPE_TYPE_ID, // 813
  SPV_OPERAND_TYPE_RESULT_ID, // 814
  SPV_OPERAND_TYPE_ID, // 815
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 816
  SPV_OPERAND_TYPE_ID, // 817
  SPV_OPERAND_TYPE_ID, // 818
  SPV_OPERAND_TYPE_ID, // 819
  SPV_OPERAND_TYPE_ID, // 820
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 821
  SPV_OPERAND_TYPE_ID, // 822
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 823
  SPV_OPERAND_TYPE_VARIABLE_ID, // 824
  SPV_OPERAND_TYPE_ID, // 825
  SPV_OPERAND_TYPE_ID, // 826
  SPV_OPERAND_TYPE_ID, // 827
  SPV_OPERAND_TYPE_ID, // 828
  SPV_OPERAND_TYPE_ID, // 829
  SPV_OPERAND_TYPE_ID, // 830
  SPV_OPERAND_TYPE_ID, // 831
  SPV_OPERAND_TYPE_ID, // 832
  SPV_OPERAND_TYPE_ID, // 833
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 834
  SPV_OPERAND_TYPE_ID, // 835
  SPV_OPERAND_TYPE_ID, // 836
  SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING, // 837
  SPV_OPERAND_TYPE_ID, // 838
  SPV_OPERAND_TYPE_STORAGE_CLASS, // 839
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 840
  SPV_OPERAND_TYPE_ID, // 841
  SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER, // 842
  SPV_OPERAND_TYPE_ID, // 843
  SPV_OPERAND_TYPE_ID, // 844
  SPV_OPERAND_TYPE_ID, // 845
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 846
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 847
  SPV_OPERAND_TYPE_ID, // 848
  SPV_OPERAND_TYPE_ID, // 849
  SPV_OPERAND_TYPE_ID, // 850
  SPV_OPERAND_TYPE_ID, // 851
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 852
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 853
  SPV_OPERAND_TYPE_ID, // 854
  SPV_OPERAND_TYPE_ID, // 855
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 856
  SPV_OPERAND_TYPE_VARIABLE_ID, // 857
  SPV_OPERAND_TYPE_ID, // 858
  SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE, // 859
  SPV_OPERAND_TYPE_ID, // 860
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 861
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 862
  SPV_OPERAND_TYPE_ID, // 863
  SPV_OPERAND_TYPE_ID, // 864
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 865
  SPV_OPERAND_TYPE_VARIABLE_ID, // 866
  SPV_OPERAND_TYPE_ID, // 867
  SPV_OPERAND_TYPE_ID, // 868
  SPV_OPERAND_TYPE_ID, // 869
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 870
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 871
  SPV_OPERAND_TYPE_ID, // 872
  SPV_OPERAND_TYPE_ID, // 873
  SPV_OPERAND_TYPE_ID, // 874
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 875
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 876
  SPV_OPERAND_TYPE_ID, // 877
  SPV_OPERAND_TYPE_ID, // 878
  SPV_OPERAND_TYPE_ID, // 879
  SPV_OPERAND_TYPE_ID, // 880
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 881
  SPV_OPERAND_TYPE_ID, // 882
  SPV_OPERAND_TYPE_ID, // 883
  SPV_OPERAND_TYPE_ID, // 884
  SPV_OPERAND_TYPE_ID, // 885
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 886
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 887
  SPV_OPERAND_TYPE_ID, // 888
  SPV_OPERAND_TYPE_ID, // 889
  SPV_OPERAND_TYPE_ID, // 890
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 891
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 892
  SPV_OPERAND_TYPE_ID, // 893
  SPV_OPERAND_TYPE_ID, // 894
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 895
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 896
  SPV_OPERAND_TYPE_VARIABLE_ID, // 897
  SPV_OPERAND_TYPE_ID, // 898
  SPV_OPERAND_TYPE_ID, // 899
  SPV_OPERAND_TYPE_ID, // 900
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 901
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 902
  SPV_OPERAND_TYPE_ID, // 903
  SPV_OPERAND_TYPE_ID, // 904
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 905
  SPV_OPERAND_TYPE_ID, // 906
  SPV_OPERAND_TYPE_ID, // 907
  SPV_OPERAND_TYPE_ID, // 908
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 909
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 910
  SPV_OPERAND_TYPE_ID, // 911
  SPV_OPERAND_TYPE_ID, // 912
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 913
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 914
  SPV_OPERAND_TYPE_ID, // 915
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 916
  SPV_OPERAND_TYPE_ID, // 917
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 918
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 919
  SPV_OPERAND_TYPE_ID, // 920
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 921
  SPV_OPERAND_TYPE_ID, // 922
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 923
  SPV_OPERAND_TYPE_ID, // 924
  SPV_OPERAND_TYPE_ID, // 925
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 926
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 927
  SPV_OPERAND_TYPE_ID, // 928
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 929
  SPV_OPERAND_TYPE_ID, // 930
  SPV_OPERAND_TYPE_ID, // 931
  SPV_OPERAND_TYPE_ID, // 932
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 933
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 934
  SPV_OPERAND_TYPE_ID, // 935
  SPV_OPERAND_TYPE_OPTIONAL_LITERAL_INTEGER, // 936
  SPV_OPERAND_TYPE_DEBUG_OPERATION, // 937
  SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER, // 938
  SPV_OPERAND_TYPE_ID, // 939
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 940
  SPV_OPERAND_TYPE_ID, // 941
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 942
  SPV_OPERAND_TYPE_ID, // 943
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 944
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 945
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 946
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 947
  SPV_OPERAND_TYPE_ID, // 948
  SPV_OPERAND_TYPE_ID, // 949
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 950
  SPV_OPERAND_TYPE_ID, // 951
  SPV_OPERAND_TYPE_ID, // 952
  SPV_OPERAND_TYPE_ID, // 953
  SPV_OPERAND_TYPE_ID, // 954
  SPV_OPERAND_TYPE_ID, // 955
  SPV_OPERAND_TYPE_ID, // 956
  SPV_OPERAND_TYPE_ID, // 957
  SPV_OPERAND_TYPE_ID, // 958
  SPV_OPERAND_TYPE_VARIABLE_ID, // 959
  SPV_OPERAND_TYPE_ID, // 960
  SPV_OPERAND_TYPE_ID, // 961
  SPV_OPERAND_TYPE_ID, // 962
  SPV_OPERAND_TYPE_ID, // 963
  SPV_OPERAND_TYPE_ID, // 964
  SPV_OPERAND_TYPE_ID, // 965
  SPV_OPERAND_TYPE_ID, // 966
  SPV_OPERAND_TYPE_ID, // 967
  SPV_OPERAND_TYPE_ID, // 968
  SPV_OPERAND_TYPE_VARIABLE_ID, // 969
  SPV_OPERAND_TYPE_ID, // 970
  SPV_OPERAND_TYPE_ID, // 971
  SPV_OPERAND_TYPE_ID, // 972
  SPV_OPERAND_TYPE_ID, // 973
  SPV_OPERAND_TYPE_ID, // 974
  SPV_OPERAND_TYPE_ID, // 975
  SPV_OPERAND_TYPE_ID, // 976
  SPV_OPERAND_TYPE_ID, // 977
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 978
  SPV_OPERAND_TYPE_ID, // 979
  SPV_OPERAND_TYPE_ID, // 980
  SPV_OPERAND_TYPE_ID, // 981
  SPV_OPERAND_TYPE_ID, // 982
  SPV_OPERAND_TYPE_VARIABLE_ID, // 983
  SPV_OPERAND_TYPE_ID, // 984
  SPV_OPERAND_TYPE_ID, // 985
  SPV_OPERAND_TYPE_ID, // 986
  SPV_OPERAND_TYPE_ID, // 987
  SPV_OPERAND_TYPE_ID, // 988
  SPV_OPERAND_TYPE_ID, // 989
  SPV_OPERAND_TYPE_ID, // 990
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 991
  SPV_OPERAND_TYPE_ID, // 992
  SPV_OPERAND_TYPE_ID, // 993
  SPV_OPERAND_TYPE_ID, // 994
  SPV_OPERAND_TYPE_VARIABLE_ID, // 995
  SPV_OPERAND_TYPE_ID, // 996
  SPV_OPERAND_TYPE_ID, // 997
  SPV_OPERAND_TYPE_ID, // 998
  SPV_OPERAND_TYPE_ID, // 999
  SPV_OPERAND_TYPE_ID, // 1000
  SPV_OPERAND_TYPE_ID, // 1001
  SPV_OPERAND_TYPE_ID, // 1002
  SPV_OPERAND_TYPE_ID, // 1003
  SPV_OPERAND_TYPE_ID, // 1004
  SPV_OPERAND_TYPE_ID, // 1005
  SPV_OPERAND_TYPE_ID, // 1006
  SPV_OPERAND_TYPE_ID, // 1007
  SPV_OPERAND_TYPE_ID, // 1008
  SPV_OPERAND_TYPE_ID, // 1009
  SPV_OPERAND_TYPE_ID, // 1010
  SPV_OPERAND_TYPE_ID, // 1011
  SPV_OPERAND_TYPE_ID, // 1012
  SPV_OPERAND_TYPE_ID, // 1013
  SPV_OPERAND_TYPE_ID, // 1014
  SPV_OPERAND_TYPE_ID, // 1015
  SPV_OPERAND_TYPE_ID, // 1016
  SPV_OPERAND_TYPE_ID, // 1017
  SPV_OPERAND_TYPE_ID, // 1018
  SPV_OPERAND_TYPE_ID, // 1019
  SPV_OPERAND_TYPE_ID, // 1020
  SPV_OPERAND_TYPE_ID, // 1021
  SPV_OPERAND_TYPE_ID, // 1022
  SPV_OPERAND_TYPE_ID, // 1023
  SPV_OPERAND_TYPE_ID, // 1024
  SPV_OPERAND_TYPE_ID, // 1025
  SPV_OPERAND_TYPE_ID, // 1026
  SPV_OPERAND_TYPE_ID, // 1027
  SPV_OPERAND_TYPE_ID, // 1028
  SPV_OPERAND_TYPE_ID, // 1029
  SPV_OPERAND_TYPE_ID, // 1030
  SPV_OPERAND_TYPE_ID, // 1031
  SPV_OPERAND_TYPE_ID, // 1032
  SPV_OPERAND_TYPE_ID, // 1033
  SPV_OPERAND_TYPE_ID, // 1034
  SPV_OPERAND_TYPE_ID, // 1035
  SPV_OPERAND_TYPE_ID, // 1036
  SPV_OPERAND_TYPE_ID, // 1037
  SPV_OPERAND_TYPE_ID, // 1038
  SPV_OPERAND_TYPE_ID, // 1039
  SPV_OPERAND_TYPE_ID, // 1040
  SPV_OPERAND_TYPE_ID, // 1041
  SPV_OPERAND_TYPE_ID, // 1042
  SPV_OPERAND_TYPE_ID, // 1043
  SPV_OPERAND_TYPE_ID, // 1044
  SPV_OPERAND_TYPE_ID, // 1045
  SPV_OPERAND_TYPE_ID, // 1046
  SPV_OPERAND_TYPE_ID, // 1047
  SPV_OPERAND_TYPE_ID, // 1048
  SPV_OPERAND_TYPE_ID, // 1049
  SPV_OPERAND_TYPE_ID, // 1050
  SPV_OPERAND_TYPE_ID, // 1051
  SPV_OPERAND_TYPE_ID, // 1052
  SPV_OPERAND_TYPE_ID, // 1053
  SPV_OPERAND_TYPE_ID, // 1054
  SPV_OPERAND_TYPE_ID, // 1055
  SPV_OPERAND_TYPE_ID, // 1056
  SPV_OPERAND_TYPE_ID, // 1057
  SPV_OPERAND_TYPE_ID, // 1058
  SPV_OPERAND_TYPE_ID, // 1059
  SPV_OPERAND_TYPE_ID, // 1060
  SPV_OPERAND_TYPE_ID, // 1061
  SPV_OPERAND_TYPE_ID, // 1062
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1063
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1064
  SPV_OPERAND_TYPE_ID, // 1065
  SPV_OPERAND_TYPE_SOURCE_LANGUAGE, // 1066
  SPV_OPERAND_TYPE_ID, // 1067
  SPV_OPERAND_TYPE_ID, // 1068
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING, // 1069
  SPV_OPERAND_TYPE_ID, // 1070
  SPV_OPERAND_TYPE_STORAGE_CLASS, // 1071
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1072
  SPV_OPERAND_TYPE_ID, // 1073
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER, // 1074
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1075
  SPV_OPERAND_TYPE_ID, // 1076
  SPV_OPERAND_TYPE_VARIABLE_ID, // 1077
  SPV_OPERAND_TYPE_ID, // 1078
  SPV_OPERAND_TYPE_ID, // 1079
  SPV_OPERAND_TYPE_ID, // 1080
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1081
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1082
  SPV_OPERAND_TYPE_ID, // 1083
  SPV_OPERAND_TYPE_ID, // 1084
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1085
  SPV_OPERAND_TYPE_VARIABLE_ID, // 1086
  SPV_OPERAND_TYPE_ID, // 1087
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE, // 1088
  SPV_OPERAND_TYPE_ID, // 1089
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1090
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1091
  SPV_OPERAND_TYPE_ID, // 1092
  SPV_OPERAND_TYPE_ID, // 1093
  SPV_OPERAND_TYPE_ID, // 1094
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1095
  SPV_OPERAND_TYPE_VARIABLE_ID, // 1096
  SPV_OPERAND_TYPE_ID, // 1097
  SPV_OPERAND_TYPE_ID, // 1098
  SPV_OPERAND_TYPE_ID, // 1099
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1100
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1101
  SPV_OPERAND_TYPE_ID, // 1102
  SPV_OPERAND_TYPE_ID, // 1103
  SPV_OPERAND_TYPE_ID, // 1104
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1105
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 1106
  SPV_OPERAND_TYPE_ID, // 1107
  SPV_OPERAND_TYPE_ID, // 1108
  SPV_OPERAND_TYPE_ID, // 1109
  SPV_OPERAND_TYPE_ID, // 1110
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1111
  SPV_OPERAND_TYPE_ID, // 1112
  SPV_OPERAND_TYPE_ID, // 1113
  SPV_OPERAND_TYPE_ID, // 1114
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1115
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1116
  SPV_OPERAND_TYPE_ID, // 1117
  SPV_OPERAND_TYPE_ID, // 1118
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1119
  SPV_OPERAND_TYPE_ID, // 1120
  SPV_OPERAND_TYPE_ID, // 1121
  SPV_OPERAND_TYPE_ID, // 1122
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1123
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1124
  SPV_OPERAND_TYPE_ID, // 1125
  SPV_OPERAND_TYPE_ID, // 1126
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1127
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1128
  SPV_OPERAND_TYPE_ID, // 1129
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 1130
  SPV_OPERAND_TYPE_ID, // 1131
  SPV_OPERAND_TYPE_ID, // 1132
  SPV_OPERAND_TYPE_ID, // 1133
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1134
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1135
  SPV_OPERAND_TYPE_ID, // 1136
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1137
  SPV_OPERAND_TYPE_OPTIONAL_LITERAL_INTEGER, // 1138
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION, // 1139
  SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER, // 1140
  SPV_OPERAND_TYPE_ID, // 1141
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY, // 1142
  SPV_OPERAND_TYPE_ID, // 1143
  SPV_OPERAND_TYPE_ID, // 1144
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1145
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1146
  SPV_OPERAND_TYPE_ID, // 1147
  SPV_OPERAND_TYPE_ID, // 1148
  SPV_OPERAND_TYPE_ID, // 1149
  SPV_OPERAND_TYPE_ID, // 1150
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1151
  SPV_OPERAND_TYPE_ID, // 1152
  SPV_OPERAND_TYPE_ID, // 1153
  SPV_OPERAND_TYPE_ID, // 1154
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1155
  SPV_OPERAND_TYPE_ID, // 1156
  SPV_OPERAND_TYPE_ID, // 1157
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1158
  SPV_OPERAND_TYPE_ID, // 1159
  SPV_OPERAND_TYPE_ID, // 1160
  SPV_OPERAND_TYPE_ID, // 1161
  SPV_OPERAND_TYPE_FP_ROUNDING_MODE, // 1162
};
