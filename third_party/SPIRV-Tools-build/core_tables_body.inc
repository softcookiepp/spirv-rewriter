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
    case Extension::kSPV_EXT_cooperative_vector: return IR(1265, 27);
    case Extension::kSPV_EXT_demote_to_helper_invocation: return IR(1292, 36);
    case Extension::kSPV_EXT_descriptor_heap: return IR(1328, 24);
    case Extension::kSPV_EXT_descriptor_indexing: return IR(1352, 28);
    case Extension::kSPV_EXT_float8: return IR(1380, 15);
    case Extension::kSPV_EXT_fragment_fully_covered: return IR(1395, 31);
    case Extension::kSPV_EXT_fragment_invocation_density: return IR(1426, 36);
    case Extension::kSPV_EXT_fragment_shader_interlock: return IR(1462, 34);
    case Extension::kSPV_EXT_long_vector: return IR(1496, 20);
    case Extension::kSPV_EXT_mesh_shader: return IR(1516, 20);
    case Extension::kSPV_EXT_ocp_microscaling_types: return IR(1536, 31);
    case Extension::kSPV_EXT_opacity_micromap: return IR(1567, 25);
    case Extension::kSPV_EXT_optnone: return IR(1592, 16);
    case Extension::kSPV_EXT_physical_storage_buffer: return IR(1608, 32);
    case Extension::kSPV_EXT_relaxed_printf_string_address_space: return IR(1640, 44);
    case Extension::kSPV_EXT_replicated_composites: return IR(1684, 30);
    case Extension::kSPV_EXT_shader_64bit_indexing: return IR(1714, 30);
    case Extension::kSPV_EXT_shader_atomic_float16_add: return IR(1744, 34);
    case Extension::kSPV_EXT_shader_atomic_float_add: return IR(1778, 32);
    case Extension::kSPV_EXT_shader_atomic_float_min_max: return IR(1810, 36);
    case Extension::kSPV_EXT_shader_early_and_late_fragment_tests: return IR(1846, 45);
    case Extension::kSPV_EXT_shader_image_int64: return IR(1891, 27);
    case Extension::kSPV_EXT_shader_invocation_reorder: return IR(1918, 34);
    case Extension::kSPV_EXT_shader_stencil_export: return IR(1952, 30);
    case Extension::kSPV_EXT_shader_subgroup_partitioned: return IR(1982, 36);
    case Extension::kSPV_EXT_shader_tile_image: return IR(2018, 26);
    case Extension::kSPV_EXT_shader_viewport_index_layer: return IR(2044, 36);
    case Extension::kSPV_EXT_split_barrier: return IR(2080, 22);
    case Extension::kSPV_GOOGLE_decorate_string: return IR(2102, 27);
    case Extension::kSPV_GOOGLE_hlsl_functionality1: return IR(2129, 31);
    case Extension::kSPV_GOOGLE_user_type: return IR(2160, 21);
    case Extension::kSPV_INTEL_16bit_atomics: return IR(2181, 24);
    case Extension::kSPV_INTEL_2d_block_io: return IR(2205, 22);
    case Extension::kSPV_INTEL_arbitrary_precision_fixed_point: return IR(2227, 42);
    case Extension::kSPV_INTEL_arbitrary_precision_floating_point: return IR(2269, 45);
    case Extension::kSPV_INTEL_arbitrary_precision_integers: return IR(2314, 39);
    case Extension::kSPV_INTEL_bfloat16_conversion: return IR(2353, 30);
    case Extension::kSPV_INTEL_bindless_images: return IR(2383, 26);
    case Extension::kSPV_INTEL_blocking_pipes: return IR(2409, 25);
    case Extension::kSPV_INTEL_cache_controls: return IR(2434, 25);
    case Extension::kSPV_INTEL_debug_module: return IR(2459, 23);
    case Extension::kSPV_INTEL_device_barrier: return IR(2482, 25);
    case Extension::kSPV_INTEL_device_side_avc_motion_estimation: return IR(2507, 44);
    case Extension::kSPV_INTEL_float_controls2: return IR(2551, 26);
    case Extension::kSPV_INTEL_fp_conversions: return IR(2577, 25);
    case Extension::kSPV_INTEL_fp_fast_math_mode: return IR(2602, 28);
    case Extension::kSPV_INTEL_fp_max_error: return IR(2630, 23);
    case Extension::kSPV_INTEL_fpga_argument_interfaces: return IR(2653, 35);
    case Extension::kSPV_INTEL_fpga_buffer_location: return IR(2688, 31);
    case Extension::kSPV_INTEL_fpga_cluster_attributes: return IR(2719, 34);
    case Extension::kSPV_INTEL_fpga_dsp_control: return IR(2753, 27);
    case Extension::kSPV_INTEL_fpga_invocation_pipelining_attributes: return IR(2780, 48);
    case Extension::kSPV_INTEL_fpga_latency_control: return IR(2828, 31);
    case Extension::kSPV_INTEL_fpga_loop_controls: return IR(2859, 29);
    case Extension::kSPV_INTEL_fpga_memory_accesses: return IR(2888, 31);
    case Extension::kSPV_INTEL_fpga_memory_attributes: return IR(2919, 33);
    case Extension::kSPV_INTEL_fpga_reg: return IR(2952, 19);
    case Extension::kSPV_INTEL_function_pointers: return IR(2971, 28);
    case Extension::kSPV_INTEL_function_variants: return IR(2999, 28);
    case Extension::kSPV_INTEL_global_variable_fpga_decorations: return IR(3027, 43);
    case Extension::kSPV_INTEL_global_variable_host_access: return IR(3070, 38);
    case Extension::kSPV_INTEL_inline_assembly: return IR(3108, 26);
    case Extension::kSPV_INTEL_int4: return IR(3134, 15);
    case Extension::kSPV_INTEL_io_pipes: return IR(3149, 19);
    case Extension::kSPV_INTEL_kernel_attributes: return IR(3168, 28);
    case Extension::kSPV_INTEL_long_composites: return IR(3196, 26);
    case Extension::kSPV_INTEL_loop_fuse: return IR(3222, 20);
    case Extension::kSPV_INTEL_masked_gather_scatter: return IR(3242, 32);
    case Extension::kSPV_INTEL_maximum_registers: return IR(3274, 28);
    case Extension::kSPV_INTEL_media_block_io: return IR(3302, 25);
    case Extension::kSPV_INTEL_memory_access_aliasing: return IR(3327, 33);
    case Extension::kSPV_INTEL_optnone: return IR(3360, 18);
    case Extension::kSPV_INTEL_pause: return IR(3378, 16);
    case Extension::kSPV_INTEL_predicated_io: return IR(3394, 24);
    case Extension::kSPV_INTEL_rounded_divide_sqrt: return IR(3418, 30);
    case Extension::kSPV_INTEL_runtime_aligned: return IR(3448, 26);
    case Extension::kSPV_INTEL_shader_integer_functions2: return IR(3474, 36);
    case Extension::kSPV_INTEL_split_barrier: return IR(3510, 24);
    case Extension::kSPV_INTEL_subgroup_bitcast_shuffle: return IR(3534, 35);
    case Extension::kSPV_INTEL_subgroup_buffer_prefetch: return IR(3569, 35);
    case Extension::kSPV_INTEL_subgroup_matrix_multiply_accumulate: return IR(3604, 46);
    case Extension::kSPV_INTEL_subgroup_matrix_multiply_accumulate_float4: return IR(3650, 53);
    case Extension::kSPV_INTEL_subgroup_matrix_multiply_accumulate_float8: return IR(3703, 53);
    case Extension::kSPV_INTEL_subgroups: return IR(3756, 20);
    case Extension::kSPV_INTEL_task_sequence: return IR(3776, 24);
    case Extension::kSPV_INTEL_tensor_float32_conversion: return IR(3800, 36);
    case Extension::kSPV_INTEL_ternary_bitwise_function: return IR(3836, 35);
    case Extension::kSPV_INTEL_unstructured_loop_controls: return IR(3871, 37);
    case Extension::kSPV_INTEL_usm_storage_classes: return IR(3908, 30);
    case Extension::kSPV_INTEL_variable_length_array: return IR(3938, 32);
    case Extension::kSPV_INTEL_vector_compute: return IR(3970, 25);
    case Extension::kSPV_KHR_16bit_storage: return IR(3995, 22);
    case Extension::kSPV_KHR_8bit_storage: return IR(4017, 21);
    case Extension::kSPV_KHR_abort: return IR(4038, 14);
    case Extension::kSPV_KHR_bfloat16: return IR(4052, 17);
    case Extension::kSPV_KHR_bit_instructions: return IR(4069, 25);
    case Extension::kSPV_KHR_compute_shader_derivatives: return IR(4094, 35);
    case Extension::kSPV_KHR_constant_data: return IR(4129, 22);
    case Extension::kSPV_KHR_cooperative_matrix: return IR(4151, 27);
    case Extension::kSPV_KHR_device_group: return IR(4178, 21);
    case Extension::kSPV_KHR_expect_assume: return IR(4199, 22);
    case Extension::kSPV_KHR_float_controls: return IR(4221, 23);
    case Extension::kSPV_KHR_float_controls2: return IR(4244, 24);
    case Extension::kSPV_KHR_fma: return IR(4268, 12);
    case Extension::kSPV_KHR_fragment_shader_barycentric: return IR(4280, 36);
    case Extension::kSPV_KHR_fragment_shading_rate: return IR(4316, 30);
    case Extension::kSPV_KHR_integer_dot_product: return IR(4346, 28);
    case Extension::kSPV_KHR_linkonce_odr: return IR(4374, 21);
    case Extension::kSPV_KHR_maximal_reconvergence: return IR(4395, 30);
    case Extension::kSPV_KHR_multiview: return IR(4425, 18);
    case Extension::kSPV_KHR_no_integer_wrap_decoration: return IR(4443, 35);
    case Extension::kSPV_KHR_non_semantic_info: return IR(4478, 26);
    case Extension::kSPV_KHR_opacity_micromap: return IR(4504, 25);
    case Extension::kSPV_KHR_physical_storage_buffer: return IR(4529, 32);
    case Extension::kSPV_KHR_poison_freeze: return IR(4561, 22);
    case Extension::kSPV_KHR_post_depth_coverage: return IR(4583, 28);
    case Extension::kSPV_KHR_quad_control: return IR(4611, 21);
    case Extension::kSPV_KHR_ray_cull_mask: return IR(4632, 22);
    case Extension::kSPV_KHR_ray_query: return IR(4654, 18);
    case Extension::kSPV_KHR_ray_tracing: return IR(4672, 20);
    case Extension::kSPV_KHR_ray_tracing_position_fetch: return IR(4692, 35);
    case Extension::kSPV_KHR_relaxed_extended_instruction: return IR(4727, 37);
    case Extension::kSPV_KHR_shader_atomic_counter_ops: return IR(4764, 34);
    case Extension::kSPV_KHR_shader_ballot: return IR(4798, 22);
    case Extension::kSPV_KHR_shader_clock: return IR(4820, 21);
    case Extension::kSPV_KHR_shader_draw_parameters: return IR(4841, 31);
    case Extension::kSPV_KHR_storage_buffer_storage_class: return IR(4872, 37);
    case Extension::kSPV_KHR_subgroup_rotate: return IR(4909, 24);
    case Extension::kSPV_KHR_subgroup_uniform_control_flow: return IR(4933, 38);
    case Extension::kSPV_KHR_subgroup_vote: return IR(4971, 22);
    case Extension::kSPV_KHR_terminate_invocation: return IR(4993, 29);
    case Extension::kSPV_KHR_uniform_group_instructions: return IR(5022, 35);
    case Extension::kSPV_KHR_untyped_pointers: return IR(5057, 25);
    case Extension::kSPV_KHR_variable_pointers: return IR(5082, 26);
    case Extension::kSPV_KHR_vulkan_memory_model: return IR(5108, 28);
    case Extension::kSPV_KHR_workgroup_memory_explicit_layout: return IR(5136, 41);
    case Extension::kSPV_NVX_multiview_per_view_attributes: return IR(5177, 38);
    case Extension::kSPV_NV_bindless_texture: return IR(5215, 24);
    case Extension::kSPV_NV_cluster_acceleration_structure: return IR(5239, 38);
    case Extension::kSPV_NV_compute_shader_derivatives: return IR(5277, 34);
    case Extension::kSPV_NV_cooperative_matrix: return IR(5311, 26);
    case Extension::kSPV_NV_cooperative_matrix2: return IR(5337, 27);
    case Extension::kSPV_NV_cooperative_matrix_decode_vector: return IR(5364, 40);
    case Extension::kSPV_NV_cooperative_vector: return IR(5404, 26);
    case Extension::kSPV_NV_displacement_micromap: return IR(5430, 29);
    case Extension::kSPV_NV_fragment_shader_barycentric: return IR(5459, 35);
    case Extension::kSPV_NV_geometry_shader_passthrough: return IR(5494, 35);
    case Extension::kSPV_NV_linear_swept_spheres: return IR(5529, 28);
    case Extension::kSPV_NV_mesh_shader: return IR(5557, 19);
    case Extension::kSPV_NV_push_constant_bank: return IR(5576, 26);
    case Extension::kSPV_NV_raw_access_chains: return IR(5602, 25);
    case Extension::kSPV_NV_ray_tracing: return IR(5627, 19);
    case Extension::kSPV_NV_ray_tracing_motion_blur: return IR(5646, 31);
    case Extension::kSPV_NV_sample_mask_override_coverage: return IR(5677, 37);
    case Extension::kSPV_NV_shader_atomic_fp16_vector: return IR(5714, 33);
    case Extension::kSPV_NV_shader_image_footprint: return IR(5747, 30);
    case Extension::kSPV_NV_shader_invocation_reorder: return IR(5777, 33);
    case Extension::kSPV_NV_shader_sm_builtins: return IR(5810, 26);
    case Extension::kSPV_NV_shader_subgroup_partitioned: return IR(5836, 35);
    case Extension::kSPV_NV_shading_rate: return IR(5871, 20);
    case Extension::kSPV_NV_stereo_view_rendering: return IR(5891, 29);
    case Extension::kSPV_NV_tensor_addressing: return IR(5920, 25);
    case Extension::kSPV_NV_viewport_array2: return IR(5945, 23);
    case Extension::kSPV_QCOM_bfloat16_muladd: return IR(5968, 25);
    case Extension::kSPV_QCOM_cooperative_matrix_conversion: return IR(5993, 39);
    case Extension::kSPV_QCOM_image_processing: return IR(6032, 26);
    case Extension::kSPV_QCOM_image_processing2: return IR(6058, 27);
    case Extension::kSPV_QCOM_image_processing3: return IR(6085, 27);
    case Extension::kSPV_QCOM_image_vector_read_write: return IR(6112, 33);
    case Extension::kSPV_QCOM_multiple_wait_queues: return IR(6145, 30);
    case Extension::kSPV_QCOM_subgroup_size: return IR(6175, 23);
    case Extension::kSPV_QCOM_tile_shading: return IR(6198, 22);
    case Extension::kSPV_SAMSUNG_intrinsic: return IR(6220, 22);
    case Extension::kSPV_VALIDATOR_ignore_type_decl_unique: return IR(6242, 38);
    case Extension::kSPV_VALVE_mixed_float_dot_product: return IR(6280, 34);
    default: break;
  }
  return {};
}

// Extension names and values, ordered by name
// The fields in order are:
//   name, indexing into kStrings
//   enum value
static const std::array<NameValue,216> kExtensionNames{{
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
    {IR(1265, 27), static_cast<uint32_t>(kSPV_EXT_cooperative_vector)},
    {IR(1292, 36), static_cast<uint32_t>(kSPV_EXT_demote_to_helper_invocation)},
    {IR(1328, 24), static_cast<uint32_t>(kSPV_EXT_descriptor_heap)},
    {IR(1352, 28), static_cast<uint32_t>(kSPV_EXT_descriptor_indexing)},
    {IR(1380, 15), static_cast<uint32_t>(kSPV_EXT_float8)},
    {IR(1395, 31), static_cast<uint32_t>(kSPV_EXT_fragment_fully_covered)},
    {IR(1426, 36), static_cast<uint32_t>(kSPV_EXT_fragment_invocation_density)},
    {IR(1462, 34), static_cast<uint32_t>(kSPV_EXT_fragment_shader_interlock)},
    {IR(1496, 20), static_cast<uint32_t>(kSPV_EXT_long_vector)},
    {IR(1516, 20), static_cast<uint32_t>(kSPV_EXT_mesh_shader)},
    {IR(1536, 31), static_cast<uint32_t>(kSPV_EXT_ocp_microscaling_types)},
    {IR(1567, 25), static_cast<uint32_t>(kSPV_EXT_opacity_micromap)},
    {IR(1592, 16), static_cast<uint32_t>(kSPV_EXT_optnone)},
    {IR(1608, 32), static_cast<uint32_t>(kSPV_EXT_physical_storage_buffer)},
    {IR(1640, 44), static_cast<uint32_t>(kSPV_EXT_relaxed_printf_string_address_space)},
    {IR(1684, 30), static_cast<uint32_t>(kSPV_EXT_replicated_composites)},
    {IR(1714, 30), static_cast<uint32_t>(kSPV_EXT_shader_64bit_indexing)},
    {IR(1744, 34), static_cast<uint32_t>(kSPV_EXT_shader_atomic_float16_add)},
    {IR(1778, 32), static_cast<uint32_t>(kSPV_EXT_shader_atomic_float_add)},
    {IR(1810, 36), static_cast<uint32_t>(kSPV_EXT_shader_atomic_float_min_max)},
    {IR(1846, 45), static_cast<uint32_t>(kSPV_EXT_shader_early_and_late_fragment_tests)},
    {IR(1891, 27), static_cast<uint32_t>(kSPV_EXT_shader_image_int64)},
    {IR(1918, 34), static_cast<uint32_t>(kSPV_EXT_shader_invocation_reorder)},
    {IR(1952, 30), static_cast<uint32_t>(kSPV_EXT_shader_stencil_export)},
    {IR(1982, 36), static_cast<uint32_t>(kSPV_EXT_shader_subgroup_partitioned)},
    {IR(2018, 26), static_cast<uint32_t>(kSPV_EXT_shader_tile_image)},
    {IR(2044, 36), static_cast<uint32_t>(kSPV_EXT_shader_viewport_index_layer)},
    {IR(2080, 22), static_cast<uint32_t>(kSPV_EXT_split_barrier)},
    {IR(2102, 27), static_cast<uint32_t>(kSPV_GOOGLE_decorate_string)},
    {IR(2129, 31), static_cast<uint32_t>(kSPV_GOOGLE_hlsl_functionality1)},
    {IR(2160, 21), static_cast<uint32_t>(kSPV_GOOGLE_user_type)},
    {IR(2181, 24), static_cast<uint32_t>(kSPV_INTEL_16bit_atomics)},
    {IR(2205, 22), static_cast<uint32_t>(kSPV_INTEL_2d_block_io)},
    {IR(2227, 42), static_cast<uint32_t>(kSPV_INTEL_arbitrary_precision_fixed_point)},
    {IR(2269, 45), static_cast<uint32_t>(kSPV_INTEL_arbitrary_precision_floating_point)},
    {IR(2314, 39), static_cast<uint32_t>(kSPV_INTEL_arbitrary_precision_integers)},
    {IR(2353, 30), static_cast<uint32_t>(kSPV_INTEL_bfloat16_conversion)},
    {IR(2383, 26), static_cast<uint32_t>(kSPV_INTEL_bindless_images)},
    {IR(2409, 25), static_cast<uint32_t>(kSPV_INTEL_blocking_pipes)},
    {IR(2434, 25), static_cast<uint32_t>(kSPV_INTEL_cache_controls)},
    {IR(2459, 23), static_cast<uint32_t>(kSPV_INTEL_debug_module)},
    {IR(2482, 25), static_cast<uint32_t>(kSPV_INTEL_device_barrier)},
    {IR(2507, 44), static_cast<uint32_t>(kSPV_INTEL_device_side_avc_motion_estimation)},
    {IR(2551, 26), static_cast<uint32_t>(kSPV_INTEL_float_controls2)},
    {IR(2577, 25), static_cast<uint32_t>(kSPV_INTEL_fp_conversions)},
    {IR(2602, 28), static_cast<uint32_t>(kSPV_INTEL_fp_fast_math_mode)},
    {IR(2630, 23), static_cast<uint32_t>(kSPV_INTEL_fp_max_error)},
    {IR(2653, 35), static_cast<uint32_t>(kSPV_INTEL_fpga_argument_interfaces)},
    {IR(2688, 31), static_cast<uint32_t>(kSPV_INTEL_fpga_buffer_location)},
    {IR(2719, 34), static_cast<uint32_t>(kSPV_INTEL_fpga_cluster_attributes)},
    {IR(2753, 27), static_cast<uint32_t>(kSPV_INTEL_fpga_dsp_control)},
    {IR(2780, 48), static_cast<uint32_t>(kSPV_INTEL_fpga_invocation_pipelining_attributes)},
    {IR(2828, 31), static_cast<uint32_t>(kSPV_INTEL_fpga_latency_control)},
    {IR(2859, 29), static_cast<uint32_t>(kSPV_INTEL_fpga_loop_controls)},
    {IR(2888, 31), static_cast<uint32_t>(kSPV_INTEL_fpga_memory_accesses)},
    {IR(2919, 33), static_cast<uint32_t>(kSPV_INTEL_fpga_memory_attributes)},
    {IR(2952, 19), static_cast<uint32_t>(kSPV_INTEL_fpga_reg)},
    {IR(2971, 28), static_cast<uint32_t>(kSPV_INTEL_function_pointers)},
    {IR(2999, 28), static_cast<uint32_t>(kSPV_INTEL_function_variants)},
    {IR(3027, 43), static_cast<uint32_t>(kSPV_INTEL_global_variable_fpga_decorations)},
    {IR(3070, 38), static_cast<uint32_t>(kSPV_INTEL_global_variable_host_access)},
    {IR(3108, 26), static_cast<uint32_t>(kSPV_INTEL_inline_assembly)},
    {IR(3134, 15), static_cast<uint32_t>(kSPV_INTEL_int4)},
    {IR(3149, 19), static_cast<uint32_t>(kSPV_INTEL_io_pipes)},
    {IR(3168, 28), static_cast<uint32_t>(kSPV_INTEL_kernel_attributes)},
    {IR(3196, 26), static_cast<uint32_t>(kSPV_INTEL_long_composites)},
    {IR(3222, 20), static_cast<uint32_t>(kSPV_INTEL_loop_fuse)},
    {IR(3242, 32), static_cast<uint32_t>(kSPV_INTEL_masked_gather_scatter)},
    {IR(3274, 28), static_cast<uint32_t>(kSPV_INTEL_maximum_registers)},
    {IR(3302, 25), static_cast<uint32_t>(kSPV_INTEL_media_block_io)},
    {IR(3327, 33), static_cast<uint32_t>(kSPV_INTEL_memory_access_aliasing)},
    {IR(3360, 18), static_cast<uint32_t>(kSPV_INTEL_optnone)},
    {IR(3378, 16), static_cast<uint32_t>(kSPV_INTEL_pause)},
    {IR(3394, 24), static_cast<uint32_t>(kSPV_INTEL_predicated_io)},
    {IR(3418, 30), static_cast<uint32_t>(kSPV_INTEL_rounded_divide_sqrt)},
    {IR(3448, 26), static_cast<uint32_t>(kSPV_INTEL_runtime_aligned)},
    {IR(3474, 36), static_cast<uint32_t>(kSPV_INTEL_shader_integer_functions2)},
    {IR(3510, 24), static_cast<uint32_t>(kSPV_INTEL_split_barrier)},
    {IR(3534, 35), static_cast<uint32_t>(kSPV_INTEL_subgroup_bitcast_shuffle)},
    {IR(3569, 35), static_cast<uint32_t>(kSPV_INTEL_subgroup_buffer_prefetch)},
    {IR(3604, 46), static_cast<uint32_t>(kSPV_INTEL_subgroup_matrix_multiply_accumulate)},
    {IR(3650, 53), static_cast<uint32_t>(kSPV_INTEL_subgroup_matrix_multiply_accumulate_float4)},
    {IR(3703, 53), static_cast<uint32_t>(kSPV_INTEL_subgroup_matrix_multiply_accumulate_float8)},
    {IR(3756, 20), static_cast<uint32_t>(kSPV_INTEL_subgroups)},
    {IR(3776, 24), static_cast<uint32_t>(kSPV_INTEL_task_sequence)},
    {IR(3800, 36), static_cast<uint32_t>(kSPV_INTEL_tensor_float32_conversion)},
    {IR(3836, 35), static_cast<uint32_t>(kSPV_INTEL_ternary_bitwise_function)},
    {IR(3871, 37), static_cast<uint32_t>(kSPV_INTEL_unstructured_loop_controls)},
    {IR(3908, 30), static_cast<uint32_t>(kSPV_INTEL_usm_storage_classes)},
    {IR(3938, 32), static_cast<uint32_t>(kSPV_INTEL_variable_length_array)},
    {IR(3970, 25), static_cast<uint32_t>(kSPV_INTEL_vector_compute)},
    {IR(3995, 22), static_cast<uint32_t>(kSPV_KHR_16bit_storage)},
    {IR(4017, 21), static_cast<uint32_t>(kSPV_KHR_8bit_storage)},
    {IR(4038, 14), static_cast<uint32_t>(kSPV_KHR_abort)},
    {IR(4052, 17), static_cast<uint32_t>(kSPV_KHR_bfloat16)},
    {IR(4069, 25), static_cast<uint32_t>(kSPV_KHR_bit_instructions)},
    {IR(4094, 35), static_cast<uint32_t>(kSPV_KHR_compute_shader_derivatives)},
    {IR(4129, 22), static_cast<uint32_t>(kSPV_KHR_constant_data)},
    {IR(4151, 27), static_cast<uint32_t>(kSPV_KHR_cooperative_matrix)},
    {IR(4178, 21), static_cast<uint32_t>(kSPV_KHR_device_group)},
    {IR(4199, 22), static_cast<uint32_t>(kSPV_KHR_expect_assume)},
    {IR(4221, 23), static_cast<uint32_t>(kSPV_KHR_float_controls)},
    {IR(4244, 24), static_cast<uint32_t>(kSPV_KHR_float_controls2)},
    {IR(4268, 12), static_cast<uint32_t>(kSPV_KHR_fma)},
    {IR(4280, 36), static_cast<uint32_t>(kSPV_KHR_fragment_shader_barycentric)},
    {IR(4316, 30), static_cast<uint32_t>(kSPV_KHR_fragment_shading_rate)},
    {IR(4346, 28), static_cast<uint32_t>(kSPV_KHR_integer_dot_product)},
    {IR(4374, 21), static_cast<uint32_t>(kSPV_KHR_linkonce_odr)},
    {IR(4395, 30), static_cast<uint32_t>(kSPV_KHR_maximal_reconvergence)},
    {IR(4425, 18), static_cast<uint32_t>(kSPV_KHR_multiview)},
    {IR(4443, 35), static_cast<uint32_t>(kSPV_KHR_no_integer_wrap_decoration)},
    {IR(4478, 26), static_cast<uint32_t>(kSPV_KHR_non_semantic_info)},
    {IR(4504, 25), static_cast<uint32_t>(kSPV_KHR_opacity_micromap)},
    {IR(4529, 32), static_cast<uint32_t>(kSPV_KHR_physical_storage_buffer)},
    {IR(4561, 22), static_cast<uint32_t>(kSPV_KHR_poison_freeze)},
    {IR(4583, 28), static_cast<uint32_t>(kSPV_KHR_post_depth_coverage)},
    {IR(4611, 21), static_cast<uint32_t>(kSPV_KHR_quad_control)},
    {IR(4632, 22), static_cast<uint32_t>(kSPV_KHR_ray_cull_mask)},
    {IR(4654, 18), static_cast<uint32_t>(kSPV_KHR_ray_query)},
    {IR(4672, 20), static_cast<uint32_t>(kSPV_KHR_ray_tracing)},
    {IR(4692, 35), static_cast<uint32_t>(kSPV_KHR_ray_tracing_position_fetch)},
    {IR(4727, 37), static_cast<uint32_t>(kSPV_KHR_relaxed_extended_instruction)},
    {IR(4764, 34), static_cast<uint32_t>(kSPV_KHR_shader_atomic_counter_ops)},
    {IR(4798, 22), static_cast<uint32_t>(kSPV_KHR_shader_ballot)},
    {IR(4820, 21), static_cast<uint32_t>(kSPV_KHR_shader_clock)},
    {IR(4841, 31), static_cast<uint32_t>(kSPV_KHR_shader_draw_parameters)},
    {IR(4872, 37), static_cast<uint32_t>(kSPV_KHR_storage_buffer_storage_class)},
    {IR(4909, 24), static_cast<uint32_t>(kSPV_KHR_subgroup_rotate)},
    {IR(4933, 38), static_cast<uint32_t>(kSPV_KHR_subgroup_uniform_control_flow)},
    {IR(4971, 22), static_cast<uint32_t>(kSPV_KHR_subgroup_vote)},
    {IR(4993, 29), static_cast<uint32_t>(kSPV_KHR_terminate_invocation)},
    {IR(5022, 35), static_cast<uint32_t>(kSPV_KHR_uniform_group_instructions)},
    {IR(5057, 25), static_cast<uint32_t>(kSPV_KHR_untyped_pointers)},
    {IR(5082, 26), static_cast<uint32_t>(kSPV_KHR_variable_pointers)},
    {IR(5108, 28), static_cast<uint32_t>(kSPV_KHR_vulkan_memory_model)},
    {IR(5136, 41), static_cast<uint32_t>(kSPV_KHR_workgroup_memory_explicit_layout)},
    {IR(5177, 38), static_cast<uint32_t>(kSPV_NVX_multiview_per_view_attributes)},
    {IR(5215, 24), static_cast<uint32_t>(kSPV_NV_bindless_texture)},
    {IR(5239, 38), static_cast<uint32_t>(kSPV_NV_cluster_acceleration_structure)},
    {IR(5277, 34), static_cast<uint32_t>(kSPV_NV_compute_shader_derivatives)},
    {IR(5311, 26), static_cast<uint32_t>(kSPV_NV_cooperative_matrix)},
    {IR(5337, 27), static_cast<uint32_t>(kSPV_NV_cooperative_matrix2)},
    {IR(5364, 40), static_cast<uint32_t>(kSPV_NV_cooperative_matrix_decode_vector)},
    {IR(5404, 26), static_cast<uint32_t>(kSPV_NV_cooperative_vector)},
    {IR(5430, 29), static_cast<uint32_t>(kSPV_NV_displacement_micromap)},
    {IR(5459, 35), static_cast<uint32_t>(kSPV_NV_fragment_shader_barycentric)},
    {IR(5494, 35), static_cast<uint32_t>(kSPV_NV_geometry_shader_passthrough)},
    {IR(5529, 28), static_cast<uint32_t>(kSPV_NV_linear_swept_spheres)},
    {IR(5557, 19), static_cast<uint32_t>(kSPV_NV_mesh_shader)},
    {IR(5576, 26), static_cast<uint32_t>(kSPV_NV_push_constant_bank)},
    {IR(5602, 25), static_cast<uint32_t>(kSPV_NV_raw_access_chains)},
    {IR(5627, 19), static_cast<uint32_t>(kSPV_NV_ray_tracing)},
    {IR(5646, 31), static_cast<uint32_t>(kSPV_NV_ray_tracing_motion_blur)},
    {IR(5677, 37), static_cast<uint32_t>(kSPV_NV_sample_mask_override_coverage)},
    {IR(5714, 33), static_cast<uint32_t>(kSPV_NV_shader_atomic_fp16_vector)},
    {IR(5747, 30), static_cast<uint32_t>(kSPV_NV_shader_image_footprint)},
    {IR(5777, 33), static_cast<uint32_t>(kSPV_NV_shader_invocation_reorder)},
    {IR(5810, 26), static_cast<uint32_t>(kSPV_NV_shader_sm_builtins)},
    {IR(5836, 35), static_cast<uint32_t>(kSPV_NV_shader_subgroup_partitioned)},
    {IR(5871, 20), static_cast<uint32_t>(kSPV_NV_shading_rate)},
    {IR(5891, 29), static_cast<uint32_t>(kSPV_NV_stereo_view_rendering)},
    {IR(5920, 25), static_cast<uint32_t>(kSPV_NV_tensor_addressing)},
    {IR(5945, 23), static_cast<uint32_t>(kSPV_NV_viewport_array2)},
    {IR(5968, 25), static_cast<uint32_t>(kSPV_QCOM_bfloat16_muladd)},
    {IR(5993, 39), static_cast<uint32_t>(kSPV_QCOM_cooperative_matrix_conversion)},
    {IR(6032, 26), static_cast<uint32_t>(kSPV_QCOM_image_processing)},
    {IR(6058, 27), static_cast<uint32_t>(kSPV_QCOM_image_processing2)},
    {IR(6085, 27), static_cast<uint32_t>(kSPV_QCOM_image_processing3)},
    {IR(6112, 33), static_cast<uint32_t>(kSPV_QCOM_image_vector_read_write)},
    {IR(6145, 30), static_cast<uint32_t>(kSPV_QCOM_multiple_wait_queues)},
    {IR(6175, 23), static_cast<uint32_t>(kSPV_QCOM_subgroup_size)},
    {IR(6198, 22), static_cast<uint32_t>(kSPV_QCOM_tile_shading)},
    {IR(6220, 22), static_cast<uint32_t>(kSPV_SAMSUNG_intrinsic)},
    {IR(6242, 38), static_cast<uint32_t>(kSPV_VALIDATOR_ignore_type_decl_unique)},
    {IR(6280, 34), static_cast<uint32_t>(kSPV_VALVE_mixed_float_dot_product)},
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
static const std::array<OperandDesc, 1308> kOperandsByValue{{
  {0,IR(0, 0),IR(6314, 9)/* ReadOnly */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_QUALIFIER
  {1,IR(0, 0),IR(6330, 10)/* WriteOnly */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_QUALIFIER
  {2,IR(0, 0),IR(6340, 10)/* ReadWrite */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_QUALIFIER
  {0,IR(0, 0),IR(6350, 19)/* AccessShape2x1QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_SHAPE
  {1,IR(0, 0),IR(6369, 19)/* AccessShape3x1QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_SHAPE
  {2,IR(0, 0),IR(6388, 19)/* AccessShape4x1QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_SHAPE
  {3,IR(0, 0),IR(6407, 19)/* AccessShape2x2QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_ACCESS_SHAPE
  {0,IR(0, 0),IR(6426, 8)/* Logical */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {1,IR(0, 0),IR(6434, 11)/* Physical32 */,IR(0, 0),IR(1, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {2,IR(0, 0),IR(6455, 11)/* Physical64 */,IR(0, 0),IR(1, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {5348,IR(0, 0),IR(6466, 24)/* PhysicalStorageBuffer64 */,IR(0, 1),IR(2, 1),IR(0, 2),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {0,IR(0, 0),IR(6548, 9)/* Position */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {1,IR(0, 0),IR(6564, 10)/* PointSize */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {3,IR(0, 0),IR(6574, 13)/* ClipDistance */,IR(0, 0),IR(4, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4,IR(0, 0),IR(6587, 13)/* CullDistance */,IR(0, 0),IR(5, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5,IR(0, 0),IR(6600, 9)/* VertexId */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {6,IR(0, 0),IR(6609, 11)/* InstanceId */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {7,IR(0, 0),IR(6620, 12)/* PrimitiveId */,IR(0, 0),IR(6, 6),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {8,IR(0, 0),IR(6710, 13)/* InvocationId */,IR(0, 0),IR(12, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {9,IR(0, 0),IR(6723, 6)/* Layer */,IR(0, 0),IR(14, 5),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {10,IR(0, 0),IR(6769, 14)/* ViewportIndex */,IR(0, 0),IR(19, 5),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {11,IR(0, 0),IR(6817, 15)/* TessLevelOuter */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {12,IR(0, 0),IR(6832, 15)/* TessLevelInner */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {13,IR(0, 0),IR(6847, 10)/* TessCoord */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {14,IR(0, 0),IR(6857, 14)/* PatchVertices */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {15,IR(0, 0),IR(6871, 10)/* FragCoord */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {16,IR(0, 0),IR(6881, 11)/* PointCoord */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {17,IR(0, 0),IR(6892, 12)/* FrontFacing */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {18,IR(0, 0),IR(6904, 9)/* SampleId */,IR(0, 0),IR(25, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {19,IR(0, 0),IR(6931, 15)/* SamplePosition */,IR(0, 0),IR(25, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {20,IR(0, 0),IR(6946, 11)/* SampleMask */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {22,IR(0, 0),IR(6957, 10)/* FragDepth */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {23,IR(0, 0),IR(6967, 17)/* HelperInvocation */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {24,IR(0, 0),IR(6984, 14)/* NumWorkgroups */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {25,IR(0, 0),IR(6998, 14)/* WorkgroupSize */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {26,IR(0, 0),IR(7012, 12)/* WorkgroupId */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {27,IR(0, 0),IR(7024, 18)/* LocalInvocationId */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {28,IR(0, 0),IR(7042, 19)/* GlobalInvocationId */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {29,IR(0, 0),IR(7061, 21)/* LocalInvocationIndex */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {30,IR(0, 0),IR(7082, 8)/* WorkDim */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {31,IR(0, 0),IR(7090, 11)/* GlobalSize */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {32,IR(0, 0),IR(7101, 22)/* EnqueuedWorkgroupSize */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {33,IR(0, 0),IR(7123, 13)/* GlobalOffset */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {34,IR(0, 0),IR(7136, 15)/* GlobalLinearId */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {36,IR(0, 0),IR(7151, 13)/* SubgroupSize */,IR(0, 0),IR(26, 3),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {37,IR(0, 0),IR(7198, 16)/* SubgroupMaxSize */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {38,IR(0, 0),IR(7214, 13)/* NumSubgroups */,IR(0, 0),IR(29, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {39,IR(0, 0),IR(7227, 21)/* NumEnqueuedSubgroups */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {40,IR(0, 0),IR(7248, 11)/* SubgroupId */,IR(0, 0),IR(29, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {41,IR(0, 0),IR(7259, 26)/* SubgroupLocalInvocationId */,IR(0, 0),IR(26, 3),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {42,IR(0, 0),IR(7285, 12)/* VertexIndex */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {43,IR(0, 0),IR(7297, 14)/* InstanceIndex */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4160,IR(0, 0),IR(7311, 10)/* CoreIDARM */,IR(0, 0),IR(31, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4161,IR(0, 0),IR(7337, 13)/* CoreCountARM */,IR(0, 0),IR(31, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4162,IR(0, 0),IR(7350, 13)/* CoreMaxIDARM */,IR(0, 0),IR(31, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4163,IR(0, 0),IR(7363, 10)/* WarpIDARM */,IR(0, 0),IR(31, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4164,IR(0, 0),IR(7373, 13)/* WarpMaxIDARM */,IR(0, 0),IR(31, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4416,IR(0, 0),IR(7386, 15)/* SubgroupEqMask */,IR(1, 1),IR(32, 2),IR(2, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4417,IR(0, 0),IR(7441, 15)/* SubgroupGeMask */,IR(2, 1),IR(32, 2),IR(2, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4418,IR(0, 0),IR(7474, 15)/* SubgroupGtMask */,IR(3, 1),IR(32, 2),IR(2, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4419,IR(0, 0),IR(7507, 15)/* SubgroupLeMask */,IR(4, 1),IR(32, 2),IR(2, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4420,IR(0, 0),IR(7540, 15)/* SubgroupLtMask */,IR(5, 1),IR(32, 2),IR(2, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4424,IR(0, 0),IR(7573, 11)/* BaseVertex */,IR(0, 0),IR(34, 1),IR(3, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4425,IR(0, 0),IR(7599, 13)/* BaseInstance */,IR(0, 0),IR(34, 1),IR(3, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4426,IR(0, 0),IR(7612, 10)/* DrawIndex */,IR(0, 0),IR(35, 3),IR(4, 3),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4432,IR(0, 0),IR(7622, 24)/* PrimitiveShadingRateKHR */,IR(0, 0),IR(38, 1),IR(7, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4438,IR(0, 0),IR(7669, 12)/* DeviceIndex */,IR(0, 0),IR(39, 1),IR(8, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4440,IR(0, 0),IR(7693, 10)/* ViewIndex */,IR(0, 0),IR(40, 1),IR(9, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4444,IR(0, 0),IR(7713, 15)/* ShadingRateKHR */,IR(0, 0),IR(38, 1),IR(7, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4492,IR(0, 0),IR(7728, 15)/* TileOffsetQCOM */,IR(0, 0),IR(41, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4493,IR(0, 0),IR(7759, 18)/* TileDimensionQCOM */,IR(0, 0),IR(41, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4494,IR(0, 0),IR(7777, 18)/* TileApronSizeQCOM */,IR(0, 0),IR(41, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4992,IR(0, 0),IR(7795, 20)/* BaryCoordNoPerspAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4993,IR(0, 0),IR(7815, 28)/* BaryCoordNoPerspCentroidAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4994,IR(0, 0),IR(7843, 26)/* BaryCoordNoPerspSampleAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4995,IR(0, 0),IR(7869, 19)/* BaryCoordSmoothAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4996,IR(0, 0),IR(7888, 27)/* BaryCoordSmoothCentroidAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4997,IR(0, 0),IR(7915, 25)/* BaryCoordSmoothSampleAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {4998,IR(0, 0),IR(7940, 22)/* BaryCoordPullModelAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5014,IR(0, 0),IR(7962, 18)/* FragStencilRefEXT */,IR(0, 0),IR(42, 1),IR(11, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5021,IR(0, 0),IR(7997, 29)/* RemainingRecursionLevelsAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5073,IR(0, 0),IR(8044, 16)/* ShaderIndexAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5122,IR(0, 0),IR(8060, 15)/* SamplerHeapEXT */,IR(0, 0),IR(44, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5123,IR(0, 0),IR(8093, 16)/* ResourceHeapEXT */,IR(0, 0),IR(44, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5190,IR(0, 0),IR(8109, 21)/* HitInstanceLevelAMDX */,IR(0, 0),IR(45, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5253,IR(0, 0),IR(8176, 15)/* ViewportMaskNV */,IR(0, 0),IR(46, 2),IR(12, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5257,IR(0, 0),IR(8212, 20)/* SecondaryPositionNV */,IR(0, 0),IR(48, 1),IR(14, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5258,IR(0, 0),IR(8251, 24)/* SecondaryViewportMaskNV */,IR(0, 0),IR(48, 1),IR(14, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5261,IR(0, 0),IR(8275, 18)/* PositionPerViewNV */,IR(0, 0),IR(49, 2),IR(15, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5262,IR(0, 0),IR(8313, 22)/* ViewportMaskPerViewNV */,IR(0, 0),IR(49, 2),IR(15, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5264,IR(0, 0),IR(8335, 16)/* FullyCoveredEXT */,IR(0, 0),IR(51, 1),IR(17, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5274,IR(0, 0),IR(8375, 12)/* TaskCountNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5275,IR(0, 0),IR(8387, 17)/* PrimitiveCountNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5276,IR(0, 0),IR(8404, 19)/* PrimitiveIndicesNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5277,IR(0, 0),IR(8423, 22)/* ClipDistancePerViewNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5278,IR(0, 0),IR(8445, 22)/* CullDistancePerViewNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5279,IR(0, 0),IR(8467, 15)/* LayerPerViewNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5280,IR(0, 0),IR(8482, 16)/* MeshViewCountNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5281,IR(0, 0),IR(8498, 18)/* MeshViewIndicesNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5286,IR(0, 0),IR(8516, 13)/* BaryCoordKHR */,IR(6, 1),IR(53, 1),IR(19, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5287,IR(0, 0),IR(8564, 20)/* BaryCoordNoPerspKHR */,IR(7, 1),IR(53, 1),IR(19, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5292,IR(0, 0),IR(8603, 12)/* FragSizeEXT */,IR(8, 1),IR(54, 1),IR(21, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5293,IR(0, 0),IR(8649, 23)/* FragInvocationCountEXT */,IR(9, 1),IR(54, 1),IR(21, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5294,IR(0, 0),IR(8694, 25)/* PrimitivePointIndicesEXT */,IR(0, 0),IR(55, 1),IR(23, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5295,IR(0, 0),IR(8719, 24)/* PrimitiveLineIndicesEXT */,IR(0, 0),IR(55, 1),IR(23, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5296,IR(0, 0),IR(8743, 28)/* PrimitiveTriangleIndicesEXT */,IR(0, 0),IR(55, 1),IR(23, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5299,IR(0, 0),IR(8771, 17)/* CullPrimitiveEXT */,IR(0, 0),IR(55, 1),IR(23, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5319,IR(0, 0),IR(8788, 12)/* LaunchIdKHR */,IR(10, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5320,IR(0, 0),IR(8811, 14)/* LaunchSizeKHR */,IR(11, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5321,IR(0, 0),IR(8838, 18)/* WorldRayOriginKHR */,IR(12, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5322,IR(0, 0),IR(8873, 21)/* WorldRayDirectionKHR */,IR(13, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5323,IR(0, 0),IR(8914, 19)/* ObjectRayOriginKHR */,IR(14, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5324,IR(0, 0),IR(8951, 22)/* ObjectRayDirectionKHR */,IR(15, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5325,IR(0, 0),IR(8994, 11)/* RayTminKHR */,IR(16, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5326,IR(0, 0),IR(9015, 11)/* RayTmaxKHR */,IR(17, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5327,IR(0, 0),IR(9036, 23)/* InstanceCustomIndexKHR */,IR(18, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5330,IR(0, 0),IR(9081, 17)/* ObjectToWorldKHR */,IR(19, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5331,IR(0, 0),IR(9114, 17)/* WorldToObjectKHR */,IR(20, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5332,IR(0, 0),IR(9147, 7)/* HitTNV */,IR(0, 0),IR(58, 1),IR(26, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5333,IR(0, 0),IR(9154, 11)/* HitKindKHR */,IR(21, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5334,IR(0, 0),IR(9175, 17)/* CurrentRayTimeNV */,IR(0, 0),IR(59, 1),IR(27, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5335,IR(0, 0),IR(9215, 30)/* HitTriangleVertexPositionsKHR */,IR(0, 0),IR(60, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5337,IR(0, 0),IR(9272, 34)/* HitMicroTriangleVertexPositionsNV */,IR(0, 0),IR(61, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5344,IR(0, 0),IR(9339, 37)/* HitMicroTriangleVertexBarycentricsNV */,IR(0, 0),IR(61, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5351,IR(0, 0),IR(9376, 20)/* IncomingRayFlagsKHR */,IR(22, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5352,IR(0, 0),IR(9415, 20)/* RayGeometryIndexKHR */,IR(0, 0),IR(62, 1),IR(28, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5359,IR(0, 0),IR(9435, 14)/* HitIsSphereNV */,IR(0, 0),IR(63, 1),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5360,IR(0, 0),IR(9477, 11)/* HitIsLSSNV */,IR(0, 0),IR(64, 1),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5361,IR(0, 0),IR(9527, 20)/* HitSpherePositionNV */,IR(0, 0),IR(63, 1),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5374,IR(0, 0),IR(9547, 13)/* WarpsPerSMNV */,IR(0, 0),IR(65, 1),IR(30, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5375,IR(0, 0),IR(9579, 10)/* SMCountNV */,IR(0, 0),IR(65, 1),IR(30, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5376,IR(0, 0),IR(9589, 9)/* WarpIDNV */,IR(0, 0),IR(65, 1),IR(30, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5377,IR(0, 0),IR(9598, 7)/* SMIDNV */,IR(0, 0),IR(65, 1),IR(30, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5396,IR(0, 0),IR(9605, 18)/* HitLSSPositionsNV */,IR(0, 0),IR(64, 1),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5405,IR(0, 0),IR(9623, 34)/* HitKindFrontFacingMicroTriangleNV */,IR(0, 0),IR(61, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5406,IR(0, 0),IR(9657, 33)/* HitKindBackFacingMicroTriangleNV */,IR(0, 0),IR(61, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5420,IR(0, 0),IR(9690, 18)/* HitSphereRadiusNV */,IR(0, 0),IR(63, 1),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5421,IR(0, 0),IR(9708, 14)/* HitLSSRadiiNV */,IR(0, 0),IR(64, 1),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {5436,IR(0, 0),IR(9722, 12)/* ClusterIDNV */,IR(0, 0),IR(66, 1),IR(31, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {6021,IR(0, 0),IR(9775, 12)/* CullMaskKHR */,IR(0, 0),IR(67, 1),IR(32, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {6186,IR(0, 0),IR(9802, 33)/* DeviceBarrierExecutionValidINTEL */,IR(23, 1),IR(68, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_BUILT_IN
  {0,IR(0, 0),IR(9878, 7)/* Matrix */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {1,IR(0, 0),IR(6557, 7)/* Shader */,IR(0, 0),IR(69, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {2,IR(0, 0),IR(6632, 9)/* Geometry */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {3,IR(0, 0),IR(6641, 13)/* Tessellation */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4,IR(0, 0),IR(6445, 10)/* Addresses */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5,IR(0, 0),IR(9885, 8)/* Linkage */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6,IR(0, 0),IR(6323, 7)/* Kernel */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {7,IR(0, 0),IR(9893, 9)/* Vector16 */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {8,IR(0, 0),IR(9902, 14)/* Float16Buffer */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {9,IR(0, 0),IR(9916, 8)/* Float16 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {10,IR(0, 0),IR(9924, 8)/* Float64 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {11,IR(0, 0),IR(9932, 6)/* Int64 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {12,IR(0, 0),IR(9938, 13)/* Int64Atomics */,IR(0, 0),IR(70, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {13,IR(0, 0),IR(9951, 11)/* ImageBasic */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {14,IR(0, 0),IR(9962, 15)/* ImageReadWrite */,IR(0, 0),IR(71, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {15,IR(0, 0),IR(9977, 12)/* ImageMipmap */,IR(0, 0),IR(71, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {17,IR(0, 0),IR(9989, 6)/* Pipes */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {18,IR(0, 0),IR(9995, 7)/* Groups */,IR(0, 0),IR(1, 0),IR(33, 1),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {19,IR(0, 0),IR(10002, 14)/* DeviceEnqueue */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {20,IR(0, 0),IR(10016, 15)/* LiteralSampler */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {21,IR(0, 0),IR(10031, 14)/* AtomicStorage */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {22,IR(0, 0),IR(10045, 6)/* Int16 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {23,IR(0, 0),IR(10051, 22)/* TessellationPointSize */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {24,IR(0, 0),IR(10073, 18)/* GeometryPointSize */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {25,IR(0, 0),IR(10091, 20)/* ImageGatherExtended */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {27,IR(0, 0),IR(10111, 24)/* StorageImageMultisample */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {28,IR(0, 0),IR(10135, 34)/* UniformBufferArrayDynamicIndexing */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {29,IR(0, 0),IR(10169, 33)/* SampledImageArrayDynamicIndexing */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {30,IR(0, 0),IR(10202, 34)/* StorageBufferArrayDynamicIndexing */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {31,IR(0, 0),IR(10236, 33)/* StorageImageArrayDynamicIndexing */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {32,IR(0, 0),IR(6574, 13)/* ClipDistance */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {33,IR(0, 0),IR(6587, 13)/* CullDistance */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {34,IR(0, 0),IR(10269, 15)/* ImageCubeArray */,IR(0, 0),IR(73, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {35,IR(0, 0),IR(6913, 18)/* SampleRateShading */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {36,IR(0, 0),IR(10301, 10)/* ImageRect */,IR(0, 0),IR(74, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {37,IR(0, 0),IR(10311, 12)/* SampledRect */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {38,IR(0, 0),IR(10323, 15)/* GenericPointer */,IR(0, 0),IR(1, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {39,IR(0, 0),IR(10338, 5)/* Int8 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {40,IR(0, 0),IR(10343, 16)/* InputAttachment */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {41,IR(0, 0),IR(10359, 16)/* SparseResidency */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {42,IR(0, 0),IR(10375, 7)/* MinLod */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {43,IR(0, 0),IR(10382, 10)/* Sampled1D */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {44,IR(0, 0),IR(10392, 8)/* Image1D */,IR(0, 0),IR(75, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {45,IR(0, 0),IR(10284, 17)/* SampledCubeArray */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {46,IR(0, 0),IR(10400, 14)/* SampledBuffer */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {47,IR(0, 0),IR(10414, 12)/* ImageBuffer */,IR(0, 0),IR(76, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {48,IR(0, 0),IR(10426, 13)/* ImageMSArray */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {49,IR(0, 0),IR(10439, 28)/* StorageImageExtendedFormats */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {50,IR(0, 0),IR(10467, 11)/* ImageQuery */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {51,IR(0, 0),IR(10478, 18)/* DerivativeControl */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {52,IR(0, 0),IR(10496, 22)/* InterpolationFunction */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {53,IR(0, 0),IR(10518, 18)/* TransformFeedback */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {54,IR(0, 0),IR(10536, 16)/* GeometryStreams */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {55,IR(0, 0),IR(10552, 30)/* StorageImageReadWithoutFormat */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {56,IR(0, 0),IR(10582, 31)/* StorageImageWriteWithoutFormat */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {57,IR(0, 0),IR(6783, 14)/* MultiViewport */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {58,IR(0, 0),IR(10613, 17)/* SubgroupDispatch */,IR(0, 0),IR(77, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {59,IR(0, 0),IR(10630, 13)/* NamedBarrier */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {60,IR(0, 0),IR(10643, 12)/* PipeStorage */,IR(0, 0),IR(78, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {61,IR(0, 0),IR(7164, 16)/* GroupNonUniform */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {62,IR(0, 0),IR(10655, 20)/* GroupNonUniformVote */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {63,IR(0, 0),IR(10675, 26)/* GroupNonUniformArithmetic */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {64,IR(0, 0),IR(7419, 22)/* GroupNonUniformBallot */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {65,IR(0, 0),IR(10701, 23)/* GroupNonUniformShuffle */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {66,IR(0, 0),IR(10724, 31)/* GroupNonUniformShuffleRelative */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {67,IR(0, 0),IR(10755, 25)/* GroupNonUniformClustered */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {68,IR(0, 0),IR(10780, 20)/* GroupNonUniformQuad */,IR(0, 0),IR(79, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {69,IR(0, 0),IR(6729, 12)/* ShaderLayer */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {70,IR(0, 0),IR(6797, 20)/* ShaderViewportIndex */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {71,IR(0, 0),IR(10800, 18)/* UniformDecoration */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4165,IR(0, 0),IR(7321, 16)/* CoreBuiltinsARM */,IR(0, 0),IR(1, 0),IR(34, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4166,IR(0, 0),IR(10818, 28)/* TileImageColorReadAccessEXT */,IR(0, 0),IR(1, 0),IR(35, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4167,IR(0, 0),IR(10846, 28)/* TileImageDepthReadAccessEXT */,IR(0, 0),IR(1, 0),IR(35, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4168,IR(0, 0),IR(10874, 30)/* TileImageStencilReadAccessEXT */,IR(0, 0),IR(1, 0),IR(35, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4174,IR(0, 0),IR(10904, 11)/* TensorsARM */,IR(0, 0),IR(1, 0),IR(36, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4175,IR(0, 0),IR(10915, 37)/* StorageTensorArrayDynamicIndexingARM */,IR(0, 0),IR(1, 0),IR(36, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4176,IR(0, 0),IR(10952, 40)/* StorageTensorArrayNonUniformIndexingARM */,IR(0, 0),IR(1, 0),IR(36, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4191,IR(0, 0),IR(10992, 9)/* GraphARM */,IR(0, 0),IR(1, 0),IR(37, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4201,IR(0, 0),IR(11001, 28)/* CooperativeMatrixLayoutsARM */,IR(0, 0),IR(1, 0),IR(38, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4212,IR(0, 0),IR(11029, 10)/* Float8EXT */,IR(0, 0),IR(1, 0),IR(39, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4213,IR(0, 0),IR(11039, 27)/* Float8CooperativeMatrixEXT */,IR(0, 0),IR(80, 2),IR(39, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4228,IR(0, 0),IR(11087, 10)/* Float6EXT */,IR(0, 0),IR(1, 0),IR(40, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4229,IR(0, 0),IR(11097, 10)/* Float4EXT */,IR(0, 0),IR(1, 0),IR(40, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4230,IR(0, 0),IR(11107, 22)/* Float8UnsignedE8M0EXT */,IR(0, 0),IR(1, 0),IR(40, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4231,IR(0, 0),IR(11129, 10)/* MXInt8EXT */,IR(0, 0),IR(1, 0),IR(40, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4232,IR(0, 0),IR(11139, 18)/* BitcastExtractEXT */,IR(0, 0),IR(1, 0),IR(40, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4422,IR(0, 0),IR(7646, 23)/* FragmentShadingRateKHR */,IR(0, 0),IR(3, 1),IR(7, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4423,IR(0, 0),IR(7180, 18)/* SubgroupBallotKHR */,IR(0, 0),IR(1, 0),IR(2, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4427,IR(0, 0),IR(7584, 15)/* DrawParameters */,IR(0, 0),IR(3, 1),IR(3, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4428,IR(0, 0),IR(11157, 33)/* WorkgroupMemoryExplicitLayoutKHR */,IR(0, 0),IR(3, 1),IR(41, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4429,IR(0, 0),IR(11190, 43)/* WorkgroupMemoryExplicitLayout8BitAccessKHR */,IR(0, 0),IR(82, 1),IR(41, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4430,IR(0, 0),IR(11233, 44)/* WorkgroupMemoryExplicitLayout16BitAccessKHR */,IR(0, 0),IR(82, 1),IR(41, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4431,IR(0, 0),IR(11277, 16)/* SubgroupVoteKHR */,IR(0, 0),IR(1, 0),IR(42, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4433,IR(0, 0),IR(11293, 25)/* StorageBuffer16BitAccess */,IR(24, 1),IR(1, 0),IR(43, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4434,IR(0, 0),IR(11346, 35)/* UniformAndStorageBuffer16BitAccess */,IR(25, 1),IR(83, 1),IR(43, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4435,IR(0, 0),IR(11398, 22)/* StoragePushConstant16 */,IR(0, 0),IR(1, 0),IR(43, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4436,IR(0, 0),IR(11420, 21)/* StorageInputOutput16 */,IR(0, 0),IR(1, 0),IR(43, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4437,IR(0, 0),IR(7681, 12)/* DeviceGroup */,IR(0, 0),IR(1, 0),IR(8, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4439,IR(0, 0),IR(7703, 10)/* MultiView */,IR(0, 0),IR(3, 1),IR(9, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4441,IR(0, 0),IR(11441, 30)/* VariablePointersStorageBuffer */,IR(0, 0),IR(3, 1),IR(44, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4442,IR(0, 0),IR(11471, 17)/* VariablePointers */,IR(0, 0),IR(84, 1),IR(44, 1),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4445,IR(0, 0),IR(11488, 17)/* AtomicStorageOps */,IR(0, 0),IR(85, 1),IR(45, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4447,IR(0, 0),IR(11505, 28)/* SampleMaskPostDepthCoverage */,IR(0, 0),IR(1, 0),IR(46, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4448,IR(0, 0),IR(11533, 24)/* StorageBuffer8BitAccess */,IR(0, 0),IR(1, 0),IR(47, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4449,IR(0, 0),IR(11557, 34)/* UniformAndStorageBuffer8BitAccess */,IR(0, 0),IR(86, 1),IR(47, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4450,IR(0, 0),IR(11591, 21)/* StoragePushConstant8 */,IR(0, 0),IR(1, 0),IR(47, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4464,IR(0, 0),IR(11612, 15)/* DenormPreserve */,IR(0, 0),IR(1, 0),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4465,IR(0, 0),IR(11627, 18)/* DenormFlushToZero */,IR(0, 0),IR(1, 0),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4466,IR(0, 0),IR(11645, 25)/* SignedZeroInfNanPreserve */,IR(0, 0),IR(1, 0),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4467,IR(0, 0),IR(11670, 16)/* RoundingModeRTE */,IR(0, 0),IR(1, 0),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4468,IR(0, 0),IR(11686, 16)/* RoundingModeRTZ */,IR(0, 0),IR(1, 0),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4471,IR(0, 0),IR(11702, 23)/* RayQueryProvisionalKHR */,IR(0, 0),IR(3, 1),IR(49, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4472,IR(0, 0),IR(11725, 12)/* RayQueryKHR */,IR(0, 0),IR(3, 1),IR(49, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4473,IR(0, 0),IR(11737, 19)/* UntypedPointersKHR */,IR(0, 0),IR(1, 0),IR(50, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4478,IR(0, 0),IR(11756, 32)/* RayTraversalPrimitiveCullingKHR */,IR(0, 0),IR(87, 2),IR(51, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4479,IR(0, 0),IR(6667, 14)/* RayTracingKHR */,IR(0, 0),IR(3, 1),IR(28, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4484,IR(0, 0),IR(11788, 26)/* TextureSampleWeightedQCOM */,IR(0, 0),IR(1, 0),IR(53, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4485,IR(0, 0),IR(11814, 21)/* TextureBoxFilterQCOM */,IR(0, 0),IR(1, 0),IR(53, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4486,IR(0, 0),IR(11835, 22)/* TextureBlockMatchQCOM */,IR(0, 0),IR(1, 0),IR(53, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4495,IR(0, 0),IR(7743, 16)/* TileShadingQCOM */,IR(0, 0),IR(3, 1),IR(54, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4496,IR(0, 0),IR(11857, 32)/* CooperativeMatrixConversionQCOM */,IR(0, 0),IR(89, 1),IR(55, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4498,IR(0, 0),IR(11889, 23)/* TextureBlockMatch2QCOM */,IR(0, 0),IR(1, 0),IR(56, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4504,IR(0, 0),IR(11912, 19)/* BFloat16MulAddQCOM */,IR(0, 0),IR(1, 0),IR(57, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4506,IR(0, 0),IR(11931, 17)/* SubgroupSizeQCOM */,IR(0, 0),IR(1, 0),IR(58, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4509,IR(0, 0),IR(11948, 26)/* VectorImageOperationsQCOM */,IR(0, 0),IR(1, 0),IR(59, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4539,IR(0, 0),IR(11974, 23)/* MultipleWaitQueuesQCOM */,IR(0, 0),IR(1, 0),IR(60, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4543,IR(0, 0),IR(11997, 22)/* ImageGatherLinearQCOM */,IR(0, 0),IR(1, 0),IR(61, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {4544,IR(0, 0),IR(12019, 29)/* ImageGatherExtendedModesQCOM */,IR(0, 0),IR(1, 0),IR(61, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5008,IR(0, 0),IR(12048, 16)/* Float16ImageAMD */,IR(0, 0),IR(3, 1),IR(62, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5009,IR(0, 0),IR(12064, 22)/* ImageGatherBiasLodAMD */,IR(0, 0),IR(3, 1),IR(63, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5010,IR(0, 0),IR(12086, 16)/* FragmentMaskAMD */,IR(0, 0),IR(3, 1),IR(64, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5013,IR(0, 0),IR(7980, 17)/* StencilExportEXT */,IR(0, 0),IR(3, 1),IR(11, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5015,IR(0, 0),IR(12102, 21)/* ImageReadWriteLodAMD */,IR(0, 0),IR(3, 1),IR(65, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5016,IR(0, 0),IR(12123, 14)/* Int64ImageEXT */,IR(0, 0),IR(70, 1),IR(66, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5055,IR(0, 0),IR(12137, 15)/* ShaderClockKHR */,IR(0, 0),IR(1, 0),IR(67, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5067,IR(0, 0),IR(8026, 18)/* ShaderEnqueueAMDX */,IR(0, 0),IR(3, 1),IR(68, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5087,IR(0, 0),IR(12152, 15)/* QuadControlKHR */,IR(0, 0),IR(1, 0),IR(69, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5112,IR(0, 0),IR(12167, 14)/* Int4TypeINTEL */,IR(0, 0),IR(1, 0),IR(70, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5114,IR(0, 0),IR(12181, 27)/* Int4CooperativeMatrixINTEL */,IR(0, 0),IR(90, 2),IR(70, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5116,IR(0, 0),IR(12208, 16)/* BFloat16TypeKHR */,IR(0, 0),IR(1, 0),IR(71, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5117,IR(0, 0),IR(12224, 22)/* BFloat16DotProductKHR */,IR(0, 0),IR(92, 1),IR(71, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5118,IR(0, 0),IR(12246, 29)/* BFloat16CooperativeMatrixKHR */,IR(0, 0),IR(93, 2),IR(71, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5120,IR(0, 0),IR(12275, 9)/* AbortKHR */,IR(0, 0),IR(1, 0),IR(72, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5128,IR(0, 0),IR(8075, 18)/* DescriptorHeapEXT */,IR(0, 0),IR(95, 1),IR(73, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5146,IR(0, 0),IR(12284, 16)/* ConstantDataKHR */,IR(0, 0),IR(1, 0),IR(74, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5156,IR(0, 0),IR(12300, 16)/* PoisonFreezeKHR */,IR(0, 0),IR(1, 0),IR(75, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5181,IR(0, 0),IR(12316, 15)/* WeakLinkageAMD */,IR(0, 0),IR(96, 1),IR(76, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5191,IR(0, 0),IR(8130, 46)/* RayTracingMultiLevelAccelerationStructureAMDX */,IR(0, 0),IR(62, 1),IR(77, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5192,IR(0, 0),IR(12331, 44)/* RayQueryMultiLevelAccelerationStructureAMDX */,IR(0, 0),IR(97, 1),IR(77, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5249,IR(0, 0),IR(12375, 29)/* SampleMaskOverrideCoverageNV */,IR(0, 0),IR(25, 1),IR(78, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5251,IR(0, 0),IR(12404, 28)/* GeometryShaderPassthroughNV */,IR(0, 0),IR(72, 1),IR(79, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5254,IR(0, 0),IR(6741, 28)/* ShaderViewportIndexLayerEXT */,IR(26, 1),IR(98, 1),IR(80, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5255,IR(0, 0),IR(8191, 21)/* ShaderViewportMaskNV */,IR(0, 0),IR(99, 1),IR(82, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5259,IR(0, 0),IR(8232, 19)/* ShaderStereoViewNV */,IR(0, 0),IR(100, 1),IR(14, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5260,IR(0, 0),IR(8293, 20)/* PerViewAttributesNV */,IR(0, 0),IR(40, 1),IR(83, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5265,IR(0, 0),IR(8351, 24)/* FragmentFullyCoveredEXT */,IR(0, 0),IR(3, 1),IR(17, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5266,IR(0, 0),IR(6681, 14)/* MeshShadingNV */,IR(0, 0),IR(3, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5282,IR(0, 0),IR(12459, 17)/* ImageFootprintNV */,IR(0, 0),IR(1, 0),IR(84, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5283,IR(0, 0),IR(6695, 15)/* MeshShadingEXT */,IR(0, 0),IR(3, 1),IR(23, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5284,IR(0, 0),IR(8541, 23)/* FragmentBarycentricKHR */,IR(27, 1),IR(1, 0),IR(19, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5288,IR(0, 0),IR(12498, 31)/* ComputeDerivativeGroupQuadsKHR */,IR(28, 1),IR(3, 1),IR(85, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5291,IR(0, 0),IR(8630, 19)/* FragmentDensityEXT */,IR(29, 1),IR(3, 1),IR(21, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5297,IR(0, 0),IR(12573, 30)/* GroupNonUniformPartitionedEXT */,IR(30, 1),IR(1, 0),IR(87, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5301,IR(0, 0),IR(12632, 17)/* ShaderNonUniform */,IR(31, 1),IR(3, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5302,IR(0, 0),IR(12669, 23)/* RuntimeDescriptorArray */,IR(32, 1),IR(3, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5303,IR(0, 0),IR(12718, 36)/* InputAttachmentArrayDynamicIndexing */,IR(33, 1),IR(101, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5304,IR(0, 0),IR(12793, 39)/* UniformTexelBufferArrayDynamicIndexing */,IR(34, 1),IR(76, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5305,IR(0, 0),IR(12874, 39)/* StorageTexelBufferArrayDynamicIndexing */,IR(35, 1),IR(102, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5306,IR(0, 0),IR(12955, 37)/* UniformBufferArrayNonUniformIndexing */,IR(36, 1),IR(103, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5307,IR(0, 0),IR(13032, 36)/* SampledImageArrayNonUniformIndexing */,IR(37, 1),IR(103, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5308,IR(0, 0),IR(13107, 37)/* StorageBufferArrayNonUniformIndexing */,IR(38, 1),IR(103, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5309,IR(0, 0),IR(13184, 36)/* StorageImageArrayNonUniformIndexing */,IR(39, 1),IR(103, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5310,IR(0, 0),IR(13259, 39)/* InputAttachmentArrayNonUniformIndexing */,IR(40, 1),IR(104, 2),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5311,IR(0, 0),IR(13340, 42)/* UniformTexelBufferArrayNonUniformIndexing */,IR(41, 1),IR(106, 2),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5312,IR(0, 0),IR(13427, 42)/* StorageTexelBufferArrayNonUniformIndexing */,IR(42, 1),IR(108, 2),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5336,IR(0, 0),IR(9245, 27)/* RayTracingPositionFetchKHR */,IR(0, 0),IR(3, 1),IR(90, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5340,IR(0, 0),IR(6654, 13)/* RayTracingNV */,IR(0, 0),IR(3, 1),IR(26, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5341,IR(0, 0),IR(9192, 23)/* RayTracingMotionBlurNV */,IR(0, 0),IR(3, 1),IR(27, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5345,IR(0, 0),IR(13514, 18)/* VulkanMemoryModel */,IR(43, 1),IR(1, 0),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5346,IR(0, 0),IR(13553, 29)/* VulkanMemoryModelDeviceScope */,IR(44, 1),IR(1, 0),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5347,IR(0, 0),IR(6517, 31)/* PhysicalStorageBufferAddresses */,IR(45, 1),IR(3, 1),IR(0, 2),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5350,IR(0, 0),IR(13648, 32)/* ComputeDerivativeGroupLinearKHR */,IR(46, 1),IR(3, 1),IR(85, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5353,IR(0, 0),IR(13711, 25)/* RayTracingProvisionalKHR */,IR(0, 0),IR(3, 1),IR(28, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5357,IR(0, 0),IR(13736, 20)/* CooperativeMatrixNV */,IR(0, 0),IR(3, 1),IR(92, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5363,IR(0, 0),IR(13756, 33)/* FragmentShaderSampleInterlockEXT */,IR(0, 0),IR(3, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5372,IR(0, 0),IR(13789, 38)/* FragmentShaderShadingRateInterlockEXT */,IR(0, 0),IR(3, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5373,IR(0, 0),IR(9560, 19)/* ShaderSMBuiltinsNV */,IR(0, 0),IR(3, 1),IR(30, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5378,IR(0, 0),IR(13827, 32)/* FragmentShaderPixelInterlockEXT */,IR(0, 0),IR(3, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5379,IR(0, 0),IR(13859, 25)/* DemoteToHelperInvocation */,IR(47, 1),IR(3, 1),IR(94, 1),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5380,IR(0, 0),IR(13912, 23)/* DisplacementMicromapNV */,IR(0, 0),IR(3, 1),IR(95, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5381,IR(0, 0),IR(13935, 29)/* RayTracingOpacityMicromapKHR */,IR(48, 1),IR(3, 1),IR(96, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5383,IR(0, 0),IR(13993, 26)/* ShaderInvocationReorderNV */,IR(0, 0),IR(62, 1),IR(98, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5388,IR(0, 0),IR(14019, 27)/* ShaderInvocationReorderEXT */,IR(0, 0),IR(62, 1),IR(99, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5390,IR(0, 0),IR(14046, 18)/* BindlessTextureNV */,IR(0, 0),IR(1, 0),IR(100, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5391,IR(0, 0),IR(14064, 25)/* RayQueryPositionFetchKHR */,IR(0, 0),IR(3, 1),IR(90, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5394,IR(0, 0),IR(14089, 20)/* CooperativeVectorNV */,IR(0, 0),IR(1, 0),IR(101, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5404,IR(0, 0),IR(14109, 22)/* AtomicFloat16VectorNV */,IR(0, 0),IR(1, 0),IR(102, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5409,IR(0, 0),IR(9306, 33)/* RayTracingDisplacementMicromapNV */,IR(0, 0),IR(62, 1),IR(95, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5414,IR(0, 0),IR(14131, 18)/* RawAccessChainsNV */,IR(0, 0),IR(1, 0),IR(103, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5418,IR(0, 0),IR(9449, 28)/* RayTracingSpheresGeometryNV */,IR(0, 0),IR(1, 0),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5419,IR(0, 0),IR(9488, 39)/* RayTracingLinearSweptSpheresGeometryNV */,IR(0, 0),IR(1, 0),IR(29, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5423,IR(0, 0),IR(14149, 20)/* PushConstantBanksNV */,IR(0, 0),IR(3, 1),IR(104, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5425,IR(0, 0),IR(14169, 14)/* LongVectorEXT */,IR(0, 0),IR(1, 0),IR(105, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5426,IR(0, 0),IR(14183, 23)/* Shader64BitIndexingEXT */,IR(0, 0),IR(1, 0),IR(106, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5429,IR(0, 0),IR(14206, 32)/* CooperativeMatrixConversionsEXT */,IR(0, 0),IR(1, 0),IR(107, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5430,IR(0, 0),IR(14238, 31)/* CooperativeMatrixReductionsEXT */,IR(49, 1),IR(1, 0),IR(108, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5431,IR(0, 0),IR(14299, 31)/* CooperativeMatrixConversionsNV */,IR(0, 0),IR(1, 0),IR(110, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5432,IR(0, 0),IR(14330, 41)/* CooperativeMatrixPerElementOperationsEXT */,IR(50, 1),IR(1, 0),IR(108, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5433,IR(0, 0),IR(14411, 36)/* CooperativeMatrixTensorAddressingNV */,IR(0, 0),IR(1, 0),IR(110, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5434,IR(0, 0),IR(14447, 30)/* CooperativeMatrixBlockLoadsNV */,IR(0, 0),IR(1, 0),IR(110, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5435,IR(0, 0),IR(14477, 28)/* CooperativeVectorTrainingNV */,IR(0, 0),IR(1, 0),IR(101, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5437,IR(0, 0),IR(9734, 41)/* RayTracingClusterAccelerationStructureNV */,IR(0, 0),IR(62, 1),IR(31, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5438,IR(0, 0),IR(14505, 34)/* CooperativeMatrixGetCoordinateEXT */,IR(0, 0),IR(1, 0),IR(107, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5439,IR(0, 0),IR(14539, 19)/* TensorAddressingNV */,IR(0, 0),IR(1, 0),IR(111, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5447,IR(0, 0),IR(14558, 32)/* CooperativeMatrixDecodeVectorNV */,IR(0, 0),IR(110, 1),IR(112, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5453,IR(0, 0),IR(14590, 35)/* ShaderEarlyAndLateFragmentTestsEXT */,IR(0, 0),IR(3, 1),IR(113, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5454,IR(0, 0),IR(14625, 21)/* CooperativeVectorEXT */,IR(0, 0),IR(1, 0),IR(114, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5455,IR(0, 0),IR(14646, 29)/* CooperativeVectorTrainingEXT */,IR(0, 0),IR(111, 1),IR(114, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5568,IR(0, 0),IR(14675, 21)/* SubgroupShuffleINTEL */,IR(0, 0),IR(1, 0),IR(115, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5569,IR(0, 0),IR(14696, 27)/* SubgroupBufferBlockIOINTEL */,IR(0, 0),IR(1, 0),IR(115, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5570,IR(0, 0),IR(14723, 26)/* SubgroupImageBlockIOINTEL */,IR(0, 0),IR(1, 0),IR(115, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5579,IR(0, 0),IR(14749, 31)/* SubgroupImageMediaBlockIOINTEL */,IR(0, 0),IR(1, 0),IR(116, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5582,IR(0, 0),IR(14780, 21)/* RoundToInfinityINTEL */,IR(0, 0),IR(1, 0),IR(117, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5583,IR(0, 0),IR(14801, 23)/* FloatingPointModeINTEL */,IR(0, 0),IR(1, 0),IR(117, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5584,IR(0, 0),IR(14824, 23)/* IntegerFunctions2INTEL */,IR(0, 0),IR(1, 0),IR(118, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5603,IR(0, 0),IR(14847, 22)/* FunctionPointersINTEL */,IR(0, 0),IR(1, 0),IR(119, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5604,IR(0, 0),IR(14869, 24)/* IndirectReferencesINTEL */,IR(0, 0),IR(1, 0),IR(119, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5606,IR(0, 0),IR(14893, 9)/* AsmINTEL */,IR(0, 0),IR(1, 0),IR(120, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5612,IR(0, 0),IR(14902, 23)/* AtomicFloat32MinMaxEXT */,IR(0, 0),IR(1, 0),IR(121, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5613,IR(0, 0),IR(14925, 23)/* AtomicFloat64MinMaxEXT */,IR(0, 0),IR(1, 0),IR(121, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5616,IR(0, 0),IR(14948, 23)/* AtomicFloat16MinMaxEXT */,IR(0, 0),IR(1, 0),IR(121, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5617,IR(0, 0),IR(14971, 19)/* VectorComputeINTEL */,IR(0, 0),IR(112, 1),IR(122, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5619,IR(0, 0),IR(14990, 15)/* VectorAnyINTEL */,IR(0, 0),IR(1, 0),IR(122, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5629,IR(0, 0),IR(15005, 16)/* ExpectAssumeKHR */,IR(0, 0),IR(1, 0),IR(123, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5696,IR(0, 0),IR(15021, 33)/* SubgroupAvcMotionEstimationINTEL */,IR(0, 0),IR(1, 0),IR(124, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5697,IR(0, 0),IR(15054, 38)/* SubgroupAvcMotionEstimationIntraINTEL */,IR(0, 0),IR(1, 0),IR(124, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5698,IR(0, 0),IR(15092, 39)/* SubgroupAvcMotionEstimationChromaINTEL */,IR(0, 0),IR(1, 0),IR(124, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5817,IR(0, 0),IR(15131, 25)/* VariableLengthArrayINTEL */,IR(0, 0),IR(1, 0),IR(125, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5821,IR(0, 0),IR(15156, 26)/* FunctionFloatControlINTEL */,IR(0, 0),IR(1, 0),IR(117, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5824,IR(0, 0),IR(15182, 27)/* FPGAMemoryAttributesALTERA */,IR(51, 1),IR(1, 0),IR(126, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5837,IR(0, 0),IR(15235, 20)/* FPFastMathModeINTEL */,IR(0, 0),IR(0, 1),IR(128, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5844,IR(0, 0),IR(15255, 33)/* ArbitraryPrecisionIntegersALTERA */,IR(52, 1),IR(1, 0),IR(129, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5845,IR(0, 0),IR(15320, 38)/* ArbitraryPrecisionFloatingPointALTERA */,IR(53, 1),IR(1, 0),IR(131, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5886,IR(0, 0),IR(15395, 30)/* UnstructuredLoopControlsINTEL */,IR(0, 0),IR(1, 0),IR(133, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5888,IR(0, 0),IR(15425, 23)/* FPGALoopControlsALTERA */,IR(54, 1),IR(1, 0),IR(134, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5892,IR(0, 0),IR(15470, 22)/* KernelAttributesINTEL */,IR(0, 0),IR(1, 0),IR(136, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5897,IR(0, 0),IR(15492, 26)/* FPGAKernelAttributesINTEL */,IR(0, 0),IR(1, 0),IR(136, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5898,IR(0, 0),IR(15518, 25)/* FPGAMemoryAccessesALTERA */,IR(55, 1),IR(1, 0),IR(137, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5904,IR(0, 0),IR(15567, 28)/* FPGAClusterAttributesALTERA */,IR(56, 1),IR(1, 0),IR(139, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5906,IR(0, 0),IR(15622, 15)/* LoopFuseALTERA */,IR(57, 1),IR(1, 0),IR(141, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5908,IR(0, 0),IR(15651, 21)/* FPGADSPControlALTERA */,IR(58, 1),IR(1, 0),IR(143, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5910,IR(0, 0),IR(15692, 26)/* MemoryAccessAliasingINTEL */,IR(0, 0),IR(1, 0),IR(145, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5916,IR(0, 0),IR(15718, 41)/* FPGAInvocationPipeliningAttributesALTERA */,IR(59, 1),IR(1, 0),IR(146, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5920,IR(0, 0),IR(15799, 25)/* FPGABufferLocationALTERA */,IR(60, 1),IR(1, 0),IR(148, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5922,IR(0, 0),IR(15848, 35)/* ArbitraryPrecisionFixedPointALTERA */,IR(61, 1),IR(1, 0),IR(150, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5935,IR(0, 0),IR(15917, 24)/* USMStorageClassesALTERA */,IR(62, 1),IR(1, 0),IR(152, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5939,IR(0, 0),IR(15964, 30)/* RuntimeAlignedAttributeALTERA */,IR(63, 1),IR(1, 0),IR(154, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5943,IR(0, 0),IR(16023, 14)/* IOPipesALTERA */,IR(64, 1),IR(1, 0),IR(156, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5945,IR(0, 0),IR(16050, 20)/* BlockingPipesALTERA */,IR(65, 1),IR(1, 0),IR(158, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {5948,IR(0, 0),IR(16089, 14)/* FPGARegALTERA */,IR(66, 1),IR(1, 0),IR(160, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6016,IR(0, 0),IR(16116, 19)/* DotProductInputAll */,IR(67, 1),IR(1, 0),IR(162, 1),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6017,IR(0, 0),IR(16157, 22)/* DotProductInput4x8Bit */,IR(68, 1),IR(113, 1),IR(162, 1),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6018,IR(0, 0),IR(16204, 28)/* DotProductInput4x8BitPacked */,IR(69, 1),IR(1, 0),IR(162, 1),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6019,IR(0, 0),IR(16263, 11)/* DotProduct */,IR(70, 1),IR(1, 0),IR(162, 1),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6020,IR(0, 0),IR(9787, 15)/* RayCullMaskKHR */,IR(0, 0),IR(1, 0),IR(32, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6022,IR(0, 0),IR(11066, 21)/* CooperativeMatrixKHR */,IR(0, 0),IR(1, 0),IR(163, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6024,IR(0, 0),IR(16288, 24)/* ReplicatedCompositesEXT */,IR(0, 0),IR(1, 0),IR(164, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6025,IR(0, 0),IR(16312, 16)/* BitInstructions */,IR(0, 0),IR(1, 0),IR(165, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6026,IR(0, 0),IR(16328, 25)/* GroupNonUniformRotateKHR */,IR(0, 0),IR(79, 1),IR(166, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6029,IR(0, 0),IR(16353, 15)/* FloatControls2 */,IR(0, 0),IR(1, 0),IR(167, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6030,IR(0, 0),IR(16368, 7)/* FMAKHR */,IR(0, 0),IR(1, 0),IR(168, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6032,IR(0, 0),IR(16375, 42)/* RayTracingOpacityMicromapExecutionModeKHR */,IR(0, 0),IR(3, 1),IR(169, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6033,IR(0, 0),IR(16417, 20)/* AtomicFloat32AddEXT */,IR(0, 0),IR(1, 0),IR(170, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6034,IR(0, 0),IR(16437, 20)/* AtomicFloat64AddEXT */,IR(0, 0),IR(1, 0),IR(170, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6089,IR(0, 0),IR(16457, 20)/* LongCompositesINTEL */,IR(0, 0),IR(1, 0),IR(171, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6094,IR(0, 0),IR(16477, 11)/* OptNoneEXT */,IR(71, 1),IR(1, 0),IR(172, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6095,IR(0, 0),IR(16501, 20)/* AtomicFloat16AddEXT */,IR(0, 0),IR(1, 0),IR(174, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6114,IR(0, 0),IR(16521, 21)/* DebugInfoModuleINTEL */,IR(0, 0),IR(1, 0),IR(175, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6115,IR(0, 0),IR(16542, 24)/* BFloat16ConversionINTEL */,IR(0, 0),IR(1, 0),IR(176, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6141,IR(0, 0),IR(16566, 16)/* SplitBarrierEXT */,IR(72, 1),IR(1, 0),IR(177, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6144,IR(0, 0),IR(16600, 19)/* ArithmeticFenceEXT */,IR(0, 0),IR(1, 0),IR(179, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6150,IR(0, 0),IR(16619, 30)/* FPGAClusterAttributesV2ALTERA */,IR(73, 1),IR(114, 1),IR(139, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6161,IR(0, 0),IR(16678, 28)/* FPGAKernelAttributesv2INTEL */,IR(0, 0),IR(115, 1),IR(136, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6162,IR(0, 0),IR(16706, 19)/* TaskSequenceALTERA */,IR(74, 1),IR(1, 0),IR(180, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6169,IR(0, 0),IR(16743, 16)/* FPMaxErrorINTEL */,IR(0, 0),IR(1, 0),IR(182, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6171,IR(0, 0),IR(16759, 25)/* FPGALatencyControlALTERA */,IR(75, 1),IR(1, 0),IR(183, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6174,IR(0, 0),IR(16808, 29)/* FPGAArgumentInterfacesALTERA */,IR(76, 1),IR(1, 0),IR(185, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6185,IR(0, 0),IR(9859, 19)/* DeviceBarrierINTEL */,IR(0, 0),IR(1, 0),IR(187, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6187,IR(0, 0),IR(16865, 30)/* GlobalVariableHostAccessINTEL */,IR(0, 0),IR(1, 0),IR(188, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6189,IR(0, 0),IR(16895, 36)/* GlobalVariableFPGADecorationsALTERA */,IR(77, 1),IR(1, 0),IR(189, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6207,IR(0, 0),IR(16966, 28)/* SubgroupBitcastShuffleINTEL */,IR(0, 0),IR(1, 0),IR(191, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6209,IR(0, 0),IR(16994, 36)/* Float8MatrixMultiplyAccumulateINTEL */,IR(0, 0),IR(1, 0),IR(192, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6210,IR(0, 0),IR(17030, 36)/* Float4MatrixMultiplyAccumulateINTEL */,IR(0, 0),IR(1, 0),IR(193, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6215,IR(0, 0),IR(17066, 26)/* FloatConversionsFToFINTEL */,IR(0, 0),IR(1, 0),IR(194, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6216,IR(0, 0),IR(17092, 26)/* FloatConversionsFToSINTEL */,IR(0, 0),IR(1, 0),IR(194, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6220,IR(0, 0),IR(17118, 28)/* SubgroupBufferPrefetchINTEL */,IR(0, 0),IR(1, 0),IR(195, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6226,IR(0, 0),IR(17146, 22)/* BFloat16ArithmeticEXT */,IR(0, 0),IR(92, 1),IR(196, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6228,IR(0, 0),IR(17168, 23)/* Subgroup2DBlockIOINTEL */,IR(0, 0),IR(1, 0),IR(197, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6229,IR(0, 0),IR(17191, 30)/* Subgroup2DBlockTransformINTEL */,IR(0, 0),IR(116, 1),IR(197, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6230,IR(0, 0),IR(17221, 30)/* Subgroup2DBlockTransposeINTEL */,IR(0, 0),IR(116, 1),IR(197, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6236,IR(0, 0),IR(17251, 38)/* SubgroupMatrixMultiplyAccumulateINTEL */,IR(0, 0),IR(1, 0),IR(198, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6241,IR(0, 0),IR(17289, 28)/* TernaryBitwiseFunctionINTEL */,IR(0, 0),IR(1, 0),IR(199, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6243,IR(0, 0),IR(17317, 32)/* UntypedVariableLengthArrayINTEL */,IR(0, 0),IR(117, 2),IR(125, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6245,IR(0, 0),IR(17349, 21)/* SpecConditionalINTEL */,IR(0, 0),IR(1, 0),IR(200, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6246,IR(0, 0),IR(17370, 22)/* FunctionVariantsINTEL */,IR(0, 0),IR(119, 1),IR(200, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6255,IR(0, 0),IR(17392, 23)/* AtomicBFloat16AddINTEL */,IR(0, 0),IR(92, 1),IR(201, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6256,IR(0, 0),IR(17415, 26)/* AtomicBFloat16MinMaxINTEL */,IR(0, 0),IR(92, 1),IR(201, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6257,IR(0, 0),IR(17441, 18)/* PredicatedIOINTEL */,IR(0, 0),IR(1, 0),IR(202, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6260,IR(0, 0),IR(17459, 32)/* AtomicInt16CompareExchangeINTEL */,IR(0, 0),IR(120, 1),IR(201, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6261,IR(0, 0),IR(17491, 18)/* Int16AtomicsINTEL */,IR(0, 0),IR(121, 1),IR(201, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6262,IR(0, 0),IR(17509, 29)/* AtomicBFloat16LoadStoreINTEL */,IR(0, 0),IR(92, 1),IR(201, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6265,IR(0, 0),IR(17538, 23)/* RoundedDivideSqrtINTEL */,IR(0, 0),IR(1, 0),IR(203, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6266,IR(0, 0),IR(17561, 11)/* PauseINTEL */,IR(0, 0),IR(1, 0),IR(204, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6400,IR(0, 0),IR(17572, 26)/* GroupUniformArithmeticKHR */,IR(0, 0),IR(1, 0),IR(205, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6425,IR(0, 0),IR(17598, 27)/* TensorFloat32RoundingINTEL */,IR(0, 0),IR(1, 0),IR(206, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6427,IR(0, 0),IR(17625, 25)/* MaskedGatherScatterINTEL */,IR(0, 0),IR(1, 0),IR(207, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6441,IR(0, 0),IR(17650, 19)/* CacheControlsINTEL */,IR(0, 0),IR(1, 0),IR(208, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6460,IR(0, 0),IR(17669, 20)/* RegisterLimitsINTEL */,IR(0, 0),IR(1, 0),IR(209, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6528,IR(0, 0),IR(17689, 20)/* BindlessImagesINTEL */,IR(0, 0),IR(1, 0),IR(210, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6912,IR(0, 0),IR(17709, 33)/* DotProductFloat16AccFloat32VALVE */,IR(0, 0),IR(122, 1),IR(211, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6913,IR(0, 0),IR(17742, 33)/* DotProductFloat16AccFloat16VALVE */,IR(0, 0),IR(122, 1),IR(211, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6914,IR(0, 0),IR(17775, 27)/* DotProductBFloat16AccVALVE */,IR(0, 0),IR(92, 1),IR(211, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {6915,IR(0, 0),IR(17802, 32)/* DotProductFloat8AccFloat32VALVE */,IR(0, 0),IR(123, 1),IR(211, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {7041,IR(0, 0),IR(17834, 17)/* IntrinsicSAMSUNG */,IR(0, 0),IR(1, 0),IR(212, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_CAPABILITY
  {0,IR(0, 0),IR(17851, 12)/* Unspecified */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {1,IR(0, 0),IR(17863, 8)/* Address */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {2,IR(0, 0),IR(17871, 8)/* Boolean */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {3,IR(0, 0),IR(17879, 6)/* Float */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {4,IR(0, 0),IR(17885, 7)/* Signed */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {5,IR(0, 0),IR(17892, 11)/* SignedChar */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {6,IR(0, 0),IR(17903, 9)/* Unsigned */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {7,IR(0, 0),IR(17912, 13)/* UnsignedChar */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {0,IR(0, 0),IR(17925, 6)/* Class */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE
  {1,IR(0, 0),IR(17931, 10)/* Structure */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE
  {2,IR(0, 0),IR(17941, 6)/* Union */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE
  {0,IR(0, 0),IR(17947, 15)/* ImportedModule */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY
  {1,IR(0, 0),IR(17962, 20)/* ImportedDeclaration */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {1,IR(0, 0),IR(17987, 16)/* FlagIsProtected */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {2,IR(0, 0),IR(18003, 14)/* FlagIsPrivate */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {3,IR(0, 0),IR(18017, 13)/* FlagIsPublic */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {4,IR(0, 0),IR(18030, 12)/* FlagIsLocal */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {8,IR(0, 0),IR(18042, 17)/* FlagIsDefinition */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {16,IR(0, 0),IR(18059, 12)/* FlagFwdDecl */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {32,IR(0, 0),IR(18071, 15)/* FlagArtificial */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {64,IR(0, 0),IR(18086, 13)/* FlagExplicit */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {128,IR(0, 0),IR(18099, 15)/* FlagPrototyped */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {256,IR(0, 0),IR(18114, 18)/* FlagObjectPointer */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {512,IR(0, 0),IR(18132, 17)/* FlagStaticMember */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {1024,IR(0, 0),IR(18149, 21)/* FlagIndirectVariable */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {2048,IR(0, 0),IR(18170, 20)/* FlagLValueReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {4096,IR(0, 0),IR(18190, 20)/* FlagRValueReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {8192,IR(0, 0),IR(18210, 16)/* FlagIsOptimized */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {16384,IR(0, 0),IR(18226, 16)/* FlagIsEnumClass */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {32768,IR(0, 0),IR(18242, 20)/* FlagTypePassByValue */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {65536,IR(0, 0),IR(18262, 24)/* FlagTypePassByReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {0,IR(0, 0),IR(18286, 6)/* Deref */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {1,IR(0, 0),IR(18292, 5)/* Plus */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {2,IR(0, 0),IR(18297, 6)/* Minus */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {3,IR(0, 1),IR(18336, 11)/* PlusUconst */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {4,IR(1, 2),IR(18347, 9)/* BitPiece */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {5,IR(0, 0),IR(18356, 5)/* Swap */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {6,IR(0, 0),IR(18361, 7)/* Xderef */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {7,IR(0, 0),IR(18368, 11)/* StackValue */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {8,IR(0, 1),IR(18379, 7)/* Constu */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {9,IR(1, 2),IR(18386, 9)/* Fragment */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {0,IR(0, 0),IR(18395, 10)/* ConstType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {1,IR(0, 0),IR(18405, 13)/* VolatileType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {2,IR(0, 0),IR(18418, 13)/* RestrictType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {3,IR(0, 0),IR(18431, 11)/* AtomicType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {0,IR(0, 0),IR(18442, 11)/* Float16EXT */,IR(78, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {1,IR(0, 0),IR(18463, 11)/* Float32EXT */,IR(79, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {2,IR(0, 0),IR(18484, 11)/* Float64EXT */,IR(80, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {3,IR(0, 0),IR(18505, 14)/* SignedInt8EXT */,IR(81, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {4,IR(0, 0),IR(18532, 15)/* SignedInt16EXT */,IR(82, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {5,IR(0, 0),IR(18561, 15)/* SignedInt32EXT */,IR(83, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {6,IR(0, 0),IR(18590, 15)/* SignedInt64EXT */,IR(84, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {7,IR(0, 0),IR(18619, 16)/* UnsignedInt8EXT */,IR(85, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {8,IR(0, 0),IR(18650, 17)/* UnsignedInt16EXT */,IR(86, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {9,IR(0, 0),IR(18683, 17)/* UnsignedInt32EXT */,IR(87, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {10,IR(0, 0),IR(18716, 17)/* UnsignedInt64EXT */,IR(88, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {1000491000,IR(0, 0),IR(18749, 20)/* SignedInt8PackedEXT */,IR(89, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {1000491001,IR(0, 0),IR(18788, 22)/* UnsignedInt8PackedEXT */,IR(90, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {1000491002,IR(0, 0),IR(18831, 13)/* FloatE4M3EXT */,IR(91, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {1000491003,IR(0, 0),IR(18856, 13)/* FloatE5M2EXT */,IR(92, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COMPONENT_TYPE
  {0,IR(0, 0),IR(18881, 12)/* RowMajorKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {1,IR(0, 0),IR(18893, 15)/* ColumnMajorKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {4202,IR(0, 0),IR(18908, 25)/* RowBlockedInterleavedARM */,IR(0, 0),IR(124, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {4203,IR(0, 0),IR(18933, 28)/* ColumnBlockedInterleavedARM */,IR(0, 0),IR(124, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {0,IR(0, 0),IR(18961, 8)/* NoneKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {1,IR(0, 0),IR(18969, 27)/* MatrixASignedComponentsKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {2,IR(0, 0),IR(18996, 27)/* MatrixBSignedComponentsKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {4,IR(0, 0),IR(19023, 27)/* MatrixCSignedComponentsKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {8,IR(0, 0),IR(19050, 32)/* MatrixResultSignedComponentsKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {16,IR(0, 0),IR(19082, 26)/* SaturatingAccumulationKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {1,IR(0, 0),IR(19108, 4)/* Row */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE
  {2,IR(0, 0),IR(19112, 7)/* Column */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE
  {4,IR(0, 0),IR(19119, 4)/* 2x2 */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE
  {0,IR(0, 0),IR(19123, 11)/* MatrixAKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE
  {1,IR(0, 0),IR(19134, 11)/* MatrixBKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE
  {2,IR(0, 0),IR(19145, 21)/* MatrixAccumulatorKHR */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE
  {0,IR(0, 0),IR(19166, 12)/* RowMajorEXT */,IR(93, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {1,IR(0, 0),IR(19189, 15)/* ColumnMajorEXT */,IR(94, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {2,IR(0, 0),IR(19218, 22)/* InferencingOptimalEXT */,IR(95, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {3,IR(0, 0),IR(19261, 19)/* TrainingOptimalEXT */,IR(96, 1),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {0,IR(0, 0),IR(17851, 12)/* Unspecified */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {1,IR(0, 0),IR(17863, 8)/* Address */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {2,IR(0, 0),IR(17871, 8)/* Boolean */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {4,IR(0, 0),IR(17879, 6)/* Float */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {5,IR(0, 0),IR(17885, 7)/* Signed */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {6,IR(0, 0),IR(17892, 11)/* SignedChar */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {7,IR(0, 0),IR(17903, 9)/* Unsigned */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {8,IR(0, 0),IR(17912, 13)/* UnsignedChar */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {0,IR(0, 0),IR(17925, 6)/* Class */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE
  {1,IR(0, 0),IR(17931, 10)/* Structure */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE
  {2,IR(0, 0),IR(17941, 6)/* Union */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {1,IR(0, 0),IR(17987, 16)/* FlagIsProtected */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {2,IR(0, 0),IR(18003, 14)/* FlagIsPrivate */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {3,IR(0, 0),IR(18017, 13)/* FlagIsPublic */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {4,IR(0, 0),IR(18030, 12)/* FlagIsLocal */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {8,IR(0, 0),IR(18042, 17)/* FlagIsDefinition */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {16,IR(0, 0),IR(18059, 12)/* FlagFwdDecl */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {32,IR(0, 0),IR(18071, 15)/* FlagArtificial */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {64,IR(0, 0),IR(18086, 13)/* FlagExplicit */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {128,IR(0, 0),IR(18099, 15)/* FlagPrototyped */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {256,IR(0, 0),IR(18114, 18)/* FlagObjectPointer */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {512,IR(0, 0),IR(18132, 17)/* FlagStaticMember */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {1024,IR(0, 0),IR(18149, 21)/* FlagIndirectVariable */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {2048,IR(0, 0),IR(18170, 20)/* FlagLValueReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {4096,IR(0, 0),IR(18190, 20)/* FlagRValueReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {8192,IR(0, 0),IR(18210, 16)/* FlagIsOptimized */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {0,IR(0, 0),IR(18286, 6)/* Deref */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {1,IR(0, 0),IR(18292, 5)/* Plus */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {2,IR(0, 0),IR(18297, 6)/* Minus */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {3,IR(0, 1),IR(18336, 11)/* PlusUconst */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {4,IR(1, 2),IR(18347, 9)/* BitPiece */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {5,IR(0, 0),IR(18356, 5)/* Swap */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {6,IR(0, 0),IR(18361, 7)/* Xderef */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {7,IR(0, 0),IR(18368, 11)/* StackValue */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {8,IR(0, 1),IR(18379, 7)/* Constu */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_OPERATION
  {0,IR(0, 0),IR(18395, 10)/* ConstType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER
  {1,IR(0, 0),IR(18405, 13)/* VolatileType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER
  {2,IR(0, 0),IR(18418, 13)/* RestrictType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER
  {0,IR(0, 0),IR(19298, 17)/* RelaxedPrecision */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {1,IR(0, 1),IR(19315, 7)/* SpecId */,IR(0, 0),IR(125, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {2,IR(0, 0),IR(19322, 6)/* Block */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {3,IR(0, 0),IR(19328, 12)/* BufferBlock */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),SPV_SPIRV_VERSION_WORD(1,3)}, // SPV_OPERAND_TYPE_DECORATION
  {4,IR(0, 0),IR(19340, 9)/* RowMajor */,IR(0, 0),IR(69, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5,IR(0, 0),IR(19349, 9)/* ColMajor */,IR(0, 0),IR(69, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6,IR(0, 1),IR(19358, 12)/* ArrayStride */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {7,IR(0, 1),IR(19370, 13)/* MatrixStride */,IR(0, 0),IR(69, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {8,IR(0, 0),IR(19383, 11)/* GLSLShared */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {9,IR(0, 0),IR(19394, 11)/* GLSLPacked */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {10,IR(0, 0),IR(19405, 8)/* CPacked */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {11,IR(3, 1),IR(19439, 8)/* BuiltIn */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {13,IR(0, 0),IR(19447, 14)/* NoPerspective */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {14,IR(0, 0),IR(19461, 5)/* Flat */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {15,IR(0, 0),IR(19466, 6)/* Patch */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {16,IR(0, 0),IR(19472, 9)/* Centroid */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {17,IR(0, 0),IR(19481, 7)/* Sample */,IR(0, 0),IR(25, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {18,IR(0, 0),IR(19488, 10)/* Invariant */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {19,IR(0, 0),IR(19498, 9)/* Restrict */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {20,IR(0, 0),IR(19507, 8)/* Aliased */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {21,IR(0, 0),IR(19515, 9)/* Volatile */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {22,IR(0, 0),IR(19524, 9)/* Constant */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {23,IR(0, 0),IR(19533, 9)/* Coherent */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {24,IR(0, 0),IR(19542, 12)/* NonWritable */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {25,IR(0, 0),IR(19554, 12)/* NonReadable */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {26,IR(0, 0),IR(19566, 8)/* Uniform */,IR(0, 0),IR(127, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {27,IR(4, 1),IR(19600, 10)/* UniformId */,IR(0, 0),IR(127, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {28,IR(0, 0),IR(19610, 20)/* SaturatedConversion */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {29,IR(0, 1),IR(19630, 7)/* Stream */,IR(0, 0),IR(129, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {30,IR(0, 1),IR(19637, 9)/* Location */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {31,IR(0, 1),IR(19646, 10)/* Component */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {32,IR(0, 1),IR(19656, 6)/* Index */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {33,IR(0, 1),IR(19662, 8)/* Binding */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {34,IR(0, 1),IR(19670, 14)/* DescriptorSet */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {35,IR(0, 1),IR(19684, 7)/* Offset */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {36,IR(0, 1),IR(19691, 10)/* XfbBuffer */,IR(0, 0),IR(130, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {37,IR(0, 1),IR(19701, 10)/* XfbStride */,IR(0, 0),IR(130, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {38,IR(5, 1),IR(19757, 14)/* FuncParamAttr */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {39,IR(6, 1),IR(19805, 15)/* FPRoundingMode */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {40,IR(7, 1),IR(19855, 15)/* FPFastMathMode */,IR(0, 0),IR(131, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {41,IR(8, 2),IR(19932, 18)/* LinkageAttributes */,IR(0, 0),IR(96, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {42,IR(0, 0),IR(19950, 14)/* NoContraction */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {43,IR(0, 1),IR(19964, 21)/* InputAttachmentIndex */,IR(0, 0),IR(101, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {44,IR(0, 1),IR(19985, 10)/* Alignment */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {45,IR(0, 1),IR(19995, 14)/* MaxByteOffset */,IR(0, 0),IR(1, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {46,IR(10, 1),IR(20029, 12)/* AlignmentId */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,2),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {47,IR(10, 1),IR(20041, 16)/* MaxByteOffsetId */,IR(0, 0),IR(1, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,2),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4216,IR(0, 0),IR(20057, 44)/* SaturatedToLargestFloat8NormalConversionEXT */,IR(0, 0),IR(123, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4469,IR(0, 0),IR(20101, 13)/* NoSignedWrap */,IR(0, 0),IR(1, 0),IR(213, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4470,IR(0, 0),IR(20114, 15)/* NoUnsignedWrap */,IR(0, 0),IR(1, 0),IR(213, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4487,IR(0, 0),IR(20129, 18)/* WeightTextureQCOM */,IR(0, 0),IR(1, 0),IR(53, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4488,IR(0, 0),IR(20147, 22)/* BlockMatchTextureQCOM */,IR(0, 0),IR(1, 0),IR(53, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4499,IR(0, 0),IR(20169, 22)/* BlockMatchSamplerQCOM */,IR(0, 0),IR(1, 0),IR(56, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {4999,IR(0, 0),IR(20191, 18)/* ExplicitInterpAMD */,IR(0, 0),IR(1, 0),IR(10, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5019,IR(10, 1),IR(20209, 32)/* NodeSharesPayloadLimitsWithAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5020,IR(10, 1),IR(20241, 20)/* NodeMaxPayloadsAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5078,IR(0, 0),IR(20261, 23)/* TrackFinishWritingAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5091,IR(10, 1),IR(20284, 20)/* PayloadNodeNameAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5098,IR(10, 1),IR(20304, 25)/* PayloadNodeBaseIndexAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5099,IR(0, 0),IR(20329, 27)/* PayloadNodeSparseArrayAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5100,IR(10, 1),IR(20356, 25)/* PayloadNodeArraySizeAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5105,IR(0, 0),IR(20381, 28)/* PayloadDispatchIndirectAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5124,IR(10, 1),IR(20409, 17)/* ArrayStrideIdEXT */,IR(0, 0),IR(44, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5125,IR(10, 1),IR(20426, 12)/* OffsetIdEXT */,IR(0, 0),IR(44, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5145,IR(0, 0),IR(20438, 14)/* UTFEncodedKHR */,IR(0, 0),IR(133, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5248,IR(0, 0),IR(20452, 19)/* OverrideCoverageNV */,IR(0, 0),IR(134, 1),IR(78, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5250,IR(0, 0),IR(20471, 14)/* PassthroughNV */,IR(0, 0),IR(135, 1),IR(79, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5252,IR(0, 0),IR(20485, 19)/* ViewportRelativeNV */,IR(0, 0),IR(100, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5256,IR(0, 1),IR(20504, 28)/* SecondaryViewportRelativeNV */,IR(0, 0),IR(48, 1),IR(14, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5271,IR(0, 0),IR(20532, 16)/* PerPrimitiveEXT */,IR(97, 1),IR(136, 2),IR(214, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5272,IR(0, 0),IR(20563, 10)/* PerViewNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5273,IR(0, 0),IR(20573, 10)/* PerTaskNV */,IR(0, 0),IR(52, 1),IR(18, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5285,IR(0, 0),IR(20583, 13)/* PerVertexKHR */,IR(98, 1),IR(53, 1),IR(19, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5300,IR(0, 0),IR(20608, 11)/* NonUniform */,IR(99, 1),IR(103, 1),IR(89, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5355,IR(0, 0),IR(20633, 16)/* RestrictPointer */,IR(100, 1),IR(2, 1),IR(0, 2),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5356,IR(0, 0),IR(20668, 15)/* AliasedPointer */,IR(101, 1),IR(2, 1),IR(0, 2),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5358,IR(0, 1),IR(20701, 15)/* MemberOffsetNV */,IR(0, 0),IR(138, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5386,IR(0, 0),IR(20716, 30)/* HitObjectShaderRecordBufferNV */,IR(0, 0),IR(139, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5389,IR(0, 0),IR(20746, 31)/* HitObjectShaderRecordBufferEXT */,IR(0, 0),IR(140, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5397,IR(0, 1),IR(20777, 7)/* BankNV */,IR(0, 0),IR(138, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5398,IR(0, 0),IR(20784, 18)/* BindlessSamplerNV */,IR(0, 0),IR(141, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5399,IR(0, 0),IR(20802, 16)/* BindlessImageNV */,IR(0, 0),IR(141, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5400,IR(0, 0),IR(20818, 15)/* BoundSamplerNV */,IR(0, 0),IR(141, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5401,IR(0, 0),IR(20833, 13)/* BoundImageNV */,IR(0, 0),IR(141, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5440,IR(0, 0),IR(20846, 30)/* CooperativeMatrixTransposeEXT */,IR(0, 0),IR(142, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5599,IR(0, 1),IR(20876, 14)/* SIMTCallINTEL */,IR(0, 0),IR(143, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5602,IR(0, 0),IR(20890, 26)/* ReferencedIndirectlyINTEL */,IR(0, 0),IR(144, 1),IR(119, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5607,IR(11, 1),IR(20916, 13)/* ClobberINTEL */,IR(0, 0),IR(145, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5608,IR(0, 0),IR(20929, 17)/* SideEffectsINTEL */,IR(0, 0),IR(145, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5624,IR(0, 0),IR(20946, 27)/* VectorComputeVariableINTEL */,IR(0, 0),IR(143, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5625,IR(0, 1),IR(20973, 21)/* FuncParamIOKindINTEL */,IR(0, 0),IR(143, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5626,IR(0, 0),IR(20994, 27)/* VectorComputeFunctionINTEL */,IR(0, 0),IR(143, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5627,IR(0, 0),IR(21021, 15)/* StackCallINTEL */,IR(0, 0),IR(143, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5628,IR(0, 1),IR(21036, 26)/* GlobalVariableOffsetINTEL */,IR(0, 0),IR(143, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5634,IR(10, 1),IR(21062, 14)/* CounterBuffer */,IR(102, 1),IR(1, 0),IR(216, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5635,IR(11, 1),IR(21100, 13)/* UserSemantic */,IR(103, 1),IR(1, 0),IR(216, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5636,IR(11, 1),IR(21132, 15)/* UserTypeGOOGLE */,IR(0, 0),IR(1, 0),IR(217, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5822,IR(12, 2),IR(21147, 26)/* FunctionRoundingModeINTEL */,IR(0, 0),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5823,IR(14, 2),IR(21204, 24)/* FunctionDenormModeINTEL */,IR(0, 0),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5825,IR(0, 0),IR(21228, 15)/* RegisterALTERA */,IR(104, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5826,IR(11, 1),IR(21257, 13)/* MemoryALTERA */,IR(105, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5827,IR(0, 1),IR(21282, 15)/* NumbanksALTERA */,IR(106, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5828,IR(0, 1),IR(21311, 16)/* BankwidthALTERA */,IR(107, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5829,IR(0, 1),IR(21342, 23)/* MaxPrivateCopiesALTERA */,IR(108, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5830,IR(0, 0),IR(21387, 17)/* SinglepumpALTERA */,IR(109, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5831,IR(0, 0),IR(21420, 17)/* DoublepumpALTERA */,IR(110, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5832,IR(0, 1),IR(21453, 20)/* MaxReplicatesALTERA */,IR(111, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5833,IR(0, 0),IR(21492, 21)/* SimpleDualPortALTERA */,IR(112, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5834,IR(16, 2),IR(21533, 12)/* MergeALTERA */,IR(113, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5835,IR(18, 1),IR(21598, 15)/* BankBitsALTERA */,IR(114, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5836,IR(0, 1),IR(21627, 21)/* ForcePow2DepthALTERA */,IR(115, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5883,IR(0, 1),IR(21668, 17)/* StridesizeALTERA */,IR(116, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5884,IR(0, 1),IR(21701, 15)/* WordsizeALTERA */,IR(117, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5885,IR(0, 0),IR(21730, 19)/* TrueDualPortALTERA */,IR(118, 1),IR(147, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5899,IR(0, 0),IR(21767, 20)/* BurstCoalesceALTERA */,IR(119, 1),IR(148, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5900,IR(0, 1),IR(21806, 16)/* CacheSizeALTERA */,IR(120, 1),IR(148, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5901,IR(0, 0),IR(21837, 29)/* DontStaticallyCoalesceALTERA */,IR(121, 1),IR(148, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5902,IR(0, 1),IR(21894, 15)/* PrefetchALTERA */,IR(122, 1),IR(148, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5905,IR(0, 0),IR(21923, 18)/* StallEnableALTERA */,IR(123, 1),IR(114, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5907,IR(0, 0),IR(21958, 26)/* FuseLoopsInFunctionALTERA */,IR(124, 1),IR(149, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5909,IR(1, 2),IR(22009, 20)/* MathOpDSPModeALTERA */,IR(125, 1),IR(150, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5914,IR(10, 1),IR(22048, 16)/* AliasScopeINTEL */,IR(0, 0),IR(151, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5915,IR(10, 1),IR(22064, 13)/* NoAliasINTEL */,IR(0, 0),IR(151, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5917,IR(0, 1),IR(22077, 25)/* InitiationIntervalALTERA */,IR(126, 1),IR(152, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5918,IR(0, 1),IR(22126, 21)/* MaxConcurrencyALTERA */,IR(127, 1),IR(152, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5919,IR(0, 1),IR(22167, 21)/* PipelineEnableALTERA */,IR(128, 1),IR(152, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5921,IR(0, 1),IR(22208, 21)/* BufferLocationALTERA */,IR(129, 1),IR(153, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {5944,IR(0, 1),IR(22249, 20)/* IOPipeStorageALTERA */,IR(130, 1),IR(154, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6080,IR(19, 2),IR(22322, 31)/* FunctionFloatingPointModeINTEL */,IR(0, 0),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6085,IR(0, 0),IR(22353, 25)/* SingleElementVectorINTEL */,IR(0, 0),IR(143, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6087,IR(0, 0),IR(22378, 35)/* VectorComputeCallableFunctionINTEL */,IR(0, 0),IR(143, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6140,IR(0, 0),IR(22413, 18)/* MediaBlockIOINTEL */,IR(0, 0),IR(143, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6151,IR(0, 0),IR(22431, 16)/* StallFreeALTERA */,IR(131, 1),IR(155, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6170,IR(21, 1),IR(22493, 26)/* FPMaxErrorDecorationINTEL */,IR(0, 0),IR(156, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6172,IR(0, 1),IR(22519, 26)/* LatencyControlLabelALTERA */,IR(132, 1),IR(157, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6173,IR(22, 3),IR(22570, 31)/* LatencyControlConstraintALTERA */,IR(133, 1),IR(157, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6175,IR(0, 0),IR(22631, 28)/* ConduitKernelArgumentALTERA */,IR(134, 1),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6176,IR(0, 0),IR(22686, 32)/* RegisterMapKernelArgumentALTERA */,IR(135, 1),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6177,IR(0, 1),IR(22749, 34)/* MMHostInterfaceAddressWidthALTERA */,IR(136, 1),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6178,IR(0, 1),IR(22816, 31)/* MMHostInterfaceDataWidthALTERA */,IR(137, 1),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6179,IR(0, 1),IR(22877, 29)/* MMHostInterfaceLatencyALTERA */,IR(138, 1),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6180,IR(25, 1),IR(22968, 35)/* MMHostInterfaceReadWriteModeALTERA */,IR(139, 1),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6181,IR(0, 1),IR(23037, 30)/* MMHostInterfaceMaxBurstALTERA */,IR(140, 1),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6182,IR(0, 1),IR(23096, 33)/* MMHostInterfaceWaitRequestALTERA */,IR(141, 1),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6183,IR(0, 0),IR(23161, 27)/* StableKernelArgumentALTERA */,IR(142, 1),IR(158, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6188,IR(26, 2),IR(23253, 16)/* HostAccessINTEL */,IR(0, 0),IR(159, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6190,IR(28, 1),IR(23316, 15)/* InitModeALTERA */,IR(143, 1),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6191,IR(0, 1),IR(23345, 29)/* ImplementInRegisterMapALTERA */,IR(144, 1),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6247,IR(10, 1),IR(23402, 17)/* ConditionalINTEL */,IR(0, 0),IR(119, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6442,IR(29, 2),IR(23455, 22)/* CacheControlLoadINTEL */,IR(0, 0),IR(161, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {6443,IR(31, 2),IR(23514, 23)/* CacheControlStoreINTEL */,IR(0, 0),IR(161, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {7040,IR(0, 1),IR(17834, 17)/* IntrinsicSAMSUNG */,IR(0, 0),IR(162, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DECORATION
  {0,IR(0, 0),IR(23537, 3)/* 1D */,IR(0, 0),IR(75, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {1,IR(0, 0),IR(23540, 3)/* 2D */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {2,IR(0, 0),IR(23543, 3)/* 3D */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {3,IR(0, 0),IR(23546, 5)/* Cube */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {4,IR(0, 0),IR(23551, 5)/* Rect */,IR(0, 0),IR(74, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {5,IR(0, 0),IR(23556, 7)/* Buffer */,IR(0, 0),IR(76, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {6,IR(0, 0),IR(23563, 12)/* SubpassData */,IR(0, 0),IR(101, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {4173,IR(0, 0),IR(23575, 17)/* TileImageDataEXT */,IR(0, 0),IR(163, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_DIMENSIONALITY
  {0,IR(0, 1),IR(23592, 12)/* Invocations */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {1,IR(0, 0),IR(23604, 13)/* SpacingEqual */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {2,IR(0, 0),IR(23617, 22)/* SpacingFractionalEven */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {3,IR(0, 0),IR(23639, 21)/* SpacingFractionalOdd */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4,IR(0, 0),IR(23660, 14)/* VertexOrderCw */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5,IR(0, 0),IR(23674, 15)/* VertexOrderCcw */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6,IR(0, 0),IR(23689, 19)/* PixelCenterInteger */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {7,IR(0, 0),IR(23708, 16)/* OriginUpperLeft */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {8,IR(0, 0),IR(23724, 16)/* OriginLowerLeft */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {9,IR(0, 0),IR(23740, 19)/* EarlyFragmentTests */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {10,IR(0, 0),IR(23759, 10)/* PointMode */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {11,IR(0, 0),IR(23769, 4)/* Xfb */,IR(0, 0),IR(130, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {12,IR(0, 0),IR(23773, 15)/* DepthReplacing */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {14,IR(0, 0),IR(23788, 13)/* DepthGreater */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {15,IR(0, 0),IR(23801, 10)/* DepthLess */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {16,IR(0, 0),IR(23811, 15)/* DepthUnchanged */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {17,IR(22, 3),IR(23826, 10)/* LocalSize */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {18,IR(22, 3),IR(23836, 14)/* LocalSizeHint */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {19,IR(0, 0),IR(23850, 12)/* InputPoints */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {20,IR(0, 0),IR(23862, 11)/* InputLines */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {21,IR(0, 0),IR(23873, 20)/* InputLinesAdjacency */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {22,IR(0, 0),IR(23893, 10)/* Triangles */,IR(0, 0),IR(12, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {23,IR(0, 0),IR(23903, 24)/* InputTrianglesAdjacency */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {24,IR(0, 0),IR(23927, 6)/* Quads */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {25,IR(0, 0),IR(23933, 9)/* Isolines */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {26,IR(0, 1),IR(23942, 15)/* OutputVertices */,IR(0, 0),IR(164, 4),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {27,IR(0, 0),IR(23957, 13)/* OutputPoints */,IR(0, 0),IR(168, 3),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {28,IR(0, 0),IR(23970, 16)/* OutputLineStrip */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {29,IR(0, 0),IR(23986, 20)/* OutputTriangleStrip */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {30,IR(0, 1),IR(24006, 12)/* VecTypeHint */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {31,IR(0, 0),IR(24018, 15)/* ContractionOff */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {33,IR(0, 0),IR(24033, 12)/* Initializer */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {34,IR(0, 0),IR(24045, 10)/* Finalizer */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {35,IR(0, 1),IR(7151, 13)/* SubgroupSize */,IR(0, 0),IR(171, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {36,IR(0, 1),IR(24055, 22)/* SubgroupsPerWorkgroup */,IR(0, 0),IR(171, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {37,IR(10, 1),IR(24077, 24)/* SubgroupsPerWorkgroupId */,IR(0, 0),IR(171, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,2),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {38,IR(33, 3),IR(24101, 12)/* LocalSizeId */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,2),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {39,IR(33, 3),IR(24113, 16)/* LocalSizeHintId */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,2),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4169,IR(0, 0),IR(24129, 34)/* NonCoherentColorAttachmentReadEXT */,IR(0, 0),IR(163, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4170,IR(0, 0),IR(24163, 34)/* NonCoherentDepthAttachmentReadEXT */,IR(0, 0),IR(172, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4171,IR(0, 0),IR(24197, 36)/* NonCoherentStencilAttachmentReadEXT */,IR(0, 0),IR(173, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4421,IR(0, 0),IR(24233, 30)/* SubgroupUniformControlFlowKHR */,IR(0, 0),IR(3, 1),IR(218, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4446,IR(0, 0),IR(24263, 18)/* PostDepthCoverage */,IR(0, 0),IR(174, 1),IR(46, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4459,IR(0, 1),IR(11612, 15)/* DenormPreserve */,IR(0, 0),IR(175, 1),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4460,IR(0, 1),IR(11627, 18)/* DenormFlushToZero */,IR(0, 0),IR(176, 1),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4461,IR(0, 1),IR(11645, 25)/* SignedZeroInfNanPreserve */,IR(0, 0),IR(177, 1),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4462,IR(0, 1),IR(11670, 16)/* RoundingModeRTE */,IR(0, 0),IR(178, 1),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4463,IR(0, 1),IR(11686, 16)/* RoundingModeRTZ */,IR(0, 0),IR(179, 1),IR(48, 1),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4489,IR(0, 0),IR(24281, 34)/* NonCoherentTileAttachmentReadQCOM */,IR(0, 0),IR(41, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4490,IR(22, 3),IR(24315, 20)/* TileShadingRateQCOM */,IR(0, 0),IR(41, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4507,IR(0, 0),IR(24335, 21)/* SubgroupSizeHalfQCOM */,IR(0, 0),IR(180, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {4508,IR(0, 0),IR(24356, 21)/* SubgroupSizeFullQCOM */,IR(0, 0),IR(180, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5017,IR(0, 0),IR(24377, 29)/* EarlyAndLateFragmentTestsAMD */,IR(0, 0),IR(3, 1),IR(219, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5027,IR(0, 0),IR(24406, 23)/* StencilRefReplacingEXT */,IR(0, 0),IR(42, 1),IR(11, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5069,IR(0, 0),IR(24429, 15)/* CoalescingAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5070,IR(10, 1),IR(24444, 15)/* IsApiEntryAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5071,IR(10, 1),IR(24459, 21)/* MaxNodeRecursionAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5072,IR(33, 3),IR(24480, 24)/* StaticNumWorkgroupsAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5073,IR(10, 1),IR(8044, 16)/* ShaderIndexAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5077,IR(33, 3),IR(24504, 21)/* MaxNumWorkgroupsAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5079,IR(0, 0),IR(24525, 28)/* StencilRefUnchangedFrontAMD */,IR(0, 0),IR(42, 1),IR(220, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5080,IR(0, 0),IR(24553, 26)/* StencilRefGreaterFrontAMD */,IR(0, 0),IR(42, 1),IR(220, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5081,IR(0, 0),IR(24579, 23)/* StencilRefLessFrontAMD */,IR(0, 0),IR(42, 1),IR(220, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5082,IR(0, 0),IR(24602, 27)/* StencilRefUnchangedBackAMD */,IR(0, 0),IR(42, 1),IR(220, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5083,IR(0, 0),IR(24629, 25)/* StencilRefGreaterBackAMD */,IR(0, 0),IR(42, 1),IR(220, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5084,IR(0, 0),IR(24654, 22)/* StencilRefLessBackAMD */,IR(0, 0),IR(42, 1),IR(220, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5088,IR(0, 0),IR(24676, 19)/* QuadDerivativesKHR */,IR(0, 0),IR(181, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5089,IR(0, 0),IR(24695, 20)/* RequireFullQuadsKHR */,IR(0, 0),IR(181, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5102,IR(36, 2),IR(24715, 20)/* SharesInputWithAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5157,IR(0, 0),IR(24735, 20)/* ArithmeticPoisonKHR */,IR(0, 0),IR(182, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5269,IR(0, 0),IR(24755, 15)/* OutputLinesEXT */,IR(145, 1),IR(136, 2),IR(214, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5270,IR(0, 1),IR(24784, 20)/* OutputPrimitivesEXT */,IR(146, 1),IR(136, 2),IR(214, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5289,IR(0, 0),IR(24823, 24)/* DerivativeGroupQuadsKHR */,IR(147, 1),IR(183, 1),IR(85, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5290,IR(0, 0),IR(24870, 25)/* DerivativeGroupLinearKHR */,IR(148, 1),IR(184, 1),IR(85, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5298,IR(0, 0),IR(24919, 19)/* OutputTrianglesEXT */,IR(149, 1),IR(136, 2),IR(214, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5366,IR(0, 0),IR(24956, 25)/* PixelInterlockOrderedEXT */,IR(0, 0),IR(185, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5367,IR(0, 0),IR(24981, 27)/* PixelInterlockUnorderedEXT */,IR(0, 0),IR(185, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5368,IR(0, 0),IR(25008, 26)/* SampleInterlockOrderedEXT */,IR(0, 0),IR(186, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5369,IR(0, 0),IR(25034, 28)/* SampleInterlockUnorderedEXT */,IR(0, 0),IR(186, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5370,IR(0, 0),IR(25062, 31)/* ShadingRateInterlockOrderedEXT */,IR(0, 0),IR(187, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5371,IR(0, 0),IR(25093, 33)/* ShadingRateInterlockUnorderedEXT */,IR(0, 0),IR(187, 1),IR(93, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5427,IR(0, 0),IR(14183, 23)/* Shader64BitIndexingEXT */,IR(0, 0),IR(188, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5452,IR(0, 0),IR(25126, 29)/* EarlyAndLateFragmentTestsEXT */,IR(0, 0),IR(189, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5618,IR(0, 1),IR(25155, 27)/* SharedLocalMemorySizeINTEL */,IR(0, 0),IR(143, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5620,IR(0, 1),IR(25182, 21)/* RoundingModeRTPINTEL */,IR(0, 0),IR(190, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5621,IR(0, 1),IR(25203, 21)/* RoundingModeRTNINTEL */,IR(0, 0),IR(190, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5622,IR(0, 1),IR(25224, 26)/* FloatingPointModeALTINTEL */,IR(0, 0),IR(190, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5623,IR(0, 1),IR(25250, 27)/* FloatingPointModeIEEEINTEL */,IR(0, 0),IR(190, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5893,IR(22, 3),IR(25277, 22)/* MaxWorkgroupSizeINTEL */,IR(0, 0),IR(191, 1),IR(136, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5894,IR(0, 1),IR(25299, 16)/* MaxWorkDimINTEL */,IR(0, 0),IR(191, 1),IR(136, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5895,IR(0, 0),IR(25315, 20)/* NoGlobalOffsetINTEL */,IR(0, 0),IR(191, 1),IR(136, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5896,IR(0, 1),IR(25335, 22)/* NumSIMDWorkitemsINTEL */,IR(0, 0),IR(115, 1),IR(136, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {5903,IR(0, 1),IR(25357, 28)/* SchedulerTargetFmaxMhzINTEL */,IR(0, 0),IR(115, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6023,IR(0, 0),IR(25385, 24)/* MaximallyReconvergesKHR */,IR(0, 0),IR(3, 1),IR(222, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6028,IR(36, 2),IR(25409, 18)/* FPFastMathDefault */,IR(0, 0),IR(192, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6031,IR(10, 1),IR(25427, 21)/* OpacityMicromapIdKHR */,IR(0, 0),IR(193, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6154,IR(0, 1),IR(25448, 24)/* StreamingInterfaceINTEL */,IR(0, 0),IR(115, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6160,IR(0, 1),IR(25472, 26)/* RegisterMapInterfaceINTEL */,IR(0, 0),IR(194, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6417,IR(0, 1),IR(25498, 23)/* NamedBarrierCountINTEL */,IR(0, 0),IR(143, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6461,IR(0, 1),IR(25521, 22)/* MaximumRegistersINTEL */,IR(0, 0),IR(195, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6462,IR(10, 1),IR(25543, 24)/* MaximumRegistersIdINTEL */,IR(0, 0),IR(195, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {6463,IR(38, 1),IR(25618, 27)/* NamedMaximumRegistersINTEL */,IR(0, 0),IR(195, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODE
  {0,IR(0, 0),IR(25645, 7)/* Vertex */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {1,IR(0, 0),IR(25652, 20)/* TessellationControl */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {2,IR(0, 0),IR(25672, 23)/* TessellationEvaluation */,IR(0, 0),IR(24, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {3,IR(0, 0),IR(6632, 9)/* Geometry */,IR(0, 0),IR(72, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {4,IR(0, 0),IR(18386, 9)/* Fragment */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5,IR(0, 0),IR(25695, 10)/* GLCompute */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {6,IR(0, 0),IR(6323, 7)/* Kernel */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5267,IR(0, 0),IR(25705, 7)/* TaskNV */,IR(0, 0),IR(52, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5268,IR(0, 0),IR(25712, 7)/* MeshNV */,IR(0, 0),IR(52, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5313,IR(0, 0),IR(25719, 17)/* RayGenerationKHR */,IR(150, 1),IR(56, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5314,IR(0, 0),IR(25752, 16)/* IntersectionKHR */,IR(151, 1),IR(56, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5315,IR(0, 0),IR(25783, 10)/* AnyHitKHR */,IR(152, 1),IR(56, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5316,IR(0, 0),IR(25802, 14)/* ClosestHitKHR */,IR(153, 1),IR(56, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5317,IR(0, 0),IR(25829, 8)/* MissKHR */,IR(154, 1),IR(56, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5318,IR(0, 0),IR(25844, 12)/* CallableKHR */,IR(155, 1),IR(56, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5364,IR(0, 0),IR(25867, 8)/* TaskEXT */,IR(0, 0),IR(55, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {5365,IR(0, 0),IR(25875, 8)/* MeshEXT */,IR(0, 0),IR(55, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_EXECUTION_MODEL
  {0,IR(0, 0),IR(25883, 9)/* Preserve */,IR(0, 0),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPDENORM_MODE
  {1,IR(0, 0),IR(25892, 12)/* FlushToZero */,IR(0, 0),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPDENORM_MODE
  {0,IR(0, 0),IR(25904, 12)/* BFloat16KHR */,IR(0, 0),IR(92, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4214,IR(0, 0),IR(25916, 14)/* Float8E4M3EXT */,IR(0, 0),IR(123, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4215,IR(0, 0),IR(25930, 14)/* Float8E5M2EXT */,IR(0, 0),IR(123, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4223,IR(0, 0),IR(25944, 14)/* Float6E2M3EXT */,IR(0, 0),IR(196, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4224,IR(0, 0),IR(25958, 14)/* Float6E3M2EXT */,IR(0, 0),IR(196, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4225,IR(0, 0),IR(25972, 14)/* Float4E2M1EXT */,IR(0, 0),IR(197, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4226,IR(0, 0),IR(11107, 22)/* Float8UnsignedE8M0EXT */,IR(0, 0),IR(198, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {4227,IR(0, 0),IR(11129, 10)/* MXInt8EXT */,IR(0, 0),IR(199, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPENCODING
  {0,IR(0, 0),IR(25986, 5)/* IEEE */,IR(0, 0),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPOPERATION_MODE
  {1,IR(0, 0),IR(25991, 4)/* ALT */,IR(0, 0),IR(146, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FPOPERATION_MODE
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {1,IR(0, 0),IR(25995, 7)/* NotNaN */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {2,IR(0, 0),IR(26002, 7)/* NotInf */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {4,IR(0, 0),IR(26009, 4)/* NSZ */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {8,IR(0, 0),IR(26013, 11)/* AllowRecip */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {16,IR(0, 0),IR(26024, 5)/* Fast */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {65536,IR(0, 0),IR(26029, 14)/* AllowContract */,IR(156, 1),IR(200, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {131072,IR(0, 0),IR(26066, 13)/* AllowReassoc */,IR(157, 1),IR(200, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {262144,IR(0, 0),IR(26097, 15)/* AllowTransform */,IR(0, 0),IR(192, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {0,IR(0, 0),IR(26112, 4)/* RTE */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {1,IR(0, 0),IR(26116, 4)/* RTZ */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {2,IR(0, 0),IR(26120, 4)/* RTP */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {3,IR(0, 0),IR(26124, 4)/* RTN */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {1,IR(0, 0),IR(26128, 16)/* Vertical2Pixels */,IR(0, 0),IR(38, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {2,IR(0, 0),IR(26144, 16)/* Vertical4Pixels */,IR(0, 0),IR(38, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {4,IR(0, 0),IR(26160, 18)/* Horizontal2Pixels */,IR(0, 0),IR(38, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {8,IR(0, 0),IR(26178, 18)/* Horizontal4Pixels */,IR(0, 0),IR(38, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {1,IR(0, 0),IR(26196, 7)/* Inline */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {2,IR(0, 0),IR(26203, 11)/* DontInline */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {4,IR(0, 0),IR(26214, 5)/* Pure */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {8,IR(0, 0),IR(26219, 6)/* Const */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {65536,IR(0, 0),IR(16477, 11)/* OptNoneEXT */,IR(71, 1),IR(202, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {0,IR(0, 0),IR(26225, 5)/* Zext */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {1,IR(0, 0),IR(26230, 5)/* Sext */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {2,IR(0, 0),IR(26235, 6)/* ByVal */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {3,IR(0, 0),IR(26241, 5)/* Sret */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {4,IR(0, 0),IR(26246, 8)/* NoAlias */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {5,IR(0, 0),IR(26254, 10)/* NoCapture */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {6,IR(0, 0),IR(26264, 8)/* NoWrite */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {7,IR(0, 0),IR(26272, 12)/* NoReadWrite */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {5940,IR(0, 0),IR(26284, 21)/* RuntimeAlignedALTERA */,IR(158, 1),IR(203, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {0,IR(0, 0),IR(26325, 14)/* Gather4x1QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GATHER_MODES
  {1,IR(0, 0),IR(26339, 12)/* GatherDQCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GATHER_MODES
  {2,IR(0, 0),IR(26351, 13)/* GatherH2QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GATHER_MODES
  {3,IR(0, 0),IR(26364, 13)/* GatherV2QCOM */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GATHER_MODES
  {0,IR(0, 0),IR(26377, 7)/* Reduce */,IR(0, 0),IR(204, 3),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {1,IR(0, 0),IR(26384, 14)/* InclusiveScan */,IR(0, 0),IR(204, 3),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {2,IR(0, 0),IR(26398, 14)/* ExclusiveScan */,IR(0, 0),IR(204, 3),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {3,IR(0, 0),IR(26412, 16)/* ClusteredReduce */,IR(0, 0),IR(207, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {6,IR(0, 0),IR(26428, 21)/* PartitionedReduceEXT */,IR(159, 1),IR(208, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {7,IR(0, 0),IR(26469, 28)/* PartitionedInclusiveScanEXT */,IR(160, 1),IR(208, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {8,IR(0, 0),IR(26524, 28)/* PartitionedExclusiveScanEXT */,IR(161, 1),IR(208, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_GROUP_OPERATION
  {0,IR(0, 0),IR(26579, 10)/* NoneINTEL */,IR(0, 0),IR(159, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {1,IR(0, 0),IR(26589, 10)/* ReadINTEL */,IR(0, 0),IR(159, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {2,IR(0, 0),IR(26599, 11)/* WriteINTEL */,IR(0, 0),IR(159, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {3,IR(0, 0),IR(26610, 15)/* ReadWriteINTEL */,IR(0, 0),IR(159, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {1,IR(10, 1),IR(26625, 5)/* Bias */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {2,IR(10, 1),IR(26630, 4)/* Lod */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {4,IR(36, 2),IR(26634, 5)/* Grad */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {8,IR(10, 1),IR(26639, 12)/* ConstOffset */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {16,IR(10, 1),IR(19684, 7)/* Offset */,IR(0, 0),IR(209, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {32,IR(10, 1),IR(26651, 13)/* ConstOffsets */,IR(0, 0),IR(209, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {64,IR(10, 1),IR(19481, 7)/* Sample */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {128,IR(10, 1),IR(10375, 7)/* MinLod */,IR(0, 0),IR(210, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {256,IR(4, 1),IR(26664, 19)/* MakeTexelAvailable */,IR(162, 1),IR(211, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {512,IR(4, 1),IR(26705, 17)/* MakeTexelVisible */,IR(163, 1),IR(211, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {1024,IR(0, 0),IR(26742, 16)/* NonPrivateTexel */,IR(164, 1),IR(211, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {2048,IR(0, 0),IR(26777, 14)/* VolatileTexel */,IR(165, 1),IR(211, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {4096,IR(0, 0),IR(26808, 11)/* SignExtend */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {8192,IR(0, 0),IR(26819, 11)/* ZeroExtend */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {16384,IR(0, 0),IR(26830, 12)/* Nontemporal */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {65536,IR(10, 1),IR(26842, 8)/* Offsets */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE
  {0,IR(0, 0),IR(26850, 10)/* SnormInt8 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {1,IR(0, 0),IR(26860, 11)/* SnormInt16 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {2,IR(0, 0),IR(26871, 10)/* UnormInt8 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {3,IR(0, 0),IR(26881, 11)/* UnormInt16 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {4,IR(0, 0),IR(26892, 14)/* UnormShort565 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {5,IR(0, 0),IR(26906, 14)/* UnormShort555 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {6,IR(0, 0),IR(26920, 15)/* UnormInt101010 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {7,IR(0, 0),IR(26935, 11)/* SignedInt8 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {8,IR(0, 0),IR(26946, 12)/* SignedInt16 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {9,IR(0, 0),IR(26958, 12)/* SignedInt32 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {10,IR(0, 0),IR(26970, 13)/* UnsignedInt8 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {11,IR(0, 0),IR(26983, 14)/* UnsignedInt16 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {12,IR(0, 0),IR(26997, 14)/* UnsignedInt32 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {13,IR(0, 0),IR(27011, 10)/* HalfFloat */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {14,IR(0, 0),IR(17879, 6)/* Float */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {15,IR(0, 0),IR(27021, 11)/* UnormInt24 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {16,IR(0, 0),IR(27032, 17)/* UnormInt101010_2 */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {17,IR(0, 0),IR(27049, 16)/* UnormInt10X6EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {19,IR(0, 0),IR(27065, 20)/* UnsignedIntRaw10EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {20,IR(0, 0),IR(27085, 20)/* UnsignedIntRaw12EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {21,IR(0, 0),IR(27105, 20)/* UnormInt2_101010EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {22,IR(0, 0),IR(27125, 19)/* UnsignedInt10X6EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {23,IR(0, 0),IR(27144, 19)/* UnsignedInt12X4EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {24,IR(0, 0),IR(27163, 19)/* UnsignedInt14X2EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {25,IR(0, 0),IR(27182, 16)/* UnormInt12X4EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {26,IR(0, 0),IR(27198, 16)/* UnormInt14X2EXT */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {0,IR(0, 0),IR(27214, 2)/* R */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {1,IR(0, 0),IR(27216, 2)/* A */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {2,IR(0, 0),IR(27218, 3)/* RG */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {3,IR(0, 0),IR(27221, 3)/* RA */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {4,IR(0, 0),IR(27224, 4)/* RGB */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {5,IR(0, 0),IR(27228, 5)/* RGBA */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {6,IR(0, 0),IR(27233, 5)/* BGRA */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {7,IR(0, 0),IR(27238, 5)/* ARGB */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {8,IR(0, 0),IR(27243, 10)/* Intensity */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {9,IR(0, 0),IR(27253, 10)/* Luminance */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {10,IR(0, 0),IR(27263, 3)/* Rx */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {11,IR(0, 0),IR(27266, 4)/* RGx */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {12,IR(0, 0),IR(27270, 5)/* RGBx */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {13,IR(0, 0),IR(27275, 6)/* Depth */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {14,IR(0, 0),IR(27281, 13)/* DepthStencil */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {15,IR(0, 0),IR(27294, 5)/* sRGB */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {16,IR(0, 0),IR(27299, 6)/* sRGBx */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {17,IR(0, 0),IR(27305, 6)/* sRGBA */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {18,IR(0, 0),IR(27311, 6)/* sBGRA */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {19,IR(0, 0),IR(27317, 5)/* ABGR */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {0,IR(0, 0),IR(27322, 28)/* InitOnDeviceReprogramALTERA */,IR(166, 1),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER
  {1,IR(0, 0),IR(27377, 24)/* InitOnDeviceResetALTERA */,IR(167, 1),IR(160, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER
  {0,IR(0, 0),IR(27424, 7)/* NoWait */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS
  {1,IR(0, 0),IR(27431, 11)/* WaitKernel */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS
  {2,IR(0, 0),IR(27442, 14)/* WaitWorkGroup */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO
  {1,IR(0, 0),IR(27456, 12)/* CmdExecTime */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS
  {1,IR(0, 0),IR(27468, 13)/* MayUsePrintf */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS
  {0,IR(0, 0),IR(27481, 7)/* Export */,IR(0, 0),IR(96, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_LINKAGE_TYPE
  {1,IR(0, 0),IR(27488, 7)/* Import */,IR(0, 0),IR(96, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_LINKAGE_TYPE
  {2,IR(0, 0),IR(27495, 12)/* LinkOnceODR */,IR(0, 0),IR(96, 1),IR(223, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LINKAGE_TYPE
  {3,IR(0, 0),IR(27507, 8)/* WeakAMD */,IR(0, 0),IR(212, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LINKAGE_TYPE
  {0,IR(0, 0),IR(27515, 14)/* UncachedINTEL */,IR(0, 0),IR(161, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {1,IR(0, 0),IR(27529, 12)/* CachedINTEL */,IR(0, 0),IR(161, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {2,IR(0, 0),IR(27541, 15)/* StreamingINTEL */,IR(0, 0),IR(161, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {3,IR(0, 0),IR(27556, 25)/* InvalidateAfterReadINTEL */,IR(0, 0),IR(161, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {4,IR(0, 0),IR(27581, 17)/* ConstCachedINTEL */,IR(0, 0),IR(161, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {1,IR(0, 0),IR(27598, 7)/* Unroll */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {2,IR(0, 0),IR(27605, 11)/* DontUnroll */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {4,IR(0, 0),IR(27616, 19)/* DependencyInfinite */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {8,IR(0, 1),IR(27635, 17)/* DependencyLength */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,1),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {16,IR(0, 1),IR(27652, 14)/* MinIterations */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {32,IR(0, 1),IR(27666, 14)/* MaxIterations */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {64,IR(0, 1),IR(27680, 18)/* IterationMultiple */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {128,IR(0, 1),IR(27698, 10)/* PeelCount */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {256,IR(0, 1),IR(27708, 13)/* PartialCount */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,4),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {65536,IR(0, 1),IR(22077, 25)/* InitiationIntervalALTERA */,IR(126, 1),IR(213, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {131072,IR(0, 1),IR(22126, 21)/* MaxConcurrencyALTERA */,IR(127, 1),IR(213, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {262144,IR(0, 1),IR(27721, 22)/* DependencyArrayALTERA */,IR(168, 1),IR(213, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {524288,IR(0, 1),IR(22167, 21)/* PipelineEnableALTERA */,IR(128, 1),IR(213, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {1048576,IR(0, 1),IR(27764, 19)/* LoopCoalesceALTERA */,IR(169, 1),IR(213, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {2097152,IR(0, 1),IR(27801, 22)/* MaxInterleavingALTERA */,IR(170, 1),IR(213, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {4194304,IR(0, 1),IR(27844, 27)/* SpeculatedIterationsALTERA */,IR(171, 1),IR(213, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {8388608,IR(0, 0),IR(27897, 15)/* NoFusionALTERA */,IR(172, 1),IR(213, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {16777216,IR(0, 1),IR(27926, 16)/* LoopCountALTERA */,IR(173, 1),IR(213, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {33554432,IR(0, 1),IR(27957, 27)/* MaxReinvocationDelayALTERA */,IR(174, 1),IR(213, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {268435456,IR(0, 1),IR(11974, 23)/* MultipleWaitQueuesQCOM */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_LOOP_CONTROL
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {1,IR(0, 0),IR(28010, 29)/* MatrixASignedComponentsINTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {2,IR(0, 0),IR(28039, 29)/* MatrixBSignedComponentsINTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {4,IR(0, 0),IR(28068, 21)/* MatrixCBFloat16INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {8,IR(0, 0),IR(28089, 26)/* MatrixResultBFloat16INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {16,IR(0, 0),IR(28115, 23)/* MatrixAPackedInt8INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {32,IR(0, 0),IR(28138, 23)/* MatrixBPackedInt8INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {64,IR(0, 0),IR(28161, 23)/* MatrixAPackedInt4INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {128,IR(0, 0),IR(28184, 23)/* MatrixBPackedInt4INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {256,IR(0, 0),IR(28207, 17)/* MatrixATF32INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {512,IR(0, 0),IR(28224, 17)/* MatrixBTF32INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {1024,IR(0, 0),IR(28241, 26)/* MatrixAPackedFloat16INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {2048,IR(0, 0),IR(28267, 26)/* MatrixBPackedFloat16INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {4096,IR(0, 0),IR(28293, 27)/* MatrixAPackedBFloat16INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {8192,IR(0, 0),IR(28320, 27)/* MatrixBPackedBFloat16INTEL */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {16384,IR(0, 0),IR(28347, 29)/* MatrixAPackedFloat8E4M3INTEL */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {32768,IR(0, 0),IR(28376, 29)/* MatrixBPackedFloat8E4M3INTEL */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {65536,IR(0, 0),IR(28405, 29)/* MatrixAPackedFloat8E5M2INTEL */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {131072,IR(0, 0),IR(28434, 29)/* MatrixBPackedFloat8E5M2INTEL */,IR(0, 0),IR(214, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {262144,IR(0, 0),IR(28463, 29)/* MatrixAPackedFloat4E2M1INTEL */,IR(0, 0),IR(215, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {524288,IR(0, 0),IR(28492, 29)/* MatrixBPackedFloat4E2M1INTEL */,IR(0, 0),IR(215, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {1,IR(0, 0),IR(19515, 9)/* Volatile */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {2,IR(0, 1),IR(28521, 8)/* Aligned */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {4,IR(0, 0),IR(26830, 12)/* Nontemporal */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {8,IR(4, 1),IR(28529, 21)/* MakePointerAvailable */,IR(175, 1),IR(211, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {16,IR(4, 1),IR(28574, 19)/* MakePointerVisible */,IR(176, 1),IR(211, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {32,IR(0, 0),IR(28615, 18)/* NonPrivatePointer */,IR(177, 1),IR(211, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {65536,IR(10, 1),IR(28654, 20)/* AliasScopeINTELMask */,IR(0, 0),IR(151, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {131072,IR(10, 1),IR(28674, 17)/* NoAliasINTELMask */,IR(0, 0),IR(151, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_ACCESS
  {0,IR(0, 0),IR(28691, 7)/* Simple */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_MODEL
  {1,IR(0, 0),IR(28698, 8)/* GLSL450 */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_MODEL
  {2,IR(0, 0),IR(28706, 7)/* OpenCL */,IR(0, 0),IR(0, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_MODEL
  {3,IR(0, 0),IR(28713, 7)/* Vulkan */,IR(178, 1),IR(211, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_MODEL
  {0,IR(0, 0),IR(28730, 8)/* Relaxed */,IR(179, 1),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {2,IR(0, 0),IR(28738, 8)/* Acquire */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {4,IR(0, 0),IR(28746, 8)/* Release */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {8,IR(0, 0),IR(28754, 15)/* AcquireRelease */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {16,IR(0, 0),IR(28769, 23)/* SequentiallyConsistent */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {64,IR(0, 0),IR(28792, 14)/* UniformMemory */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {128,IR(0, 0),IR(28806, 15)/* SubgroupMemory */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {256,IR(0, 0),IR(28821, 16)/* WorkgroupMemory */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {512,IR(0, 0),IR(28837, 21)/* CrossWorkgroupMemory */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {1024,IR(0, 0),IR(28858, 20)/* AtomicCounterMemory */,IR(0, 0),IR(85, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {2048,IR(0, 0),IR(28878, 12)/* ImageMemory */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {4096,IR(0, 0),IR(28890, 13)/* OutputMemory */,IR(180, 1),IR(211, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {8192,IR(0, 0),IR(28919, 14)/* MakeAvailable */,IR(181, 1),IR(211, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {16384,IR(0, 0),IR(28950, 12)/* MakeVisible */,IR(182, 1),IR(211, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {32768,IR(0, 0),IR(19515, 9)/* Volatile */,IR(0, 0),IR(211, 1),IR(91, 1),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {0,IR(0, 0),IR(28977, 10)/* AutoINTEL */,IR(0, 0),IR(195, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_NAMED_MAXIMUM_NUMBER_OF_REGISTERS
  {0,IR(0, 0),IR(28987, 5)/* WRAP */,IR(0, 0),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_OVERFLOW_MODES
  {1,IR(0, 0),IR(28992, 4)/* SAT */,IR(0, 0),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_OVERFLOW_MODES
  {2,IR(0, 0),IR(28996, 9)/* SAT_ZERO */,IR(0, 0),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_OVERFLOW_MODES
  {3,IR(0, 0),IR(29005, 8)/* SAT_SYM */,IR(0, 0),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_OVERFLOW_MODES
  {0,IR(0, 0),IR(29013, 25)/* PackedVectorFormat4x8Bit */,IR(183, 1),IR(1, 0),IR(162, 1),SPV_SPIRV_VERSION_WORD(1,6),0xffffffffu}, // SPV_OPERAND_TYPE_PACKED_VECTOR_FORMAT
  {0,IR(0, 0),IR(29066, 4)/* TRN */,IR(0, 0),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {1,IR(0, 0),IR(29070, 9)/* TRN_ZERO */,IR(0, 0),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {2,IR(0, 0),IR(29079, 4)/* RND */,IR(0, 0),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {3,IR(0, 0),IR(29083, 9)/* RND_ZERO */,IR(0, 0),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {4,IR(0, 0),IR(29092, 8)/* RND_INF */,IR(0, 0),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {5,IR(0, 0),IR(29100, 12)/* RND_MIN_INF */,IR(0, 0),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {6,IR(0, 0),IR(29112, 9)/* RND_CONV */,IR(0, 0),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {7,IR(0, 0),IR(29121, 13)/* RND_CONV_ODD */,IR(0, 0),IR(216, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS
  {1,IR(0, 0),IR(29134, 25)/* RobustnessPerComponentNV */,IR(0, 0),IR(217, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS
  {2,IR(0, 0),IR(29159, 23)/* RobustnessPerElementNV */,IR(0, 0),IR(217, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS
  {0,IR(0, 0),IR(18961, 8)/* NoneKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {1,IR(0, 0),IR(29182, 10)/* OpaqueKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {2,IR(0, 0),IR(29192, 12)/* NoOpaqueKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {4,IR(0, 0),IR(29204, 23)/* TerminateOnFirstHitKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {8,IR(0, 0),IR(29227, 24)/* SkipClosestHitShaderKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {16,IR(0, 0),IR(29251, 27)/* CullBackFacingTrianglesKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {32,IR(0, 0),IR(29278, 28)/* CullFrontFacingTrianglesKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {64,IR(0, 0),IR(29306, 14)/* CullOpaqueKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {128,IR(0, 0),IR(29320, 16)/* CullNoOpaqueKHR */,IR(0, 0),IR(87, 2),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {256,IR(0, 0),IR(29336, 17)/* SkipTrianglesKHR */,IR(184, 1),IR(218, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {512,IR(0, 0),IR(29377, 13)/* SkipAABBsKHR */,IR(0, 0),IR(218, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {1024,IR(0, 0),IR(29390, 30)/* ForceOpacityMicromap2StateKHR */,IR(185, 1),IR(219, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_FLAGS
  {0,IR(0, 0),IR(29450, 41)/* RayQueryCandidateIntersectionTriangleKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE
  {1,IR(0, 0),IR(29491, 37)/* RayQueryCandidateIntersectionAABBKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE
  {0,IR(0, 0),IR(29528, 37)/* RayQueryCommittedIntersectionNoneKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE
  {1,IR(0, 0),IR(29565, 41)/* RayQueryCommittedIntersectionTriangleKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE
  {2,IR(0, 0),IR(29606, 42)/* RayQueryCommittedIntersectionGeneratedKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE
  {0,IR(0, 0),IR(29648, 33)/* RayQueryCandidateIntersectionKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION
  {1,IR(0, 0),IR(29681, 33)/* RayQueryCommittedIntersectionKHR */,IR(0, 0),IR(97, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {1,IR(0, 0),IR(29714, 12)/* ClampToEdge */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {2,IR(0, 0),IR(29726, 6)/* Clamp */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {3,IR(0, 0),IR(29732, 7)/* Repeat */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {4,IR(0, 0),IR(29739, 15)/* RepeatMirrored */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {0,IR(0, 0),IR(29754, 8)/* Nearest */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE
  {1,IR(0, 0),IR(29762, 7)/* Linear */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE
  {0,IR(0, 0),IR(29769, 8)/* Unknown */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {1,IR(0, 0),IR(29777, 8)/* Rgba32f */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {2,IR(0, 0),IR(29785, 8)/* Rgba16f */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {3,IR(0, 0),IR(29793, 5)/* R32f */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4,IR(0, 0),IR(29798, 6)/* Rgba8 */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {5,IR(0, 0),IR(29804, 11)/* Rgba8Snorm */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {6,IR(0, 0),IR(29815, 6)/* Rg32f */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {7,IR(0, 0),IR(29821, 6)/* Rg16f */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {8,IR(0, 0),IR(29827, 13)/* R11fG11fB10f */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {9,IR(0, 0),IR(29840, 5)/* R16f */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {10,IR(0, 0),IR(29845, 7)/* Rgba16 */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {11,IR(0, 0),IR(29852, 8)/* Rgb10A2 */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {12,IR(0, 0),IR(29860, 5)/* Rg16 */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {13,IR(0, 0),IR(29865, 4)/* Rg8 */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {14,IR(0, 0),IR(29869, 4)/* R16 */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {15,IR(0, 0),IR(29873, 3)/* R8 */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {16,IR(0, 0),IR(29876, 12)/* Rgba16Snorm */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {17,IR(0, 0),IR(29888, 10)/* Rg16Snorm */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {18,IR(0, 0),IR(29898, 9)/* Rg8Snorm */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {19,IR(0, 0),IR(29907, 9)/* R16Snorm */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {20,IR(0, 0),IR(29916, 8)/* R8Snorm */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {21,IR(0, 0),IR(29924, 8)/* Rgba32i */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {22,IR(0, 0),IR(29932, 8)/* Rgba16i */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {23,IR(0, 0),IR(29940, 7)/* Rgba8i */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {24,IR(0, 0),IR(29947, 5)/* R32i */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {25,IR(0, 0),IR(29952, 6)/* Rg32i */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {26,IR(0, 0),IR(29958, 6)/* Rg16i */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {27,IR(0, 0),IR(29964, 5)/* Rg8i */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {28,IR(0, 0),IR(29969, 5)/* R16i */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {29,IR(0, 0),IR(29974, 4)/* R8i */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {30,IR(0, 0),IR(29978, 9)/* Rgba32ui */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {31,IR(0, 0),IR(29987, 9)/* Rgba16ui */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {32,IR(0, 0),IR(29996, 8)/* Rgba8ui */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {33,IR(0, 0),IR(30004, 6)/* R32ui */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {34,IR(0, 0),IR(30010, 10)/* Rgb10a2ui */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {35,IR(0, 0),IR(30020, 7)/* Rg32ui */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {36,IR(0, 0),IR(30027, 7)/* Rg16ui */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {37,IR(0, 0),IR(30034, 6)/* Rg8ui */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {38,IR(0, 0),IR(30040, 6)/* R16ui */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {39,IR(0, 0),IR(30046, 5)/* R8ui */,IR(0, 0),IR(220, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {40,IR(0, 0),IR(30051, 6)/* R64ui */,IR(0, 0),IR(221, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {41,IR(0, 0),IR(30057, 5)/* R64i */,IR(0, 0),IR(221, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4510,IR(0, 0),IR(30062, 9)/* NV12QCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4511,IR(0, 0),IR(30071, 10)/* NV12YQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4512,IR(0, 0),IR(30081, 11)/* NV12UVQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4513,IR(0, 0),IR(30092, 9)/* P010QCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4514,IR(0, 0),IR(30101, 10)/* P010YQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4515,IR(0, 0),IR(30111, 11)/* P010UVQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4516,IR(0, 0),IR(30122, 9)/* TP10QCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4517,IR(0, 0),IR(30131, 10)/* TP10YQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4518,IR(0, 0),IR(30141, 11)/* TP10UVQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4519,IR(0, 0),IR(30152, 17)/* UNORM_MIPI10QCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4520,IR(0, 0),IR(30169, 17)/* UNORM_MIPI12QCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4521,IR(0, 0),IR(30186, 20)/* UNSIGNED_MIPI10QCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4522,IR(0, 0),IR(30206, 20)/* UNSIGNED_MIPI12QCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4523,IR(0, 0),IR(30226, 19)/* CompressedRGBAQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4524,IR(0, 0),IR(30245, 19)/* CompressedRGBxQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4525,IR(0, 0),IR(30264, 19)/* CompressedNV12QCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4526,IR(0, 0),IR(30283, 20)/* CompressedNV12YQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4527,IR(0, 0),IR(30303, 21)/* CompressedNV12UVQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4528,IR(0, 0),IR(30324, 19)/* CompressedP010QCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4529,IR(0, 0),IR(30343, 20)/* CompressedP010YQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4530,IR(0, 0),IR(30363, 21)/* CompressedP010UVQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4531,IR(0, 0),IR(30384, 19)/* CompressedTP10QCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4532,IR(0, 0),IR(30403, 20)/* CompressedTP10YQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4533,IR(0, 0),IR(30423, 21)/* CompressedTP10UVQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4534,IR(0, 0),IR(30444, 21)/* CompressedNV124RQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4535,IR(0, 0),IR(30465, 22)/* CompressedNV124RYQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {4536,IR(0, 0),IR(30487, 23)/* CompressedNV124RUVQCOM */,IR(0, 0),IR(222, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {0,IR(0, 0),IR(30510, 12)/* CrossDevice */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {1,IR(0, 0),IR(30522, 7)/* Device */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {2,IR(0, 0),IR(30529, 10)/* Workgroup */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {3,IR(0, 0),IR(30539, 9)/* Subgroup */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {4,IR(0, 0),IR(30548, 11)/* Invocation */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {5,IR(0, 0),IR(30559, 12)/* QueueFamily */,IR(186, 1),IR(211, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {6,IR(0, 0),IR(30586, 14)/* ShaderCallKHR */,IR(0, 0),IR(62, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_SCOPE_ID
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SELECTION_CONTROL
  {1,IR(0, 0),IR(30600, 8)/* Flatten */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SELECTION_CONTROL
  {2,IR(0, 0),IR(30608, 12)/* DontFlatten */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SELECTION_CONTROL
  {1,IR(0, 0),IR(30620, 29)/* IdentifierPossibleDuplicates */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_BUILD_IDENTIFIER_FLAGS
  {0,IR(0, 0),IR(17851, 12)/* Unspecified */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {1,IR(0, 0),IR(17863, 8)/* Address */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {2,IR(0, 0),IR(17871, 8)/* Boolean */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {3,IR(0, 0),IR(17879, 6)/* Float */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {4,IR(0, 0),IR(17885, 7)/* Signed */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {5,IR(0, 0),IR(17892, 11)/* SignedChar */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {6,IR(0, 0),IR(17903, 9)/* Unsigned */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {7,IR(0, 0),IR(17912, 13)/* UnsignedChar */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {0,IR(0, 0),IR(17925, 6)/* Class */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE
  {1,IR(0, 0),IR(17931, 10)/* Structure */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE
  {2,IR(0, 0),IR(17941, 6)/* Union */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE
  {0,IR(0, 0),IR(17947, 15)/* ImportedModule */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY
  {1,IR(0, 0),IR(17962, 20)/* ImportedDeclaration */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {1,IR(0, 0),IR(17987, 16)/* FlagIsProtected */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {2,IR(0, 0),IR(18003, 14)/* FlagIsPrivate */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {3,IR(0, 0),IR(18017, 13)/* FlagIsPublic */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {4,IR(0, 0),IR(18030, 12)/* FlagIsLocal */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {8,IR(0, 0),IR(18042, 17)/* FlagIsDefinition */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {16,IR(0, 0),IR(18059, 12)/* FlagFwdDecl */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {32,IR(0, 0),IR(18071, 15)/* FlagArtificial */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {64,IR(0, 0),IR(18086, 13)/* FlagExplicit */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {128,IR(0, 0),IR(18099, 15)/* FlagPrototyped */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {256,IR(0, 0),IR(18114, 18)/* FlagObjectPointer */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {512,IR(0, 0),IR(18132, 17)/* FlagStaticMember */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {1024,IR(0, 0),IR(18149, 21)/* FlagIndirectVariable */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {2048,IR(0, 0),IR(18170, 20)/* FlagLValueReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {4096,IR(0, 0),IR(18190, 20)/* FlagRValueReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {8192,IR(0, 0),IR(18210, 16)/* FlagIsOptimized */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {16384,IR(0, 0),IR(18226, 16)/* FlagIsEnumClass */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {32768,IR(0, 0),IR(18242, 20)/* FlagTypePassByValue */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {65536,IR(0, 0),IR(18262, 24)/* FlagTypePassByReference */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {131072,IR(0, 0),IR(30649, 26)/* FlagUnknownPhysicalLayout */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {0,IR(0, 0),IR(18286, 6)/* Deref */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {1,IR(0, 0),IR(18292, 5)/* Plus */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {2,IR(0, 0),IR(18297, 6)/* Minus */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {3,IR(10, 1),IR(18336, 11)/* PlusUconst */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {4,IR(36, 2),IR(18347, 9)/* BitPiece */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {5,IR(0, 0),IR(18356, 5)/* Swap */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {6,IR(0, 0),IR(18361, 7)/* Xderef */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {7,IR(0, 0),IR(18368, 11)/* StackValue */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {8,IR(10, 1),IR(18379, 7)/* Constu */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {9,IR(36, 2),IR(18386, 9)/* Fragment */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {0,IR(0, 0),IR(18395, 10)/* ConstType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {1,IR(0, 0),IR(18405, 13)/* VolatileType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {2,IR(0, 0),IR(18418, 13)/* RestrictType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {3,IR(0, 0),IR(18431, 11)/* AtomicType */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1, 0),0xffffffffu}, // SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {0,IR(0, 0),IR(29769, 8)/* Unknown */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {1,IR(0, 0),IR(30675, 5)/* ESSL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {2,IR(0, 0),IR(30680, 5)/* GLSL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {3,IR(0, 0),IR(30685, 9)/* OpenCL_C */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {4,IR(0, 0),IR(30694, 11)/* OpenCL_CPP */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {5,IR(0, 0),IR(30705, 5)/* HLSL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {6,IR(0, 0),IR(30710, 15)/* CPP_for_OpenCL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {7,IR(0, 0),IR(30725, 5)/* SYCL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {8,IR(0, 0),IR(30730, 7)/* HERO_C */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {9,IR(0, 0),IR(30737, 5)/* NZSL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {10,IR(0, 0),IR(30742, 5)/* WGSL */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {11,IR(0, 0),IR(30747, 6)/* Slang */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {12,IR(0, 0),IR(30753, 4)/* Zig */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {13,IR(0, 0),IR(30757, 5)/* Rust */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {14,IR(0, 0),IR(30762, 5)/* Pred */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {15,IR(0, 0),IR(30767, 9)/* ApilaJai */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {0,IR(0, 0),IR(30776, 16)/* UniformConstant */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {1,IR(0, 0),IR(30792, 6)/* Input */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {2,IR(0, 0),IR(19566, 8)/* Uniform */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {3,IR(0, 0),IR(30798, 7)/* Output */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {4,IR(0, 0),IR(30529, 10)/* Workgroup */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5,IR(0, 0),IR(30805, 15)/* CrossWorkgroup */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {6,IR(0, 0),IR(30820, 8)/* Private */,IR(0, 0),IR(223, 2),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {7,IR(0, 0),IR(30828, 9)/* Function */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {8,IR(0, 0),IR(30837, 8)/* Generic */,IR(0, 0),IR(225, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {9,IR(0, 0),IR(30845, 13)/* PushConstant */,IR(0, 0),IR(3, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {10,IR(0, 0),IR(30858, 14)/* AtomicCounter */,IR(0, 0),IR(85, 1),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {11,IR(0, 0),IR(30872, 6)/* Image */,IR(0, 0),IR(1, 0),IR(0, 0),SPV_SPIRV_VERSION_WORD(1,0),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {12,IR(0, 0),IR(30878, 14)/* StorageBuffer */,IR(0, 0),IR(3, 1),IR(224, 2),SPV_SPIRV_VERSION_WORD(1,3),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {4172,IR(0, 0),IR(30892, 13)/* TileImageEXT */,IR(0, 0),IR(163, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {4491,IR(0, 0),IR(30905, 19)/* TileAttachmentQCOM */,IR(0, 0),IR(41, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5068,IR(0, 0),IR(30924, 16)/* NodePayloadAMDX */,IR(0, 0),IR(43, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5328,IR(0, 0),IR(30940, 16)/* CallableDataKHR */,IR(187, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5329,IR(0, 0),IR(30971, 24)/* IncomingCallableDataKHR */,IR(188, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5338,IR(0, 0),IR(31018, 14)/* RayPayloadKHR */,IR(189, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5339,IR(0, 0),IR(31045, 16)/* HitAttributeKHR */,IR(190, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5342,IR(0, 0),IR(31076, 22)/* IncomingRayPayloadKHR */,IR(191, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5343,IR(0, 0),IR(31119, 22)/* ShaderRecordBufferKHR */,IR(192, 1),IR(56, 2),IR(24, 2),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5349,IR(0, 0),IR(31162, 22)/* PhysicalStorageBuffer */,IR(193, 1),IR(2, 1),IR(0, 2),SPV_SPIRV_VERSION_WORD(1,5),0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5385,IR(0, 0),IR(31209, 21)/* HitObjectAttributeNV */,IR(0, 0),IR(139, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5402,IR(0, 0),IR(31230, 24)/* TaskPayloadWorkgroupEXT */,IR(0, 0),IR(55, 1),IR(23, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5411,IR(0, 0),IR(31254, 22)/* HitObjectAttributeEXT */,IR(0, 0),IR(140, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5605,IR(0, 0),IR(31276, 17)/* CodeSectionINTEL */,IR(0, 0),IR(226, 1),IR(119, 1),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5936,IR(0, 0),IR(31293, 17)/* DeviceOnlyALTERA */,IR(194, 1),IR(227, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {5937,IR(0, 0),IR(31326, 15)/* HostOnlyALTERA */,IR(195, 1),IR(227, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORAGE_CLASS
  {0,IR(0, 0),IR(27515, 14)/* UncachedINTEL */,IR(0, 0),IR(161, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {1,IR(0, 0),IR(31355, 18)/* WriteThroughINTEL */,IR(0, 0),IR(161, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {2,IR(0, 0),IR(31373, 15)/* WriteBackINTEL */,IR(0, 0),IR(161, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {3,IR(0, 0),IR(27541, 15)/* StreamingINTEL */,IR(0, 0),IR(161, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {0,IR(0, 0),IR(17982, 5)/* None */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {1,IR(10, 1),IR(31388, 11)/* TensorView */,IR(0, 0),IR(228, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {2,IR(10, 1),IR(31399, 11)/* DecodeFunc */,IR(0, 0),IR(110, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {4,IR(10, 1),IR(31410, 17)/* DecodeVectorFunc */,IR(0, 0),IR(229, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {0,IR(0, 0),IR(31427, 10)/* Undefined */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {1,IR(0, 0),IR(19524, 9)/* Constant */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {2,IR(0, 0),IR(29714, 12)/* ClampToEdge */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {3,IR(0, 0),IR(29732, 7)/* Repeat */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {4,IR(0, 0),IR(29739, 15)/* RepeatMirrored */,IR(0, 0),IR(1, 0),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {0,IR(0, 0),IR(31437, 8)/* NoneARM */,IR(0, 0),IR(230, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {1,IR(0, 0),IR(31445, 15)/* NontemporalARM */,IR(0, 0),IR(230, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {2,IR(10, 1),IR(31460, 20)/* OutOfBoundsValueARM */,IR(0, 0),IR(230, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {4,IR(10, 1),IR(31480, 24)/* MakeElementAvailableARM */,IR(0, 0),IR(230, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {8,IR(10, 1),IR(31504, 22)/* MakeElementVisibleARM */,IR(0, 0),IR(230, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {16,IR(0, 0),IR(31526, 21)/* NonPrivateElementARM */,IR(0, 0),IR(230, 1),IR(0, 0),0xffffffffu,0xffffffffu}, // SPV_OPERAND_TYPE_TENSOR_OPERANDS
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
    case SPV_OPERAND_TYPE_CAPABILITY: return IR(141, 324);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING: return IR(465, 8);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE: return IR(473, 3);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY: return IR(476, 2);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS: return IR(478, 19);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION: return IR(497, 10);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER: return IR(507, 4);
    case SPV_OPERAND_TYPE_COMPONENT_TYPE: return IR(511, 15);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT: return IR(526, 4);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS: return IR(530, 6);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE: return IR(536, 3);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE: return IR(539, 3);
    case SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT: return IR(542, 4);
    case SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING: return IR(546, 8);
    case SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE: return IR(554, 3);
    case SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS: return IR(557, 16);
    case SPV_OPERAND_TYPE_DEBUG_OPERATION: return IR(573, 9);
    case SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER: return IR(582, 3);
    case SPV_OPERAND_TYPE_DECORATION: return IR(585, 152);
    case SPV_OPERAND_TYPE_DIMENSIONALITY: return IR(737, 8);
    case SPV_OPERAND_TYPE_EXECUTION_MODE: return IR(745, 102);
    case SPV_OPERAND_TYPE_EXECUTION_MODEL: return IR(847, 17);
    case SPV_OPERAND_TYPE_FPDENORM_MODE: return IR(864, 2);
    case SPV_OPERAND_TYPE_FPENCODING: return IR(866, 8);
    case SPV_OPERAND_TYPE_FPOPERATION_MODE: return IR(874, 2);
    case SPV_OPERAND_TYPE_FP_FAST_MATH_MODE: return IR(876, 9);
    case SPV_OPERAND_TYPE_FP_ROUNDING_MODE: return IR(885, 4);
    case SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE: return IR(889, 4);
    case SPV_OPERAND_TYPE_FUNCTION_CONTROL: return IR(893, 6);
    case SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE: return IR(899, 9);
    case SPV_OPERAND_TYPE_GATHER_MODES: return IR(908, 4);
    case SPV_OPERAND_TYPE_GROUP_OPERATION: return IR(912, 7);
    case SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER: return IR(919, 4);
    case SPV_OPERAND_TYPE_IMAGE: return IR(923, 17);
    case SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE: return IR(940, 26);
    case SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER: return IR(966, 20);
    case SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER: return IR(986, 2);
    case SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS: return IR(988, 3);
    case SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO: return IR(991, 2);
    case SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS: return IR(993, 2);
    case SPV_OPERAND_TYPE_LINKAGE_TYPE: return IR(995, 4);
    case SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL: return IR(999, 5);
    case SPV_OPERAND_TYPE_LOOP_CONTROL: return IR(1004, 21);
    case SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS: return IR(1025, 21);
    case SPV_OPERAND_TYPE_MEMORY_ACCESS: return IR(1046, 9);
    case SPV_OPERAND_TYPE_MEMORY_MODEL: return IR(1055, 4);
    case SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID: return IR(1059, 15);
    case SPV_OPERAND_TYPE_NAMED_MAXIMUM_NUMBER_OF_REGISTERS: return IR(1074, 1);
    case SPV_OPERAND_TYPE_OVERFLOW_MODES: return IR(1075, 4);
    case SPV_OPERAND_TYPE_PACKED_VECTOR_FORMAT: return IR(1079, 1);
    case SPV_OPERAND_TYPE_QUANTIZATION_MODES: return IR(1080, 8);
    case SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS: return IR(1088, 3);
    case SPV_OPERAND_TYPE_RAY_FLAGS: return IR(1091, 12);
    case SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE: return IR(1103, 2);
    case SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE: return IR(1105, 3);
    case SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION: return IR(1108, 2);
    case SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE: return IR(1110, 5);
    case SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE: return IR(1115, 2);
    case SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT: return IR(1117, 69);
    case SPV_OPERAND_TYPE_SCOPE_ID: return IR(1186, 7);
    case SPV_OPERAND_TYPE_SELECTION_CONTROL: return IR(1193, 3);
    case SPV_OPERAND_TYPE_SHDEBUG100_BUILD_IDENTIFIER_FLAGS: return IR(1196, 1);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING: return IR(1197, 8);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE: return IR(1205, 3);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY: return IR(1208, 2);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS: return IR(1210, 20);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION: return IR(1230, 10);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER: return IR(1240, 4);
    case SPV_OPERAND_TYPE_SOURCE_LANGUAGE: return IR(1244, 16);
    case SPV_OPERAND_TYPE_STORAGE_CLASS: return IR(1260, 29);
    case SPV_OPERAND_TYPE_STORE_CACHE_CONTROL: return IR(1289, 4);
    case SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS: return IR(1293, 4);
    case SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE: return IR(1297, 5);
    case SPV_OPERAND_TYPE_TENSOR_OPERANDS: return IR(1302, 6);
    case SPV_OPERAND_TYPE_OPTIONAL_IMAGE: return IR(923, 17);
    case SPV_OPERAND_TYPE_OPTIONAL_ACCESS_QUALIFIER: return IR(0, 3);
    case SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS: return IR(1046, 9);
    case SPV_OPERAND_TYPE_OPTIONAL_PACKED_VECTOR_FORMAT: return IR(1079, 1);
    case SPV_OPERAND_TYPE_OPTIONAL_COOPERATIVE_MATRIX_OPERANDS: return IR(530, 6);
    case SPV_OPERAND_TYPE_OPTIONAL_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS: return IR(1025, 21);
    case SPV_OPERAND_TYPE_OPTIONAL_RAW_ACCESS_CHAIN_OPERANDS: return IR(1088, 3);
    case SPV_OPERAND_TYPE_OPTIONAL_FPENCODING: return IR(866, 8);
    case SPV_OPERAND_TYPE_OPTIONAL_TENSOR_OPERANDS: return IR(1302, 6);
    case SPV_OPERAND_TYPE_OPTIONAL_CAPABILITY: return IR(141, 324);
    default: break;
  }
  return IR(0,0);
}

// Operand names and index into kOperandsByValue, ordered by (operand kind, name)
// The fields in order are:
//   name, either the primary name or an alias, indexing into kStrings
//   index into the kOperandsByValue array
static const std::array<NameIndex, 1508> kOperandNames{{
  {IR(6314, 9), 0}, // 0 ReadOnly in SPV_OPERAND_TYPE_ACCESS_QUALIFIER
  {IR(6340, 10), 2}, // 1 ReadWrite in SPV_OPERAND_TYPE_ACCESS_QUALIFIER
  {IR(6330, 10), 1}, // 2 WriteOnly in SPV_OPERAND_TYPE_ACCESS_QUALIFIER
  {IR(6350, 19), 3}, // 3 AccessShape2x1QCOM in SPV_OPERAND_TYPE_ACCESS_SHAPE
  {IR(6407, 19), 6}, // 4 AccessShape2x2QCOM in SPV_OPERAND_TYPE_ACCESS_SHAPE
  {IR(6369, 19), 4}, // 5 AccessShape3x1QCOM in SPV_OPERAND_TYPE_ACCESS_SHAPE
  {IR(6388, 19), 5}, // 6 AccessShape4x1QCOM in SPV_OPERAND_TYPE_ACCESS_SHAPE
  {IR(6426, 8), 7}, // 7 Logical in SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {IR(6434, 11), 8}, // 8 Physical32 in SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {IR(6455, 11), 9}, // 9 Physical64 in SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {IR(6466, 24), 10}, // 10 PhysicalStorageBuffer64 in SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {IR(6490, 27), 10}, // 11 PhysicalStorageBuffer64EXT in SPV_OPERAND_TYPE_ADDRESSING_MODEL
  {IR(8516, 13), 99}, // 12 BaryCoordKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8529, 12), 99}, // 13 BaryCoordNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7795, 20), 72}, // 14 BaryCoordNoPerspAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7815, 28), 73}, // 15 BaryCoordNoPerspCentroidAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8564, 20), 100}, // 16 BaryCoordNoPerspKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8584, 19), 100}, // 17 BaryCoordNoPerspNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7843, 26), 74}, // 18 BaryCoordNoPerspSampleAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7940, 22), 78}, // 19 BaryCoordPullModelAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7869, 19), 75}, // 20 BaryCoordSmoothAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7888, 27), 76}, // 21 BaryCoordSmoothCentroidAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7915, 25), 77}, // 22 BaryCoordSmoothSampleAMD in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7599, 13), 63}, // 23 BaseInstance in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7573, 11), 62}, // 24 BaseVertex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6574, 13), 13}, // 25 ClipDistance in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8423, 22), 94}, // 26 ClipDistancePerViewNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9722, 12), 138}, // 27 ClusterIDNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7337, 13), 53}, // 28 CoreCountARM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7311, 10), 52}, // 29 CoreIDARM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7350, 13), 54}, // 30 CoreMaxIDARM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6587, 13), 14}, // 31 CullDistance in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8445, 22), 95}, // 32 CullDistancePerViewNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9775, 12), 139}, // 33 CullMaskKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8771, 17), 106}, // 34 CullPrimitiveEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9175, 17), 120}, // 35 CurrentRayTimeNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9802, 33), 140}, // 36 DeviceBarrierExecutionValidINTEL in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9835, 24), 140}, // 37 DeviceBarrierValidINTEL in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7669, 12), 66}, // 38 DeviceIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7612, 10), 64}, // 39 DrawIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7101, 22), 41}, // 40 EnqueuedWorkgroupSize in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6871, 10), 25}, // 41 FragCoord in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6957, 10), 31}, // 42 FragDepth in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8649, 23), 102}, // 43 FragInvocationCountEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8603, 12), 101}, // 44 FragSizeEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7962, 18), 79}, // 45 FragStencilRefEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8615, 15), 101}, // 46 FragmentSizeNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6892, 12), 27}, // 47 FrontFacing in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8335, 16), 90}, // 48 FullyCoveredEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7042, 19), 37}, // 49 GlobalInvocationId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7136, 15), 43}, // 50 GlobalLinearId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7123, 13), 42}, // 51 GlobalOffset in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7090, 11), 40}, // 52 GlobalSize in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6967, 17), 32}, // 53 HelperInvocation in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8109, 21), 84}, // 54 HitInstanceLevelAMDX in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9477, 11), 127}, // 55 HitIsLSSNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9435, 14), 126}, // 56 HitIsSphereNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9657, 33), 135}, // 57 HitKindBackFacingMicroTriangleNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9623, 34), 134}, // 58 HitKindFrontFacingMicroTriangleNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9154, 11), 119}, // 59 HitKindKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9165, 10), 119}, // 60 HitKindNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9605, 18), 133}, // 61 HitLSSPositionsNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9708, 14), 137}, // 62 HitLSSRadiiNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9339, 37), 123}, // 63 HitMicroTriangleVertexBarycentricsNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9272, 34), 122}, // 64 HitMicroTriangleVertexPositionsNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9527, 20), 128}, // 65 HitSpherePositionNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9690, 18), 136}, // 66 HitSphereRadiusNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9147, 7), 118}, // 67 HitTNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9215, 30), 121}, // 68 HitTriangleVertexPositionsKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9376, 20), 124}, // 69 IncomingRayFlagsKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9396, 19), 124}, // 70 IncomingRayFlagsNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9036, 23), 115}, // 71 InstanceCustomIndexKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9059, 22), 115}, // 72 InstanceCustomIndexNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6609, 11), 16}, // 73 InstanceId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7297, 14), 51}, // 74 InstanceIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6710, 13), 18}, // 75 InvocationId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8672, 22), 102}, // 76 InvocationsPerPixelNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8788, 12), 107}, // 77 LaunchIdKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8800, 11), 107}, // 78 LaunchIdNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8811, 14), 108}, // 79 LaunchSizeKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8825, 13), 108}, // 80 LaunchSizeNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6723, 6), 19}, // 81 Layer in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8467, 15), 96}, // 82 LayerPerViewNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7024, 18), 36}, // 83 LocalInvocationId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7061, 21), 38}, // 84 LocalInvocationIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8482, 16), 97}, // 85 MeshViewCountNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8498, 18), 98}, // 86 MeshViewIndicesNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7227, 21), 47}, // 87 NumEnqueuedSubgroups in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7214, 13), 46}, // 88 NumSubgroups in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6984, 14), 33}, // 89 NumWorkgroups in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8951, 22), 112}, // 90 ObjectRayDirectionKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8973, 21), 112}, // 91 ObjectRayDirectionNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8914, 19), 111}, // 92 ObjectRayOriginKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8933, 18), 111}, // 93 ObjectRayOriginNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9081, 17), 116}, // 94 ObjectToWorldKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9098, 16), 116}, // 95 ObjectToWorldNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6857, 14), 24}, // 96 PatchVertices in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6881, 11), 26}, // 97 PointCoord in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6564, 10), 12}, // 98 PointSize in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6548, 9), 11}, // 99 Position in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8275, 18), 88}, // 100 PositionPerViewNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8387, 17), 92}, // 101 PrimitiveCountNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6620, 12), 17}, // 102 PrimitiveId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8404, 19), 93}, // 103 PrimitiveIndicesNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8719, 24), 104}, // 104 PrimitiveLineIndicesEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8694, 25), 103}, // 105 PrimitivePointIndicesEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7622, 24), 65}, // 106 PrimitiveShadingRateKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8743, 28), 105}, // 107 PrimitiveTriangleIndicesEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9415, 20), 125}, // 108 RayGeometryIndexKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9015, 11), 114}, // 109 RayTmaxKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9026, 10), 114}, // 110 RayTmaxNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8994, 11), 113}, // 111 RayTminKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9005, 10), 113}, // 112 RayTminNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7997, 29), 80}, // 113 RemainingRecursionLevelsAMDX in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8093, 16), 83}, // 114 ResourceHeapEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9579, 10), 130}, // 115 SMCountNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9598, 7), 132}, // 116 SMIDNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6904, 9), 28}, // 117 SampleId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6946, 11), 30}, // 118 SampleMask in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6931, 15), 29}, // 119 SamplePosition in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8060, 15), 82}, // 120 SamplerHeapEXT in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8212, 20), 86}, // 121 SecondaryPositionNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8251, 24), 87}, // 122 SecondaryViewportMaskNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8044, 16), 81}, // 123 ShaderIndexAMDX in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7713, 15), 68}, // 124 ShadingRateKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7386, 15), 57}, // 125 SubgroupEqMask in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7401, 18), 57}, // 126 SubgroupEqMaskKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7441, 15), 58}, // 127 SubgroupGeMask in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7456, 18), 58}, // 128 SubgroupGeMaskKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7474, 15), 59}, // 129 SubgroupGtMask in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7489, 18), 59}, // 130 SubgroupGtMaskKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7248, 11), 48}, // 131 SubgroupId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7507, 15), 60}, // 132 SubgroupLeMask in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7522, 18), 60}, // 133 SubgroupLeMaskKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7259, 26), 49}, // 134 SubgroupLocalInvocationId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7540, 15), 61}, // 135 SubgroupLtMask in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7555, 18), 61}, // 136 SubgroupLtMaskKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7198, 16), 45}, // 137 SubgroupMaxSize in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7151, 13), 44}, // 138 SubgroupSize in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8375, 12), 91}, // 139 TaskCountNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6847, 10), 23}, // 140 TessCoord in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6832, 15), 22}, // 141 TessLevelInner in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6817, 15), 21}, // 142 TessLevelOuter in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7777, 18), 71}, // 143 TileApronSizeQCOM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7759, 18), 70}, // 144 TileDimensionQCOM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7728, 15), 69}, // 145 TileOffsetQCOM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6600, 9), 15}, // 146 VertexId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7285, 12), 50}, // 147 VertexIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7693, 10), 67}, // 148 ViewIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6769, 14), 20}, // 149 ViewportIndex in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8176, 15), 85}, // 150 ViewportMaskNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8313, 22), 89}, // 151 ViewportMaskPerViewNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7363, 10), 55}, // 152 WarpIDARM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9589, 9), 131}, // 153 WarpIDNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7373, 13), 56}, // 154 WarpMaxIDARM in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9547, 13), 129}, // 155 WarpsPerSMNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7082, 8), 39}, // 156 WorkDim in SPV_OPERAND_TYPE_BUILT_IN
  {IR(7012, 12), 35}, // 157 WorkgroupId in SPV_OPERAND_TYPE_BUILT_IN
  {IR(6998, 14), 34}, // 158 WorkgroupSize in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8873, 21), 110}, // 159 WorldRayDirectionKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8894, 20), 110}, // 160 WorldRayDirectionNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8838, 18), 109}, // 161 WorldRayOriginKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(8856, 17), 109}, // 162 WorldRayOriginNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9114, 17), 117}, // 163 WorldToObjectKHR in SPV_OPERAND_TYPE_BUILT_IN
  {IR(9131, 16), 117}, // 164 WorldToObjectNV in SPV_OPERAND_TYPE_BUILT_IN
  {IR(12275, 9), 283}, // 165 AbortKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6445, 10), 145}, // 166 Addresses in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15848, 35), 395}, // 167 ArbitraryPrecisionFixedPointALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15883, 34), 395}, // 168 ArbitraryPrecisionFixedPointINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15320, 38), 383}, // 169 ArbitraryPrecisionFloatingPointALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15358, 37), 383}, // 170 ArbitraryPrecisionFloatingPointINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15255, 33), 382}, // 171 ArbitraryPrecisionIntegersALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15288, 32), 382}, // 172 ArbitraryPrecisionIntegersINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16600, 19), 421}, // 173 ArithmeticFenceEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14893, 9), 368}, // 174 AsmINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17392, 23), 446}, // 175 AtomicBFloat16AddINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17509, 29), 451}, // 176 AtomicBFloat16LoadStoreINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17415, 26), 447}, // 177 AtomicBFloat16MinMaxINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16501, 20), 417}, // 178 AtomicFloat16AddEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14948, 23), 371}, // 179 AtomicFloat16MinMaxEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14109, 22), 337}, // 180 AtomicFloat16VectorNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16417, 20), 413}, // 181 AtomicFloat32AddEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14902, 23), 369}, // 182 AtomicFloat32MinMaxEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16437, 20), 414}, // 183 AtomicFloat64AddEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14925, 23), 370}, // 184 AtomicFloat64MinMaxEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17459, 32), 449}, // 185 AtomicInt16CompareExchangeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10031, 14), 161}, // 186 AtomicStorage in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11488, 17), 242}, // 187 AtomicStorageOps in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17146, 22), 437}, // 188 BFloat16ArithmeticEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16542, 24), 419}, // 189 BFloat16ConversionINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12246, 29), 282}, // 190 BFloat16CooperativeMatrixKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12224, 22), 281}, // 191 BFloat16DotProductKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11912, 19), 263}, // 192 BFloat16MulAddQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12208, 16), 280}, // 193 BFloat16TypeKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17689, 20), 459}, // 194 BindlessImagesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14046, 18), 334}, // 195 BindlessTextureNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16312, 16), 408}, // 196 BitInstructions in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11139, 18), 226}, // 197 BitcastExtractEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16050, 20), 399}, // 198 BlockingPipesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16070, 19), 399}, // 199 BlockingPipesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17650, 19), 457}, // 200 CacheControlsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6574, 13), 171}, // 201 ClipDistance in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13648, 32), 322}, // 202 ComputeDerivativeGroupLinearKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13680, 31), 322}, // 203 ComputeDerivativeGroupLinearNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12498, 31), 301}, // 204 ComputeDerivativeGroupQuadsKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12529, 30), 301}, // 205 ComputeDerivativeGroupQuadsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12284, 16), 285}, // 206 ConstantDataKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14447, 30), 350}, // 207 CooperativeMatrixBlockLoadsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11857, 32), 261}, // 208 CooperativeMatrixConversionQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14206, 32), 345}, // 209 CooperativeMatrixConversionsEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14299, 31), 347}, // 210 CooperativeMatrixConversionsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14558, 32), 355}, // 211 CooperativeMatrixDecodeVectorNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14505, 34), 353}, // 212 CooperativeMatrixGetCoordinateEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11066, 21), 406}, // 213 CooperativeMatrixKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11001, 28), 219}, // 214 CooperativeMatrixLayoutsARM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13736, 20), 324}, // 215 CooperativeMatrixNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14330, 41), 348}, // 216 CooperativeMatrixPerElementOperationsEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14371, 40), 348}, // 217 CooperativeMatrixPerElementOperationsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14238, 31), 346}, // 218 CooperativeMatrixReductionsEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14269, 30), 346}, // 219 CooperativeMatrixReductionsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14411, 36), 349}, // 220 CooperativeMatrixTensorAddressingNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14625, 21), 357}, // 221 CooperativeVectorEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14089, 20), 336}, // 222 CooperativeVectorNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14646, 29), 358}, // 223 CooperativeVectorTrainingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14477, 28), 351}, // 224 CooperativeVectorTrainingNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7321, 16), 211}, // 225 CoreBuiltinsARM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6587, 13), 172}, // 226 CullDistance in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16521, 21), 418}, // 227 DebugInfoModuleINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13859, 25), 329}, // 228 DemoteToHelperInvocation in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13884, 28), 329}, // 229 DemoteToHelperInvocationEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11627, 18), 248}, // 230 DenormFlushToZero in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11612, 15), 247}, // 231 DenormPreserve in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10478, 18), 190}, // 232 DerivativeControl in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8075, 18), 284}, // 233 DescriptorHeapEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9859, 19), 428}, // 234 DeviceBarrierINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10002, 14), 159}, // 235 DeviceEnqueue in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7681, 12), 238}, // 236 DeviceGroup in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13912, 23), 330}, // 237 DisplacementMicromapNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16263, 11), 404}, // 238 DotProduct in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17775, 27), 462}, // 239 DotProductBFloat16AccVALVE in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17742, 33), 461}, // 240 DotProductFloat16AccFloat16VALVE in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17709, 33), 460}, // 241 DotProductFloat16AccFloat32VALVE in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17802, 32), 463}, // 242 DotProductFloat8AccFloat32VALVE in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16157, 22), 402}, // 243 DotProductInput4x8Bit in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16179, 25), 402}, // 244 DotProductInput4x8BitKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16204, 28), 403}, // 245 DotProductInput4x8BitPacked in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16232, 31), 403}, // 246 DotProductInput4x8BitPackedKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16116, 19), 401}, // 247 DotProductInputAll in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16135, 22), 401}, // 248 DotProductInputAllKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16274, 14), 404}, // 249 DotProductKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7584, 15), 229}, // 250 DrawParameters in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15005, 16), 374}, // 251 ExpectAssumeKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16368, 7), 411}, // 252 FMAKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15235, 20), 381}, // 253 FPFastMathModeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16808, 29), 427}, // 254 FPGAArgumentInterfacesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16837, 28), 427}, // 255 FPGAArgumentInterfacesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15799, 25), 394}, // 256 FPGABufferLocationALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15824, 24), 394}, // 257 FPGABufferLocationINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15567, 28), 389}, // 258 FPGAClusterAttributesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15595, 27), 389}, // 259 FPGAClusterAttributesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16619, 30), 422}, // 260 FPGAClusterAttributesV2ALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16649, 29), 422}, // 261 FPGAClusterAttributesV2INTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15651, 21), 391}, // 262 FPGADSPControlALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15672, 20), 391}, // 263 FPGADSPControlINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15718, 41), 393}, // 264 FPGAInvocationPipeliningAttributesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15759, 40), 393}, // 265 FPGAInvocationPipeliningAttributesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15492, 26), 387}, // 266 FPGAKernelAttributesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16678, 28), 423}, // 267 FPGAKernelAttributesv2INTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16759, 25), 426}, // 268 FPGALatencyControlALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16784, 24), 426}, // 269 FPGALatencyControlINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15425, 23), 385}, // 270 FPGALoopControlsALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15448, 22), 385}, // 271 FPGALoopControlsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15518, 25), 388}, // 272 FPGAMemoryAccessesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15543, 24), 388}, // 273 FPGAMemoryAccessesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15182, 27), 380}, // 274 FPGAMemoryAttributesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15209, 26), 380}, // 275 FPGAMemoryAttributesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16089, 14), 400}, // 276 FPGARegALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16103, 13), 400}, // 277 FPGARegINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16743, 16), 425}, // 278 FPMaxErrorINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9916, 8), 150}, // 279 Float16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9902, 14), 149}, // 280 Float16Buffer in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12048, 16), 269}, // 281 Float16ImageAMD in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11097, 10), 223}, // 282 Float4EXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17030, 36), 433}, // 283 Float4MatrixMultiplyAccumulateINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9924, 8), 151}, // 284 Float64 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11087, 10), 222}, // 285 Float6EXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11039, 27), 221}, // 286 Float8CooperativeMatrixEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11029, 10), 220}, // 287 Float8EXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16994, 36), 432}, // 288 Float8MatrixMultiplyAccumulateINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11107, 22), 224}, // 289 Float8UnsignedE8M0EXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16353, 15), 410}, // 290 FloatControls2 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17066, 26), 434}, // 291 FloatConversionsFToFINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17092, 26), 435}, // 292 FloatConversionsFToSINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14801, 23), 364}, // 293 FloatingPointModeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8541, 23), 300}, // 294 FragmentBarycentricKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12476, 22), 300}, // 295 FragmentBarycentricNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8630, 19), 302}, // 296 FragmentDensityEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8351, 24), 296}, // 297 FragmentFullyCoveredEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12086, 16), 271}, // 298 FragmentMaskAMD in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13827, 32), 328}, // 299 FragmentShaderPixelInterlockEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13756, 33), 325}, // 300 FragmentShaderSampleInterlockEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13789, 38), 326}, // 301 FragmentShaderShadingRateInterlockEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7646, 23), 227}, // 302 FragmentShadingRateKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15156, 26), 379}, // 303 FunctionFloatControlINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14847, 22), 366}, // 304 FunctionPointersINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17370, 22), 445}, // 305 FunctionVariantsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10323, 15), 177}, // 306 GenericPointer in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6632, 9), 143}, // 307 Geometry in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10073, 18), 164}, // 308 GeometryPointSize in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12404, 28), 291}, // 309 GeometryShaderPassthroughNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10536, 16), 193}, // 310 GeometryStreams in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16895, 36), 430}, // 311 GlobalVariableFPGADecorationsALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16931, 35), 430}, // 312 GlobalVariableFPGADecorationsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16865, 30), 429}, // 313 GlobalVariableHostAccessINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10992, 9), 218}, // 314 GraphARM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7164, 16), 200}, // 315 GroupNonUniform in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10675, 26), 202}, // 316 GroupNonUniformArithmetic in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7419, 22), 203}, // 317 GroupNonUniformBallot in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10755, 25), 206}, // 318 GroupNonUniformClustered in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12573, 30), 303}, // 319 GroupNonUniformPartitionedEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12603, 29), 303}, // 320 GroupNonUniformPartitionedNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10780, 20), 207}, // 321 GroupNonUniformQuad in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16328, 25), 409}, // 322 GroupNonUniformRotateKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10701, 23), 204}, // 323 GroupNonUniformShuffle in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10724, 31), 205}, // 324 GroupNonUniformShuffleRelative in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10655, 20), 201}, // 325 GroupNonUniformVote in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17572, 26), 454}, // 326 GroupUniformArithmeticKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9995, 7), 158}, // 327 Groups in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16023, 14), 398}, // 328 IOPipesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16037, 13), 398}, // 329 IOPipesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10392, 8), 183}, // 330 Image1D in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9951, 11), 154}, // 331 ImageBasic in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10414, 12), 186}, // 332 ImageBuffer in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10269, 15), 173}, // 333 ImageCubeArray in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12459, 17), 298}, // 334 ImageFootprintNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12064, 22), 270}, // 335 ImageGatherBiasLodAMD in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10091, 20), 165}, // 336 ImageGatherExtended in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12019, 29), 268}, // 337 ImageGatherExtendedModesQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11997, 22), 267}, // 338 ImageGatherLinearQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10426, 13), 187}, // 339 ImageMSArray in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9977, 12), 156}, // 340 ImageMipmap in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10467, 11), 189}, // 341 ImageQuery in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9962, 15), 155}, // 342 ImageReadWrite in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12102, 21), 273}, // 343 ImageReadWriteLodAMD in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10301, 10), 175}, // 344 ImageRect in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14869, 24), 367}, // 345 IndirectReferencesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10343, 16), 179}, // 346 InputAttachment in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12718, 36), 306}, // 347 InputAttachmentArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12754, 39), 306}, // 348 InputAttachmentArrayDynamicIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13259, 39), 313}, // 349 InputAttachmentArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13298, 42), 313}, // 350 InputAttachmentArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10045, 6), 162}, // 351 Int16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17491, 18), 450}, // 352 Int16AtomicsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12181, 27), 279}, // 353 Int4CooperativeMatrixINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12167, 14), 278}, // 354 Int4TypeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9932, 6), 152}, // 355 Int64 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9938, 13), 153}, // 356 Int64Atomics in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12123, 14), 274}, // 357 Int64ImageEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10338, 5), 178}, // 358 Int8 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14824, 23), 365}, // 359 IntegerFunctions2INTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10496, 22), 191}, // 360 InterpolationFunction in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17834, 17), 464}, // 361 IntrinsicSAMSUNG in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6323, 7), 147}, // 362 Kernel in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15470, 22), 386}, // 363 KernelAttributesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9885, 8), 146}, // 364 Linkage in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10016, 15), 160}, // 365 LiteralSampler in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16457, 20), 415}, // 366 LongCompositesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14169, 14), 343}, // 367 LongVectorEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15622, 15), 390}, // 368 LoopFuseALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15637, 14), 390}, // 369 LoopFuseINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11129, 10), 225}, // 370 MXInt8EXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17625, 25), 456}, // 371 MaskedGatherScatterINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9878, 7), 141}, // 372 Matrix in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15692, 26), 392}, // 373 MemoryAccessAliasingINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6695, 15), 299}, // 374 MeshShadingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6681, 14), 297}, // 375 MeshShadingNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10375, 7), 181}, // 376 MinLod in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7703, 10), 239}, // 377 MultiView in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6783, 14), 196}, // 378 MultiViewport in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11974, 23), 266}, // 379 MultipleWaitQueuesQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10630, 13), 198}, // 380 NamedBarrier in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16477, 11), 416}, // 381 OptNoneEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16488, 13), 416}, // 382 OptNoneINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17561, 11), 453}, // 383 PauseINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8293, 20), 295}, // 384 PerViewAttributesNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6517, 31), 321}, // 385 PhysicalStorageBufferAddresses in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13614, 34), 321}, // 386 PhysicalStorageBufferAddressesEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10643, 12), 199}, // 387 PipeStorage in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9989, 6), 157}, // 388 Pipes in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12300, 16), 286}, // 389 PoisonFreezeKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17441, 18), 448}, // 390 PredicatedIOINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14149, 20), 342}, // 391 PushConstantBanksNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12152, 15), 277}, // 392 QuadControlKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14131, 18), 339}, // 393 RawAccessChainsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9787, 15), 405}, // 394 RayCullMaskKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11725, 12), 253}, // 395 RayQueryKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12331, 44), 289}, // 396 RayQueryMultiLevelAccelerationStructureAMDX in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14064, 25), 335}, // 397 RayQueryPositionFetchKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11702, 23), 252}, // 398 RayQueryProvisionalKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9734, 41), 352}, // 399 RayTracingClusterAccelerationStructureNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9306, 33), 338}, // 400 RayTracingDisplacementMicromapNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6667, 14), 256}, // 401 RayTracingKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9488, 39), 341}, // 402 RayTracingLinearSweptSpheresGeometryNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9192, 23), 318}, // 403 RayTracingMotionBlurNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8130, 46), 288}, // 404 RayTracingMultiLevelAccelerationStructureAMDX in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6654, 13), 317}, // 405 RayTracingNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13964, 29), 331}, // 406 RayTracingOpacityMicromapEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16375, 42), 412}, // 407 RayTracingOpacityMicromapExecutionModeKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13935, 29), 331}, // 408 RayTracingOpacityMicromapKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9245, 27), 316}, // 409 RayTracingPositionFetchKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13711, 25), 323}, // 410 RayTracingProvisionalKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9449, 28), 340}, // 411 RayTracingSpheresGeometryNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11756, 32), 255}, // 412 RayTraversalPrimitiveCullingKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17669, 20), 458}, // 413 RegisterLimitsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16288, 24), 407}, // 414 ReplicatedCompositesEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14780, 21), 363}, // 415 RoundToInfinityINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17538, 23), 452}, // 416 RoundedDivideSqrtINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11670, 16), 250}, // 417 RoundingModeRTE in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11686, 16), 251}, // 418 RoundingModeRTZ in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15964, 30), 397}, // 419 RuntimeAlignedAttributeALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15994, 29), 397}, // 420 RuntimeAlignedAttributeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12669, 23), 305}, // 421 RuntimeDescriptorArray in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12692, 26), 305}, // 422 RuntimeDescriptorArrayEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12375, 29), 290}, // 423 SampleMaskOverrideCoverageNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11505, 28), 243}, // 424 SampleMaskPostDepthCoverage in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6913, 18), 174}, // 425 SampleRateShading in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10382, 10), 182}, // 426 Sampled1D in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10400, 14), 185}, // 427 SampledBuffer in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10284, 17), 184}, // 428 SampledCubeArray in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10169, 33), 168}, // 429 SampledImageArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13032, 36), 310}, // 430 SampledImageArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13068, 39), 310}, // 431 SampledImageArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10311, 12), 176}, // 432 SampledRect in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6557, 7), 142}, // 433 Shader in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14183, 23), 344}, // 434 Shader64BitIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12137, 15), 275}, // 435 ShaderClockKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14590, 35), 356}, // 436 ShaderEarlyAndLateFragmentTestsEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8026, 18), 276}, // 437 ShaderEnqueueAMDX in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14019, 27), 333}, // 438 ShaderInvocationReorderEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13993, 26), 332}, // 439 ShaderInvocationReorderNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6729, 12), 208}, // 440 ShaderLayer in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12632, 17), 304}, // 441 ShaderNonUniform in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12649, 20), 304}, // 442 ShaderNonUniformEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9560, 19), 327}, // 443 ShaderSMBuiltinsNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8232, 19), 294}, // 444 ShaderStereoViewNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6797, 20), 209}, // 445 ShaderViewportIndex in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6741, 28), 292}, // 446 ShaderViewportIndexLayerEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12432, 27), 292}, // 447 ShaderViewportIndexLayerNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(8191, 21), 293}, // 448 ShaderViewportMaskNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12559, 14), 302}, // 449 ShadingRateNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11645, 25), 249}, // 450 SignedZeroInfNanPreserve in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10359, 16), 180}, // 451 SparseResidency in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17349, 21), 444}, // 452 SpecConditionalINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16566, 16), 420}, // 453 SplitBarrierEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16582, 18), 420}, // 454 SplitBarrierINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7980, 17), 272}, // 455 StencilExportEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11293, 25), 234}, // 456 StorageBuffer16BitAccess in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11533, 24), 244}, // 457 StorageBuffer8BitAccess in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10202, 34), 169}, // 458 StorageBufferArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13107, 37), 311}, // 459 StorageBufferArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13144, 40), 311}, // 460 StorageBufferArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10236, 33), 170}, // 461 StorageImageArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13184, 36), 312}, // 462 StorageImageArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13220, 39), 312}, // 463 StorageImageArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10439, 28), 188}, // 464 StorageImageExtendedFormats in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10111, 24), 166}, // 465 StorageImageMultisample in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10552, 30), 194}, // 466 StorageImageReadWithoutFormat in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10582, 31), 195}, // 467 StorageImageWriteWithoutFormat in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11420, 21), 237}, // 468 StorageInputOutput16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11398, 22), 236}, // 469 StoragePushConstant16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11591, 21), 246}, // 470 StoragePushConstant8 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10915, 37), 216}, // 471 StorageTensorArrayDynamicIndexingARM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10952, 40), 217}, // 472 StorageTensorArrayNonUniformIndexingARM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12874, 39), 308}, // 473 StorageTexelBufferArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12913, 42), 308}, // 474 StorageTexelBufferArrayDynamicIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13427, 42), 315}, // 475 StorageTexelBufferArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13469, 45), 315}, // 476 StorageTexelBufferArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11381, 17), 235}, // 477 StorageUniform16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11318, 28), 234}, // 478 StorageUniformBufferBlock16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17168, 23), 438}, // 479 Subgroup2DBlockIOINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17191, 30), 439}, // 480 Subgroup2DBlockTransformINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17221, 30), 440}, // 481 Subgroup2DBlockTransposeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15092, 39), 377}, // 482 SubgroupAvcMotionEstimationChromaINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15021, 33), 375}, // 483 SubgroupAvcMotionEstimationINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15054, 38), 376}, // 484 SubgroupAvcMotionEstimationIntraINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7180, 18), 228}, // 485 SubgroupBallotKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16966, 28), 431}, // 486 SubgroupBitcastShuffleINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14696, 27), 360}, // 487 SubgroupBufferBlockIOINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17118, 28), 436}, // 488 SubgroupBufferPrefetchINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10613, 17), 197}, // 489 SubgroupDispatch in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14723, 26), 361}, // 490 SubgroupImageBlockIOINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14749, 31), 362}, // 491 SubgroupImageMediaBlockIOINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17251, 38), 441}, // 492 SubgroupMatrixMultiplyAccumulateINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14675, 21), 359}, // 493 SubgroupShuffleINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11931, 17), 264}, // 494 SubgroupSizeQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11277, 16), 233}, // 495 SubgroupVoteKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16706, 19), 424}, // 496 TaskSequenceALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(16725, 18), 424}, // 497 TaskSequenceINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14539, 19), 354}, // 498 TensorAddressingNV in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17598, 27), 455}, // 499 TensorFloat32RoundingINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10904, 11), 215}, // 500 TensorsARM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17289, 28), 442}, // 501 TernaryBitwiseFunctionINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(6641, 13), 144}, // 502 Tessellation in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10051, 22), 163}, // 503 TessellationPointSize in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11889, 23), 262}, // 504 TextureBlockMatch2QCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11835, 22), 259}, // 505 TextureBlockMatchQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11814, 21), 258}, // 506 TextureBoxFilterQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11788, 26), 257}, // 507 TextureSampleWeightedQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10818, 28), 212}, // 508 TileImageColorReadAccessEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10846, 28), 213}, // 509 TileImageDepthReadAccessEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10874, 30), 214}, // 510 TileImageStencilReadAccessEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(7743, 16), 260}, // 511 TileShadingQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10518, 18), 192}, // 512 TransformFeedback in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15917, 24), 396}, // 513 USMStorageClassesALTERA in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15941, 23), 396}, // 514 USMStorageClassesINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11346, 35), 235}, // 515 UniformAndStorageBuffer16BitAccess in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11557, 34), 245}, // 516 UniformAndStorageBuffer8BitAccess in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10135, 34), 167}, // 517 UniformBufferArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12955, 37), 309}, // 518 UniformBufferArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12992, 40), 309}, // 519 UniformBufferArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(10800, 18), 210}, // 520 UniformDecoration in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12793, 39), 307}, // 521 UniformTexelBufferArrayDynamicIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12832, 42), 307}, // 522 UniformTexelBufferArrayDynamicIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13340, 42), 314}, // 523 UniformTexelBufferArrayNonUniformIndexing in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13382, 45), 314}, // 524 UniformTexelBufferArrayNonUniformIndexingEXT in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15395, 30), 384}, // 525 UnstructuredLoopControlsINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11737, 19), 254}, // 526 UntypedPointersKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17317, 32), 443}, // 527 UntypedVariableLengthArrayINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(15131, 25), 378}, // 528 VariableLengthArrayINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11471, 17), 241}, // 529 VariablePointers in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11441, 30), 240}, // 530 VariablePointersStorageBuffer in SPV_OPERAND_TYPE_CAPABILITY
  {IR(9893, 9), 148}, // 531 Vector16 in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14990, 15), 373}, // 532 VectorAnyINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(14971, 19), 372}, // 533 VectorComputeINTEL in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11948, 26), 265}, // 534 VectorImageOperationsQCOM in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13514, 18), 319}, // 535 VulkanMemoryModel in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13553, 29), 320}, // 536 VulkanMemoryModelDeviceScope in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13582, 32), 320}, // 537 VulkanMemoryModelDeviceScopeKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(13532, 21), 319}, // 538 VulkanMemoryModelKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(12316, 15), 287}, // 539 WeakLinkageAMD in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11233, 44), 232}, // 540 WorkgroupMemoryExplicitLayout16BitAccessKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11190, 43), 231}, // 541 WorkgroupMemoryExplicitLayout8BitAccessKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(11157, 33), 230}, // 542 WorkgroupMemoryExplicitLayoutKHR in SPV_OPERAND_TYPE_CAPABILITY
  {IR(17863, 8), 466}, // 543 Address in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17871, 8), 467}, // 544 Boolean in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17879, 6), 468}, // 545 Float in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17885, 7), 469}, // 546 Signed in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17892, 11), 470}, // 547 SignedChar in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17903, 9), 471}, // 548 Unsigned in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17912, 13), 472}, // 549 UnsignedChar in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17851, 12), 465}, // 550 Unspecified in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17925, 6), 473}, // 551 Class in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE
  {IR(17931, 10), 474}, // 552 Structure in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE
  {IR(17941, 6), 475}, // 553 Union in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE
  {IR(17962, 20), 477}, // 554 ImportedDeclaration in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY
  {IR(17947, 15), 476}, // 555 ImportedModule in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY
  {IR(18071, 15), 485}, // 556 FlagArtificial in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18086, 13), 486}, // 557 FlagExplicit in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18059, 12), 484}, // 558 FlagFwdDecl in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18149, 21), 490}, // 559 FlagIndirectVariable in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18042, 17), 483}, // 560 FlagIsDefinition in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18226, 16), 494}, // 561 FlagIsEnumClass in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18030, 12), 482}, // 562 FlagIsLocal in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18210, 16), 493}, // 563 FlagIsOptimized in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18003, 14), 480}, // 564 FlagIsPrivate in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17987, 16), 479}, // 565 FlagIsProtected in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18017, 13), 481}, // 566 FlagIsPublic in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18170, 20), 491}, // 567 FlagLValueReference in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18114, 18), 488}, // 568 FlagObjectPointer in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18099, 15), 487}, // 569 FlagPrototyped in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18190, 20), 492}, // 570 FlagRValueReference in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18132, 17), 489}, // 571 FlagStaticMember in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18262, 24), 496}, // 572 FlagTypePassByReference in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18242, 20), 495}, // 573 FlagTypePassByValue in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(17982, 5), 478}, // 574 None in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS
  {IR(18347, 9), 501}, // 575 BitPiece in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18379, 7), 505}, // 576 Constu in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18286, 6), 497}, // 577 Deref in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18386, 9), 506}, // 578 Fragment in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18297, 6), 499}, // 579 Minus in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18292, 5), 498}, // 580 Plus in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18336, 11), 500}, // 581 PlusUconst in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18368, 11), 504}, // 582 StackValue in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18356, 5), 502}, // 583 Swap in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18361, 7), 503}, // 584 Xderef in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION
  {IR(18431, 11), 510}, // 585 AtomicType in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18395, 10), 507}, // 586 ConstType in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18418, 13), 509}, // 587 RestrictType in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18405, 13), 508}, // 588 VolatileType in SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18442, 11), 511}, // 589 Float16EXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18453, 10), 511}, // 590 Float16NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18463, 11), 512}, // 591 Float32EXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18474, 10), 512}, // 592 Float32NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18484, 11), 513}, // 593 Float64EXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18495, 10), 513}, // 594 Float64NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18831, 13), 524}, // 595 FloatE4M3EXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18844, 12), 524}, // 596 FloatE4M3NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18856, 13), 525}, // 597 FloatE5M2EXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18869, 12), 525}, // 598 FloatE5M2NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18532, 15), 515}, // 599 SignedInt16EXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18547, 14), 515}, // 600 SignedInt16NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18561, 15), 516}, // 601 SignedInt32EXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18576, 14), 516}, // 602 SignedInt32NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18590, 15), 517}, // 603 SignedInt64EXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18605, 14), 517}, // 604 SignedInt64NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18505, 14), 514}, // 605 SignedInt8EXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18519, 13), 514}, // 606 SignedInt8NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18749, 20), 522}, // 607 SignedInt8PackedEXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18769, 19), 522}, // 608 SignedInt8PackedNV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18650, 17), 519}, // 609 UnsignedInt16EXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18667, 16), 519}, // 610 UnsignedInt16NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18683, 17), 520}, // 611 UnsignedInt32EXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18700, 16), 520}, // 612 UnsignedInt32NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18716, 17), 521}, // 613 UnsignedInt64EXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18733, 16), 521}, // 614 UnsignedInt64NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18619, 16), 518}, // 615 UnsignedInt8EXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18635, 15), 518}, // 616 UnsignedInt8NV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18788, 22), 523}, // 617 UnsignedInt8PackedEXT in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18810, 21), 523}, // 618 UnsignedInt8PackedNV in SPV_OPERAND_TYPE_COMPONENT_TYPE
  {IR(18933, 28), 529}, // 619 ColumnBlockedInterleavedARM in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {IR(18893, 15), 527}, // 620 ColumnMajorKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {IR(18908, 25), 528}, // 621 RowBlockedInterleavedARM in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {IR(18881, 12), 526}, // 622 RowMajorKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT
  {IR(18969, 27), 531}, // 623 MatrixASignedComponentsKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {IR(18996, 27), 532}, // 624 MatrixBSignedComponentsKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {IR(19023, 27), 533}, // 625 MatrixCSignedComponentsKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {IR(19050, 32), 534}, // 626 MatrixResultSignedComponentsKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {IR(18961, 8), 530}, // 627 NoneKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {IR(19082, 26), 535}, // 628 SaturatingAccumulationKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS
  {IR(19119, 4), 538}, // 629 2x2 in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE
  {IR(19112, 7), 537}, // 630 Column in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE
  {IR(19108, 4), 536}, // 631 Row in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE
  {IR(19123, 11), 539}, // 632 MatrixAKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE
  {IR(19145, 21), 541}, // 633 MatrixAccumulatorKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE
  {IR(19134, 11), 540}, // 634 MatrixBKHR in SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE
  {IR(19189, 15), 543}, // 635 ColumnMajorEXT in SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {IR(19204, 14), 543}, // 636 ColumnMajorNV in SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {IR(19218, 22), 544}, // 637 InferencingOptimalEXT in SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {IR(19240, 21), 544}, // 638 InferencingOptimalNV in SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {IR(19166, 12), 542}, // 639 RowMajorEXT in SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {IR(19178, 11), 542}, // 640 RowMajorNV in SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {IR(19261, 19), 545}, // 641 TrainingOptimalEXT in SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {IR(19280, 18), 545}, // 642 TrainingOptimalNV in SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT
  {IR(17863, 8), 547}, // 643 Address in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17871, 8), 548}, // 644 Boolean in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17879, 6), 549}, // 645 Float in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17885, 7), 550}, // 646 Signed in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17892, 11), 551}, // 647 SignedChar in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17903, 9), 552}, // 648 Unsigned in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17912, 13), 553}, // 649 UnsignedChar in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17851, 12), 546}, // 650 Unspecified in SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17925, 6), 554}, // 651 Class in SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE
  {IR(17931, 10), 555}, // 652 Structure in SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE
  {IR(17941, 6), 556}, // 653 Union in SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE
  {IR(18071, 15), 564}, // 654 FlagArtificial in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18086, 13), 565}, // 655 FlagExplicit in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18059, 12), 563}, // 656 FlagFwdDecl in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18149, 21), 569}, // 657 FlagIndirectVariable in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18042, 17), 562}, // 658 FlagIsDefinition in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18030, 12), 561}, // 659 FlagIsLocal in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18210, 16), 572}, // 660 FlagIsOptimized in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18003, 14), 559}, // 661 FlagIsPrivate in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17987, 16), 558}, // 662 FlagIsProtected in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18017, 13), 560}, // 663 FlagIsPublic in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18170, 20), 570}, // 664 FlagLValueReference in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18114, 18), 567}, // 665 FlagObjectPointer in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18099, 15), 566}, // 666 FlagPrototyped in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18190, 20), 571}, // 667 FlagRValueReference in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18132, 17), 568}, // 668 FlagStaticMember in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(17982, 5), 557}, // 669 None in SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS
  {IR(18347, 9), 577}, // 670 BitPiece in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18379, 7), 581}, // 671 Constu in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18286, 6), 573}, // 672 Deref in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18297, 6), 575}, // 673 Minus in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18292, 5), 574}, // 674 Plus in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18336, 11), 576}, // 675 PlusUconst in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18368, 11), 580}, // 676 StackValue in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18356, 5), 578}, // 677 Swap in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18361, 7), 579}, // 678 Xderef in SPV_OPERAND_TYPE_DEBUG_OPERATION
  {IR(18395, 10), 582}, // 679 ConstType in SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER
  {IR(18418, 13), 584}, // 680 RestrictType in SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER
  {IR(18405, 13), 583}, // 681 VolatileType in SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER
  {IR(22048, 16), 706}, // 682 AliasScopeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19507, 8), 604}, // 683 Aliased in SPV_OPERAND_TYPE_DECORATION
  {IR(20668, 15), 660}, // 684 AliasedPointer in SPV_OPERAND_TYPE_DECORATION
  {IR(20683, 18), 660}, // 685 AliasedPointerEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(19985, 10), 628}, // 686 Alignment in SPV_OPERAND_TYPE_DECORATION
  {IR(20029, 12), 630}, // 687 AlignmentId in SPV_OPERAND_TYPE_DECORATION
  {IR(19358, 12), 591}, // 688 ArrayStride in SPV_OPERAND_TYPE_DECORATION
  {IR(20409, 17), 647}, // 689 ArrayStrideIdEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(21598, 15), 694}, // 690 BankBitsALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21613, 14), 694}, // 691 BankBitsINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20777, 7), 664}, // 692 BankNV in SPV_OPERAND_TYPE_DECORATION
  {IR(21311, 16), 687}, // 693 BankwidthALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21327, 15), 687}, // 694 BankwidthINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19662, 8), 617}, // 695 Binding in SPV_OPERAND_TYPE_DECORATION
  {IR(20802, 16), 666}, // 696 BindlessImageNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20784, 18), 665}, // 697 BindlessSamplerNV in SPV_OPERAND_TYPE_DECORATION
  {IR(19322, 6), 587}, // 698 Block in SPV_OPERAND_TYPE_DECORATION
  {IR(20169, 22), 637}, // 699 BlockMatchSamplerQCOM in SPV_OPERAND_TYPE_DECORATION
  {IR(20147, 22), 636}, // 700 BlockMatchTextureQCOM in SPV_OPERAND_TYPE_DECORATION
  {IR(20833, 13), 668}, // 701 BoundImageNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20818, 15), 667}, // 702 BoundSamplerNV in SPV_OPERAND_TYPE_DECORATION
  {IR(19328, 12), 588}, // 703 BufferBlock in SPV_OPERAND_TYPE_DECORATION
  {IR(22208, 21), 711}, // 704 BufferLocationALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22229, 20), 711}, // 705 BufferLocationINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19439, 8), 596}, // 706 BuiltIn in SPV_OPERAND_TYPE_DECORATION
  {IR(21767, 20), 699}, // 707 BurstCoalesceALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21787, 19), 699}, // 708 BurstCoalesceINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19405, 8), 595}, // 709 CPacked in SPV_OPERAND_TYPE_DECORATION
  {IR(23455, 22), 734}, // 710 CacheControlLoadINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(23514, 23), 735}, // 711 CacheControlStoreINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21806, 16), 700}, // 712 CacheSizeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21822, 15), 700}, // 713 CacheSizeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19472, 9), 600}, // 714 Centroid in SPV_OPERAND_TYPE_DECORATION
  {IR(20916, 13), 672}, // 715 ClobberINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19533, 9), 607}, // 716 Coherent in SPV_OPERAND_TYPE_DECORATION
  {IR(19349, 9), 590}, // 717 ColMajor in SPV_OPERAND_TYPE_DECORATION
  {IR(19646, 10), 615}, // 718 Component in SPV_OPERAND_TYPE_DECORATION
  {IR(23402, 17), 733}, // 719 ConditionalINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22631, 28), 721}, // 720 ConduitKernelArgumentALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22659, 27), 721}, // 721 ConduitKernelArgumentINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19524, 9), 606}, // 722 Constant in SPV_OPERAND_TYPE_DECORATION
  {IR(20846, 30), 669}, // 723 CooperativeMatrixTransposeEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(21062, 14), 679}, // 724 CounterBuffer in SPV_OPERAND_TYPE_DECORATION
  {IR(19670, 14), 618}, // 725 DescriptorSet in SPV_OPERAND_TYPE_DECORATION
  {IR(21837, 29), 701}, // 726 DontStaticallyCoalesceALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21866, 28), 701}, // 727 DontStaticallyCoalesceINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21420, 17), 690}, // 728 DoublepumpALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21437, 16), 690}, // 729 DoublepumpINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20191, 18), 638}, // 730 ExplicitInterpAMD in SPV_OPERAND_TYPE_DECORATION
  {IR(19855, 15), 624}, // 731 FPFastMathMode in SPV_OPERAND_TYPE_DECORATION
  {IR(22493, 26), 718}, // 732 FPMaxErrorDecorationINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19805, 15), 623}, // 733 FPRoundingMode in SPV_OPERAND_TYPE_DECORATION
  {IR(19461, 5), 598}, // 734 Flat in SPV_OPERAND_TYPE_DECORATION
  {IR(21627, 21), 695}, // 735 ForcePow2DepthALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21648, 20), 695}, // 736 ForcePow2DepthINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19757, 14), 622}, // 737 FuncParamAttr in SPV_OPERAND_TYPE_DECORATION
  {IR(20973, 21), 675}, // 738 FuncParamIOKindINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21204, 24), 683}, // 739 FunctionDenormModeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22322, 31), 713}, // 740 FunctionFloatingPointModeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21147, 26), 682}, // 741 FunctionRoundingModeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21958, 26), 704}, // 742 FuseLoopsInFunctionALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21984, 25), 704}, // 743 FuseLoopsInFunctionINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19394, 11), 594}, // 744 GLSLPacked in SPV_OPERAND_TYPE_DECORATION
  {IR(19383, 11), 593}, // 745 GLSLShared in SPV_OPERAND_TYPE_DECORATION
  {IR(21036, 26), 678}, // 746 GlobalVariableOffsetINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20746, 31), 663}, // 747 HitObjectShaderRecordBufferEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(20716, 30), 662}, // 748 HitObjectShaderRecordBufferNV in SPV_OPERAND_TYPE_DECORATION
  {IR(21076, 24), 679}, // 749 HlslCounterBufferGOOGLE in SPV_OPERAND_TYPE_DECORATION
  {IR(21113, 19), 680}, // 750 HlslSemanticGOOGLE in SPV_OPERAND_TYPE_DECORATION
  {IR(23253, 16), 730}, // 751 HostAccessINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22249, 20), 712}, // 752 IOPipeStorageALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22269, 19), 712}, // 753 IOPipeStorageINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(23345, 29), 732}, // 754 ImplementInRegisterMapALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(23374, 28), 732}, // 755 ImplementInRegisterMapINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19656, 6), 616}, // 756 Index in SPV_OPERAND_TYPE_DECORATION
  {IR(23316, 15), 731}, // 757 InitModeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(23331, 14), 731}, // 758 InitModeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22077, 25), 708}, // 759 InitiationIntervalALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22102, 24), 708}, // 760 InitiationIntervalINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19964, 21), 627}, // 761 InputAttachmentIndex in SPV_OPERAND_TYPE_DECORATION
  {IR(17834, 17), 736}, // 762 IntrinsicSAMSUNG in SPV_OPERAND_TYPE_DECORATION
  {IR(19488, 10), 602}, // 763 Invariant in SPV_OPERAND_TYPE_DECORATION
  {IR(22570, 31), 720}, // 764 LatencyControlConstraintALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22601, 30), 720}, // 765 LatencyControlConstraintINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22519, 26), 719}, // 766 LatencyControlLabelALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22545, 25), 719}, // 767 LatencyControlLabelINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19932, 18), 625}, // 768 LinkageAttributes in SPV_OPERAND_TYPE_DECORATION
  {IR(19637, 9), 614}, // 769 Location in SPV_OPERAND_TYPE_DECORATION
  {IR(22749, 34), 723}, // 770 MMHostInterfaceAddressWidthALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22783, 33), 723}, // 771 MMHostInterfaceAddressWidthINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22816, 31), 724}, // 772 MMHostInterfaceDataWidthALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22847, 30), 724}, // 773 MMHostInterfaceDataWidthINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22877, 29), 725}, // 774 MMHostInterfaceLatencyALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22906, 28), 725}, // 775 MMHostInterfaceLatencyINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(23037, 30), 727}, // 776 MMHostInterfaceMaxBurstALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(23067, 29), 727}, // 777 MMHostInterfaceMaxBurstINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22968, 35), 726}, // 778 MMHostInterfaceReadWriteModeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(23003, 34), 726}, // 779 MMHostInterfaceReadWriteModeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(23096, 33), 728}, // 780 MMHostInterfaceWaitRequestALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(23129, 32), 728}, // 781 MMHostInterfaceWaitRequestINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22009, 20), 705}, // 782 MathOpDSPModeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22029, 19), 705}, // 783 MathOpDSPModeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19370, 13), 592}, // 784 MatrixStride in SPV_OPERAND_TYPE_DECORATION
  {IR(19995, 14), 629}, // 785 MaxByteOffset in SPV_OPERAND_TYPE_DECORATION
  {IR(20041, 16), 631}, // 786 MaxByteOffsetId in SPV_OPERAND_TYPE_DECORATION
  {IR(22126, 21), 709}, // 787 MaxConcurrencyALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22147, 20), 709}, // 788 MaxConcurrencyINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21342, 23), 688}, // 789 MaxPrivateCopiesALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21365, 22), 688}, // 790 MaxPrivateCopiesINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21453, 20), 691}, // 791 MaxReplicatesALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21473, 19), 691}, // 792 MaxReplicatesINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22413, 18), 716}, // 793 MediaBlockIOINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20701, 15), 661}, // 794 MemberOffsetNV in SPV_OPERAND_TYPE_DECORATION
  {IR(21257, 13), 685}, // 795 MemoryALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21270, 12), 685}, // 796 MemoryINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21533, 12), 693}, // 797 MergeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21545, 11), 693}, // 798 MergeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22064, 13), 707}, // 799 NoAliasINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19950, 14), 626}, // 800 NoContraction in SPV_OPERAND_TYPE_DECORATION
  {IR(19447, 14), 597}, // 801 NoPerspective in SPV_OPERAND_TYPE_DECORATION
  {IR(20101, 13), 633}, // 802 NoSignedWrap in SPV_OPERAND_TYPE_DECORATION
  {IR(20114, 15), 634}, // 803 NoUnsignedWrap in SPV_OPERAND_TYPE_DECORATION
  {IR(20241, 20), 640}, // 804 NodeMaxPayloadsAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(20209, 32), 639}, // 805 NodeSharesPayloadLimitsWithAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(19554, 12), 609}, // 806 NonReadable in SPV_OPERAND_TYPE_DECORATION
  {IR(20608, 11), 658}, // 807 NonUniform in SPV_OPERAND_TYPE_DECORATION
  {IR(20619, 14), 658}, // 808 NonUniformEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(19542, 12), 608}, // 809 NonWritable in SPV_OPERAND_TYPE_DECORATION
  {IR(21282, 15), 686}, // 810 NumbanksALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21297, 14), 686}, // 811 NumbanksINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19684, 7), 619}, // 812 Offset in SPV_OPERAND_TYPE_DECORATION
  {IR(20426, 12), 648}, // 813 OffsetIdEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(20452, 19), 650}, // 814 OverrideCoverageNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20471, 14), 651}, // 815 PassthroughNV in SPV_OPERAND_TYPE_DECORATION
  {IR(19466, 6), 599}, // 816 Patch in SPV_OPERAND_TYPE_DECORATION
  {IR(20381, 28), 646}, // 817 PayloadDispatchIndirectAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(20356, 25), 645}, // 818 PayloadNodeArraySizeAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(20304, 25), 643}, // 819 PayloadNodeBaseIndexAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(20284, 20), 642}, // 820 PayloadNodeNameAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(20329, 27), 644}, // 821 PayloadNodeSparseArrayAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(20532, 16), 654}, // 822 PerPrimitiveEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(20548, 15), 654}, // 823 PerPrimitiveNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20573, 10), 656}, // 824 PerTaskNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20583, 13), 657}, // 825 PerVertexKHR in SPV_OPERAND_TYPE_DECORATION
  {IR(20596, 12), 657}, // 826 PerVertexNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20563, 10), 655}, // 827 PerViewNV in SPV_OPERAND_TYPE_DECORATION
  {IR(22167, 21), 710}, // 828 PipelineEnableALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22188, 20), 710}, // 829 PipelineEnableINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21894, 15), 702}, // 830 PrefetchALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21909, 14), 702}, // 831 PrefetchINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20890, 26), 671}, // 832 ReferencedIndirectlyINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21228, 15), 684}, // 833 RegisterALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21243, 14), 684}, // 834 RegisterINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22686, 32), 722}, // 835 RegisterMapKernelArgumentALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22718, 31), 722}, // 836 RegisterMapKernelArgumentINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19298, 17), 585}, // 837 RelaxedPrecision in SPV_OPERAND_TYPE_DECORATION
  {IR(19498, 9), 603}, // 838 Restrict in SPV_OPERAND_TYPE_DECORATION
  {IR(20633, 16), 659}, // 839 RestrictPointer in SPV_OPERAND_TYPE_DECORATION
  {IR(20649, 19), 659}, // 840 RestrictPointerEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(19340, 9), 589}, // 841 RowMajor in SPV_OPERAND_TYPE_DECORATION
  {IR(20876, 14), 670}, // 842 SIMTCallINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19481, 7), 601}, // 843 Sample in SPV_OPERAND_TYPE_DECORATION
  {IR(19610, 20), 612}, // 844 SaturatedConversion in SPV_OPERAND_TYPE_DECORATION
  {IR(20057, 44), 632}, // 845 SaturatedToLargestFloat8NormalConversionEXT in SPV_OPERAND_TYPE_DECORATION
  {IR(20504, 28), 653}, // 846 SecondaryViewportRelativeNV in SPV_OPERAND_TYPE_DECORATION
  {IR(20929, 17), 673}, // 847 SideEffectsINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21492, 21), 692}, // 848 SimpleDualPortALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21513, 20), 692}, // 849 SimpleDualPortINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22353, 25), 714}, // 850 SingleElementVectorINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21387, 17), 689}, // 851 SinglepumpALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21404, 16), 689}, // 852 SinglepumpINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19315, 7), 586}, // 853 SpecId in SPV_OPERAND_TYPE_DECORATION
  {IR(23161, 27), 729}, // 854 StableKernelArgumentALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(23188, 26), 729}, // 855 StableKernelArgumentINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21021, 15), 677}, // 856 StackCallINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(21923, 18), 703}, // 857 StallEnableALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21941, 17), 703}, // 858 StallEnableINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(22431, 16), 717}, // 859 StallFreeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(22447, 15), 717}, // 860 StallFreeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19630, 7), 613}, // 861 Stream in SPV_OPERAND_TYPE_DECORATION
  {IR(21668, 17), 696}, // 862 StridesizeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21685, 16), 696}, // 863 StridesizeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20261, 23), 641}, // 864 TrackFinishWritingAMDX in SPV_OPERAND_TYPE_DECORATION
  {IR(21730, 19), 698}, // 865 TrueDualPortALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21749, 18), 698}, // 866 TrueDualPortINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20438, 14), 649}, // 867 UTFEncodedKHR in SPV_OPERAND_TYPE_DECORATION
  {IR(19566, 8), 610}, // 868 Uniform in SPV_OPERAND_TYPE_DECORATION
  {IR(19600, 10), 611}, // 869 UniformId in SPV_OPERAND_TYPE_DECORATION
  {IR(21100, 13), 680}, // 870 UserSemantic in SPV_OPERAND_TYPE_DECORATION
  {IR(21132, 15), 681}, // 871 UserTypeGOOGLE in SPV_OPERAND_TYPE_DECORATION
  {IR(22378, 35), 715}, // 872 VectorComputeCallableFunctionINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20994, 27), 676}, // 873 VectorComputeFunctionINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20946, 27), 674}, // 874 VectorComputeVariableINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(20485, 19), 652}, // 875 ViewportRelativeNV in SPV_OPERAND_TYPE_DECORATION
  {IR(19515, 9), 605}, // 876 Volatile in SPV_OPERAND_TYPE_DECORATION
  {IR(20129, 18), 635}, // 877 WeightTextureQCOM in SPV_OPERAND_TYPE_DECORATION
  {IR(21701, 15), 697}, // 878 WordsizeALTERA in SPV_OPERAND_TYPE_DECORATION
  {IR(21716, 14), 697}, // 879 WordsizeINTEL in SPV_OPERAND_TYPE_DECORATION
  {IR(19691, 10), 620}, // 880 XfbBuffer in SPV_OPERAND_TYPE_DECORATION
  {IR(19701, 10), 621}, // 881 XfbStride in SPV_OPERAND_TYPE_DECORATION
  {IR(23537, 3), 737}, // 882 1D in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23540, 3), 738}, // 883 2D in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23543, 3), 739}, // 884 3D in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23556, 7), 742}, // 885 Buffer in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23546, 5), 740}, // 886 Cube in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23551, 5), 741}, // 887 Rect in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23563, 12), 743}, // 888 SubpassData in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(23575, 17), 744}, // 889 TileImageDataEXT in SPV_OPERAND_TYPE_DIMENSIONALITY
  {IR(24735, 20), 814}, // 890 ArithmeticPoisonKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24429, 15), 799}, // 891 CoalescingAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24018, 15), 775}, // 892 ContractionOff in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(11627, 18), 789}, // 893 DenormFlushToZero in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(11612, 15), 788}, // 894 DenormPreserve in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23788, 13), 758}, // 895 DepthGreater in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23801, 10), 759}, // 896 DepthLess in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23773, 15), 757}, // 897 DepthReplacing in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23811, 15), 760}, // 898 DepthUnchanged in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24870, 25), 818}, // 899 DerivativeGroupLinearKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24895, 24), 818}, // 900 DerivativeGroupLinearNV in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24823, 24), 817}, // 901 DerivativeGroupQuadsKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24847, 23), 817}, // 902 DerivativeGroupQuadsNV in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24377, 29), 797}, // 903 EarlyAndLateFragmentTestsAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25126, 29), 827}, // 904 EarlyAndLateFragmentTestsEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23740, 19), 754}, // 905 EarlyFragmentTests in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25409, 18), 839}, // 906 FPFastMathDefault in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24045, 10), 777}, // 907 Finalizer in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25224, 26), 831}, // 908 FloatingPointModeALTINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25250, 27), 832}, // 909 FloatingPointModeIEEEINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24033, 12), 776}, // 910 Initializer in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23862, 11), 764}, // 911 InputLines in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23873, 20), 765}, // 912 InputLinesAdjacency in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23850, 12), 763}, // 913 InputPoints in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23903, 24), 767}, // 914 InputTrianglesAdjacency in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23592, 12), 745}, // 915 Invocations in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24444, 15), 800}, // 916 IsApiEntryAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23933, 9), 769}, // 917 Isolines in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23826, 10), 761}, // 918 LocalSize in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23836, 14), 762}, // 919 LocalSizeHint in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24113, 16), 782}, // 920 LocalSizeHintId in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24101, 12), 781}, // 921 LocalSizeId in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24459, 21), 801}, // 922 MaxNodeRecursionAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24504, 21), 804}, // 923 MaxNumWorkgroupsAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25299, 16), 834}, // 924 MaxWorkDimINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25277, 22), 833}, // 925 MaxWorkgroupSizeINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25385, 24), 838}, // 926 MaximallyReconvergesKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25521, 22), 844}, // 927 MaximumRegistersINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25543, 24), 845}, // 928 MaximumRegistersIdINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25498, 23), 843}, // 929 NamedBarrierCountINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25618, 27), 846}, // 930 NamedMaximumRegistersINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25315, 20), 835}, // 931 NoGlobalOffsetINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24129, 34), 783}, // 932 NonCoherentColorAttachmentReadEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24163, 34), 784}, // 933 NonCoherentDepthAttachmentReadEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24197, 36), 785}, // 934 NonCoherentStencilAttachmentReadEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24281, 34), 793}, // 935 NonCoherentTileAttachmentReadQCOM in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25335, 22), 836}, // 936 NumSIMDWorkitemsINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25427, 21), 840}, // 937 OpacityMicromapIdKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23724, 16), 753}, // 938 OriginLowerLeft in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23708, 16), 752}, // 939 OriginUpperLeft in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23970, 16), 772}, // 940 OutputLineStrip in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24755, 15), 815}, // 941 OutputLinesEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24770, 14), 815}, // 942 OutputLinesNV in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23957, 13), 771}, // 943 OutputPoints in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24784, 20), 816}, // 944 OutputPrimitivesEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24804, 19), 816}, // 945 OutputPrimitivesNV in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23986, 20), 773}, // 946 OutputTriangleStrip in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24919, 19), 819}, // 947 OutputTrianglesEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24938, 18), 819}, // 948 OutputTrianglesNV in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23942, 15), 770}, // 949 OutputVertices in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23689, 19), 751}, // 950 PixelCenterInteger in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24956, 25), 820}, // 951 PixelInterlockOrderedEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24981, 27), 821}, // 952 PixelInterlockUnorderedEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23759, 10), 755}, // 953 PointMode in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24263, 18), 787}, // 954 PostDepthCoverage in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24676, 19), 811}, // 955 QuadDerivativesKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23927, 6), 768}, // 956 Quads in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25472, 26), 842}, // 957 RegisterMapInterfaceINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24695, 20), 812}, // 958 RequireFullQuadsKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(11670, 16), 791}, // 959 RoundingModeRTE in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25203, 21), 830}, // 960 RoundingModeRTNINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25182, 21), 829}, // 961 RoundingModeRTPINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(11686, 16), 792}, // 962 RoundingModeRTZ in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25008, 26), 822}, // 963 SampleInterlockOrderedEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25034, 28), 823}, // 964 SampleInterlockUnorderedEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25357, 28), 837}, // 965 SchedulerTargetFmaxMhzINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(14183, 23), 826}, // 966 Shader64BitIndexingEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(8044, 16), 803}, // 967 ShaderIndexAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25062, 31), 824}, // 968 ShadingRateInterlockOrderedEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25093, 33), 825}, // 969 ShadingRateInterlockUnorderedEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25155, 27), 828}, // 970 SharedLocalMemorySizeINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24715, 20), 813}, // 971 SharesInputWithAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(11645, 25), 790}, // 972 SignedZeroInfNanPreserve in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23604, 13), 746}, // 973 SpacingEqual in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23617, 22), 747}, // 974 SpacingFractionalEven in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23639, 21), 748}, // 975 SpacingFractionalOdd in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24480, 24), 802}, // 976 StaticNumWorkgroupsAMDX in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24629, 25), 809}, // 977 StencilRefGreaterBackAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24553, 26), 806}, // 978 StencilRefGreaterFrontAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24654, 22), 810}, // 979 StencilRefLessBackAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24579, 23), 807}, // 980 StencilRefLessFrontAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24406, 23), 798}, // 981 StencilRefReplacingEXT in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24602, 27), 808}, // 982 StencilRefUnchangedBackAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24525, 28), 805}, // 983 StencilRefUnchangedFrontAMD in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25448, 24), 841}, // 984 StreamingInterfaceINTEL in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(7151, 13), 778}, // 985 SubgroupSize in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24356, 21), 796}, // 986 SubgroupSizeFullQCOM in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24335, 21), 795}, // 987 SubgroupSizeHalfQCOM in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24233, 30), 786}, // 988 SubgroupUniformControlFlowKHR in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24055, 22), 779}, // 989 SubgroupsPerWorkgroup in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24077, 24), 780}, // 990 SubgroupsPerWorkgroupId in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24315, 20), 794}, // 991 TileShadingRateQCOM in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23893, 10), 766}, // 992 Triangles in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(24006, 12), 774}, // 993 VecTypeHint in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23674, 15), 750}, // 994 VertexOrderCcw in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23660, 14), 749}, // 995 VertexOrderCw in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(23769, 4), 756}, // 996 Xfb in SPV_OPERAND_TYPE_EXECUTION_MODE
  {IR(25783, 10), 858}, // 997 AnyHitKHR in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25793, 9), 858}, // 998 AnyHitNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25844, 12), 861}, // 999 CallableKHR in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25856, 11), 861}, // 1000 CallableNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25802, 14), 859}, // 1001 ClosestHitKHR in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25816, 13), 859}, // 1002 ClosestHitNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(18386, 9), 851}, // 1003 Fragment in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25695, 10), 852}, // 1004 GLCompute in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(6632, 9), 850}, // 1005 Geometry in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25752, 16), 857}, // 1006 IntersectionKHR in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25768, 15), 857}, // 1007 IntersectionNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(6323, 7), 853}, // 1008 Kernel in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25875, 8), 863}, // 1009 MeshEXT in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25712, 7), 855}, // 1010 MeshNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25829, 8), 860}, // 1011 MissKHR in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25837, 7), 860}, // 1012 MissNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25719, 17), 856}, // 1013 RayGenerationKHR in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25736, 16), 856}, // 1014 RayGenerationNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25867, 8), 862}, // 1015 TaskEXT in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25705, 7), 854}, // 1016 TaskNV in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25652, 20), 848}, // 1017 TessellationControl in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25672, 23), 849}, // 1018 TessellationEvaluation in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25645, 7), 847}, // 1019 Vertex in SPV_OPERAND_TYPE_EXECUTION_MODEL
  {IR(25892, 12), 865}, // 1020 FlushToZero in SPV_OPERAND_TYPE_FPDENORM_MODE
  {IR(25883, 9), 864}, // 1021 Preserve in SPV_OPERAND_TYPE_FPDENORM_MODE
  {IR(25904, 12), 866}, // 1022 BFloat16KHR in SPV_OPERAND_TYPE_FPENCODING
  {IR(25972, 14), 871}, // 1023 Float4E2M1EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(25944, 14), 869}, // 1024 Float6E2M3EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(25958, 14), 870}, // 1025 Float6E3M2EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(25916, 14), 867}, // 1026 Float8E4M3EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(25930, 14), 868}, // 1027 Float8E5M2EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(11107, 22), 872}, // 1028 Float8UnsignedE8M0EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(11129, 10), 873}, // 1029 MXInt8EXT in SPV_OPERAND_TYPE_FPENCODING
  {IR(25991, 4), 875}, // 1030 ALT in SPV_OPERAND_TYPE_FPOPERATION_MODE
  {IR(25986, 5), 874}, // 1031 IEEE in SPV_OPERAND_TYPE_FPOPERATION_MODE
  {IR(26029, 14), 882}, // 1032 AllowContract in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(26043, 23), 882}, // 1033 AllowContractFastINTEL in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(26066, 13), 883}, // 1034 AllowReassoc in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(26079, 18), 883}, // 1035 AllowReassocINTEL in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(26013, 11), 880}, // 1036 AllowRecip in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(26097, 15), 884}, // 1037 AllowTransform in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(26024, 5), 881}, // 1038 Fast in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(26009, 4), 879}, // 1039 NSZ in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(17982, 5), 876}, // 1040 None in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(26002, 7), 878}, // 1041 NotInf in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(25995, 7), 877}, // 1042 NotNaN in SPV_OPERAND_TYPE_FP_FAST_MATH_MODE
  {IR(26112, 4), 885}, // 1043 RTE in SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {IR(26124, 4), 888}, // 1044 RTN in SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {IR(26120, 4), 887}, // 1045 RTP in SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {IR(26116, 4), 886}, // 1046 RTZ in SPV_OPERAND_TYPE_FP_ROUNDING_MODE
  {IR(26160, 18), 891}, // 1047 Horizontal2Pixels in SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {IR(26178, 18), 892}, // 1048 Horizontal4Pixels in SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {IR(26128, 16), 889}, // 1049 Vertical2Pixels in SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {IR(26144, 16), 890}, // 1050 Vertical4Pixels in SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE
  {IR(26219, 6), 897}, // 1051 Const in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(26203, 11), 895}, // 1052 DontInline in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(26196, 7), 894}, // 1053 Inline in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(17982, 5), 893}, // 1054 None in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(16477, 11), 898}, // 1055 OptNoneEXT in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(16488, 13), 898}, // 1056 OptNoneINTEL in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(26214, 5), 896}, // 1057 Pure in SPV_OPERAND_TYPE_FUNCTION_CONTROL
  {IR(26235, 6), 901}, // 1058 ByVal in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(26246, 8), 903}, // 1059 NoAlias in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(26254, 10), 904}, // 1060 NoCapture in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(26272, 12), 906}, // 1061 NoReadWrite in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(26264, 8), 905}, // 1062 NoWrite in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(26284, 21), 907}, // 1063 RuntimeAlignedALTERA in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(26305, 20), 907}, // 1064 RuntimeAlignedINTEL in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(26230, 5), 900}, // 1065 Sext in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(26241, 5), 902}, // 1066 Sret in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(26225, 5), 899}, // 1067 Zext in SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE
  {IR(26325, 14), 908}, // 1068 Gather4x1QCOM in SPV_OPERAND_TYPE_GATHER_MODES
  {IR(26339, 12), 909}, // 1069 GatherDQCOM in SPV_OPERAND_TYPE_GATHER_MODES
  {IR(26351, 13), 910}, // 1070 GatherH2QCOM in SPV_OPERAND_TYPE_GATHER_MODES
  {IR(26364, 13), 911}, // 1071 GatherV2QCOM in SPV_OPERAND_TYPE_GATHER_MODES
  {IR(26412, 16), 915}, // 1072 ClusteredReduce in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26398, 14), 914}, // 1073 ExclusiveScan in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26384, 14), 913}, // 1074 InclusiveScan in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26524, 28), 918}, // 1075 PartitionedExclusiveScanEXT in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26552, 27), 918}, // 1076 PartitionedExclusiveScanNV in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26469, 28), 917}, // 1077 PartitionedInclusiveScanEXT in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26497, 27), 917}, // 1078 PartitionedInclusiveScanNV in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26428, 21), 916}, // 1079 PartitionedReduceEXT in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26449, 20), 916}, // 1080 PartitionedReduceNV in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26377, 7), 912}, // 1081 Reduce in SPV_OPERAND_TYPE_GROUP_OPERATION
  {IR(26579, 10), 919}, // 1082 NoneINTEL in SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {IR(26589, 10), 920}, // 1083 ReadINTEL in SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {IR(26610, 15), 922}, // 1084 ReadWriteINTEL in SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {IR(26599, 11), 921}, // 1085 WriteINTEL in SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER
  {IR(26625, 5), 924}, // 1086 Bias in SPV_OPERAND_TYPE_IMAGE
  {IR(26639, 12), 927}, // 1087 ConstOffset in SPV_OPERAND_TYPE_IMAGE
  {IR(26651, 13), 929}, // 1088 ConstOffsets in SPV_OPERAND_TYPE_IMAGE
  {IR(26634, 5), 926}, // 1089 Grad in SPV_OPERAND_TYPE_IMAGE
  {IR(26630, 4), 925}, // 1090 Lod in SPV_OPERAND_TYPE_IMAGE
  {IR(26664, 19), 932}, // 1091 MakeTexelAvailable in SPV_OPERAND_TYPE_IMAGE
  {IR(26683, 22), 932}, // 1092 MakeTexelAvailableKHR in SPV_OPERAND_TYPE_IMAGE
  {IR(26705, 17), 933}, // 1093 MakeTexelVisible in SPV_OPERAND_TYPE_IMAGE
  {IR(26722, 20), 933}, // 1094 MakeTexelVisibleKHR in SPV_OPERAND_TYPE_IMAGE
  {IR(10375, 7), 931}, // 1095 MinLod in SPV_OPERAND_TYPE_IMAGE
  {IR(26742, 16), 934}, // 1096 NonPrivateTexel in SPV_OPERAND_TYPE_IMAGE
  {IR(26758, 19), 934}, // 1097 NonPrivateTexelKHR in SPV_OPERAND_TYPE_IMAGE
  {IR(17982, 5), 923}, // 1098 None in SPV_OPERAND_TYPE_IMAGE
  {IR(26830, 12), 938}, // 1099 Nontemporal in SPV_OPERAND_TYPE_IMAGE
  {IR(19684, 7), 928}, // 1100 Offset in SPV_OPERAND_TYPE_IMAGE
  {IR(26842, 8), 939}, // 1101 Offsets in SPV_OPERAND_TYPE_IMAGE
  {IR(19481, 7), 930}, // 1102 Sample in SPV_OPERAND_TYPE_IMAGE
  {IR(26808, 11), 936}, // 1103 SignExtend in SPV_OPERAND_TYPE_IMAGE
  {IR(26777, 14), 935}, // 1104 VolatileTexel in SPV_OPERAND_TYPE_IMAGE
  {IR(26791, 17), 935}, // 1105 VolatileTexelKHR in SPV_OPERAND_TYPE_IMAGE
  {IR(26819, 11), 937}, // 1106 ZeroExtend in SPV_OPERAND_TYPE_IMAGE
  {IR(17879, 6), 954}, // 1107 Float in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(27011, 10), 953}, // 1108 HalfFloat in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26946, 12), 948}, // 1109 SignedInt16 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26958, 12), 949}, // 1110 SignedInt32 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26935, 11), 947}, // 1111 SignedInt8 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26860, 11), 941}, // 1112 SnormInt16 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26850, 10), 940}, // 1113 SnormInt8 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26920, 15), 946}, // 1114 UnormInt101010 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(27032, 17), 956}, // 1115 UnormInt101010_2 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(27049, 16), 957}, // 1116 UnormInt10X6EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(27182, 16), 964}, // 1117 UnormInt12X4EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(27198, 16), 965}, // 1118 UnormInt14X2EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26881, 11), 943}, // 1119 UnormInt16 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(27021, 11), 955}, // 1120 UnormInt24 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(27105, 20), 960}, // 1121 UnormInt2_101010EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26871, 10), 942}, // 1122 UnormInt8 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26906, 14), 945}, // 1123 UnormShort555 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26892, 14), 944}, // 1124 UnormShort565 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(27125, 19), 961}, // 1125 UnsignedInt10X6EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(27144, 19), 962}, // 1126 UnsignedInt12X4EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(27163, 19), 963}, // 1127 UnsignedInt14X2EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26983, 14), 951}, // 1128 UnsignedInt16 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26997, 14), 952}, // 1129 UnsignedInt32 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(26970, 13), 950}, // 1130 UnsignedInt8 in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(27065, 20), 958}, // 1131 UnsignedIntRaw10EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(27085, 20), 959}, // 1132 UnsignedIntRaw12EXT in SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE
  {IR(27216, 2), 967}, // 1133 A in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27317, 5), 985}, // 1134 ABGR in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27238, 5), 973}, // 1135 ARGB in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27233, 5), 972}, // 1136 BGRA in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27275, 6), 979}, // 1137 Depth in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27281, 13), 980}, // 1138 DepthStencil in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27243, 10), 974}, // 1139 Intensity in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27253, 10), 975}, // 1140 Luminance in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27214, 2), 966}, // 1141 R in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27221, 3), 969}, // 1142 RA in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27218, 3), 968}, // 1143 RG in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27224, 4), 970}, // 1144 RGB in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27228, 5), 971}, // 1145 RGBA in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27270, 5), 978}, // 1146 RGBx in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27266, 4), 977}, // 1147 RGx in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27263, 3), 976}, // 1148 Rx in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27311, 6), 984}, // 1149 sBGRA in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27294, 5), 981}, // 1150 sRGB in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27305, 6), 983}, // 1151 sRGBA in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27299, 6), 982}, // 1152 sRGBx in SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER
  {IR(27322, 28), 986}, // 1153 InitOnDeviceReprogramALTERA in SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER
  {IR(27350, 27), 986}, // 1154 InitOnDeviceReprogramINTEL in SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER
  {IR(27377, 24), 987}, // 1155 InitOnDeviceResetALTERA in SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER
  {IR(27401, 23), 987}, // 1156 InitOnDeviceResetINTEL in SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER
  {IR(27424, 7), 988}, // 1157 NoWait in SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS
  {IR(27431, 11), 989}, // 1158 WaitKernel in SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS
  {IR(27442, 14), 990}, // 1159 WaitWorkGroup in SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS
  {IR(27456, 12), 992}, // 1160 CmdExecTime in SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO
  {IR(17982, 5), 991}, // 1161 None in SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO
  {IR(27468, 13), 994}, // 1162 MayUsePrintf in SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS
  {IR(17982, 5), 993}, // 1163 None in SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS
  {IR(27481, 7), 995}, // 1164 Export in SPV_OPERAND_TYPE_LINKAGE_TYPE
  {IR(27488, 7), 996}, // 1165 Import in SPV_OPERAND_TYPE_LINKAGE_TYPE
  {IR(27495, 12), 997}, // 1166 LinkOnceODR in SPV_OPERAND_TYPE_LINKAGE_TYPE
  {IR(27507, 8), 998}, // 1167 WeakAMD in SPV_OPERAND_TYPE_LINKAGE_TYPE
  {IR(27529, 12), 1000}, // 1168 CachedINTEL in SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {IR(27581, 17), 1003}, // 1169 ConstCachedINTEL in SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {IR(27556, 25), 1002}, // 1170 InvalidateAfterReadINTEL in SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {IR(27541, 15), 1001}, // 1171 StreamingINTEL in SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {IR(27515, 14), 999}, // 1172 UncachedINTEL in SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL
  {IR(27721, 22), 1016}, // 1173 DependencyArrayALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27743, 21), 1016}, // 1174 DependencyArrayINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27616, 19), 1007}, // 1175 DependencyInfinite in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27635, 17), 1008}, // 1176 DependencyLength in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27605, 11), 1006}, // 1177 DontUnroll in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(22077, 25), 1014}, // 1178 InitiationIntervalALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(22102, 24), 1014}, // 1179 InitiationIntervalINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27680, 18), 1011}, // 1180 IterationMultiple in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27764, 19), 1018}, // 1181 LoopCoalesceALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27783, 18), 1018}, // 1182 LoopCoalesceINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27926, 16), 1022}, // 1183 LoopCountALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27942, 15), 1022}, // 1184 LoopCountINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(22126, 21), 1015}, // 1185 MaxConcurrencyALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(22147, 20), 1015}, // 1186 MaxConcurrencyINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27801, 22), 1019}, // 1187 MaxInterleavingALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27823, 21), 1019}, // 1188 MaxInterleavingINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27666, 14), 1010}, // 1189 MaxIterations in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27957, 27), 1023}, // 1190 MaxReinvocationDelayALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27984, 26), 1023}, // 1191 MaxReinvocationDelayINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27652, 14), 1009}, // 1192 MinIterations in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(11974, 23), 1024}, // 1193 MultipleWaitQueuesQCOM in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27897, 15), 1021}, // 1194 NoFusionALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27912, 14), 1021}, // 1195 NoFusionINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(17982, 5), 1004}, // 1196 None in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27708, 13), 1013}, // 1197 PartialCount in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27698, 10), 1012}, // 1198 PeelCount in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(22167, 21), 1017}, // 1199 PipelineEnableALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(22188, 20), 1017}, // 1200 PipelineEnableINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27844, 27), 1020}, // 1201 SpeculatedIterationsALTERA in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27871, 26), 1020}, // 1202 SpeculatedIterationsINTEL in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(27598, 7), 1005}, // 1203 Unroll in SPV_OPERAND_TYPE_LOOP_CONTROL
  {IR(28293, 27), 1038}, // 1204 MatrixAPackedBFloat16INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28241, 26), 1036}, // 1205 MatrixAPackedFloat16INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28463, 29), 1044}, // 1206 MatrixAPackedFloat4E2M1INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28347, 29), 1040}, // 1207 MatrixAPackedFloat8E4M3INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28405, 29), 1042}, // 1208 MatrixAPackedFloat8E5M2INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28161, 23), 1032}, // 1209 MatrixAPackedInt4INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28115, 23), 1030}, // 1210 MatrixAPackedInt8INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28010, 29), 1026}, // 1211 MatrixASignedComponentsINTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28207, 17), 1034}, // 1212 MatrixATF32INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28320, 27), 1039}, // 1213 MatrixBPackedBFloat16INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28267, 26), 1037}, // 1214 MatrixBPackedFloat16INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28492, 29), 1045}, // 1215 MatrixBPackedFloat4E2M1INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28376, 29), 1041}, // 1216 MatrixBPackedFloat8E4M3INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28434, 29), 1043}, // 1217 MatrixBPackedFloat8E5M2INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28184, 23), 1033}, // 1218 MatrixBPackedInt4INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28138, 23), 1031}, // 1219 MatrixBPackedInt8INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28039, 29), 1027}, // 1220 MatrixBSignedComponentsINTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28224, 17), 1035}, // 1221 MatrixBTF32INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28068, 21), 1028}, // 1222 MatrixCBFloat16INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28089, 26), 1029}, // 1223 MatrixResultBFloat16INTEL in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(17982, 5), 1025}, // 1224 None in SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS
  {IR(28654, 20), 1053}, // 1225 AliasScopeINTELMask in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28521, 8), 1048}, // 1226 Aligned in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28529, 21), 1050}, // 1227 MakePointerAvailable in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28550, 24), 1050}, // 1228 MakePointerAvailableKHR in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28574, 19), 1051}, // 1229 MakePointerVisible in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28593, 22), 1051}, // 1230 MakePointerVisibleKHR in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28674, 17), 1054}, // 1231 NoAliasINTELMask in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28615, 18), 1052}, // 1232 NonPrivatePointer in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28633, 21), 1052}, // 1233 NonPrivatePointerKHR in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(17982, 5), 1046}, // 1234 None in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(26830, 12), 1049}, // 1235 Nontemporal in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(19515, 9), 1047}, // 1236 Volatile in SPV_OPERAND_TYPE_MEMORY_ACCESS
  {IR(28698, 8), 1056}, // 1237 GLSL450 in SPV_OPERAND_TYPE_MEMORY_MODEL
  {IR(28706, 7), 1057}, // 1238 OpenCL in SPV_OPERAND_TYPE_MEMORY_MODEL
  {IR(28691, 7), 1055}, // 1239 Simple in SPV_OPERAND_TYPE_MEMORY_MODEL
  {IR(28713, 7), 1058}, // 1240 Vulkan in SPV_OPERAND_TYPE_MEMORY_MODEL
  {IR(28720, 10), 1058}, // 1241 VulkanKHR in SPV_OPERAND_TYPE_MEMORY_MODEL
  {IR(28738, 8), 1060}, // 1242 Acquire in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28754, 15), 1062}, // 1243 AcquireRelease in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28858, 20), 1068}, // 1244 AtomicCounterMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28837, 21), 1067}, // 1245 CrossWorkgroupMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28878, 12), 1069}, // 1246 ImageMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28919, 14), 1071}, // 1247 MakeAvailable in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28933, 17), 1071}, // 1248 MakeAvailableKHR in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28950, 12), 1072}, // 1249 MakeVisible in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28962, 15), 1072}, // 1250 MakeVisibleKHR in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(17982, 5), 1059}, // 1251 None in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28890, 13), 1070}, // 1252 OutputMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28903, 16), 1070}, // 1253 OutputMemoryKHR in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28730, 8), 1059}, // 1254 Relaxed in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28746, 8), 1061}, // 1255 Release in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28769, 23), 1063}, // 1256 SequentiallyConsistent in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28806, 15), 1065}, // 1257 SubgroupMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28792, 14), 1064}, // 1258 UniformMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(19515, 9), 1073}, // 1259 Volatile in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28821, 16), 1066}, // 1260 WorkgroupMemory in SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID
  {IR(28977, 10), 1074}, // 1261 AutoINTEL in SPV_OPERAND_TYPE_NAMED_MAXIMUM_NUMBER_OF_REGISTERS
  {IR(28992, 4), 1076}, // 1262 SAT in SPV_OPERAND_TYPE_OVERFLOW_MODES
  {IR(29005, 8), 1078}, // 1263 SAT_SYM in SPV_OPERAND_TYPE_OVERFLOW_MODES
  {IR(28996, 9), 1077}, // 1264 SAT_ZERO in SPV_OPERAND_TYPE_OVERFLOW_MODES
  {IR(28987, 5), 1075}, // 1265 WRAP in SPV_OPERAND_TYPE_OVERFLOW_MODES
  {IR(29013, 25), 1079}, // 1266 PackedVectorFormat4x8Bit in SPV_OPERAND_TYPE_PACKED_VECTOR_FORMAT
  {IR(29038, 28), 1079}, // 1267 PackedVectorFormat4x8BitKHR in SPV_OPERAND_TYPE_PACKED_VECTOR_FORMAT
  {IR(29079, 4), 1082}, // 1268 RND in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(29112, 9), 1086}, // 1269 RND_CONV in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(29121, 13), 1087}, // 1270 RND_CONV_ODD in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(29092, 8), 1084}, // 1271 RND_INF in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(29100, 12), 1085}, // 1272 RND_MIN_INF in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(29083, 9), 1083}, // 1273 RND_ZERO in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(29066, 4), 1080}, // 1274 TRN in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(29070, 9), 1081}, // 1275 TRN_ZERO in SPV_OPERAND_TYPE_QUANTIZATION_MODES
  {IR(17982, 5), 1088}, // 1276 None in SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS
  {IR(29134, 25), 1089}, // 1277 RobustnessPerComponentNV in SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS
  {IR(29159, 23), 1090}, // 1278 RobustnessPerElementNV in SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS
  {IR(29251, 27), 1096}, // 1279 CullBackFacingTrianglesKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29278, 28), 1097}, // 1280 CullFrontFacingTrianglesKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29320, 16), 1099}, // 1281 CullNoOpaqueKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29306, 14), 1098}, // 1282 CullOpaqueKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29420, 30), 1102}, // 1283 ForceOpacityMicromap2StateEXT in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29390, 30), 1102}, // 1284 ForceOpacityMicromap2StateKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29192, 12), 1093}, // 1285 NoOpaqueKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(18961, 8), 1091}, // 1286 NoneKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29182, 10), 1092}, // 1287 OpaqueKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29377, 13), 1101}, // 1288 SkipAABBsKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29353, 24), 1100}, // 1289 SkipBuiltinPrimitivesNV in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29227, 24), 1095}, // 1290 SkipClosestHitShaderKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29336, 17), 1100}, // 1291 SkipTrianglesKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29204, 23), 1094}, // 1292 TerminateOnFirstHitKHR in SPV_OPERAND_TYPE_RAY_FLAGS
  {IR(29491, 37), 1104}, // 1293 RayQueryCandidateIntersectionAABBKHR in SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE
  {IR(29450, 41), 1103}, // 1294 RayQueryCandidateIntersectionTriangleKHR in SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE
  {IR(29606, 42), 1107}, // 1295 RayQueryCommittedIntersectionGeneratedKHR in SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE
  {IR(29528, 37), 1105}, // 1296 RayQueryCommittedIntersectionNoneKHR in SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE
  {IR(29565, 41), 1106}, // 1297 RayQueryCommittedIntersectionTriangleKHR in SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE
  {IR(29648, 33), 1108}, // 1298 RayQueryCandidateIntersectionKHR in SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION
  {IR(29681, 33), 1109}, // 1299 RayQueryCommittedIntersectionKHR in SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION
  {IR(29726, 6), 1112}, // 1300 Clamp in SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {IR(29714, 12), 1111}, // 1301 ClampToEdge in SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {IR(17982, 5), 1110}, // 1302 None in SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {IR(29732, 7), 1113}, // 1303 Repeat in SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {IR(29739, 15), 1114}, // 1304 RepeatMirrored in SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE
  {IR(29762, 7), 1116}, // 1305 Linear in SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE
  {IR(29754, 8), 1115}, // 1306 Nearest in SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE
  {IR(30444, 21), 1183}, // 1307 CompressedNV124RQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30487, 23), 1185}, // 1308 CompressedNV124RUVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30465, 22), 1184}, // 1309 CompressedNV124RYQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30264, 19), 1174}, // 1310 CompressedNV12QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30303, 21), 1176}, // 1311 CompressedNV12UVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30283, 20), 1175}, // 1312 CompressedNV12YQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30324, 19), 1177}, // 1313 CompressedP010QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30363, 21), 1179}, // 1314 CompressedP010UVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30343, 20), 1178}, // 1315 CompressedP010YQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30226, 19), 1172}, // 1316 CompressedRGBAQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30245, 19), 1173}, // 1317 CompressedRGBxQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30384, 19), 1180}, // 1318 CompressedTP10QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30423, 21), 1182}, // 1319 CompressedTP10UVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30403, 20), 1181}, // 1320 CompressedTP10YQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30062, 9), 1159}, // 1321 NV12QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30081, 11), 1161}, // 1322 NV12UVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30071, 10), 1160}, // 1323 NV12YQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30092, 9), 1162}, // 1324 P010QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30111, 11), 1164}, // 1325 P010UVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30101, 10), 1163}, // 1326 P010YQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29827, 13), 1125}, // 1327 R11fG11fB10f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29869, 4), 1131}, // 1328 R16 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29907, 9), 1136}, // 1329 R16Snorm in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29840, 5), 1126}, // 1330 R16f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29969, 5), 1145}, // 1331 R16i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30040, 6), 1155}, // 1332 R16ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29793, 5), 1120}, // 1333 R32f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29947, 5), 1141}, // 1334 R32i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30004, 6), 1150}, // 1335 R32ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30057, 5), 1158}, // 1336 R64i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30051, 6), 1157}, // 1337 R64ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29873, 3), 1132}, // 1338 R8 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29916, 8), 1137}, // 1339 R8Snorm in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29974, 4), 1146}, // 1340 R8i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30046, 5), 1156}, // 1341 R8ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29860, 5), 1129}, // 1342 Rg16 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29888, 10), 1134}, // 1343 Rg16Snorm in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29821, 6), 1124}, // 1344 Rg16f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29958, 6), 1143}, // 1345 Rg16i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30027, 7), 1153}, // 1346 Rg16ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29815, 6), 1123}, // 1347 Rg32f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29952, 6), 1142}, // 1348 Rg32i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30020, 7), 1152}, // 1349 Rg32ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29865, 4), 1130}, // 1350 Rg8 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29898, 9), 1135}, // 1351 Rg8Snorm in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29964, 5), 1144}, // 1352 Rg8i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30034, 6), 1154}, // 1353 Rg8ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29852, 8), 1128}, // 1354 Rgb10A2 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30010, 10), 1151}, // 1355 Rgb10a2ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29845, 7), 1127}, // 1356 Rgba16 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29876, 12), 1133}, // 1357 Rgba16Snorm in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29785, 8), 1119}, // 1358 Rgba16f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29932, 8), 1139}, // 1359 Rgba16i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29987, 9), 1148}, // 1360 Rgba16ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29777, 8), 1118}, // 1361 Rgba32f in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29924, 8), 1138}, // 1362 Rgba32i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29978, 9), 1147}, // 1363 Rgba32ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29798, 6), 1121}, // 1364 Rgba8 in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29804, 11), 1122}, // 1365 Rgba8Snorm in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29940, 7), 1140}, // 1366 Rgba8i in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29996, 8), 1149}, // 1367 Rgba8ui in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30122, 9), 1165}, // 1368 TP10QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30141, 11), 1167}, // 1369 TP10UVQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30131, 10), 1166}, // 1370 TP10YQCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30152, 17), 1168}, // 1371 UNORM_MIPI10QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30169, 17), 1169}, // 1372 UNORM_MIPI12QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30186, 20), 1170}, // 1373 UNSIGNED_MIPI10QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30206, 20), 1171}, // 1374 UNSIGNED_MIPI12QCOM in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(29769, 8), 1117}, // 1375 Unknown in SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT
  {IR(30510, 12), 1186}, // 1376 CrossDevice in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30522, 7), 1187}, // 1377 Device in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30548, 11), 1190}, // 1378 Invocation in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30559, 12), 1191}, // 1379 QueueFamily in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30571, 15), 1191}, // 1380 QueueFamilyKHR in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30586, 14), 1192}, // 1381 ShaderCallKHR in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30539, 9), 1189}, // 1382 Subgroup in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30529, 10), 1188}, // 1383 Workgroup in SPV_OPERAND_TYPE_SCOPE_ID
  {IR(30608, 12), 1195}, // 1384 DontFlatten in SPV_OPERAND_TYPE_SELECTION_CONTROL
  {IR(30600, 8), 1194}, // 1385 Flatten in SPV_OPERAND_TYPE_SELECTION_CONTROL
  {IR(17982, 5), 1193}, // 1386 None in SPV_OPERAND_TYPE_SELECTION_CONTROL
  {IR(30620, 29), 1196}, // 1387 IdentifierPossibleDuplicates in SPV_OPERAND_TYPE_SHDEBUG100_BUILD_IDENTIFIER_FLAGS
  {IR(17863, 8), 1198}, // 1388 Address in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17871, 8), 1199}, // 1389 Boolean in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17879, 6), 1200}, // 1390 Float in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17885, 7), 1201}, // 1391 Signed in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17892, 11), 1202}, // 1392 SignedChar in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17903, 9), 1203}, // 1393 Unsigned in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17912, 13), 1204}, // 1394 UnsignedChar in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17851, 12), 1197}, // 1395 Unspecified in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING
  {IR(17925, 6), 1205}, // 1396 Class in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE
  {IR(17931, 10), 1206}, // 1397 Structure in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE
  {IR(17941, 6), 1207}, // 1398 Union in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE
  {IR(17962, 20), 1209}, // 1399 ImportedDeclaration in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY
  {IR(17947, 15), 1208}, // 1400 ImportedModule in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY
  {IR(18071, 15), 1217}, // 1401 FlagArtificial in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18086, 13), 1218}, // 1402 FlagExplicit in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18059, 12), 1216}, // 1403 FlagFwdDecl in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18149, 21), 1222}, // 1404 FlagIndirectVariable in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18042, 17), 1215}, // 1405 FlagIsDefinition in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18226, 16), 1226}, // 1406 FlagIsEnumClass in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18030, 12), 1214}, // 1407 FlagIsLocal in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18210, 16), 1225}, // 1408 FlagIsOptimized in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18003, 14), 1212}, // 1409 FlagIsPrivate in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17987, 16), 1211}, // 1410 FlagIsProtected in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18017, 13), 1213}, // 1411 FlagIsPublic in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18170, 20), 1223}, // 1412 FlagLValueReference in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18114, 18), 1220}, // 1413 FlagObjectPointer in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18099, 15), 1219}, // 1414 FlagPrototyped in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18190, 20), 1224}, // 1415 FlagRValueReference in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18132, 17), 1221}, // 1416 FlagStaticMember in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18262, 24), 1228}, // 1417 FlagTypePassByReference in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18242, 20), 1227}, // 1418 FlagTypePassByValue in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(30649, 26), 1229}, // 1419 FlagUnknownPhysicalLayout in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(17982, 5), 1210}, // 1420 None in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS
  {IR(18347, 9), 1234}, // 1421 BitPiece in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18379, 7), 1238}, // 1422 Constu in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18286, 6), 1230}, // 1423 Deref in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18386, 9), 1239}, // 1424 Fragment in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18297, 6), 1232}, // 1425 Minus in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18292, 5), 1231}, // 1426 Plus in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18336, 11), 1233}, // 1427 PlusUconst in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18368, 11), 1237}, // 1428 StackValue in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18356, 5), 1235}, // 1429 Swap in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18361, 7), 1236}, // 1430 Xderef in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION
  {IR(18431, 11), 1243}, // 1431 AtomicType in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18395, 10), 1240}, // 1432 ConstType in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18418, 13), 1242}, // 1433 RestrictType in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(18405, 13), 1241}, // 1434 VolatileType in SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER
  {IR(30767, 9), 1259}, // 1435 ApilaJai in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30710, 15), 1250}, // 1436 CPP_for_OpenCL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30675, 5), 1245}, // 1437 ESSL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30680, 5), 1246}, // 1438 GLSL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30730, 7), 1252}, // 1439 HERO_C in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30705, 5), 1249}, // 1440 HLSL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30737, 5), 1253}, // 1441 NZSL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30685, 9), 1247}, // 1442 OpenCL_C in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30694, 11), 1248}, // 1443 OpenCL_CPP in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30762, 5), 1258}, // 1444 Pred in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30757, 5), 1257}, // 1445 Rust in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30725, 5), 1251}, // 1446 SYCL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30747, 6), 1255}, // 1447 Slang in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(29769, 8), 1244}, // 1448 Unknown in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30742, 5), 1254}, // 1449 WGSL in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30753, 4), 1256}, // 1450 Zig in SPV_OPERAND_TYPE_SOURCE_LANGUAGE
  {IR(30858, 14), 1270}, // 1451 AtomicCounter in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30940, 16), 1276}, // 1452 CallableDataKHR in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30956, 15), 1276}, // 1453 CallableDataNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31276, 17), 1286}, // 1454 CodeSectionINTEL in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30805, 15), 1265}, // 1455 CrossWorkgroup in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31293, 17), 1287}, // 1456 DeviceOnlyALTERA in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31310, 16), 1287}, // 1457 DeviceOnlyINTEL in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30828, 9), 1267}, // 1458 Function in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30837, 8), 1268}, // 1459 Generic in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31045, 16), 1279}, // 1460 HitAttributeKHR in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31061, 15), 1279}, // 1461 HitAttributeNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31254, 22), 1285}, // 1462 HitObjectAttributeEXT in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31209, 21), 1283}, // 1463 HitObjectAttributeNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31326, 15), 1288}, // 1464 HostOnlyALTERA in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31341, 14), 1288}, // 1465 HostOnlyINTEL in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30872, 6), 1271}, // 1466 Image in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30971, 24), 1277}, // 1467 IncomingCallableDataKHR in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30995, 23), 1277}, // 1468 IncomingCallableDataNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31076, 22), 1280}, // 1469 IncomingRayPayloadKHR in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31098, 21), 1280}, // 1470 IncomingRayPayloadNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30792, 6), 1261}, // 1471 Input in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30924, 16), 1275}, // 1472 NodePayloadAMDX in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30798, 7), 1263}, // 1473 Output in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31162, 22), 1282}, // 1474 PhysicalStorageBuffer in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31184, 25), 1282}, // 1475 PhysicalStorageBufferEXT in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30820, 8), 1266}, // 1476 Private in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30845, 13), 1269}, // 1477 PushConstant in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31018, 14), 1278}, // 1478 RayPayloadKHR in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31032, 13), 1278}, // 1479 RayPayloadNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31119, 22), 1281}, // 1480 ShaderRecordBufferKHR in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31141, 21), 1281}, // 1481 ShaderRecordBufferNV in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30878, 14), 1272}, // 1482 StorageBuffer in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(31230, 24), 1284}, // 1483 TaskPayloadWorkgroupEXT in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30905, 19), 1274}, // 1484 TileAttachmentQCOM in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30892, 13), 1273}, // 1485 TileImageEXT in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(19566, 8), 1262}, // 1486 Uniform in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30776, 16), 1260}, // 1487 UniformConstant in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(30529, 10), 1264}, // 1488 Workgroup in SPV_OPERAND_TYPE_STORAGE_CLASS
  {IR(27541, 15), 1292}, // 1489 StreamingINTEL in SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {IR(27515, 14), 1289}, // 1490 UncachedINTEL in SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {IR(31373, 15), 1291}, // 1491 WriteBackINTEL in SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {IR(31355, 18), 1290}, // 1492 WriteThroughINTEL in SPV_OPERAND_TYPE_STORE_CACHE_CONTROL
  {IR(31399, 11), 1295}, // 1493 DecodeFunc in SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {IR(31410, 17), 1296}, // 1494 DecodeVectorFunc in SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {IR(17982, 5), 1293}, // 1495 None in SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {IR(31388, 11), 1294}, // 1496 TensorView in SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS
  {IR(29714, 12), 1299}, // 1497 ClampToEdge in SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {IR(19524, 9), 1298}, // 1498 Constant in SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {IR(29732, 7), 1300}, // 1499 Repeat in SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {IR(29739, 15), 1301}, // 1500 RepeatMirrored in SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {IR(31427, 10), 1297}, // 1501 Undefined in SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE
  {IR(31480, 24), 1305}, // 1502 MakeElementAvailableARM in SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {IR(31504, 22), 1306}, // 1503 MakeElementVisibleARM in SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {IR(31526, 21), 1307}, // 1504 NonPrivateElementARM in SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {IR(31437, 8), 1302}, // 1505 NoneARM in SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {IR(31445, 15), 1303}, // 1506 NontemporalARM in SPV_OPERAND_TYPE_TENSOR_OPERANDS
  {IR(31460, 20), 1304}, // 1507 OutOfBoundsValueARM in SPV_OPERAND_TYPE_TENSOR_OPERANDS
}};

IndexRange OperandNameRangeForKind(spv_operand_type_t type) {
  switch(type) {
    case SPV_OPERAND_TYPE_ACCESS_QUALIFIER: return IR(0, 3);
    case SPV_OPERAND_TYPE_ACCESS_SHAPE: return IR(3, 4);
    case SPV_OPERAND_TYPE_ADDRESSING_MODEL: return IR(7, 5);
    case SPV_OPERAND_TYPE_BUILT_IN: return IR(12, 153);
    case SPV_OPERAND_TYPE_CAPABILITY: return IR(165, 378);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING: return IR(543, 8);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE: return IR(551, 3);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY: return IR(554, 2);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS: return IR(556, 19);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION: return IR(575, 10);
    case SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER: return IR(585, 4);
    case SPV_OPERAND_TYPE_COMPONENT_TYPE: return IR(589, 30);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT: return IR(619, 4);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS: return IR(623, 6);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE: return IR(629, 3);
    case SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE: return IR(632, 3);
    case SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT: return IR(635, 8);
    case SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING: return IR(643, 8);
    case SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE: return IR(651, 3);
    case SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS: return IR(654, 16);
    case SPV_OPERAND_TYPE_DEBUG_OPERATION: return IR(670, 9);
    case SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER: return IR(679, 3);
    case SPV_OPERAND_TYPE_DECORATION: return IR(682, 200);
    case SPV_OPERAND_TYPE_DIMENSIONALITY: return IR(882, 8);
    case SPV_OPERAND_TYPE_EXECUTION_MODE: return IR(890, 107);
    case SPV_OPERAND_TYPE_EXECUTION_MODEL: return IR(997, 23);
    case SPV_OPERAND_TYPE_FPDENORM_MODE: return IR(1020, 2);
    case SPV_OPERAND_TYPE_FPENCODING: return IR(1022, 8);
    case SPV_OPERAND_TYPE_FPOPERATION_MODE: return IR(1030, 2);
    case SPV_OPERAND_TYPE_FP_FAST_MATH_MODE: return IR(1032, 11);
    case SPV_OPERAND_TYPE_FP_ROUNDING_MODE: return IR(1043, 4);
    case SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE: return IR(1047, 4);
    case SPV_OPERAND_TYPE_FUNCTION_CONTROL: return IR(1051, 7);
    case SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE: return IR(1058, 10);
    case SPV_OPERAND_TYPE_GATHER_MODES: return IR(1068, 4);
    case SPV_OPERAND_TYPE_GROUP_OPERATION: return IR(1072, 10);
    case SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER: return IR(1082, 4);
    case SPV_OPERAND_TYPE_IMAGE: return IR(1086, 21);
    case SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE: return IR(1107, 26);
    case SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER: return IR(1133, 20);
    case SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER: return IR(1153, 4);
    case SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS: return IR(1157, 3);
    case SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO: return IR(1160, 2);
    case SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS: return IR(1162, 2);
    case SPV_OPERAND_TYPE_LINKAGE_TYPE: return IR(1164, 4);
    case SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL: return IR(1168, 5);
    case SPV_OPERAND_TYPE_LOOP_CONTROL: return IR(1173, 31);
    case SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS: return IR(1204, 21);
    case SPV_OPERAND_TYPE_MEMORY_ACCESS: return IR(1225, 12);
    case SPV_OPERAND_TYPE_MEMORY_MODEL: return IR(1237, 5);
    case SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID: return IR(1242, 19);
    case SPV_OPERAND_TYPE_NAMED_MAXIMUM_NUMBER_OF_REGISTERS: return IR(1261, 1);
    case SPV_OPERAND_TYPE_OVERFLOW_MODES: return IR(1262, 4);
    case SPV_OPERAND_TYPE_PACKED_VECTOR_FORMAT: return IR(1266, 2);
    case SPV_OPERAND_TYPE_QUANTIZATION_MODES: return IR(1268, 8);
    case SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS: return IR(1276, 3);
    case SPV_OPERAND_TYPE_RAY_FLAGS: return IR(1279, 14);
    case SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE: return IR(1293, 2);
    case SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE: return IR(1295, 3);
    case SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION: return IR(1298, 2);
    case SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE: return IR(1300, 5);
    case SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE: return IR(1305, 2);
    case SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT: return IR(1307, 69);
    case SPV_OPERAND_TYPE_SCOPE_ID: return IR(1376, 8);
    case SPV_OPERAND_TYPE_SELECTION_CONTROL: return IR(1384, 3);
    case SPV_OPERAND_TYPE_SHDEBUG100_BUILD_IDENTIFIER_FLAGS: return IR(1387, 1);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING: return IR(1388, 8);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE: return IR(1396, 3);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY: return IR(1399, 2);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS: return IR(1401, 20);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION: return IR(1421, 10);
    case SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER: return IR(1431, 4);
    case SPV_OPERAND_TYPE_SOURCE_LANGUAGE: return IR(1435, 16);
    case SPV_OPERAND_TYPE_STORAGE_CLASS: return IR(1451, 38);
    case SPV_OPERAND_TYPE_STORE_CACHE_CONTROL: return IR(1489, 4);
    case SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS: return IR(1493, 4);
    case SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE: return IR(1497, 5);
    case SPV_OPERAND_TYPE_TENSOR_OPERANDS: return IR(1502, 6);
    case SPV_OPERAND_TYPE_OPTIONAL_IMAGE: return IR(1086, 21);
    case SPV_OPERAND_TYPE_OPTIONAL_ACCESS_QUALIFIER: return IR(0, 3);
    case SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS: return IR(1225, 12);
    case SPV_OPERAND_TYPE_OPTIONAL_PACKED_VECTOR_FORMAT: return IR(1266, 2);
    case SPV_OPERAND_TYPE_OPTIONAL_COOPERATIVE_MATRIX_OPERANDS: return IR(623, 6);
    case SPV_OPERAND_TYPE_OPTIONAL_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS: return IR(1204, 21);
    case SPV_OPERAND_TYPE_OPTIONAL_RAW_ACCESS_CHAIN_OPERANDS: return IR(1276, 3);
    case SPV_OPERAND_TYPE_OPTIONAL_FPENCODING: return IR(1022, 8);
    case SPV_OPERAND_TYPE_OPTIONAL_TENSOR_OPERANDS: return IR(1502, 6);
    case SPV_OPERAND_TYPE_OPTIONAL_CAPABILITY: return IR(165, 378);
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
static const std::array<InstructionDesc, 899> kInstructionDesc{{
  {spv::Op::OpNop, false, false, IR(0, 0), IR(31547, 4), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpUndef, true, true, IR(39, 2), IR(31603, 6), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpSourceContinued, false, false, IR(11, 1), IR(31609, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpSource, false, false, IR(41, 4), IR(31728, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpSourceExtension, false, false, IR(11, 1), IR(31735, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpName, false, false, IR(45, 2), IR(31751, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpMemberName, false, false, IR(47, 3), IR(31756, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpString, true, false, IR(50, 2), IR(31767, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpLine, false, false, IR(52, 3), IR(31774, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpExtension, false, false, IR(11, 1), IR(31779, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kExtension},
  {spv::Op::OpExtInstImport, true, false, IR(50, 2), IR(31789, 14), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kExtension},
  {spv::Op::OpExtInst, true, true, IR(55, 4), IR(31849, 8), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kExtension},
  {spv::Op::OpMemoryModel, false, false, IR(59, 2), IR(31921, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpEntryPoint, false, false, IR(61, 4), IR(31995, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpExecutionMode, false, false, IR(65, 2), IR(32038, 14), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpCapability, false, false, IR(67, 1), IR(32080, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpTypeVoid, true, false, IR(68, 1), IR(32091, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeBool, true, false, IR(68, 1), IR(32100, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeInt, true, false, IR(69, 3), IR(32109, 8), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeFloat, true, false, IR(72, 3), IR(32154, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeVector, true, false, IR(75, 3), IR(32164, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeMatrix, true, false, IR(75, 3), IR(32175, 11), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeImage, true, false, IR(78, 9), IR(32299, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeSampler, true, false, IR(68, 1), IR(32309, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeSampledImage, true, false, IR(87, 2), IR(32321, 17), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeArray, true, false, IR(89, 3), IR(32338, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeRuntimeArray, true, false, IR(87, 2), IR(32348, 17), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeStruct, true, false, IR(92, 2), IR(32365, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeOpaque, true, false, IR(50, 2), IR(32376, 11), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypePointer, true, false, IR(94, 3), IR(32418, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeFunction, true, false, IR(97, 3), IR(32430, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeEvent, true, false, IR(68, 1), IR(32443, 10), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeDeviceEvent, true, false, IR(68, 1), IR(32453, 16), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeReserveId, true, false, IR(68, 1), IR(32469, 14), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeQueue, true, false, IR(68, 1), IR(32483, 10), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypePipe, true, false, IR(100, 2), IR(32493, 9), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeForwardPointer, false, false, IR(102, 2), IR(32502, 19), IR(0, 0), IR(231, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpConstantTrue, true, true, IR(39, 2), IR(32521, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConstantFalse, true, true, IR(39, 2), IR(32534, 14), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConstant, true, true, IR(104, 3), IR(19524, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConstantComposite, true, true, IR(107, 3), IR(32586, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConstantSampler, true, true, IR(110, 5), IR(32682, 16), IR(0, 0), IR(233, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConstantNull, true, true, IR(39, 2), IR(32698, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantTrue, true, true, IR(39, 2), IR(32711, 17), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantFalse, true, true, IR(39, 2), IR(32728, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstant, true, true, IR(104, 3), IR(32746, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantComposite, true, true, IR(107, 3), IR(32759, 22), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantOp, true, true, IR(115, 3), IR(32822, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpFunction, true, true, IR(118, 4), IR(30828, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kFunction},
  {spv::Op::OpFunctionParameter, true, true, IR(39, 2), IR(32871, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kFunction},
  {spv::Op::OpFunctionEnd, false, false, IR(0, 0), IR(32889, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kFunction},
  {spv::Op::OpFunctionCall, true, true, IR(122, 4), IR(32901, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kFunction},
  {spv::Op::OpVariable, true, true, IR(126, 4), IR(32914, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpImageTexelPointer, true, true, IR(130, 5), IR(32923, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpLoad, true, true, IR(135, 4), IR(32981, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpStore, false, false, IR(139, 3), IR(32986, 6), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCopyMemory, false, false, IR(142, 4), IR(32992, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCopyMemorySized, false, false, IR(146, 5), IR(33003, 16), IR(0, 0), IR(234, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpAccessChain, true, true, IR(122, 4), IR(33019, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpInBoundsAccessChain, true, true, IR(122, 4), IR(33031, 20), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpPtrAccessChain, true, true, IR(151, 5), IR(33051, 15), IR(0, 0), IR(236, 4), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpArrayLength, true, true, IR(156, 4), IR(33066, 12), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpGenericPtrMemSemantics, true, true, IR(160, 3), IR(33078, 23), IR(0, 0), IR(225, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpInBoundsPtrAccessChain, true, true, IR(151, 5), IR(33101, 23), IR(0, 0), IR(1, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpDecorate, false, false, IR(163, 2), IR(33152, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpMemberDecorate, false, false, IR(165, 3), IR(33161, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpDecorationGroup, true, false, IR(68, 1), IR(33176, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpGroupDecorate, false, false, IR(168, 2), IR(33192, 14), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpGroupMemberDecorate, false, false, IR(170, 2), IR(33251, 20), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpVectorExtractDynamic, true, true, IR(172, 4), IR(33271, 21), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpVectorInsertDynamic, true, true, IR(130, 5), IR(33292, 20), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpVectorShuffle, true, true, IR(176, 5), IR(33312, 14), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpCompositeConstruct, true, true, IR(107, 3), IR(33326, 19), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpCompositeExtract, true, true, IR(181, 4), IR(33345, 17), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpCompositeInsert, true, true, IR(176, 5), IR(33362, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpCopyObject, true, true, IR(160, 3), IR(33378, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpTranspose, true, true, IR(160, 3), IR(33389, 10), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpSampledImage, true, true, IR(172, 4), IR(33399, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleImplicitLod, true, true, IR(185, 5), IR(33444, 23), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleExplicitLod, true, true, IR(190, 5), IR(33490, 23), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleDrefImplicitLod, true, true, IR(195, 6), IR(33513, 27), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleDrefExplicitLod, true, true, IR(201, 6), IR(33540, 27), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleProjImplicitLod, true, true, IR(185, 5), IR(33567, 27), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleProjExplicitLod, true, true, IR(190, 5), IR(33594, 27), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleProjDrefImplicitLod, true, true, IR(195, 6), IR(33621, 31), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSampleProjDrefExplicitLod, true, true, IR(201, 6), IR(33652, 31), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageFetch, true, true, IR(185, 5), IR(33683, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageGather, true, true, IR(195, 6), IR(33694, 12), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageDrefGather, true, true, IR(195, 6), IR(33706, 16), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageRead, true, true, IR(185, 5), IR(33722, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageWrite, false, false, IR(207, 4), IR(33732, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImage, true, true, IR(160, 3), IR(30872, 6), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQueryFormat, true, true, IR(160, 3), IR(33743, 17), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQueryOrder, true, true, IR(160, 3), IR(33760, 16), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQuerySizeLod, true, true, IR(172, 4), IR(33776, 18), IR(0, 0), IR(240, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQuerySize, true, true, IR(160, 3), IR(33794, 15), IR(0, 0), IR(240, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQueryLod, true, true, IR(172, 4), IR(33809, 14), IR(0, 0), IR(242, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQueryLevels, true, true, IR(160, 3), IR(33823, 17), IR(0, 0), IR(240, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageQuerySamples, true, true, IR(160, 3), IR(33840, 18), IR(0, 0), IR(240, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpConvertFToU, true, true, IR(160, 3), IR(33858, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertFToS, true, true, IR(160, 3), IR(33870, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertSToF, true, true, IR(160, 3), IR(33882, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertUToF, true, true, IR(160, 3), IR(33894, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpUConvert, true, true, IR(160, 3), IR(33906, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpSConvert, true, true, IR(160, 3), IR(33915, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpFConvert, true, true, IR(160, 3), IR(33924, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpQuantizeToF16, true, true, IR(160, 3), IR(33933, 14), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertPtrToU, true, true, IR(160, 3), IR(33947, 14), IR(0, 0), IR(231, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpSatConvertSToU, true, true, IR(160, 3), IR(33961, 15), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpSatConvertUToS, true, true, IR(160, 3), IR(33976, 15), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertUToPtr, true, true, IR(160, 3), IR(33991, 14), IR(0, 0), IR(231, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpPtrCastToGeneric, true, true, IR(160, 3), IR(34005, 17), IR(0, 0), IR(225, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpGenericCastToPtr, true, true, IR(160, 3), IR(34022, 17), IR(0, 0), IR(225, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpGenericCastToPtrExplicit, true, true, IR(211, 4), IR(34039, 25), IR(0, 0), IR(225, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpBitcast, true, true, IR(160, 3), IR(34064, 8), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpSNegate, true, true, IR(160, 3), IR(34072, 8), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFNegate, true, true, IR(160, 3), IR(34080, 8), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpIAdd, true, true, IR(172, 4), IR(34088, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFAdd, true, true, IR(172, 4), IR(34093, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpISub, true, true, IR(172, 4), IR(34098, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFSub, true, true, IR(172, 4), IR(34103, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpIMul, true, true, IR(172, 4), IR(34108, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFMul, true, true, IR(172, 4), IR(34113, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpUDiv, true, true, IR(172, 4), IR(34118, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSDiv, true, true, IR(172, 4), IR(34123, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFDiv, true, true, IR(172, 4), IR(34128, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpUMod, true, true, IR(172, 4), IR(34133, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSRem, true, true, IR(172, 4), IR(34138, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSMod, true, true, IR(172, 4), IR(34143, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFRem, true, true, IR(172, 4), IR(34148, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpFMod, true, true, IR(172, 4), IR(34153, 5), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpVectorTimesScalar, true, true, IR(172, 4), IR(34158, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpMatrixTimesScalar, true, true, IR(172, 4), IR(34176, 18), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpVectorTimesMatrix, true, true, IR(172, 4), IR(34194, 18), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpMatrixTimesVector, true, true, IR(172, 4), IR(34212, 18), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpMatrixTimesMatrix, true, true, IR(172, 4), IR(34230, 18), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpOuterProduct, true, true, IR(172, 4), IR(34248, 13), IR(0, 0), IR(69, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpDot, true, true, IR(172, 4), IR(34261, 4), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpIAddCarry, true, true, IR(172, 4), IR(34265, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpISubBorrow, true, true, IR(172, 4), IR(34275, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpUMulExtended, true, true, IR(172, 4), IR(34286, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSMulExtended, true, true, IR(172, 4), IR(34299, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpAny, true, true, IR(160, 3), IR(34312, 4), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpAll, true, true, IR(160, 3), IR(34316, 4), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpIsNan, true, true, IR(160, 3), IR(34320, 6), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpIsInf, true, true, IR(160, 3), IR(34326, 6), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpIsFinite, true, true, IR(160, 3), IR(34332, 9), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpIsNormal, true, true, IR(160, 3), IR(34341, 9), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpSignBitSet, true, true, IR(160, 3), IR(34350, 11), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpLessOrGreater, true, true, IR(172, 4), IR(34361, 14), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), SPV_SPIRV_VERSION_WORD(1,5), PrintingClass::kRelational_and_Logical},
  {spv::Op::OpOrdered, true, true, IR(172, 4), IR(34375, 8), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpUnordered, true, true, IR(172, 4), IR(34383, 10), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpLogicalEqual, true, true, IR(172, 4), IR(34393, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpLogicalNotEqual, true, true, IR(172, 4), IR(34406, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpLogicalOr, true, true, IR(172, 4), IR(34422, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpLogicalAnd, true, true, IR(172, 4), IR(34432, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpLogicalNot, true, true, IR(160, 3), IR(34443, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpSelect, true, true, IR(130, 5), IR(34454, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpIEqual, true, true, IR(172, 4), IR(34461, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpINotEqual, true, true, IR(172, 4), IR(34468, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpUGreaterThan, true, true, IR(172, 4), IR(34478, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpSGreaterThan, true, true, IR(172, 4), IR(34491, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpUGreaterThanEqual, true, true, IR(172, 4), IR(34504, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpSGreaterThanEqual, true, true, IR(172, 4), IR(34522, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpULessThan, true, true, IR(172, 4), IR(34540, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpSLessThan, true, true, IR(172, 4), IR(34550, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpULessThanEqual, true, true, IR(172, 4), IR(34560, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpSLessThanEqual, true, true, IR(172, 4), IR(34575, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFOrdEqual, true, true, IR(172, 4), IR(34590, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFUnordEqual, true, true, IR(172, 4), IR(34600, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFOrdNotEqual, true, true, IR(172, 4), IR(34612, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFUnordNotEqual, true, true, IR(172, 4), IR(34625, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFOrdLessThan, true, true, IR(172, 4), IR(34640, 13), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFUnordLessThan, true, true, IR(172, 4), IR(34653, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFOrdGreaterThan, true, true, IR(172, 4), IR(34668, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFUnordGreaterThan, true, true, IR(172, 4), IR(34684, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFOrdLessThanEqual, true, true, IR(172, 4), IR(34702, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFUnordLessThanEqual, true, true, IR(172, 4), IR(34720, 20), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFOrdGreaterThanEqual, true, true, IR(172, 4), IR(34740, 21), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpFUnordGreaterThanEqual, true, true, IR(172, 4), IR(34761, 23), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kRelational_and_Logical},
  {spv::Op::OpShiftRightLogical, true, true, IR(172, 4), IR(34784, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpShiftRightArithmetic, true, true, IR(172, 4), IR(34802, 21), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpShiftLeftLogical, true, true, IR(172, 4), IR(34823, 17), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitwiseOr, true, true, IR(172, 4), IR(34840, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitwiseXor, true, true, IR(172, 4), IR(34850, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitwiseAnd, true, true, IR(172, 4), IR(34861, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpNot, true, true, IR(160, 3), IR(34872, 4), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitFieldInsert, true, true, IR(215, 6), IR(34876, 15), IR(0, 0), IR(243, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitFieldSExtract, true, true, IR(130, 5), IR(34891, 17), IR(0, 0), IR(243, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitFieldUExtract, true, true, IR(130, 5), IR(34908, 17), IR(0, 0), IR(243, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitReverse, true, true, IR(160, 3), IR(34925, 11), IR(0, 0), IR(243, 2), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpBitCount, true, true, IR(160, 3), IR(34936, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpDPdx, true, true, IR(160, 3), IR(34945, 5), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpDPdy, true, true, IR(160, 3), IR(34950, 5), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpFwidth, true, true, IR(160, 3), IR(34955, 7), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpDPdxFine, true, true, IR(160, 3), IR(34962, 9), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpDPdyFine, true, true, IR(160, 3), IR(34971, 9), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpFwidthFine, true, true, IR(160, 3), IR(34980, 11), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpDPdxCoarse, true, true, IR(160, 3), IR(34991, 11), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpDPdyCoarse, true, true, IR(160, 3), IR(35002, 11), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpFwidthCoarse, true, true, IR(160, 3), IR(35013, 13), IR(0, 0), IR(245, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDerivative},
  {spv::Op::OpEmitVertex, false, false, IR(0, 0), IR(35026, 11), IR(0, 0), IR(72, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPrimitive},
  {spv::Op::OpEndPrimitive, false, false, IR(0, 0), IR(35037, 13), IR(0, 0), IR(72, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPrimitive},
  {spv::Op::OpEmitStreamVertex, false, false, IR(10, 1), IR(35050, 17), IR(0, 0), IR(129, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPrimitive},
  {spv::Op::OpEndStreamPrimitive, false, false, IR(10, 1), IR(35067, 19), IR(0, 0), IR(129, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPrimitive},
  {spv::Op::OpControlBarrier, false, false, IR(221, 3), IR(35123, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBarrier},
  {spv::Op::OpMemoryBarrier, false, false, IR(224, 2), IR(35138, 14), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kBarrier},
  {spv::Op::OpAtomicLoad, true, true, IR(226, 5), IR(35152, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicStore, false, false, IR(231, 4), IR(35163, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicExchange, true, true, IR(235, 6), IR(35175, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicCompareExchange, true, true, IR(241, 8), IR(35190, 22), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicCompareExchangeWeak, true, true, IR(241, 8), IR(35212, 26), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), SPV_SPIRV_VERSION_WORD(1,3), PrintingClass::kAtomic},
  {spv::Op::OpAtomicIIncrement, true, true, IR(226, 5), IR(35238, 17), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicIDecrement, true, true, IR(226, 5), IR(35255, 17), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicIAdd, true, true, IR(235, 6), IR(35272, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicISub, true, true, IR(235, 6), IR(35283, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicSMin, true, true, IR(235, 6), IR(35294, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicUMin, true, true, IR(235, 6), IR(35305, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicSMax, true, true, IR(235, 6), IR(35316, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicUMax, true, true, IR(235, 6), IR(35327, 11), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicAnd, true, true, IR(235, 6), IR(35338, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicOr, true, true, IR(235, 6), IR(35348, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicXor, true, true, IR(235, 6), IR(35357, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpPhi, true, true, IR(107, 3), IR(35367, 4), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpLoopMerge, false, false, IR(249, 3), IR(35401, 10), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpSelectionMerge, false, false, IR(252, 2), IR(35446, 15), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpLabel, true, false, IR(68, 1), IR(35461, 6), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpBranch, false, false, IR(10, 1), IR(35467, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpBranchConditional, false, false, IR(254, 4), IR(35474, 18), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpSwitch, false, false, IR(258, 3), IR(35537, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpKill, false, false, IR(0, 0), IR(35544, 5), IR(0, 0), IR(3, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpReturn, false, false, IR(0, 0), IR(35549, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpReturnValue, false, false, IR(10, 1), IR(35556, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpUnreachable, false, false, IR(0, 0), IR(35568, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpLifetimeStart, false, false, IR(261, 2), IR(35580, 14), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpLifetimeStop, false, false, IR(261, 2), IR(35594, 13), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpGroupAsyncCopy, true, true, IR(263, 8), IR(35607, 15), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupWaitEvents, false, false, IR(271, 3), IR(35622, 16), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupAll, true, true, IR(274, 4), IR(35638, 9), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupAny, true, true, IR(274, 4), IR(35647, 9), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupBroadcast, true, true, IR(278, 5), IR(35656, 15), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupIAdd, true, true, IR(283, 5), IR(35704, 10), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFAdd, true, true, IR(283, 5), IR(35714, 10), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFMin, true, true, IR(283, 5), IR(35724, 10), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupUMin, true, true, IR(283, 5), IR(35734, 10), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupSMin, true, true, IR(283, 5), IR(35744, 10), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFMax, true, true, IR(283, 5), IR(35754, 10), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupUMax, true, true, IR(283, 5), IR(35764, 10), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupSMax, true, true, IR(283, 5), IR(35774, 10), IR(0, 0), IR(246, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpReadPipe, true, true, IR(215, 6), IR(35784, 9), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpWritePipe, true, true, IR(215, 6), IR(35793, 10), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpReservedReadPipe, true, true, IR(288, 8), IR(35803, 17), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpReservedWritePipe, true, true, IR(288, 8), IR(35820, 18), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpReserveReadPipePackets, true, true, IR(215, 6), IR(35838, 23), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpReserveWritePipePackets, true, true, IR(215, 6), IR(35861, 24), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpCommitReadPipe, false, false, IR(296, 4), IR(35885, 15), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpCommitWritePipe, false, false, IR(296, 4), IR(35900, 16), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpIsValidReserveId, true, true, IR(160, 3), IR(35916, 17), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGetNumPipePackets, true, true, IR(130, 5), IR(35933, 18), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGetMaxPipePackets, true, true, IR(130, 5), IR(35951, 18), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGroupReserveReadPipePackets, true, true, IR(300, 7), IR(35969, 28), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGroupReserveWritePipePackets, true, true, IR(300, 7), IR(35997, 29), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGroupCommitReadPipe, false, false, IR(307, 5), IR(36026, 20), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGroupCommitWritePipe, false, false, IR(307, 5), IR(36046, 21), IR(0, 0), IR(78, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpEnqueueMarker, true, true, IR(215, 6), IR(36067, 14), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpEnqueueKernel, true, true, IR(312, 13), IR(36081, 14), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpGetKernelNDrangeSubGroupCount, true, true, IR(325, 7), IR(36095, 30), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpGetKernelNDrangeMaxSubGroupSize, true, true, IR(325, 7), IR(36125, 32), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpGetKernelWorkGroupSize, true, true, IR(215, 6), IR(36157, 23), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpGetKernelPreferredWorkGroupSizeMultiple, true, true, IR(215, 6), IR(36180, 40), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpRetainEvent, false, false, IR(10, 1), IR(36220, 12), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpReleaseEvent, false, false, IR(10, 1), IR(36232, 13), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpCreateUserEvent, true, true, IR(39, 2), IR(36245, 16), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpIsValidEvent, true, true, IR(160, 3), IR(36261, 13), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpSetUserEventStatus, false, false, IR(36, 2), IR(36274, 19), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpCaptureEventProfilingInfo, false, false, IR(33, 3), IR(36293, 26), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpGetDefaultQueue, true, true, IR(39, 2), IR(36319, 16), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpBuildNDRange, true, true, IR(130, 5), IR(36335, 13), IR(0, 0), IR(77, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpImageSparseSampleImplicitLod, true, true, IR(185, 5), IR(36348, 29), IR(0, 0), IR(247, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleExplicitLod, true, true, IR(190, 5), IR(36377, 29), IR(0, 0), IR(247, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleDrefImplicitLod, true, true, IR(195, 6), IR(36406, 33), IR(0, 0), IR(247, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleDrefExplicitLod, true, true, IR(201, 6), IR(36439, 33), IR(0, 0), IR(247, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleProjImplicitLod, true, true, IR(185, 5), IR(36472, 33), IR(0, 0), IR(247, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleProjExplicitLod, true, true, IR(190, 5), IR(36505, 33), IR(0, 0), IR(247, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleProjDrefImplicitLod, true, true, IR(195, 6), IR(36538, 37), IR(0, 0), IR(247, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseSampleProjDrefExplicitLod, true, true, IR(201, 6), IR(36575, 37), IR(0, 0), IR(247, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseFetch, true, true, IR(185, 5), IR(36612, 17), IR(0, 0), IR(247, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseGather, true, true, IR(195, 6), IR(36629, 18), IR(0, 0), IR(247, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseDrefGather, true, true, IR(195, 6), IR(36647, 22), IR(0, 0), IR(247, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageSparseTexelsResident, true, true, IR(160, 3), IR(36669, 26), IR(0, 0), IR(247, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpNoLine, false, false, IR(0, 0), IR(36695, 7), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpAtomicFlagTestAndSet, true, true, IR(226, 5), IR(36702, 21), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicFlagClear, false, false, IR(332, 3), IR(36723, 16), IR(0, 0), IR(0, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpImageSparseRead, true, true, IR(185, 5), IR(36739, 16), IR(0, 0), IR(247, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,0), 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpSizeOf, true, true, IR(160, 3), IR(36755, 7), IR(0, 0), IR(1, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpTypePipeStorage, true, false, IR(68, 1), IR(36762, 16), IR(0, 0), IR(248, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpConstantPipeStorage, true, true, IR(335, 5), IR(36778, 20), IR(0, 0), IR(248, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpCreatePipeFromPipeStorage, true, true, IR(160, 3), IR(36798, 26), IR(0, 0), IR(248, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kPipe},
  {spv::Op::OpGetKernelLocalSizeForSubgroupCount, true, true, IR(325, 7), IR(36824, 35), IR(0, 0), IR(171, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpGetKernelMaxNumSubgroups, true, true, IR(215, 6), IR(36859, 25), IR(0, 0), IR(171, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kDevice_Side_Enqueue},
  {spv::Op::OpTypeNamedBarrier, true, false, IR(68, 1), IR(36884, 17), IR(0, 0), IR(249, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpNamedBarrierInitialize, true, true, IR(160, 3), IR(36901, 23), IR(0, 0), IR(249, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kBarrier},
  {spv::Op::OpMemoryNamedBarrier, false, false, IR(332, 3), IR(36924, 19), IR(0, 0), IR(249, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kBarrier},
  {spv::Op::OpModuleProcessed, false, false, IR(11, 1), IR(36943, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,1), 0xffffffffu, PrintingClass::kDebug},
  {spv::Op::OpExecutionModeId, false, false, IR(65, 2), IR(36959, 16), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,2), 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpDecorateId, false, false, IR(163, 2), IR(36975, 11), IR(0, 0), IR(1, 0), IR(216, 1), SPV_SPIRV_VERSION_WORD(1,2), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpGroupNonUniformElect, true, true, IR(340, 3), IR(36986, 21), IR(0, 0), IR(79, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformAll, true, true, IR(274, 4), IR(37007, 19), IR(0, 0), IR(250, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformAny, true, true, IR(274, 4), IR(37026, 19), IR(0, 0), IR(250, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformAllEqual, true, true, IR(274, 4), IR(37045, 24), IR(0, 0), IR(250, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBroadcast, true, true, IR(278, 5), IR(37069, 25), IR(0, 0), IR(251, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBroadcastFirst, true, true, IR(274, 4), IR(37094, 30), IR(0, 0), IR(251, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBallot, true, true, IR(274, 4), IR(7419, 22), IR(0, 0), IR(251, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformInverseBallot, true, true, IR(274, 4), IR(37124, 29), IR(0, 0), IR(251, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBallotBitExtract, true, true, IR(278, 5), IR(37153, 32), IR(0, 0), IR(251, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBallotBitCount, true, true, IR(283, 5), IR(37185, 30), IR(0, 0), IR(251, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBallotFindLSB, true, true, IR(274, 4), IR(37215, 29), IR(0, 0), IR(251, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBallotFindMSB, true, true, IR(274, 4), IR(37244, 29), IR(0, 0), IR(251, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformShuffle, true, true, IR(278, 5), IR(10701, 23), IR(0, 0), IR(252, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformShuffleXor, true, true, IR(278, 5), IR(37273, 26), IR(0, 0), IR(252, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformShuffleUp, true, true, IR(278, 5), IR(37299, 25), IR(0, 0), IR(253, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformShuffleDown, true, true, IR(278, 5), IR(37324, 27), IR(0, 0), IR(253, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformIAdd, true, true, IR(343, 6), IR(37351, 20), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformFAdd, true, true, IR(343, 6), IR(37371, 20), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformIMul, true, true, IR(343, 6), IR(37391, 20), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformFMul, true, true, IR(343, 6), IR(37411, 20), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformSMin, true, true, IR(343, 6), IR(37431, 20), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformUMin, true, true, IR(343, 6), IR(37451, 20), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformFMin, true, true, IR(343, 6), IR(37471, 20), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformSMax, true, true, IR(343, 6), IR(37491, 20), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformUMax, true, true, IR(343, 6), IR(37511, 20), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformFMax, true, true, IR(343, 6), IR(37531, 20), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBitwiseAnd, true, true, IR(343, 6), IR(37551, 26), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBitwiseOr, true, true, IR(343, 6), IR(37577, 25), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformBitwiseXor, true, true, IR(343, 6), IR(37602, 26), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformLogicalAnd, true, true, IR(343, 6), IR(37628, 26), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformLogicalOr, true, true, IR(343, 6), IR(37654, 25), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformLogicalXor, true, true, IR(343, 6), IR(37679, 26), IR(0, 0), IR(254, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformQuadBroadcast, true, true, IR(278, 5), IR(37705, 29), IR(0, 0), IR(257, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformQuadSwap, true, true, IR(278, 5), IR(37734, 24), IR(0, 0), IR(257, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,3), 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpCopyLogical, true, true, IR(160, 3), IR(37758, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,4), 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpPtrEqual, true, true, IR(172, 4), IR(37770, 9), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,4), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpPtrNotEqual, true, true, IR(172, 4), IR(37779, 12), IR(0, 0), IR(1, 0), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,4), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpPtrDiff, true, true, IR(172, 4), IR(37791, 8), IR(0, 0), IR(258, 3), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,4), 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpColorAttachmentReadEXT, true, true, IR(349, 4), IR(37799, 23), IR(0, 0), IR(163, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpDepthAttachmentReadEXT, true, true, IR(353, 3), IR(37822, 23), IR(0, 0), IR(172, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpStencilAttachmentReadEXT, true, true, IR(353, 3), IR(37845, 25), IR(0, 0), IR(173, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpTypeTensorARM, true, false, IR(356, 4), IR(37870, 14), IR(0, 0), IR(230, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTensorReadARM, true, true, IR(360, 5), IR(37926, 14), IR(0, 0), IR(230, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kTensor},
  {spv::Op::OpTensorWriteARM, false, false, IR(365, 4), IR(37940, 15), IR(0, 0), IR(230, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kTensor},
  {spv::Op::OpTensorQuerySizeARM, true, true, IR(172, 4), IR(37955, 19), IR(0, 0), IR(230, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kTensor},
  {spv::Op::OpGraphConstantARM, true, true, IR(369, 3), IR(37974, 17), IR(0, 0), IR(261, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGraph},
  {spv::Op::OpGraphEntryPointARM, false, false, IR(372, 3), IR(37991, 19), IR(0, 0), IR(261, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGraph},
  {spv::Op::OpGraphARM, true, true, IR(39, 2), IR(10992, 9), IR(0, 0), IR(261, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGraph},
  {spv::Op::OpGraphInputARM, true, true, IR(122, 4), IR(38010, 14), IR(0, 0), IR(261, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGraph},
  {spv::Op::OpGraphSetOutputARM, false, false, IR(375, 3), IR(38024, 18), IR(0, 0), IR(261, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGraph},
  {spv::Op::OpGraphEndARM, false, false, IR(0, 0), IR(38042, 12), IR(0, 0), IR(261, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGraph},
  {spv::Op::OpTypeGraphARM, true, false, IR(378, 3), IR(38054, 13), IR(0, 0), IR(261, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpBitcastExtractEXT, true, true, IR(172, 4), IR(11139, 18), IR(0, 0), IR(262, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpTerminateInvocation, false, false, IR(0, 0), IR(38067, 20), IR(0, 0), IR(3, 1), IR(226, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpTypeUntypedPointerKHR, true, false, IR(381, 2), IR(38087, 22), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpUntypedVariableKHR, true, true, IR(383, 5), IR(38109, 19), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpUntypedAccessChainKHR, true, true, IR(151, 5), IR(38128, 22), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpUntypedInBoundsAccessChainKHR, true, true, IR(151, 5), IR(38150, 30), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpSubgroupBallotKHR, true, true, IR(160, 3), IR(7180, 18), IR(0, 0), IR(263, 1), IR(2, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupFirstInvocationKHR, true, true, IR(160, 3), IR(38180, 27), IR(0, 0), IR(263, 1), IR(2, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpUntypedPtrAccessChainKHR, true, true, IR(388, 6), IR(38207, 25), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpUntypedInBoundsPtrAccessChainKHR, true, true, IR(388, 6), IR(38232, 33), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpUntypedArrayLengthKHR, true, true, IR(394, 5), IR(38265, 22), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpUntypedPrefetchKHR, false, false, IR(399, 5), IR(38287, 19), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpFmaKHR, true, true, IR(130, 5), IR(38306, 7), IR(0, 0), IR(264, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSubgroupAllKHR, true, true, IR(160, 3), IR(38313, 15), IR(0, 0), IR(265, 1), IR(42, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupAnyKHR, true, true, IR(160, 3), IR(38328, 15), IR(0, 0), IR(265, 1), IR(42, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupAllEqualKHR, true, true, IR(160, 3), IR(38343, 20), IR(0, 0), IR(265, 1), IR(42, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupNonUniformRotateKHR, true, true, IR(404, 6), IR(16328, 25), IR(0, 0), IR(266, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupReadInvocationKHR, true, true, IR(172, 4), IR(38363, 26), IR(0, 0), IR(263, 1), IR(2, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpExtInstWithForwardRefsKHR, true, true, IR(410, 5), IR(38389, 26), IR(0, 0), IR(1, 0), IR(227, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kExtension},
  {spv::Op::OpUntypedGroupAsyncCopyKHR, true, true, IR(415, 11), IR(38415, 25), IR(0, 0), IR(95, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpTraceRayKHR, false, false, IR(426, 11), IR(38440, 12), IR(0, 0), IR(62, 1), IR(28, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpExecuteCallableKHR, false, false, IR(36, 2), IR(38452, 19), IR(0, 0), IR(62, 1), IR(28, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConvertUToAccelerationStructureKHR, true, true, IR(160, 3), IR(38471, 35), IR(0, 0), IR(267, 2), IR(228, 2), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIgnoreIntersectionKHR, false, false, IR(0, 0), IR(38506, 22), IR(0, 0), IR(62, 1), IR(28, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTerminateRayKHR, false, false, IR(0, 0), IR(38528, 16), IR(0, 0), IR(62, 1), IR(28, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpSDot, true, true, IR(437, 5), IR(38591, 5), IR(196, 1), IR(269, 1), IR(162, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpUDot, true, true, IR(437, 5), IR(38604, 5), IR(197, 1), IR(269, 1), IR(162, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSUDot, true, true, IR(437, 5), IR(38617, 6), IR(198, 1), IR(269, 1), IR(162, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSDotAccSat, true, true, IR(442, 6), IR(38632, 11), IR(199, 1), IR(269, 1), IR(162, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpUDotAccSat, true, true, IR(442, 6), IR(38657, 11), IR(200, 1), IR(269, 1), IR(162, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpSUDotAccSat, true, true, IR(442, 6), IR(38682, 12), IR(201, 1), IR(269, 1), IR(162, 1), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpTypeCooperativeMatrixKHR, true, false, IR(448, 6), IR(38709, 25), IR(0, 0), IR(89, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpCooperativeMatrixLoadKHR, true, true, IR(454, 6), IR(38734, 25), IR(0, 0), IR(89, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCooperativeMatrixStoreKHR, false, false, IR(460, 5), IR(38759, 26), IR(0, 0), IR(89, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCooperativeMatrixMulAddKHR, true, true, IR(465, 6), IR(38839, 27), IR(0, 0), IR(89, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpCooperativeMatrixLengthKHR, true, true, IR(160, 3), IR(38866, 27), IR(0, 0), IR(89, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpConstantCompositeReplicateEXT, true, true, IR(160, 3), IR(38893, 30), IR(0, 0), IR(270, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantCompositeReplicateEXT, true, true, IR(160, 3), IR(38923, 34), IR(0, 0), IR(270, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpCompositeConstructReplicateEXT, true, true, IR(160, 3), IR(38957, 31), IR(0, 0), IR(270, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpTypeRayQueryKHR, true, false, IR(68, 1), IR(38988, 16), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpRayQueryInitializeKHR, false, false, IR(471, 8), IR(39004, 22), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryTerminateKHR, false, false, IR(10, 1), IR(39026, 21), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGenerateIntersectionKHR, false, false, IR(36, 2), IR(39047, 32), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryConfirmIntersectionKHR, false, false, IR(10, 1), IR(39079, 31), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryProceedKHR, true, true, IR(160, 3), IR(39110, 19), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionTypeKHR, true, true, IR(172, 4), IR(39129, 31), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpImageSampleWeightedQCOM, true, true, IR(130, 5), IR(39160, 24), IR(0, 0), IR(271, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageBoxFilterQCOM, true, true, IR(130, 5), IR(39184, 19), IR(0, 0), IR(272, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageBlockMatchSSDQCOM, true, true, IR(325, 7), IR(39203, 23), IR(0, 0), IR(273, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageBlockMatchSADQCOM, true, true, IR(325, 7), IR(39226, 23), IR(0, 0), IR(273, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpBitCastArrayQCOM, true, true, IR(160, 3), IR(39249, 17), IR(0, 0), IR(274, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpImageBlockMatchWindowSSDQCOM, true, true, IR(325, 7), IR(39266, 29), IR(0, 0), IR(275, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageBlockMatchWindowSADQCOM, true, true, IR(325, 7), IR(39295, 29), IR(0, 0), IR(275, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageBlockMatchGatherSSDQCOM, true, true, IR(325, 7), IR(39324, 29), IR(0, 0), IR(275, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageBlockMatchGatherSADQCOM, true, true, IR(325, 7), IR(39353, 29), IR(0, 0), IR(275, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpBFloat16MulAddQCOM, true, true, IR(130, 5), IR(11912, 19), IR(0, 0), IR(276, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kArithmetic},
  {spv::Op::OpImageVectorReadQCOM, true, true, IR(479, 6), IR(39412, 20), IR(0, 0), IR(222, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpImageVectorWriteQCOM, false, false, IR(485, 6), IR(39432, 21), IR(0, 0), IR(222, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpCompositeConstructCoopMatQCOM, true, true, IR(160, 3), IR(39453, 30), IR(0, 0), IR(274, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpCompositeExtractCoopMatQCOM, true, true, IR(160, 3), IR(39483, 28), IR(0, 0), IR(274, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpExtractSubArrayQCOM, true, true, IR(172, 4), IR(39511, 20), IR(0, 0), IR(274, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpImageGatherQCOM, true, true, IR(491, 7), IR(39531, 16), IR(0, 0), IR(277, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpGroupIAddNonUniformAMD, true, true, IR(283, 5), IR(39547, 23), IR(0, 0), IR(246, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFAddNonUniformAMD, true, true, IR(283, 5), IR(39570, 23), IR(0, 0), IR(246, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFMinNonUniformAMD, true, true, IR(283, 5), IR(39593, 23), IR(0, 0), IR(246, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupUMinNonUniformAMD, true, true, IR(283, 5), IR(39616, 23), IR(0, 0), IR(246, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupSMinNonUniformAMD, true, true, IR(283, 5), IR(39639, 23), IR(0, 0), IR(246, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFMaxNonUniformAMD, true, true, IR(283, 5), IR(39662, 23), IR(0, 0), IR(246, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupUMaxNonUniformAMD, true, true, IR(283, 5), IR(39685, 23), IR(0, 0), IR(246, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupSMaxNonUniformAMD, true, true, IR(283, 5), IR(39708, 23), IR(0, 0), IR(246, 1), IR(33, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpFragmentMaskFetchAMD, true, true, IR(172, 4), IR(39731, 21), IR(0, 0), IR(279, 1), IR(64, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpFragmentFetchAMD, true, true, IR(130, 5), IR(39752, 17), IR(0, 0), IR(279, 1), IR(64, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpReadClockKHR, true, true, IR(340, 3), IR(39769, 13), IR(0, 0), IR(280, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpAllocateNodePayloadsAMDX, true, true, IR(278, 5), IR(39782, 25), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpEnqueueNodePayloadsAMDX, false, false, IR(10, 1), IR(39807, 24), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTypeNodePayloadArrayAMDX, true, false, IR(87, 2), IR(39831, 25), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpFinishWritingNodePayloadAMDX, true, true, IR(160, 3), IR(39856, 29), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpNodePayloadArrayLengthAMDX, true, true, IR(160, 3), IR(39885, 27), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIsNodePayloadValidAMDX, true, true, IR(172, 4), IR(39912, 23), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConstantStringAMDX, true, false, IR(50, 2), IR(39935, 19), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpSpecConstantStringAMDX, true, false, IR(50, 2), IR(39954, 23), IR(0, 0), IR(43, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpGroupNonUniformQuadAllKHR, true, true, IR(160, 3), IR(39977, 26), IR(0, 0), IR(181, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpGroupNonUniformQuadAnyKHR, true, true, IR(160, 3), IR(40003, 26), IR(0, 0), IR(181, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpTypeBufferEXT, true, false, IR(381, 2), IR(40029, 14), IR(0, 0), IR(44, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpBufferPointerEXT, true, true, IR(160, 3), IR(40043, 17), IR(0, 0), IR(44, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpAbortKHR, false, false, IR(36, 2), IR(12275, 9), IR(0, 0), IR(281, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpUntypedImageTexelPointerEXT, true, true, IR(215, 6), IR(40060, 28), IR(0, 0), IR(44, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpMemberDecorateIdEXT, false, false, IR(165, 3), IR(40088, 20), IR(0, 0), IR(44, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpConstantSizeOfEXT, true, true, IR(160, 3), IR(40108, 18), IR(0, 0), IR(44, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConstantDataKHR, true, true, IR(498, 3), IR(12284, 16), IR(0, 0), IR(133, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantDataKHR, true, true, IR(498, 3), IR(40126, 20), IR(0, 0), IR(133, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpPoisonKHR, true, true, IR(39, 2), IR(40146, 10), IR(0, 0), IR(182, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpFreezeKHR, true, true, IR(160, 3), IR(40156, 10), IR(0, 0), IR(182, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpGetInstanceCustomIndexAtLevelAMDX, true, true, IR(160, 3), IR(40166, 34), IR(0, 0), IR(45, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpGetInstanceIdAtLevelAMDX, true, true, IR(160, 3), IR(40200, 25), IR(0, 0), IR(45, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpGetObjectToWorldAtLevelAMDX, true, true, IR(160, 3), IR(40225, 28), IR(0, 0), IR(45, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpGetWorldToObjectAtLevelAMDX, true, true, IR(160, 3), IR(40253, 28), IR(0, 0), IR(45, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionInstanceLevelAMDX, true, true, IR(172, 4), IR(40281, 41), IR(0, 0), IR(282, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionInstanceCustomIndexAtLevelAMDX, true, true, IR(130, 5), IR(40322, 54), IR(0, 0), IR(282, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionInstanceIdAtLevelAMDX, true, true, IR(130, 5), IR(40376, 45), IR(0, 0), IR(282, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionObjectToWorldAtLevelAMDX, true, true, IR(130, 5), IR(40421, 48), IR(0, 0), IR(282, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionWorldToObjectAtLevelAMDX, true, true, IR(130, 5), IR(40469, 48), IR(0, 0), IR(282, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordHitMotionNV, false, false, IR(501, 14), IR(40517, 27), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordHitWithIndexMotionNV, false, false, IR(515, 13), IR(40544, 36), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordMissMotionNV, false, false, IR(528, 7), IR(40580, 28), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetWorldToObjectNV, true, true, IR(160, 3), IR(40608, 28), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetObjectToWorldNV, true, true, IR(160, 3), IR(40636, 28), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetObjectRayDirectionNV, true, true, IR(160, 3), IR(40664, 33), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetObjectRayOriginNV, true, true, IR(160, 3), IR(40697, 30), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectTraceRayMotionNV, false, false, IR(515, 13), IR(40727, 26), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetShaderRecordBufferHandleNV, true, true, IR(160, 3), IR(40753, 39), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetShaderBindingTableRecordIndexNV, true, true, IR(160, 3), IR(40792, 44), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordEmptyNV, false, false, IR(10, 1), IR(40836, 23), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectTraceRayNV, false, false, IR(535, 12), IR(40859, 20), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordHitNV, false, false, IR(515, 13), IR(40879, 21), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordHitWithIndexNV, false, false, IR(535, 12), IR(40900, 30), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordMissNV, false, false, IR(547, 6), IR(40930, 22), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectExecuteShaderNV, false, false, IR(36, 2), IR(40952, 25), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetCurrentTimeNV, true, true, IR(160, 3), IR(40977, 26), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetAttributesNV, false, false, IR(36, 2), IR(41003, 25), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetHitKindNV, true, true, IR(160, 3), IR(41028, 22), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetPrimitiveIndexNV, true, true, IR(160, 3), IR(41050, 29), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetGeometryIndexNV, true, true, IR(160, 3), IR(41079, 28), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetInstanceIdNV, true, true, IR(160, 3), IR(41107, 25), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetInstanceCustomIndexNV, true, true, IR(160, 3), IR(41132, 34), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetWorldRayDirectionNV, true, true, IR(160, 3), IR(41166, 32), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetWorldRayOriginNV, true, true, IR(160, 3), IR(41198, 29), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetRayTMaxNV, true, true, IR(160, 3), IR(41227, 22), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetRayTMinNV, true, true, IR(160, 3), IR(41249, 22), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsEmptyNV, true, true, IR(160, 3), IR(41271, 19), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsHitNV, true, true, IR(160, 3), IR(41290, 17), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsMissNV, true, true, IR(160, 3), IR(41307, 18), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpReorderThreadWithHitObjectNV, false, false, IR(553, 3), IR(41325, 29), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpReorderThreadWithHintNV, false, false, IR(36, 2), IR(41354, 24), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTypeHitObjectNV, true, false, IR(68, 1), IR(41378, 16), IR(0, 0), IR(139, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpImageSampleFootprintNV, true, true, IR(491, 7), IR(41394, 23), IR(0, 0), IR(283, 1), IR(84, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpTypeVectorIdEXT, true, false, IR(89, 3), IR(41417, 16), IR(202, 1), IR(284, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpCooperativeVectorMatrixMulNV, true, true, IR(556, 13), IR(41457, 29), IR(0, 0), IR(286, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeVectorOuterProductAccumulateNV, false, false, IR(569, 7), IR(41486, 42), IR(0, 0), IR(287, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeVectorReduceSumAccumulateNV, false, false, IR(33, 3), IR(41528, 39), IR(0, 0), IR(287, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeVectorMatrixMulAddNV, true, true, IR(576, 16), IR(41567, 32), IR(0, 0), IR(286, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeMatrixConvertUseEXT, true, true, IR(160, 3), IR(41599, 31), IR(203, 1), IR(288, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpEmitMeshTasksEXT, false, false, IR(592, 4), IR(41657, 17), IR(0, 0), IR(55, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpSetMeshOutputsEXT, false, false, IR(36, 2), IR(41674, 18), IR(0, 0), IR(55, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpGroupNonUniformPartitionEXT, true, true, IR(160, 3), IR(41692, 28), IR(204, 1), IR(208, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kNon_Uniform},
  {spv::Op::OpWritePackedPrimitiveIndices4x8NV, false, false, IR(36, 2), IR(41747, 33), IR(0, 0), IR(52, 1), IR(18, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpFetchMicroTriangleVertexPositionNV, true, true, IR(325, 7), IR(41780, 35), IR(0, 0), IR(290, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpFetchMicroTriangleVertexBarycentricNV, true, true, IR(325, 7), IR(41815, 38), IR(0, 0), IR(290, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeVectorLoadNV, true, true, IR(596, 5), IR(41853, 24), IR(0, 0), IR(286, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCooperativeVectorStoreNV, false, false, IR(601, 4), IR(41877, 25), IR(0, 0), IR(286, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpHitObjectRecordFromQueryEXT, false, false, IR(605, 5), IR(41902, 28), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordMissEXT, false, false, IR(528, 7), IR(41930, 23), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordMissMotionEXT, false, false, IR(471, 8), IR(41953, 29), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetIntersectionTriangleVertexPositionsEXT, true, true, IR(160, 3), IR(41982, 51), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetRayFlagsEXT, true, true, IR(160, 3), IR(42033, 24), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectSetShaderBindingTableRecordIndexEXT, false, false, IR(36, 2), IR(42057, 45), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectReorderExecuteShaderEXT, false, false, IR(610, 4), IR(42102, 33), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectTraceReorderExecuteEXT, false, false, IR(614, 14), IR(42135, 32), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectTraceMotionReorderExecuteEXT, false, false, IR(628, 15), IR(42167, 38), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTypeHitObjectEXT, true, false, IR(68, 1), IR(42205, 17), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpReorderThreadWithHintEXT, false, false, IR(36, 2), IR(42222, 25), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpReorderThreadWithHitObjectEXT, false, false, IR(553, 3), IR(42247, 30), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectTraceRayEXT, false, false, IR(535, 12), IR(42277, 21), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectTraceRayMotionEXT, false, false, IR(515, 13), IR(42298, 27), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectRecordEmptyEXT, false, false, IR(10, 1), IR(42325, 24), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectExecuteShaderEXT, false, false, IR(36, 2), IR(42349, 26), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetCurrentTimeEXT, true, true, IR(160, 3), IR(42375, 27), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetAttributesEXT, false, false, IR(36, 2), IR(42402, 26), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetHitKindEXT, true, true, IR(160, 3), IR(42428, 23), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetPrimitiveIndexEXT, true, true, IR(160, 3), IR(42451, 30), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetGeometryIndexEXT, true, true, IR(160, 3), IR(42481, 29), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetInstanceIdEXT, true, true, IR(160, 3), IR(42510, 26), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetInstanceCustomIndexEXT, true, true, IR(160, 3), IR(42536, 35), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetObjectRayOriginEXT, true, true, IR(160, 3), IR(42571, 31), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetObjectRayDirectionEXT, true, true, IR(160, 3), IR(42602, 34), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetWorldRayDirectionEXT, true, true, IR(160, 3), IR(42636, 33), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetWorldRayOriginEXT, true, true, IR(160, 3), IR(42669, 30), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetObjectToWorldEXT, true, true, IR(160, 3), IR(42699, 29), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetWorldToObjectEXT, true, true, IR(160, 3), IR(42728, 29), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetRayTMaxEXT, true, true, IR(160, 3), IR(42757, 23), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpReportIntersectionKHR, true, true, IR(172, 4), IR(42780, 22), IR(205, 1), IR(56, 2), IR(24, 2), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIgnoreIntersectionNV, false, false, IR(0, 0), IR(42823, 21), IR(0, 0), IR(58, 1), IR(26, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTerminateRayNV, false, false, IR(0, 0), IR(42844, 15), IR(0, 0), IR(58, 1), IR(26, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTraceNV, false, false, IR(426, 11), IR(42859, 8), IR(0, 0), IR(58, 1), IR(26, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTraceMotionNV, false, false, IR(535, 12), IR(42867, 14), IR(0, 0), IR(59, 1), IR(27, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTraceRayMotionNV, false, false, IR(535, 12), IR(42881, 17), IR(0, 0), IR(59, 1), IR(27, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionTriangleVertexPositionsKHR, true, true, IR(172, 4), IR(42898, 50), IR(0, 0), IR(291, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTypeAccelerationStructureKHR, true, false, IR(68, 1), IR(42948, 29), IR(206, 1), IR(292, 4), IR(230, 4), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpExecuteCallableNV, false, false, IR(36, 2), IR(43005, 18), IR(0, 0), IR(58, 1), IR(26, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionClusterIdNV, true, true, IR(172, 4), IR(43023, 35), IR(207, 1), IR(66, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetClusterIdNV, true, true, IR(160, 3), IR(43081, 24), IR(0, 0), IR(66, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetRayTMinEXT, true, true, IR(160, 3), IR(43105, 23), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetShaderBindingTableRecordIndexEXT, true, true, IR(160, 3), IR(43128, 45), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetShaderRecordBufferHandleEXT, true, true, IR(160, 3), IR(43173, 40), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsEmptyEXT, true, true, IR(160, 3), IR(43213, 20), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsHitEXT, true, true, IR(160, 3), IR(43233, 18), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsMissEXT, true, true, IR(160, 3), IR(43251, 19), IR(0, 0), IR(140, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTypeCooperativeMatrixNV, true, false, IR(643, 5), IR(43270, 24), IR(0, 0), IR(296, 1), IR(92, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpCooperativeMatrixLoadNV, true, true, IR(648, 6), IR(43294, 24), IR(0, 0), IR(296, 1), IR(92, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeMatrixStoreNV, false, false, IR(654, 5), IR(43318, 25), IR(0, 0), IR(296, 1), IR(92, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeMatrixMulAddNV, true, true, IR(130, 5), IR(43343, 26), IR(0, 0), IR(296, 1), IR(92, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeMatrixLengthNV, true, true, IR(160, 3), IR(43369, 26), IR(0, 0), IR(296, 1), IR(92, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeMatrixGetCoordinateEXT, true, true, IR(172, 4), IR(14505, 34), IR(0, 0), IR(297, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpBeginInvocationInterlockEXT, false, false, IR(0, 0), IR(43395, 28), IR(0, 0), IR(298, 3), IR(93, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpEndInvocationInterlockEXT, false, false, IR(0, 0), IR(43423, 26), IR(0, 0), IR(298, 3), IR(93, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeMatrixReduceEXT, true, true, IR(659, 5), IR(43492, 27), IR(208, 1), IR(301, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kFunction},
  {spv::Op::OpCooperativeMatrixLoadTensorNV, true, true, IR(664, 7), IR(43620, 30), IR(0, 0), IR(228, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCooperativeMatrixStoreTensorNV, false, false, IR(671, 5), IR(43650, 31), IR(0, 0), IR(228, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpCooperativeMatrixPerElementOpEXT, true, true, IR(151, 5), IR(43681, 33), IR(209, 1), IR(302, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kFunction},
  {spv::Op::OpTypeTensorLayoutNV, true, false, IR(89, 3), IR(43746, 19), IR(0, 0), IR(303, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeTensorViewNV, true, false, IR(676, 4), IR(43765, 17), IR(0, 0), IR(303, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpCreateTensorLayoutNV, true, true, IR(39, 2), IR(43782, 21), IR(0, 0), IR(303, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorLayoutSetDimensionNV, true, true, IR(122, 4), IR(43803, 27), IR(0, 0), IR(303, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorLayoutSetStrideNV, true, true, IR(122, 4), IR(43830, 24), IR(0, 0), IR(303, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorLayoutSliceNV, true, true, IR(122, 4), IR(43854, 20), IR(0, 0), IR(303, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorLayoutSetClampValueNV, true, true, IR(172, 4), IR(43874, 28), IR(0, 0), IR(303, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCreateTensorViewNV, true, true, IR(39, 2), IR(43902, 19), IR(0, 0), IR(303, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorViewSetDimensionNV, true, true, IR(122, 4), IR(43921, 25), IR(0, 0), IR(303, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorViewSetStrideNV, true, true, IR(122, 4), IR(43946, 22), IR(0, 0), IR(303, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpDemoteToHelperInvocation, false, false, IR(0, 0), IR(13859, 25), IR(47, 1), IR(304, 1), IR(0, 0), SPV_SPIRV_VERSION_WORD(1,6), 0xffffffffu, PrintingClass::kControl_Flow},
  {spv::Op::OpIsHelperInvocationEXT, true, true, IR(39, 2), IR(43968, 22), IR(0, 0), IR(304, 1), IR(94, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorViewSetClipNV, true, true, IR(325, 7), IR(43990, 20), IR(0, 0), IR(303, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTensorLayoutSetBlockSizeNV, true, true, IR(122, 4), IR(44010, 27), IR(0, 0), IR(303, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpTypeCooperativeVectorMatrixEXT, true, false, IR(680, 5), IR(44037, 31), IR(0, 0), IR(305, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpCooperativeMatrixTransposeNV, true, true, IR(160, 3), IR(44068, 29), IR(0, 0), IR(307, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertUToImageNV, true, true, IR(160, 3), IR(44097, 18), IR(0, 0), IR(141, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConvertUToSamplerNV, true, true, IR(160, 3), IR(44115, 20), IR(0, 0), IR(141, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConvertImageToUNV, true, true, IR(160, 3), IR(44135, 18), IR(0, 0), IR(141, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConvertSamplerToUNV, true, true, IR(160, 3), IR(44153, 20), IR(0, 0), IR(141, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConvertUToSampledImageNV, true, true, IR(160, 3), IR(44173, 25), IR(0, 0), IR(141, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConvertSampledImageToUNV, true, true, IR(160, 3), IR(44198, 25), IR(0, 0), IR(141, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpSamplerImageAddressingModeNV, false, false, IR(0, 1), IR(44223, 29), IR(0, 0), IR(141, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRawAccessChainNV, true, true, IR(685, 7), IR(44304, 17), IR(0, 0), IR(217, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpRayQueryGetIntersectionSpherePositionNV, true, true, IR(172, 4), IR(44321, 40), IR(0, 0), IR(63, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionSphereRadiusNV, true, true, IR(172, 4), IR(44361, 38), IR(0, 0), IR(63, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionLSSPositionsNV, true, true, IR(172, 4), IR(44399, 38), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionLSSRadiiNV, true, true, IR(172, 4), IR(44437, 34), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionLSSHitValueNV, true, true, IR(172, 4), IR(44471, 37), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetSpherePositionNV, true, true, IR(160, 3), IR(44508, 29), IR(0, 0), IR(63, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetSphereRadiusNV, true, true, IR(160, 3), IR(44537, 27), IR(0, 0), IR(63, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetLSSPositionsNV, true, true, IR(160, 3), IR(44564, 27), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectGetLSSRadiiNV, true, true, IR(160, 3), IR(44591, 23), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsSphereHitNV, true, true, IR(160, 3), IR(44614, 23), IR(0, 0), IR(63, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpHitObjectIsLSSHitNV, true, true, IR(160, 3), IR(44637, 20), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryIsSphereHitNV, true, true, IR(172, 4), IR(44657, 22), IR(0, 0), IR(63, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryIsLSSHitNV, true, true, IR(172, 4), IR(44679, 19), IR(0, 0), IR(64, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpCooperativeVectorMatrixLoadEXT, true, true, IR(215, 6), IR(44698, 31), IR(0, 0), IR(111, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kCooperative_Vector},
  {spv::Op::OpCooperativeVectorMatrixMulEXT, true, true, IR(465, 6), IR(44729, 30), IR(0, 0), IR(111, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kCooperative_Vector},
  {spv::Op::OpCooperativeVectorMatrixMulAddEXT, true, true, IR(692, 7), IR(44759, 33), IR(0, 0), IR(111, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kCooperative_Vector},
  {spv::Op::OpCooperativeVectorOuterProductEXT, true, true, IR(172, 4), IR(44792, 33), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kCooperative_Vector},
  {spv::Op::OpCooperativeVectorMatrixAccumulateEXT, false, false, IR(592, 4), IR(44825, 37), IR(0, 0), IR(308, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kCooperative_Vector},
  {spv::Op::OpSubgroupShuffleINTEL, true, true, IR(172, 4), IR(14675, 21), IR(0, 0), IR(309, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupShuffleDownINTEL, true, true, IR(130, 5), IR(44862, 25), IR(0, 0), IR(309, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupShuffleUpINTEL, true, true, IR(130, 5), IR(44887, 23), IR(0, 0), IR(309, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupShuffleXorINTEL, true, true, IR(172, 4), IR(44910, 24), IR(0, 0), IR(309, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupBlockReadINTEL, true, true, IR(160, 3), IR(44934, 23), IR(0, 0), IR(310, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupBlockWriteINTEL, false, false, IR(36, 2), IR(44957, 24), IR(0, 0), IR(310, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupImageBlockReadINTEL, true, true, IR(172, 4), IR(44981, 28), IR(0, 0), IR(311, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupImageBlockWriteINTEL, false, false, IR(33, 3), IR(45009, 29), IR(0, 0), IR(311, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupImageMediaBlockReadINTEL, true, true, IR(215, 6), IR(45038, 33), IR(0, 0), IR(312, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupImageMediaBlockWriteINTEL, false, false, IR(699, 5), IR(45071, 34), IR(0, 0), IR(312, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpUCountLeadingZerosINTEL, true, true, IR(160, 3), IR(45105, 24), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpUCountTrailingZerosINTEL, true, true, IR(160, 3), IR(45129, 25), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpAbsISubINTEL, true, true, IR(172, 4), IR(45154, 13), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpAbsUSubINTEL, true, true, IR(172, 4), IR(45167, 13), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIAddSatINTEL, true, true, IR(172, 4), IR(45180, 13), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpUAddSatINTEL, true, true, IR(172, 4), IR(45193, 13), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIAverageINTEL, true, true, IR(172, 4), IR(45206, 14), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpUAverageINTEL, true, true, IR(172, 4), IR(45220, 14), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIAverageRoundedINTEL, true, true, IR(172, 4), IR(45234, 21), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpUAverageRoundedINTEL, true, true, IR(172, 4), IR(45255, 21), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpISubSatINTEL, true, true, IR(172, 4), IR(45276, 13), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpUSubSatINTEL, true, true, IR(172, 4), IR(45289, 13), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpIMul32x16INTEL, true, true, IR(172, 4), IR(45302, 15), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpUMul32x16INTEL, true, true, IR(172, 4), IR(45317, 15), IR(0, 0), IR(313, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpConstantFunctionPointerINTEL, true, true, IR(160, 3), IR(45332, 29), IR(0, 0), IR(226, 1), IR(119, 1), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFunctionPointerCallINTEL, true, true, IR(107, 3), IR(45361, 25), IR(0, 0), IR(226, 1), IR(119, 1), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpAsmTargetINTEL, true, false, IR(50, 2), IR(45386, 15), IR(0, 0), IR(145, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpAsmINTEL, true, true, IR(704, 6), IR(14893, 9), IR(0, 0), IR(145, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpAsmCallINTEL, true, true, IR(122, 4), IR(45401, 13), IR(0, 0), IR(145, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpAtomicFMinEXT, true, true, IR(235, 6), IR(45414, 14), IR(0, 0), IR(314, 4), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAtomicFMaxEXT, true, true, IR(235, 6), IR(45428, 14), IR(0, 0), IR(314, 4), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpAssumeTrueKHR, false, false, IR(10, 1), IR(45442, 14), IR(0, 0), IR(318, 1), IR(123, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpExpectKHR, true, true, IR(172, 4), IR(45456, 10), IR(0, 0), IR(318, 1), IR(123, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpDecorateString, false, false, IR(163, 2), IR(45466, 15), IR(210, 1), IR(1, 0), IR(234, 2), SPV_SPIRV_VERSION_WORD(1,4), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpMemberDecorateString, false, false, IR(165, 3), IR(45502, 21), IR(211, 1), IR(1, 0), IR(234, 2), SPV_SPIRV_VERSION_WORD(1,4), 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpVmeImageINTEL, true, true, IR(172, 4), IR(45550, 14), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeVmeImageINTEL, true, false, IR(87, 2), IR(45564, 18), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcImePayloadINTEL, true, false, IR(68, 1), IR(45582, 23), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcRefPayloadINTEL, true, false, IR(68, 1), IR(45605, 23), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcSicPayloadINTEL, true, false, IR(68, 1), IR(45628, 23), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcMcePayloadINTEL, true, false, IR(68, 1), IR(45651, 23), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcMceResultINTEL, true, false, IR(68, 1), IR(45674, 22), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcImeResultINTEL, true, false, IR(68, 1), IR(45696, 22), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcImeResultSingleReferenceStreamoutINTEL, true, false, IR(68, 1), IR(45718, 46), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcImeResultDualReferenceStreamoutINTEL, true, false, IR(68, 1), IR(45764, 44), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcImeSingleReferenceStreaminINTEL, true, false, IR(68, 1), IR(45808, 39), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcImeDualReferenceStreaminINTEL, true, false, IR(68, 1), IR(45847, 37), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcRefResultINTEL, true, false, IR(68, 1), IR(45884, 22), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeAvcSicResultINTEL, true, false, IR(68, 1), IR(45906, 22), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultInterBaseMultiReferencePenaltyINTEL, true, true, IR(172, 4), IR(45928, 60), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetInterBaseMultiReferencePenaltyINTEL, true, true, IR(172, 4), IR(45988, 53), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultInterShapePenaltyINTEL, true, true, IR(172, 4), IR(46041, 47), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetInterShapePenaltyINTEL, true, true, IR(172, 4), IR(46088, 40), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultInterDirectionPenaltyINTEL, true, true, IR(172, 4), IR(46128, 51), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetInterDirectionPenaltyINTEL, true, true, IR(172, 4), IR(46179, 44), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultIntraLumaShapePenaltyINTEL, true, true, IR(172, 4), IR(46223, 51), IR(0, 0), IR(320, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultInterMotionVectorCostTableINTEL, true, true, IR(172, 4), IR(46274, 56), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultHighPenaltyCostTableINTEL, true, true, IR(39, 2), IR(46330, 50), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultMediumPenaltyCostTableINTEL, true, true, IR(39, 2), IR(46380, 52), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultLowPenaltyCostTableINTEL, true, true, IR(39, 2), IR(46432, 49), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetMotionVectorCostFunctionINTEL, true, true, IR(215, 6), IR(46481, 47), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultIntraLumaModePenaltyINTEL, true, true, IR(172, 4), IR(46528, 50), IR(0, 0), IR(320, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultNonDcLumaIntraPenaltyINTEL, true, true, IR(39, 2), IR(46578, 51), IR(0, 0), IR(320, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetDefaultIntraChromaModeBasePenaltyINTEL, true, true, IR(39, 2), IR(46629, 56), IR(0, 0), IR(322, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetAcOnlyHaarINTEL, true, true, IR(160, 3), IR(46685, 33), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetSourceInterlacedFieldPolarityINTEL, true, true, IR(172, 4), IR(46718, 52), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetSingleReferenceInterlacedFieldPolarityINTEL, true, true, IR(172, 4), IR(46770, 61), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceSetDualReferenceInterlacedFieldPolaritiesINTEL, true, true, IR(130, 5), IR(46831, 61), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceConvertToImePayloadINTEL, true, true, IR(160, 3), IR(46892, 39), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceConvertToImeResultINTEL, true, true, IR(160, 3), IR(46931, 38), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceConvertToRefPayloadINTEL, true, true, IR(160, 3), IR(46969, 39), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceConvertToRefResultINTEL, true, true, IR(160, 3), IR(47008, 38), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceConvertToSicPayloadINTEL, true, true, IR(160, 3), IR(47046, 39), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceConvertToSicResultINTEL, true, true, IR(160, 3), IR(47085, 38), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetMotionVectorsINTEL, true, true, IR(160, 3), IR(47123, 36), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterDistortionsINTEL, true, true, IR(160, 3), IR(47159, 39), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetBestInterDistortionsINTEL, true, true, IR(160, 3), IR(47198, 43), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterMajorShapeINTEL, true, true, IR(160, 3), IR(47241, 38), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterMinorShapeINTEL, true, true, IR(160, 3), IR(47279, 38), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterDirectionsINTEL, true, true, IR(160, 3), IR(47317, 38), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterMotionVectorCountINTEL, true, true, IR(160, 3), IR(47355, 45), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterReferenceIdsINTEL, true, true, IR(160, 3), IR(47400, 40), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcMceGetInterReferenceInterlacedFieldPolaritiesINTEL, true, true, IR(130, 5), IR(47440, 62), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeInitializeINTEL, true, true, IR(130, 5), IR(47502, 30), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeSetSingleReferenceINTEL, true, true, IR(130, 5), IR(47532, 38), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeSetDualReferenceINTEL, true, true, IR(215, 6), IR(47570, 36), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeRefWindowSizeINTEL, true, true, IR(172, 4), IR(47606, 33), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeAdjustRefOffsetINTEL, true, true, IR(215, 6), IR(47639, 35), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeConvertToMcePayloadINTEL, true, true, IR(160, 3), IR(47674, 39), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeSetMaxMotionVectorCountINTEL, true, true, IR(172, 4), IR(47713, 43), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeSetUnidirectionalMixDisableINTEL, true, true, IR(160, 3), IR(47756, 47), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeSetEarlySearchTerminationThresholdINTEL, true, true, IR(172, 4), IR(47803, 54), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeSetWeightedSadINTEL, true, true, IR(172, 4), IR(47857, 34), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithSingleReferenceINTEL, true, true, IR(130, 5), IR(47891, 47), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithDualReferenceINTEL, true, true, IR(215, 6), IR(47938, 45), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithSingleReferenceStreaminINTEL, true, true, IR(215, 6), IR(47983, 55), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithDualReferenceStreaminINTEL, true, true, IR(325, 7), IR(48038, 53), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithSingleReferenceStreamoutINTEL, true, true, IR(130, 5), IR(48091, 56), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithDualReferenceStreamoutINTEL, true, true, IR(215, 6), IR(48147, 54), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithSingleReferenceStreaminoutINTEL, true, true, IR(215, 6), IR(48201, 58), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeEvaluateWithDualReferenceStreaminoutINTEL, true, true, IR(325, 7), IR(48259, 56), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeConvertToMceResultINTEL, true, true, IR(160, 3), IR(48315, 38), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetSingleReferenceStreaminINTEL, true, true, IR(160, 3), IR(48353, 46), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetDualReferenceStreaminINTEL, true, true, IR(160, 3), IR(48399, 44), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeStripSingleReferenceStreamoutINTEL, true, true, IR(160, 3), IR(48443, 49), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeStripDualReferenceStreamoutINTEL, true, true, IR(160, 3), IR(48492, 47), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetStreamoutSingleReferenceMajorShapeMotionVectorsINTEL, true, true, IR(172, 4), IR(48539, 70), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetStreamoutSingleReferenceMajorShapeDistortionsINTEL, true, true, IR(172, 4), IR(48609, 68), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetStreamoutSingleReferenceMajorShapeReferenceIdsINTEL, true, true, IR(172, 4), IR(48677, 69), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetStreamoutDualReferenceMajorShapeMotionVectorsINTEL, true, true, IR(130, 5), IR(48746, 68), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetStreamoutDualReferenceMajorShapeDistortionsINTEL, true, true, IR(130, 5), IR(48814, 66), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetStreamoutDualReferenceMajorShapeReferenceIdsINTEL, true, true, IR(130, 5), IR(48880, 67), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetBorderReachedINTEL, true, true, IR(172, 4), IR(48947, 36), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetTruncatedSearchIndicationINTEL, true, true, IR(160, 3), IR(48983, 48), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetUnidirectionalEarlySearchTerminationINTEL, true, true, IR(160, 3), IR(49031, 59), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetWeightingPatternMinimumMotionVectorINTEL, true, true, IR(160, 3), IR(49090, 58), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcImeGetWeightingPatternMinimumDistortionINTEL, true, true, IR(160, 3), IR(49148, 56), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcFmeInitializeINTEL, true, true, IR(710, 9), IR(49204, 30), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcBmeInitializeINTEL, true, true, IR(719, 10), IR(49234, 30), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefConvertToMcePayloadINTEL, true, true, IR(160, 3), IR(49264, 39), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefSetBidirectionalMixDisableINTEL, true, true, IR(160, 3), IR(49303, 46), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefSetBilinearFilterEnableINTEL, true, true, IR(160, 3), IR(49349, 43), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefEvaluateWithSingleReferenceINTEL, true, true, IR(130, 5), IR(49392, 47), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefEvaluateWithDualReferenceINTEL, true, true, IR(215, 6), IR(49439, 45), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefEvaluateWithMultiReferenceINTEL, true, true, IR(130, 5), IR(49484, 46), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefEvaluateWithMultiReferenceInterlacedINTEL, true, true, IR(215, 6), IR(49530, 56), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcRefConvertToMceResultINTEL, true, true, IR(160, 3), IR(49586, 38), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicInitializeINTEL, true, true, IR(160, 3), IR(49624, 30), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicConfigureSkcINTEL, true, true, IR(288, 8), IR(49654, 32), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicConfigureIpeLumaINTEL, true, true, IR(719, 10), IR(49686, 36), IR(0, 0), IR(320, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicConfigureIpeLumaChromaINTEL, true, true, IR(729, 13), IR(49722, 42), IR(0, 0), IR(322, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetMotionVectorMaskINTEL, true, true, IR(172, 4), IR(49764, 39), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicConvertToMcePayloadINTEL, true, true, IR(160, 3), IR(49803, 39), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicSetIntraLumaShapePenaltyINTEL, true, true, IR(172, 4), IR(49842, 44), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicSetIntraLumaModeCostFunctionINTEL, true, true, IR(215, 6), IR(49886, 48), IR(0, 0), IR(320, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicSetIntraChromaModeCostFunctionINTEL, true, true, IR(172, 4), IR(49934, 50), IR(0, 0), IR(322, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicSetBilinearFilterEnableINTEL, true, true, IR(160, 3), IR(49984, 43), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicSetSkcForwardTransformEnableINTEL, true, true, IR(172, 4), IR(50027, 48), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicSetBlockBasedRawSkipSadINTEL, true, true, IR(172, 4), IR(50075, 43), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicEvaluateIpeINTEL, true, true, IR(172, 4), IR(50118, 31), IR(0, 0), IR(320, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicEvaluateWithSingleReferenceINTEL, true, true, IR(130, 5), IR(50149, 47), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicEvaluateWithDualReferenceINTEL, true, true, IR(215, 6), IR(50196, 45), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicEvaluateWithMultiReferenceINTEL, true, true, IR(130, 5), IR(50241, 46), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicEvaluateWithMultiReferenceInterlacedINTEL, true, true, IR(215, 6), IR(50287, 56), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicConvertToMceResultINTEL, true, true, IR(160, 3), IR(50343, 38), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetIpeLumaShapeINTEL, true, true, IR(160, 3), IR(50381, 35), IR(0, 0), IR(320, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetBestIpeLumaDistortionINTEL, true, true, IR(160, 3), IR(50416, 44), IR(0, 0), IR(320, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetBestIpeChromaDistortionINTEL, true, true, IR(160, 3), IR(50460, 46), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetPackedIpeLumaModesINTEL, true, true, IR(160, 3), IR(50506, 41), IR(0, 0), IR(320, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetIpeChromaModeINTEL, true, true, IR(160, 3), IR(50547, 36), IR(0, 0), IR(322, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetPackedSkcLumaCountThresholdINTEL, true, true, IR(160, 3), IR(50583, 50), IR(0, 0), IR(320, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetPackedSkcLumaSumThresholdINTEL, true, true, IR(160, 3), IR(50633, 48), IR(0, 0), IR(320, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupAvcSicGetInterRawSadsINTEL, true, true, IR(160, 3), IR(50681, 35), IR(0, 0), IR(319, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpVariableLengthArrayINTEL, true, true, IR(160, 3), IR(15131, 25), IR(0, 0), IR(324, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpSaveMemoryINTEL, true, true, IR(39, 2), IR(50716, 16), IR(0, 0), IR(324, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpRestoreMemoryINTEL, false, false, IR(10, 1), IR(50732, 19), IR(0, 0), IR(324, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpArbitraryFloatSinCosPiALTERA, true, true, IR(742, 8), IR(50751, 29), IR(212, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatCastALTERA, true, true, IR(742, 8), IR(50808, 25), IR(213, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatCastFromIntALTERA, true, true, IR(742, 8), IR(50857, 32), IR(214, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatCastToIntALTERA, true, true, IR(742, 8), IR(50920, 30), IR(215, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatAddALTERA, true, true, IR(750, 10), IR(50979, 24), IR(216, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatSubALTERA, true, true, IR(750, 10), IR(51026, 24), IR(217, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatMulALTERA, true, true, IR(750, 10), IR(51073, 24), IR(218, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatDivALTERA, true, true, IR(750, 10), IR(51120, 24), IR(219, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatGTALTERA, true, true, IR(760, 6), IR(51167, 23), IR(220, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatGEALTERA, true, true, IR(760, 6), IR(51212, 23), IR(221, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatLTALTERA, true, true, IR(760, 6), IR(51257, 23), IR(222, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatLEALTERA, true, true, IR(760, 6), IR(51302, 23), IR(223, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatEQALTERA, true, true, IR(760, 6), IR(51347, 23), IR(224, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatRecipALTERA, true, true, IR(742, 8), IR(51392, 26), IR(225, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatRSqrtALTERA, true, true, IR(742, 8), IR(51443, 26), IR(226, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatCbrtALTERA, true, true, IR(742, 8), IR(51494, 25), IR(227, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatHypotALTERA, true, true, IR(750, 10), IR(51543, 26), IR(228, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatSqrtALTERA, true, true, IR(742, 8), IR(51594, 25), IR(229, 1), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatLogINTEL, true, true, IR(742, 8), IR(51643, 23), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatLog2INTEL, true, true, IR(742, 8), IR(51666, 24), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatLog10INTEL, true, true, IR(742, 8), IR(51690, 25), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatLog1pINTEL, true, true, IR(742, 8), IR(51715, 25), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatExpINTEL, true, true, IR(742, 8), IR(51740, 23), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatExp2INTEL, true, true, IR(742, 8), IR(51763, 24), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatExp10INTEL, true, true, IR(742, 8), IR(51787, 25), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatExpm1INTEL, true, true, IR(742, 8), IR(51812, 25), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatSinINTEL, true, true, IR(742, 8), IR(51837, 23), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatCosINTEL, true, true, IR(742, 8), IR(51860, 23), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatSinCosINTEL, true, true, IR(742, 8), IR(51883, 26), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatSinPiINTEL, true, true, IR(742, 8), IR(51909, 25), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatCosPiINTEL, true, true, IR(742, 8), IR(51934, 25), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatASinINTEL, true, true, IR(742, 8), IR(51959, 24), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatASinPiINTEL, true, true, IR(742, 8), IR(51983, 26), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatACosINTEL, true, true, IR(742, 8), IR(52009, 24), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatACosPiINTEL, true, true, IR(742, 8), IR(52033, 26), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatATanINTEL, true, true, IR(742, 8), IR(52059, 24), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatATanPiINTEL, true, true, IR(742, 8), IR(52083, 26), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatATan2INTEL, true, true, IR(750, 10), IR(52109, 25), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatPowINTEL, true, true, IR(750, 10), IR(52134, 23), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatPowRINTEL, true, true, IR(750, 10), IR(52157, 24), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpArbitraryFloatPowNINTEL, true, true, IR(750, 10), IR(52181, 24), IR(0, 0), IR(325, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpLoopControlINTEL, false, false, IR(18, 1), IR(52205, 17), IR(0, 0), IR(326, 1), IR(133, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpAliasDomainDeclINTEL, true, false, IR(68, 1), IR(52222, 21), IR(0, 0), IR(151, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpAliasScopeDeclINTEL, true, false, IR(87, 2), IR(52243, 20), IR(0, 0), IR(151, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpAliasScopeListDeclINTEL, true, false, IR(92, 2), IR(52263, 24), IR(0, 0), IR(151, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kAnnotation},
  {spv::Op::OpFixedSqrtALTERA, true, true, IR(742, 8), IR(52287, 16), IR(230, 1), IR(216, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedRecipALTERA, true, true, IR(742, 8), IR(52318, 17), IR(231, 1), IR(216, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedRsqrtALTERA, true, true, IR(742, 8), IR(52351, 17), IR(232, 1), IR(216, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedSinALTERA, true, true, IR(742, 8), IR(52384, 15), IR(233, 1), IR(216, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedCosALTERA, true, true, IR(742, 8), IR(52413, 15), IR(234, 1), IR(216, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedSinCosALTERA, true, true, IR(742, 8), IR(52442, 18), IR(235, 1), IR(216, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedSinPiALTERA, true, true, IR(742, 8), IR(52477, 17), IR(236, 1), IR(216, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedCosPiALTERA, true, true, IR(742, 8), IR(52510, 17), IR(237, 1), IR(216, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedSinCosPiALTERA, true, true, IR(742, 8), IR(52543, 20), IR(238, 1), IR(216, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedLogALTERA, true, true, IR(742, 8), IR(52582, 15), IR(239, 1), IR(216, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFixedExpALTERA, true, true, IR(742, 8), IR(52611, 15), IR(240, 1), IR(216, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpPtrCastToCrossWorkgroupALTERA, true, true, IR(160, 3), IR(52640, 30), IR(241, 1), IR(227, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpCrossWorkgroupCastToPtrALTERA, true, true, IR(160, 3), IR(52699, 30), IR(242, 1), IR(227, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpReadPipeBlockingALTERA, false, false, IR(296, 4), IR(52758, 23), IR(243, 1), IR(327, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpWritePipeBlockingALTERA, false, false, IR(296, 4), IR(52803, 24), IR(244, 1), IR(327, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpFPGARegALTERA, true, true, IR(160, 3), IR(16089, 14), IR(66, 1), IR(328, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpRayQueryGetRayTMinKHR, true, true, IR(160, 3), IR(52850, 22), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetRayFlagsKHR, true, true, IR(160, 3), IR(52872, 23), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionTKHR, true, true, IR(172, 4), IR(52895, 28), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionInstanceCustomIndexKHR, true, true, IR(172, 4), IR(52923, 46), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionInstanceIdKHR, true, true, IR(172, 4), IR(52969, 37), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionInstanceShaderBindingTableRecordOffsetKHR, true, true, IR(172, 4), IR(53006, 65), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionGeometryIndexKHR, true, true, IR(172, 4), IR(53071, 40), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionPrimitiveIndexKHR, true, true, IR(172, 4), IR(53111, 41), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionBarycentricsKHR, true, true, IR(172, 4), IR(53152, 39), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionFrontFaceKHR, true, true, IR(172, 4), IR(53191, 36), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionCandidateAABBOpaqueKHR, true, true, IR(160, 3), IR(53227, 46), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionObjectRayDirectionKHR, true, true, IR(172, 4), IR(53273, 45), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionObjectRayOriginKHR, true, true, IR(172, 4), IR(53318, 42), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetWorldRayDirectionKHR, true, true, IR(160, 3), IR(53360, 32), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetWorldRayOriginKHR, true, true, IR(160, 3), IR(53392, 29), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionObjectToWorldKHR, true, true, IR(172, 4), IR(53421, 40), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpRayQueryGetIntersectionWorldToObjectKHR, true, true, IR(172, 4), IR(53461, 40), IR(0, 0), IR(97, 1), IR(49, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpAtomicFAddEXT, true, true, IR(235, 6), IR(53501, 14), IR(0, 0), IR(329, 4), IR(170, 1), 0xffffffffu, 0xffffffffu, PrintingClass::kAtomic},
  {spv::Op::OpTypeBufferSurfaceINTEL, true, false, IR(100, 2), IR(53515, 23), IR(0, 0), IR(143, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpTypeStructContinuedINTEL, false, false, IR(766, 1), IR(53538, 25), IR(0, 0), IR(333, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kType_Declaration},
  {spv::Op::OpConstantCompositeContinuedINTEL, false, false, IR(766, 1), IR(53563, 32), IR(0, 0), IR(333, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantCompositeContinuedINTEL, false, false, IR(766, 1), IR(53595, 36), IR(0, 0), IR(333, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpCompositeConstructContinuedINTEL, false, false, IR(766, 1), IR(53631, 33), IR(0, 0), IR(333, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpConvertFToBF16INTEL, true, true, IR(160, 3), IR(53664, 20), IR(0, 0), IR(334, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpConvertBF16ToFINTEL, true, true, IR(160, 3), IR(53684, 20), IR(0, 0), IR(334, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpControlBarrierArriveEXT, false, false, IR(221, 3), IR(53704, 24), IR(245, 1), IR(335, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kBarrier},
  {spv::Op::OpControlBarrierWaitEXT, false, false, IR(221, 3), IR(53754, 22), IR(246, 1), IR(335, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kBarrier},
  {spv::Op::OpArithmeticFenceEXT, true, true, IR(160, 3), IR(16600, 19), IR(0, 0), IR(336, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpTaskSequenceCreateALTERA, true, true, IR(767, 7), IR(53800, 25), IR(247, 1), IR(337, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTaskSequenceAsyncALTERA, false, false, IR(168, 2), IR(53849, 24), IR(248, 1), IR(337, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTaskSequenceGetALTERA, true, true, IR(160, 3), IR(53896, 22), IR(249, 1), IR(337, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTaskSequenceReleaseALTERA, false, false, IR(10, 1), IR(53939, 26), IR(250, 1), IR(337, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpTypeTaskSequenceALTERA, true, false, IR(68, 1), IR(53990, 23), IR(251, 1), IR(337, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::k_exclude},
  {spv::Op::OpSubgroupBitcastShuffleINTEL, true, true, IR(160, 3), IR(16966, 28), IR(0, 0), IR(338, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpStochasticRoundFToFINTEL, true, true, IR(774, 5), IR(54035, 25), IR(0, 0), IR(339, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpClampStochasticRoundFToSINTEL, true, true, IR(774, 5), IR(54060, 30), IR(0, 0), IR(340, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpSubgroupBlockPrefetchINTEL, false, false, IR(139, 3), IR(54090, 27), IR(0, 0), IR(341, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroup2DBlockLoadINTEL, false, false, IR(779, 10), IR(54117, 25), IR(0, 0), IR(116, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroup2DBlockLoadTransformINTEL, false, false, IR(779, 10), IR(54142, 34), IR(0, 0), IR(342, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroup2DBlockLoadTransposeINTEL, false, false, IR(779, 10), IR(54176, 34), IR(0, 0), IR(343, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroup2DBlockPrefetchINTEL, false, false, IR(789, 9), IR(54210, 29), IR(0, 0), IR(116, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroup2DBlockStoreINTEL, false, false, IR(779, 10), IR(54239, 26), IR(0, 0), IR(116, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpSubgroupMatrixMultiplyAccumulateINTEL, true, true, IR(798, 7), IR(17251, 38), IR(0, 0), IR(344, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpBitwiseFunctionINTEL, true, true, IR(215, 6), IR(54327, 21), IR(0, 0), IR(345, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kBit},
  {spv::Op::OpUntypedVariableLengthArrayINTEL, true, true, IR(172, 4), IR(17317, 32), IR(0, 0), IR(346, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpConditionalExtensionINTEL, false, false, IR(45, 2), IR(54348, 26), IR(0, 0), IR(119, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kExtension},
  {spv::Op::OpConditionalEntryPointINTEL, false, false, IR(805, 5), IR(54374, 27), IR(0, 0), IR(119, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpConditionalCapabilityINTEL, false, false, IR(810, 2), IR(54401, 27), IR(0, 0), IR(119, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMode_Setting},
  {spv::Op::OpSpecConstantTargetINTEL, true, true, IR(812, 4), IR(54428, 24), IR(0, 0), IR(347, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantArchitectureINTEL, true, true, IR(816, 6), IR(54452, 30), IR(0, 0), IR(347, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpSpecConstantCapabilitiesINTEL, true, true, IR(822, 3), IR(54519, 30), IR(0, 0), IR(347, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConstant_Creation},
  {spv::Op::OpConditionalCopyObjectINTEL, true, true, IR(107, 3), IR(54549, 27), IR(0, 0), IR(119, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kComposite},
  {spv::Op::OpPredicatedLoadINTEL, true, true, IR(648, 6), IR(54576, 20), IR(0, 0), IR(348, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpPredicatedStoreINTEL, false, false, IR(601, 4), IR(54596, 21), IR(0, 0), IR(348, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpPauseINTEL, false, false, IR(10, 1), IR(17561, 11), IR(0, 0), IR(349, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMiscellaneous},
  {spv::Op::OpGroupIMulKHR, true, true, IR(283, 5), IR(54617, 13), IR(0, 0), IR(350, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupFMulKHR, true, true, IR(283, 5), IR(54630, 13), IR(0, 0), IR(350, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupBitwiseAndKHR, true, true, IR(283, 5), IR(54643, 19), IR(0, 0), IR(350, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupBitwiseOrKHR, true, true, IR(283, 5), IR(54662, 18), IR(0, 0), IR(350, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupBitwiseXorKHR, true, true, IR(283, 5), IR(54680, 19), IR(0, 0), IR(350, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupLogicalAndKHR, true, true, IR(283, 5), IR(54699, 19), IR(0, 0), IR(350, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupLogicalOrKHR, true, true, IR(283, 5), IR(54718, 18), IR(0, 0), IR(350, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpGroupLogicalXorKHR, true, true, IR(283, 5), IR(54736, 19), IR(0, 0), IR(350, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kGroup},
  {spv::Op::OpClampConvertFToSINTEL, true, true, IR(160, 3), IR(54755, 22), IR(0, 0), IR(340, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpRoundFToTF32INTEL, true, true, IR(160, 3), IR(54777, 18), IR(0, 0), IR(351, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kConversion},
  {spv::Op::OpMaskedGatherINTEL, true, true, IR(825, 6), IR(54795, 18), IR(0, 0), IR(352, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpMaskedScatterINTEL, false, false, IR(831, 4), IR(54813, 19), IR(0, 0), IR(352, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kMemory},
  {spv::Op::OpConvertHandleToImageINTEL, true, true, IR(160, 3), IR(54832, 26), IR(0, 0), IR(353, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpConvertHandleToSamplerINTEL, true, true, IR(160, 3), IR(54858, 28), IR(0, 0), IR(353, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpConvertHandleToSampledImageINTEL, true, true, IR(160, 3), IR(54886, 33), IR(0, 0), IR(353, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kImage},
  {spv::Op::OpFDot2MixAcc32VALVE, true, true, IR(130, 5), IR(54919, 19), IR(0, 0), IR(354, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpFDot2MixAcc16VALVE, true, true, IR(130, 5), IR(54938, 19), IR(0, 0), IR(356, 2), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
  {spv::Op::OpFDot4MixAcc32VALVE, true, true, IR(130, 5), IR(54957, 19), IR(0, 0), IR(358, 1), IR(0, 0), 0xffffffffu, 0xffffffffu, PrintingClass::kReserved},
}};

// Opcode strings (without the 'Op' prefix) and opcode values, ordered by name.
// The fields in order are:
//   name, either the primary name or an alias, indexing into kStrings
//   index into kInstructionDesc
static const std::array<NameIndex, 957> kInstructionNames{{
  {IR(12275, 9), 443}, // 0 AbortKHR
  {IR(45154, 13), 621}, // 1 AbsISubINTEL
  {IR(45167, 13), 622}, // 2 AbsUSubINTEL
  {IR(33019, 12), 58}, // 3 AccessChain
  {IR(52222, 21), 807}, // 4 AliasDomainDeclINTEL
  {IR(52243, 20), 808}, // 5 AliasScopeDeclINTEL
  {IR(52263, 24), 809}, // 6 AliasScopeListDeclINTEL
  {IR(34316, 4), 143}, // 7 All
  {IR(39782, 25), 431}, // 8 AllocateNodePayloadsAMDX
  {IR(34312, 4), 142}, // 9 Any
  {IR(52009, 24), 798}, // 10 ArbitraryFloatACosINTEL
  {IR(52033, 26), 799}, // 11 ArbitraryFloatACosPiINTEL
  {IR(51959, 24), 796}, // 12 ArbitraryFloatASinINTEL
  {IR(51983, 26), 797}, // 13 ArbitraryFloatASinPiINTEL
  {IR(52109, 25), 802}, // 14 ArbitraryFloatATan2INTEL
  {IR(52059, 24), 800}, // 15 ArbitraryFloatATanINTEL
  {IR(52083, 26), 801}, // 16 ArbitraryFloatATanPiINTEL
  {IR(50979, 24), 769}, // 17 ArbitraryFloatAddALTERA
  {IR(51003, 23), 769}, // 18 ArbitraryFloatAddINTEL
  {IR(50808, 25), 766}, // 19 ArbitraryFloatCastALTERA
  {IR(50857, 32), 767}, // 20 ArbitraryFloatCastFromIntALTERA
  {IR(50889, 31), 767}, // 21 ArbitraryFloatCastFromIntINTEL
  {IR(50833, 24), 766}, // 22 ArbitraryFloatCastINTEL
  {IR(50920, 30), 768}, // 23 ArbitraryFloatCastToIntALTERA
  {IR(50950, 29), 768}, // 24 ArbitraryFloatCastToIntINTEL
  {IR(51494, 25), 780}, // 25 ArbitraryFloatCbrtALTERA
  {IR(51519, 24), 780}, // 26 ArbitraryFloatCbrtINTEL
  {IR(51860, 23), 792}, // 27 ArbitraryFloatCosINTEL
  {IR(51934, 25), 795}, // 28 ArbitraryFloatCosPiINTEL
  {IR(51120, 24), 772}, // 29 ArbitraryFloatDivALTERA
  {IR(51144, 23), 772}, // 30 ArbitraryFloatDivINTEL
  {IR(51347, 23), 777}, // 31 ArbitraryFloatEQALTERA
  {IR(51370, 22), 777}, // 32 ArbitraryFloatEQINTEL
  {IR(51787, 25), 789}, // 33 ArbitraryFloatExp10INTEL
  {IR(51763, 24), 788}, // 34 ArbitraryFloatExp2INTEL
  {IR(51740, 23), 787}, // 35 ArbitraryFloatExpINTEL
  {IR(51812, 25), 790}, // 36 ArbitraryFloatExpm1INTEL
  {IR(51212, 23), 774}, // 37 ArbitraryFloatGEALTERA
  {IR(51235, 22), 774}, // 38 ArbitraryFloatGEINTEL
  {IR(51167, 23), 773}, // 39 ArbitraryFloatGTALTERA
  {IR(51190, 22), 773}, // 40 ArbitraryFloatGTINTEL
  {IR(51543, 26), 781}, // 41 ArbitraryFloatHypotALTERA
  {IR(51569, 25), 781}, // 42 ArbitraryFloatHypotINTEL
  {IR(51302, 23), 776}, // 43 ArbitraryFloatLEALTERA
  {IR(51325, 22), 776}, // 44 ArbitraryFloatLEINTEL
  {IR(51257, 23), 775}, // 45 ArbitraryFloatLTALTERA
  {IR(51280, 22), 775}, // 46 ArbitraryFloatLTINTEL
  {IR(51690, 25), 785}, // 47 ArbitraryFloatLog10INTEL
  {IR(51715, 25), 786}, // 48 ArbitraryFloatLog1pINTEL
  {IR(51666, 24), 784}, // 49 ArbitraryFloatLog2INTEL
  {IR(51643, 23), 783}, // 50 ArbitraryFloatLogINTEL
  {IR(51073, 24), 771}, // 51 ArbitraryFloatMulALTERA
  {IR(51097, 23), 771}, // 52 ArbitraryFloatMulINTEL
  {IR(52134, 23), 803}, // 53 ArbitraryFloatPowINTEL
  {IR(52181, 24), 805}, // 54 ArbitraryFloatPowNINTEL
  {IR(52157, 24), 804}, // 55 ArbitraryFloatPowRINTEL
  {IR(51443, 26), 779}, // 56 ArbitraryFloatRSqrtALTERA
  {IR(51469, 25), 779}, // 57 ArbitraryFloatRSqrtINTEL
  {IR(51392, 26), 778}, // 58 ArbitraryFloatRecipALTERA
  {IR(51418, 25), 778}, // 59 ArbitraryFloatRecipINTEL
  {IR(51883, 26), 793}, // 60 ArbitraryFloatSinCosINTEL
  {IR(50751, 29), 765}, // 61 ArbitraryFloatSinCosPiALTERA
  {IR(50780, 28), 765}, // 62 ArbitraryFloatSinCosPiINTEL
  {IR(51837, 23), 791}, // 63 ArbitraryFloatSinINTEL
  {IR(51909, 25), 794}, // 64 ArbitraryFloatSinPiINTEL
  {IR(51594, 25), 782}, // 65 ArbitraryFloatSqrtALTERA
  {IR(51619, 24), 782}, // 66 ArbitraryFloatSqrtINTEL
  {IR(51026, 24), 770}, // 67 ArbitraryFloatSubALTERA
  {IR(51050, 23), 770}, // 68 ArbitraryFloatSubINTEL
  {IR(16600, 19), 853}, // 69 ArithmeticFenceEXT
  {IR(33066, 12), 61}, // 70 ArrayLength
  {IR(45401, 13), 637}, // 71 AsmCallINTEL
  {IR(14893, 9), 636}, // 72 AsmINTEL
  {IR(45386, 15), 635}, // 73 AsmTargetINTEL
  {IR(45442, 14), 640}, // 74 AssumeTrueKHR
  {IR(35338, 10), 220}, // 75 AtomicAnd
  {IR(35190, 22), 210}, // 76 AtomicCompareExchange
  {IR(35212, 26), 211}, // 77 AtomicCompareExchangeWeak
  {IR(35175, 15), 209}, // 78 AtomicExchange
  {IR(53501, 14), 843}, // 79 AtomicFAddEXT
  {IR(45428, 14), 639}, // 80 AtomicFMaxEXT
  {IR(45414, 14), 638}, // 81 AtomicFMinEXT
  {IR(36723, 16), 292}, // 82 AtomicFlagClear
  {IR(36702, 21), 291}, // 83 AtomicFlagTestAndSet
  {IR(35272, 11), 214}, // 84 AtomicIAdd
  {IR(35255, 17), 213}, // 85 AtomicIDecrement
  {IR(35238, 17), 212}, // 86 AtomicIIncrement
  {IR(35283, 11), 215}, // 87 AtomicISub
  {IR(35152, 11), 207}, // 88 AtomicLoad
  {IR(35348, 9), 221}, // 89 AtomicOr
  {IR(35316, 11), 218}, // 90 AtomicSMax
  {IR(35294, 11), 216}, // 91 AtomicSMin
  {IR(35163, 12), 208}, // 92 AtomicStore
  {IR(35327, 11), 219}, // 93 AtomicUMax
  {IR(35305, 11), 217}, // 94 AtomicUMin
  {IR(35357, 10), 222}, // 95 AtomicXor
  {IR(11912, 19), 413}, // 96 BFloat16MulAddQCOM
  {IR(43395, 28), 561}, // 97 BeginInvocationInterlockEXT
  {IR(39249, 17), 408}, // 98 BitCastArrayQCOM
  {IR(34936, 9), 191}, // 99 BitCount
  {IR(34876, 15), 187}, // 100 BitFieldInsert
  {IR(34891, 17), 188}, // 101 BitFieldSExtract
  {IR(34908, 17), 189}, // 102 BitFieldUExtract
  {IR(34925, 11), 190}, // 103 BitReverse
  {IR(34064, 8), 114}, // 104 Bitcast
  {IR(11139, 18), 358}, // 105 BitcastExtractEXT
  {IR(34861, 11), 185}, // 106 BitwiseAnd
  {IR(54327, 21), 869}, // 107 BitwiseFunctionINTEL
  {IR(34840, 10), 183}, // 108 BitwiseOr
  {IR(34850, 11), 184}, // 109 BitwiseXor
  {IR(35467, 7), 227}, // 110 Branch
  {IR(35474, 18), 228}, // 111 BranchConditional
  {IR(40043, 17), 442}, // 112 BufferPointerEXT
  {IR(36335, 13), 277}, // 113 BuildNDRange
  {IR(32080, 11), 15}, // 114 Capability
  {IR(36293, 26), 275}, // 115 CaptureEventProfilingInfo
  {IR(54755, 22), 889}, // 116 ClampConvertFToSINTEL
  {IR(54060, 30), 861}, // 117 ClampStochasticRoundFToSINTEL
  {IR(37799, 23), 344}, // 118 ColorAttachmentReadEXT
  {IR(35885, 15), 255}, // 119 CommitReadPipe
  {IR(35900, 16), 256}, // 120 CommitWritePipe
  {IR(33326, 19), 72}, // 121 CompositeConstruct
  {IR(53631, 33), 848}, // 122 CompositeConstructContinuedINTEL
  {IR(39453, 30), 416}, // 123 CompositeConstructCoopMatQCOM
  {IR(38957, 31), 396}, // 124 CompositeConstructReplicateEXT
  {IR(33345, 17), 73}, // 125 CompositeExtract
  {IR(39483, 28), 417}, // 126 CompositeExtractCoopMatQCOM
  {IR(33362, 16), 74}, // 127 CompositeInsert
  {IR(54401, 27), 873}, // 128 ConditionalCapabilityINTEL
  {IR(54549, 27), 877}, // 129 ConditionalCopyObjectINTEL
  {IR(54374, 27), 872}, // 130 ConditionalEntryPointINTEL
  {IR(54348, 26), 871}, // 131 ConditionalExtensionINTEL
  {IR(19524, 9), 39}, // 132 Constant
  {IR(32586, 18), 40}, // 133 ConstantComposite
  {IR(53563, 32), 846}, // 134 ConstantCompositeContinuedINTEL
  {IR(38893, 30), 394}, // 135 ConstantCompositeReplicateEXT
  {IR(12284, 16), 447}, // 136 ConstantDataKHR
  {IR(32534, 14), 38}, // 137 ConstantFalse
  {IR(45332, 29), 633}, // 138 ConstantFunctionPointerINTEL
  {IR(32698, 13), 42}, // 139 ConstantNull
  {IR(36778, 20), 296}, // 140 ConstantPipeStorage
  {IR(32682, 16), 41}, // 141 ConstantSampler
  {IR(40108, 18), 446}, // 142 ConstantSizeOfEXT
  {IR(39935, 19), 437}, // 143 ConstantStringAMDX
  {IR(32521, 13), 37}, // 144 ConstantTrue
  {IR(35123, 15), 205}, // 145 ControlBarrier
  {IR(53704, 24), 851}, // 146 ControlBarrierArriveEXT
  {IR(53728, 26), 851}, // 147 ControlBarrierArriveINTEL
  {IR(53754, 22), 852}, // 148 ControlBarrierWaitEXT
  {IR(53776, 24), 852}, // 149 ControlBarrierWaitINTEL
  {IR(53684, 20), 850}, // 150 ConvertBF16ToFINTEL
  {IR(53664, 20), 849}, // 151 ConvertFToBF16INTEL
  {IR(33870, 12), 100}, // 152 ConvertFToS
  {IR(33858, 12), 99}, // 153 ConvertFToU
  {IR(54832, 26), 893}, // 154 ConvertHandleToImageINTEL
  {IR(54886, 33), 895}, // 155 ConvertHandleToSampledImageINTEL
  {IR(54858, 28), 894}, // 156 ConvertHandleToSamplerINTEL
  {IR(44135, 18), 585}, // 157 ConvertImageToUNV
  {IR(33947, 14), 107}, // 158 ConvertPtrToU
  {IR(33882, 12), 101}, // 159 ConvertSToF
  {IR(44198, 25), 588}, // 160 ConvertSampledImageToUNV
  {IR(44153, 20), 586}, // 161 ConvertSamplerToUNV
  {IR(38471, 35), 380}, // 162 ConvertUToAccelerationStructureKHR
  {IR(33894, 12), 102}, // 163 ConvertUToF
  {IR(44097, 18), 583}, // 164 ConvertUToImageNV
  {IR(33991, 14), 110}, // 165 ConvertUToPtr
  {IR(44173, 25), 587}, // 166 ConvertUToSampledImageNV
  {IR(44115, 20), 584}, // 167 ConvertUToSamplerNV
  {IR(41630, 27), 499}, // 168 CooperativeMatrixConvertNV
  {IR(41599, 31), 499}, // 169 CooperativeMatrixConvertUseEXT
  {IR(14505, 34), 560}, // 170 CooperativeMatrixGetCoordinateEXT
  {IR(38866, 27), 393}, // 171 CooperativeMatrixLengthKHR
  {IR(43369, 26), 559}, // 172 CooperativeMatrixLengthNV
  {IR(38734, 25), 390}, // 173 CooperativeMatrixLoadKHR
  {IR(43294, 24), 556}, // 174 CooperativeMatrixLoadNV
  {IR(43620, 30), 564}, // 175 CooperativeMatrixLoadTensorNV
  {IR(38839, 27), 392}, // 176 CooperativeMatrixMulAddKHR
  {IR(43343, 26), 558}, // 177 CooperativeMatrixMulAddNV
  {IR(43681, 33), 566}, // 178 CooperativeMatrixPerElementOpEXT
  {IR(43714, 32), 566}, // 179 CooperativeMatrixPerElementOpNV
  {IR(43492, 27), 563}, // 180 CooperativeMatrixReduceEXT
  {IR(43519, 26), 563}, // 181 CooperativeMatrixReduceNV
  {IR(38759, 26), 391}, // 182 CooperativeMatrixStoreKHR
  {IR(43318, 25), 557}, // 183 CooperativeMatrixStoreNV
  {IR(43650, 31), 565}, // 184 CooperativeMatrixStoreTensorNV
  {IR(44068, 29), 582}, // 185 CooperativeMatrixTransposeNV
  {IR(41853, 24), 506}, // 186 CooperativeVectorLoadNV
  {IR(44825, 37), 608}, // 187 CooperativeVectorMatrixAccumulateEXT
  {IR(44698, 31), 604}, // 188 CooperativeVectorMatrixLoadEXT
  {IR(44759, 33), 606}, // 189 CooperativeVectorMatrixMulAddEXT
  {IR(41567, 32), 498}, // 190 CooperativeVectorMatrixMulAddNV
  {IR(44729, 30), 605}, // 191 CooperativeVectorMatrixMulEXT
  {IR(41457, 29), 495}, // 192 CooperativeVectorMatrixMulNV
  {IR(41486, 42), 496}, // 193 CooperativeVectorOuterProductAccumulateNV
  {IR(44792, 33), 607}, // 194 CooperativeVectorOuterProductEXT
  {IR(41528, 39), 497}, // 195 CooperativeVectorReduceSumAccumulateNV
  {IR(41877, 25), 507}, // 196 CooperativeVectorStoreNV
  {IR(37758, 12), 340}, // 197 CopyLogical
  {IR(32992, 11), 56}, // 198 CopyMemory
  {IR(33003, 16), 57}, // 199 CopyMemorySized
  {IR(33378, 11), 75}, // 200 CopyObject
  {IR(36798, 26), 297}, // 201 CreatePipeFromPipeStorage
  {IR(43782, 21), 569}, // 202 CreateTensorLayoutNV
  {IR(43902, 19), 574}, // 203 CreateTensorViewNV
  {IR(36245, 16), 272}, // 204 CreateUserEvent
  {IR(52699, 30), 822}, // 205 CrossWorkgroupCastToPtrALTERA
  {IR(52729, 29), 822}, // 206 CrossWorkgroupCastToPtrINTEL
  {IR(34945, 5), 192}, // 207 DPdx
  {IR(34991, 11), 198}, // 208 DPdxCoarse
  {IR(34962, 9), 195}, // 209 DPdxFine
  {IR(34950, 5), 193}, // 210 DPdy
  {IR(35002, 11), 199}, // 211 DPdyCoarse
  {IR(34971, 9), 196}, // 212 DPdyFine
  {IR(33152, 9), 64}, // 213 Decorate
  {IR(36975, 11), 305}, // 214 DecorateId
  {IR(45466, 15), 642}, // 215 DecorateString
  {IR(45481, 21), 642}, // 216 DecorateStringGOOGLE
  {IR(33176, 16), 66}, // 217 DecorationGroup
  {IR(13859, 25), 577}, // 218 DemoteToHelperInvocation
  {IR(13884, 28), 577}, // 219 DemoteToHelperInvocationEXT
  {IR(37822, 23), 345}, // 220 DepthAttachmentReadEXT
  {IR(34261, 4), 137}, // 221 Dot
  {IR(41657, 17), 500}, // 222 EmitMeshTasksEXT
  {IR(35050, 17), 203}, // 223 EmitStreamVertex
  {IR(35026, 11), 201}, // 224 EmitVertex
  {IR(43423, 26), 562}, // 225 EndInvocationInterlockEXT
  {IR(35037, 13), 202}, // 226 EndPrimitive
  {IR(35067, 19), 204}, // 227 EndStreamPrimitive
  {IR(36081, 14), 265}, // 228 EnqueueKernel
  {IR(36067, 14), 264}, // 229 EnqueueMarker
  {IR(39807, 24), 432}, // 230 EnqueueNodePayloadsAMDX
  {IR(31995, 11), 13}, // 231 EntryPoint
  {IR(38452, 19), 379}, // 232 ExecuteCallableKHR
  {IR(43005, 18), 546}, // 233 ExecuteCallableNV
  {IR(32038, 14), 14}, // 234 ExecutionMode
  {IR(36959, 16), 304}, // 235 ExecutionModeId
  {IR(45456, 10), 641}, // 236 ExpectKHR
  {IR(31849, 8), 11}, // 237 ExtInst
  {IR(31789, 14), 10}, // 238 ExtInstImport
  {IR(38389, 26), 376}, // 239 ExtInstWithForwardRefsKHR
  {IR(31779, 10), 9}, // 240 Extension
  {IR(39511, 20), 418}, // 241 ExtractSubArrayQCOM
  {IR(34093, 5), 118}, // 242 FAdd
  {IR(33924, 9), 105}, // 243 FConvert
  {IR(34128, 5), 125}, // 244 FDiv
  {IR(54938, 19), 897}, // 245 FDot2MixAcc16VALVE
  {IR(54919, 19), 896}, // 246 FDot2MixAcc32VALVE
  {IR(54957, 19), 898}, // 247 FDot4MixAcc32VALVE
  {IR(34153, 5), 130}, // 248 FMod
  {IR(34113, 5), 122}, // 249 FMul
  {IR(34080, 8), 116}, // 250 FNegate
  {IR(34590, 10), 168}, // 251 FOrdEqual
  {IR(34668, 16), 174}, // 252 FOrdGreaterThan
  {IR(34740, 21), 178}, // 253 FOrdGreaterThanEqual
  {IR(34640, 13), 172}, // 254 FOrdLessThan
  {IR(34702, 18), 176}, // 255 FOrdLessThanEqual
  {IR(34612, 13), 170}, // 256 FOrdNotEqual
  {IR(16089, 14), 825}, // 257 FPGARegALTERA
  {IR(16103, 13), 825}, // 258 FPGARegINTEL
  {IR(34148, 5), 129}, // 259 FRem
  {IR(34103, 5), 120}, // 260 FSub
  {IR(34600, 12), 169}, // 261 FUnordEqual
  {IR(34684, 18), 175}, // 262 FUnordGreaterThan
  {IR(34761, 23), 179}, // 263 FUnordGreaterThanEqual
  {IR(34653, 15), 173}, // 264 FUnordLessThan
  {IR(34720, 20), 177}, // 265 FUnordLessThanEqual
  {IR(34625, 15), 171}, // 266 FUnordNotEqual
  {IR(41815, 38), 505}, // 267 FetchMicroTriangleVertexBarycentricNV
  {IR(41780, 35), 504}, // 268 FetchMicroTriangleVertexPositionNV
  {IR(39856, 29), 434}, // 269 FinishWritingNodePayloadAMDX
  {IR(52413, 15), 814}, // 270 FixedCosALTERA
  {IR(52428, 14), 814}, // 271 FixedCosINTEL
  {IR(52510, 17), 817}, // 272 FixedCosPiALTERA
  {IR(52527, 16), 817}, // 273 FixedCosPiINTEL
  {IR(52611, 15), 820}, // 274 FixedExpALTERA
  {IR(52626, 14), 820}, // 275 FixedExpINTEL
  {IR(52582, 15), 819}, // 276 FixedLogALTERA
  {IR(52597, 14), 819}, // 277 FixedLogINTEL
  {IR(52318, 17), 811}, // 278 FixedRecipALTERA
  {IR(52335, 16), 811}, // 279 FixedRecipINTEL
  {IR(52351, 17), 812}, // 280 FixedRsqrtALTERA
  {IR(52368, 16), 812}, // 281 FixedRsqrtINTEL
  {IR(52384, 15), 813}, // 282 FixedSinALTERA
  {IR(52442, 18), 815}, // 283 FixedSinCosALTERA
  {IR(52460, 17), 815}, // 284 FixedSinCosINTEL
  {IR(52543, 20), 818}, // 285 FixedSinCosPiALTERA
  {IR(52563, 19), 818}, // 286 FixedSinCosPiINTEL
  {IR(52399, 14), 813}, // 287 FixedSinINTEL
  {IR(52477, 17), 816}, // 288 FixedSinPiALTERA
  {IR(52494, 16), 816}, // 289 FixedSinPiINTEL
  {IR(52287, 16), 810}, // 290 FixedSqrtALTERA
  {IR(52303, 15), 810}, // 291 FixedSqrtINTEL
  {IR(38306, 7), 370}, // 292 FmaKHR
  {IR(39752, 17), 429}, // 293 FragmentFetchAMD
  {IR(39731, 21), 428}, // 294 FragmentMaskFetchAMD
  {IR(40156, 10), 450}, // 295 FreezeKHR
  {IR(30828, 9), 48}, // 296 Function
  {IR(32901, 13), 51}, // 297 FunctionCall
  {IR(32889, 12), 50}, // 298 FunctionEnd
  {IR(32871, 18), 49}, // 299 FunctionParameter
  {IR(45361, 25), 634}, // 300 FunctionPointerCallINTEL
  {IR(34955, 7), 194}, // 301 Fwidth
  {IR(35013, 13), 200}, // 302 FwidthCoarse
  {IR(34980, 11), 197}, // 303 FwidthFine
  {IR(34022, 17), 112}, // 304 GenericCastToPtr
  {IR(34039, 25), 113}, // 305 GenericCastToPtrExplicit
  {IR(33078, 23), 62}, // 306 GenericPtrMemSemantics
  {IR(36319, 16), 276}, // 307 GetDefaultQueue
  {IR(40166, 34), 451}, // 308 GetInstanceCustomIndexAtLevelAMDX
  {IR(40200, 25), 452}, // 309 GetInstanceIdAtLevelAMDX
  {IR(36824, 35), 298}, // 310 GetKernelLocalSizeForSubgroupCount
  {IR(36859, 25), 299}, // 311 GetKernelMaxNumSubgroups
  {IR(36125, 32), 267}, // 312 GetKernelNDrangeMaxSubGroupSize
  {IR(36095, 30), 266}, // 313 GetKernelNDrangeSubGroupCount
  {IR(36180, 40), 269}, // 314 GetKernelPreferredWorkGroupSizeMultiple
  {IR(36157, 23), 268}, // 315 GetKernelWorkGroupSize
  {IR(35951, 18), 259}, // 316 GetMaxPipePackets
  {IR(35933, 18), 258}, // 317 GetNumPipePackets
  {IR(40225, 28), 453}, // 318 GetObjectToWorldAtLevelAMDX
  {IR(40253, 28), 454}, // 319 GetWorldToObjectAtLevelAMDX
  {IR(10992, 9), 353}, // 320 GraphARM
  {IR(37974, 17), 351}, // 321 GraphConstantARM
  {IR(38042, 12), 356}, // 322 GraphEndARM
  {IR(37991, 19), 352}, // 323 GraphEntryPointARM
  {IR(38010, 14), 354}, // 324 GraphInputARM
  {IR(38024, 18), 355}, // 325 GraphSetOutputARM
  {IR(35638, 9), 238}, // 326 GroupAll
  {IR(35647, 9), 239}, // 327 GroupAny
  {IR(35607, 15), 236}, // 328 GroupAsyncCopy
  {IR(54643, 19), 883}, // 329 GroupBitwiseAndKHR
  {IR(54662, 18), 884}, // 330 GroupBitwiseOrKHR
  {IR(54680, 19), 885}, // 331 GroupBitwiseXorKHR
  {IR(35656, 15), 240}, // 332 GroupBroadcast
  {IR(36026, 20), 262}, // 333 GroupCommitReadPipe
  {IR(36046, 21), 263}, // 334 GroupCommitWritePipe
  {IR(33192, 14), 67}, // 335 GroupDecorate
  {IR(35714, 10), 242}, // 336 GroupFAdd
  {IR(39570, 23), 421}, // 337 GroupFAddNonUniformAMD
  {IR(35754, 10), 246}, // 338 GroupFMax
  {IR(39662, 23), 425}, // 339 GroupFMaxNonUniformAMD
  {IR(35724, 10), 243}, // 340 GroupFMin
  {IR(39593, 23), 422}, // 341 GroupFMinNonUniformAMD
  {IR(54630, 13), 882}, // 342 GroupFMulKHR
  {IR(35704, 10), 241}, // 343 GroupIAdd
  {IR(39547, 23), 420}, // 344 GroupIAddNonUniformAMD
  {IR(54617, 13), 881}, // 345 GroupIMulKHR
  {IR(54699, 19), 886}, // 346 GroupLogicalAndKHR
  {IR(54718, 18), 887}, // 347 GroupLogicalOrKHR
  {IR(54736, 19), 888}, // 348 GroupLogicalXorKHR
  {IR(33251, 20), 68}, // 349 GroupMemberDecorate
  {IR(37007, 19), 307}, // 350 GroupNonUniformAll
  {IR(37045, 24), 309}, // 351 GroupNonUniformAllEqual
  {IR(37026, 19), 308}, // 352 GroupNonUniformAny
  {IR(7419, 22), 312}, // 353 GroupNonUniformBallot
  {IR(37185, 30), 315}, // 354 GroupNonUniformBallotBitCount
  {IR(37153, 32), 314}, // 355 GroupNonUniformBallotBitExtract
  {IR(37215, 29), 316}, // 356 GroupNonUniformBallotFindLSB
  {IR(37244, 29), 317}, // 357 GroupNonUniformBallotFindMSB
  {IR(37551, 26), 332}, // 358 GroupNonUniformBitwiseAnd
  {IR(37577, 25), 333}, // 359 GroupNonUniformBitwiseOr
  {IR(37602, 26), 334}, // 360 GroupNonUniformBitwiseXor
  {IR(37069, 25), 310}, // 361 GroupNonUniformBroadcast
  {IR(37094, 30), 311}, // 362 GroupNonUniformBroadcastFirst
  {IR(36986, 21), 306}, // 363 GroupNonUniformElect
  {IR(37371, 20), 323}, // 364 GroupNonUniformFAdd
  {IR(37531, 20), 331}, // 365 GroupNonUniformFMax
  {IR(37471, 20), 328}, // 366 GroupNonUniformFMin
  {IR(37411, 20), 325}, // 367 GroupNonUniformFMul
  {IR(37351, 20), 322}, // 368 GroupNonUniformIAdd
  {IR(37391, 20), 324}, // 369 GroupNonUniformIMul
  {IR(37124, 29), 313}, // 370 GroupNonUniformInverseBallot
  {IR(37628, 26), 335}, // 371 GroupNonUniformLogicalAnd
  {IR(37654, 25), 336}, // 372 GroupNonUniformLogicalOr
  {IR(37679, 26), 337}, // 373 GroupNonUniformLogicalXor
  {IR(41692, 28), 502}, // 374 GroupNonUniformPartitionEXT
  {IR(41720, 27), 502}, // 375 GroupNonUniformPartitionNV
  {IR(39977, 26), 439}, // 376 GroupNonUniformQuadAllKHR
  {IR(40003, 26), 440}, // 377 GroupNonUniformQuadAnyKHR
  {IR(37705, 29), 338}, // 378 GroupNonUniformQuadBroadcast
  {IR(37734, 24), 339}, // 379 GroupNonUniformQuadSwap
  {IR(16328, 25), 374}, // 380 GroupNonUniformRotateKHR
  {IR(37491, 20), 329}, // 381 GroupNonUniformSMax
  {IR(37431, 20), 326}, // 382 GroupNonUniformSMin
  {IR(10701, 23), 318}, // 383 GroupNonUniformShuffle
  {IR(37324, 27), 321}, // 384 GroupNonUniformShuffleDown
  {IR(37299, 25), 320}, // 385 GroupNonUniformShuffleUp
  {IR(37273, 26), 319}, // 386 GroupNonUniformShuffleXor
  {IR(37511, 20), 330}, // 387 GroupNonUniformUMax
  {IR(37451, 20), 327}, // 388 GroupNonUniformUMin
  {IR(35969, 28), 260}, // 389 GroupReserveReadPipePackets
  {IR(35997, 29), 261}, // 390 GroupReserveWritePipePackets
  {IR(35774, 10), 248}, // 391 GroupSMax
  {IR(39708, 23), 427}, // 392 GroupSMaxNonUniformAMD
  {IR(35744, 10), 245}, // 393 GroupSMin
  {IR(39639, 23), 424}, // 394 GroupSMinNonUniformAMD
  {IR(35764, 10), 247}, // 395 GroupUMax
  {IR(39685, 23), 426}, // 396 GroupUMaxNonUniformAMD
  {IR(35734, 10), 244}, // 397 GroupUMin
  {IR(39616, 23), 423}, // 398 GroupUMinNonUniformAMD
  {IR(35622, 16), 237}, // 399 GroupWaitEvents
  {IR(42349, 26), 523}, // 400 HitObjectExecuteShaderEXT
  {IR(40952, 25), 475}, // 401 HitObjectExecuteShaderNV
  {IR(42402, 26), 525}, // 402 HitObjectGetAttributesEXT
  {IR(41003, 25), 477}, // 403 HitObjectGetAttributesNV
  {IR(43081, 24), 548}, // 404 HitObjectGetClusterIdNV
  {IR(42375, 27), 524}, // 405 HitObjectGetCurrentTimeEXT
  {IR(40977, 26), 476}, // 406 HitObjectGetCurrentTimeNV
  {IR(42481, 29), 528}, // 407 HitObjectGetGeometryIndexEXT
  {IR(41079, 28), 480}, // 408 HitObjectGetGeometryIndexNV
  {IR(42428, 23), 526}, // 409 HitObjectGetHitKindEXT
  {IR(41028, 22), 478}, // 410 HitObjectGetHitKindNV
  {IR(42536, 35), 530}, // 411 HitObjectGetInstanceCustomIndexEXT
  {IR(41132, 34), 482}, // 412 HitObjectGetInstanceCustomIndexNV
  {IR(42510, 26), 529}, // 413 HitObjectGetInstanceIdEXT
  {IR(41107, 25), 481}, // 414 HitObjectGetInstanceIdNV
  {IR(41982, 51), 511}, // 415 HitObjectGetIntersectionTriangleVertexPositionsEXT
  {IR(44564, 27), 598}, // 416 HitObjectGetLSSPositionsNV
  {IR(44591, 23), 599}, // 417 HitObjectGetLSSRadiiNV
  {IR(42602, 34), 532}, // 418 HitObjectGetObjectRayDirectionEXT
  {IR(40664, 33), 465}, // 419 HitObjectGetObjectRayDirectionNV
  {IR(42571, 31), 531}, // 420 HitObjectGetObjectRayOriginEXT
  {IR(40697, 30), 466}, // 421 HitObjectGetObjectRayOriginNV
  {IR(42699, 29), 535}, // 422 HitObjectGetObjectToWorldEXT
  {IR(40636, 28), 464}, // 423 HitObjectGetObjectToWorldNV
  {IR(42451, 30), 527}, // 424 HitObjectGetPrimitiveIndexEXT
  {IR(41050, 29), 479}, // 425 HitObjectGetPrimitiveIndexNV
  {IR(42033, 24), 512}, // 426 HitObjectGetRayFlagsEXT
  {IR(42757, 23), 537}, // 427 HitObjectGetRayTMaxEXT
  {IR(41227, 22), 485}, // 428 HitObjectGetRayTMaxNV
  {IR(43105, 23), 549}, // 429 HitObjectGetRayTMinEXT
  {IR(41249, 22), 486}, // 430 HitObjectGetRayTMinNV
  {IR(43128, 45), 550}, // 431 HitObjectGetShaderBindingTableRecordIndexEXT
  {IR(40792, 44), 469}, // 432 HitObjectGetShaderBindingTableRecordIndexNV
  {IR(43173, 40), 551}, // 433 HitObjectGetShaderRecordBufferHandleEXT
  {IR(40753, 39), 468}, // 434 HitObjectGetShaderRecordBufferHandleNV
  {IR(44508, 29), 596}, // 435 HitObjectGetSpherePositionNV
  {IR(44537, 27), 597}, // 436 HitObjectGetSphereRadiusNV
  {IR(42636, 33), 533}, // 437 HitObjectGetWorldRayDirectionEXT
  {IR(41166, 32), 483}, // 438 HitObjectGetWorldRayDirectionNV
  {IR(42669, 30), 534}, // 439 HitObjectGetWorldRayOriginEXT
  {IR(41198, 29), 484}, // 440 HitObjectGetWorldRayOriginNV
  {IR(42728, 29), 536}, // 441 HitObjectGetWorldToObjectEXT
  {IR(40608, 28), 463}, // 442 HitObjectGetWorldToObjectNV
  {IR(43213, 20), 552}, // 443 HitObjectIsEmptyEXT
  {IR(41271, 19), 487}, // 444 HitObjectIsEmptyNV
  {IR(43233, 18), 553}, // 445 HitObjectIsHitEXT
  {IR(41290, 17), 488}, // 446 HitObjectIsHitNV
  {IR(44637, 20), 601}, // 447 HitObjectIsLSSHitNV
  {IR(43251, 19), 554}, // 448 HitObjectIsMissEXT
  {IR(41307, 18), 489}, // 449 HitObjectIsMissNV
  {IR(44614, 23), 600}, // 450 HitObjectIsSphereHitNV
  {IR(42325, 24), 522}, // 451 HitObjectRecordEmptyEXT
  {IR(40836, 23), 470}, // 452 HitObjectRecordEmptyNV
  {IR(41902, 28), 508}, // 453 HitObjectRecordFromQueryEXT
  {IR(40517, 27), 460}, // 454 HitObjectRecordHitMotionNV
  {IR(40879, 21), 472}, // 455 HitObjectRecordHitNV
  {IR(40544, 36), 461}, // 456 HitObjectRecordHitWithIndexMotionNV
  {IR(40900, 30), 473}, // 457 HitObjectRecordHitWithIndexNV
  {IR(41930, 23), 509}, // 458 HitObjectRecordMissEXT
  {IR(41953, 29), 510}, // 459 HitObjectRecordMissMotionEXT
  {IR(40580, 28), 462}, // 460 HitObjectRecordMissMotionNV
  {IR(40930, 22), 474}, // 461 HitObjectRecordMissNV
  {IR(42102, 33), 514}, // 462 HitObjectReorderExecuteShaderEXT
  {IR(42057, 45), 513}, // 463 HitObjectSetShaderBindingTableRecordIndexEXT
  {IR(42167, 38), 516}, // 464 HitObjectTraceMotionReorderExecuteEXT
  {IR(42277, 21), 520}, // 465 HitObjectTraceRayEXT
  {IR(42298, 27), 521}, // 466 HitObjectTraceRayMotionEXT
  {IR(40727, 26), 467}, // 467 HitObjectTraceRayMotionNV
  {IR(40859, 20), 471}, // 468 HitObjectTraceRayNV
  {IR(42135, 32), 515}, // 469 HitObjectTraceReorderExecuteEXT
  {IR(34088, 5), 117}, // 470 IAdd
  {IR(34265, 10), 138}, // 471 IAddCarry
  {IR(45180, 13), 623}, // 472 IAddSatINTEL
  {IR(45206, 14), 625}, // 473 IAverageINTEL
  {IR(45234, 21), 627}, // 474 IAverageRoundedINTEL
  {IR(34461, 7), 158}, // 475 IEqual
  {IR(34108, 5), 121}, // 476 IMul
  {IR(45302, 15), 631}, // 477 IMul32x16INTEL
  {IR(34468, 10), 159}, // 478 INotEqual
  {IR(34098, 5), 119}, // 479 ISub
  {IR(34275, 11), 139}, // 480 ISubBorrow
  {IR(45276, 13), 629}, // 481 ISubSatINTEL
  {IR(38506, 22), 381}, // 482 IgnoreIntersectionKHR
  {IR(42823, 21), 539}, // 483 IgnoreIntersectionNV
  {IR(30872, 6), 91}, // 484 Image
  {IR(39353, 29), 412}, // 485 ImageBlockMatchGatherSADQCOM
  {IR(39324, 29), 411}, // 486 ImageBlockMatchGatherSSDQCOM
  {IR(39226, 23), 407}, // 487 ImageBlockMatchSADQCOM
  {IR(39203, 23), 406}, // 488 ImageBlockMatchSSDQCOM
  {IR(39295, 29), 410}, // 489 ImageBlockMatchWindowSADQCOM
  {IR(39266, 29), 409}, // 490 ImageBlockMatchWindowSSDQCOM
  {IR(39184, 19), 405}, // 491 ImageBoxFilterQCOM
  {IR(33706, 16), 88}, // 492 ImageDrefGather
  {IR(33683, 11), 86}, // 493 ImageFetch
  {IR(33694, 12), 87}, // 494 ImageGather
  {IR(39531, 16), 419}, // 495 ImageGatherQCOM
  {IR(33743, 17), 92}, // 496 ImageQueryFormat
  {IR(33823, 17), 97}, // 497 ImageQueryLevels
  {IR(33809, 14), 96}, // 498 ImageQueryLod
  {IR(33760, 16), 93}, // 499 ImageQueryOrder
  {IR(33840, 18), 98}, // 500 ImageQuerySamples
  {IR(33794, 15), 95}, // 501 ImageQuerySize
  {IR(33776, 18), 94}, // 502 ImageQuerySizeLod
  {IR(33722, 10), 89}, // 503 ImageRead
  {IR(33540, 27), 81}, // 504 ImageSampleDrefExplicitLod
  {IR(33513, 27), 80}, // 505 ImageSampleDrefImplicitLod
  {IR(33490, 23), 79}, // 506 ImageSampleExplicitLod
  {IR(41394, 23), 493}, // 507 ImageSampleFootprintNV
  {IR(33444, 23), 78}, // 508 ImageSampleImplicitLod
  {IR(33652, 31), 85}, // 509 ImageSampleProjDrefExplicitLod
  {IR(33621, 31), 84}, // 510 ImageSampleProjDrefImplicitLod
  {IR(33594, 27), 83}, // 511 ImageSampleProjExplicitLod
  {IR(33567, 27), 82}, // 512 ImageSampleProjImplicitLod
  {IR(39160, 24), 404}, // 513 ImageSampleWeightedQCOM
  {IR(36647, 22), 288}, // 514 ImageSparseDrefGather
  {IR(36612, 17), 286}, // 515 ImageSparseFetch
  {IR(36629, 18), 287}, // 516 ImageSparseGather
  {IR(36739, 16), 293}, // 517 ImageSparseRead
  {IR(36439, 33), 281}, // 518 ImageSparseSampleDrefExplicitLod
  {IR(36406, 33), 280}, // 519 ImageSparseSampleDrefImplicitLod
  {IR(36377, 29), 279}, // 520 ImageSparseSampleExplicitLod
  {IR(36348, 29), 278}, // 521 ImageSparseSampleImplicitLod
  {IR(36575, 37), 285}, // 522 ImageSparseSampleProjDrefExplicitLod
  {IR(36538, 37), 284}, // 523 ImageSparseSampleProjDrefImplicitLod
  {IR(36505, 33), 283}, // 524 ImageSparseSampleProjExplicitLod
  {IR(36472, 33), 282}, // 525 ImageSparseSampleProjImplicitLod
  {IR(36669, 26), 289}, // 526 ImageSparseTexelsResident
  {IR(32923, 18), 53}, // 527 ImageTexelPointer
  {IR(39412, 20), 414}, // 528 ImageVectorReadQCOM
  {IR(39432, 21), 415}, // 529 ImageVectorWriteQCOM
  {IR(33732, 11), 90}, // 530 ImageWrite
  {IR(33031, 20), 59}, // 531 InBoundsAccessChain
  {IR(33101, 23), 63}, // 532 InBoundsPtrAccessChain
  {IR(34332, 9), 146}, // 533 IsFinite
  {IR(43968, 22), 578}, // 534 IsHelperInvocationEXT
  {IR(34326, 6), 145}, // 535 IsInf
  {IR(34320, 6), 144}, // 536 IsNan
  {IR(39912, 23), 436}, // 537 IsNodePayloadValidAMDX
  {IR(34341, 9), 147}, // 538 IsNormal
  {IR(36261, 13), 273}, // 539 IsValidEvent
  {IR(35916, 17), 257}, // 540 IsValidReserveId
  {IR(35544, 5), 230}, // 541 Kill
  {IR(35461, 6), 226}, // 542 Label
  {IR(34361, 14), 149}, // 543 LessOrGreater
  {IR(35580, 14), 234}, // 544 LifetimeStart
  {IR(35594, 13), 235}, // 545 LifetimeStop
  {IR(31774, 5), 8}, // 546 Line
  {IR(32981, 5), 54}, // 547 Load
  {IR(34432, 11), 155}, // 548 LogicalAnd
  {IR(34393, 13), 152}, // 549 LogicalEqual
  {IR(34443, 11), 156}, // 550 LogicalNot
  {IR(34406, 16), 153}, // 551 LogicalNotEqual
  {IR(34422, 10), 154}, // 552 LogicalOr
  {IR(52205, 17), 806}, // 553 LoopControlINTEL
  {IR(35401, 10), 224}, // 554 LoopMerge
  {IR(54795, 18), 891}, // 555 MaskedGatherINTEL
  {IR(54813, 19), 892}, // 556 MaskedScatterINTEL
  {IR(34230, 18), 135}, // 557 MatrixTimesMatrix
  {IR(34176, 18), 132}, // 558 MatrixTimesScalar
  {IR(34212, 18), 134}, // 559 MatrixTimesVector
  {IR(33161, 15), 65}, // 560 MemberDecorate
  {IR(40088, 20), 445}, // 561 MemberDecorateIdEXT
  {IR(45502, 21), 643}, // 562 MemberDecorateString
  {IR(45523, 27), 643}, // 563 MemberDecorateStringGOOGLE
  {IR(31756, 11), 6}, // 564 MemberName
  {IR(35138, 14), 206}, // 565 MemoryBarrier
  {IR(31921, 12), 12}, // 566 MemoryModel
  {IR(36924, 19), 302}, // 567 MemoryNamedBarrier
  {IR(36943, 16), 303}, // 568 ModuleProcessed
  {IR(31751, 5), 5}, // 569 Name
  {IR(36901, 23), 301}, // 570 NamedBarrierInitialize
  {IR(36695, 7), 290}, // 571 NoLine
  {IR(39885, 27), 435}, // 572 NodePayloadArrayLengthAMDX
  {IR(31547, 4), 0}, // 573 Nop
  {IR(34872, 4), 186}, // 574 Not
  {IR(34375, 8), 150}, // 575 Ordered
  {IR(34248, 13), 136}, // 576 OuterProduct
  {IR(17561, 11), 880}, // 577 PauseINTEL
  {IR(35367, 4), 223}, // 578 Phi
  {IR(40146, 10), 449}, // 579 PoisonKHR
  {IR(54576, 20), 878}, // 580 PredicatedLoadINTEL
  {IR(54596, 21), 879}, // 581 PredicatedStoreINTEL
  {IR(33051, 15), 60}, // 582 PtrAccessChain
  {IR(52640, 30), 821}, // 583 PtrCastToCrossWorkgroupALTERA
  {IR(52670, 29), 821}, // 584 PtrCastToCrossWorkgroupINTEL
  {IR(34005, 17), 111}, // 585 PtrCastToGeneric
  {IR(37791, 8), 343}, // 586 PtrDiff
  {IR(37770, 9), 341}, // 587 PtrEqual
  {IR(37779, 12), 342}, // 588 PtrNotEqual
  {IR(33933, 14), 106}, // 589 QuantizeToF16
  {IR(44304, 17), 590}, // 590 RawAccessChainNV
  {IR(39079, 31), 401}, // 591 RayQueryConfirmIntersectionKHR
  {IR(39047, 32), 400}, // 592 RayQueryGenerateIntersectionKHR
  {IR(43058, 23), 547}, // 593 RayQueryGetClusterIdNV
  {IR(53152, 39), 834}, // 594 RayQueryGetIntersectionBarycentricsKHR
  {IR(53227, 46), 836}, // 595 RayQueryGetIntersectionCandidateAABBOpaqueKHR
  {IR(43023, 35), 547}, // 596 RayQueryGetIntersectionClusterIdNV
  {IR(53191, 36), 835}, // 597 RayQueryGetIntersectionFrontFaceKHR
  {IR(53071, 40), 832}, // 598 RayQueryGetIntersectionGeometryIndexKHR
  {IR(40322, 54), 456}, // 599 RayQueryGetIntersectionInstanceCustomIndexAtLevelAMDX
  {IR(52923, 46), 829}, // 600 RayQueryGetIntersectionInstanceCustomIndexKHR
  {IR(40376, 45), 457}, // 601 RayQueryGetIntersectionInstanceIdAtLevelAMDX
  {IR(52969, 37), 830}, // 602 RayQueryGetIntersectionInstanceIdKHR
  {IR(40281, 41), 455}, // 603 RayQueryGetIntersectionInstanceLevelAMDX
  {IR(53006, 65), 831}, // 604 RayQueryGetIntersectionInstanceShaderBindingTableRecordOffsetKHR
  {IR(44471, 37), 595}, // 605 RayQueryGetIntersectionLSSHitValueNV
  {IR(44399, 38), 593}, // 606 RayQueryGetIntersectionLSSPositionsNV
  {IR(44437, 34), 594}, // 607 RayQueryGetIntersectionLSSRadiiNV
  {IR(53273, 45), 837}, // 608 RayQueryGetIntersectionObjectRayDirectionKHR
  {IR(53318, 42), 838}, // 609 RayQueryGetIntersectionObjectRayOriginKHR
  {IR(40421, 48), 458}, // 610 RayQueryGetIntersectionObjectToWorldAtLevelAMDX
  {IR(53421, 40), 841}, // 611 RayQueryGetIntersectionObjectToWorldKHR
  {IR(53111, 41), 833}, // 612 RayQueryGetIntersectionPrimitiveIndexKHR
  {IR(44321, 40), 591}, // 613 RayQueryGetIntersectionSpherePositionNV
  {IR(44361, 38), 592}, // 614 RayQueryGetIntersectionSphereRadiusNV
  {IR(52895, 28), 828}, // 615 RayQueryGetIntersectionTKHR
  {IR(42898, 50), 544}, // 616 RayQueryGetIntersectionTriangleVertexPositionsKHR
  {IR(39129, 31), 403}, // 617 RayQueryGetIntersectionTypeKHR
  {IR(40469, 48), 459}, // 618 RayQueryGetIntersectionWorldToObjectAtLevelAMDX
  {IR(53461, 40), 842}, // 619 RayQueryGetIntersectionWorldToObjectKHR
  {IR(52872, 23), 827}, // 620 RayQueryGetRayFlagsKHR
  {IR(52850, 22), 826}, // 621 RayQueryGetRayTMinKHR
  {IR(53360, 32), 839}, // 622 RayQueryGetWorldRayDirectionKHR
  {IR(53392, 29), 840}, // 623 RayQueryGetWorldRayOriginKHR
  {IR(39004, 22), 398}, // 624 RayQueryInitializeKHR
  {IR(44679, 19), 603}, // 625 RayQueryIsLSSHitNV
  {IR(44657, 22), 602}, // 626 RayQueryIsSphereHitNV
  {IR(39110, 19), 402}, // 627 RayQueryProceedKHR
  {IR(39026, 21), 399}, // 628 RayQueryTerminateKHR
  {IR(39769, 13), 430}, // 629 ReadClockKHR
  {IR(35784, 9), 249}, // 630 ReadPipe
  {IR(52758, 23), 823}, // 631 ReadPipeBlockingALTERA
  {IR(52781, 22), 823}, // 632 ReadPipeBlockingINTEL
  {IR(36232, 13), 271}, // 633 ReleaseEvent
  {IR(42222, 25), 518}, // 634 ReorderThreadWithHintEXT
  {IR(41354, 24), 491}, // 635 ReorderThreadWithHintNV
  {IR(42247, 30), 519}, // 636 ReorderThreadWithHitObjectEXT
  {IR(41325, 29), 490}, // 637 ReorderThreadWithHitObjectNV
  {IR(42780, 22), 538}, // 638 ReportIntersectionKHR
  {IR(42802, 21), 538}, // 639 ReportIntersectionNV
  {IR(35838, 23), 253}, // 640 ReserveReadPipePackets
  {IR(35861, 24), 254}, // 641 ReserveWritePipePackets
  {IR(35803, 17), 251}, // 642 ReservedReadPipe
  {IR(35820, 18), 252}, // 643 ReservedWritePipe
  {IR(50732, 19), 764}, // 644 RestoreMemoryINTEL
  {IR(36220, 12), 270}, // 645 RetainEvent
  {IR(35549, 7), 231}, // 646 Return
  {IR(35556, 12), 232}, // 647 ReturnValue
  {IR(54777, 18), 890}, // 648 RoundFToTF32INTEL
  {IR(33915, 9), 104}, // 649 SConvert
  {IR(34123, 5), 124}, // 650 SDiv
  {IR(38591, 5), 383}, // 651 SDot
  {IR(38632, 11), 386}, // 652 SDotAccSat
  {IR(38643, 14), 386}, // 653 SDotAccSatKHR
  {IR(38596, 8), 383}, // 654 SDotKHR
  {IR(34491, 13), 161}, // 655 SGreaterThan
  {IR(34522, 18), 163}, // 656 SGreaterThanEqual
  {IR(34550, 10), 165}, // 657 SLessThan
  {IR(34575, 15), 167}, // 658 SLessThanEqual
  {IR(34143, 5), 128}, // 659 SMod
  {IR(34299, 13), 141}, // 660 SMulExtended
  {IR(34072, 8), 115}, // 661 SNegate
  {IR(34138, 5), 127}, // 662 SRem
  {IR(38617, 6), 385}, // 663 SUDot
  {IR(38682, 12), 388}, // 664 SUDotAccSat
  {IR(38694, 15), 388}, // 665 SUDotAccSatKHR
  {IR(38623, 9), 385}, // 666 SUDotKHR
  {IR(33399, 13), 77}, // 667 SampledImage
  {IR(44223, 29), 589}, // 668 SamplerImageAddressingModeNV
  {IR(33961, 15), 108}, // 669 SatConvertSToU
  {IR(33976, 15), 109}, // 670 SatConvertUToS
  {IR(50716, 16), 763}, // 671 SaveMemoryINTEL
  {IR(34454, 7), 157}, // 672 Select
  {IR(35446, 15), 225}, // 673 SelectionMerge
  {IR(41674, 18), 501}, // 674 SetMeshOutputsEXT
  {IR(36274, 19), 274}, // 675 SetUserEventStatus
  {IR(34823, 17), 182}, // 676 ShiftLeftLogical
  {IR(34802, 21), 181}, // 677 ShiftRightArithmetic
  {IR(34784, 18), 180}, // 678 ShiftRightLogical
  {IR(34350, 11), 148}, // 679 SignBitSet
  {IR(36755, 7), 294}, // 680 SizeOf
  {IR(31728, 7), 3}, // 681 Source
  {IR(31609, 16), 2}, // 682 SourceContinued
  {IR(31735, 16), 4}, // 683 SourceExtension
  {IR(32746, 13), 45}, // 684 SpecConstant
  {IR(54452, 30), 875}, // 685 SpecConstantArchitectureINTEL
  {IR(54519, 30), 876}, // 686 SpecConstantCapabilitiesINTEL
  {IR(32759, 22), 46}, // 687 SpecConstantComposite
  {IR(53595, 36), 847}, // 688 SpecConstantCompositeContinuedINTEL
  {IR(38923, 34), 395}, // 689 SpecConstantCompositeReplicateEXT
  {IR(40126, 20), 448}, // 690 SpecConstantDataKHR
  {IR(32728, 18), 44}, // 691 SpecConstantFalse
  {IR(32822, 15), 47}, // 692 SpecConstantOp
  {IR(39954, 23), 438}, // 693 SpecConstantStringAMDX
  {IR(54428, 24), 874}, // 694 SpecConstantTargetINTEL
  {IR(32711, 17), 43}, // 695 SpecConstantTrue
  {IR(37845, 25), 346}, // 696 StencilAttachmentReadEXT
  {IR(54035, 25), 860}, // 697 StochasticRoundFToFINTEL
  {IR(32986, 6), 55}, // 698 Store
  {IR(31767, 7), 7}, // 699 String
  {IR(54117, 25), 863}, // 700 Subgroup2DBlockLoadINTEL
  {IR(54142, 34), 864}, // 701 Subgroup2DBlockLoadTransformINTEL
  {IR(54176, 34), 865}, // 702 Subgroup2DBlockLoadTransposeINTEL
  {IR(54210, 29), 866}, // 703 Subgroup2DBlockPrefetchINTEL
  {IR(54239, 26), 867}, // 704 Subgroup2DBlockStoreINTEL
  {IR(38343, 20), 373}, // 705 SubgroupAllEqualKHR
  {IR(38313, 15), 371}, // 706 SubgroupAllKHR
  {IR(38328, 15), 372}, // 707 SubgroupAnyKHR
  {IR(49234, 30), 727}, // 708 SubgroupAvcBmeInitializeINTEL
  {IR(49204, 30), 726}, // 709 SubgroupAvcFmeInitializeINTEL
  {IR(47639, 35), 696}, // 710 SubgroupAvcImeAdjustRefOffsetINTEL
  {IR(47674, 39), 697}, // 711 SubgroupAvcImeConvertToMcePayloadINTEL
  {IR(48315, 38), 710}, // 712 SubgroupAvcImeConvertToMceResultINTEL
  {IR(47938, 45), 703}, // 713 SubgroupAvcImeEvaluateWithDualReferenceINTEL
  {IR(48038, 53), 705}, // 714 SubgroupAvcImeEvaluateWithDualReferenceStreaminINTEL
  {IR(48259, 56), 709}, // 715 SubgroupAvcImeEvaluateWithDualReferenceStreaminoutINTEL
  {IR(48147, 54), 707}, // 716 SubgroupAvcImeEvaluateWithDualReferenceStreamoutINTEL
  {IR(47891, 47), 702}, // 717 SubgroupAvcImeEvaluateWithSingleReferenceINTEL
  {IR(47983, 55), 704}, // 718 SubgroupAvcImeEvaluateWithSingleReferenceStreaminINTEL
  {IR(48201, 58), 708}, // 719 SubgroupAvcImeEvaluateWithSingleReferenceStreaminoutINTEL
  {IR(48091, 56), 706}, // 720 SubgroupAvcImeEvaluateWithSingleReferenceStreamoutINTEL
  {IR(48947, 36), 721}, // 721 SubgroupAvcImeGetBorderReachedINTEL
  {IR(48399, 44), 712}, // 722 SubgroupAvcImeGetDualReferenceStreaminINTEL
  {IR(48353, 46), 711}, // 723 SubgroupAvcImeGetSingleReferenceStreaminINTEL
  {IR(48814, 66), 719}, // 724 SubgroupAvcImeGetStreamoutDualReferenceMajorShapeDistortionsINTEL
  {IR(48746, 68), 718}, // 725 SubgroupAvcImeGetStreamoutDualReferenceMajorShapeMotionVectorsINTEL
  {IR(48880, 67), 720}, // 726 SubgroupAvcImeGetStreamoutDualReferenceMajorShapeReferenceIdsINTEL
  {IR(48609, 68), 716}, // 727 SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeDistortionsINTEL
  {IR(48539, 70), 715}, // 728 SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeMotionVectorsINTEL
  {IR(48677, 69), 717}, // 729 SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeReferenceIdsINTEL
  {IR(48983, 48), 722}, // 730 SubgroupAvcImeGetTruncatedSearchIndicationINTEL
  {IR(49031, 59), 723}, // 731 SubgroupAvcImeGetUnidirectionalEarlySearchTerminationINTEL
  {IR(49148, 56), 725}, // 732 SubgroupAvcImeGetWeightingPatternMinimumDistortionINTEL
  {IR(49090, 58), 724}, // 733 SubgroupAvcImeGetWeightingPatternMinimumMotionVectorINTEL
  {IR(47502, 30), 692}, // 734 SubgroupAvcImeInitializeINTEL
  {IR(47606, 33), 695}, // 735 SubgroupAvcImeRefWindowSizeINTEL
  {IR(47570, 36), 694}, // 736 SubgroupAvcImeSetDualReferenceINTEL
  {IR(47803, 54), 700}, // 737 SubgroupAvcImeSetEarlySearchTerminationThresholdINTEL
  {IR(47713, 43), 698}, // 738 SubgroupAvcImeSetMaxMotionVectorCountINTEL
  {IR(47532, 38), 693}, // 739 SubgroupAvcImeSetSingleReferenceINTEL
  {IR(47756, 47), 699}, // 740 SubgroupAvcImeSetUnidirectionalMixDisableINTEL
  {IR(47857, 34), 701}, // 741 SubgroupAvcImeSetWeightedSadINTEL
  {IR(48492, 47), 714}, // 742 SubgroupAvcImeStripDualReferenceStreamoutINTEL
  {IR(48443, 49), 713}, // 743 SubgroupAvcImeStripSingleReferenceStreamoutINTEL
  {IR(46892, 39), 677}, // 744 SubgroupAvcMceConvertToImePayloadINTEL
  {IR(46931, 38), 678}, // 745 SubgroupAvcMceConvertToImeResultINTEL
  {IR(46969, 39), 679}, // 746 SubgroupAvcMceConvertToRefPayloadINTEL
  {IR(47008, 38), 680}, // 747 SubgroupAvcMceConvertToRefResultINTEL
  {IR(47046, 39), 681}, // 748 SubgroupAvcMceConvertToSicPayloadINTEL
  {IR(47085, 38), 682}, // 749 SubgroupAvcMceConvertToSicResultINTEL
  {IR(47198, 43), 685}, // 750 SubgroupAvcMceGetBestInterDistortionsINTEL
  {IR(46330, 50), 666}, // 751 SubgroupAvcMceGetDefaultHighPenaltyCostTableINTEL
  {IR(45928, 60), 658}, // 752 SubgroupAvcMceGetDefaultInterBaseMultiReferencePenaltyINTEL
  {IR(46128, 51), 662}, // 753 SubgroupAvcMceGetDefaultInterDirectionPenaltyINTEL
  {IR(46274, 56), 665}, // 754 SubgroupAvcMceGetDefaultInterMotionVectorCostTableINTEL
  {IR(46041, 47), 660}, // 755 SubgroupAvcMceGetDefaultInterShapePenaltyINTEL
  {IR(46629, 56), 672}, // 756 SubgroupAvcMceGetDefaultIntraChromaModeBasePenaltyINTEL
  {IR(46528, 50), 670}, // 757 SubgroupAvcMceGetDefaultIntraLumaModePenaltyINTEL
  {IR(46223, 51), 664}, // 758 SubgroupAvcMceGetDefaultIntraLumaShapePenaltyINTEL
  {IR(46432, 49), 668}, // 759 SubgroupAvcMceGetDefaultLowPenaltyCostTableINTEL
  {IR(46380, 52), 667}, // 760 SubgroupAvcMceGetDefaultMediumPenaltyCostTableINTEL
  {IR(46578, 51), 671}, // 761 SubgroupAvcMceGetDefaultNonDcLumaIntraPenaltyINTEL
  {IR(47317, 38), 688}, // 762 SubgroupAvcMceGetInterDirectionsINTEL
  {IR(47159, 39), 684}, // 763 SubgroupAvcMceGetInterDistortionsINTEL
  {IR(47241, 38), 686}, // 764 SubgroupAvcMceGetInterMajorShapeINTEL
  {IR(47279, 38), 687}, // 765 SubgroupAvcMceGetInterMinorShapeINTEL
  {IR(47355, 45), 689}, // 766 SubgroupAvcMceGetInterMotionVectorCountINTEL
  {IR(47400, 40), 690}, // 767 SubgroupAvcMceGetInterReferenceIdsINTEL
  {IR(47440, 62), 691}, // 768 SubgroupAvcMceGetInterReferenceInterlacedFieldPolaritiesINTEL
  {IR(47123, 36), 683}, // 769 SubgroupAvcMceGetMotionVectorsINTEL
  {IR(46685, 33), 673}, // 770 SubgroupAvcMceSetAcOnlyHaarINTEL
  {IR(46831, 61), 676}, // 771 SubgroupAvcMceSetDualReferenceInterlacedFieldPolaritiesINTEL
  {IR(45988, 53), 659}, // 772 SubgroupAvcMceSetInterBaseMultiReferencePenaltyINTEL
  {IR(46179, 44), 663}, // 773 SubgroupAvcMceSetInterDirectionPenaltyINTEL
  {IR(46088, 40), 661}, // 774 SubgroupAvcMceSetInterShapePenaltyINTEL
  {IR(46481, 47), 669}, // 775 SubgroupAvcMceSetMotionVectorCostFunctionINTEL
  {IR(46770, 61), 675}, // 776 SubgroupAvcMceSetSingleReferenceInterlacedFieldPolarityINTEL
  {IR(46718, 52), 674}, // 777 SubgroupAvcMceSetSourceInterlacedFieldPolarityINTEL
  {IR(49264, 39), 728}, // 778 SubgroupAvcRefConvertToMcePayloadINTEL
  {IR(49586, 38), 735}, // 779 SubgroupAvcRefConvertToMceResultINTEL
  {IR(49439, 45), 732}, // 780 SubgroupAvcRefEvaluateWithDualReferenceINTEL
  {IR(49484, 46), 733}, // 781 SubgroupAvcRefEvaluateWithMultiReferenceINTEL
  {IR(49530, 56), 734}, // 782 SubgroupAvcRefEvaluateWithMultiReferenceInterlacedINTEL
  {IR(49392, 47), 731}, // 783 SubgroupAvcRefEvaluateWithSingleReferenceINTEL
  {IR(49303, 46), 729}, // 784 SubgroupAvcRefSetBidirectionalMixDisableINTEL
  {IR(49349, 43), 730}, // 785 SubgroupAvcRefSetBilinearFilterEnableINTEL
  {IR(49722, 42), 739}, // 786 SubgroupAvcSicConfigureIpeLumaChromaINTEL
  {IR(49686, 36), 738}, // 787 SubgroupAvcSicConfigureIpeLumaINTEL
  {IR(49654, 32), 737}, // 788 SubgroupAvcSicConfigureSkcINTEL
  {IR(49803, 39), 741}, // 789 SubgroupAvcSicConvertToMcePayloadINTEL
  {IR(50343, 38), 753}, // 790 SubgroupAvcSicConvertToMceResultINTEL
  {IR(50118, 31), 748}, // 791 SubgroupAvcSicEvaluateIpeINTEL
  {IR(50196, 45), 750}, // 792 SubgroupAvcSicEvaluateWithDualReferenceINTEL
  {IR(50241, 46), 751}, // 793 SubgroupAvcSicEvaluateWithMultiReferenceINTEL
  {IR(50287, 56), 752}, // 794 SubgroupAvcSicEvaluateWithMultiReferenceInterlacedINTEL
  {IR(50149, 47), 749}, // 795 SubgroupAvcSicEvaluateWithSingleReferenceINTEL
  {IR(50460, 46), 756}, // 796 SubgroupAvcSicGetBestIpeChromaDistortionINTEL
  {IR(50416, 44), 755}, // 797 SubgroupAvcSicGetBestIpeLumaDistortionINTEL
  {IR(50681, 35), 761}, // 798 SubgroupAvcSicGetInterRawSadsINTEL
  {IR(50547, 36), 758}, // 799 SubgroupAvcSicGetIpeChromaModeINTEL
  {IR(50381, 35), 754}, // 800 SubgroupAvcSicGetIpeLumaShapeINTEL
  {IR(49764, 39), 740}, // 801 SubgroupAvcSicGetMotionVectorMaskINTEL
  {IR(50506, 41), 757}, // 802 SubgroupAvcSicGetPackedIpeLumaModesINTEL
  {IR(50583, 50), 759}, // 803 SubgroupAvcSicGetPackedSkcLumaCountThresholdINTEL
  {IR(50633, 48), 760}, // 804 SubgroupAvcSicGetPackedSkcLumaSumThresholdINTEL
  {IR(49624, 30), 736}, // 805 SubgroupAvcSicInitializeINTEL
  {IR(49984, 43), 745}, // 806 SubgroupAvcSicSetBilinearFilterEnableINTEL
  {IR(50075, 43), 747}, // 807 SubgroupAvcSicSetBlockBasedRawSkipSadINTEL
  {IR(49934, 50), 744}, // 808 SubgroupAvcSicSetIntraChromaModeCostFunctionINTEL
  {IR(49886, 48), 743}, // 809 SubgroupAvcSicSetIntraLumaModeCostFunctionINTEL
  {IR(49842, 44), 742}, // 810 SubgroupAvcSicSetIntraLumaShapePenaltyINTEL
  {IR(50027, 48), 746}, // 811 SubgroupAvcSicSetSkcForwardTransformEnableINTEL
  {IR(7180, 18), 364}, // 812 SubgroupBallotKHR
  {IR(16966, 28), 859}, // 813 SubgroupBitcastShuffleINTEL
  {IR(54090, 27), 862}, // 814 SubgroupBlockPrefetchINTEL
  {IR(44934, 23), 613}, // 815 SubgroupBlockReadINTEL
  {IR(44957, 24), 614}, // 816 SubgroupBlockWriteINTEL
  {IR(38180, 27), 365}, // 817 SubgroupFirstInvocationKHR
  {IR(44981, 28), 615}, // 818 SubgroupImageBlockReadINTEL
  {IR(45009, 29), 616}, // 819 SubgroupImageBlockWriteINTEL
  {IR(45038, 33), 617}, // 820 SubgroupImageMediaBlockReadINTEL
  {IR(45071, 34), 618}, // 821 SubgroupImageMediaBlockWriteINTEL
  {IR(17251, 38), 868}, // 822 SubgroupMatrixMultiplyAccumulateINTEL
  {IR(38363, 26), 375}, // 823 SubgroupReadInvocationKHR
  {IR(44862, 25), 610}, // 824 SubgroupShuffleDownINTEL
  {IR(14675, 21), 609}, // 825 SubgroupShuffleINTEL
  {IR(44887, 23), 611}, // 826 SubgroupShuffleUpINTEL
  {IR(44910, 24), 612}, // 827 SubgroupShuffleXorINTEL
  {IR(35537, 7), 229}, // 828 Switch
  {IR(53849, 24), 855}, // 829 TaskSequenceAsyncALTERA
  {IR(53873, 23), 855}, // 830 TaskSequenceAsyncINTEL
  {IR(53800, 25), 854}, // 831 TaskSequenceCreateALTERA
  {IR(53825, 24), 854}, // 832 TaskSequenceCreateINTEL
  {IR(53896, 22), 856}, // 833 TaskSequenceGetALTERA
  {IR(53918, 21), 856}, // 834 TaskSequenceGetINTEL
  {IR(53939, 26), 857}, // 835 TaskSequenceReleaseALTERA
  {IR(53965, 25), 857}, // 836 TaskSequenceReleaseINTEL
  {IR(44010, 27), 580}, // 837 TensorLayoutSetBlockSizeNV
  {IR(43874, 28), 573}, // 838 TensorLayoutSetClampValueNV
  {IR(43803, 27), 570}, // 839 TensorLayoutSetDimensionNV
  {IR(43830, 24), 571}, // 840 TensorLayoutSetStrideNV
  {IR(43854, 20), 572}, // 841 TensorLayoutSliceNV
  {IR(37955, 19), 350}, // 842 TensorQuerySizeARM
  {IR(37926, 14), 348}, // 843 TensorReadARM
  {IR(43990, 20), 579}, // 844 TensorViewSetClipNV
  {IR(43921, 25), 575}, // 845 TensorViewSetDimensionNV
  {IR(43946, 22), 576}, // 846 TensorViewSetStrideNV
  {IR(37940, 15), 349}, // 847 TensorWriteARM
  {IR(38067, 20), 359}, // 848 TerminateInvocation
  {IR(38528, 16), 382}, // 849 TerminateRayKHR
  {IR(42844, 15), 540}, // 850 TerminateRayNV
  {IR(42867, 14), 542}, // 851 TraceMotionNV
  {IR(42859, 8), 541}, // 852 TraceNV
  {IR(38440, 12), 378}, // 853 TraceRayKHR
  {IR(42881, 17), 543}, // 854 TraceRayMotionNV
  {IR(33389, 10), 76}, // 855 Transpose
  {IR(42948, 29), 545}, // 856 TypeAccelerationStructureKHR
  {IR(42977, 28), 545}, // 857 TypeAccelerationStructureNV
  {IR(32338, 10), 25}, // 858 TypeArray
  {IR(45847, 37), 655}, // 859 TypeAvcImeDualReferenceStreaminINTEL
  {IR(45582, 23), 646}, // 860 TypeAvcImePayloadINTEL
  {IR(45764, 44), 653}, // 861 TypeAvcImeResultDualReferenceStreamoutINTEL
  {IR(45696, 22), 651}, // 862 TypeAvcImeResultINTEL
  {IR(45718, 46), 652}, // 863 TypeAvcImeResultSingleReferenceStreamoutINTEL
  {IR(45808, 39), 654}, // 864 TypeAvcImeSingleReferenceStreaminINTEL
  {IR(45651, 23), 649}, // 865 TypeAvcMcePayloadINTEL
  {IR(45674, 22), 650}, // 866 TypeAvcMceResultINTEL
  {IR(45605, 23), 647}, // 867 TypeAvcRefPayloadINTEL
  {IR(45884, 22), 656}, // 868 TypeAvcRefResultINTEL
  {IR(45628, 23), 648}, // 869 TypeAvcSicPayloadINTEL
  {IR(45906, 22), 657}, // 870 TypeAvcSicResultINTEL
  {IR(32100, 9), 17}, // 871 TypeBool
  {IR(40029, 14), 441}, // 872 TypeBufferEXT
  {IR(53515, 23), 844}, // 873 TypeBufferSurfaceINTEL
  {IR(38709, 25), 389}, // 874 TypeCooperativeMatrixKHR
  {IR(43270, 24), 555}, // 875 TypeCooperativeMatrixNV
  {IR(44037, 31), 581}, // 876 TypeCooperativeVectorMatrixEXT
  {IR(41433, 24), 494}, // 877 TypeCooperativeVectorNV
  {IR(32453, 16), 32}, // 878 TypeDeviceEvent
  {IR(32443, 10), 31}, // 879 TypeEvent
  {IR(32154, 10), 19}, // 880 TypeFloat
  {IR(32502, 19), 36}, // 881 TypeForwardPointer
  {IR(32430, 13), 30}, // 882 TypeFunction
  {IR(38054, 13), 357}, // 883 TypeGraphARM
  {IR(42205, 17), 517}, // 884 TypeHitObjectEXT
  {IR(41378, 16), 492}, // 885 TypeHitObjectNV
  {IR(32299, 10), 22}, // 886 TypeImage
  {IR(32109, 8), 18}, // 887 TypeInt
  {IR(32175, 11), 21}, // 888 TypeMatrix
  {IR(36884, 17), 300}, // 889 TypeNamedBarrier
  {IR(39831, 25), 433}, // 890 TypeNodePayloadArrayAMDX
  {IR(32376, 11), 28}, // 891 TypeOpaque
  {IR(32493, 9), 35}, // 892 TypePipe
  {IR(36762, 16), 295}, // 893 TypePipeStorage
  {IR(32418, 12), 29}, // 894 TypePointer
  {IR(32483, 10), 34}, // 895 TypeQueue
  {IR(38988, 16), 397}, // 896 TypeRayQueryKHR
  {IR(32469, 14), 33}, // 897 TypeReserveId
  {IR(32348, 17), 26}, // 898 TypeRuntimeArray
  {IR(32321, 17), 24}, // 899 TypeSampledImage
  {IR(32309, 12), 23}, // 900 TypeSampler
  {IR(32365, 11), 27}, // 901 TypeStruct
  {IR(53538, 25), 845}, // 902 TypeStructContinuedINTEL
  {IR(53990, 23), 858}, // 903 TypeTaskSequenceALTERA
  {IR(54013, 22), 858}, // 904 TypeTaskSequenceINTEL
  {IR(37870, 14), 347}, // 905 TypeTensorARM
  {IR(43746, 19), 567}, // 906 TypeTensorLayoutNV
  {IR(43765, 17), 568}, // 907 TypeTensorViewNV
  {IR(38087, 22), 360}, // 908 TypeUntypedPointerKHR
  {IR(32164, 11), 20}, // 909 TypeVector
  {IR(41417, 16), 494}, // 910 TypeVectorIdEXT
  {IR(45564, 18), 645}, // 911 TypeVmeImageINTEL
  {IR(32091, 9), 16}, // 912 TypeVoid
  {IR(45193, 13), 624}, // 913 UAddSatINTEL
  {IR(45220, 14), 626}, // 914 UAverageINTEL
  {IR(45255, 21), 628}, // 915 UAverageRoundedINTEL
  {IR(33906, 9), 103}, // 916 UConvert
  {IR(45105, 24), 619}, // 917 UCountLeadingZerosINTEL
  {IR(45129, 25), 620}, // 918 UCountTrailingZerosINTEL
  {IR(34118, 5), 123}, // 919 UDiv
  {IR(38604, 5), 384}, // 920 UDot
  {IR(38657, 11), 387}, // 921 UDotAccSat
  {IR(38668, 14), 387}, // 922 UDotAccSatKHR
  {IR(38609, 8), 384}, // 923 UDotKHR
  {IR(34478, 13), 160}, // 924 UGreaterThan
  {IR(34504, 18), 162}, // 925 UGreaterThanEqual
  {IR(34540, 10), 164}, // 926 ULessThan
  {IR(34560, 15), 166}, // 927 ULessThanEqual
  {IR(34133, 5), 126}, // 928 UMod
  {IR(45317, 15), 632}, // 929 UMul32x16INTEL
  {IR(34286, 13), 140}, // 930 UMulExtended
  {IR(45289, 13), 630}, // 931 USubSatINTEL
  {IR(31603, 6), 1}, // 932 Undef
  {IR(34383, 10), 151}, // 933 Unordered
  {IR(35568, 12), 233}, // 934 Unreachable
  {IR(38128, 22), 362}, // 935 UntypedAccessChainKHR
  {IR(38265, 22), 368}, // 936 UntypedArrayLengthKHR
  {IR(38415, 25), 377}, // 937 UntypedGroupAsyncCopyKHR
  {IR(40060, 28), 444}, // 938 UntypedImageTexelPointerEXT
  {IR(38150, 30), 363}, // 939 UntypedInBoundsAccessChainKHR
  {IR(38232, 33), 367}, // 940 UntypedInBoundsPtrAccessChainKHR
  {IR(38287, 19), 369}, // 941 UntypedPrefetchKHR
  {IR(38207, 25), 366}, // 942 UntypedPtrAccessChainKHR
  {IR(38109, 19), 361}, // 943 UntypedVariableKHR
  {IR(17317, 32), 870}, // 944 UntypedVariableLengthArrayINTEL
  {IR(32914, 9), 52}, // 945 Variable
  {IR(15131, 25), 762}, // 946 VariableLengthArrayINTEL
  {IR(33271, 21), 69}, // 947 VectorExtractDynamic
  {IR(33292, 20), 70}, // 948 VectorInsertDynamic
  {IR(33312, 14), 71}, // 949 VectorShuffle
  {IR(34194, 18), 133}, // 950 VectorTimesMatrix
  {IR(34158, 18), 131}, // 951 VectorTimesScalar
  {IR(45550, 14), 644}, // 952 VmeImageINTEL
  {IR(41747, 33), 503}, // 953 WritePackedPrimitiveIndices4x8NV
  {IR(35793, 10), 250}, // 954 WritePipe
  {IR(52803, 24), 824}, // 955 WritePipeBlockingALTERA
  {IR(52827, 23), 824}, // 956 WritePipeBlockingINTEL
}};

// Extended instruction descriptions, ordered by (extinst enum, opcode value).
// The fields in order are:
//   enum value
//   operands, an IndexRange into kOperandSpans
//   name, a character-counting IndexRange into kStrings
//   capabilities, an IndexRange into kCapabilitySpans
static const std::array<ExtInstDesc, 501> kExtInstByValue{{
    {0,IR(835, 2),IR(54976, 5),IR(1, 0)}, // CALL in arm_experimental_ml_operations
    {0,IR(837, 10),IR(54981, 8),IR(1, 0)}, // MIN_SAD in arm_motion_engine_100
    {1,IR(837, 10),IR(54989, 13),IR(1, 0)}, // MIN_SAD_COST in arm_motion_engine_100
    {2,IR(471, 8),IR(55002, 8),IR(1, 0)}, // RAW_SAD in arm_motion_engine_100
    {0,IR(0, 0),IR(55010, 14),IR(1, 0)}, // DebugInfoNone in debuginfo
    {1,IR(52, 3),IR(55024, 21),IR(1, 0)}, // DebugCompilationUnit in debuginfo
    {2,IR(847, 3),IR(55097, 15),IR(1, 0)}, // DebugTypeBasic in debuginfo
    {3,IR(850, 3),IR(55146, 17),IR(1, 0)}, // DebugTypePointer in debuginfo
    {4,IR(853, 2),IR(55201, 19),IR(1, 0)}, // DebugTypeQualifier in debuginfo
    {5,IR(168, 2),IR(55220, 15),IR(1, 0)}, // DebugTypeArray in debuginfo
    {6,IR(261, 2),IR(55235, 16),IR(1, 0)}, // DebugTypeVector in debuginfo
    {7,IR(855, 6),IR(55251, 13),IR(1, 0)}, // DebugTypedef in debuginfo
    {8,IR(168, 2),IR(55264, 18),IR(1, 0)}, // DebugTypeFunction in debuginfo
    {9,IR(861, 9),IR(55282, 14),IR(1, 0)}, // DebugTypeEnum in debuginfo
    {10,IR(870, 9),IR(55334, 19),IR(1, 0)}, // DebugTypeComposite in debuginfo
    {11,IR(879, 10),IR(55353, 16),IR(1, 0)}, // DebugTypeMember in debuginfo
    {12,IR(889, 5),IR(55369, 21),IR(1, 0)}, // DebugTypeInheritance in debuginfo
    {13,IR(36, 2),IR(55390, 21),IR(1, 0)}, // DebugTypePtrToMember in debuginfo
    {14,IR(168, 2),IR(55411, 18),IR(1, 0)}, // DebugTypeTemplate in debuginfo
    {15,IR(894, 6),IR(55429, 27),IR(1, 0)}, // DebugTypeTemplateParameter in debuginfo
    {16,IR(900, 5),IR(55456, 35),IR(1, 0)}, // DebugTypeTemplateTemplateParameter in debuginfo
    {17,IR(905, 5),IR(55491, 31),IR(1, 0)}, // DebugTypeTemplateParameterPack in debuginfo
    {18,IR(879, 10),IR(55522, 20),IR(1, 0)}, // DebugGlobalVariable in debuginfo
    {19,IR(910, 8),IR(55542, 25),IR(1, 0)}, // DebugFunctionDeclaration in debuginfo
    {20,IR(918, 11),IR(55567, 14),IR(1, 0)}, // DebugFunction in debuginfo
    {21,IR(929, 5),IR(55581, 18),IR(1, 0)}, // DebugLexicalBlock in debuginfo
    {22,IR(934, 3),IR(55599, 31),IR(1, 0)}, // DebugLexicalBlockDiscriminator in debuginfo
    {23,IR(937, 2),IR(55630, 11),IR(1, 0)}, // DebugScope in debuginfo
    {24,IR(0, 0),IR(55641, 13),IR(1, 0)}, // DebugNoScope in debuginfo
    {25,IR(939, 3),IR(55654, 15),IR(1, 0)}, // DebugInlinedAt in debuginfo
    {26,IR(942, 7),IR(55711, 19),IR(1, 0)}, // DebugLocalVariable in debuginfo
    {27,IR(36, 2),IR(55730, 21),IR(1, 0)}, // DebugInlinedVariable in debuginfo
    {28,IR(33, 3),IR(55751, 13),IR(1, 0)}, // DebugDeclare in debuginfo
    {29,IR(375, 3),IR(55764, 11),IR(1, 0)}, // DebugValue in debuginfo
    {30,IR(949, 2),IR(55808, 15),IR(1, 0)}, // DebugOperation in debuginfo
    {31,IR(766, 1),IR(55823, 16),IR(1, 0)}, // DebugExpression in debuginfo
    {32,IR(951, 4),IR(55839, 14),IR(1, 0)}, // DebugMacroDef in debuginfo
    {33,IR(934, 3),IR(55853, 16),IR(1, 0)}, // DebugMacroUndef in debuginfo
    {1,IR(10, 1),IR(55869, 6),IR(1, 0)}, // Round in glsl_std_450
    {2,IR(10, 1),IR(55875, 10),IR(1, 0)}, // RoundEven in glsl_std_450
    {3,IR(10, 1),IR(55885, 6),IR(1, 0)}, // Trunc in glsl_std_450
    {4,IR(10, 1),IR(55891, 5),IR(1, 0)}, // FAbs in glsl_std_450
    {5,IR(10, 1),IR(55896, 5),IR(1, 0)}, // SAbs in glsl_std_450
    {6,IR(10, 1),IR(55901, 6),IR(1, 0)}, // FSign in glsl_std_450
    {7,IR(10, 1),IR(55907, 6),IR(1, 0)}, // SSign in glsl_std_450
    {8,IR(10, 1),IR(55913, 6),IR(1, 0)}, // Floor in glsl_std_450
    {9,IR(10, 1),IR(55919, 5),IR(1, 0)}, // Ceil in glsl_std_450
    {10,IR(10, 1),IR(55924, 6),IR(1, 0)}, // Fract in glsl_std_450
    {11,IR(10, 1),IR(55930, 8),IR(1, 0)}, // Radians in glsl_std_450
    {12,IR(10, 1),IR(55938, 8),IR(1, 0)}, // Degrees in glsl_std_450
    {13,IR(10, 1),IR(55946, 4),IR(1, 0)}, // Sin in glsl_std_450
    {14,IR(10, 1),IR(55950, 4),IR(1, 0)}, // Cos in glsl_std_450
    {15,IR(10, 1),IR(55954, 4),IR(1, 0)}, // Tan in glsl_std_450
    {16,IR(10, 1),IR(55958, 5),IR(1, 0)}, // Asin in glsl_std_450
    {17,IR(10, 1),IR(55963, 5),IR(1, 0)}, // Acos in glsl_std_450
    {18,IR(10, 1),IR(55968, 5),IR(1, 0)}, // Atan in glsl_std_450
    {19,IR(10, 1),IR(55973, 5),IR(1, 0)}, // Sinh in glsl_std_450
    {20,IR(10, 1),IR(55978, 5),IR(1, 0)}, // Cosh in glsl_std_450
    {21,IR(10, 1),IR(55983, 5),IR(1, 0)}, // Tanh in glsl_std_450
    {22,IR(10, 1),IR(55988, 6),IR(1, 0)}, // Asinh in glsl_std_450
    {23,IR(10, 1),IR(55994, 6),IR(1, 0)}, // Acosh in glsl_std_450
    {24,IR(10, 1),IR(56000, 6),IR(1, 0)}, // Atanh in glsl_std_450
    {25,IR(36, 2),IR(56006, 6),IR(1, 0)}, // Atan2 in glsl_std_450
    {26,IR(36, 2),IR(56012, 4),IR(1, 0)}, // Pow in glsl_std_450
    {27,IR(10, 1),IR(56016, 4),IR(1, 0)}, // Exp in glsl_std_450
    {28,IR(10, 1),IR(56020, 4),IR(1, 0)}, // Log in glsl_std_450
    {29,IR(10, 1),IR(56024, 5),IR(1, 0)}, // Exp2 in glsl_std_450
    {30,IR(10, 1),IR(56029, 5),IR(1, 0)}, // Log2 in glsl_std_450
    {31,IR(10, 1),IR(56034, 5),IR(1, 0)}, // Sqrt in glsl_std_450
    {32,IR(10, 1),IR(56039, 12),IR(1, 0)}, // InverseSqrt in glsl_std_450
    {33,IR(10, 1),IR(56051, 12),IR(1, 0)}, // Determinant in glsl_std_450
    {34,IR(10, 1),IR(56063, 14),IR(1, 0)}, // MatrixInverse in glsl_std_450
    {35,IR(36, 2),IR(56077, 5),IR(1, 0)}, // Modf in glsl_std_450
    {36,IR(10, 1),IR(56082, 11),IR(1, 0)}, // ModfStruct in glsl_std_450
    {37,IR(36, 2),IR(56093, 5),IR(1, 0)}, // FMin in glsl_std_450
    {38,IR(36, 2),IR(56098, 5),IR(1, 0)}, // UMin in glsl_std_450
    {39,IR(36, 2),IR(56103, 5),IR(1, 0)}, // SMin in glsl_std_450
    {40,IR(36, 2),IR(56108, 5),IR(1, 0)}, // FMax in glsl_std_450
    {41,IR(36, 2),IR(56113, 5),IR(1, 0)}, // UMax in glsl_std_450
    {42,IR(36, 2),IR(56118, 5),IR(1, 0)}, // SMax in glsl_std_450
    {43,IR(33, 3),IR(56123, 7),IR(1, 0)}, // FClamp in glsl_std_450
    {44,IR(33, 3),IR(56130, 7),IR(1, 0)}, // UClamp in glsl_std_450
    {45,IR(33, 3),IR(56137, 7),IR(1, 0)}, // SClamp in glsl_std_450
    {46,IR(33, 3),IR(56144, 5),IR(1, 0)}, // FMix in glsl_std_450
    {47,IR(33, 3),IR(56149, 5),IR(1, 0)}, // IMix in glsl_std_450
    {48,IR(36, 2),IR(56154, 5),IR(1, 0)}, // Step in glsl_std_450
    {49,IR(33, 3),IR(56159, 11),IR(1, 0)}, // SmoothStep in glsl_std_450
    {50,IR(33, 3),IR(56170, 4),IR(1, 0)}, // Fma in glsl_std_450
    {51,IR(36, 2),IR(56174, 6),IR(1, 0)}, // Frexp in glsl_std_450
    {52,IR(10, 1),IR(56180, 12),IR(1, 0)}, // FrexpStruct in glsl_std_450
    {53,IR(36, 2),IR(56192, 6),IR(1, 0)}, // Ldexp in glsl_std_450
    {54,IR(10, 1),IR(56198, 13),IR(1, 0)}, // PackSnorm4x8 in glsl_std_450
    {55,IR(10, 1),IR(56211, 13),IR(1, 0)}, // PackUnorm4x8 in glsl_std_450
    {56,IR(10, 1),IR(56224, 14),IR(1, 0)}, // PackSnorm2x16 in glsl_std_450
    {57,IR(10, 1),IR(56238, 14),IR(1, 0)}, // PackUnorm2x16 in glsl_std_450
    {58,IR(10, 1),IR(56252, 13),IR(1, 0)}, // PackHalf2x16 in glsl_std_450
    {59,IR(10, 1),IR(56265, 15),IR(359, 1)}, // PackDouble2x32 in glsl_std_450
    {60,IR(10, 1),IR(56280, 16),IR(1, 0)}, // UnpackSnorm2x16 in glsl_std_450
    {61,IR(10, 1),IR(56296, 16),IR(1, 0)}, // UnpackUnorm2x16 in glsl_std_450
    {62,IR(10, 1),IR(56312, 15),IR(1, 0)}, // UnpackHalf2x16 in glsl_std_450
    {63,IR(10, 1),IR(56327, 15),IR(1, 0)}, // UnpackSnorm4x8 in glsl_std_450
    {64,IR(10, 1),IR(56342, 15),IR(1, 0)}, // UnpackUnorm4x8 in glsl_std_450
    {65,IR(10, 1),IR(56357, 17),IR(359, 1)}, // UnpackDouble2x32 in glsl_std_450
    {66,IR(10, 1),IR(56374, 7),IR(1, 0)}, // Length in glsl_std_450
    {67,IR(36, 2),IR(56381, 9),IR(1, 0)}, // Distance in glsl_std_450
    {68,IR(36, 2),IR(56390, 6),IR(1, 0)}, // Cross in glsl_std_450
    {69,IR(10, 1),IR(56396, 10),IR(1, 0)}, // Normalize in glsl_std_450
    {70,IR(33, 3),IR(56406, 12),IR(1, 0)}, // FaceForward in glsl_std_450
    {71,IR(36, 2),IR(56418, 8),IR(1, 0)}, // Reflect in glsl_std_450
    {72,IR(33, 3),IR(56426, 8),IR(1, 0)}, // Refract in glsl_std_450
    {73,IR(10, 1),IR(56434, 9),IR(1, 0)}, // FindILsb in glsl_std_450
    {74,IR(10, 1),IR(56443, 9),IR(1, 0)}, // FindSMsb in glsl_std_450
    {75,IR(10, 1),IR(56452, 9),IR(1, 0)}, // FindUMsb in glsl_std_450
    {76,IR(10, 1),IR(56461, 22),IR(360, 1)}, // InterpolateAtCentroid in glsl_std_450
    {77,IR(36, 2),IR(56483, 20),IR(360, 1)}, // InterpolateAtSample in glsl_std_450
    {78,IR(36, 2),IR(56503, 20),IR(360, 1)}, // InterpolateAtOffset in glsl_std_450
    {79,IR(36, 2),IR(56523, 5),IR(1, 0)}, // NMin in glsl_std_450
    {80,IR(36, 2),IR(56528, 5),IR(1, 0)}, // NMax in glsl_std_450
    {81,IR(33, 3),IR(56533, 7),IR(1, 0)}, // NClamp in glsl_std_450
    {1,IR(399, 5),IR(6323, 7),IR(1, 0)}, // Kernel in nonsemantic_clspvreflection
    {2,IR(955, 5),IR(56540, 13),IR(1, 0)}, // ArgumentInfo in nonsemantic_clspvreflection
    {3,IR(605, 5),IR(56553, 22),IR(1, 0)}, // ArgumentStorageBuffer in nonsemantic_clspvreflection
    {4,IR(605, 5),IR(56575, 16),IR(1, 0)}, // ArgumentUniform in nonsemantic_clspvreflection
    {5,IR(569, 7),IR(56591, 25),IR(1, 0)}, // ArgumentPodStorageBuffer in nonsemantic_clspvreflection
    {6,IR(569, 7),IR(56616, 19),IR(1, 0)}, // ArgumentPodUniform in nonsemantic_clspvreflection
    {7,IR(605, 5),IR(56635, 24),IR(1, 0)}, // ArgumentPodPushConstant in nonsemantic_clspvreflection
    {8,IR(605, 5),IR(56659, 21),IR(1, 0)}, // ArgumentSampledImage in nonsemantic_clspvreflection
    {9,IR(605, 5),IR(56680, 21),IR(1, 0)}, // ArgumentStorageImage in nonsemantic_clspvreflection
    {10,IR(605, 5),IR(56701, 16),IR(1, 0)}, // ArgumentSampler in nonsemantic_clspvreflection
    {11,IR(605, 5),IR(56717, 18),IR(1, 0)}, // ArgumentWorkgroup in nonsemantic_clspvreflection
    {12,IR(33, 3),IR(56735, 26),IR(1, 0)}, // SpecConstantWorkgroupSize in nonsemantic_clspvreflection
    {13,IR(33, 3),IR(56761, 25),IR(1, 0)}, // SpecConstantGlobalOffset in nonsemantic_clspvreflection
    {14,IR(10, 1),IR(56786, 20),IR(1, 0)}, // SpecConstantWorkDim in nonsemantic_clspvreflection
    {15,IR(36, 2),IR(56806, 25),IR(1, 0)}, // PushConstantGlobalOffset in nonsemantic_clspvreflection
    {16,IR(36, 2),IR(56831, 30),IR(1, 0)}, // PushConstantEnqueuedLocalSize in nonsemantic_clspvreflection
    {17,IR(36, 2),IR(56861, 23),IR(1, 0)}, // PushConstantGlobalSize in nonsemantic_clspvreflection
    {18,IR(36, 2),IR(56884, 25),IR(1, 0)}, // PushConstantRegionOffset in nonsemantic_clspvreflection
    {19,IR(36, 2),IR(56909, 26),IR(1, 0)}, // PushConstantNumWorkgroups in nonsemantic_clspvreflection
    {20,IR(36, 2),IR(56935, 30),IR(1, 0)}, // PushConstantRegionGroupOffset in nonsemantic_clspvreflection
    {21,IR(33, 3),IR(56965, 26),IR(1, 0)}, // ConstantDataStorageBuffer in nonsemantic_clspvreflection
    {22,IR(33, 3),IR(56991, 20),IR(1, 0)}, // ConstantDataUniform in nonsemantic_clspvreflection
    {23,IR(33, 3),IR(10016, 15),IR(1, 0)}, // LiteralSampler in nonsemantic_clspvreflection
    {24,IR(296, 4),IR(57011, 30),IR(1, 0)}, // PropertyRequiredWorkgroupSize in nonsemantic_clspvreflection
    {25,IR(10, 1),IR(57041, 28),IR(1, 0)}, // SpecConstantSubgroupMaxSize in nonsemantic_clspvreflection
    {26,IR(605, 5),IR(57069, 28),IR(1, 0)}, // ArgumentPointerPushConstant in nonsemantic_clspvreflection
    {27,IR(569, 7),IR(57097, 23),IR(1, 0)}, // ArgumentPointerUniform in nonsemantic_clspvreflection
    {28,IR(33, 3),IR(57120, 35),IR(1, 0)}, // ProgramScopeVariablesStorageBuffer in nonsemantic_clspvreflection
    {29,IR(33, 3),IR(57155, 38),IR(1, 0)}, // ProgramScopeVariablePointerRelocation in nonsemantic_clspvreflection
    {30,IR(296, 4),IR(57193, 42),IR(1, 0)}, // ImageArgumentInfoChannelOrderPushConstant in nonsemantic_clspvreflection
    {31,IR(296, 4),IR(57235, 45),IR(1, 0)}, // ImageArgumentInfoChannelDataTypePushConstant in nonsemantic_clspvreflection
    {32,IR(547, 6),IR(57280, 37),IR(1, 0)}, // ImageArgumentInfoChannelOrderUniform in nonsemantic_clspvreflection
    {33,IR(547, 6),IR(57317, 40),IR(1, 0)}, // ImageArgumentInfoChannelDataTypeUniform in nonsemantic_clspvreflection
    {34,IR(605, 5),IR(57357, 27),IR(1, 0)}, // ArgumentStorageTexelBuffer in nonsemantic_clspvreflection
    {35,IR(605, 5),IR(57384, 27),IR(1, 0)}, // ArgumentUniformTexelBuffer in nonsemantic_clspvreflection
    {36,IR(33, 3),IR(57411, 32),IR(1, 0)}, // ConstantDataPointerPushConstant in nonsemantic_clspvreflection
    {37,IR(33, 3),IR(57443, 40),IR(1, 0)}, // ProgramScopeVariablePointerPushConstant in nonsemantic_clspvreflection
    {38,IR(375, 3),IR(57483, 11),IR(1, 0)}, // PrintfInfo in nonsemantic_clspvreflection
    {39,IR(33, 3),IR(57494, 26),IR(1, 0)}, // PrintfBufferStorageBuffer in nonsemantic_clspvreflection
    {40,IR(33, 3),IR(57520, 32),IR(1, 0)}, // PrintfBufferPointerPushConstant in nonsemantic_clspvreflection
    {41,IR(296, 4),IR(57552, 34),IR(1, 0)}, // NormalizedSamplerMaskPushConstant in nonsemantic_clspvreflection
    {42,IR(36, 2),IR(57586, 22),IR(1, 0)}, // WorkgroupVariableSize in nonsemantic_clspvreflection
    {1,IR(168, 2),IR(57608, 12),IR(1, 0)}, // DebugPrintf in nonsemantic_debugprintf
    {1,IR(36, 2),IR(57620, 11),IR(1, 0)}, // DebugGraph in nonsemantic_graph_debuginfo
    {2,IR(375, 3),IR(55808, 15),IR(1, 0)}, // DebugOperation in nonsemantic_graph_debuginfo
    {3,IR(960, 3),IR(57631, 12),IR(1, 0)}, // DebugTensor in nonsemantic_graph_debuginfo
    {0,IR(0, 0),IR(55010, 14),IR(1, 0)}, // DebugInfoNone in nonsemantic_shader_debuginfo
    {1,IR(296, 4),IR(55024, 21),IR(1, 0)}, // DebugCompilationUnit in nonsemantic_shader_debuginfo
    {2,IR(605, 5),IR(55097, 15),IR(1, 0)}, // DebugTypeBasic in nonsemantic_shader_debuginfo
    {3,IR(33, 3),IR(55146, 17),IR(1, 0)}, // DebugTypePointer in nonsemantic_shader_debuginfo
    {4,IR(36, 2),IR(55201, 19),IR(1, 0)}, // DebugTypeQualifier in nonsemantic_shader_debuginfo
    {5,IR(168, 2),IR(55220, 15),IR(1, 0)}, // DebugTypeArray in nonsemantic_shader_debuginfo
    {6,IR(36, 2),IR(55235, 16),IR(1, 0)}, // DebugTypeVector in nonsemantic_shader_debuginfo
    {7,IR(547, 6),IR(55251, 13),IR(1, 0)}, // DebugTypedef in nonsemantic_shader_debuginfo
    {8,IR(375, 3),IR(55264, 18),IR(1, 0)}, // DebugTypeFunction in nonsemantic_shader_debuginfo
    {9,IR(963, 9),IR(55282, 14),IR(1, 0)}, // DebugTypeEnum in nonsemantic_shader_debuginfo
    {10,IR(972, 10),IR(55334, 19),IR(1, 0)}, // DebugTypeComposite in nonsemantic_shader_debuginfo
    {11,IR(982, 9),IR(55353, 16),IR(1, 0)}, // DebugTypeMember in nonsemantic_shader_debuginfo
    {12,IR(296, 4),IR(55369, 21),IR(1, 0)}, // DebugTypeInheritance in nonsemantic_shader_debuginfo
    {13,IR(36, 2),IR(55390, 21),IR(1, 0)}, // DebugTypePtrToMember in nonsemantic_shader_debuginfo
    {14,IR(168, 2),IR(55411, 18),IR(1, 0)}, // DebugTypeTemplate in nonsemantic_shader_debuginfo
    {15,IR(547, 6),IR(55429, 27),IR(1, 0)}, // DebugTypeTemplateParameter in nonsemantic_shader_debuginfo
    {16,IR(699, 5),IR(55456, 35),IR(1, 0)}, // DebugTypeTemplateTemplateParameter in nonsemantic_shader_debuginfo
    {17,IR(991, 5),IR(55491, 31),IR(1, 0)}, // DebugTypeTemplateParameterPack in nonsemantic_shader_debuginfo
    {18,IR(837, 10),IR(55522, 20),IR(1, 0)}, // DebugGlobalVariable in nonsemantic_shader_debuginfo
    {19,IR(471, 8),IR(55542, 25),IR(1, 0)}, // DebugFunctionDeclaration in nonsemantic_shader_debuginfo
    {20,IR(837, 10),IR(55567, 14),IR(1, 0)}, // DebugFunction in nonsemantic_shader_debuginfo
    {21,IR(605, 5),IR(55581, 18),IR(1, 0)}, // DebugLexicalBlock in nonsemantic_shader_debuginfo
    {22,IR(33, 3),IR(55599, 31),IR(1, 0)}, // DebugLexicalBlockDiscriminator in nonsemantic_shader_debuginfo
    {23,IR(937, 2),IR(55630, 11),IR(1, 0)}, // DebugScope in nonsemantic_shader_debuginfo
    {24,IR(0, 0),IR(55641, 13),IR(1, 0)}, // DebugNoScope in nonsemantic_shader_debuginfo
    {25,IR(960, 3),IR(55654, 15),IR(1, 0)}, // DebugInlinedAt in nonsemantic_shader_debuginfo
    {26,IR(996, 8),IR(55711, 19),IR(1, 0)}, // DebugLocalVariable in nonsemantic_shader_debuginfo
    {27,IR(36, 2),IR(55730, 21),IR(1, 0)}, // DebugInlinedVariable in nonsemantic_shader_debuginfo
    {28,IR(1004, 4),IR(55751, 13),IR(1, 0)}, // DebugDeclare in nonsemantic_shader_debuginfo
    {29,IR(1004, 4),IR(55764, 11),IR(1, 0)}, // DebugValue in nonsemantic_shader_debuginfo
    {30,IR(168, 2),IR(55808, 15),IR(1, 0)}, // DebugOperation in nonsemantic_shader_debuginfo
    {31,IR(766, 1),IR(55823, 16),IR(1, 0)}, // DebugExpression in nonsemantic_shader_debuginfo
    {32,IR(592, 4),IR(55839, 14),IR(1, 0)}, // DebugMacroDef in nonsemantic_shader_debuginfo
    {33,IR(33, 3),IR(55853, 16),IR(1, 0)}, // DebugMacroUndef in nonsemantic_shader_debuginfo
    {34,IR(528, 7),IR(57643, 20),IR(1, 0)}, // DebugImportedEntity in nonsemantic_shader_debuginfo
    {35,IR(937, 2),IR(57663, 12),IR(1, 0)}, // DebugSource in nonsemantic_shader_debuginfo
    {101,IR(36, 2),IR(57675, 24),IR(1, 0)}, // DebugFunctionDefinition in nonsemantic_shader_debuginfo
    {102,IR(10, 1),IR(57699, 21),IR(1, 0)}, // DebugSourceContinued in nonsemantic_shader_debuginfo
    {103,IR(699, 5),IR(57720, 10),IR(1, 0)}, // DebugLine in nonsemantic_shader_debuginfo
    {104,IR(0, 0),IR(57730, 12),IR(1, 0)}, // DebugNoLine in nonsemantic_shader_debuginfo
    {105,IR(36, 2),IR(57742, 21),IR(1, 0)}, // DebugBuildIdentifier in nonsemantic_shader_debuginfo
    {106,IR(10, 1),IR(57763, 17),IR(1, 0)}, // DebugStoragePath in nonsemantic_shader_debuginfo
    {107,IR(605, 5),IR(57780, 16),IR(1, 0)}, // DebugEntryPoint in nonsemantic_shader_debuginfo
    {108,IR(33, 3),IR(57796, 16),IR(1, 0)}, // DebugTypeMatrix in nonsemantic_shader_debuginfo
    {109,IR(36, 2),IR(57812, 21),IR(1, 0)}, // DebugTypeVectorIdEXT in nonsemantic_shader_debuginfo
    {110,IR(699, 5),IR(57833, 30),IR(1, 0)}, // DebugTypeCooperativeMatrixKHR in nonsemantic_shader_debuginfo
    {1,IR(789, 9),IR(57863, 14),IR(1, 0)}, // Configuration in nonsemantic_vkspreflection
    {2,IR(10, 1),IR(57877, 13),IR(1, 0)}, // StartCounter in nonsemantic_vkspreflection
    {3,IR(10, 1),IR(57890, 12),IR(1, 0)}, // StopCounter in nonsemantic_vkspreflection
    {4,IR(296, 4),IR(57902, 14),IR(1, 0)}, // PushConstants in nonsemantic_vkspreflection
    {5,IR(33, 3),IR(57916, 23),IR(1, 0)}, // SpecializationMapEntry in nonsemantic_vkspreflection
    {6,IR(1008, 15),IR(57939, 20),IR(1, 0)}, // DescriptorSetBuffer in nonsemantic_vkspreflection
    {7,IR(1023, 33),IR(57959, 19),IR(1, 0)}, // DescriptorSetImage in nonsemantic_vkspreflection
    {8,IR(1056, 19),IR(57978, 21),IR(1, 0)}, // DescriptorSetSampler in nonsemantic_vkspreflection
    {0,IR(0, 0),IR(55010, 14),IR(1, 0)}, // DebugInfoNone in opencl_debuginfo_100
    {1,IR(1075, 4),IR(55024, 21),IR(1, 0)}, // DebugCompilationUnit in opencl_debuginfo_100
    {2,IR(1079, 3),IR(55097, 15),IR(1, 0)}, // DebugTypeBasic in opencl_debuginfo_100
    {3,IR(1082, 3),IR(55146, 17),IR(1, 0)}, // DebugTypePointer in opencl_debuginfo_100
    {4,IR(1085, 2),IR(55201, 19),IR(1, 0)}, // DebugTypeQualifier in opencl_debuginfo_100
    {5,IR(168, 2),IR(55220, 15),IR(1, 0)}, // DebugTypeArray in opencl_debuginfo_100
    {6,IR(261, 2),IR(55235, 16),IR(1, 0)}, // DebugTypeVector in opencl_debuginfo_100
    {7,IR(855, 6),IR(55251, 13),IR(1, 0)}, // DebugTypedef in opencl_debuginfo_100
    {8,IR(1087, 3),IR(55264, 18),IR(1, 0)}, // DebugTypeFunction in opencl_debuginfo_100
    {9,IR(1090, 9),IR(55282, 14),IR(1, 0)}, // DebugTypeEnum in opencl_debuginfo_100
    {10,IR(1099, 10),IR(55334, 19),IR(1, 0)}, // DebugTypeComposite in opencl_debuginfo_100
    {11,IR(1109, 10),IR(55353, 16),IR(1, 0)}, // DebugTypeMember in opencl_debuginfo_100
    {12,IR(1119, 5),IR(55369, 21),IR(1, 0)}, // DebugTypeInheritance in opencl_debuginfo_100
    {13,IR(36, 2),IR(55390, 21),IR(1, 0)}, // DebugTypePtrToMember in opencl_debuginfo_100
    {14,IR(168, 2),IR(55411, 18),IR(1, 0)}, // DebugTypeTemplate in opencl_debuginfo_100
    {15,IR(894, 6),IR(55429, 27),IR(1, 0)}, // DebugTypeTemplateParameter in opencl_debuginfo_100
    {16,IR(900, 5),IR(55456, 35),IR(1, 0)}, // DebugTypeTemplateTemplateParameter in opencl_debuginfo_100
    {17,IR(905, 5),IR(55491, 31),IR(1, 0)}, // DebugTypeTemplateParameterPack in opencl_debuginfo_100
    {18,IR(1109, 10),IR(55522, 20),IR(1, 0)}, // DebugGlobalVariable in opencl_debuginfo_100
    {19,IR(1124, 8),IR(55542, 25),IR(1, 0)}, // DebugFunctionDeclaration in opencl_debuginfo_100
    {20,IR(1132, 11),IR(55567, 14),IR(1, 0)}, // DebugFunction in opencl_debuginfo_100
    {21,IR(929, 5),IR(55581, 18),IR(1, 0)}, // DebugLexicalBlock in opencl_debuginfo_100
    {22,IR(934, 3),IR(55599, 31),IR(1, 0)}, // DebugLexicalBlockDiscriminator in opencl_debuginfo_100
    {23,IR(937, 2),IR(55630, 11),IR(1, 0)}, // DebugScope in opencl_debuginfo_100
    {24,IR(0, 0),IR(55641, 13),IR(1, 0)}, // DebugNoScope in opencl_debuginfo_100
    {25,IR(939, 3),IR(55654, 15),IR(1, 0)}, // DebugInlinedAt in opencl_debuginfo_100
    {26,IR(1143, 8),IR(55711, 19),IR(1, 0)}, // DebugLocalVariable in opencl_debuginfo_100
    {27,IR(36, 2),IR(55730, 21),IR(1, 0)}, // DebugInlinedVariable in opencl_debuginfo_100
    {28,IR(33, 3),IR(55751, 13),IR(1, 0)}, // DebugDeclare in opencl_debuginfo_100
    {29,IR(1004, 4),IR(55764, 11),IR(1, 0)}, // DebugValue in opencl_debuginfo_100
    {30,IR(1151, 2),IR(55808, 15),IR(1, 0)}, // DebugOperation in opencl_debuginfo_100
    {31,IR(766, 1),IR(55823, 16),IR(1, 0)}, // DebugExpression in opencl_debuginfo_100
    {32,IR(951, 4),IR(55839, 14),IR(1, 0)}, // DebugMacroDef in opencl_debuginfo_100
    {33,IR(934, 3),IR(55853, 16),IR(1, 0)}, // DebugMacroUndef in opencl_debuginfo_100
    {34,IR(1153, 7),IR(57643, 20),IR(1, 0)}, // DebugImportedEntity in opencl_debuginfo_100
    {35,IR(937, 2),IR(57663, 12),IR(1, 0)}, // DebugSource in opencl_debuginfo_100
    {36,IR(1160, 8),IR(58299, 17),IR(1, 0)}, // DebugModuleINTEL in opencl_debuginfo_100
    {0,IR(10, 1),IR(58316, 5),IR(1, 0)}, // acos in opencl_std_100
    {1,IR(10, 1),IR(58321, 6),IR(1, 0)}, // acosh in opencl_std_100
    {2,IR(10, 1),IR(58327, 7),IR(1, 0)}, // acospi in opencl_std_100
    {3,IR(10, 1),IR(58334, 5),IR(1, 0)}, // asin in opencl_std_100
    {4,IR(10, 1),IR(58339, 6),IR(1, 0)}, // asinh in opencl_std_100
    {5,IR(10, 1),IR(58345, 7),IR(1, 0)}, // asinpi in opencl_std_100
    {6,IR(10, 1),IR(58352, 5),IR(1, 0)}, // atan in opencl_std_100
    {7,IR(36, 2),IR(58357, 6),IR(1, 0)}, // atan2 in opencl_std_100
    {8,IR(10, 1),IR(58363, 6),IR(1, 0)}, // atanh in opencl_std_100
    {9,IR(10, 1),IR(58369, 7),IR(1, 0)}, // atanpi in opencl_std_100
    {10,IR(36, 2),IR(58376, 8),IR(1, 0)}, // atan2pi in opencl_std_100
    {11,IR(10, 1),IR(58384, 5),IR(1, 0)}, // cbrt in opencl_std_100
    {12,IR(10, 1),IR(58389, 5),IR(1, 0)}, // ceil in opencl_std_100
    {13,IR(36, 2),IR(58394, 9),IR(1, 0)}, // copysign in opencl_std_100
    {14,IR(10, 1),IR(58403, 4),IR(1, 0)}, // cos in opencl_std_100
    {15,IR(10, 1),IR(58407, 5),IR(1, 0)}, // cosh in opencl_std_100
    {16,IR(10, 1),IR(58412, 6),IR(1, 0)}, // cospi in opencl_std_100
    {17,IR(10, 1),IR(58418, 5),IR(1, 0)}, // erfc in opencl_std_100
    {18,IR(10, 1),IR(58423, 4),IR(1, 0)}, // erf in opencl_std_100
    {19,IR(10, 1),IR(58427, 4),IR(1, 0)}, // exp in opencl_std_100
    {20,IR(10, 1),IR(58431, 5),IR(1, 0)}, // exp2 in opencl_std_100
    {21,IR(10, 1),IR(58436, 6),IR(1, 0)}, // exp10 in opencl_std_100
    {22,IR(10, 1),IR(58442, 6),IR(1, 0)}, // expm1 in opencl_std_100
    {23,IR(10, 1),IR(58448, 5),IR(1, 0)}, // fabs in opencl_std_100
    {24,IR(36, 2),IR(58453, 5),IR(1, 0)}, // fdim in opencl_std_100
    {25,IR(10, 1),IR(58458, 6),IR(1, 0)}, // floor in opencl_std_100
    {26,IR(33, 3),IR(58464, 4),IR(1, 0)}, // fma in opencl_std_100
    {27,IR(36, 2),IR(58468, 5),IR(1, 0)}, // fmax in opencl_std_100
    {28,IR(36, 2),IR(58473, 5),IR(1, 0)}, // fmin in opencl_std_100
    {29,IR(36, 2),IR(58478, 5),IR(1, 0)}, // fmod in opencl_std_100
    {30,IR(36, 2),IR(58483, 6),IR(1, 0)}, // fract in opencl_std_100
    {31,IR(36, 2),IR(58489, 6),IR(1, 0)}, // frexp in opencl_std_100
    {32,IR(36, 2),IR(58495, 6),IR(1, 0)}, // hypot in opencl_std_100
    {33,IR(10, 1),IR(58501, 6),IR(1, 0)}, // ilogb in opencl_std_100
    {34,IR(36, 2),IR(58507, 6),IR(1, 0)}, // ldexp in opencl_std_100
    {35,IR(10, 1),IR(58513, 7),IR(1, 0)}, // lgamma in opencl_std_100
    {36,IR(36, 2),IR(58520, 9),IR(1, 0)}, // lgamma_r in opencl_std_100
    {37,IR(10, 1),IR(58529, 4),IR(1, 0)}, // log in opencl_std_100
    {38,IR(10, 1),IR(58533, 5),IR(1, 0)}, // log2 in opencl_std_100
    {39,IR(10, 1),IR(58538, 6),IR(1, 0)}, // log10 in opencl_std_100
    {40,IR(10, 1),IR(58544, 6),IR(1, 0)}, // log1p in opencl_std_100
    {41,IR(10, 1),IR(58550, 5),IR(1, 0)}, // logb in opencl_std_100
    {42,IR(33, 3),IR(58555, 4),IR(1, 0)}, // mad in opencl_std_100
    {43,IR(36, 2),IR(58559, 7),IR(1, 0)}, // maxmag in opencl_std_100
    {44,IR(36, 2),IR(58566, 7),IR(1, 0)}, // minmag in opencl_std_100
    {45,IR(36, 2),IR(58573, 5),IR(1, 0)}, // modf in opencl_std_100
    {46,IR(10, 1),IR(58578, 4),IR(1, 0)}, // nan in opencl_std_100
    {47,IR(36, 2),IR(58582, 10),IR(1, 0)}, // nextafter in opencl_std_100
    {48,IR(36, 2),IR(58592, 4),IR(1, 0)}, // pow in opencl_std_100
    {49,IR(36, 2),IR(58596, 5),IR(1, 0)}, // pown in opencl_std_100
    {50,IR(36, 2),IR(58601, 5),IR(1, 0)}, // powr in opencl_std_100
    {51,IR(36, 2),IR(58606, 10),IR(1, 0)}, // remainder in opencl_std_100
    {52,IR(33, 3),IR(58616, 7),IR(1, 0)}, // remquo in opencl_std_100
    {53,IR(10, 1),IR(58623, 5),IR(1, 0)}, // rint in opencl_std_100
    {54,IR(36, 2),IR(58628, 6),IR(1, 0)}, // rootn in opencl_std_100
    {55,IR(10, 1),IR(58634, 6),IR(1, 0)}, // round in opencl_std_100
    {56,IR(10, 1),IR(58640, 6),IR(1, 0)}, // rsqrt in opencl_std_100
    {57,IR(10, 1),IR(58646, 4),IR(1, 0)}, // sin in opencl_std_100
    {58,IR(36, 2),IR(58650, 7),IR(1, 0)}, // sincos in opencl_std_100
    {59,IR(10, 1),IR(58657, 5),IR(1, 0)}, // sinh in opencl_std_100
    {60,IR(10, 1),IR(58662, 6),IR(1, 0)}, // sinpi in opencl_std_100
    {61,IR(10, 1),IR(58668, 5),IR(1, 0)}, // sqrt in opencl_std_100
    {62,IR(10, 1),IR(58673, 4),IR(1, 0)}, // tan in opencl_std_100
    {63,IR(10, 1),IR(58677, 5),IR(1, 0)}, // tanh in opencl_std_100
    {64,IR(10, 1),IR(58682, 6),IR(1, 0)}, // tanpi in opencl_std_100
    {65,IR(10, 1),IR(58688, 7),IR(1, 0)}, // tgamma in opencl_std_100
    {66,IR(10, 1),IR(58695, 6),IR(1, 0)}, // trunc in opencl_std_100
    {67,IR(10, 1),IR(58701, 9),IR(1, 0)}, // half_cos in opencl_std_100
    {68,IR(36, 2),IR(58710, 12),IR(1, 0)}, // half_divide in opencl_std_100
    {69,IR(10, 1),IR(58722, 9),IR(1, 0)}, // half_exp in opencl_std_100
    {70,IR(10, 1),IR(58731, 10),IR(1, 0)}, // half_exp2 in opencl_std_100
    {71,IR(10, 1),IR(58741, 11),IR(1, 0)}, // half_exp10 in opencl_std_100
    {72,IR(10, 1),IR(58752, 9),IR(1, 0)}, // half_log in opencl_std_100
    {73,IR(10, 1),IR(58761, 10),IR(1, 0)}, // half_log2 in opencl_std_100
    {74,IR(10, 1),IR(58771, 11),IR(1, 0)}, // half_log10 in opencl_std_100
    {75,IR(36, 2),IR(58782, 10),IR(1, 0)}, // half_powr in opencl_std_100
    {76,IR(10, 1),IR(58792, 11),IR(1, 0)}, // half_recip in opencl_std_100
    {77,IR(10, 1),IR(58803, 11),IR(1, 0)}, // half_rsqrt in opencl_std_100
    {78,IR(10, 1),IR(58814, 9),IR(1, 0)}, // half_sin in opencl_std_100
    {79,IR(10, 1),IR(58823, 10),IR(1, 0)}, // half_sqrt in opencl_std_100
    {80,IR(10, 1),IR(58833, 9),IR(1, 0)}, // half_tan in opencl_std_100
    {81,IR(10, 1),IR(58842, 11),IR(1, 0)}, // native_cos in opencl_std_100
    {82,IR(36, 2),IR(58853, 14),IR(1, 0)}, // native_divide in opencl_std_100
    {83,IR(10, 1),IR(58867, 11),IR(1, 0)}, // native_exp in opencl_std_100
    {84,IR(10, 1),IR(58878, 12),IR(1, 0)}, // native_exp2 in opencl_std_100
    {85,IR(10, 1),IR(58890, 13),IR(1, 0)}, // native_exp10 in opencl_std_100
    {86,IR(10, 1),IR(58903, 11),IR(1, 0)}, // native_log in opencl_std_100
    {87,IR(10, 1),IR(58914, 12),IR(1, 0)}, // native_log2 in opencl_std_100
    {88,IR(10, 1),IR(58926, 13),IR(1, 0)}, // native_log10 in opencl_std_100
    {89,IR(36, 2),IR(58939, 12),IR(1, 0)}, // native_powr in opencl_std_100
    {90,IR(10, 1),IR(58951, 13),IR(1, 0)}, // native_recip in opencl_std_100
    {91,IR(10, 1),IR(58964, 13),IR(1, 0)}, // native_rsqrt in opencl_std_100
    {92,IR(10, 1),IR(58977, 11),IR(1, 0)}, // native_sin in opencl_std_100
    {93,IR(10, 1),IR(58988, 12),IR(1, 0)}, // native_sqrt in opencl_std_100
    {94,IR(10, 1),IR(59000, 11),IR(1, 0)}, // native_tan in opencl_std_100
    {95,IR(33, 3),IR(59011, 7),IR(1, 0)}, // fclamp in opencl_std_100
    {96,IR(10, 1),IR(59018, 8),IR(1, 0)}, // degrees in opencl_std_100
    {97,IR(36, 2),IR(59026, 12),IR(1, 0)}, // fmax_common in opencl_std_100
    {98,IR(36, 2),IR(59038, 12),IR(1, 0)}, // fmin_common in opencl_std_100
    {99,IR(33, 3),IR(59050, 4),IR(1, 0)}, // mix in opencl_std_100
    {100,IR(10, 1),IR(59054, 8),IR(1, 0)}, // radians in opencl_std_100
    {101,IR(36, 2),IR(59062, 5),IR(1, 0)}, // step in opencl_std_100
    {102,IR(33, 3),IR(59067, 11),IR(1, 0)}, // smoothstep in opencl_std_100
    {103,IR(10, 1),IR(59078, 5),IR(1, 0)}, // sign in opencl_std_100
    {104,IR(36, 2),IR(59083, 6),IR(1, 0)}, // cross in opencl_std_100
    {105,IR(36, 2),IR(59089, 9),IR(1, 0)}, // distance in opencl_std_100
    {106,IR(10, 1),IR(59098, 7),IR(1, 0)}, // length in opencl_std_100
    {107,IR(10, 1),IR(59105, 10),IR(1, 0)}, // normalize in opencl_std_100
    {108,IR(36, 2),IR(59115, 14),IR(1, 0)}, // fast_distance in opencl_std_100
    {109,IR(10, 1),IR(59129, 12),IR(1, 0)}, // fast_length in opencl_std_100
    {110,IR(10, 1),IR(59141, 15),IR(1, 0)}, // fast_normalize in opencl_std_100
    {141,IR(10, 1),IR(59156, 6),IR(1, 0)}, // s_abs in opencl_std_100
    {142,IR(36, 2),IR(59162, 11),IR(1, 0)}, // s_abs_diff in opencl_std_100
    {143,IR(36, 2),IR(59173, 10),IR(1, 0)}, // s_add_sat in opencl_std_100
    {144,IR(36, 2),IR(59183, 10),IR(1, 0)}, // u_add_sat in opencl_std_100
    {145,IR(36, 2),IR(59193, 7),IR(1, 0)}, // s_hadd in opencl_std_100
    {146,IR(36, 2),IR(59200, 7),IR(1, 0)}, // u_hadd in opencl_std_100
    {147,IR(36, 2),IR(59207, 8),IR(1, 0)}, // s_rhadd in opencl_std_100
    {148,IR(36, 2),IR(59215, 8),IR(1, 0)}, // u_rhadd in opencl_std_100
    {149,IR(33, 3),IR(59223, 8),IR(1, 0)}, // s_clamp in opencl_std_100
    {150,IR(33, 3),IR(59231, 8),IR(1, 0)}, // u_clamp in opencl_std_100
    {151,IR(10, 1),IR(59239, 4),IR(1, 0)}, // clz in opencl_std_100
    {152,IR(10, 1),IR(59243, 4),IR(1, 0)}, // ctz in opencl_std_100
    {153,IR(33, 3),IR(59247, 9),IR(1, 0)}, // s_mad_hi in opencl_std_100
    {154,IR(33, 3),IR(59256, 10),IR(1, 0)}, // u_mad_sat in opencl_std_100
    {155,IR(33, 3),IR(59266, 10),IR(1, 0)}, // s_mad_sat in opencl_std_100
    {156,IR(36, 2),IR(59276, 6),IR(1, 0)}, // s_max in opencl_std_100
    {157,IR(36, 2),IR(59282, 6),IR(1, 0)}, // u_max in opencl_std_100
    {158,IR(36, 2),IR(59288, 6),IR(1, 0)}, // s_min in opencl_std_100
    {159,IR(36, 2),IR(59294, 6),IR(1, 0)}, // u_min in opencl_std_100
    {160,IR(36, 2),IR(59300, 9),IR(1, 0)}, // s_mul_hi in opencl_std_100
    {161,IR(36, 2),IR(59309, 7),IR(1, 0)}, // rotate in opencl_std_100
    {162,IR(36, 2),IR(59316, 10),IR(1, 0)}, // s_sub_sat in opencl_std_100
    {163,IR(36, 2),IR(59326, 10),IR(1, 0)}, // u_sub_sat in opencl_std_100
    {164,IR(36, 2),IR(59336, 11),IR(1, 0)}, // u_upsample in opencl_std_100
    {165,IR(36, 2),IR(59347, 11),IR(1, 0)}, // s_upsample in opencl_std_100
    {166,IR(10, 1),IR(59358, 9),IR(1, 0)}, // popcount in opencl_std_100
    {167,IR(33, 3),IR(59367, 8),IR(1, 0)}, // s_mad24 in opencl_std_100
    {168,IR(33, 3),IR(59375, 8),IR(1, 0)}, // u_mad24 in opencl_std_100
    {169,IR(36, 2),IR(59383, 8),IR(1, 0)}, // s_mul24 in opencl_std_100
    {170,IR(36, 2),IR(59391, 8),IR(1, 0)}, // u_mul24 in opencl_std_100
    {171,IR(1168, 3),IR(59399, 7),IR(1, 0)}, // vloadn in opencl_std_100
    {172,IR(33, 3),IR(59406, 8),IR(1, 0)}, // vstoren in opencl_std_100
    {173,IR(36, 2),IR(59414, 11),IR(1, 0)}, // vload_half in opencl_std_100
    {174,IR(1168, 3),IR(59425, 12),IR(1, 0)}, // vload_halfn in opencl_std_100
    {175,IR(33, 3),IR(59437, 12),IR(1, 0)}, // vstore_half in opencl_std_100
    {176,IR(1171, 4),IR(59449, 14),IR(1, 0)}, // vstore_half_r in opencl_std_100
    {177,IR(33, 3),IR(59463, 13),IR(1, 0)}, // vstore_halfn in opencl_std_100
    {178,IR(1171, 4),IR(59476, 15),IR(1, 0)}, // vstore_halfn_r in opencl_std_100
    {179,IR(1168, 3),IR(59491, 13),IR(1, 0)}, // vloada_halfn in opencl_std_100
    {180,IR(33, 3),IR(59504, 14),IR(1, 0)}, // vstorea_halfn in opencl_std_100
    {181,IR(1171, 4),IR(59518, 16),IR(1, 0)}, // vstorea_halfn_r in opencl_std_100
    {182,IR(36, 2),IR(59534, 8),IR(1, 0)}, // shuffle in opencl_std_100
    {183,IR(33, 3),IR(59542, 9),IR(1, 0)}, // shuffle2 in opencl_std_100
    {184,IR(168, 2),IR(59551, 7),IR(1, 0)}, // printf in opencl_std_100
    {185,IR(36, 2),IR(59558, 9),IR(1, 0)}, // prefetch in opencl_std_100
    {186,IR(33, 3),IR(59567, 10),IR(1, 0)}, // bitselect in opencl_std_100
    {187,IR(33, 3),IR(59577, 7),IR(1, 0)}, // select in opencl_std_100
    {201,IR(10, 1),IR(59584, 6),IR(1, 0)}, // u_abs in opencl_std_100
    {202,IR(36, 2),IR(59590, 11),IR(1, 0)}, // u_abs_diff in opencl_std_100
    {203,IR(36, 2),IR(59601, 9),IR(1, 0)}, // u_mul_hi in opencl_std_100
    {204,IR(33, 3),IR(59610, 9),IR(1, 0)}, // u_mad_hi in opencl_std_100
    {1,IR(10, 1),IR(59619, 17),IR(1, 0)}, // CubeFaceIndexAMD in spv_amd_gcn_shader
    {2,IR(10, 1),IR(59636, 17),IR(1, 0)}, // CubeFaceCoordAMD in spv_amd_gcn_shader
    {3,IR(0, 0),IR(59653, 8),IR(1, 0)}, // TimeAMD in spv_amd_gcn_shader
    {1,IR(36, 2),IR(59661, 22),IR(1, 0)}, // SwizzleInvocationsAMD in spv_amd_shader_ballot
    {2,IR(36, 2),IR(59683, 28),IR(1, 0)}, // SwizzleInvocationsMaskedAMD in spv_amd_shader_ballot
    {3,IR(33, 3),IR(59711, 19),IR(1, 0)}, // WriteInvocationAMD in spv_amd_shader_ballot
    {4,IR(10, 1),IR(59730, 9),IR(1, 0)}, // MbcntAMD in spv_amd_shader_ballot
    {1,IR(36, 2),IR(59739, 23),IR(1, 0)}, // InterpolateAtVertexAMD in spv_amd_shader_explicit_vertex_parameter
    {1,IR(33, 3),IR(59762, 9),IR(1, 0)}, // FMin3AMD in spv_amd_shader_trinary_minmax
    {2,IR(33, 3),IR(59771, 9),IR(1, 0)}, // UMin3AMD in spv_amd_shader_trinary_minmax
    {3,IR(33, 3),IR(59780, 9),IR(1, 0)}, // SMin3AMD in spv_amd_shader_trinary_minmax
    {4,IR(33, 3),IR(59789, 9),IR(1, 0)}, // FMax3AMD in spv_amd_shader_trinary_minmax
    {5,IR(33, 3),IR(59798, 9),IR(1, 0)}, // UMax3AMD in spv_amd_shader_trinary_minmax
    {6,IR(33, 3),IR(59807, 9),IR(1, 0)}, // SMax3AMD in spv_amd_shader_trinary_minmax
    {7,IR(33, 3),IR(59816, 9),IR(1, 0)}, // FMid3AMD in spv_amd_shader_trinary_minmax
    {8,IR(33, 3),IR(59825, 9),IR(1, 0)}, // UMid3AMD in spv_amd_shader_trinary_minmax
    {9,IR(33, 3),IR(59834, 9),IR(1, 0)}, // SMid3AMD in spv_amd_shader_trinary_minmax
    {0,IR(33, 3),IR(59843, 7),IR(1, 0)}, // ARGMAX in tosa_001000_1
    {1,IR(528, 7),IR(59850, 11),IR(1, 0)}, // AVG_POOL2D in tosa_001000_1
    {2,IR(779, 10),IR(59861, 7),IR(1, 0)}, // CONV2D in tosa_001000_1
    {3,IR(779, 10),IR(59868, 7),IR(1, 0)}, // CONV3D in tosa_001000_1
    {4,IR(779, 10),IR(59875, 17),IR(1, 0)}, // DEPTHWISE_CONV2D in tosa_001000_1
    {5,IR(296, 4),IR(59892, 6),IR(1, 0)}, // FFT2D in tosa_001000_1
    {6,IR(296, 4),IR(59898, 7),IR(1, 0)}, // MATMUL in tosa_001000_1
    {7,IR(699, 5),IR(59905, 11),IR(1, 0)}, // MAX_POOL2D in tosa_001000_1
    {8,IR(36, 2),IR(59916, 7),IR(1, 0)}, // RFFT2D in tosa_001000_1
    {9,IR(789, 9),IR(59923, 17),IR(1, 0)}, // TRANSPOSE_CONV2D in tosa_001000_1
    {10,IR(296, 4),IR(59940, 6),IR(1, 0)}, // CLAMP in tosa_001000_1
    {11,IR(10, 1),IR(59946, 4),IR(1, 0)}, // ERF in tosa_001000_1
    {12,IR(10, 1),IR(59950, 8),IR(1, 0)}, // SIGMOID in tosa_001000_1
    {13,IR(10, 1),IR(59958, 5),IR(1, 0)}, // TANH in tosa_001000_1
    {14,IR(36, 2),IR(59963, 4),IR(1, 0)}, // ADD in tosa_001000_1
    {15,IR(33, 3),IR(59967, 23),IR(1, 0)}, // ARITHMETIC_RIGHT_SHIFT in tosa_001000_1
    {16,IR(36, 2),IR(59990, 12),IR(1, 0)}, // BITWISE_AND in tosa_001000_1
    {17,IR(36, 2),IR(60002, 11),IR(1, 0)}, // BITWISE_OR in tosa_001000_1
    {18,IR(36, 2),IR(60013, 12),IR(1, 0)}, // BITWISE_XOR in tosa_001000_1
    {19,IR(36, 2),IR(60025, 7),IR(1, 0)}, // INTDIV in tosa_001000_1
    {20,IR(36, 2),IR(60032, 12),IR(1, 0)}, // LOGICAL_AND in tosa_001000_1
    {21,IR(36, 2),IR(60044, 19),IR(1, 0)}, // LOGICAL_LEFT_SHIFT in tosa_001000_1
    {22,IR(36, 2),IR(60063, 20),IR(1, 0)}, // LOGICAL_RIGHT_SHIFT in tosa_001000_1
    {23,IR(36, 2),IR(60083, 11),IR(1, 0)}, // LOGICAL_OR in tosa_001000_1
    {24,IR(36, 2),IR(60094, 12),IR(1, 0)}, // LOGICAL_XOR in tosa_001000_1
    {25,IR(33, 3),IR(60106, 8),IR(1, 0)}, // MAXIMUM in tosa_001000_1
    {26,IR(33, 3),IR(60114, 8),IR(1, 0)}, // MINIMUM in tosa_001000_1
    {27,IR(33, 3),IR(60122, 4),IR(1, 0)}, // MUL in tosa_001000_1
    {28,IR(36, 2),IR(60126, 4),IR(1, 0)}, // POW in tosa_001000_1
    {29,IR(36, 2),IR(60130, 4),IR(1, 0)}, // SUB in tosa_001000_1
    {30,IR(36, 2),IR(60134, 6),IR(1, 0)}, // TABLE in tosa_001000_1
    {31,IR(10, 1),IR(60140, 4),IR(1, 0)}, // ABS in tosa_001000_1
    {32,IR(10, 1),IR(60144, 12),IR(1, 0)}, // BITWISE_NOT in tosa_001000_1
    {33,IR(10, 1),IR(60156, 5),IR(1, 0)}, // CEIL in tosa_001000_1
    {34,IR(10, 1),IR(60161, 4),IR(1, 0)}, // CLZ in tosa_001000_1
    {35,IR(10, 1),IR(60165, 4),IR(1, 0)}, // COS in tosa_001000_1
    {36,IR(10, 1),IR(60169, 4),IR(1, 0)}, // EXP in tosa_001000_1
    {37,IR(10, 1),IR(60173, 6),IR(1, 0)}, // FLOOR in tosa_001000_1
    {38,IR(10, 1),IR(60179, 4),IR(1, 0)}, // LOG in tosa_001000_1
    {39,IR(10, 1),IR(60183, 12),IR(1, 0)}, // LOGICAL_NOT in tosa_001000_1
    {40,IR(33, 3),IR(60195, 7),IR(1, 0)}, // NEGATE in tosa_001000_1
    {41,IR(10, 1),IR(60202, 11),IR(1, 0)}, // RECIPROCAL in tosa_001000_1
    {42,IR(10, 1),IR(60213, 6),IR(1, 0)}, // RSQRT in tosa_001000_1
    {43,IR(10, 1),IR(60219, 4),IR(1, 0)}, // SIN in tosa_001000_1
    {44,IR(33, 3),IR(60223, 7),IR(1, 0)}, // SELECT in tosa_001000_1
    {45,IR(36, 2),IR(60230, 6),IR(1, 0)}, // EQUAL in tosa_001000_1
    {46,IR(36, 2),IR(60236, 8),IR(1, 0)}, // GREATER in tosa_001000_1
    {47,IR(36, 2),IR(60244, 14),IR(1, 0)}, // GREATER_EQUAL in tosa_001000_1
    {48,IR(36, 2),IR(60258, 11),IR(1, 0)}, // REDUCE_ALL in tosa_001000_1
    {49,IR(36, 2),IR(60269, 11),IR(1, 0)}, // REDUCE_ANY in tosa_001000_1
    {50,IR(33, 3),IR(60280, 11),IR(1, 0)}, // REDUCE_MAX in tosa_001000_1
    {51,IR(33, 3),IR(60291, 11),IR(1, 0)}, // REDUCE_MIN in tosa_001000_1
    {52,IR(36, 2),IR(60302, 15),IR(1, 0)}, // REDUCE_PRODUCT in tosa_001000_1
    {53,IR(36, 2),IR(60317, 11),IR(1, 0)}, // REDUCE_SUM in tosa_001000_1
    {54,IR(168, 2),IR(60328, 7),IR(1, 0)}, // CONCAT in tosa_001000_1
    {55,IR(33, 3),IR(60335, 4),IR(1, 0)}, // PAD in tosa_001000_1
    {56,IR(36, 2),IR(60339, 8),IR(1, 0)}, // RESHAPE in tosa_001000_1
    {57,IR(36, 2),IR(60347, 8),IR(1, 0)}, // REVERSE in tosa_001000_1
    {58,IR(33, 3),IR(60355, 6),IR(1, 0)}, // SLICE in tosa_001000_1
    {59,IR(36, 2),IR(60361, 5),IR(1, 0)}, // TILE in tosa_001000_1
    {60,IR(36, 2),IR(60366, 10),IR(1, 0)}, // TRANSPOSE in tosa_001000_1
    {61,IR(36, 2),IR(60376, 7),IR(1, 0)}, // GATHER in tosa_001000_1
    {62,IR(33, 3),IR(60383, 8),IR(1, 0)}, // SCATTER in tosa_001000_1
    {63,IR(699, 5),IR(60391, 7),IR(1, 0)}, // RESIZE in tosa_001000_1
    {64,IR(10, 1),IR(60398, 5),IR(1, 0)}, // CAST in tosa_001000_1
    {65,IR(779, 10),IR(60403, 8),IR(1, 0)}, // RESCALE in tosa_001000_1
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
    {IR(54976, 5), 0}, // CALL in arm_experimental_ml_operations
    {IR(54981, 8), 1}, // MIN_SAD in arm_motion_engine_100
    {IR(54989, 13), 2}, // MIN_SAD_COST in arm_motion_engine_100
    {IR(55002, 8), 3}, // RAW_SAD in arm_motion_engine_100
    {IR(55024, 21), 5}, // DebugCompilationUnit in debuginfo
    {IR(55751, 13), 32}, // DebugDeclare in debuginfo
    {IR(55823, 16), 35}, // DebugExpression in debuginfo
    {IR(55567, 14), 24}, // DebugFunction in debuginfo
    {IR(55542, 25), 23}, // DebugFunctionDeclaration in debuginfo
    {IR(55522, 20), 22}, // DebugGlobalVariable in debuginfo
    {IR(55010, 14), 4}, // DebugInfoNone in debuginfo
    {IR(55654, 15), 29}, // DebugInlinedAt in debuginfo
    {IR(55730, 21), 31}, // DebugInlinedVariable in debuginfo
    {IR(55581, 18), 25}, // DebugLexicalBlock in debuginfo
    {IR(55599, 31), 26}, // DebugLexicalBlockDiscriminator in debuginfo
    {IR(55711, 19), 30}, // DebugLocalVariable in debuginfo
    {IR(55839, 14), 36}, // DebugMacroDef in debuginfo
    {IR(55853, 16), 37}, // DebugMacroUndef in debuginfo
    {IR(55641, 13), 28}, // DebugNoScope in debuginfo
    {IR(55808, 15), 34}, // DebugOperation in debuginfo
    {IR(55630, 11), 27}, // DebugScope in debuginfo
    {IR(55220, 15), 9}, // DebugTypeArray in debuginfo
    {IR(55097, 15), 6}, // DebugTypeBasic in debuginfo
    {IR(55334, 19), 14}, // DebugTypeComposite in debuginfo
    {IR(55282, 14), 13}, // DebugTypeEnum in debuginfo
    {IR(55264, 18), 12}, // DebugTypeFunction in debuginfo
    {IR(55369, 21), 16}, // DebugTypeInheritance in debuginfo
    {IR(55353, 16), 15}, // DebugTypeMember in debuginfo
    {IR(55146, 17), 7}, // DebugTypePointer in debuginfo
    {IR(55390, 21), 17}, // DebugTypePtrToMember in debuginfo
    {IR(55201, 19), 8}, // DebugTypeQualifier in debuginfo
    {IR(55411, 18), 18}, // DebugTypeTemplate in debuginfo
    {IR(55429, 27), 19}, // DebugTypeTemplateParameter in debuginfo
    {IR(55491, 31), 21}, // DebugTypeTemplateParameterPack in debuginfo
    {IR(55456, 35), 20}, // DebugTypeTemplateTemplateParameter in debuginfo
    {IR(55235, 16), 10}, // DebugTypeVector in debuginfo
    {IR(55251, 13), 11}, // DebugTypedef in debuginfo
    {IR(55764, 11), 33}, // DebugValue in debuginfo
    {IR(55963, 5), 54}, // Acos in glsl_std_450
    {IR(55994, 6), 60}, // Acosh in glsl_std_450
    {IR(55958, 5), 53}, // Asin in glsl_std_450
    {IR(55988, 6), 59}, // Asinh in glsl_std_450
    {IR(55968, 5), 55}, // Atan in glsl_std_450
    {IR(56006, 6), 62}, // Atan2 in glsl_std_450
    {IR(56000, 6), 61}, // Atanh in glsl_std_450
    {IR(55919, 5), 46}, // Ceil in glsl_std_450
    {IR(55950, 4), 51}, // Cos in glsl_std_450
    {IR(55978, 5), 57}, // Cosh in glsl_std_450
    {IR(56390, 6), 105}, // Cross in glsl_std_450
    {IR(55938, 8), 49}, // Degrees in glsl_std_450
    {IR(56051, 12), 70}, // Determinant in glsl_std_450
    {IR(56381, 9), 104}, // Distance in glsl_std_450
    {IR(56016, 4), 64}, // Exp in glsl_std_450
    {IR(56024, 5), 66}, // Exp2 in glsl_std_450
    {IR(55891, 5), 41}, // FAbs in glsl_std_450
    {IR(56123, 7), 80}, // FClamp in glsl_std_450
    {IR(56108, 5), 77}, // FMax in glsl_std_450
    {IR(56093, 5), 74}, // FMin in glsl_std_450
    {IR(56144, 5), 83}, // FMix in glsl_std_450
    {IR(55901, 6), 43}, // FSign in glsl_std_450
    {IR(56406, 12), 107}, // FaceForward in glsl_std_450
    {IR(56434, 9), 110}, // FindILsb in glsl_std_450
    {IR(56443, 9), 111}, // FindSMsb in glsl_std_450
    {IR(56452, 9), 112}, // FindUMsb in glsl_std_450
    {IR(55913, 6), 45}, // Floor in glsl_std_450
    {IR(56170, 4), 87}, // Fma in glsl_std_450
    {IR(55924, 6), 47}, // Fract in glsl_std_450
    {IR(56174, 6), 88}, // Frexp in glsl_std_450
    {IR(56180, 12), 89}, // FrexpStruct in glsl_std_450
    {IR(56149, 5), 84}, // IMix in glsl_std_450
    {IR(56461, 22), 113}, // InterpolateAtCentroid in glsl_std_450
    {IR(56503, 20), 115}, // InterpolateAtOffset in glsl_std_450
    {IR(56483, 20), 114}, // InterpolateAtSample in glsl_std_450
    {IR(56039, 12), 69}, // InverseSqrt in glsl_std_450
    {IR(56192, 6), 90}, // Ldexp in glsl_std_450
    {IR(56374, 7), 103}, // Length in glsl_std_450
    {IR(56020, 4), 65}, // Log in glsl_std_450
    {IR(56029, 5), 67}, // Log2 in glsl_std_450
    {IR(56063, 14), 71}, // MatrixInverse in glsl_std_450
    {IR(56077, 5), 72}, // Modf in glsl_std_450
    {IR(56082, 11), 73}, // ModfStruct in glsl_std_450
    {IR(56533, 7), 118}, // NClamp in glsl_std_450
    {IR(56528, 5), 117}, // NMax in glsl_std_450
    {IR(56523, 5), 116}, // NMin in glsl_std_450
    {IR(56396, 10), 106}, // Normalize in glsl_std_450
    {IR(56265, 15), 96}, // PackDouble2x32 in glsl_std_450
    {IR(56252, 13), 95}, // PackHalf2x16 in glsl_std_450
    {IR(56224, 14), 93}, // PackSnorm2x16 in glsl_std_450
    {IR(56198, 13), 91}, // PackSnorm4x8 in glsl_std_450
    {IR(56238, 14), 94}, // PackUnorm2x16 in glsl_std_450
    {IR(56211, 13), 92}, // PackUnorm4x8 in glsl_std_450
    {IR(56012, 4), 63}, // Pow in glsl_std_450
    {IR(55930, 8), 48}, // Radians in glsl_std_450
    {IR(56418, 8), 108}, // Reflect in glsl_std_450
    {IR(56426, 8), 109}, // Refract in glsl_std_450
    {IR(55869, 6), 38}, // Round in glsl_std_450
    {IR(55875, 10), 39}, // RoundEven in glsl_std_450
    {IR(55896, 5), 42}, // SAbs in glsl_std_450
    {IR(56137, 7), 82}, // SClamp in glsl_std_450
    {IR(56118, 5), 79}, // SMax in glsl_std_450
    {IR(56103, 5), 76}, // SMin in glsl_std_450
    {IR(55907, 6), 44}, // SSign in glsl_std_450
    {IR(55946, 4), 50}, // Sin in glsl_std_450
    {IR(55973, 5), 56}, // Sinh in glsl_std_450
    {IR(56159, 11), 86}, // SmoothStep in glsl_std_450
    {IR(56034, 5), 68}, // Sqrt in glsl_std_450
    {IR(56154, 5), 85}, // Step in glsl_std_450
    {IR(55954, 4), 52}, // Tan in glsl_std_450
    {IR(55983, 5), 58}, // Tanh in glsl_std_450
    {IR(55885, 6), 40}, // Trunc in glsl_std_450
    {IR(56130, 7), 81}, // UClamp in glsl_std_450
    {IR(56113, 5), 78}, // UMax in glsl_std_450
    {IR(56098, 5), 75}, // UMin in glsl_std_450
    {IR(56357, 17), 102}, // UnpackDouble2x32 in glsl_std_450
    {IR(56312, 15), 99}, // UnpackHalf2x16 in glsl_std_450
    {IR(56280, 16), 97}, // UnpackSnorm2x16 in glsl_std_450
    {IR(56327, 15), 100}, // UnpackSnorm4x8 in glsl_std_450
    {IR(56296, 16), 98}, // UnpackUnorm2x16 in glsl_std_450
    {IR(56342, 15), 101}, // UnpackUnorm4x8 in glsl_std_450
    {IR(56540, 13), 120}, // ArgumentInfo in nonsemantic_clspvreflection
    {IR(56635, 24), 125}, // ArgumentPodPushConstant in nonsemantic_clspvreflection
    {IR(56591, 25), 123}, // ArgumentPodStorageBuffer in nonsemantic_clspvreflection
    {IR(56616, 19), 124}, // ArgumentPodUniform in nonsemantic_clspvreflection
    {IR(57069, 28), 144}, // ArgumentPointerPushConstant in nonsemantic_clspvreflection
    {IR(57097, 23), 145}, // ArgumentPointerUniform in nonsemantic_clspvreflection
    {IR(56659, 21), 126}, // ArgumentSampledImage in nonsemantic_clspvreflection
    {IR(56701, 16), 128}, // ArgumentSampler in nonsemantic_clspvreflection
    {IR(56553, 22), 121}, // ArgumentStorageBuffer in nonsemantic_clspvreflection
    {IR(56680, 21), 127}, // ArgumentStorageImage in nonsemantic_clspvreflection
    {IR(57357, 27), 152}, // ArgumentStorageTexelBuffer in nonsemantic_clspvreflection
    {IR(56575, 16), 122}, // ArgumentUniform in nonsemantic_clspvreflection
    {IR(57384, 27), 153}, // ArgumentUniformTexelBuffer in nonsemantic_clspvreflection
    {IR(56717, 18), 129}, // ArgumentWorkgroup in nonsemantic_clspvreflection
    {IR(57411, 32), 154}, // ConstantDataPointerPushConstant in nonsemantic_clspvreflection
    {IR(56965, 26), 139}, // ConstantDataStorageBuffer in nonsemantic_clspvreflection
    {IR(56991, 20), 140}, // ConstantDataUniform in nonsemantic_clspvreflection
    {IR(57235, 45), 149}, // ImageArgumentInfoChannelDataTypePushConstant in nonsemantic_clspvreflection
    {IR(57317, 40), 151}, // ImageArgumentInfoChannelDataTypeUniform in nonsemantic_clspvreflection
    {IR(57193, 42), 148}, // ImageArgumentInfoChannelOrderPushConstant in nonsemantic_clspvreflection
    {IR(57280, 37), 150}, // ImageArgumentInfoChannelOrderUniform in nonsemantic_clspvreflection
    {IR(6323, 7), 119}, // Kernel in nonsemantic_clspvreflection
    {IR(10016, 15), 141}, // LiteralSampler in nonsemantic_clspvreflection
    {IR(57552, 34), 159}, // NormalizedSamplerMaskPushConstant in nonsemantic_clspvreflection
    {IR(57520, 32), 158}, // PrintfBufferPointerPushConstant in nonsemantic_clspvreflection
    {IR(57494, 26), 157}, // PrintfBufferStorageBuffer in nonsemantic_clspvreflection
    {IR(57483, 11), 156}, // PrintfInfo in nonsemantic_clspvreflection
    {IR(57443, 40), 155}, // ProgramScopeVariablePointerPushConstant in nonsemantic_clspvreflection
    {IR(57155, 38), 147}, // ProgramScopeVariablePointerRelocation in nonsemantic_clspvreflection
    {IR(57120, 35), 146}, // ProgramScopeVariablesStorageBuffer in nonsemantic_clspvreflection
    {IR(57011, 30), 142}, // PropertyRequiredWorkgroupSize in nonsemantic_clspvreflection
    {IR(56831, 30), 134}, // PushConstantEnqueuedLocalSize in nonsemantic_clspvreflection
    {IR(56806, 25), 133}, // PushConstantGlobalOffset in nonsemantic_clspvreflection
    {IR(56861, 23), 135}, // PushConstantGlobalSize in nonsemantic_clspvreflection
    {IR(56909, 26), 137}, // PushConstantNumWorkgroups in nonsemantic_clspvreflection
    {IR(56935, 30), 138}, // PushConstantRegionGroupOffset in nonsemantic_clspvreflection
    {IR(56884, 25), 136}, // PushConstantRegionOffset in nonsemantic_clspvreflection
    {IR(56761, 25), 131}, // SpecConstantGlobalOffset in nonsemantic_clspvreflection
    {IR(57041, 28), 143}, // SpecConstantSubgroupMaxSize in nonsemantic_clspvreflection
    {IR(56786, 20), 132}, // SpecConstantWorkDim in nonsemantic_clspvreflection
    {IR(56735, 26), 130}, // SpecConstantWorkgroupSize in nonsemantic_clspvreflection
    {IR(57586, 22), 160}, // WorkgroupVariableSize in nonsemantic_clspvreflection
    {IR(57608, 12), 161}, // DebugPrintf in nonsemantic_debugprintf
    {IR(57620, 11), 162}, // DebugGraph in nonsemantic_graph_debuginfo
    {IR(55808, 15), 163}, // DebugOperation in nonsemantic_graph_debuginfo
    {IR(57631, 12), 164}, // DebugTensor in nonsemantic_graph_debuginfo
    {IR(57742, 21), 205}, // DebugBuildIdentifier in nonsemantic_shader_debuginfo
    {IR(55024, 21), 166}, // DebugCompilationUnit in nonsemantic_shader_debuginfo
    {IR(55751, 13), 193}, // DebugDeclare in nonsemantic_shader_debuginfo
    {IR(57780, 16), 207}, // DebugEntryPoint in nonsemantic_shader_debuginfo
    {IR(55823, 16), 196}, // DebugExpression in nonsemantic_shader_debuginfo
    {IR(55567, 14), 185}, // DebugFunction in nonsemantic_shader_debuginfo
    {IR(55542, 25), 184}, // DebugFunctionDeclaration in nonsemantic_shader_debuginfo
    {IR(57675, 24), 201}, // DebugFunctionDefinition in nonsemantic_shader_debuginfo
    {IR(55522, 20), 183}, // DebugGlobalVariable in nonsemantic_shader_debuginfo
    {IR(57643, 20), 199}, // DebugImportedEntity in nonsemantic_shader_debuginfo
    {IR(55010, 14), 165}, // DebugInfoNone in nonsemantic_shader_debuginfo
    {IR(55654, 15), 190}, // DebugInlinedAt in nonsemantic_shader_debuginfo
    {IR(55730, 21), 192}, // DebugInlinedVariable in nonsemantic_shader_debuginfo
    {IR(55581, 18), 186}, // DebugLexicalBlock in nonsemantic_shader_debuginfo
    {IR(55599, 31), 187}, // DebugLexicalBlockDiscriminator in nonsemantic_shader_debuginfo
    {IR(57720, 10), 203}, // DebugLine in nonsemantic_shader_debuginfo
    {IR(55711, 19), 191}, // DebugLocalVariable in nonsemantic_shader_debuginfo
    {IR(55839, 14), 197}, // DebugMacroDef in nonsemantic_shader_debuginfo
    {IR(55853, 16), 198}, // DebugMacroUndef in nonsemantic_shader_debuginfo
    {IR(57730, 12), 204}, // DebugNoLine in nonsemantic_shader_debuginfo
    {IR(55641, 13), 189}, // DebugNoScope in nonsemantic_shader_debuginfo
    {IR(55808, 15), 195}, // DebugOperation in nonsemantic_shader_debuginfo
    {IR(55630, 11), 188}, // DebugScope in nonsemantic_shader_debuginfo
    {IR(57663, 12), 200}, // DebugSource in nonsemantic_shader_debuginfo
    {IR(57699, 21), 202}, // DebugSourceContinued in nonsemantic_shader_debuginfo
    {IR(57763, 17), 206}, // DebugStoragePath in nonsemantic_shader_debuginfo
    {IR(55220, 15), 170}, // DebugTypeArray in nonsemantic_shader_debuginfo
    {IR(55097, 15), 167}, // DebugTypeBasic in nonsemantic_shader_debuginfo
    {IR(55334, 19), 175}, // DebugTypeComposite in nonsemantic_shader_debuginfo
    {IR(57833, 30), 210}, // DebugTypeCooperativeMatrixKHR in nonsemantic_shader_debuginfo
    {IR(55282, 14), 174}, // DebugTypeEnum in nonsemantic_shader_debuginfo
    {IR(55264, 18), 173}, // DebugTypeFunction in nonsemantic_shader_debuginfo
    {IR(55369, 21), 177}, // DebugTypeInheritance in nonsemantic_shader_debuginfo
    {IR(57796, 16), 208}, // DebugTypeMatrix in nonsemantic_shader_debuginfo
    {IR(55353, 16), 176}, // DebugTypeMember in nonsemantic_shader_debuginfo
    {IR(55146, 17), 168}, // DebugTypePointer in nonsemantic_shader_debuginfo
    {IR(55390, 21), 178}, // DebugTypePtrToMember in nonsemantic_shader_debuginfo
    {IR(55201, 19), 169}, // DebugTypeQualifier in nonsemantic_shader_debuginfo
    {IR(55411, 18), 179}, // DebugTypeTemplate in nonsemantic_shader_debuginfo
    {IR(55429, 27), 180}, // DebugTypeTemplateParameter in nonsemantic_shader_debuginfo
    {IR(55491, 31), 182}, // DebugTypeTemplateParameterPack in nonsemantic_shader_debuginfo
    {IR(55456, 35), 181}, // DebugTypeTemplateTemplateParameter in nonsemantic_shader_debuginfo
    {IR(55235, 16), 171}, // DebugTypeVector in nonsemantic_shader_debuginfo
    {IR(57812, 21), 209}, // DebugTypeVectorIdEXT in nonsemantic_shader_debuginfo
    {IR(55251, 13), 172}, // DebugTypedef in nonsemantic_shader_debuginfo
    {IR(55764, 11), 194}, // DebugValue in nonsemantic_shader_debuginfo
    {IR(57863, 14), 211}, // Configuration in nonsemantic_vkspreflection
    {IR(57939, 20), 216}, // DescriptorSetBuffer in nonsemantic_vkspreflection
    {IR(57959, 19), 217}, // DescriptorSetImage in nonsemantic_vkspreflection
    {IR(57978, 21), 218}, // DescriptorSetSampler in nonsemantic_vkspreflection
    {IR(57902, 14), 214}, // PushConstants in nonsemantic_vkspreflection
    {IR(57916, 23), 215}, // SpecializationMapEntry in nonsemantic_vkspreflection
    {IR(57877, 13), 212}, // StartCounter in nonsemantic_vkspreflection
    {IR(57890, 12), 213}, // StopCounter in nonsemantic_vkspreflection
    {IR(55024, 21), 220}, // DebugCompilationUnit in opencl_debuginfo_100
    {IR(55751, 13), 247}, // DebugDeclare in opencl_debuginfo_100
    {IR(55823, 16), 250}, // DebugExpression in opencl_debuginfo_100
    {IR(55567, 14), 239}, // DebugFunction in opencl_debuginfo_100
    {IR(55542, 25), 238}, // DebugFunctionDeclaration in opencl_debuginfo_100
    {IR(55522, 20), 237}, // DebugGlobalVariable in opencl_debuginfo_100
    {IR(57643, 20), 253}, // DebugImportedEntity in opencl_debuginfo_100
    {IR(55010, 14), 219}, // DebugInfoNone in opencl_debuginfo_100
    {IR(55654, 15), 244}, // DebugInlinedAt in opencl_debuginfo_100
    {IR(55730, 21), 246}, // DebugInlinedVariable in opencl_debuginfo_100
    {IR(55581, 18), 240}, // DebugLexicalBlock in opencl_debuginfo_100
    {IR(55599, 31), 241}, // DebugLexicalBlockDiscriminator in opencl_debuginfo_100
    {IR(55711, 19), 245}, // DebugLocalVariable in opencl_debuginfo_100
    {IR(55839, 14), 251}, // DebugMacroDef in opencl_debuginfo_100
    {IR(55853, 16), 252}, // DebugMacroUndef in opencl_debuginfo_100
    {IR(58299, 17), 255}, // DebugModuleINTEL in opencl_debuginfo_100
    {IR(55641, 13), 243}, // DebugNoScope in opencl_debuginfo_100
    {IR(55808, 15), 249}, // DebugOperation in opencl_debuginfo_100
    {IR(55630, 11), 242}, // DebugScope in opencl_debuginfo_100
    {IR(57663, 12), 254}, // DebugSource in opencl_debuginfo_100
    {IR(55220, 15), 224}, // DebugTypeArray in opencl_debuginfo_100
    {IR(55097, 15), 221}, // DebugTypeBasic in opencl_debuginfo_100
    {IR(55334, 19), 229}, // DebugTypeComposite in opencl_debuginfo_100
    {IR(55282, 14), 228}, // DebugTypeEnum in opencl_debuginfo_100
    {IR(55264, 18), 227}, // DebugTypeFunction in opencl_debuginfo_100
    {IR(55369, 21), 231}, // DebugTypeInheritance in opencl_debuginfo_100
    {IR(55353, 16), 230}, // DebugTypeMember in opencl_debuginfo_100
    {IR(55146, 17), 222}, // DebugTypePointer in opencl_debuginfo_100
    {IR(55390, 21), 232}, // DebugTypePtrToMember in opencl_debuginfo_100
    {IR(55201, 19), 223}, // DebugTypeQualifier in opencl_debuginfo_100
    {IR(55411, 18), 233}, // DebugTypeTemplate in opencl_debuginfo_100
    {IR(55429, 27), 234}, // DebugTypeTemplateParameter in opencl_debuginfo_100
    {IR(55491, 31), 236}, // DebugTypeTemplateParameterPack in opencl_debuginfo_100
    {IR(55456, 35), 235}, // DebugTypeTemplateTemplateParameter in opencl_debuginfo_100
    {IR(55235, 16), 225}, // DebugTypeVector in opencl_debuginfo_100
    {IR(55251, 13), 226}, // DebugTypedef in opencl_debuginfo_100
    {IR(55764, 11), 248}, // DebugValue in opencl_debuginfo_100
    {IR(58316, 5), 256}, // acos in opencl_std_100
    {IR(58321, 6), 257}, // acosh in opencl_std_100
    {IR(58327, 7), 258}, // acospi in opencl_std_100
    {IR(58334, 5), 259}, // asin in opencl_std_100
    {IR(58339, 6), 260}, // asinh in opencl_std_100
    {IR(58345, 7), 261}, // asinpi in opencl_std_100
    {IR(58352, 5), 262}, // atan in opencl_std_100
    {IR(58357, 6), 263}, // atan2 in opencl_std_100
    {IR(58376, 8), 266}, // atan2pi in opencl_std_100
    {IR(58363, 6), 264}, // atanh in opencl_std_100
    {IR(58369, 7), 265}, // atanpi in opencl_std_100
    {IR(59567, 10), 412}, // bitselect in opencl_std_100
    {IR(58384, 5), 267}, // cbrt in opencl_std_100
    {IR(58389, 5), 268}, // ceil in opencl_std_100
    {IR(59239, 4), 377}, // clz in opencl_std_100
    {IR(58394, 9), 269}, // copysign in opencl_std_100
    {IR(58403, 4), 270}, // cos in opencl_std_100
    {IR(58407, 5), 271}, // cosh in opencl_std_100
    {IR(58412, 6), 272}, // cospi in opencl_std_100
    {IR(59083, 6), 360}, // cross in opencl_std_100
    {IR(59243, 4), 378}, // ctz in opencl_std_100
    {IR(59018, 8), 352}, // degrees in opencl_std_100
    {IR(59089, 9), 361}, // distance in opencl_std_100
    {IR(58423, 4), 274}, // erf in opencl_std_100
    {IR(58418, 5), 273}, // erfc in opencl_std_100
    {IR(58427, 4), 275}, // exp in opencl_std_100
    {IR(58436, 6), 277}, // exp10 in opencl_std_100
    {IR(58431, 5), 276}, // exp2 in opencl_std_100
    {IR(58442, 6), 278}, // expm1 in opencl_std_100
    {IR(58448, 5), 279}, // fabs in opencl_std_100
    {IR(59115, 14), 364}, // fast_distance in opencl_std_100
    {IR(59129, 12), 365}, // fast_length in opencl_std_100
    {IR(59141, 15), 366}, // fast_normalize in opencl_std_100
    {IR(59011, 7), 351}, // fclamp in opencl_std_100
    {IR(58453, 5), 280}, // fdim in opencl_std_100
    {IR(58458, 6), 281}, // floor in opencl_std_100
    {IR(58464, 4), 282}, // fma in opencl_std_100
    {IR(58468, 5), 283}, // fmax in opencl_std_100
    {IR(59026, 12), 353}, // fmax_common in opencl_std_100
    {IR(58473, 5), 284}, // fmin in opencl_std_100
    {IR(59038, 12), 354}, // fmin_common in opencl_std_100
    {IR(58478, 5), 285}, // fmod in opencl_std_100
    {IR(58483, 6), 286}, // fract in opencl_std_100
    {IR(58489, 6), 287}, // frexp in opencl_std_100
    {IR(58701, 9), 323}, // half_cos in opencl_std_100
    {IR(58710, 12), 324}, // half_divide in opencl_std_100
    {IR(58722, 9), 325}, // half_exp in opencl_std_100
    {IR(58741, 11), 327}, // half_exp10 in opencl_std_100
    {IR(58731, 10), 326}, // half_exp2 in opencl_std_100
    {IR(58752, 9), 328}, // half_log in opencl_std_100
    {IR(58771, 11), 330}, // half_log10 in opencl_std_100
    {IR(58761, 10), 329}, // half_log2 in opencl_std_100
    {IR(58782, 10), 331}, // half_powr in opencl_std_100
    {IR(58792, 11), 332}, // half_recip in opencl_std_100
    {IR(58803, 11), 333}, // half_rsqrt in opencl_std_100
    {IR(58814, 9), 334}, // half_sin in opencl_std_100
    {IR(58823, 10), 335}, // half_sqrt in opencl_std_100
    {IR(58833, 9), 336}, // half_tan in opencl_std_100
    {IR(58495, 6), 288}, // hypot in opencl_std_100
    {IR(58501, 6), 289}, // ilogb in opencl_std_100
    {IR(58507, 6), 290}, // ldexp in opencl_std_100
    {IR(59098, 7), 362}, // length in opencl_std_100
    {IR(58513, 7), 291}, // lgamma in opencl_std_100
    {IR(58520, 9), 292}, // lgamma_r in opencl_std_100
    {IR(58529, 4), 293}, // log in opencl_std_100
    {IR(58538, 6), 295}, // log10 in opencl_std_100
    {IR(58544, 6), 296}, // log1p in opencl_std_100
    {IR(58533, 5), 294}, // log2 in opencl_std_100
    {IR(58550, 5), 297}, // logb in opencl_std_100
    {IR(58555, 4), 298}, // mad in opencl_std_100
    {IR(58559, 7), 299}, // maxmag in opencl_std_100
    {IR(58566, 7), 300}, // minmag in opencl_std_100
    {IR(59050, 4), 355}, // mix in opencl_std_100
    {IR(58573, 5), 301}, // modf in opencl_std_100
    {IR(58578, 4), 302}, // nan in opencl_std_100
    {IR(58842, 11), 337}, // native_cos in opencl_std_100
    {IR(58853, 14), 338}, // native_divide in opencl_std_100
    {IR(58867, 11), 339}, // native_exp in opencl_std_100
    {IR(58890, 13), 341}, // native_exp10 in opencl_std_100
    {IR(58878, 12), 340}, // native_exp2 in opencl_std_100
    {IR(58903, 11), 342}, // native_log in opencl_std_100
    {IR(58926, 13), 344}, // native_log10 in opencl_std_100
    {IR(58914, 12), 343}, // native_log2 in opencl_std_100
    {IR(58939, 12), 345}, // native_powr in opencl_std_100
    {IR(58951, 13), 346}, // native_recip in opencl_std_100
    {IR(58964, 13), 347}, // native_rsqrt in opencl_std_100
    {IR(58977, 11), 348}, // native_sin in opencl_std_100
    {IR(58988, 12), 349}, // native_sqrt in opencl_std_100
    {IR(59000, 11), 350}, // native_tan in opencl_std_100
    {IR(58582, 10), 303}, // nextafter in opencl_std_100
    {IR(59105, 10), 363}, // normalize in opencl_std_100
    {IR(59358, 9), 392}, // popcount in opencl_std_100
    {IR(58592, 4), 304}, // pow in opencl_std_100
    {IR(58596, 5), 305}, // pown in opencl_std_100
    {IR(58601, 5), 306}, // powr in opencl_std_100
    {IR(59558, 9), 411}, // prefetch in opencl_std_100
    {IR(59551, 7), 410}, // printf in opencl_std_100
    {IR(59054, 8), 356}, // radians in opencl_std_100
    {IR(58606, 10), 307}, // remainder in opencl_std_100
    {IR(58616, 7), 308}, // remquo in opencl_std_100
    {IR(58623, 5), 309}, // rint in opencl_std_100
    {IR(58628, 6), 310}, // rootn in opencl_std_100
    {IR(59309, 7), 387}, // rotate in opencl_std_100
    {IR(58634, 6), 311}, // round in opencl_std_100
    {IR(58640, 6), 312}, // rsqrt in opencl_std_100
    {IR(59156, 6), 367}, // s_abs in opencl_std_100
    {IR(59162, 11), 368}, // s_abs_diff in opencl_std_100
    {IR(59173, 10), 369}, // s_add_sat in opencl_std_100
    {IR(59223, 8), 375}, // s_clamp in opencl_std_100
    {IR(59193, 7), 371}, // s_hadd in opencl_std_100
    {IR(59367, 8), 393}, // s_mad24 in opencl_std_100
    {IR(59247, 9), 379}, // s_mad_hi in opencl_std_100
    {IR(59266, 10), 381}, // s_mad_sat in opencl_std_100
    {IR(59276, 6), 382}, // s_max in opencl_std_100
    {IR(59288, 6), 384}, // s_min in opencl_std_100
    {IR(59383, 8), 395}, // s_mul24 in opencl_std_100
    {IR(59300, 9), 386}, // s_mul_hi in opencl_std_100
    {IR(59207, 8), 373}, // s_rhadd in opencl_std_100
    {IR(59316, 10), 388}, // s_sub_sat in opencl_std_100
    {IR(59347, 11), 391}, // s_upsample in opencl_std_100
    {IR(59577, 7), 413}, // select in opencl_std_100
    {IR(59534, 8), 408}, // shuffle in opencl_std_100
    {IR(59542, 9), 409}, // shuffle2 in opencl_std_100
    {IR(59078, 5), 359}, // sign in opencl_std_100
    {IR(58646, 4), 313}, // sin in opencl_std_100
    {IR(58650, 7), 314}, // sincos in opencl_std_100
    {IR(58657, 5), 315}, // sinh in opencl_std_100
    {IR(58662, 6), 316}, // sinpi in opencl_std_100
    {IR(59067, 11), 358}, // smoothstep in opencl_std_100
    {IR(58668, 5), 317}, // sqrt in opencl_std_100
    {IR(59062, 5), 357}, // step in opencl_std_100
    {IR(58673, 4), 318}, // tan in opencl_std_100
    {IR(58677, 5), 319}, // tanh in opencl_std_100
    {IR(58682, 6), 320}, // tanpi in opencl_std_100
    {IR(58688, 7), 321}, // tgamma in opencl_std_100
    {IR(58695, 6), 322}, // trunc in opencl_std_100
    {IR(59584, 6), 414}, // u_abs in opencl_std_100
    {IR(59590, 11), 415}, // u_abs_diff in opencl_std_100
    {IR(59183, 10), 370}, // u_add_sat in opencl_std_100
    {IR(59231, 8), 376}, // u_clamp in opencl_std_100
    {IR(59200, 7), 372}, // u_hadd in opencl_std_100
    {IR(59375, 8), 394}, // u_mad24 in opencl_std_100
    {IR(59610, 9), 417}, // u_mad_hi in opencl_std_100
    {IR(59256, 10), 380}, // u_mad_sat in opencl_std_100
    {IR(59282, 6), 383}, // u_max in opencl_std_100
    {IR(59294, 6), 385}, // u_min in opencl_std_100
    {IR(59391, 8), 396}, // u_mul24 in opencl_std_100
    {IR(59601, 9), 416}, // u_mul_hi in opencl_std_100
    {IR(59215, 8), 374}, // u_rhadd in opencl_std_100
    {IR(59326, 10), 389}, // u_sub_sat in opencl_std_100
    {IR(59336, 11), 390}, // u_upsample in opencl_std_100
    {IR(59414, 11), 399}, // vload_half in opencl_std_100
    {IR(59425, 12), 400}, // vload_halfn in opencl_std_100
    {IR(59491, 13), 405}, // vloada_halfn in opencl_std_100
    {IR(59399, 7), 397}, // vloadn in opencl_std_100
    {IR(59437, 12), 401}, // vstore_half in opencl_std_100
    {IR(59449, 14), 402}, // vstore_half_r in opencl_std_100
    {IR(59463, 13), 403}, // vstore_halfn in opencl_std_100
    {IR(59476, 15), 404}, // vstore_halfn_r in opencl_std_100
    {IR(59504, 14), 406}, // vstorea_halfn in opencl_std_100
    {IR(59518, 16), 407}, // vstorea_halfn_r in opencl_std_100
    {IR(59406, 8), 398}, // vstoren in opencl_std_100
    {IR(59636, 17), 419}, // CubeFaceCoordAMD in spv_amd_gcn_shader
    {IR(59619, 17), 418}, // CubeFaceIndexAMD in spv_amd_gcn_shader
    {IR(59653, 8), 420}, // TimeAMD in spv_amd_gcn_shader
    {IR(59730, 9), 424}, // MbcntAMD in spv_amd_shader_ballot
    {IR(59661, 22), 421}, // SwizzleInvocationsAMD in spv_amd_shader_ballot
    {IR(59683, 28), 422}, // SwizzleInvocationsMaskedAMD in spv_amd_shader_ballot
    {IR(59711, 19), 423}, // WriteInvocationAMD in spv_amd_shader_ballot
    {IR(59739, 23), 425}, // InterpolateAtVertexAMD in spv_amd_shader_explicit_vertex_parameter
    {IR(59789, 9), 429}, // FMax3AMD in spv_amd_shader_trinary_minmax
    {IR(59816, 9), 432}, // FMid3AMD in spv_amd_shader_trinary_minmax
    {IR(59762, 9), 426}, // FMin3AMD in spv_amd_shader_trinary_minmax
    {IR(59807, 9), 431}, // SMax3AMD in spv_amd_shader_trinary_minmax
    {IR(59834, 9), 434}, // SMid3AMD in spv_amd_shader_trinary_minmax
    {IR(59780, 9), 428}, // SMin3AMD in spv_amd_shader_trinary_minmax
    {IR(59798, 9), 430}, // UMax3AMD in spv_amd_shader_trinary_minmax
    {IR(59825, 9), 433}, // UMid3AMD in spv_amd_shader_trinary_minmax
    {IR(59771, 9), 427}, // UMin3AMD in spv_amd_shader_trinary_minmax
    {IR(60140, 4), 466}, // ABS in tosa_001000_1
    {IR(59963, 4), 449}, // ADD in tosa_001000_1
    {IR(59843, 7), 435}, // ARGMAX in tosa_001000_1
    {IR(59967, 23), 450}, // ARITHMETIC_RIGHT_SHIFT in tosa_001000_1
    {IR(59850, 11), 436}, // AVG_POOL2D in tosa_001000_1
    {IR(59990, 12), 451}, // BITWISE_AND in tosa_001000_1
    {IR(60144, 12), 467}, // BITWISE_NOT in tosa_001000_1
    {IR(60002, 11), 452}, // BITWISE_OR in tosa_001000_1
    {IR(60013, 12), 453}, // BITWISE_XOR in tosa_001000_1
    {IR(60398, 5), 499}, // CAST in tosa_001000_1
    {IR(60156, 5), 468}, // CEIL in tosa_001000_1
    {IR(59940, 6), 445}, // CLAMP in tosa_001000_1
    {IR(60161, 4), 469}, // CLZ in tosa_001000_1
    {IR(60328, 7), 489}, // CONCAT in tosa_001000_1
    {IR(59861, 7), 437}, // CONV2D in tosa_001000_1
    {IR(59868, 7), 438}, // CONV3D in tosa_001000_1
    {IR(60165, 4), 470}, // COS in tosa_001000_1
    {IR(59875, 17), 439}, // DEPTHWISE_CONV2D in tosa_001000_1
    {IR(60230, 6), 480}, // EQUAL in tosa_001000_1
    {IR(59946, 4), 446}, // ERF in tosa_001000_1
    {IR(60169, 4), 471}, // EXP in tosa_001000_1
    {IR(59892, 6), 440}, // FFT2D in tosa_001000_1
    {IR(60173, 6), 472}, // FLOOR in tosa_001000_1
    {IR(60376, 7), 496}, // GATHER in tosa_001000_1
    {IR(60236, 8), 481}, // GREATER in tosa_001000_1
    {IR(60244, 14), 482}, // GREATER_EQUAL in tosa_001000_1
    {IR(60025, 7), 454}, // INTDIV in tosa_001000_1
    {IR(60179, 4), 473}, // LOG in tosa_001000_1
    {IR(60032, 12), 455}, // LOGICAL_AND in tosa_001000_1
    {IR(60044, 19), 456}, // LOGICAL_LEFT_SHIFT in tosa_001000_1
    {IR(60183, 12), 474}, // LOGICAL_NOT in tosa_001000_1
    {IR(60083, 11), 458}, // LOGICAL_OR in tosa_001000_1
    {IR(60063, 20), 457}, // LOGICAL_RIGHT_SHIFT in tosa_001000_1
    {IR(60094, 12), 459}, // LOGICAL_XOR in tosa_001000_1
    {IR(59898, 7), 441}, // MATMUL in tosa_001000_1
    {IR(60106, 8), 460}, // MAXIMUM in tosa_001000_1
    {IR(59905, 11), 442}, // MAX_POOL2D in tosa_001000_1
    {IR(60114, 8), 461}, // MINIMUM in tosa_001000_1
    {IR(60122, 4), 462}, // MUL in tosa_001000_1
    {IR(60195, 7), 475}, // NEGATE in tosa_001000_1
    {IR(60335, 4), 490}, // PAD in tosa_001000_1
    {IR(60126, 4), 463}, // POW in tosa_001000_1
    {IR(60202, 11), 476}, // RECIPROCAL in tosa_001000_1
    {IR(60258, 11), 483}, // REDUCE_ALL in tosa_001000_1
    {IR(60269, 11), 484}, // REDUCE_ANY in tosa_001000_1
    {IR(60280, 11), 485}, // REDUCE_MAX in tosa_001000_1
    {IR(60291, 11), 486}, // REDUCE_MIN in tosa_001000_1
    {IR(60302, 15), 487}, // REDUCE_PRODUCT in tosa_001000_1
    {IR(60317, 11), 488}, // REDUCE_SUM in tosa_001000_1
    {IR(60403, 8), 500}, // RESCALE in tosa_001000_1
    {IR(60339, 8), 491}, // RESHAPE in tosa_001000_1
    {IR(60391, 7), 498}, // RESIZE in tosa_001000_1
    {IR(60347, 8), 492}, // REVERSE in tosa_001000_1
    {IR(59916, 7), 443}, // RFFT2D in tosa_001000_1
    {IR(60213, 6), 477}, // RSQRT in tosa_001000_1
    {IR(60383, 8), 497}, // SCATTER in tosa_001000_1
    {IR(60223, 7), 479}, // SELECT in tosa_001000_1
    {IR(59950, 8), 447}, // SIGMOID in tosa_001000_1
    {IR(60219, 4), 478}, // SIN in tosa_001000_1
    {IR(60355, 6), 493}, // SLICE in tosa_001000_1
    {IR(60130, 4), 464}, // SUB in tosa_001000_1
    {IR(60134, 6), 465}, // TABLE in tosa_001000_1
    {IR(59958, 5), 448}, // TANH in tosa_001000_1
    {IR(60361, 5), 494}, // TILE in tosa_001000_1
    {IR(60366, 10), 495}, // TRANSPOSE in tosa_001000_1
    {IR(59923, 17), 444}, // TRANSPOSE_CONV2D in tosa_001000_1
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
  "SPV_EXT_cooperative_vector\0" // IR(1265, 27)
  "SPV_EXT_demote_to_helper_invocation\0" // IR(1292, 36)
  "SPV_EXT_descriptor_heap\0" // IR(1328, 24)
  "SPV_EXT_descriptor_indexing\0" // IR(1352, 28)
  "SPV_EXT_float8\0" // IR(1380, 15)
  "SPV_EXT_fragment_fully_covered\0" // IR(1395, 31)
  "SPV_EXT_fragment_invocation_density\0" // IR(1426, 36)
  "SPV_EXT_fragment_shader_interlock\0" // IR(1462, 34)
  "SPV_EXT_long_vector\0" // IR(1496, 20)
  "SPV_EXT_mesh_shader\0" // IR(1516, 20)
  "SPV_EXT_ocp_microscaling_types\0" // IR(1536, 31)
  "SPV_EXT_opacity_micromap\0" // IR(1567, 25)
  "SPV_EXT_optnone\0" // IR(1592, 16)
  "SPV_EXT_physical_storage_buffer\0" // IR(1608, 32)
  "SPV_EXT_relaxed_printf_string_address_space\0" // IR(1640, 44)
  "SPV_EXT_replicated_composites\0" // IR(1684, 30)
  "SPV_EXT_shader_64bit_indexing\0" // IR(1714, 30)
  "SPV_EXT_shader_atomic_float16_add\0" // IR(1744, 34)
  "SPV_EXT_shader_atomic_float_add\0" // IR(1778, 32)
  "SPV_EXT_shader_atomic_float_min_max\0" // IR(1810, 36)
  "SPV_EXT_shader_early_and_late_fragment_tests\0" // IR(1846, 45)
  "SPV_EXT_shader_image_int64\0" // IR(1891, 27)
  "SPV_EXT_shader_invocation_reorder\0" // IR(1918, 34)
  "SPV_EXT_shader_stencil_export\0" // IR(1952, 30)
  "SPV_EXT_shader_subgroup_partitioned\0" // IR(1982, 36)
  "SPV_EXT_shader_tile_image\0" // IR(2018, 26)
  "SPV_EXT_shader_viewport_index_layer\0" // IR(2044, 36)
  "SPV_EXT_split_barrier\0" // IR(2080, 22)
  "SPV_GOOGLE_decorate_string\0" // IR(2102, 27)
  "SPV_GOOGLE_hlsl_functionality1\0" // IR(2129, 31)
  "SPV_GOOGLE_user_type\0" // IR(2160, 21)
  "SPV_INTEL_16bit_atomics\0" // IR(2181, 24)
  "SPV_INTEL_2d_block_io\0" // IR(2205, 22)
  "SPV_INTEL_arbitrary_precision_fixed_point\0" // IR(2227, 42)
  "SPV_INTEL_arbitrary_precision_floating_point\0" // IR(2269, 45)
  "SPV_INTEL_arbitrary_precision_integers\0" // IR(2314, 39)
  "SPV_INTEL_bfloat16_conversion\0" // IR(2353, 30)
  "SPV_INTEL_bindless_images\0" // IR(2383, 26)
  "SPV_INTEL_blocking_pipes\0" // IR(2409, 25)
  "SPV_INTEL_cache_controls\0" // IR(2434, 25)
  "SPV_INTEL_debug_module\0" // IR(2459, 23)
  "SPV_INTEL_device_barrier\0" // IR(2482, 25)
  "SPV_INTEL_device_side_avc_motion_estimation\0" // IR(2507, 44)
  "SPV_INTEL_float_controls2\0" // IR(2551, 26)
  "SPV_INTEL_fp_conversions\0" // IR(2577, 25)
  "SPV_INTEL_fp_fast_math_mode\0" // IR(2602, 28)
  "SPV_INTEL_fp_max_error\0" // IR(2630, 23)
  "SPV_INTEL_fpga_argument_interfaces\0" // IR(2653, 35)
  "SPV_INTEL_fpga_buffer_location\0" // IR(2688, 31)
  "SPV_INTEL_fpga_cluster_attributes\0" // IR(2719, 34)
  "SPV_INTEL_fpga_dsp_control\0" // IR(2753, 27)
  "SPV_INTEL_fpga_invocation_pipelining_attributes\0" // IR(2780, 48)
  "SPV_INTEL_fpga_latency_control\0" // IR(2828, 31)
  "SPV_INTEL_fpga_loop_controls\0" // IR(2859, 29)
  "SPV_INTEL_fpga_memory_accesses\0" // IR(2888, 31)
  "SPV_INTEL_fpga_memory_attributes\0" // IR(2919, 33)
  "SPV_INTEL_fpga_reg\0" // IR(2952, 19)
  "SPV_INTEL_function_pointers\0" // IR(2971, 28)
  "SPV_INTEL_function_variants\0" // IR(2999, 28)
  "SPV_INTEL_global_variable_fpga_decorations\0" // IR(3027, 43)
  "SPV_INTEL_global_variable_host_access\0" // IR(3070, 38)
  "SPV_INTEL_inline_assembly\0" // IR(3108, 26)
  "SPV_INTEL_int4\0" // IR(3134, 15)
  "SPV_INTEL_io_pipes\0" // IR(3149, 19)
  "SPV_INTEL_kernel_attributes\0" // IR(3168, 28)
  "SPV_INTEL_long_composites\0" // IR(3196, 26)
  "SPV_INTEL_loop_fuse\0" // IR(3222, 20)
  "SPV_INTEL_masked_gather_scatter\0" // IR(3242, 32)
  "SPV_INTEL_maximum_registers\0" // IR(3274, 28)
  "SPV_INTEL_media_block_io\0" // IR(3302, 25)
  "SPV_INTEL_memory_access_aliasing\0" // IR(3327, 33)
  "SPV_INTEL_optnone\0" // IR(3360, 18)
  "SPV_INTEL_pause\0" // IR(3378, 16)
  "SPV_INTEL_predicated_io\0" // IR(3394, 24)
  "SPV_INTEL_rounded_divide_sqrt\0" // IR(3418, 30)
  "SPV_INTEL_runtime_aligned\0" // IR(3448, 26)
  "SPV_INTEL_shader_integer_functions2\0" // IR(3474, 36)
  "SPV_INTEL_split_barrier\0" // IR(3510, 24)
  "SPV_INTEL_subgroup_bitcast_shuffle\0" // IR(3534, 35)
  "SPV_INTEL_subgroup_buffer_prefetch\0" // IR(3569, 35)
  "SPV_INTEL_subgroup_matrix_multiply_accumulate\0" // IR(3604, 46)
  "SPV_INTEL_subgroup_matrix_multiply_accumulate_float4\0" // IR(3650, 53)
  "SPV_INTEL_subgroup_matrix_multiply_accumulate_float8\0" // IR(3703, 53)
  "SPV_INTEL_subgroups\0" // IR(3756, 20)
  "SPV_INTEL_task_sequence\0" // IR(3776, 24)
  "SPV_INTEL_tensor_float32_conversion\0" // IR(3800, 36)
  "SPV_INTEL_ternary_bitwise_function\0" // IR(3836, 35)
  "SPV_INTEL_unstructured_loop_controls\0" // IR(3871, 37)
  "SPV_INTEL_usm_storage_classes\0" // IR(3908, 30)
  "SPV_INTEL_variable_length_array\0" // IR(3938, 32)
  "SPV_INTEL_vector_compute\0" // IR(3970, 25)
  "SPV_KHR_16bit_storage\0" // IR(3995, 22)
  "SPV_KHR_8bit_storage\0" // IR(4017, 21)
  "SPV_KHR_abort\0" // IR(4038, 14)
  "SPV_KHR_bfloat16\0" // IR(4052, 17)
  "SPV_KHR_bit_instructions\0" // IR(4069, 25)
  "SPV_KHR_compute_shader_derivatives\0" // IR(4094, 35)
  "SPV_KHR_constant_data\0" // IR(4129, 22)
  "SPV_KHR_cooperative_matrix\0" // IR(4151, 27)
  "SPV_KHR_device_group\0" // IR(4178, 21)
  "SPV_KHR_expect_assume\0" // IR(4199, 22)
  "SPV_KHR_float_controls\0" // IR(4221, 23)
  "SPV_KHR_float_controls2\0" // IR(4244, 24)
  "SPV_KHR_fma\0" // IR(4268, 12)
  "SPV_KHR_fragment_shader_barycentric\0" // IR(4280, 36)
  "SPV_KHR_fragment_shading_rate\0" // IR(4316, 30)
  "SPV_KHR_integer_dot_product\0" // IR(4346, 28)
  "SPV_KHR_linkonce_odr\0" // IR(4374, 21)
  "SPV_KHR_maximal_reconvergence\0" // IR(4395, 30)
  "SPV_KHR_multiview\0" // IR(4425, 18)
  "SPV_KHR_no_integer_wrap_decoration\0" // IR(4443, 35)
  "SPV_KHR_non_semantic_info\0" // IR(4478, 26)
  "SPV_KHR_opacity_micromap\0" // IR(4504, 25)
  "SPV_KHR_physical_storage_buffer\0" // IR(4529, 32)
  "SPV_KHR_poison_freeze\0" // IR(4561, 22)
  "SPV_KHR_post_depth_coverage\0" // IR(4583, 28)
  "SPV_KHR_quad_control\0" // IR(4611, 21)
  "SPV_KHR_ray_cull_mask\0" // IR(4632, 22)
  "SPV_KHR_ray_query\0" // IR(4654, 18)
  "SPV_KHR_ray_tracing\0" // IR(4672, 20)
  "SPV_KHR_ray_tracing_position_fetch\0" // IR(4692, 35)
  "SPV_KHR_relaxed_extended_instruction\0" // IR(4727, 37)
  "SPV_KHR_shader_atomic_counter_ops\0" // IR(4764, 34)
  "SPV_KHR_shader_ballot\0" // IR(4798, 22)
  "SPV_KHR_shader_clock\0" // IR(4820, 21)
  "SPV_KHR_shader_draw_parameters\0" // IR(4841, 31)
  "SPV_KHR_storage_buffer_storage_class\0" // IR(4872, 37)
  "SPV_KHR_subgroup_rotate\0" // IR(4909, 24)
  "SPV_KHR_subgroup_uniform_control_flow\0" // IR(4933, 38)
  "SPV_KHR_subgroup_vote\0" // IR(4971, 22)
  "SPV_KHR_terminate_invocation\0" // IR(4993, 29)
  "SPV_KHR_uniform_group_instructions\0" // IR(5022, 35)
  "SPV_KHR_untyped_pointers\0" // IR(5057, 25)
  "SPV_KHR_variable_pointers\0" // IR(5082, 26)
  "SPV_KHR_vulkan_memory_model\0" // IR(5108, 28)
  "SPV_KHR_workgroup_memory_explicit_layout\0" // IR(5136, 41)
  "SPV_NVX_multiview_per_view_attributes\0" // IR(5177, 38)
  "SPV_NV_bindless_texture\0" // IR(5215, 24)
  "SPV_NV_cluster_acceleration_structure\0" // IR(5239, 38)
  "SPV_NV_compute_shader_derivatives\0" // IR(5277, 34)
  "SPV_NV_cooperative_matrix\0" // IR(5311, 26)
  "SPV_NV_cooperative_matrix2\0" // IR(5337, 27)
  "SPV_NV_cooperative_matrix_decode_vector\0" // IR(5364, 40)
  "SPV_NV_cooperative_vector\0" // IR(5404, 26)
  "SPV_NV_displacement_micromap\0" // IR(5430, 29)
  "SPV_NV_fragment_shader_barycentric\0" // IR(5459, 35)
  "SPV_NV_geometry_shader_passthrough\0" // IR(5494, 35)
  "SPV_NV_linear_swept_spheres\0" // IR(5529, 28)
  "SPV_NV_mesh_shader\0" // IR(5557, 19)
  "SPV_NV_push_constant_bank\0" // IR(5576, 26)
  "SPV_NV_raw_access_chains\0" // IR(5602, 25)
  "SPV_NV_ray_tracing\0" // IR(5627, 19)
  "SPV_NV_ray_tracing_motion_blur\0" // IR(5646, 31)
  "SPV_NV_sample_mask_override_coverage\0" // IR(5677, 37)
  "SPV_NV_shader_atomic_fp16_vector\0" // IR(5714, 33)
  "SPV_NV_shader_image_footprint\0" // IR(5747, 30)
  "SPV_NV_shader_invocation_reorder\0" // IR(5777, 33)
  "SPV_NV_shader_sm_builtins\0" // IR(5810, 26)
  "SPV_NV_shader_subgroup_partitioned\0" // IR(5836, 35)
  "SPV_NV_shading_rate\0" // IR(5871, 20)
  "SPV_NV_stereo_view_rendering\0" // IR(5891, 29)
  "SPV_NV_tensor_addressing\0" // IR(5920, 25)
  "SPV_NV_viewport_array2\0" // IR(5945, 23)
  "SPV_QCOM_bfloat16_muladd\0" // IR(5968, 25)
  "SPV_QCOM_cooperative_matrix_conversion\0" // IR(5993, 39)
  "SPV_QCOM_image_processing\0" // IR(6032, 26)
  "SPV_QCOM_image_processing2\0" // IR(6058, 27)
  "SPV_QCOM_image_processing3\0" // IR(6085, 27)
  "SPV_QCOM_image_vector_read_write\0" // IR(6112, 33)
  "SPV_QCOM_multiple_wait_queues\0" // IR(6145, 30)
  "SPV_QCOM_subgroup_size\0" // IR(6175, 23)
  "SPV_QCOM_tile_shading\0" // IR(6198, 22)
  "SPV_SAMSUNG_intrinsic\0" // IR(6220, 22)
  "SPV_VALIDATOR_ignore_type_decl_unique\0" // IR(6242, 38)
  "SPV_VALVE_mixed_float_dot_product\0" // IR(6280, 34)
  "ReadOnly\0" // IR(6314, 9)
  "Kernel\0" // IR(6323, 7)
  "WriteOnly\0" // IR(6330, 10)
  "ReadWrite\0" // IR(6340, 10)
  "AccessShape2x1QCOM\0" // IR(6350, 19)
  "AccessShape3x1QCOM\0" // IR(6369, 19)
  "AccessShape4x1QCOM\0" // IR(6388, 19)
  "AccessShape2x2QCOM\0" // IR(6407, 19)
  "Logical\0" // IR(6426, 8)
  "Physical32\0" // IR(6434, 11)
  "Addresses\0" // IR(6445, 10)
  "Physical64\0" // IR(6455, 11)
  "PhysicalStorageBuffer64\0" // IR(6466, 24)
  "PhysicalStorageBuffer64EXT\0" // IR(6490, 27)
  "PhysicalStorageBufferAddresses\0" // IR(6517, 31)
  "Position\0" // IR(6548, 9)
  "Shader\0" // IR(6557, 7)
  "PointSize\0" // IR(6564, 10)
  "ClipDistance\0" // IR(6574, 13)
  "CullDistance\0" // IR(6587, 13)
  "VertexId\0" // IR(6600, 9)
  "InstanceId\0" // IR(6609, 11)
  "PrimitiveId\0" // IR(6620, 12)
  "Geometry\0" // IR(6632, 9)
  "Tessellation\0" // IR(6641, 13)
  "RayTracingNV\0" // IR(6654, 13)
  "RayTracingKHR\0" // IR(6667, 14)
  "MeshShadingNV\0" // IR(6681, 14)
  "MeshShadingEXT\0" // IR(6695, 15)
  "InvocationId\0" // IR(6710, 13)
  "Layer\0" // IR(6723, 6)
  "ShaderLayer\0" // IR(6729, 12)
  "ShaderViewportIndexLayerEXT\0" // IR(6741, 28)
  "ViewportIndex\0" // IR(6769, 14)
  "MultiViewport\0" // IR(6783, 14)
  "ShaderViewportIndex\0" // IR(6797, 20)
  "TessLevelOuter\0" // IR(6817, 15)
  "TessLevelInner\0" // IR(6832, 15)
  "TessCoord\0" // IR(6847, 10)
  "PatchVertices\0" // IR(6857, 14)
  "FragCoord\0" // IR(6871, 10)
  "PointCoord\0" // IR(6881, 11)
  "FrontFacing\0" // IR(6892, 12)
  "SampleId\0" // IR(6904, 9)
  "SampleRateShading\0" // IR(6913, 18)
  "SamplePosition\0" // IR(6931, 15)
  "SampleMask\0" // IR(6946, 11)
  "FragDepth\0" // IR(6957, 10)
  "HelperInvocation\0" // IR(6967, 17)
  "NumWorkgroups\0" // IR(6984, 14)
  "WorkgroupSize\0" // IR(6998, 14)
  "WorkgroupId\0" // IR(7012, 12)
  "LocalInvocationId\0" // IR(7024, 18)
  "GlobalInvocationId\0" // IR(7042, 19)
  "LocalInvocationIndex\0" // IR(7061, 21)
  "WorkDim\0" // IR(7082, 8)
  "GlobalSize\0" // IR(7090, 11)
  "EnqueuedWorkgroupSize\0" // IR(7101, 22)
  "GlobalOffset\0" // IR(7123, 13)
  "GlobalLinearId\0" // IR(7136, 15)
  "SubgroupSize\0" // IR(7151, 13)
  "GroupNonUniform\0" // IR(7164, 16)
  "SubgroupBallotKHR\0" // IR(7180, 18)
  "SubgroupMaxSize\0" // IR(7198, 16)
  "NumSubgroups\0" // IR(7214, 13)
  "NumEnqueuedSubgroups\0" // IR(7227, 21)
  "SubgroupId\0" // IR(7248, 11)
  "SubgroupLocalInvocationId\0" // IR(7259, 26)
  "VertexIndex\0" // IR(7285, 12)
  "InstanceIndex\0" // IR(7297, 14)
  "CoreIDARM\0" // IR(7311, 10)
  "CoreBuiltinsARM\0" // IR(7321, 16)
  "CoreCountARM\0" // IR(7337, 13)
  "CoreMaxIDARM\0" // IR(7350, 13)
  "WarpIDARM\0" // IR(7363, 10)
  "WarpMaxIDARM\0" // IR(7373, 13)
  "SubgroupEqMask\0" // IR(7386, 15)
  "SubgroupEqMaskKHR\0" // IR(7401, 18)
  "GroupNonUniformBallot\0" // IR(7419, 22)
  "SubgroupGeMask\0" // IR(7441, 15)
  "SubgroupGeMaskKHR\0" // IR(7456, 18)
  "SubgroupGtMask\0" // IR(7474, 15)
  "SubgroupGtMaskKHR\0" // IR(7489, 18)
  "SubgroupLeMask\0" // IR(7507, 15)
  "SubgroupLeMaskKHR\0" // IR(7522, 18)
  "SubgroupLtMask\0" // IR(7540, 15)
  "SubgroupLtMaskKHR\0" // IR(7555, 18)
  "BaseVertex\0" // IR(7573, 11)
  "DrawParameters\0" // IR(7584, 15)
  "BaseInstance\0" // IR(7599, 13)
  "DrawIndex\0" // IR(7612, 10)
  "PrimitiveShadingRateKHR\0" // IR(7622, 24)
  "FragmentShadingRateKHR\0" // IR(7646, 23)
  "DeviceIndex\0" // IR(7669, 12)
  "DeviceGroup\0" // IR(7681, 12)
  "ViewIndex\0" // IR(7693, 10)
  "MultiView\0" // IR(7703, 10)
  "ShadingRateKHR\0" // IR(7713, 15)
  "TileOffsetQCOM\0" // IR(7728, 15)
  "TileShadingQCOM\0" // IR(7743, 16)
  "TileDimensionQCOM\0" // IR(7759, 18)
  "TileApronSizeQCOM\0" // IR(7777, 18)
  "BaryCoordNoPerspAMD\0" // IR(7795, 20)
  "BaryCoordNoPerspCentroidAMD\0" // IR(7815, 28)
  "BaryCoordNoPerspSampleAMD\0" // IR(7843, 26)
  "BaryCoordSmoothAMD\0" // IR(7869, 19)
  "BaryCoordSmoothCentroidAMD\0" // IR(7888, 27)
  "BaryCoordSmoothSampleAMD\0" // IR(7915, 25)
  "BaryCoordPullModelAMD\0" // IR(7940, 22)
  "FragStencilRefEXT\0" // IR(7962, 18)
  "StencilExportEXT\0" // IR(7980, 17)
  "RemainingRecursionLevelsAMDX\0" // IR(7997, 29)
  "ShaderEnqueueAMDX\0" // IR(8026, 18)
  "ShaderIndexAMDX\0" // IR(8044, 16)
  "SamplerHeapEXT\0" // IR(8060, 15)
  "DescriptorHeapEXT\0" // IR(8075, 18)
  "ResourceHeapEXT\0" // IR(8093, 16)
  "HitInstanceLevelAMDX\0" // IR(8109, 21)
  "RayTracingMultiLevelAccelerationStructureAMDX\0" // IR(8130, 46)
  "ViewportMaskNV\0" // IR(8176, 15)
  "ShaderViewportMaskNV\0" // IR(8191, 21)
  "SecondaryPositionNV\0" // IR(8212, 20)
  "ShaderStereoViewNV\0" // IR(8232, 19)
  "SecondaryViewportMaskNV\0" // IR(8251, 24)
  "PositionPerViewNV\0" // IR(8275, 18)
  "PerViewAttributesNV\0" // IR(8293, 20)
  "ViewportMaskPerViewNV\0" // IR(8313, 22)
  "FullyCoveredEXT\0" // IR(8335, 16)
  "FragmentFullyCoveredEXT\0" // IR(8351, 24)
  "TaskCountNV\0" // IR(8375, 12)
  "PrimitiveCountNV\0" // IR(8387, 17)
  "PrimitiveIndicesNV\0" // IR(8404, 19)
  "ClipDistancePerViewNV\0" // IR(8423, 22)
  "CullDistancePerViewNV\0" // IR(8445, 22)
  "LayerPerViewNV\0" // IR(8467, 15)
  "MeshViewCountNV\0" // IR(8482, 16)
  "MeshViewIndicesNV\0" // IR(8498, 18)
  "BaryCoordKHR\0" // IR(8516, 13)
  "BaryCoordNV\0" // IR(8529, 12)
  "FragmentBarycentricKHR\0" // IR(8541, 23)
  "BaryCoordNoPerspKHR\0" // IR(8564, 20)
  "BaryCoordNoPerspNV\0" // IR(8584, 19)
  "FragSizeEXT\0" // IR(8603, 12)
  "FragmentSizeNV\0" // IR(8615, 15)
  "FragmentDensityEXT\0" // IR(8630, 19)
  "FragInvocationCountEXT\0" // IR(8649, 23)
  "InvocationsPerPixelNV\0" // IR(8672, 22)
  "PrimitivePointIndicesEXT\0" // IR(8694, 25)
  "PrimitiveLineIndicesEXT\0" // IR(8719, 24)
  "PrimitiveTriangleIndicesEXT\0" // IR(8743, 28)
  "CullPrimitiveEXT\0" // IR(8771, 17)
  "LaunchIdKHR\0" // IR(8788, 12)
  "LaunchIdNV\0" // IR(8800, 11)
  "LaunchSizeKHR\0" // IR(8811, 14)
  "LaunchSizeNV\0" // IR(8825, 13)
  "WorldRayOriginKHR\0" // IR(8838, 18)
  "WorldRayOriginNV\0" // IR(8856, 17)
  "WorldRayDirectionKHR\0" // IR(8873, 21)
  "WorldRayDirectionNV\0" // IR(8894, 20)
  "ObjectRayOriginKHR\0" // IR(8914, 19)
  "ObjectRayOriginNV\0" // IR(8933, 18)
  "ObjectRayDirectionKHR\0" // IR(8951, 22)
  "ObjectRayDirectionNV\0" // IR(8973, 21)
  "RayTminKHR\0" // IR(8994, 11)
  "RayTminNV\0" // IR(9005, 10)
  "RayTmaxKHR\0" // IR(9015, 11)
  "RayTmaxNV\0" // IR(9026, 10)
  "InstanceCustomIndexKHR\0" // IR(9036, 23)
  "InstanceCustomIndexNV\0" // IR(9059, 22)
  "ObjectToWorldKHR\0" // IR(9081, 17)
  "ObjectToWorldNV\0" // IR(9098, 16)
  "WorldToObjectKHR\0" // IR(9114, 17)
  "WorldToObjectNV\0" // IR(9131, 16)
  "HitTNV\0" // IR(9147, 7)
  "HitKindKHR\0" // IR(9154, 11)
  "HitKindNV\0" // IR(9165, 10)
  "CurrentRayTimeNV\0" // IR(9175, 17)
  "RayTracingMotionBlurNV\0" // IR(9192, 23)
  "HitTriangleVertexPositionsKHR\0" // IR(9215, 30)
  "RayTracingPositionFetchKHR\0" // IR(9245, 27)
  "HitMicroTriangleVertexPositionsNV\0" // IR(9272, 34)
  "RayTracingDisplacementMicromapNV\0" // IR(9306, 33)
  "HitMicroTriangleVertexBarycentricsNV\0" // IR(9339, 37)
  "IncomingRayFlagsKHR\0" // IR(9376, 20)
  "IncomingRayFlagsNV\0" // IR(9396, 19)
  "RayGeometryIndexKHR\0" // IR(9415, 20)
  "HitIsSphereNV\0" // IR(9435, 14)
  "RayTracingSpheresGeometryNV\0" // IR(9449, 28)
  "HitIsLSSNV\0" // IR(9477, 11)
  "RayTracingLinearSweptSpheresGeometryNV\0" // IR(9488, 39)
  "HitSpherePositionNV\0" // IR(9527, 20)
  "WarpsPerSMNV\0" // IR(9547, 13)
  "ShaderSMBuiltinsNV\0" // IR(9560, 19)
  "SMCountNV\0" // IR(9579, 10)
  "WarpIDNV\0" // IR(9589, 9)
  "SMIDNV\0" // IR(9598, 7)
  "HitLSSPositionsNV\0" // IR(9605, 18)
  "HitKindFrontFacingMicroTriangleNV\0" // IR(9623, 34)
  "HitKindBackFacingMicroTriangleNV\0" // IR(9657, 33)
  "HitSphereRadiusNV\0" // IR(9690, 18)
  "HitLSSRadiiNV\0" // IR(9708, 14)
  "ClusterIDNV\0" // IR(9722, 12)
  "RayTracingClusterAccelerationStructureNV\0" // IR(9734, 41)
  "CullMaskKHR\0" // IR(9775, 12)
  "RayCullMaskKHR\0" // IR(9787, 15)
  "DeviceBarrierExecutionValidINTEL\0" // IR(9802, 33)
  "DeviceBarrierValidINTEL\0" // IR(9835, 24)
  "DeviceBarrierINTEL\0" // IR(9859, 19)
  "Matrix\0" // IR(9878, 7)
  "Linkage\0" // IR(9885, 8)
  "Vector16\0" // IR(9893, 9)
  "Float16Buffer\0" // IR(9902, 14)
  "Float16\0" // IR(9916, 8)
  "Float64\0" // IR(9924, 8)
  "Int64\0" // IR(9932, 6)
  "Int64Atomics\0" // IR(9938, 13)
  "ImageBasic\0" // IR(9951, 11)
  "ImageReadWrite\0" // IR(9962, 15)
  "ImageMipmap\0" // IR(9977, 12)
  "Pipes\0" // IR(9989, 6)
  "Groups\0" // IR(9995, 7)
  "DeviceEnqueue\0" // IR(10002, 14)
  "LiteralSampler\0" // IR(10016, 15)
  "AtomicStorage\0" // IR(10031, 14)
  "Int16\0" // IR(10045, 6)
  "TessellationPointSize\0" // IR(10051, 22)
  "GeometryPointSize\0" // IR(10073, 18)
  "ImageGatherExtended\0" // IR(10091, 20)
  "StorageImageMultisample\0" // IR(10111, 24)
  "UniformBufferArrayDynamicIndexing\0" // IR(10135, 34)
  "SampledImageArrayDynamicIndexing\0" // IR(10169, 33)
  "StorageBufferArrayDynamicIndexing\0" // IR(10202, 34)
  "StorageImageArrayDynamicIndexing\0" // IR(10236, 33)
  "ImageCubeArray\0" // IR(10269, 15)
  "SampledCubeArray\0" // IR(10284, 17)
  "ImageRect\0" // IR(10301, 10)
  "SampledRect\0" // IR(10311, 12)
  "GenericPointer\0" // IR(10323, 15)
  "Int8\0" // IR(10338, 5)
  "InputAttachment\0" // IR(10343, 16)
  "SparseResidency\0" // IR(10359, 16)
  "MinLod\0" // IR(10375, 7)
  "Sampled1D\0" // IR(10382, 10)
  "Image1D\0" // IR(10392, 8)
  "SampledBuffer\0" // IR(10400, 14)
  "ImageBuffer\0" // IR(10414, 12)
  "ImageMSArray\0" // IR(10426, 13)
  "StorageImageExtendedFormats\0" // IR(10439, 28)
  "ImageQuery\0" // IR(10467, 11)
  "DerivativeControl\0" // IR(10478, 18)
  "InterpolationFunction\0" // IR(10496, 22)
  "TransformFeedback\0" // IR(10518, 18)
  "GeometryStreams\0" // IR(10536, 16)
  "StorageImageReadWithoutFormat\0" // IR(10552, 30)
  "StorageImageWriteWithoutFormat\0" // IR(10582, 31)
  "SubgroupDispatch\0" // IR(10613, 17)
  "NamedBarrier\0" // IR(10630, 13)
  "PipeStorage\0" // IR(10643, 12)
  "GroupNonUniformVote\0" // IR(10655, 20)
  "GroupNonUniformArithmetic\0" // IR(10675, 26)
  "GroupNonUniformShuffle\0" // IR(10701, 23)
  "GroupNonUniformShuffleRelative\0" // IR(10724, 31)
  "GroupNonUniformClustered\0" // IR(10755, 25)
  "GroupNonUniformQuad\0" // IR(10780, 20)
  "UniformDecoration\0" // IR(10800, 18)
  "TileImageColorReadAccessEXT\0" // IR(10818, 28)
  "TileImageDepthReadAccessEXT\0" // IR(10846, 28)
  "TileImageStencilReadAccessEXT\0" // IR(10874, 30)
  "TensorsARM\0" // IR(10904, 11)
  "StorageTensorArrayDynamicIndexingARM\0" // IR(10915, 37)
  "StorageTensorArrayNonUniformIndexingARM\0" // IR(10952, 40)
  "GraphARM\0" // IR(10992, 9)
  "CooperativeMatrixLayoutsARM\0" // IR(11001, 28)
  "Float8EXT\0" // IR(11029, 10)
  "Float8CooperativeMatrixEXT\0" // IR(11039, 27)
  "CooperativeMatrixKHR\0" // IR(11066, 21)
  "Float6EXT\0" // IR(11087, 10)
  "Float4EXT\0" // IR(11097, 10)
  "Float8UnsignedE8M0EXT\0" // IR(11107, 22)
  "MXInt8EXT\0" // IR(11129, 10)
  "BitcastExtractEXT\0" // IR(11139, 18)
  "WorkgroupMemoryExplicitLayoutKHR\0" // IR(11157, 33)
  "WorkgroupMemoryExplicitLayout8BitAccessKHR\0" // IR(11190, 43)
  "WorkgroupMemoryExplicitLayout16BitAccessKHR\0" // IR(11233, 44)
  "SubgroupVoteKHR\0" // IR(11277, 16)
  "StorageBuffer16BitAccess\0" // IR(11293, 25)
  "StorageUniformBufferBlock16\0" // IR(11318, 28)
  "UniformAndStorageBuffer16BitAccess\0" // IR(11346, 35)
  "StorageUniform16\0" // IR(11381, 17)
  "StoragePushConstant16\0" // IR(11398, 22)
  "StorageInputOutput16\0" // IR(11420, 21)
  "VariablePointersStorageBuffer\0" // IR(11441, 30)
  "VariablePointers\0" // IR(11471, 17)
  "AtomicStorageOps\0" // IR(11488, 17)
  "SampleMaskPostDepthCoverage\0" // IR(11505, 28)
  "StorageBuffer8BitAccess\0" // IR(11533, 24)
  "UniformAndStorageBuffer8BitAccess\0" // IR(11557, 34)
  "StoragePushConstant8\0" // IR(11591, 21)
  "DenormPreserve\0" // IR(11612, 15)
  "DenormFlushToZero\0" // IR(11627, 18)
  "SignedZeroInfNanPreserve\0" // IR(11645, 25)
  "RoundingModeRTE\0" // IR(11670, 16)
  "RoundingModeRTZ\0" // IR(11686, 16)
  "RayQueryProvisionalKHR\0" // IR(11702, 23)
  "RayQueryKHR\0" // IR(11725, 12)
  "UntypedPointersKHR\0" // IR(11737, 19)
  "RayTraversalPrimitiveCullingKHR\0" // IR(11756, 32)
  "TextureSampleWeightedQCOM\0" // IR(11788, 26)
  "TextureBoxFilterQCOM\0" // IR(11814, 21)
  "TextureBlockMatchQCOM\0" // IR(11835, 22)
  "CooperativeMatrixConversionQCOM\0" // IR(11857, 32)
  "TextureBlockMatch2QCOM\0" // IR(11889, 23)
  "BFloat16MulAddQCOM\0" // IR(11912, 19)
  "SubgroupSizeQCOM\0" // IR(11931, 17)
  "VectorImageOperationsQCOM\0" // IR(11948, 26)
  "MultipleWaitQueuesQCOM\0" // IR(11974, 23)
  "ImageGatherLinearQCOM\0" // IR(11997, 22)
  "ImageGatherExtendedModesQCOM\0" // IR(12019, 29)
  "Float16ImageAMD\0" // IR(12048, 16)
  "ImageGatherBiasLodAMD\0" // IR(12064, 22)
  "FragmentMaskAMD\0" // IR(12086, 16)
  "ImageReadWriteLodAMD\0" // IR(12102, 21)
  "Int64ImageEXT\0" // IR(12123, 14)
  "ShaderClockKHR\0" // IR(12137, 15)
  "QuadControlKHR\0" // IR(12152, 15)
  "Int4TypeINTEL\0" // IR(12167, 14)
  "Int4CooperativeMatrixINTEL\0" // IR(12181, 27)
  "BFloat16TypeKHR\0" // IR(12208, 16)
  "BFloat16DotProductKHR\0" // IR(12224, 22)
  "BFloat16CooperativeMatrixKHR\0" // IR(12246, 29)
  "AbortKHR\0" // IR(12275, 9)
  "ConstantDataKHR\0" // IR(12284, 16)
  "PoisonFreezeKHR\0" // IR(12300, 16)
  "WeakLinkageAMD\0" // IR(12316, 15)
  "RayQueryMultiLevelAccelerationStructureAMDX\0" // IR(12331, 44)
  "SampleMaskOverrideCoverageNV\0" // IR(12375, 29)
  "GeometryShaderPassthroughNV\0" // IR(12404, 28)
  "ShaderViewportIndexLayerNV\0" // IR(12432, 27)
  "ImageFootprintNV\0" // IR(12459, 17)
  "FragmentBarycentricNV\0" // IR(12476, 22)
  "ComputeDerivativeGroupQuadsKHR\0" // IR(12498, 31)
  "ComputeDerivativeGroupQuadsNV\0" // IR(12529, 30)
  "ShadingRateNV\0" // IR(12559, 14)
  "GroupNonUniformPartitionedEXT\0" // IR(12573, 30)
  "GroupNonUniformPartitionedNV\0" // IR(12603, 29)
  "ShaderNonUniform\0" // IR(12632, 17)
  "ShaderNonUniformEXT\0" // IR(12649, 20)
  "RuntimeDescriptorArray\0" // IR(12669, 23)
  "RuntimeDescriptorArrayEXT\0" // IR(12692, 26)
  "InputAttachmentArrayDynamicIndexing\0" // IR(12718, 36)
  "InputAttachmentArrayDynamicIndexingEXT\0" // IR(12754, 39)
  "UniformTexelBufferArrayDynamicIndexing\0" // IR(12793, 39)
  "UniformTexelBufferArrayDynamicIndexingEXT\0" // IR(12832, 42)
  "StorageTexelBufferArrayDynamicIndexing\0" // IR(12874, 39)
  "StorageTexelBufferArrayDynamicIndexingEXT\0" // IR(12913, 42)
  "UniformBufferArrayNonUniformIndexing\0" // IR(12955, 37)
  "UniformBufferArrayNonUniformIndexingEXT\0" // IR(12992, 40)
  "SampledImageArrayNonUniformIndexing\0" // IR(13032, 36)
  "SampledImageArrayNonUniformIndexingEXT\0" // IR(13068, 39)
  "StorageBufferArrayNonUniformIndexing\0" // IR(13107, 37)
  "StorageBufferArrayNonUniformIndexingEXT\0" // IR(13144, 40)
  "StorageImageArrayNonUniformIndexing\0" // IR(13184, 36)
  "StorageImageArrayNonUniformIndexingEXT\0" // IR(13220, 39)
  "InputAttachmentArrayNonUniformIndexing\0" // IR(13259, 39)
  "InputAttachmentArrayNonUniformIndexingEXT\0" // IR(13298, 42)
  "UniformTexelBufferArrayNonUniformIndexing\0" // IR(13340, 42)
  "UniformTexelBufferArrayNonUniformIndexingEXT\0" // IR(13382, 45)
  "StorageTexelBufferArrayNonUniformIndexing\0" // IR(13427, 42)
  "StorageTexelBufferArrayNonUniformIndexingEXT\0" // IR(13469, 45)
  "VulkanMemoryModel\0" // IR(13514, 18)
  "VulkanMemoryModelKHR\0" // IR(13532, 21)
  "VulkanMemoryModelDeviceScope\0" // IR(13553, 29)
  "VulkanMemoryModelDeviceScopeKHR\0" // IR(13582, 32)
  "PhysicalStorageBufferAddressesEXT\0" // IR(13614, 34)
  "ComputeDerivativeGroupLinearKHR\0" // IR(13648, 32)
  "ComputeDerivativeGroupLinearNV\0" // IR(13680, 31)
  "RayTracingProvisionalKHR\0" // IR(13711, 25)
  "CooperativeMatrixNV\0" // IR(13736, 20)
  "FragmentShaderSampleInterlockEXT\0" // IR(13756, 33)
  "FragmentShaderShadingRateInterlockEXT\0" // IR(13789, 38)
  "FragmentShaderPixelInterlockEXT\0" // IR(13827, 32)
  "DemoteToHelperInvocation\0" // IR(13859, 25)
  "DemoteToHelperInvocationEXT\0" // IR(13884, 28)
  "DisplacementMicromapNV\0" // IR(13912, 23)
  "RayTracingOpacityMicromapKHR\0" // IR(13935, 29)
  "RayTracingOpacityMicromapEXT\0" // IR(13964, 29)
  "ShaderInvocationReorderNV\0" // IR(13993, 26)
  "ShaderInvocationReorderEXT\0" // IR(14019, 27)
  "BindlessTextureNV\0" // IR(14046, 18)
  "RayQueryPositionFetchKHR\0" // IR(14064, 25)
  "CooperativeVectorNV\0" // IR(14089, 20)
  "AtomicFloat16VectorNV\0" // IR(14109, 22)
  "RawAccessChainsNV\0" // IR(14131, 18)
  "PushConstantBanksNV\0" // IR(14149, 20)
  "LongVectorEXT\0" // IR(14169, 14)
  "Shader64BitIndexingEXT\0" // IR(14183, 23)
  "CooperativeMatrixConversionsEXT\0" // IR(14206, 32)
  "CooperativeMatrixReductionsEXT\0" // IR(14238, 31)
  "CooperativeMatrixReductionsNV\0" // IR(14269, 30)
  "CooperativeMatrixConversionsNV\0" // IR(14299, 31)
  "CooperativeMatrixPerElementOperationsEXT\0" // IR(14330, 41)
  "CooperativeMatrixPerElementOperationsNV\0" // IR(14371, 40)
  "CooperativeMatrixTensorAddressingNV\0" // IR(14411, 36)
  "CooperativeMatrixBlockLoadsNV\0" // IR(14447, 30)
  "CooperativeVectorTrainingNV\0" // IR(14477, 28)
  "CooperativeMatrixGetCoordinateEXT\0" // IR(14505, 34)
  "TensorAddressingNV\0" // IR(14539, 19)
  "CooperativeMatrixDecodeVectorNV\0" // IR(14558, 32)
  "ShaderEarlyAndLateFragmentTestsEXT\0" // IR(14590, 35)
  "CooperativeVectorEXT\0" // IR(14625, 21)
  "CooperativeVectorTrainingEXT\0" // IR(14646, 29)
  "SubgroupShuffleINTEL\0" // IR(14675, 21)
  "SubgroupBufferBlockIOINTEL\0" // IR(14696, 27)
  "SubgroupImageBlockIOINTEL\0" // IR(14723, 26)
  "SubgroupImageMediaBlockIOINTEL\0" // IR(14749, 31)
  "RoundToInfinityINTEL\0" // IR(14780, 21)
  "FloatingPointModeINTEL\0" // IR(14801, 23)
  "IntegerFunctions2INTEL\0" // IR(14824, 23)
  "FunctionPointersINTEL\0" // IR(14847, 22)
  "IndirectReferencesINTEL\0" // IR(14869, 24)
  "AsmINTEL\0" // IR(14893, 9)
  "AtomicFloat32MinMaxEXT\0" // IR(14902, 23)
  "AtomicFloat64MinMaxEXT\0" // IR(14925, 23)
  "AtomicFloat16MinMaxEXT\0" // IR(14948, 23)
  "VectorComputeINTEL\0" // IR(14971, 19)
  "VectorAnyINTEL\0" // IR(14990, 15)
  "ExpectAssumeKHR\0" // IR(15005, 16)
  "SubgroupAvcMotionEstimationINTEL\0" // IR(15021, 33)
  "SubgroupAvcMotionEstimationIntraINTEL\0" // IR(15054, 38)
  "SubgroupAvcMotionEstimationChromaINTEL\0" // IR(15092, 39)
  "VariableLengthArrayINTEL\0" // IR(15131, 25)
  "FunctionFloatControlINTEL\0" // IR(15156, 26)
  "FPGAMemoryAttributesALTERA\0" // IR(15182, 27)
  "FPGAMemoryAttributesINTEL\0" // IR(15209, 26)
  "FPFastMathModeINTEL\0" // IR(15235, 20)
  "ArbitraryPrecisionIntegersALTERA\0" // IR(15255, 33)
  "ArbitraryPrecisionIntegersINTEL\0" // IR(15288, 32)
  "ArbitraryPrecisionFloatingPointALTERA\0" // IR(15320, 38)
  "ArbitraryPrecisionFloatingPointINTEL\0" // IR(15358, 37)
  "UnstructuredLoopControlsINTEL\0" // IR(15395, 30)
  "FPGALoopControlsALTERA\0" // IR(15425, 23)
  "FPGALoopControlsINTEL\0" // IR(15448, 22)
  "KernelAttributesINTEL\0" // IR(15470, 22)
  "FPGAKernelAttributesINTEL\0" // IR(15492, 26)
  "FPGAMemoryAccessesALTERA\0" // IR(15518, 25)
  "FPGAMemoryAccessesINTEL\0" // IR(15543, 24)
  "FPGAClusterAttributesALTERA\0" // IR(15567, 28)
  "FPGAClusterAttributesINTEL\0" // IR(15595, 27)
  "LoopFuseALTERA\0" // IR(15622, 15)
  "LoopFuseINTEL\0" // IR(15637, 14)
  "FPGADSPControlALTERA\0" // IR(15651, 21)
  "FPGADSPControlINTEL\0" // IR(15672, 20)
  "MemoryAccessAliasingINTEL\0" // IR(15692, 26)
  "FPGAInvocationPipeliningAttributesALTERA\0" // IR(15718, 41)
  "FPGAInvocationPipeliningAttributesINTEL\0" // IR(15759, 40)
  "FPGABufferLocationALTERA\0" // IR(15799, 25)
  "FPGABufferLocationINTEL\0" // IR(15824, 24)
  "ArbitraryPrecisionFixedPointALTERA\0" // IR(15848, 35)
  "ArbitraryPrecisionFixedPointINTEL\0" // IR(15883, 34)
  "USMStorageClassesALTERA\0" // IR(15917, 24)
  "USMStorageClassesINTEL\0" // IR(15941, 23)
  "RuntimeAlignedAttributeALTERA\0" // IR(15964, 30)
  "RuntimeAlignedAttributeINTEL\0" // IR(15994, 29)
  "IOPipesALTERA\0" // IR(16023, 14)
  "IOPipesINTEL\0" // IR(16037, 13)
  "BlockingPipesALTERA\0" // IR(16050, 20)
  "BlockingPipesINTEL\0" // IR(16070, 19)
  "FPGARegALTERA\0" // IR(16089, 14)
  "FPGARegINTEL\0" // IR(16103, 13)
  "DotProductInputAll\0" // IR(16116, 19)
  "DotProductInputAllKHR\0" // IR(16135, 22)
  "DotProductInput4x8Bit\0" // IR(16157, 22)
  "DotProductInput4x8BitKHR\0" // IR(16179, 25)
  "DotProductInput4x8BitPacked\0" // IR(16204, 28)
  "DotProductInput4x8BitPackedKHR\0" // IR(16232, 31)
  "DotProduct\0" // IR(16263, 11)
  "DotProductKHR\0" // IR(16274, 14)
  "ReplicatedCompositesEXT\0" // IR(16288, 24)
  "BitInstructions\0" // IR(16312, 16)
  "GroupNonUniformRotateKHR\0" // IR(16328, 25)
  "FloatControls2\0" // IR(16353, 15)
  "FMAKHR\0" // IR(16368, 7)
  "RayTracingOpacityMicromapExecutionModeKHR\0" // IR(16375, 42)
  "AtomicFloat32AddEXT\0" // IR(16417, 20)
  "AtomicFloat64AddEXT\0" // IR(16437, 20)
  "LongCompositesINTEL\0" // IR(16457, 20)
  "OptNoneEXT\0" // IR(16477, 11)
  "OptNoneINTEL\0" // IR(16488, 13)
  "AtomicFloat16AddEXT\0" // IR(16501, 20)
  "DebugInfoModuleINTEL\0" // IR(16521, 21)
  "BFloat16ConversionINTEL\0" // IR(16542, 24)
  "SplitBarrierEXT\0" // IR(16566, 16)
  "SplitBarrierINTEL\0" // IR(16582, 18)
  "ArithmeticFenceEXT\0" // IR(16600, 19)
  "FPGAClusterAttributesV2ALTERA\0" // IR(16619, 30)
  "FPGAClusterAttributesV2INTEL\0" // IR(16649, 29)
  "FPGAKernelAttributesv2INTEL\0" // IR(16678, 28)
  "TaskSequenceALTERA\0" // IR(16706, 19)
  "TaskSequenceINTEL\0" // IR(16725, 18)
  "FPMaxErrorINTEL\0" // IR(16743, 16)
  "FPGALatencyControlALTERA\0" // IR(16759, 25)
  "FPGALatencyControlINTEL\0" // IR(16784, 24)
  "FPGAArgumentInterfacesALTERA\0" // IR(16808, 29)
  "FPGAArgumentInterfacesINTEL\0" // IR(16837, 28)
  "GlobalVariableHostAccessINTEL\0" // IR(16865, 30)
  "GlobalVariableFPGADecorationsALTERA\0" // IR(16895, 36)
  "GlobalVariableFPGADecorationsINTEL\0" // IR(16931, 35)
  "SubgroupBitcastShuffleINTEL\0" // IR(16966, 28)
  "Float8MatrixMultiplyAccumulateINTEL\0" // IR(16994, 36)
  "Float4MatrixMultiplyAccumulateINTEL\0" // IR(17030, 36)
  "FloatConversionsFToFINTEL\0" // IR(17066, 26)
  "FloatConversionsFToSINTEL\0" // IR(17092, 26)
  "SubgroupBufferPrefetchINTEL\0" // IR(17118, 28)
  "BFloat16ArithmeticEXT\0" // IR(17146, 22)
  "Subgroup2DBlockIOINTEL\0" // IR(17168, 23)
  "Subgroup2DBlockTransformINTEL\0" // IR(17191, 30)
  "Subgroup2DBlockTransposeINTEL\0" // IR(17221, 30)
  "SubgroupMatrixMultiplyAccumulateINTEL\0" // IR(17251, 38)
  "TernaryBitwiseFunctionINTEL\0" // IR(17289, 28)
  "UntypedVariableLengthArrayINTEL\0" // IR(17317, 32)
  "SpecConditionalINTEL\0" // IR(17349, 21)
  "FunctionVariantsINTEL\0" // IR(17370, 22)
  "AtomicBFloat16AddINTEL\0" // IR(17392, 23)
  "AtomicBFloat16MinMaxINTEL\0" // IR(17415, 26)
  "PredicatedIOINTEL\0" // IR(17441, 18)
  "AtomicInt16CompareExchangeINTEL\0" // IR(17459, 32)
  "Int16AtomicsINTEL\0" // IR(17491, 18)
  "AtomicBFloat16LoadStoreINTEL\0" // IR(17509, 29)
  "RoundedDivideSqrtINTEL\0" // IR(17538, 23)
  "PauseINTEL\0" // IR(17561, 11)
  "GroupUniformArithmeticKHR\0" // IR(17572, 26)
  "TensorFloat32RoundingINTEL\0" // IR(17598, 27)
  "MaskedGatherScatterINTEL\0" // IR(17625, 25)
  "CacheControlsINTEL\0" // IR(17650, 19)
  "RegisterLimitsINTEL\0" // IR(17669, 20)
  "BindlessImagesINTEL\0" // IR(17689, 20)
  "DotProductFloat16AccFloat32VALVE\0" // IR(17709, 33)
  "DotProductFloat16AccFloat16VALVE\0" // IR(17742, 33)
  "DotProductBFloat16AccVALVE\0" // IR(17775, 27)
  "DotProductFloat8AccFloat32VALVE\0" // IR(17802, 32)
  "IntrinsicSAMSUNG\0" // IR(17834, 17)
  "Unspecified\0" // IR(17851, 12)
  "Address\0" // IR(17863, 8)
  "Boolean\0" // IR(17871, 8)
  "Float\0" // IR(17879, 6)
  "Signed\0" // IR(17885, 7)
  "SignedChar\0" // IR(17892, 11)
  "Unsigned\0" // IR(17903, 9)
  "UnsignedChar\0" // IR(17912, 13)
  "Class\0" // IR(17925, 6)
  "Structure\0" // IR(17931, 10)
  "Union\0" // IR(17941, 6)
  "ImportedModule\0" // IR(17947, 15)
  "ImportedDeclaration\0" // IR(17962, 20)
  "None\0" // IR(17982, 5)
  "FlagIsProtected\0" // IR(17987, 16)
  "FlagIsPrivate\0" // IR(18003, 14)
  "FlagIsPublic\0" // IR(18017, 13)
  "FlagIsLocal\0" // IR(18030, 12)
  "FlagIsDefinition\0" // IR(18042, 17)
  "FlagFwdDecl\0" // IR(18059, 12)
  "FlagArtificial\0" // IR(18071, 15)
  "FlagExplicit\0" // IR(18086, 13)
  "FlagPrototyped\0" // IR(18099, 15)
  "FlagObjectPointer\0" // IR(18114, 18)
  "FlagStaticMember\0" // IR(18132, 17)
  "FlagIndirectVariable\0" // IR(18149, 21)
  "FlagLValueReference\0" // IR(18170, 20)
  "FlagRValueReference\0" // IR(18190, 20)
  "FlagIsOptimized\0" // IR(18210, 16)
  "FlagIsEnumClass\0" // IR(18226, 16)
  "FlagTypePassByValue\0" // IR(18242, 20)
  "FlagTypePassByReference\0" // IR(18262, 24)
  "Deref\0" // IR(18286, 6)
  "Plus\0" // IR(18292, 5)
  "Minus\0" // IR(18297, 6)
  "SPV_OPERAND_TYPE_LITERAL_INTEGER\0" // IR(18303, 33)
  "PlusUconst\0" // IR(18336, 11)
  "BitPiece\0" // IR(18347, 9)
  "Swap\0" // IR(18356, 5)
  "Xderef\0" // IR(18361, 7)
  "StackValue\0" // IR(18368, 11)
  "Constu\0" // IR(18379, 7)
  "Fragment\0" // IR(18386, 9)
  "ConstType\0" // IR(18395, 10)
  "VolatileType\0" // IR(18405, 13)
  "RestrictType\0" // IR(18418, 13)
  "AtomicType\0" // IR(18431, 11)
  "Float16EXT\0" // IR(18442, 11)
  "Float16NV\0" // IR(18453, 10)
  "Float32EXT\0" // IR(18463, 11)
  "Float32NV\0" // IR(18474, 10)
  "Float64EXT\0" // IR(18484, 11)
  "Float64NV\0" // IR(18495, 10)
  "SignedInt8EXT\0" // IR(18505, 14)
  "SignedInt8NV\0" // IR(18519, 13)
  "SignedInt16EXT\0" // IR(18532, 15)
  "SignedInt16NV\0" // IR(18547, 14)
  "SignedInt32EXT\0" // IR(18561, 15)
  "SignedInt32NV\0" // IR(18576, 14)
  "SignedInt64EXT\0" // IR(18590, 15)
  "SignedInt64NV\0" // IR(18605, 14)
  "UnsignedInt8EXT\0" // IR(18619, 16)
  "UnsignedInt8NV\0" // IR(18635, 15)
  "UnsignedInt16EXT\0" // IR(18650, 17)
  "UnsignedInt16NV\0" // IR(18667, 16)
  "UnsignedInt32EXT\0" // IR(18683, 17)
  "UnsignedInt32NV\0" // IR(18700, 16)
  "UnsignedInt64EXT\0" // IR(18716, 17)
  "UnsignedInt64NV\0" // IR(18733, 16)
  "SignedInt8PackedEXT\0" // IR(18749, 20)
  "SignedInt8PackedNV\0" // IR(18769, 19)
  "UnsignedInt8PackedEXT\0" // IR(18788, 22)
  "UnsignedInt8PackedNV\0" // IR(18810, 21)
  "FloatE4M3EXT\0" // IR(18831, 13)
  "FloatE4M3NV\0" // IR(18844, 12)
  "FloatE5M2EXT\0" // IR(18856, 13)
  "FloatE5M2NV\0" // IR(18869, 12)
  "RowMajorKHR\0" // IR(18881, 12)
  "ColumnMajorKHR\0" // IR(18893, 15)
  "RowBlockedInterleavedARM\0" // IR(18908, 25)
  "ColumnBlockedInterleavedARM\0" // IR(18933, 28)
  "NoneKHR\0" // IR(18961, 8)
  "MatrixASignedComponentsKHR\0" // IR(18969, 27)
  "MatrixBSignedComponentsKHR\0" // IR(18996, 27)
  "MatrixCSignedComponentsKHR\0" // IR(19023, 27)
  "MatrixResultSignedComponentsKHR\0" // IR(19050, 32)
  "SaturatingAccumulationKHR\0" // IR(19082, 26)
  "Row\0" // IR(19108, 4)
  "Column\0" // IR(19112, 7)
  "2x2\0" // IR(19119, 4)
  "MatrixAKHR\0" // IR(19123, 11)
  "MatrixBKHR\0" // IR(19134, 11)
  "MatrixAccumulatorKHR\0" // IR(19145, 21)
  "RowMajorEXT\0" // IR(19166, 12)
  "RowMajorNV\0" // IR(19178, 11)
  "ColumnMajorEXT\0" // IR(19189, 15)
  "ColumnMajorNV\0" // IR(19204, 14)
  "InferencingOptimalEXT\0" // IR(19218, 22)
  "InferencingOptimalNV\0" // IR(19240, 21)
  "TrainingOptimalEXT\0" // IR(19261, 19)
  "TrainingOptimalNV\0" // IR(19280, 18)
  "RelaxedPrecision\0" // IR(19298, 17)
  "SpecId\0" // IR(19315, 7)
  "Block\0" // IR(19322, 6)
  "BufferBlock\0" // IR(19328, 12)
  "RowMajor\0" // IR(19340, 9)
  "ColMajor\0" // IR(19349, 9)
  "ArrayStride\0" // IR(19358, 12)
  "MatrixStride\0" // IR(19370, 13)
  "GLSLShared\0" // IR(19383, 11)
  "GLSLPacked\0" // IR(19394, 11)
  "CPacked\0" // IR(19405, 8)
  "SPV_OPERAND_TYPE_BUILT_IN\0" // IR(19413, 26)
  "BuiltIn\0" // IR(19439, 8)
  "NoPerspective\0" // IR(19447, 14)
  "Flat\0" // IR(19461, 5)
  "Patch\0" // IR(19466, 6)
  "Centroid\0" // IR(19472, 9)
  "Sample\0" // IR(19481, 7)
  "Invariant\0" // IR(19488, 10)
  "Restrict\0" // IR(19498, 9)
  "Aliased\0" // IR(19507, 8)
  "Volatile\0" // IR(19515, 9)
  "Constant\0" // IR(19524, 9)
  "Coherent\0" // IR(19533, 9)
  "NonWritable\0" // IR(19542, 12)
  "NonReadable\0" // IR(19554, 12)
  "Uniform\0" // IR(19566, 8)
  "SPV_OPERAND_TYPE_SCOPE_ID\0" // IR(19574, 26)
  "UniformId\0" // IR(19600, 10)
  "SaturatedConversion\0" // IR(19610, 20)
  "Stream\0" // IR(19630, 7)
  "Location\0" // IR(19637, 9)
  "Component\0" // IR(19646, 10)
  "Index\0" // IR(19656, 6)
  "Binding\0" // IR(19662, 8)
  "DescriptorSet\0" // IR(19670, 14)
  "Offset\0" // IR(19684, 7)
  "XfbBuffer\0" // IR(19691, 10)
  "XfbStride\0" // IR(19701, 10)
  "SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE\0" // IR(19711, 46)
  "FuncParamAttr\0" // IR(19757, 14)
  "SPV_OPERAND_TYPE_FP_ROUNDING_MODE\0" // IR(19771, 34)
  "FPRoundingMode\0" // IR(19805, 15)
  "SPV_OPERAND_TYPE_FP_FAST_MATH_MODE\0" // IR(19820, 35)
  "FPFastMathMode\0" // IR(19855, 15)
  "SPV_OPERAND_TYPE_LITERAL_STRING\0" // IR(19870, 32)
  "SPV_OPERAND_TYPE_LINKAGE_TYPE\0" // IR(19902, 30)
  "LinkageAttributes\0" // IR(19932, 18)
  "NoContraction\0" // IR(19950, 14)
  "InputAttachmentIndex\0" // IR(19964, 21)
  "Alignment\0" // IR(19985, 10)
  "MaxByteOffset\0" // IR(19995, 14)
  "SPV_OPERAND_TYPE_ID\0" // IR(20009, 20)
  "AlignmentId\0" // IR(20029, 12)
  "MaxByteOffsetId\0" // IR(20041, 16)
  "SaturatedToLargestFloat8NormalConversionEXT\0" // IR(20057, 44)
  "NoSignedWrap\0" // IR(20101, 13)
  "NoUnsignedWrap\0" // IR(20114, 15)
  "WeightTextureQCOM\0" // IR(20129, 18)
  "BlockMatchTextureQCOM\0" // IR(20147, 22)
  "BlockMatchSamplerQCOM\0" // IR(20169, 22)
  "ExplicitInterpAMD\0" // IR(20191, 18)
  "NodeSharesPayloadLimitsWithAMDX\0" // IR(20209, 32)
  "NodeMaxPayloadsAMDX\0" // IR(20241, 20)
  "TrackFinishWritingAMDX\0" // IR(20261, 23)
  "PayloadNodeNameAMDX\0" // IR(20284, 20)
  "PayloadNodeBaseIndexAMDX\0" // IR(20304, 25)
  "PayloadNodeSparseArrayAMDX\0" // IR(20329, 27)
  "PayloadNodeArraySizeAMDX\0" // IR(20356, 25)
  "PayloadDispatchIndirectAMDX\0" // IR(20381, 28)
  "ArrayStrideIdEXT\0" // IR(20409, 17)
  "OffsetIdEXT\0" // IR(20426, 12)
  "UTFEncodedKHR\0" // IR(20438, 14)
  "OverrideCoverageNV\0" // IR(20452, 19)
  "PassthroughNV\0" // IR(20471, 14)
  "ViewportRelativeNV\0" // IR(20485, 19)
  "SecondaryViewportRelativeNV\0" // IR(20504, 28)
  "PerPrimitiveEXT\0" // IR(20532, 16)
  "PerPrimitiveNV\0" // IR(20548, 15)
  "PerViewNV\0" // IR(20563, 10)
  "PerTaskNV\0" // IR(20573, 10)
  "PerVertexKHR\0" // IR(20583, 13)
  "PerVertexNV\0" // IR(20596, 12)
  "NonUniform\0" // IR(20608, 11)
  "NonUniformEXT\0" // IR(20619, 14)
  "RestrictPointer\0" // IR(20633, 16)
  "RestrictPointerEXT\0" // IR(20649, 19)
  "AliasedPointer\0" // IR(20668, 15)
  "AliasedPointerEXT\0" // IR(20683, 18)
  "MemberOffsetNV\0" // IR(20701, 15)
  "HitObjectShaderRecordBufferNV\0" // IR(20716, 30)
  "HitObjectShaderRecordBufferEXT\0" // IR(20746, 31)
  "BankNV\0" // IR(20777, 7)
  "BindlessSamplerNV\0" // IR(20784, 18)
  "BindlessImageNV\0" // IR(20802, 16)
  "BoundSamplerNV\0" // IR(20818, 15)
  "BoundImageNV\0" // IR(20833, 13)
  "CooperativeMatrixTransposeEXT\0" // IR(20846, 30)
  "SIMTCallINTEL\0" // IR(20876, 14)
  "ReferencedIndirectlyINTEL\0" // IR(20890, 26)
  "ClobberINTEL\0" // IR(20916, 13)
  "SideEffectsINTEL\0" // IR(20929, 17)
  "VectorComputeVariableINTEL\0" // IR(20946, 27)
  "FuncParamIOKindINTEL\0" // IR(20973, 21)
  "VectorComputeFunctionINTEL\0" // IR(20994, 27)
  "StackCallINTEL\0" // IR(21021, 15)
  "GlobalVariableOffsetINTEL\0" // IR(21036, 26)
  "CounterBuffer\0" // IR(21062, 14)
  "HlslCounterBufferGOOGLE\0" // IR(21076, 24)
  "UserSemantic\0" // IR(21100, 13)
  "HlslSemanticGOOGLE\0" // IR(21113, 19)
  "UserTypeGOOGLE\0" // IR(21132, 15)
  "FunctionRoundingModeINTEL\0" // IR(21147, 26)
  "SPV_OPERAND_TYPE_FPDENORM_MODE\0" // IR(21173, 31)
  "FunctionDenormModeINTEL\0" // IR(21204, 24)
  "RegisterALTERA\0" // IR(21228, 15)
  "RegisterINTEL\0" // IR(21243, 14)
  "MemoryALTERA\0" // IR(21257, 13)
  "MemoryINTEL\0" // IR(21270, 12)
  "NumbanksALTERA\0" // IR(21282, 15)
  "NumbanksINTEL\0" // IR(21297, 14)
  "BankwidthALTERA\0" // IR(21311, 16)
  "BankwidthINTEL\0" // IR(21327, 15)
  "MaxPrivateCopiesALTERA\0" // IR(21342, 23)
  "MaxPrivateCopiesINTEL\0" // IR(21365, 22)
  "SinglepumpALTERA\0" // IR(21387, 17)
  "SinglepumpINTEL\0" // IR(21404, 16)
  "DoublepumpALTERA\0" // IR(21420, 17)
  "DoublepumpINTEL\0" // IR(21437, 16)
  "MaxReplicatesALTERA\0" // IR(21453, 20)
  "MaxReplicatesINTEL\0" // IR(21473, 19)
  "SimpleDualPortALTERA\0" // IR(21492, 21)
  "SimpleDualPortINTEL\0" // IR(21513, 20)
  "MergeALTERA\0" // IR(21533, 12)
  "MergeINTEL\0" // IR(21545, 11)
  "SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER\0" // IR(21556, 42)
  "BankBitsALTERA\0" // IR(21598, 15)
  "BankBitsINTEL\0" // IR(21613, 14)
  "ForcePow2DepthALTERA\0" // IR(21627, 21)
  "ForcePow2DepthINTEL\0" // IR(21648, 20)
  "StridesizeALTERA\0" // IR(21668, 17)
  "StridesizeINTEL\0" // IR(21685, 16)
  "WordsizeALTERA\0" // IR(21701, 15)
  "WordsizeINTEL\0" // IR(21716, 14)
  "TrueDualPortALTERA\0" // IR(21730, 19)
  "TrueDualPortINTEL\0" // IR(21749, 18)
  "BurstCoalesceALTERA\0" // IR(21767, 20)
  "BurstCoalesceINTEL\0" // IR(21787, 19)
  "CacheSizeALTERA\0" // IR(21806, 16)
  "CacheSizeINTEL\0" // IR(21822, 15)
  "DontStaticallyCoalesceALTERA\0" // IR(21837, 29)
  "DontStaticallyCoalesceINTEL\0" // IR(21866, 28)
  "PrefetchALTERA\0" // IR(21894, 15)
  "PrefetchINTEL\0" // IR(21909, 14)
  "StallEnableALTERA\0" // IR(21923, 18)
  "StallEnableINTEL\0" // IR(21941, 17)
  "FuseLoopsInFunctionALTERA\0" // IR(21958, 26)
  "FuseLoopsInFunctionINTEL\0" // IR(21984, 25)
  "MathOpDSPModeALTERA\0" // IR(22009, 20)
  "MathOpDSPModeINTEL\0" // IR(22029, 19)
  "AliasScopeINTEL\0" // IR(22048, 16)
  "NoAliasINTEL\0" // IR(22064, 13)
  "InitiationIntervalALTERA\0" // IR(22077, 25)
  "InitiationIntervalINTEL\0" // IR(22102, 24)
  "MaxConcurrencyALTERA\0" // IR(22126, 21)
  "MaxConcurrencyINTEL\0" // IR(22147, 20)
  "PipelineEnableALTERA\0" // IR(22167, 21)
  "PipelineEnableINTEL\0" // IR(22188, 20)
  "BufferLocationALTERA\0" // IR(22208, 21)
  "BufferLocationINTEL\0" // IR(22229, 20)
  "IOPipeStorageALTERA\0" // IR(22249, 20)
  "IOPipeStorageINTEL\0" // IR(22269, 19)
  "SPV_OPERAND_TYPE_FPOPERATION_MODE\0" // IR(22288, 34)
  "FunctionFloatingPointModeINTEL\0" // IR(22322, 31)
  "SingleElementVectorINTEL\0" // IR(22353, 25)
  "VectorComputeCallableFunctionINTEL\0" // IR(22378, 35)
  "MediaBlockIOINTEL\0" // IR(22413, 18)
  "StallFreeALTERA\0" // IR(22431, 16)
  "StallFreeINTEL\0" // IR(22447, 15)
  "SPV_OPERAND_TYPE_LITERAL_FLOAT\0" // IR(22462, 31)
  "FPMaxErrorDecorationINTEL\0" // IR(22493, 26)
  "LatencyControlLabelALTERA\0" // IR(22519, 26)
  "LatencyControlLabelINTEL\0" // IR(22545, 25)
  "LatencyControlConstraintALTERA\0" // IR(22570, 31)
  "LatencyControlConstraintINTEL\0" // IR(22601, 30)
  "ConduitKernelArgumentALTERA\0" // IR(22631, 28)
  "ConduitKernelArgumentINTEL\0" // IR(22659, 27)
  "RegisterMapKernelArgumentALTERA\0" // IR(22686, 32)
  "RegisterMapKernelArgumentINTEL\0" // IR(22718, 31)
  "MMHostInterfaceAddressWidthALTERA\0" // IR(22749, 34)
  "MMHostInterfaceAddressWidthINTEL\0" // IR(22783, 33)
  "MMHostInterfaceDataWidthALTERA\0" // IR(22816, 31)
  "MMHostInterfaceDataWidthINTEL\0" // IR(22847, 30)
  "MMHostInterfaceLatencyALTERA\0" // IR(22877, 29)
  "MMHostInterfaceLatencyINTEL\0" // IR(22906, 28)
  "SPV_OPERAND_TYPE_ACCESS_QUALIFIER\0" // IR(22934, 34)
  "MMHostInterfaceReadWriteModeALTERA\0" // IR(22968, 35)
  "MMHostInterfaceReadWriteModeINTEL\0" // IR(23003, 34)
  "MMHostInterfaceMaxBurstALTERA\0" // IR(23037, 30)
  "MMHostInterfaceMaxBurstINTEL\0" // IR(23067, 29)
  "MMHostInterfaceWaitRequestALTERA\0" // IR(23096, 33)
  "MMHostInterfaceWaitRequestINTEL\0" // IR(23129, 32)
  "StableKernelArgumentALTERA\0" // IR(23161, 27)
  "StableKernelArgumentINTEL\0" // IR(23188, 26)
  "SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER\0" // IR(23214, 39)
  "HostAccessINTEL\0" // IR(23253, 16)
  "SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER\0" // IR(23269, 47)
  "InitModeALTERA\0" // IR(23316, 15)
  "InitModeINTEL\0" // IR(23331, 14)
  "ImplementInRegisterMapALTERA\0" // IR(23345, 29)
  "ImplementInRegisterMapINTEL\0" // IR(23374, 28)
  "ConditionalINTEL\0" // IR(23402, 17)
  "SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL\0" // IR(23419, 36)
  "CacheControlLoadINTEL\0" // IR(23455, 22)
  "SPV_OPERAND_TYPE_STORE_CACHE_CONTROL\0" // IR(23477, 37)
  "CacheControlStoreINTEL\0" // IR(23514, 23)
  "1D\0" // IR(23537, 3)
  "2D\0" // IR(23540, 3)
  "3D\0" // IR(23543, 3)
  "Cube\0" // IR(23546, 5)
  "Rect\0" // IR(23551, 5)
  "Buffer\0" // IR(23556, 7)
  "SubpassData\0" // IR(23563, 12)
  "TileImageDataEXT\0" // IR(23575, 17)
  "Invocations\0" // IR(23592, 12)
  "SpacingEqual\0" // IR(23604, 13)
  "SpacingFractionalEven\0" // IR(23617, 22)
  "SpacingFractionalOdd\0" // IR(23639, 21)
  "VertexOrderCw\0" // IR(23660, 14)
  "VertexOrderCcw\0" // IR(23674, 15)
  "PixelCenterInteger\0" // IR(23689, 19)
  "OriginUpperLeft\0" // IR(23708, 16)
  "OriginLowerLeft\0" // IR(23724, 16)
  "EarlyFragmentTests\0" // IR(23740, 19)
  "PointMode\0" // IR(23759, 10)
  "Xfb\0" // IR(23769, 4)
  "DepthReplacing\0" // IR(23773, 15)
  "DepthGreater\0" // IR(23788, 13)
  "DepthLess\0" // IR(23801, 10)
  "DepthUnchanged\0" // IR(23811, 15)
  "LocalSize\0" // IR(23826, 10)
  "LocalSizeHint\0" // IR(23836, 14)
  "InputPoints\0" // IR(23850, 12)
  "InputLines\0" // IR(23862, 11)
  "InputLinesAdjacency\0" // IR(23873, 20)
  "Triangles\0" // IR(23893, 10)
  "InputTrianglesAdjacency\0" // IR(23903, 24)
  "Quads\0" // IR(23927, 6)
  "Isolines\0" // IR(23933, 9)
  "OutputVertices\0" // IR(23942, 15)
  "OutputPoints\0" // IR(23957, 13)
  "OutputLineStrip\0" // IR(23970, 16)
  "OutputTriangleStrip\0" // IR(23986, 20)
  "VecTypeHint\0" // IR(24006, 12)
  "ContractionOff\0" // IR(24018, 15)
  "Initializer\0" // IR(24033, 12)
  "Finalizer\0" // IR(24045, 10)
  "SubgroupsPerWorkgroup\0" // IR(24055, 22)
  "SubgroupsPerWorkgroupId\0" // IR(24077, 24)
  "LocalSizeId\0" // IR(24101, 12)
  "LocalSizeHintId\0" // IR(24113, 16)
  "NonCoherentColorAttachmentReadEXT\0" // IR(24129, 34)
  "NonCoherentDepthAttachmentReadEXT\0" // IR(24163, 34)
  "NonCoherentStencilAttachmentReadEXT\0" // IR(24197, 36)
  "SubgroupUniformControlFlowKHR\0" // IR(24233, 30)
  "PostDepthCoverage\0" // IR(24263, 18)
  "NonCoherentTileAttachmentReadQCOM\0" // IR(24281, 34)
  "TileShadingRateQCOM\0" // IR(24315, 20)
  "SubgroupSizeHalfQCOM\0" // IR(24335, 21)
  "SubgroupSizeFullQCOM\0" // IR(24356, 21)
  "EarlyAndLateFragmentTestsAMD\0" // IR(24377, 29)
  "StencilRefReplacingEXT\0" // IR(24406, 23)
  "CoalescingAMDX\0" // IR(24429, 15)
  "IsApiEntryAMDX\0" // IR(24444, 15)
  "MaxNodeRecursionAMDX\0" // IR(24459, 21)
  "StaticNumWorkgroupsAMDX\0" // IR(24480, 24)
  "MaxNumWorkgroupsAMDX\0" // IR(24504, 21)
  "StencilRefUnchangedFrontAMD\0" // IR(24525, 28)
  "StencilRefGreaterFrontAMD\0" // IR(24553, 26)
  "StencilRefLessFrontAMD\0" // IR(24579, 23)
  "StencilRefUnchangedBackAMD\0" // IR(24602, 27)
  "StencilRefGreaterBackAMD\0" // IR(24629, 25)
  "StencilRefLessBackAMD\0" // IR(24654, 22)
  "QuadDerivativesKHR\0" // IR(24676, 19)
  "RequireFullQuadsKHR\0" // IR(24695, 20)
  "SharesInputWithAMDX\0" // IR(24715, 20)
  "ArithmeticPoisonKHR\0" // IR(24735, 20)
  "OutputLinesEXT\0" // IR(24755, 15)
  "OutputLinesNV\0" // IR(24770, 14)
  "OutputPrimitivesEXT\0" // IR(24784, 20)
  "OutputPrimitivesNV\0" // IR(24804, 19)
  "DerivativeGroupQuadsKHR\0" // IR(24823, 24)
  "DerivativeGroupQuadsNV\0" // IR(24847, 23)
  "DerivativeGroupLinearKHR\0" // IR(24870, 25)
  "DerivativeGroupLinearNV\0" // IR(24895, 24)
  "OutputTrianglesEXT\0" // IR(24919, 19)
  "OutputTrianglesNV\0" // IR(24938, 18)
  "PixelInterlockOrderedEXT\0" // IR(24956, 25)
  "PixelInterlockUnorderedEXT\0" // IR(24981, 27)
  "SampleInterlockOrderedEXT\0" // IR(25008, 26)
  "SampleInterlockUnorderedEXT\0" // IR(25034, 28)
  "ShadingRateInterlockOrderedEXT\0" // IR(25062, 31)
  "ShadingRateInterlockUnorderedEXT\0" // IR(25093, 33)
  "EarlyAndLateFragmentTestsEXT\0" // IR(25126, 29)
  "SharedLocalMemorySizeINTEL\0" // IR(25155, 27)
  "RoundingModeRTPINTEL\0" // IR(25182, 21)
  "RoundingModeRTNINTEL\0" // IR(25203, 21)
  "FloatingPointModeALTINTEL\0" // IR(25224, 26)
  "FloatingPointModeIEEEINTEL\0" // IR(25250, 27)
  "MaxWorkgroupSizeINTEL\0" // IR(25277, 22)
  "MaxWorkDimINTEL\0" // IR(25299, 16)
  "NoGlobalOffsetINTEL\0" // IR(25315, 20)
  "NumSIMDWorkitemsINTEL\0" // IR(25335, 22)
  "SchedulerTargetFmaxMhzINTEL\0" // IR(25357, 28)
  "MaximallyReconvergesKHR\0" // IR(25385, 24)
  "FPFastMathDefault\0" // IR(25409, 18)
  "OpacityMicromapIdKHR\0" // IR(25427, 21)
  "StreamingInterfaceINTEL\0" // IR(25448, 24)
  "RegisterMapInterfaceINTEL\0" // IR(25472, 26)
  "NamedBarrierCountINTEL\0" // IR(25498, 23)
  "MaximumRegistersINTEL\0" // IR(25521, 22)
  "MaximumRegistersIdINTEL\0" // IR(25543, 24)
  "SPV_OPERAND_TYPE_NAMED_MAXIMUM_NUMBER_OF_REGISTERS\0" // IR(25567, 51)
  "NamedMaximumRegistersINTEL\0" // IR(25618, 27)
  "Vertex\0" // IR(25645, 7)
  "TessellationControl\0" // IR(25652, 20)
  "TessellationEvaluation\0" // IR(25672, 23)
  "GLCompute\0" // IR(25695, 10)
  "TaskNV\0" // IR(25705, 7)
  "MeshNV\0" // IR(25712, 7)
  "RayGenerationKHR\0" // IR(25719, 17)
  "RayGenerationNV\0" // IR(25736, 16)
  "IntersectionKHR\0" // IR(25752, 16)
  "IntersectionNV\0" // IR(25768, 15)
  "AnyHitKHR\0" // IR(25783, 10)
  "AnyHitNV\0" // IR(25793, 9)
  "ClosestHitKHR\0" // IR(25802, 14)
  "ClosestHitNV\0" // IR(25816, 13)
  "MissKHR\0" // IR(25829, 8)
  "MissNV\0" // IR(25837, 7)
  "CallableKHR\0" // IR(25844, 12)
  "CallableNV\0" // IR(25856, 11)
  "TaskEXT\0" // IR(25867, 8)
  "MeshEXT\0" // IR(25875, 8)
  "Preserve\0" // IR(25883, 9)
  "FlushToZero\0" // IR(25892, 12)
  "BFloat16KHR\0" // IR(25904, 12)
  "Float8E4M3EXT\0" // IR(25916, 14)
  "Float8E5M2EXT\0" // IR(25930, 14)
  "Float6E2M3EXT\0" // IR(25944, 14)
  "Float6E3M2EXT\0" // IR(25958, 14)
  "Float4E2M1EXT\0" // IR(25972, 14)
  "IEEE\0" // IR(25986, 5)
  "ALT\0" // IR(25991, 4)
  "NotNaN\0" // IR(25995, 7)
  "NotInf\0" // IR(26002, 7)
  "NSZ\0" // IR(26009, 4)
  "AllowRecip\0" // IR(26013, 11)
  "Fast\0" // IR(26024, 5)
  "AllowContract\0" // IR(26029, 14)
  "AllowContractFastINTEL\0" // IR(26043, 23)
  "AllowReassoc\0" // IR(26066, 13)
  "AllowReassocINTEL\0" // IR(26079, 18)
  "AllowTransform\0" // IR(26097, 15)
  "RTE\0" // IR(26112, 4)
  "RTZ\0" // IR(26116, 4)
  "RTP\0" // IR(26120, 4)
  "RTN\0" // IR(26124, 4)
  "Vertical2Pixels\0" // IR(26128, 16)
  "Vertical4Pixels\0" // IR(26144, 16)
  "Horizontal2Pixels\0" // IR(26160, 18)
  "Horizontal4Pixels\0" // IR(26178, 18)
  "Inline\0" // IR(26196, 7)
  "DontInline\0" // IR(26203, 11)
  "Pure\0" // IR(26214, 5)
  "Const\0" // IR(26219, 6)
  "Zext\0" // IR(26225, 5)
  "Sext\0" // IR(26230, 5)
  "ByVal\0" // IR(26235, 6)
  "Sret\0" // IR(26241, 5)
  "NoAlias\0" // IR(26246, 8)
  "NoCapture\0" // IR(26254, 10)
  "NoWrite\0" // IR(26264, 8)
  "NoReadWrite\0" // IR(26272, 12)
  "RuntimeAlignedALTERA\0" // IR(26284, 21)
  "RuntimeAlignedINTEL\0" // IR(26305, 20)
  "Gather4x1QCOM\0" // IR(26325, 14)
  "GatherDQCOM\0" // IR(26339, 12)
  "GatherH2QCOM\0" // IR(26351, 13)
  "GatherV2QCOM\0" // IR(26364, 13)
  "Reduce\0" // IR(26377, 7)
  "InclusiveScan\0" // IR(26384, 14)
  "ExclusiveScan\0" // IR(26398, 14)
  "ClusteredReduce\0" // IR(26412, 16)
  "PartitionedReduceEXT\0" // IR(26428, 21)
  "PartitionedReduceNV\0" // IR(26449, 20)
  "PartitionedInclusiveScanEXT\0" // IR(26469, 28)
  "PartitionedInclusiveScanNV\0" // IR(26497, 27)
  "PartitionedExclusiveScanEXT\0" // IR(26524, 28)
  "PartitionedExclusiveScanNV\0" // IR(26552, 27)
  "NoneINTEL\0" // IR(26579, 10)
  "ReadINTEL\0" // IR(26589, 10)
  "WriteINTEL\0" // IR(26599, 11)
  "ReadWriteINTEL\0" // IR(26610, 15)
  "Bias\0" // IR(26625, 5)
  "Lod\0" // IR(26630, 4)
  "Grad\0" // IR(26634, 5)
  "ConstOffset\0" // IR(26639, 12)
  "ConstOffsets\0" // IR(26651, 13)
  "MakeTexelAvailable\0" // IR(26664, 19)
  "MakeTexelAvailableKHR\0" // IR(26683, 22)
  "MakeTexelVisible\0" // IR(26705, 17)
  "MakeTexelVisibleKHR\0" // IR(26722, 20)
  "NonPrivateTexel\0" // IR(26742, 16)
  "NonPrivateTexelKHR\0" // IR(26758, 19)
  "VolatileTexel\0" // IR(26777, 14)
  "VolatileTexelKHR\0" // IR(26791, 17)
  "SignExtend\0" // IR(26808, 11)
  "ZeroExtend\0" // IR(26819, 11)
  "Nontemporal\0" // IR(26830, 12)
  "Offsets\0" // IR(26842, 8)
  "SnormInt8\0" // IR(26850, 10)
  "SnormInt16\0" // IR(26860, 11)
  "UnormInt8\0" // IR(26871, 10)
  "UnormInt16\0" // IR(26881, 11)
  "UnormShort565\0" // IR(26892, 14)
  "UnormShort555\0" // IR(26906, 14)
  "UnormInt101010\0" // IR(26920, 15)
  "SignedInt8\0" // IR(26935, 11)
  "SignedInt16\0" // IR(26946, 12)
  "SignedInt32\0" // IR(26958, 12)
  "UnsignedInt8\0" // IR(26970, 13)
  "UnsignedInt16\0" // IR(26983, 14)
  "UnsignedInt32\0" // IR(26997, 14)
  "HalfFloat\0" // IR(27011, 10)
  "UnormInt24\0" // IR(27021, 11)
  "UnormInt101010_2\0" // IR(27032, 17)
  "UnormInt10X6EXT\0" // IR(27049, 16)
  "UnsignedIntRaw10EXT\0" // IR(27065, 20)
  "UnsignedIntRaw12EXT\0" // IR(27085, 20)
  "UnormInt2_101010EXT\0" // IR(27105, 20)
  "UnsignedInt10X6EXT\0" // IR(27125, 19)
  "UnsignedInt12X4EXT\0" // IR(27144, 19)
  "UnsignedInt14X2EXT\0" // IR(27163, 19)
  "UnormInt12X4EXT\0" // IR(27182, 16)
  "UnormInt14X2EXT\0" // IR(27198, 16)
  "R\0" // IR(27214, 2)
  "A\0" // IR(27216, 2)
  "RG\0" // IR(27218, 3)
  "RA\0" // IR(27221, 3)
  "RGB\0" // IR(27224, 4)
  "RGBA\0" // IR(27228, 5)
  "BGRA\0" // IR(27233, 5)
  "ARGB\0" // IR(27238, 5)
  "Intensity\0" // IR(27243, 10)
  "Luminance\0" // IR(27253, 10)
  "Rx\0" // IR(27263, 3)
  "RGx\0" // IR(27266, 4)
  "RGBx\0" // IR(27270, 5)
  "Depth\0" // IR(27275, 6)
  "DepthStencil\0" // IR(27281, 13)
  "sRGB\0" // IR(27294, 5)
  "sRGBx\0" // IR(27299, 6)
  "sRGBA\0" // IR(27305, 6)
  "sBGRA\0" // IR(27311, 6)
  "ABGR\0" // IR(27317, 5)
  "InitOnDeviceReprogramALTERA\0" // IR(27322, 28)
  "InitOnDeviceReprogramINTEL\0" // IR(27350, 27)
  "InitOnDeviceResetALTERA\0" // IR(27377, 24)
  "InitOnDeviceResetINTEL\0" // IR(27401, 23)
  "NoWait\0" // IR(27424, 7)
  "WaitKernel\0" // IR(27431, 11)
  "WaitWorkGroup\0" // IR(27442, 14)
  "CmdExecTime\0" // IR(27456, 12)
  "MayUsePrintf\0" // IR(27468, 13)
  "Export\0" // IR(27481, 7)
  "Import\0" // IR(27488, 7)
  "LinkOnceODR\0" // IR(27495, 12)
  "WeakAMD\0" // IR(27507, 8)
  "UncachedINTEL\0" // IR(27515, 14)
  "CachedINTEL\0" // IR(27529, 12)
  "StreamingINTEL\0" // IR(27541, 15)
  "InvalidateAfterReadINTEL\0" // IR(27556, 25)
  "ConstCachedINTEL\0" // IR(27581, 17)
  "Unroll\0" // IR(27598, 7)
  "DontUnroll\0" // IR(27605, 11)
  "DependencyInfinite\0" // IR(27616, 19)
  "DependencyLength\0" // IR(27635, 17)
  "MinIterations\0" // IR(27652, 14)
  "MaxIterations\0" // IR(27666, 14)
  "IterationMultiple\0" // IR(27680, 18)
  "PeelCount\0" // IR(27698, 10)
  "PartialCount\0" // IR(27708, 13)
  "DependencyArrayALTERA\0" // IR(27721, 22)
  "DependencyArrayINTEL\0" // IR(27743, 21)
  "LoopCoalesceALTERA\0" // IR(27764, 19)
  "LoopCoalesceINTEL\0" // IR(27783, 18)
  "MaxInterleavingALTERA\0" // IR(27801, 22)
  "MaxInterleavingINTEL\0" // IR(27823, 21)
  "SpeculatedIterationsALTERA\0" // IR(27844, 27)
  "SpeculatedIterationsINTEL\0" // IR(27871, 26)
  "NoFusionALTERA\0" // IR(27897, 15)
  "NoFusionINTEL\0" // IR(27912, 14)
  "LoopCountALTERA\0" // IR(27926, 16)
  "LoopCountINTEL\0" // IR(27942, 15)
  "MaxReinvocationDelayALTERA\0" // IR(27957, 27)
  "MaxReinvocationDelayINTEL\0" // IR(27984, 26)
  "MatrixASignedComponentsINTEL\0" // IR(28010, 29)
  "MatrixBSignedComponentsINTEL\0" // IR(28039, 29)
  "MatrixCBFloat16INTEL\0" // IR(28068, 21)
  "MatrixResultBFloat16INTEL\0" // IR(28089, 26)
  "MatrixAPackedInt8INTEL\0" // IR(28115, 23)
  "MatrixBPackedInt8INTEL\0" // IR(28138, 23)
  "MatrixAPackedInt4INTEL\0" // IR(28161, 23)
  "MatrixBPackedInt4INTEL\0" // IR(28184, 23)
  "MatrixATF32INTEL\0" // IR(28207, 17)
  "MatrixBTF32INTEL\0" // IR(28224, 17)
  "MatrixAPackedFloat16INTEL\0" // IR(28241, 26)
  "MatrixBPackedFloat16INTEL\0" // IR(28267, 26)
  "MatrixAPackedBFloat16INTEL\0" // IR(28293, 27)
  "MatrixBPackedBFloat16INTEL\0" // IR(28320, 27)
  "MatrixAPackedFloat8E4M3INTEL\0" // IR(28347, 29)
  "MatrixBPackedFloat8E4M3INTEL\0" // IR(28376, 29)
  "MatrixAPackedFloat8E5M2INTEL\0" // IR(28405, 29)
  "MatrixBPackedFloat8E5M2INTEL\0" // IR(28434, 29)
  "MatrixAPackedFloat4E2M1INTEL\0" // IR(28463, 29)
  "MatrixBPackedFloat4E2M1INTEL\0" // IR(28492, 29)
  "Aligned\0" // IR(28521, 8)
  "MakePointerAvailable\0" // IR(28529, 21)
  "MakePointerAvailableKHR\0" // IR(28550, 24)
  "MakePointerVisible\0" // IR(28574, 19)
  "MakePointerVisibleKHR\0" // IR(28593, 22)
  "NonPrivatePointer\0" // IR(28615, 18)
  "NonPrivatePointerKHR\0" // IR(28633, 21)
  "AliasScopeINTELMask\0" // IR(28654, 20)
  "NoAliasINTELMask\0" // IR(28674, 17)
  "Simple\0" // IR(28691, 7)
  "GLSL450\0" // IR(28698, 8)
  "OpenCL\0" // IR(28706, 7)
  "Vulkan\0" // IR(28713, 7)
  "VulkanKHR\0" // IR(28720, 10)
  "Relaxed\0" // IR(28730, 8)
  "Acquire\0" // IR(28738, 8)
  "Release\0" // IR(28746, 8)
  "AcquireRelease\0" // IR(28754, 15)
  "SequentiallyConsistent\0" // IR(28769, 23)
  "UniformMemory\0" // IR(28792, 14)
  "SubgroupMemory\0" // IR(28806, 15)
  "WorkgroupMemory\0" // IR(28821, 16)
  "CrossWorkgroupMemory\0" // IR(28837, 21)
  "AtomicCounterMemory\0" // IR(28858, 20)
  "ImageMemory\0" // IR(28878, 12)
  "OutputMemory\0" // IR(28890, 13)
  "OutputMemoryKHR\0" // IR(28903, 16)
  "MakeAvailable\0" // IR(28919, 14)
  "MakeAvailableKHR\0" // IR(28933, 17)
  "MakeVisible\0" // IR(28950, 12)
  "MakeVisibleKHR\0" // IR(28962, 15)
  "AutoINTEL\0" // IR(28977, 10)
  "WRAP\0" // IR(28987, 5)
  "SAT\0" // IR(28992, 4)
  "SAT_ZERO\0" // IR(28996, 9)
  "SAT_SYM\0" // IR(29005, 8)
  "PackedVectorFormat4x8Bit\0" // IR(29013, 25)
  "PackedVectorFormat4x8BitKHR\0" // IR(29038, 28)
  "TRN\0" // IR(29066, 4)
  "TRN_ZERO\0" // IR(29070, 9)
  "RND\0" // IR(29079, 4)
  "RND_ZERO\0" // IR(29083, 9)
  "RND_INF\0" // IR(29092, 8)
  "RND_MIN_INF\0" // IR(29100, 12)
  "RND_CONV\0" // IR(29112, 9)
  "RND_CONV_ODD\0" // IR(29121, 13)
  "RobustnessPerComponentNV\0" // IR(29134, 25)
  "RobustnessPerElementNV\0" // IR(29159, 23)
  "OpaqueKHR\0" // IR(29182, 10)
  "NoOpaqueKHR\0" // IR(29192, 12)
  "TerminateOnFirstHitKHR\0" // IR(29204, 23)
  "SkipClosestHitShaderKHR\0" // IR(29227, 24)
  "CullBackFacingTrianglesKHR\0" // IR(29251, 27)
  "CullFrontFacingTrianglesKHR\0" // IR(29278, 28)
  "CullOpaqueKHR\0" // IR(29306, 14)
  "CullNoOpaqueKHR\0" // IR(29320, 16)
  "SkipTrianglesKHR\0" // IR(29336, 17)
  "SkipBuiltinPrimitivesNV\0" // IR(29353, 24)
  "SkipAABBsKHR\0" // IR(29377, 13)
  "ForceOpacityMicromap2StateKHR\0" // IR(29390, 30)
  "ForceOpacityMicromap2StateEXT\0" // IR(29420, 30)
  "RayQueryCandidateIntersectionTriangleKHR\0" // IR(29450, 41)
  "RayQueryCandidateIntersectionAABBKHR\0" // IR(29491, 37)
  "RayQueryCommittedIntersectionNoneKHR\0" // IR(29528, 37)
  "RayQueryCommittedIntersectionTriangleKHR\0" // IR(29565, 41)
  "RayQueryCommittedIntersectionGeneratedKHR\0" // IR(29606, 42)
  "RayQueryCandidateIntersectionKHR\0" // IR(29648, 33)
  "RayQueryCommittedIntersectionKHR\0" // IR(29681, 33)
  "ClampToEdge\0" // IR(29714, 12)
  "Clamp\0" // IR(29726, 6)
  "Repeat\0" // IR(29732, 7)
  "RepeatMirrored\0" // IR(29739, 15)
  "Nearest\0" // IR(29754, 8)
  "Linear\0" // IR(29762, 7)
  "Unknown\0" // IR(29769, 8)
  "Rgba32f\0" // IR(29777, 8)
  "Rgba16f\0" // IR(29785, 8)
  "R32f\0" // IR(29793, 5)
  "Rgba8\0" // IR(29798, 6)
  "Rgba8Snorm\0" // IR(29804, 11)
  "Rg32f\0" // IR(29815, 6)
  "Rg16f\0" // IR(29821, 6)
  "R11fG11fB10f\0" // IR(29827, 13)
  "R16f\0" // IR(29840, 5)
  "Rgba16\0" // IR(29845, 7)
  "Rgb10A2\0" // IR(29852, 8)
  "Rg16\0" // IR(29860, 5)
  "Rg8\0" // IR(29865, 4)
  "R16\0" // IR(29869, 4)
  "R8\0" // IR(29873, 3)
  "Rgba16Snorm\0" // IR(29876, 12)
  "Rg16Snorm\0" // IR(29888, 10)
  "Rg8Snorm\0" // IR(29898, 9)
  "R16Snorm\0" // IR(29907, 9)
  "R8Snorm\0" // IR(29916, 8)
  "Rgba32i\0" // IR(29924, 8)
  "Rgba16i\0" // IR(29932, 8)
  "Rgba8i\0" // IR(29940, 7)
  "R32i\0" // IR(29947, 5)
  "Rg32i\0" // IR(29952, 6)
  "Rg16i\0" // IR(29958, 6)
  "Rg8i\0" // IR(29964, 5)
  "R16i\0" // IR(29969, 5)
  "R8i\0" // IR(29974, 4)
  "Rgba32ui\0" // IR(29978, 9)
  "Rgba16ui\0" // IR(29987, 9)
  "Rgba8ui\0" // IR(29996, 8)
  "R32ui\0" // IR(30004, 6)
  "Rgb10a2ui\0" // IR(30010, 10)
  "Rg32ui\0" // IR(30020, 7)
  "Rg16ui\0" // IR(30027, 7)
  "Rg8ui\0" // IR(30034, 6)
  "R16ui\0" // IR(30040, 6)
  "R8ui\0" // IR(30046, 5)
  "R64ui\0" // IR(30051, 6)
  "R64i\0" // IR(30057, 5)
  "NV12QCOM\0" // IR(30062, 9)
  "NV12YQCOM\0" // IR(30071, 10)
  "NV12UVQCOM\0" // IR(30081, 11)
  "P010QCOM\0" // IR(30092, 9)
  "P010YQCOM\0" // IR(30101, 10)
  "P010UVQCOM\0" // IR(30111, 11)
  "TP10QCOM\0" // IR(30122, 9)
  "TP10YQCOM\0" // IR(30131, 10)
  "TP10UVQCOM\0" // IR(30141, 11)
  "UNORM_MIPI10QCOM\0" // IR(30152, 17)
  "UNORM_MIPI12QCOM\0" // IR(30169, 17)
  "UNSIGNED_MIPI10QCOM\0" // IR(30186, 20)
  "UNSIGNED_MIPI12QCOM\0" // IR(30206, 20)
  "CompressedRGBAQCOM\0" // IR(30226, 19)
  "CompressedRGBxQCOM\0" // IR(30245, 19)
  "CompressedNV12QCOM\0" // IR(30264, 19)
  "CompressedNV12YQCOM\0" // IR(30283, 20)
  "CompressedNV12UVQCOM\0" // IR(30303, 21)
  "CompressedP010QCOM\0" // IR(30324, 19)
  "CompressedP010YQCOM\0" // IR(30343, 20)
  "CompressedP010UVQCOM\0" // IR(30363, 21)
  "CompressedTP10QCOM\0" // IR(30384, 19)
  "CompressedTP10YQCOM\0" // IR(30403, 20)
  "CompressedTP10UVQCOM\0" // IR(30423, 21)
  "CompressedNV124RQCOM\0" // IR(30444, 21)
  "CompressedNV124RYQCOM\0" // IR(30465, 22)
  "CompressedNV124RUVQCOM\0" // IR(30487, 23)
  "CrossDevice\0" // IR(30510, 12)
  "Device\0" // IR(30522, 7)
  "Workgroup\0" // IR(30529, 10)
  "Subgroup\0" // IR(30539, 9)
  "Invocation\0" // IR(30548, 11)
  "QueueFamily\0" // IR(30559, 12)
  "QueueFamilyKHR\0" // IR(30571, 15)
  "ShaderCallKHR\0" // IR(30586, 14)
  "Flatten\0" // IR(30600, 8)
  "DontFlatten\0" // IR(30608, 12)
  "IdentifierPossibleDuplicates\0" // IR(30620, 29)
  "FlagUnknownPhysicalLayout\0" // IR(30649, 26)
  "ESSL\0" // IR(30675, 5)
  "GLSL\0" // IR(30680, 5)
  "OpenCL_C\0" // IR(30685, 9)
  "OpenCL_CPP\0" // IR(30694, 11)
  "HLSL\0" // IR(30705, 5)
  "CPP_for_OpenCL\0" // IR(30710, 15)
  "SYCL\0" // IR(30725, 5)
  "HERO_C\0" // IR(30730, 7)
  "NZSL\0" // IR(30737, 5)
  "WGSL\0" // IR(30742, 5)
  "Slang\0" // IR(30747, 6)
  "Zig\0" // IR(30753, 4)
  "Rust\0" // IR(30757, 5)
  "Pred\0" // IR(30762, 5)
  "ApilaJai\0" // IR(30767, 9)
  "UniformConstant\0" // IR(30776, 16)
  "Input\0" // IR(30792, 6)
  "Output\0" // IR(30798, 7)
  "CrossWorkgroup\0" // IR(30805, 15)
  "Private\0" // IR(30820, 8)
  "Function\0" // IR(30828, 9)
  "Generic\0" // IR(30837, 8)
  "PushConstant\0" // IR(30845, 13)
  "AtomicCounter\0" // IR(30858, 14)
  "Image\0" // IR(30872, 6)
  "StorageBuffer\0" // IR(30878, 14)
  "TileImageEXT\0" // IR(30892, 13)
  "TileAttachmentQCOM\0" // IR(30905, 19)
  "NodePayloadAMDX\0" // IR(30924, 16)
  "CallableDataKHR\0" // IR(30940, 16)
  "CallableDataNV\0" // IR(30956, 15)
  "IncomingCallableDataKHR\0" // IR(30971, 24)
  "IncomingCallableDataNV\0" // IR(30995, 23)
  "RayPayloadKHR\0" // IR(31018, 14)
  "RayPayloadNV\0" // IR(31032, 13)
  "HitAttributeKHR\0" // IR(31045, 16)
  "HitAttributeNV\0" // IR(31061, 15)
  "IncomingRayPayloadKHR\0" // IR(31076, 22)
  "IncomingRayPayloadNV\0" // IR(31098, 21)
  "ShaderRecordBufferKHR\0" // IR(31119, 22)
  "ShaderRecordBufferNV\0" // IR(31141, 21)
  "PhysicalStorageBuffer\0" // IR(31162, 22)
  "PhysicalStorageBufferEXT\0" // IR(31184, 25)
  "HitObjectAttributeNV\0" // IR(31209, 21)
  "TaskPayloadWorkgroupEXT\0" // IR(31230, 24)
  "HitObjectAttributeEXT\0" // IR(31254, 22)
  "CodeSectionINTEL\0" // IR(31276, 17)
  "DeviceOnlyALTERA\0" // IR(31293, 17)
  "DeviceOnlyINTEL\0" // IR(31310, 16)
  "HostOnlyALTERA\0" // IR(31326, 15)
  "HostOnlyINTEL\0" // IR(31341, 14)
  "WriteThroughINTEL\0" // IR(31355, 18)
  "WriteBackINTEL\0" // IR(31373, 15)
  "TensorView\0" // IR(31388, 11)
  "DecodeFunc\0" // IR(31399, 11)
  "DecodeVectorFunc\0" // IR(31410, 17)
  "Undefined\0" // IR(31427, 10)
  "NoneARM\0" // IR(31437, 8)
  "NontemporalARM\0" // IR(31445, 15)
  "OutOfBoundsValueARM\0" // IR(31460, 20)
  "MakeElementAvailableARM\0" // IR(31480, 24)
  "MakeElementVisibleARM\0" // IR(31504, 22)
  "NonPrivateElementARM\0" // IR(31526, 21)
  "Nop\0" // IR(31547, 4)
  "SPV_OPERAND_TYPE_TYPE_ID\0" // IR(31551, 25)
  "SPV_OPERAND_TYPE_RESULT_ID\0" // IR(31576, 27)
  "Undef\0" // IR(31603, 6)
  "SourceContinued\0" // IR(31609, 16)
  "SPV_OPERAND_TYPE_SOURCE_LANGUAGE\0" // IR(31625, 33)
  "SPV_OPERAND_TYPE_OPTIONAL_ID\0" // IR(31658, 29)
  "SPV_OPERAND_TYPE_OPTIONAL_LITERAL_STRING\0" // IR(31687, 41)
  "Source\0" // IR(31728, 7)
  "SourceExtension\0" // IR(31735, 16)
  "Name\0" // IR(31751, 5)
  "MemberName\0" // IR(31756, 11)
  "String\0" // IR(31767, 7)
  "Line\0" // IR(31774, 5)
  "Extension\0" // IR(31779, 10)
  "ExtInstImport\0" // IR(31789, 14)
  "SPV_OPERAND_TYPE_EXTENSION_INSTRUCTION_NUMBER\0" // IR(31803, 46)
  "ExtInst\0" // IR(31849, 8)
  "SPV_OPERAND_TYPE_ADDRESSING_MODEL\0" // IR(31857, 34)
  "SPV_OPERAND_TYPE_MEMORY_MODEL\0" // IR(31891, 30)
  "MemoryModel\0" // IR(31921, 12)
  "SPV_OPERAND_TYPE_EXECUTION_MODEL\0" // IR(31933, 33)
  "SPV_OPERAND_TYPE_VARIABLE_ID\0" // IR(31966, 29)
  "EntryPoint\0" // IR(31995, 11)
  "SPV_OPERAND_TYPE_EXECUTION_MODE\0" // IR(32006, 32)
  "ExecutionMode\0" // IR(32038, 14)
  "SPV_OPERAND_TYPE_CAPABILITY\0" // IR(32052, 28)
  "Capability\0" // IR(32080, 11)
  "TypeVoid\0" // IR(32091, 9)
  "TypeBool\0" // IR(32100, 9)
  "TypeInt\0" // IR(32109, 8)
  "SPV_OPERAND_TYPE_OPTIONAL_FPENCODING\0" // IR(32117, 37)
  "TypeFloat\0" // IR(32154, 10)
  "TypeVector\0" // IR(32164, 11)
  "TypeMatrix\0" // IR(32175, 11)
  "SPV_OPERAND_TYPE_DIMENSIONALITY\0" // IR(32186, 32)
  "SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT\0" // IR(32218, 38)
  "SPV_OPERAND_TYPE_OPTIONAL_ACCESS_QUALIFIER\0" // IR(32256, 43)
  "TypeImage\0" // IR(32299, 10)
  "TypeSampler\0" // IR(32309, 12)
  "TypeSampledImage\0" // IR(32321, 17)
  "TypeArray\0" // IR(32338, 10)
  "TypeRuntimeArray\0" // IR(32348, 17)
  "TypeStruct\0" // IR(32365, 11)
  "TypeOpaque\0" // IR(32376, 11)
  "SPV_OPERAND_TYPE_STORAGE_CLASS\0" // IR(32387, 31)
  "TypePointer\0" // IR(32418, 12)
  "TypeFunction\0" // IR(32430, 13)
  "TypeEvent\0" // IR(32443, 10)
  "TypeDeviceEvent\0" // IR(32453, 16)
  "TypeReserveId\0" // IR(32469, 14)
  "TypeQueue\0" // IR(32483, 10)
  "TypePipe\0" // IR(32493, 9)
  "TypeForwardPointer\0" // IR(32502, 19)
  "ConstantTrue\0" // IR(32521, 13)
  "ConstantFalse\0" // IR(32534, 14)
  "SPV_OPERAND_TYPE_TYPED_LITERAL_NUMBER\0" // IR(32548, 38)
  "ConstantComposite\0" // IR(32586, 18)
  "SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE\0" // IR(32604, 41)
  "SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE\0" // IR(32645, 37)
  "ConstantSampler\0" // IR(32682, 16)
  "ConstantNull\0" // IR(32698, 13)
  "SpecConstantTrue\0" // IR(32711, 17)
  "SpecConstantFalse\0" // IR(32728, 18)
  "SpecConstant\0" // IR(32746, 13)
  "SpecConstantComposite\0" // IR(32759, 22)
  "SPV_OPERAND_TYPE_SPEC_CONSTANT_OP_NUMBER\0" // IR(32781, 41)
  "SpecConstantOp\0" // IR(32822, 15)
  "SPV_OPERAND_TYPE_FUNCTION_CONTROL\0" // IR(32837, 34)
  "FunctionParameter\0" // IR(32871, 18)
  "FunctionEnd\0" // IR(32889, 12)
  "FunctionCall\0" // IR(32901, 13)
  "Variable\0" // IR(32914, 9)
  "ImageTexelPointer\0" // IR(32923, 18)
  "SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS\0" // IR(32941, 40)
  "Load\0" // IR(32981, 5)
  "Store\0" // IR(32986, 6)
  "CopyMemory\0" // IR(32992, 11)
  "CopyMemorySized\0" // IR(33003, 16)
  "AccessChain\0" // IR(33019, 12)
  "InBoundsAccessChain\0" // IR(33031, 20)
  "PtrAccessChain\0" // IR(33051, 15)
  "ArrayLength\0" // IR(33066, 12)
  "GenericPtrMemSemantics\0" // IR(33078, 23)
  "InBoundsPtrAccessChain\0" // IR(33101, 23)
  "SPV_OPERAND_TYPE_DECORATION\0" // IR(33124, 28)
  "Decorate\0" // IR(33152, 9)
  "MemberDecorate\0" // IR(33161, 15)
  "DecorationGroup\0" // IR(33176, 16)
  "GroupDecorate\0" // IR(33192, 14)
  "SPV_OPERAND_TYPE_VARIABLE_ID_LITERAL_INTEGER\0" // IR(33206, 45)
  "GroupMemberDecorate\0" // IR(33251, 20)
  "VectorExtractDynamic\0" // IR(33271, 21)
  "VectorInsertDynamic\0" // IR(33292, 20)
  "VectorShuffle\0" // IR(33312, 14)
  "CompositeConstruct\0" // IR(33326, 19)
  "CompositeExtract\0" // IR(33345, 17)
  "CompositeInsert\0" // IR(33362, 16)
  "CopyObject\0" // IR(33378, 11)
  "Transpose\0" // IR(33389, 10)
  "SampledImage\0" // IR(33399, 13)
  "SPV_OPERAND_TYPE_OPTIONAL_IMAGE\0" // IR(33412, 32)
  "ImageSampleImplicitLod\0" // IR(33444, 23)
  "SPV_OPERAND_TYPE_IMAGE\0" // IR(33467, 23)
  "ImageSampleExplicitLod\0" // IR(33490, 23)
  "ImageSampleDrefImplicitLod\0" // IR(33513, 27)
  "ImageSampleDrefExplicitLod\0" // IR(33540, 27)
  "ImageSampleProjImplicitLod\0" // IR(33567, 27)
  "ImageSampleProjExplicitLod\0" // IR(33594, 27)
  "ImageSampleProjDrefImplicitLod\0" // IR(33621, 31)
  "ImageSampleProjDrefExplicitLod\0" // IR(33652, 31)
  "ImageFetch\0" // IR(33683, 11)
  "ImageGather\0" // IR(33694, 12)
  "ImageDrefGather\0" // IR(33706, 16)
  "ImageRead\0" // IR(33722, 10)
  "ImageWrite\0" // IR(33732, 11)
  "ImageQueryFormat\0" // IR(33743, 17)
  "ImageQueryOrder\0" // IR(33760, 16)
  "ImageQuerySizeLod\0" // IR(33776, 18)
  "ImageQuerySize\0" // IR(33794, 15)
  "ImageQueryLod\0" // IR(33809, 14)
  "ImageQueryLevels\0" // IR(33823, 17)
  "ImageQuerySamples\0" // IR(33840, 18)
  "ConvertFToU\0" // IR(33858, 12)
  "ConvertFToS\0" // IR(33870, 12)
  "ConvertSToF\0" // IR(33882, 12)
  "ConvertUToF\0" // IR(33894, 12)
  "UConvert\0" // IR(33906, 9)
  "SConvert\0" // IR(33915, 9)
  "FConvert\0" // IR(33924, 9)
  "QuantizeToF16\0" // IR(33933, 14)
  "ConvertPtrToU\0" // IR(33947, 14)
  "SatConvertSToU\0" // IR(33961, 15)
  "SatConvertUToS\0" // IR(33976, 15)
  "ConvertUToPtr\0" // IR(33991, 14)
  "PtrCastToGeneric\0" // IR(34005, 17)
  "GenericCastToPtr\0" // IR(34022, 17)
  "GenericCastToPtrExplicit\0" // IR(34039, 25)
  "Bitcast\0" // IR(34064, 8)
  "SNegate\0" // IR(34072, 8)
  "FNegate\0" // IR(34080, 8)
  "IAdd\0" // IR(34088, 5)
  "FAdd\0" // IR(34093, 5)
  "ISub\0" // IR(34098, 5)
  "FSub\0" // IR(34103, 5)
  "IMul\0" // IR(34108, 5)
  "FMul\0" // IR(34113, 5)
  "UDiv\0" // IR(34118, 5)
  "SDiv\0" // IR(34123, 5)
  "FDiv\0" // IR(34128, 5)
  "UMod\0" // IR(34133, 5)
  "SRem\0" // IR(34138, 5)
  "SMod\0" // IR(34143, 5)
  "FRem\0" // IR(34148, 5)
  "FMod\0" // IR(34153, 5)
  "VectorTimesScalar\0" // IR(34158, 18)
  "MatrixTimesScalar\0" // IR(34176, 18)
  "VectorTimesMatrix\0" // IR(34194, 18)
  "MatrixTimesVector\0" // IR(34212, 18)
  "MatrixTimesMatrix\0" // IR(34230, 18)
  "OuterProduct\0" // IR(34248, 13)
  "Dot\0" // IR(34261, 4)
  "IAddCarry\0" // IR(34265, 10)
  "ISubBorrow\0" // IR(34275, 11)
  "UMulExtended\0" // IR(34286, 13)
  "SMulExtended\0" // IR(34299, 13)
  "Any\0" // IR(34312, 4)
  "All\0" // IR(34316, 4)
  "IsNan\0" // IR(34320, 6)
  "IsInf\0" // IR(34326, 6)
  "IsFinite\0" // IR(34332, 9)
  "IsNormal\0" // IR(34341, 9)
  "SignBitSet\0" // IR(34350, 11)
  "LessOrGreater\0" // IR(34361, 14)
  "Ordered\0" // IR(34375, 8)
  "Unordered\0" // IR(34383, 10)
  "LogicalEqual\0" // IR(34393, 13)
  "LogicalNotEqual\0" // IR(34406, 16)
  "LogicalOr\0" // IR(34422, 10)
  "LogicalAnd\0" // IR(34432, 11)
  "LogicalNot\0" // IR(34443, 11)
  "Select\0" // IR(34454, 7)
  "IEqual\0" // IR(34461, 7)
  "INotEqual\0" // IR(34468, 10)
  "UGreaterThan\0" // IR(34478, 13)
  "SGreaterThan\0" // IR(34491, 13)
  "UGreaterThanEqual\0" // IR(34504, 18)
  "SGreaterThanEqual\0" // IR(34522, 18)
  "ULessThan\0" // IR(34540, 10)
  "SLessThan\0" // IR(34550, 10)
  "ULessThanEqual\0" // IR(34560, 15)
  "SLessThanEqual\0" // IR(34575, 15)
  "FOrdEqual\0" // IR(34590, 10)
  "FUnordEqual\0" // IR(34600, 12)
  "FOrdNotEqual\0" // IR(34612, 13)
  "FUnordNotEqual\0" // IR(34625, 15)
  "FOrdLessThan\0" // IR(34640, 13)
  "FUnordLessThan\0" // IR(34653, 15)
  "FOrdGreaterThan\0" // IR(34668, 16)
  "FUnordGreaterThan\0" // IR(34684, 18)
  "FOrdLessThanEqual\0" // IR(34702, 18)
  "FUnordLessThanEqual\0" // IR(34720, 20)
  "FOrdGreaterThanEqual\0" // IR(34740, 21)
  "FUnordGreaterThanEqual\0" // IR(34761, 23)
  "ShiftRightLogical\0" // IR(34784, 18)
  "ShiftRightArithmetic\0" // IR(34802, 21)
  "ShiftLeftLogical\0" // IR(34823, 17)
  "BitwiseOr\0" // IR(34840, 10)
  "BitwiseXor\0" // IR(34850, 11)
  "BitwiseAnd\0" // IR(34861, 11)
  "Not\0" // IR(34872, 4)
  "BitFieldInsert\0" // IR(34876, 15)
  "BitFieldSExtract\0" // IR(34891, 17)
  "BitFieldUExtract\0" // IR(34908, 17)
  "BitReverse\0" // IR(34925, 11)
  "BitCount\0" // IR(34936, 9)
  "DPdx\0" // IR(34945, 5)
  "DPdy\0" // IR(34950, 5)
  "Fwidth\0" // IR(34955, 7)
  "DPdxFine\0" // IR(34962, 9)
  "DPdyFine\0" // IR(34971, 9)
  "FwidthFine\0" // IR(34980, 11)
  "DPdxCoarse\0" // IR(34991, 11)
  "DPdyCoarse\0" // IR(35002, 11)
  "FwidthCoarse\0" // IR(35013, 13)
  "EmitVertex\0" // IR(35026, 11)
  "EndPrimitive\0" // IR(35037, 13)
  "EmitStreamVertex\0" // IR(35050, 17)
  "EndStreamPrimitive\0" // IR(35067, 19)
  "SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID\0" // IR(35086, 37)
  "ControlBarrier\0" // IR(35123, 15)
  "MemoryBarrier\0" // IR(35138, 14)
  "AtomicLoad\0" // IR(35152, 11)
  "AtomicStore\0" // IR(35163, 12)
  "AtomicExchange\0" // IR(35175, 15)
  "AtomicCompareExchange\0" // IR(35190, 22)
  "AtomicCompareExchangeWeak\0" // IR(35212, 26)
  "AtomicIIncrement\0" // IR(35238, 17)
  "AtomicIDecrement\0" // IR(35255, 17)
  "AtomicIAdd\0" // IR(35272, 11)
  "AtomicISub\0" // IR(35283, 11)
  "AtomicSMin\0" // IR(35294, 11)
  "AtomicUMin\0" // IR(35305, 11)
  "AtomicSMax\0" // IR(35316, 11)
  "AtomicUMax\0" // IR(35327, 11)
  "AtomicAnd\0" // IR(35338, 10)
  "AtomicOr\0" // IR(35348, 9)
  "AtomicXor\0" // IR(35357, 10)
  "Phi\0" // IR(35367, 4)
  "SPV_OPERAND_TYPE_LOOP_CONTROL\0" // IR(35371, 30)
  "LoopMerge\0" // IR(35401, 10)
  "SPV_OPERAND_TYPE_SELECTION_CONTROL\0" // IR(35411, 35)
  "SelectionMerge\0" // IR(35446, 15)
  "Label\0" // IR(35461, 6)
  "Branch\0" // IR(35467, 7)
  "BranchConditional\0" // IR(35474, 18)
  "SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER_ID\0" // IR(35492, 45)
  "Switch\0" // IR(35537, 7)
  "Kill\0" // IR(35544, 5)
  "Return\0" // IR(35549, 7)
  "ReturnValue\0" // IR(35556, 12)
  "Unreachable\0" // IR(35568, 12)
  "LifetimeStart\0" // IR(35580, 14)
  "LifetimeStop\0" // IR(35594, 13)
  "GroupAsyncCopy\0" // IR(35607, 15)
  "GroupWaitEvents\0" // IR(35622, 16)
  "GroupAll\0" // IR(35638, 9)
  "GroupAny\0" // IR(35647, 9)
  "GroupBroadcast\0" // IR(35656, 15)
  "SPV_OPERAND_TYPE_GROUP_OPERATION\0" // IR(35671, 33)
  "GroupIAdd\0" // IR(35704, 10)
  "GroupFAdd\0" // IR(35714, 10)
  "GroupFMin\0" // IR(35724, 10)
  "GroupUMin\0" // IR(35734, 10)
  "GroupSMin\0" // IR(35744, 10)
  "GroupFMax\0" // IR(35754, 10)
  "GroupUMax\0" // IR(35764, 10)
  "GroupSMax\0" // IR(35774, 10)
  "ReadPipe\0" // IR(35784, 9)
  "WritePipe\0" // IR(35793, 10)
  "ReservedReadPipe\0" // IR(35803, 17)
  "ReservedWritePipe\0" // IR(35820, 18)
  "ReserveReadPipePackets\0" // IR(35838, 23)
  "ReserveWritePipePackets\0" // IR(35861, 24)
  "CommitReadPipe\0" // IR(35885, 15)
  "CommitWritePipe\0" // IR(35900, 16)
  "IsValidReserveId\0" // IR(35916, 17)
  "GetNumPipePackets\0" // IR(35933, 18)
  "GetMaxPipePackets\0" // IR(35951, 18)
  "GroupReserveReadPipePackets\0" // IR(35969, 28)
  "GroupReserveWritePipePackets\0" // IR(35997, 29)
  "GroupCommitReadPipe\0" // IR(36026, 20)
  "GroupCommitWritePipe\0" // IR(36046, 21)
  "EnqueueMarker\0" // IR(36067, 14)
  "EnqueueKernel\0" // IR(36081, 14)
  "GetKernelNDrangeSubGroupCount\0" // IR(36095, 30)
  "GetKernelNDrangeMaxSubGroupSize\0" // IR(36125, 32)
  "GetKernelWorkGroupSize\0" // IR(36157, 23)
  "GetKernelPreferredWorkGroupSizeMultiple\0" // IR(36180, 40)
  "RetainEvent\0" // IR(36220, 12)
  "ReleaseEvent\0" // IR(36232, 13)
  "CreateUserEvent\0" // IR(36245, 16)
  "IsValidEvent\0" // IR(36261, 13)
  "SetUserEventStatus\0" // IR(36274, 19)
  "CaptureEventProfilingInfo\0" // IR(36293, 26)
  "GetDefaultQueue\0" // IR(36319, 16)
  "BuildNDRange\0" // IR(36335, 13)
  "ImageSparseSampleImplicitLod\0" // IR(36348, 29)
  "ImageSparseSampleExplicitLod\0" // IR(36377, 29)
  "ImageSparseSampleDrefImplicitLod\0" // IR(36406, 33)
  "ImageSparseSampleDrefExplicitLod\0" // IR(36439, 33)
  "ImageSparseSampleProjImplicitLod\0" // IR(36472, 33)
  "ImageSparseSampleProjExplicitLod\0" // IR(36505, 33)
  "ImageSparseSampleProjDrefImplicitLod\0" // IR(36538, 37)
  "ImageSparseSampleProjDrefExplicitLod\0" // IR(36575, 37)
  "ImageSparseFetch\0" // IR(36612, 17)
  "ImageSparseGather\0" // IR(36629, 18)
  "ImageSparseDrefGather\0" // IR(36647, 22)
  "ImageSparseTexelsResident\0" // IR(36669, 26)
  "NoLine\0" // IR(36695, 7)
  "AtomicFlagTestAndSet\0" // IR(36702, 21)
  "AtomicFlagClear\0" // IR(36723, 16)
  "ImageSparseRead\0" // IR(36739, 16)
  "SizeOf\0" // IR(36755, 7)
  "TypePipeStorage\0" // IR(36762, 16)
  "ConstantPipeStorage\0" // IR(36778, 20)
  "CreatePipeFromPipeStorage\0" // IR(36798, 26)
  "GetKernelLocalSizeForSubgroupCount\0" // IR(36824, 35)
  "GetKernelMaxNumSubgroups\0" // IR(36859, 25)
  "TypeNamedBarrier\0" // IR(36884, 17)
  "NamedBarrierInitialize\0" // IR(36901, 23)
  "MemoryNamedBarrier\0" // IR(36924, 19)
  "ModuleProcessed\0" // IR(36943, 16)
  "ExecutionModeId\0" // IR(36959, 16)
  "DecorateId\0" // IR(36975, 11)
  "GroupNonUniformElect\0" // IR(36986, 21)
  "GroupNonUniformAll\0" // IR(37007, 19)
  "GroupNonUniformAny\0" // IR(37026, 19)
  "GroupNonUniformAllEqual\0" // IR(37045, 24)
  "GroupNonUniformBroadcast\0" // IR(37069, 25)
  "GroupNonUniformBroadcastFirst\0" // IR(37094, 30)
  "GroupNonUniformInverseBallot\0" // IR(37124, 29)
  "GroupNonUniformBallotBitExtract\0" // IR(37153, 32)
  "GroupNonUniformBallotBitCount\0" // IR(37185, 30)
  "GroupNonUniformBallotFindLSB\0" // IR(37215, 29)
  "GroupNonUniformBallotFindMSB\0" // IR(37244, 29)
  "GroupNonUniformShuffleXor\0" // IR(37273, 26)
  "GroupNonUniformShuffleUp\0" // IR(37299, 25)
  "GroupNonUniformShuffleDown\0" // IR(37324, 27)
  "GroupNonUniformIAdd\0" // IR(37351, 20)
  "GroupNonUniformFAdd\0" // IR(37371, 20)
  "GroupNonUniformIMul\0" // IR(37391, 20)
  "GroupNonUniformFMul\0" // IR(37411, 20)
  "GroupNonUniformSMin\0" // IR(37431, 20)
  "GroupNonUniformUMin\0" // IR(37451, 20)
  "GroupNonUniformFMin\0" // IR(37471, 20)
  "GroupNonUniformSMax\0" // IR(37491, 20)
  "GroupNonUniformUMax\0" // IR(37511, 20)
  "GroupNonUniformFMax\0" // IR(37531, 20)
  "GroupNonUniformBitwiseAnd\0" // IR(37551, 26)
  "GroupNonUniformBitwiseOr\0" // IR(37577, 25)
  "GroupNonUniformBitwiseXor\0" // IR(37602, 26)
  "GroupNonUniformLogicalAnd\0" // IR(37628, 26)
  "GroupNonUniformLogicalOr\0" // IR(37654, 25)
  "GroupNonUniformLogicalXor\0" // IR(37679, 26)
  "GroupNonUniformQuadBroadcast\0" // IR(37705, 29)
  "GroupNonUniformQuadSwap\0" // IR(37734, 24)
  "CopyLogical\0" // IR(37758, 12)
  "PtrEqual\0" // IR(37770, 9)
  "PtrNotEqual\0" // IR(37779, 12)
  "PtrDiff\0" // IR(37791, 8)
  "ColorAttachmentReadEXT\0" // IR(37799, 23)
  "DepthAttachmentReadEXT\0" // IR(37822, 23)
  "StencilAttachmentReadEXT\0" // IR(37845, 25)
  "TypeTensorARM\0" // IR(37870, 14)
  "SPV_OPERAND_TYPE_OPTIONAL_TENSOR_OPERANDS\0" // IR(37884, 42)
  "TensorReadARM\0" // IR(37926, 14)
  "TensorWriteARM\0" // IR(37940, 15)
  "TensorQuerySizeARM\0" // IR(37955, 19)
  "GraphConstantARM\0" // IR(37974, 17)
  "GraphEntryPointARM\0" // IR(37991, 19)
  "GraphInputARM\0" // IR(38010, 14)
  "GraphSetOutputARM\0" // IR(38024, 18)
  "GraphEndARM\0" // IR(38042, 12)
  "TypeGraphARM\0" // IR(38054, 13)
  "TerminateInvocation\0" // IR(38067, 20)
  "TypeUntypedPointerKHR\0" // IR(38087, 22)
  "UntypedVariableKHR\0" // IR(38109, 19)
  "UntypedAccessChainKHR\0" // IR(38128, 22)
  "UntypedInBoundsAccessChainKHR\0" // IR(38150, 30)
  "SubgroupFirstInvocationKHR\0" // IR(38180, 27)
  "UntypedPtrAccessChainKHR\0" // IR(38207, 25)
  "UntypedInBoundsPtrAccessChainKHR\0" // IR(38232, 33)
  "UntypedArrayLengthKHR\0" // IR(38265, 22)
  "UntypedPrefetchKHR\0" // IR(38287, 19)
  "FmaKHR\0" // IR(38306, 7)
  "SubgroupAllKHR\0" // IR(38313, 15)
  "SubgroupAnyKHR\0" // IR(38328, 15)
  "SubgroupAllEqualKHR\0" // IR(38343, 20)
  "SubgroupReadInvocationKHR\0" // IR(38363, 26)
  "ExtInstWithForwardRefsKHR\0" // IR(38389, 26)
  "UntypedGroupAsyncCopyKHR\0" // IR(38415, 25)
  "TraceRayKHR\0" // IR(38440, 12)
  "ExecuteCallableKHR\0" // IR(38452, 19)
  "ConvertUToAccelerationStructureKHR\0" // IR(38471, 35)
  "IgnoreIntersectionKHR\0" // IR(38506, 22)
  "TerminateRayKHR\0" // IR(38528, 16)
  "SPV_OPERAND_TYPE_OPTIONAL_PACKED_VECTOR_FORMAT\0" // IR(38544, 47)
  "SDot\0" // IR(38591, 5)
  "SDotKHR\0" // IR(38596, 8)
  "UDot\0" // IR(38604, 5)
  "UDotKHR\0" // IR(38609, 8)
  "SUDot\0" // IR(38617, 6)
  "SUDotKHR\0" // IR(38623, 9)
  "SDotAccSat\0" // IR(38632, 11)
  "SDotAccSatKHR\0" // IR(38643, 14)
  "UDotAccSat\0" // IR(38657, 11)
  "UDotAccSatKHR\0" // IR(38668, 14)
  "SUDotAccSat\0" // IR(38682, 12)
  "SUDotAccSatKHR\0" // IR(38694, 15)
  "TypeCooperativeMatrixKHR\0" // IR(38709, 25)
  "CooperativeMatrixLoadKHR\0" // IR(38734, 25)
  "CooperativeMatrixStoreKHR\0" // IR(38759, 26)
  "SPV_OPERAND_TYPE_OPTIONAL_COOPERATIVE_MATRIX_OPERANDS\0" // IR(38785, 54)
  "CooperativeMatrixMulAddKHR\0" // IR(38839, 27)
  "CooperativeMatrixLengthKHR\0" // IR(38866, 27)
  "ConstantCompositeReplicateEXT\0" // IR(38893, 30)
  "SpecConstantCompositeReplicateEXT\0" // IR(38923, 34)
  "CompositeConstructReplicateEXT\0" // IR(38957, 31)
  "TypeRayQueryKHR\0" // IR(38988, 16)
  "RayQueryInitializeKHR\0" // IR(39004, 22)
  "RayQueryTerminateKHR\0" // IR(39026, 21)
  "RayQueryGenerateIntersectionKHR\0" // IR(39047, 32)
  "RayQueryConfirmIntersectionKHR\0" // IR(39079, 31)
  "RayQueryProceedKHR\0" // IR(39110, 19)
  "RayQueryGetIntersectionTypeKHR\0" // IR(39129, 31)
  "ImageSampleWeightedQCOM\0" // IR(39160, 24)
  "ImageBoxFilterQCOM\0" // IR(39184, 19)
  "ImageBlockMatchSSDQCOM\0" // IR(39203, 23)
  "ImageBlockMatchSADQCOM\0" // IR(39226, 23)
  "BitCastArrayQCOM\0" // IR(39249, 17)
  "ImageBlockMatchWindowSSDQCOM\0" // IR(39266, 29)
  "ImageBlockMatchWindowSADQCOM\0" // IR(39295, 29)
  "ImageBlockMatchGatherSSDQCOM\0" // IR(39324, 29)
  "ImageBlockMatchGatherSADQCOM\0" // IR(39353, 29)
  "SPV_OPERAND_TYPE_ACCESS_SHAPE\0" // IR(39382, 30)
  "ImageVectorReadQCOM\0" // IR(39412, 20)
  "ImageVectorWriteQCOM\0" // IR(39432, 21)
  "CompositeConstructCoopMatQCOM\0" // IR(39453, 30)
  "CompositeExtractCoopMatQCOM\0" // IR(39483, 28)
  "ExtractSubArrayQCOM\0" // IR(39511, 20)
  "ImageGatherQCOM\0" // IR(39531, 16)
  "GroupIAddNonUniformAMD\0" // IR(39547, 23)
  "GroupFAddNonUniformAMD\0" // IR(39570, 23)
  "GroupFMinNonUniformAMD\0" // IR(39593, 23)
  "GroupUMinNonUniformAMD\0" // IR(39616, 23)
  "GroupSMinNonUniformAMD\0" // IR(39639, 23)
  "GroupFMaxNonUniformAMD\0" // IR(39662, 23)
  "GroupUMaxNonUniformAMD\0" // IR(39685, 23)
  "GroupSMaxNonUniformAMD\0" // IR(39708, 23)
  "FragmentMaskFetchAMD\0" // IR(39731, 21)
  "FragmentFetchAMD\0" // IR(39752, 17)
  "ReadClockKHR\0" // IR(39769, 13)
  "AllocateNodePayloadsAMDX\0" // IR(39782, 25)
  "EnqueueNodePayloadsAMDX\0" // IR(39807, 24)
  "TypeNodePayloadArrayAMDX\0" // IR(39831, 25)
  "FinishWritingNodePayloadAMDX\0" // IR(39856, 29)
  "NodePayloadArrayLengthAMDX\0" // IR(39885, 27)
  "IsNodePayloadValidAMDX\0" // IR(39912, 23)
  "ConstantStringAMDX\0" // IR(39935, 19)
  "SpecConstantStringAMDX\0" // IR(39954, 23)
  "GroupNonUniformQuadAllKHR\0" // IR(39977, 26)
  "GroupNonUniformQuadAnyKHR\0" // IR(40003, 26)
  "TypeBufferEXT\0" // IR(40029, 14)
  "BufferPointerEXT\0" // IR(40043, 17)
  "UntypedImageTexelPointerEXT\0" // IR(40060, 28)
  "MemberDecorateIdEXT\0" // IR(40088, 20)
  "ConstantSizeOfEXT\0" // IR(40108, 18)
  "SpecConstantDataKHR\0" // IR(40126, 20)
  "PoisonKHR\0" // IR(40146, 10)
  "FreezeKHR\0" // IR(40156, 10)
  "GetInstanceCustomIndexAtLevelAMDX\0" // IR(40166, 34)
  "GetInstanceIdAtLevelAMDX\0" // IR(40200, 25)
  "GetObjectToWorldAtLevelAMDX\0" // IR(40225, 28)
  "GetWorldToObjectAtLevelAMDX\0" // IR(40253, 28)
  "RayQueryGetIntersectionInstanceLevelAMDX\0" // IR(40281, 41)
  "RayQueryGetIntersectionInstanceCustomIndexAtLevelAMDX\0" // IR(40322, 54)
  "RayQueryGetIntersectionInstanceIdAtLevelAMDX\0" // IR(40376, 45)
  "RayQueryGetIntersectionObjectToWorldAtLevelAMDX\0" // IR(40421, 48)
  "RayQueryGetIntersectionWorldToObjectAtLevelAMDX\0" // IR(40469, 48)
  "HitObjectRecordHitMotionNV\0" // IR(40517, 27)
  "HitObjectRecordHitWithIndexMotionNV\0" // IR(40544, 36)
  "HitObjectRecordMissMotionNV\0" // IR(40580, 28)
  "HitObjectGetWorldToObjectNV\0" // IR(40608, 28)
  "HitObjectGetObjectToWorldNV\0" // IR(40636, 28)
  "HitObjectGetObjectRayDirectionNV\0" // IR(40664, 33)
  "HitObjectGetObjectRayOriginNV\0" // IR(40697, 30)
  "HitObjectTraceRayMotionNV\0" // IR(40727, 26)
  "HitObjectGetShaderRecordBufferHandleNV\0" // IR(40753, 39)
  "HitObjectGetShaderBindingTableRecordIndexNV\0" // IR(40792, 44)
  "HitObjectRecordEmptyNV\0" // IR(40836, 23)
  "HitObjectTraceRayNV\0" // IR(40859, 20)
  "HitObjectRecordHitNV\0" // IR(40879, 21)
  "HitObjectRecordHitWithIndexNV\0" // IR(40900, 30)
  "HitObjectRecordMissNV\0" // IR(40930, 22)
  "HitObjectExecuteShaderNV\0" // IR(40952, 25)
  "HitObjectGetCurrentTimeNV\0" // IR(40977, 26)
  "HitObjectGetAttributesNV\0" // IR(41003, 25)
  "HitObjectGetHitKindNV\0" // IR(41028, 22)
  "HitObjectGetPrimitiveIndexNV\0" // IR(41050, 29)
  "HitObjectGetGeometryIndexNV\0" // IR(41079, 28)
  "HitObjectGetInstanceIdNV\0" // IR(41107, 25)
  "HitObjectGetInstanceCustomIndexNV\0" // IR(41132, 34)
  "HitObjectGetWorldRayDirectionNV\0" // IR(41166, 32)
  "HitObjectGetWorldRayOriginNV\0" // IR(41198, 29)
  "HitObjectGetRayTMaxNV\0" // IR(41227, 22)
  "HitObjectGetRayTMinNV\0" // IR(41249, 22)
  "HitObjectIsEmptyNV\0" // IR(41271, 19)
  "HitObjectIsHitNV\0" // IR(41290, 17)
  "HitObjectIsMissNV\0" // IR(41307, 18)
  "ReorderThreadWithHitObjectNV\0" // IR(41325, 29)
  "ReorderThreadWithHintNV\0" // IR(41354, 24)
  "TypeHitObjectNV\0" // IR(41378, 16)
  "ImageSampleFootprintNV\0" // IR(41394, 23)
  "TypeVectorIdEXT\0" // IR(41417, 16)
  "TypeCooperativeVectorNV\0" // IR(41433, 24)
  "CooperativeVectorMatrixMulNV\0" // IR(41457, 29)
  "CooperativeVectorOuterProductAccumulateNV\0" // IR(41486, 42)
  "CooperativeVectorReduceSumAccumulateNV\0" // IR(41528, 39)
  "CooperativeVectorMatrixMulAddNV\0" // IR(41567, 32)
  "CooperativeMatrixConvertUseEXT\0" // IR(41599, 31)
  "CooperativeMatrixConvertNV\0" // IR(41630, 27)
  "EmitMeshTasksEXT\0" // IR(41657, 17)
  "SetMeshOutputsEXT\0" // IR(41674, 18)
  "GroupNonUniformPartitionEXT\0" // IR(41692, 28)
  "GroupNonUniformPartitionNV\0" // IR(41720, 27)
  "WritePackedPrimitiveIndices4x8NV\0" // IR(41747, 33)
  "FetchMicroTriangleVertexPositionNV\0" // IR(41780, 35)
  "FetchMicroTriangleVertexBarycentricNV\0" // IR(41815, 38)
  "CooperativeVectorLoadNV\0" // IR(41853, 24)
  "CooperativeVectorStoreNV\0" // IR(41877, 25)
  "HitObjectRecordFromQueryEXT\0" // IR(41902, 28)
  "HitObjectRecordMissEXT\0" // IR(41930, 23)
  "HitObjectRecordMissMotionEXT\0" // IR(41953, 29)
  "HitObjectGetIntersectionTriangleVertexPositionsEXT\0" // IR(41982, 51)
  "HitObjectGetRayFlagsEXT\0" // IR(42033, 24)
  "HitObjectSetShaderBindingTableRecordIndexEXT\0" // IR(42057, 45)
  "HitObjectReorderExecuteShaderEXT\0" // IR(42102, 33)
  "HitObjectTraceReorderExecuteEXT\0" // IR(42135, 32)
  "HitObjectTraceMotionReorderExecuteEXT\0" // IR(42167, 38)
  "TypeHitObjectEXT\0" // IR(42205, 17)
  "ReorderThreadWithHintEXT\0" // IR(42222, 25)
  "ReorderThreadWithHitObjectEXT\0" // IR(42247, 30)
  "HitObjectTraceRayEXT\0" // IR(42277, 21)
  "HitObjectTraceRayMotionEXT\0" // IR(42298, 27)
  "HitObjectRecordEmptyEXT\0" // IR(42325, 24)
  "HitObjectExecuteShaderEXT\0" // IR(42349, 26)
  "HitObjectGetCurrentTimeEXT\0" // IR(42375, 27)
  "HitObjectGetAttributesEXT\0" // IR(42402, 26)
  "HitObjectGetHitKindEXT\0" // IR(42428, 23)
  "HitObjectGetPrimitiveIndexEXT\0" // IR(42451, 30)
  "HitObjectGetGeometryIndexEXT\0" // IR(42481, 29)
  "HitObjectGetInstanceIdEXT\0" // IR(42510, 26)
  "HitObjectGetInstanceCustomIndexEXT\0" // IR(42536, 35)
  "HitObjectGetObjectRayOriginEXT\0" // IR(42571, 31)
  "HitObjectGetObjectRayDirectionEXT\0" // IR(42602, 34)
  "HitObjectGetWorldRayDirectionEXT\0" // IR(42636, 33)
  "HitObjectGetWorldRayOriginEXT\0" // IR(42669, 30)
  "HitObjectGetObjectToWorldEXT\0" // IR(42699, 29)
  "HitObjectGetWorldToObjectEXT\0" // IR(42728, 29)
  "HitObjectGetRayTMaxEXT\0" // IR(42757, 23)
  "ReportIntersectionKHR\0" // IR(42780, 22)
  "ReportIntersectionNV\0" // IR(42802, 21)
  "IgnoreIntersectionNV\0" // IR(42823, 21)
  "TerminateRayNV\0" // IR(42844, 15)
  "TraceNV\0" // IR(42859, 8)
  "TraceMotionNV\0" // IR(42867, 14)
  "TraceRayMotionNV\0" // IR(42881, 17)
  "RayQueryGetIntersectionTriangleVertexPositionsKHR\0" // IR(42898, 50)
  "TypeAccelerationStructureKHR\0" // IR(42948, 29)
  "TypeAccelerationStructureNV\0" // IR(42977, 28)
  "ExecuteCallableNV\0" // IR(43005, 18)
  "RayQueryGetIntersectionClusterIdNV\0" // IR(43023, 35)
  "RayQueryGetClusterIdNV\0" // IR(43058, 23)
  "HitObjectGetClusterIdNV\0" // IR(43081, 24)
  "HitObjectGetRayTMinEXT\0" // IR(43105, 23)
  "HitObjectGetShaderBindingTableRecordIndexEXT\0" // IR(43128, 45)
  "HitObjectGetShaderRecordBufferHandleEXT\0" // IR(43173, 40)
  "HitObjectIsEmptyEXT\0" // IR(43213, 20)
  "HitObjectIsHitEXT\0" // IR(43233, 18)
  "HitObjectIsMissEXT\0" // IR(43251, 19)
  "TypeCooperativeMatrixNV\0" // IR(43270, 24)
  "CooperativeMatrixLoadNV\0" // IR(43294, 24)
  "CooperativeMatrixStoreNV\0" // IR(43318, 25)
  "CooperativeMatrixMulAddNV\0" // IR(43343, 26)
  "CooperativeMatrixLengthNV\0" // IR(43369, 26)
  "BeginInvocationInterlockEXT\0" // IR(43395, 28)
  "EndInvocationInterlockEXT\0" // IR(43423, 26)
  "SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE\0" // IR(43449, 43)
  "CooperativeMatrixReduceEXT\0" // IR(43492, 27)
  "CooperativeMatrixReduceNV\0" // IR(43519, 26)
  "SPV_OPERAND_TYPE_MEMORY_ACCESS\0" // IR(43545, 31)
  "SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS\0" // IR(43576, 44)
  "CooperativeMatrixLoadTensorNV\0" // IR(43620, 30)
  "CooperativeMatrixStoreTensorNV\0" // IR(43650, 31)
  "CooperativeMatrixPerElementOpEXT\0" // IR(43681, 33)
  "CooperativeMatrixPerElementOpNV\0" // IR(43714, 32)
  "TypeTensorLayoutNV\0" // IR(43746, 19)
  "TypeTensorViewNV\0" // IR(43765, 17)
  "CreateTensorLayoutNV\0" // IR(43782, 21)
  "TensorLayoutSetDimensionNV\0" // IR(43803, 27)
  "TensorLayoutSetStrideNV\0" // IR(43830, 24)
  "TensorLayoutSliceNV\0" // IR(43854, 20)
  "TensorLayoutSetClampValueNV\0" // IR(43874, 28)
  "CreateTensorViewNV\0" // IR(43902, 19)
  "TensorViewSetDimensionNV\0" // IR(43921, 25)
  "TensorViewSetStrideNV\0" // IR(43946, 22)
  "IsHelperInvocationEXT\0" // IR(43968, 22)
  "TensorViewSetClipNV\0" // IR(43990, 20)
  "TensorLayoutSetBlockSizeNV\0" // IR(44010, 27)
  "TypeCooperativeVectorMatrixEXT\0" // IR(44037, 31)
  "CooperativeMatrixTransposeNV\0" // IR(44068, 29)
  "ConvertUToImageNV\0" // IR(44097, 18)
  "ConvertUToSamplerNV\0" // IR(44115, 20)
  "ConvertImageToUNV\0" // IR(44135, 18)
  "ConvertSamplerToUNV\0" // IR(44153, 20)
  "ConvertUToSampledImageNV\0" // IR(44173, 25)
  "ConvertSampledImageToUNV\0" // IR(44198, 25)
  "SamplerImageAddressingModeNV\0" // IR(44223, 29)
  "SPV_OPERAND_TYPE_OPTIONAL_RAW_ACCESS_CHAIN_OPERANDS\0" // IR(44252, 52)
  "RawAccessChainNV\0" // IR(44304, 17)
  "RayQueryGetIntersectionSpherePositionNV\0" // IR(44321, 40)
  "RayQueryGetIntersectionSphereRadiusNV\0" // IR(44361, 38)
  "RayQueryGetIntersectionLSSPositionsNV\0" // IR(44399, 38)
  "RayQueryGetIntersectionLSSRadiiNV\0" // IR(44437, 34)
  "RayQueryGetIntersectionLSSHitValueNV\0" // IR(44471, 37)
  "HitObjectGetSpherePositionNV\0" // IR(44508, 29)
  "HitObjectGetSphereRadiusNV\0" // IR(44537, 27)
  "HitObjectGetLSSPositionsNV\0" // IR(44564, 27)
  "HitObjectGetLSSRadiiNV\0" // IR(44591, 23)
  "HitObjectIsSphereHitNV\0" // IR(44614, 23)
  "HitObjectIsLSSHitNV\0" // IR(44637, 20)
  "RayQueryIsSphereHitNV\0" // IR(44657, 22)
  "RayQueryIsLSSHitNV\0" // IR(44679, 19)
  "CooperativeVectorMatrixLoadEXT\0" // IR(44698, 31)
  "CooperativeVectorMatrixMulEXT\0" // IR(44729, 30)
  "CooperativeVectorMatrixMulAddEXT\0" // IR(44759, 33)
  "CooperativeVectorOuterProductEXT\0" // IR(44792, 33)
  "CooperativeVectorMatrixAccumulateEXT\0" // IR(44825, 37)
  "SubgroupShuffleDownINTEL\0" // IR(44862, 25)
  "SubgroupShuffleUpINTEL\0" // IR(44887, 23)
  "SubgroupShuffleXorINTEL\0" // IR(44910, 24)
  "SubgroupBlockReadINTEL\0" // IR(44934, 23)
  "SubgroupBlockWriteINTEL\0" // IR(44957, 24)
  "SubgroupImageBlockReadINTEL\0" // IR(44981, 28)
  "SubgroupImageBlockWriteINTEL\0" // IR(45009, 29)
  "SubgroupImageMediaBlockReadINTEL\0" // IR(45038, 33)
  "SubgroupImageMediaBlockWriteINTEL\0" // IR(45071, 34)
  "UCountLeadingZerosINTEL\0" // IR(45105, 24)
  "UCountTrailingZerosINTEL\0" // IR(45129, 25)
  "AbsISubINTEL\0" // IR(45154, 13)
  "AbsUSubINTEL\0" // IR(45167, 13)
  "IAddSatINTEL\0" // IR(45180, 13)
  "UAddSatINTEL\0" // IR(45193, 13)
  "IAverageINTEL\0" // IR(45206, 14)
  "UAverageINTEL\0" // IR(45220, 14)
  "IAverageRoundedINTEL\0" // IR(45234, 21)
  "UAverageRoundedINTEL\0" // IR(45255, 21)
  "ISubSatINTEL\0" // IR(45276, 13)
  "USubSatINTEL\0" // IR(45289, 13)
  "IMul32x16INTEL\0" // IR(45302, 15)
  "UMul32x16INTEL\0" // IR(45317, 15)
  "ConstantFunctionPointerINTEL\0" // IR(45332, 29)
  "FunctionPointerCallINTEL\0" // IR(45361, 25)
  "AsmTargetINTEL\0" // IR(45386, 15)
  "AsmCallINTEL\0" // IR(45401, 13)
  "AtomicFMinEXT\0" // IR(45414, 14)
  "AtomicFMaxEXT\0" // IR(45428, 14)
  "AssumeTrueKHR\0" // IR(45442, 14)
  "ExpectKHR\0" // IR(45456, 10)
  "DecorateString\0" // IR(45466, 15)
  "DecorateStringGOOGLE\0" // IR(45481, 21)
  "MemberDecorateString\0" // IR(45502, 21)
  "MemberDecorateStringGOOGLE\0" // IR(45523, 27)
  "VmeImageINTEL\0" // IR(45550, 14)
  "TypeVmeImageINTEL\0" // IR(45564, 18)
  "TypeAvcImePayloadINTEL\0" // IR(45582, 23)
  "TypeAvcRefPayloadINTEL\0" // IR(45605, 23)
  "TypeAvcSicPayloadINTEL\0" // IR(45628, 23)
  "TypeAvcMcePayloadINTEL\0" // IR(45651, 23)
  "TypeAvcMceResultINTEL\0" // IR(45674, 22)
  "TypeAvcImeResultINTEL\0" // IR(45696, 22)
  "TypeAvcImeResultSingleReferenceStreamoutINTEL\0" // IR(45718, 46)
  "TypeAvcImeResultDualReferenceStreamoutINTEL\0" // IR(45764, 44)
  "TypeAvcImeSingleReferenceStreaminINTEL\0" // IR(45808, 39)
  "TypeAvcImeDualReferenceStreaminINTEL\0" // IR(45847, 37)
  "TypeAvcRefResultINTEL\0" // IR(45884, 22)
  "TypeAvcSicResultINTEL\0" // IR(45906, 22)
  "SubgroupAvcMceGetDefaultInterBaseMultiReferencePenaltyINTEL\0" // IR(45928, 60)
  "SubgroupAvcMceSetInterBaseMultiReferencePenaltyINTEL\0" // IR(45988, 53)
  "SubgroupAvcMceGetDefaultInterShapePenaltyINTEL\0" // IR(46041, 47)
  "SubgroupAvcMceSetInterShapePenaltyINTEL\0" // IR(46088, 40)
  "SubgroupAvcMceGetDefaultInterDirectionPenaltyINTEL\0" // IR(46128, 51)
  "SubgroupAvcMceSetInterDirectionPenaltyINTEL\0" // IR(46179, 44)
  "SubgroupAvcMceGetDefaultIntraLumaShapePenaltyINTEL\0" // IR(46223, 51)
  "SubgroupAvcMceGetDefaultInterMotionVectorCostTableINTEL\0" // IR(46274, 56)
  "SubgroupAvcMceGetDefaultHighPenaltyCostTableINTEL\0" // IR(46330, 50)
  "SubgroupAvcMceGetDefaultMediumPenaltyCostTableINTEL\0" // IR(46380, 52)
  "SubgroupAvcMceGetDefaultLowPenaltyCostTableINTEL\0" // IR(46432, 49)
  "SubgroupAvcMceSetMotionVectorCostFunctionINTEL\0" // IR(46481, 47)
  "SubgroupAvcMceGetDefaultIntraLumaModePenaltyINTEL\0" // IR(46528, 50)
  "SubgroupAvcMceGetDefaultNonDcLumaIntraPenaltyINTEL\0" // IR(46578, 51)
  "SubgroupAvcMceGetDefaultIntraChromaModeBasePenaltyINTEL\0" // IR(46629, 56)
  "SubgroupAvcMceSetAcOnlyHaarINTEL\0" // IR(46685, 33)
  "SubgroupAvcMceSetSourceInterlacedFieldPolarityINTEL\0" // IR(46718, 52)
  "SubgroupAvcMceSetSingleReferenceInterlacedFieldPolarityINTEL\0" // IR(46770, 61)
  "SubgroupAvcMceSetDualReferenceInterlacedFieldPolaritiesINTEL\0" // IR(46831, 61)
  "SubgroupAvcMceConvertToImePayloadINTEL\0" // IR(46892, 39)
  "SubgroupAvcMceConvertToImeResultINTEL\0" // IR(46931, 38)
  "SubgroupAvcMceConvertToRefPayloadINTEL\0" // IR(46969, 39)
  "SubgroupAvcMceConvertToRefResultINTEL\0" // IR(47008, 38)
  "SubgroupAvcMceConvertToSicPayloadINTEL\0" // IR(47046, 39)
  "SubgroupAvcMceConvertToSicResultINTEL\0" // IR(47085, 38)
  "SubgroupAvcMceGetMotionVectorsINTEL\0" // IR(47123, 36)
  "SubgroupAvcMceGetInterDistortionsINTEL\0" // IR(47159, 39)
  "SubgroupAvcMceGetBestInterDistortionsINTEL\0" // IR(47198, 43)
  "SubgroupAvcMceGetInterMajorShapeINTEL\0" // IR(47241, 38)
  "SubgroupAvcMceGetInterMinorShapeINTEL\0" // IR(47279, 38)
  "SubgroupAvcMceGetInterDirectionsINTEL\0" // IR(47317, 38)
  "SubgroupAvcMceGetInterMotionVectorCountINTEL\0" // IR(47355, 45)
  "SubgroupAvcMceGetInterReferenceIdsINTEL\0" // IR(47400, 40)
  "SubgroupAvcMceGetInterReferenceInterlacedFieldPolaritiesINTEL\0" // IR(47440, 62)
  "SubgroupAvcImeInitializeINTEL\0" // IR(47502, 30)
  "SubgroupAvcImeSetSingleReferenceINTEL\0" // IR(47532, 38)
  "SubgroupAvcImeSetDualReferenceINTEL\0" // IR(47570, 36)
  "SubgroupAvcImeRefWindowSizeINTEL\0" // IR(47606, 33)
  "SubgroupAvcImeAdjustRefOffsetINTEL\0" // IR(47639, 35)
  "SubgroupAvcImeConvertToMcePayloadINTEL\0" // IR(47674, 39)
  "SubgroupAvcImeSetMaxMotionVectorCountINTEL\0" // IR(47713, 43)
  "SubgroupAvcImeSetUnidirectionalMixDisableINTEL\0" // IR(47756, 47)
  "SubgroupAvcImeSetEarlySearchTerminationThresholdINTEL\0" // IR(47803, 54)
  "SubgroupAvcImeSetWeightedSadINTEL\0" // IR(47857, 34)
  "SubgroupAvcImeEvaluateWithSingleReferenceINTEL\0" // IR(47891, 47)
  "SubgroupAvcImeEvaluateWithDualReferenceINTEL\0" // IR(47938, 45)
  "SubgroupAvcImeEvaluateWithSingleReferenceStreaminINTEL\0" // IR(47983, 55)
  "SubgroupAvcImeEvaluateWithDualReferenceStreaminINTEL\0" // IR(48038, 53)
  "SubgroupAvcImeEvaluateWithSingleReferenceStreamoutINTEL\0" // IR(48091, 56)
  "SubgroupAvcImeEvaluateWithDualReferenceStreamoutINTEL\0" // IR(48147, 54)
  "SubgroupAvcImeEvaluateWithSingleReferenceStreaminoutINTEL\0" // IR(48201, 58)
  "SubgroupAvcImeEvaluateWithDualReferenceStreaminoutINTEL\0" // IR(48259, 56)
  "SubgroupAvcImeConvertToMceResultINTEL\0" // IR(48315, 38)
  "SubgroupAvcImeGetSingleReferenceStreaminINTEL\0" // IR(48353, 46)
  "SubgroupAvcImeGetDualReferenceStreaminINTEL\0" // IR(48399, 44)
  "SubgroupAvcImeStripSingleReferenceStreamoutINTEL\0" // IR(48443, 49)
  "SubgroupAvcImeStripDualReferenceStreamoutINTEL\0" // IR(48492, 47)
  "SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeMotionVectorsINTEL\0" // IR(48539, 70)
  "SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeDistortionsINTEL\0" // IR(48609, 68)
  "SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeReferenceIdsINTEL\0" // IR(48677, 69)
  "SubgroupAvcImeGetStreamoutDualReferenceMajorShapeMotionVectorsINTEL\0" // IR(48746, 68)
  "SubgroupAvcImeGetStreamoutDualReferenceMajorShapeDistortionsINTEL\0" // IR(48814, 66)
  "SubgroupAvcImeGetStreamoutDualReferenceMajorShapeReferenceIdsINTEL\0" // IR(48880, 67)
  "SubgroupAvcImeGetBorderReachedINTEL\0" // IR(48947, 36)
  "SubgroupAvcImeGetTruncatedSearchIndicationINTEL\0" // IR(48983, 48)
  "SubgroupAvcImeGetUnidirectionalEarlySearchTerminationINTEL\0" // IR(49031, 59)
  "SubgroupAvcImeGetWeightingPatternMinimumMotionVectorINTEL\0" // IR(49090, 58)
  "SubgroupAvcImeGetWeightingPatternMinimumDistortionINTEL\0" // IR(49148, 56)
  "SubgroupAvcFmeInitializeINTEL\0" // IR(49204, 30)
  "SubgroupAvcBmeInitializeINTEL\0" // IR(49234, 30)
  "SubgroupAvcRefConvertToMcePayloadINTEL\0" // IR(49264, 39)
  "SubgroupAvcRefSetBidirectionalMixDisableINTEL\0" // IR(49303, 46)
  "SubgroupAvcRefSetBilinearFilterEnableINTEL\0" // IR(49349, 43)
  "SubgroupAvcRefEvaluateWithSingleReferenceINTEL\0" // IR(49392, 47)
  "SubgroupAvcRefEvaluateWithDualReferenceINTEL\0" // IR(49439, 45)
  "SubgroupAvcRefEvaluateWithMultiReferenceINTEL\0" // IR(49484, 46)
  "SubgroupAvcRefEvaluateWithMultiReferenceInterlacedINTEL\0" // IR(49530, 56)
  "SubgroupAvcRefConvertToMceResultINTEL\0" // IR(49586, 38)
  "SubgroupAvcSicInitializeINTEL\0" // IR(49624, 30)
  "SubgroupAvcSicConfigureSkcINTEL\0" // IR(49654, 32)
  "SubgroupAvcSicConfigureIpeLumaINTEL\0" // IR(49686, 36)
  "SubgroupAvcSicConfigureIpeLumaChromaINTEL\0" // IR(49722, 42)
  "SubgroupAvcSicGetMotionVectorMaskINTEL\0" // IR(49764, 39)
  "SubgroupAvcSicConvertToMcePayloadINTEL\0" // IR(49803, 39)
  "SubgroupAvcSicSetIntraLumaShapePenaltyINTEL\0" // IR(49842, 44)
  "SubgroupAvcSicSetIntraLumaModeCostFunctionINTEL\0" // IR(49886, 48)
  "SubgroupAvcSicSetIntraChromaModeCostFunctionINTEL\0" // IR(49934, 50)
  "SubgroupAvcSicSetBilinearFilterEnableINTEL\0" // IR(49984, 43)
  "SubgroupAvcSicSetSkcForwardTransformEnableINTEL\0" // IR(50027, 48)
  "SubgroupAvcSicSetBlockBasedRawSkipSadINTEL\0" // IR(50075, 43)
  "SubgroupAvcSicEvaluateIpeINTEL\0" // IR(50118, 31)
  "SubgroupAvcSicEvaluateWithSingleReferenceINTEL\0" // IR(50149, 47)
  "SubgroupAvcSicEvaluateWithDualReferenceINTEL\0" // IR(50196, 45)
  "SubgroupAvcSicEvaluateWithMultiReferenceINTEL\0" // IR(50241, 46)
  "SubgroupAvcSicEvaluateWithMultiReferenceInterlacedINTEL\0" // IR(50287, 56)
  "SubgroupAvcSicConvertToMceResultINTEL\0" // IR(50343, 38)
  "SubgroupAvcSicGetIpeLumaShapeINTEL\0" // IR(50381, 35)
  "SubgroupAvcSicGetBestIpeLumaDistortionINTEL\0" // IR(50416, 44)
  "SubgroupAvcSicGetBestIpeChromaDistortionINTEL\0" // IR(50460, 46)
  "SubgroupAvcSicGetPackedIpeLumaModesINTEL\0" // IR(50506, 41)
  "SubgroupAvcSicGetIpeChromaModeINTEL\0" // IR(50547, 36)
  "SubgroupAvcSicGetPackedSkcLumaCountThresholdINTEL\0" // IR(50583, 50)
  "SubgroupAvcSicGetPackedSkcLumaSumThresholdINTEL\0" // IR(50633, 48)
  "SubgroupAvcSicGetInterRawSadsINTEL\0" // IR(50681, 35)
  "SaveMemoryINTEL\0" // IR(50716, 16)
  "RestoreMemoryINTEL\0" // IR(50732, 19)
  "ArbitraryFloatSinCosPiALTERA\0" // IR(50751, 29)
  "ArbitraryFloatSinCosPiINTEL\0" // IR(50780, 28)
  "ArbitraryFloatCastALTERA\0" // IR(50808, 25)
  "ArbitraryFloatCastINTEL\0" // IR(50833, 24)
  "ArbitraryFloatCastFromIntALTERA\0" // IR(50857, 32)
  "ArbitraryFloatCastFromIntINTEL\0" // IR(50889, 31)
  "ArbitraryFloatCastToIntALTERA\0" // IR(50920, 30)
  "ArbitraryFloatCastToIntINTEL\0" // IR(50950, 29)
  "ArbitraryFloatAddALTERA\0" // IR(50979, 24)
  "ArbitraryFloatAddINTEL\0" // IR(51003, 23)
  "ArbitraryFloatSubALTERA\0" // IR(51026, 24)
  "ArbitraryFloatSubINTEL\0" // IR(51050, 23)
  "ArbitraryFloatMulALTERA\0" // IR(51073, 24)
  "ArbitraryFloatMulINTEL\0" // IR(51097, 23)
  "ArbitraryFloatDivALTERA\0" // IR(51120, 24)
  "ArbitraryFloatDivINTEL\0" // IR(51144, 23)
  "ArbitraryFloatGTALTERA\0" // IR(51167, 23)
  "ArbitraryFloatGTINTEL\0" // IR(51190, 22)
  "ArbitraryFloatGEALTERA\0" // IR(51212, 23)
  "ArbitraryFloatGEINTEL\0" // IR(51235, 22)
  "ArbitraryFloatLTALTERA\0" // IR(51257, 23)
  "ArbitraryFloatLTINTEL\0" // IR(51280, 22)
  "ArbitraryFloatLEALTERA\0" // IR(51302, 23)
  "ArbitraryFloatLEINTEL\0" // IR(51325, 22)
  "ArbitraryFloatEQALTERA\0" // IR(51347, 23)
  "ArbitraryFloatEQINTEL\0" // IR(51370, 22)
  "ArbitraryFloatRecipALTERA\0" // IR(51392, 26)
  "ArbitraryFloatRecipINTEL\0" // IR(51418, 25)
  "ArbitraryFloatRSqrtALTERA\0" // IR(51443, 26)
  "ArbitraryFloatRSqrtINTEL\0" // IR(51469, 25)
  "ArbitraryFloatCbrtALTERA\0" // IR(51494, 25)
  "ArbitraryFloatCbrtINTEL\0" // IR(51519, 24)
  "ArbitraryFloatHypotALTERA\0" // IR(51543, 26)
  "ArbitraryFloatHypotINTEL\0" // IR(51569, 25)
  "ArbitraryFloatSqrtALTERA\0" // IR(51594, 25)
  "ArbitraryFloatSqrtINTEL\0" // IR(51619, 24)
  "ArbitraryFloatLogINTEL\0" // IR(51643, 23)
  "ArbitraryFloatLog2INTEL\0" // IR(51666, 24)
  "ArbitraryFloatLog10INTEL\0" // IR(51690, 25)
  "ArbitraryFloatLog1pINTEL\0" // IR(51715, 25)
  "ArbitraryFloatExpINTEL\0" // IR(51740, 23)
  "ArbitraryFloatExp2INTEL\0" // IR(51763, 24)
  "ArbitraryFloatExp10INTEL\0" // IR(51787, 25)
  "ArbitraryFloatExpm1INTEL\0" // IR(51812, 25)
  "ArbitraryFloatSinINTEL\0" // IR(51837, 23)
  "ArbitraryFloatCosINTEL\0" // IR(51860, 23)
  "ArbitraryFloatSinCosINTEL\0" // IR(51883, 26)
  "ArbitraryFloatSinPiINTEL\0" // IR(51909, 25)
  "ArbitraryFloatCosPiINTEL\0" // IR(51934, 25)
  "ArbitraryFloatASinINTEL\0" // IR(51959, 24)
  "ArbitraryFloatASinPiINTEL\0" // IR(51983, 26)
  "ArbitraryFloatACosINTEL\0" // IR(52009, 24)
  "ArbitraryFloatACosPiINTEL\0" // IR(52033, 26)
  "ArbitraryFloatATanINTEL\0" // IR(52059, 24)
  "ArbitraryFloatATanPiINTEL\0" // IR(52083, 26)
  "ArbitraryFloatATan2INTEL\0" // IR(52109, 25)
  "ArbitraryFloatPowINTEL\0" // IR(52134, 23)
  "ArbitraryFloatPowRINTEL\0" // IR(52157, 24)
  "ArbitraryFloatPowNINTEL\0" // IR(52181, 24)
  "LoopControlINTEL\0" // IR(52205, 17)
  "AliasDomainDeclINTEL\0" // IR(52222, 21)
  "AliasScopeDeclINTEL\0" // IR(52243, 20)
  "AliasScopeListDeclINTEL\0" // IR(52263, 24)
  "FixedSqrtALTERA\0" // IR(52287, 16)
  "FixedSqrtINTEL\0" // IR(52303, 15)
  "FixedRecipALTERA\0" // IR(52318, 17)
  "FixedRecipINTEL\0" // IR(52335, 16)
  "FixedRsqrtALTERA\0" // IR(52351, 17)
  "FixedRsqrtINTEL\0" // IR(52368, 16)
  "FixedSinALTERA\0" // IR(52384, 15)
  "FixedSinINTEL\0" // IR(52399, 14)
  "FixedCosALTERA\0" // IR(52413, 15)
  "FixedCosINTEL\0" // IR(52428, 14)
  "FixedSinCosALTERA\0" // IR(52442, 18)
  "FixedSinCosINTEL\0" // IR(52460, 17)
  "FixedSinPiALTERA\0" // IR(52477, 17)
  "FixedSinPiINTEL\0" // IR(52494, 16)
  "FixedCosPiALTERA\0" // IR(52510, 17)
  "FixedCosPiINTEL\0" // IR(52527, 16)
  "FixedSinCosPiALTERA\0" // IR(52543, 20)
  "FixedSinCosPiINTEL\0" // IR(52563, 19)
  "FixedLogALTERA\0" // IR(52582, 15)
  "FixedLogINTEL\0" // IR(52597, 14)
  "FixedExpALTERA\0" // IR(52611, 15)
  "FixedExpINTEL\0" // IR(52626, 14)
  "PtrCastToCrossWorkgroupALTERA\0" // IR(52640, 30)
  "PtrCastToCrossWorkgroupINTEL\0" // IR(52670, 29)
  "CrossWorkgroupCastToPtrALTERA\0" // IR(52699, 30)
  "CrossWorkgroupCastToPtrINTEL\0" // IR(52729, 29)
  "ReadPipeBlockingALTERA\0" // IR(52758, 23)
  "ReadPipeBlockingINTEL\0" // IR(52781, 22)
  "WritePipeBlockingALTERA\0" // IR(52803, 24)
  "WritePipeBlockingINTEL\0" // IR(52827, 23)
  "RayQueryGetRayTMinKHR\0" // IR(52850, 22)
  "RayQueryGetRayFlagsKHR\0" // IR(52872, 23)
  "RayQueryGetIntersectionTKHR\0" // IR(52895, 28)
  "RayQueryGetIntersectionInstanceCustomIndexKHR\0" // IR(52923, 46)
  "RayQueryGetIntersectionInstanceIdKHR\0" // IR(52969, 37)
  "RayQueryGetIntersectionInstanceShaderBindingTableRecordOffsetKHR\0" // IR(53006, 65)
  "RayQueryGetIntersectionGeometryIndexKHR\0" // IR(53071, 40)
  "RayQueryGetIntersectionPrimitiveIndexKHR\0" // IR(53111, 41)
  "RayQueryGetIntersectionBarycentricsKHR\0" // IR(53152, 39)
  "RayQueryGetIntersectionFrontFaceKHR\0" // IR(53191, 36)
  "RayQueryGetIntersectionCandidateAABBOpaqueKHR\0" // IR(53227, 46)
  "RayQueryGetIntersectionObjectRayDirectionKHR\0" // IR(53273, 45)
  "RayQueryGetIntersectionObjectRayOriginKHR\0" // IR(53318, 42)
  "RayQueryGetWorldRayDirectionKHR\0" // IR(53360, 32)
  "RayQueryGetWorldRayOriginKHR\0" // IR(53392, 29)
  "RayQueryGetIntersectionObjectToWorldKHR\0" // IR(53421, 40)
  "RayQueryGetIntersectionWorldToObjectKHR\0" // IR(53461, 40)
  "AtomicFAddEXT\0" // IR(53501, 14)
  "TypeBufferSurfaceINTEL\0" // IR(53515, 23)
  "TypeStructContinuedINTEL\0" // IR(53538, 25)
  "ConstantCompositeContinuedINTEL\0" // IR(53563, 32)
  "SpecConstantCompositeContinuedINTEL\0" // IR(53595, 36)
  "CompositeConstructContinuedINTEL\0" // IR(53631, 33)
  "ConvertFToBF16INTEL\0" // IR(53664, 20)
  "ConvertBF16ToFINTEL\0" // IR(53684, 20)
  "ControlBarrierArriveEXT\0" // IR(53704, 24)
  "ControlBarrierArriveINTEL\0" // IR(53728, 26)
  "ControlBarrierWaitEXT\0" // IR(53754, 22)
  "ControlBarrierWaitINTEL\0" // IR(53776, 24)
  "TaskSequenceCreateALTERA\0" // IR(53800, 25)
  "TaskSequenceCreateINTEL\0" // IR(53825, 24)
  "TaskSequenceAsyncALTERA\0" // IR(53849, 24)
  "TaskSequenceAsyncINTEL\0" // IR(53873, 23)
  "TaskSequenceGetALTERA\0" // IR(53896, 22)
  "TaskSequenceGetINTEL\0" // IR(53918, 21)
  "TaskSequenceReleaseALTERA\0" // IR(53939, 26)
  "TaskSequenceReleaseINTEL\0" // IR(53965, 25)
  "TypeTaskSequenceALTERA\0" // IR(53990, 23)
  "TypeTaskSequenceINTEL\0" // IR(54013, 22)
  "StochasticRoundFToFINTEL\0" // IR(54035, 25)
  "ClampStochasticRoundFToSINTEL\0" // IR(54060, 30)
  "SubgroupBlockPrefetchINTEL\0" // IR(54090, 27)
  "Subgroup2DBlockLoadINTEL\0" // IR(54117, 25)
  "Subgroup2DBlockLoadTransformINTEL\0" // IR(54142, 34)
  "Subgroup2DBlockLoadTransposeINTEL\0" // IR(54176, 34)
  "Subgroup2DBlockPrefetchINTEL\0" // IR(54210, 29)
  "Subgroup2DBlockStoreINTEL\0" // IR(54239, 26)
  "SPV_OPERAND_TYPE_OPTIONAL_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS\0" // IR(54265, 62)
  "BitwiseFunctionINTEL\0" // IR(54327, 21)
  "ConditionalExtensionINTEL\0" // IR(54348, 26)
  "ConditionalEntryPointINTEL\0" // IR(54374, 27)
  "ConditionalCapabilityINTEL\0" // IR(54401, 27)
  "SpecConstantTargetINTEL\0" // IR(54428, 24)
  "SpecConstantArchitectureINTEL\0" // IR(54452, 30)
  "SPV_OPERAND_TYPE_VARIABLE_CAPABILITY\0" // IR(54482, 37)
  "SpecConstantCapabilitiesINTEL\0" // IR(54519, 30)
  "ConditionalCopyObjectINTEL\0" // IR(54549, 27)
  "PredicatedLoadINTEL\0" // IR(54576, 20)
  "PredicatedStoreINTEL\0" // IR(54596, 21)
  "GroupIMulKHR\0" // IR(54617, 13)
  "GroupFMulKHR\0" // IR(54630, 13)
  "GroupBitwiseAndKHR\0" // IR(54643, 19)
  "GroupBitwiseOrKHR\0" // IR(54662, 18)
  "GroupBitwiseXorKHR\0" // IR(54680, 19)
  "GroupLogicalAndKHR\0" // IR(54699, 19)
  "GroupLogicalOrKHR\0" // IR(54718, 18)
  "GroupLogicalXorKHR\0" // IR(54736, 19)
  "ClampConvertFToSINTEL\0" // IR(54755, 22)
  "RoundFToTF32INTEL\0" // IR(54777, 18)
  "MaskedGatherINTEL\0" // IR(54795, 18)
  "MaskedScatterINTEL\0" // IR(54813, 19)
  "ConvertHandleToImageINTEL\0" // IR(54832, 26)
  "ConvertHandleToSamplerINTEL\0" // IR(54858, 28)
  "ConvertHandleToSampledImageINTEL\0" // IR(54886, 33)
  "FDot2MixAcc32VALVE\0" // IR(54919, 19)
  "FDot2MixAcc16VALVE\0" // IR(54938, 19)
  "FDot4MixAcc32VALVE\0" // IR(54957, 19)
  "CALL\0" // IR(54976, 5)
  "MIN_SAD\0" // IR(54981, 8)
  "MIN_SAD_COST\0" // IR(54989, 13)
  "RAW_SAD\0" // IR(55002, 8)
  "DebugInfoNone\0" // IR(55010, 14)
  "DebugCompilationUnit\0" // IR(55024, 21)
  "SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING\0" // IR(55045, 52)
  "DebugTypeBasic\0" // IR(55097, 15)
  "SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS\0" // IR(55112, 34)
  "DebugTypePointer\0" // IR(55146, 17)
  "SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER\0" // IR(55163, 38)
  "DebugTypeQualifier\0" // IR(55201, 19)
  "DebugTypeArray\0" // IR(55220, 15)
  "DebugTypeVector\0" // IR(55235, 16)
  "DebugTypedef\0" // IR(55251, 13)
  "DebugTypeFunction\0" // IR(55264, 18)
  "DebugTypeEnum\0" // IR(55282, 14)
  "SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE\0" // IR(55296, 38)
  "DebugTypeComposite\0" // IR(55334, 19)
  "DebugTypeMember\0" // IR(55353, 16)
  "DebugTypeInheritance\0" // IR(55369, 21)
  "DebugTypePtrToMember\0" // IR(55390, 21)
  "DebugTypeTemplate\0" // IR(55411, 18)
  "DebugTypeTemplateParameter\0" // IR(55429, 27)
  "DebugTypeTemplateTemplateParameter\0" // IR(55456, 35)
  "DebugTypeTemplateParameterPack\0" // IR(55491, 31)
  "DebugGlobalVariable\0" // IR(55522, 20)
  "DebugFunctionDeclaration\0" // IR(55542, 25)
  "DebugFunction\0" // IR(55567, 14)
  "DebugLexicalBlock\0" // IR(55581, 18)
  "DebugLexicalBlockDiscriminator\0" // IR(55599, 31)
  "DebugScope\0" // IR(55630, 11)
  "DebugNoScope\0" // IR(55641, 13)
  "DebugInlinedAt\0" // IR(55654, 15)
  "SPV_OPERAND_TYPE_OPTIONAL_LITERAL_INTEGER\0" // IR(55669, 42)
  "DebugLocalVariable\0" // IR(55711, 19)
  "DebugInlinedVariable\0" // IR(55730, 21)
  "DebugDeclare\0" // IR(55751, 13)
  "DebugValue\0" // IR(55764, 11)
  "SPV_OPERAND_TYPE_DEBUG_OPERATION\0" // IR(55775, 33)
  "DebugOperation\0" // IR(55808, 15)
  "DebugExpression\0" // IR(55823, 16)
  "DebugMacroDef\0" // IR(55839, 14)
  "DebugMacroUndef\0" // IR(55853, 16)
  "Round\0" // IR(55869, 6)
  "RoundEven\0" // IR(55875, 10)
  "Trunc\0" // IR(55885, 6)
  "FAbs\0" // IR(55891, 5)
  "SAbs\0" // IR(55896, 5)
  "FSign\0" // IR(55901, 6)
  "SSign\0" // IR(55907, 6)
  "Floor\0" // IR(55913, 6)
  "Ceil\0" // IR(55919, 5)
  "Fract\0" // IR(55924, 6)
  "Radians\0" // IR(55930, 8)
  "Degrees\0" // IR(55938, 8)
  "Sin\0" // IR(55946, 4)
  "Cos\0" // IR(55950, 4)
  "Tan\0" // IR(55954, 4)
  "Asin\0" // IR(55958, 5)
  "Acos\0" // IR(55963, 5)
  "Atan\0" // IR(55968, 5)
  "Sinh\0" // IR(55973, 5)
  "Cosh\0" // IR(55978, 5)
  "Tanh\0" // IR(55983, 5)
  "Asinh\0" // IR(55988, 6)
  "Acosh\0" // IR(55994, 6)
  "Atanh\0" // IR(56000, 6)
  "Atan2\0" // IR(56006, 6)
  "Pow\0" // IR(56012, 4)
  "Exp\0" // IR(56016, 4)
  "Log\0" // IR(56020, 4)
  "Exp2\0" // IR(56024, 5)
  "Log2\0" // IR(56029, 5)
  "Sqrt\0" // IR(56034, 5)
  "InverseSqrt\0" // IR(56039, 12)
  "Determinant\0" // IR(56051, 12)
  "MatrixInverse\0" // IR(56063, 14)
  "Modf\0" // IR(56077, 5)
  "ModfStruct\0" // IR(56082, 11)
  "FMin\0" // IR(56093, 5)
  "UMin\0" // IR(56098, 5)
  "SMin\0" // IR(56103, 5)
  "FMax\0" // IR(56108, 5)
  "UMax\0" // IR(56113, 5)
  "SMax\0" // IR(56118, 5)
  "FClamp\0" // IR(56123, 7)
  "UClamp\0" // IR(56130, 7)
  "SClamp\0" // IR(56137, 7)
  "FMix\0" // IR(56144, 5)
  "IMix\0" // IR(56149, 5)
  "Step\0" // IR(56154, 5)
  "SmoothStep\0" // IR(56159, 11)
  "Fma\0" // IR(56170, 4)
  "Frexp\0" // IR(56174, 6)
  "FrexpStruct\0" // IR(56180, 12)
  "Ldexp\0" // IR(56192, 6)
  "PackSnorm4x8\0" // IR(56198, 13)
  "PackUnorm4x8\0" // IR(56211, 13)
  "PackSnorm2x16\0" // IR(56224, 14)
  "PackUnorm2x16\0" // IR(56238, 14)
  "PackHalf2x16\0" // IR(56252, 13)
  "PackDouble2x32\0" // IR(56265, 15)
  "UnpackSnorm2x16\0" // IR(56280, 16)
  "UnpackUnorm2x16\0" // IR(56296, 16)
  "UnpackHalf2x16\0" // IR(56312, 15)
  "UnpackSnorm4x8\0" // IR(56327, 15)
  "UnpackUnorm4x8\0" // IR(56342, 15)
  "UnpackDouble2x32\0" // IR(56357, 17)
  "Length\0" // IR(56374, 7)
  "Distance\0" // IR(56381, 9)
  "Cross\0" // IR(56390, 6)
  "Normalize\0" // IR(56396, 10)
  "FaceForward\0" // IR(56406, 12)
  "Reflect\0" // IR(56418, 8)
  "Refract\0" // IR(56426, 8)
  "FindILsb\0" // IR(56434, 9)
  "FindSMsb\0" // IR(56443, 9)
  "FindUMsb\0" // IR(56452, 9)
  "InterpolateAtCentroid\0" // IR(56461, 22)
  "InterpolateAtSample\0" // IR(56483, 20)
  "InterpolateAtOffset\0" // IR(56503, 20)
  "NMin\0" // IR(56523, 5)
  "NMax\0" // IR(56528, 5)
  "NClamp\0" // IR(56533, 7)
  "ArgumentInfo\0" // IR(56540, 13)
  "ArgumentStorageBuffer\0" // IR(56553, 22)
  "ArgumentUniform\0" // IR(56575, 16)
  "ArgumentPodStorageBuffer\0" // IR(56591, 25)
  "ArgumentPodUniform\0" // IR(56616, 19)
  "ArgumentPodPushConstant\0" // IR(56635, 24)
  "ArgumentSampledImage\0" // IR(56659, 21)
  "ArgumentStorageImage\0" // IR(56680, 21)
  "ArgumentSampler\0" // IR(56701, 16)
  "ArgumentWorkgroup\0" // IR(56717, 18)
  "SpecConstantWorkgroupSize\0" // IR(56735, 26)
  "SpecConstantGlobalOffset\0" // IR(56761, 25)
  "SpecConstantWorkDim\0" // IR(56786, 20)
  "PushConstantGlobalOffset\0" // IR(56806, 25)
  "PushConstantEnqueuedLocalSize\0" // IR(56831, 30)
  "PushConstantGlobalSize\0" // IR(56861, 23)
  "PushConstantRegionOffset\0" // IR(56884, 25)
  "PushConstantNumWorkgroups\0" // IR(56909, 26)
  "PushConstantRegionGroupOffset\0" // IR(56935, 30)
  "ConstantDataStorageBuffer\0" // IR(56965, 26)
  "ConstantDataUniform\0" // IR(56991, 20)
  "PropertyRequiredWorkgroupSize\0" // IR(57011, 30)
  "SpecConstantSubgroupMaxSize\0" // IR(57041, 28)
  "ArgumentPointerPushConstant\0" // IR(57069, 28)
  "ArgumentPointerUniform\0" // IR(57097, 23)
  "ProgramScopeVariablesStorageBuffer\0" // IR(57120, 35)
  "ProgramScopeVariablePointerRelocation\0" // IR(57155, 38)
  "ImageArgumentInfoChannelOrderPushConstant\0" // IR(57193, 42)
  "ImageArgumentInfoChannelDataTypePushConstant\0" // IR(57235, 45)
  "ImageArgumentInfoChannelOrderUniform\0" // IR(57280, 37)
  "ImageArgumentInfoChannelDataTypeUniform\0" // IR(57317, 40)
  "ArgumentStorageTexelBuffer\0" // IR(57357, 27)
  "ArgumentUniformTexelBuffer\0" // IR(57384, 27)
  "ConstantDataPointerPushConstant\0" // IR(57411, 32)
  "ProgramScopeVariablePointerPushConstant\0" // IR(57443, 40)
  "PrintfInfo\0" // IR(57483, 11)
  "PrintfBufferStorageBuffer\0" // IR(57494, 26)
  "PrintfBufferPointerPushConstant\0" // IR(57520, 32)
  "NormalizedSamplerMaskPushConstant\0" // IR(57552, 34)
  "WorkgroupVariableSize\0" // IR(57586, 22)
  "DebugPrintf\0" // IR(57608, 12)
  "DebugGraph\0" // IR(57620, 11)
  "DebugTensor\0" // IR(57631, 12)
  "DebugImportedEntity\0" // IR(57643, 20)
  "DebugSource\0" // IR(57663, 12)
  "DebugFunctionDefinition\0" // IR(57675, 24)
  "DebugSourceContinued\0" // IR(57699, 21)
  "DebugLine\0" // IR(57720, 10)
  "DebugNoLine\0" // IR(57730, 12)
  "DebugBuildIdentifier\0" // IR(57742, 21)
  "DebugStoragePath\0" // IR(57763, 17)
  "DebugEntryPoint\0" // IR(57780, 16)
  "DebugTypeMatrix\0" // IR(57796, 16)
  "DebugTypeVectorIdEXT\0" // IR(57812, 21)
  "DebugTypeCooperativeMatrixKHR\0" // IR(57833, 30)
  "Configuration\0" // IR(57863, 14)
  "StartCounter\0" // IR(57877, 13)
  "StopCounter\0" // IR(57890, 12)
  "PushConstants\0" // IR(57902, 14)
  "SpecializationMapEntry\0" // IR(57916, 23)
  "DescriptorSetBuffer\0" // IR(57939, 20)
  "DescriptorSetImage\0" // IR(57959, 19)
  "DescriptorSetSampler\0" // IR(57978, 21)
  "SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING\0" // IR(57999, 63)
  "SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS\0" // IR(58062, 45)
  "SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER\0" // IR(58107, 49)
  "SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE\0" // IR(58156, 49)
  "SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION\0" // IR(58205, 44)
  "SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY\0" // IR(58249, 50)
  "DebugModuleINTEL\0" // IR(58299, 17)
  "acos\0" // IR(58316, 5)
  "acosh\0" // IR(58321, 6)
  "acospi\0" // IR(58327, 7)
  "asin\0" // IR(58334, 5)
  "asinh\0" // IR(58339, 6)
  "asinpi\0" // IR(58345, 7)
  "atan\0" // IR(58352, 5)
  "atan2\0" // IR(58357, 6)
  "atanh\0" // IR(58363, 6)
  "atanpi\0" // IR(58369, 7)
  "atan2pi\0" // IR(58376, 8)
  "cbrt\0" // IR(58384, 5)
  "ceil\0" // IR(58389, 5)
  "copysign\0" // IR(58394, 9)
  "cos\0" // IR(58403, 4)
  "cosh\0" // IR(58407, 5)
  "cospi\0" // IR(58412, 6)
  "erfc\0" // IR(58418, 5)
  "erf\0" // IR(58423, 4)
  "exp\0" // IR(58427, 4)
  "exp2\0" // IR(58431, 5)
  "exp10\0" // IR(58436, 6)
  "expm1\0" // IR(58442, 6)
  "fabs\0" // IR(58448, 5)
  "fdim\0" // IR(58453, 5)
  "floor\0" // IR(58458, 6)
  "fma\0" // IR(58464, 4)
  "fmax\0" // IR(58468, 5)
  "fmin\0" // IR(58473, 5)
  "fmod\0" // IR(58478, 5)
  "fract\0" // IR(58483, 6)
  "frexp\0" // IR(58489, 6)
  "hypot\0" // IR(58495, 6)
  "ilogb\0" // IR(58501, 6)
  "ldexp\0" // IR(58507, 6)
  "lgamma\0" // IR(58513, 7)
  "lgamma_r\0" // IR(58520, 9)
  "log\0" // IR(58529, 4)
  "log2\0" // IR(58533, 5)
  "log10\0" // IR(58538, 6)
  "log1p\0" // IR(58544, 6)
  "logb\0" // IR(58550, 5)
  "mad\0" // IR(58555, 4)
  "maxmag\0" // IR(58559, 7)
  "minmag\0" // IR(58566, 7)
  "modf\0" // IR(58573, 5)
  "nan\0" // IR(58578, 4)
  "nextafter\0" // IR(58582, 10)
  "pow\0" // IR(58592, 4)
  "pown\0" // IR(58596, 5)
  "powr\0" // IR(58601, 5)
  "remainder\0" // IR(58606, 10)
  "remquo\0" // IR(58616, 7)
  "rint\0" // IR(58623, 5)
  "rootn\0" // IR(58628, 6)
  "round\0" // IR(58634, 6)
  "rsqrt\0" // IR(58640, 6)
  "sin\0" // IR(58646, 4)
  "sincos\0" // IR(58650, 7)
  "sinh\0" // IR(58657, 5)
  "sinpi\0" // IR(58662, 6)
  "sqrt\0" // IR(58668, 5)
  "tan\0" // IR(58673, 4)
  "tanh\0" // IR(58677, 5)
  "tanpi\0" // IR(58682, 6)
  "tgamma\0" // IR(58688, 7)
  "trunc\0" // IR(58695, 6)
  "half_cos\0" // IR(58701, 9)
  "half_divide\0" // IR(58710, 12)
  "half_exp\0" // IR(58722, 9)
  "half_exp2\0" // IR(58731, 10)
  "half_exp10\0" // IR(58741, 11)
  "half_log\0" // IR(58752, 9)
  "half_log2\0" // IR(58761, 10)
  "half_log10\0" // IR(58771, 11)
  "half_powr\0" // IR(58782, 10)
  "half_recip\0" // IR(58792, 11)
  "half_rsqrt\0" // IR(58803, 11)
  "half_sin\0" // IR(58814, 9)
  "half_sqrt\0" // IR(58823, 10)
  "half_tan\0" // IR(58833, 9)
  "native_cos\0" // IR(58842, 11)
  "native_divide\0" // IR(58853, 14)
  "native_exp\0" // IR(58867, 11)
  "native_exp2\0" // IR(58878, 12)
  "native_exp10\0" // IR(58890, 13)
  "native_log\0" // IR(58903, 11)
  "native_log2\0" // IR(58914, 12)
  "native_log10\0" // IR(58926, 13)
  "native_powr\0" // IR(58939, 12)
  "native_recip\0" // IR(58951, 13)
  "native_rsqrt\0" // IR(58964, 13)
  "native_sin\0" // IR(58977, 11)
  "native_sqrt\0" // IR(58988, 12)
  "native_tan\0" // IR(59000, 11)
  "fclamp\0" // IR(59011, 7)
  "degrees\0" // IR(59018, 8)
  "fmax_common\0" // IR(59026, 12)
  "fmin_common\0" // IR(59038, 12)
  "mix\0" // IR(59050, 4)
  "radians\0" // IR(59054, 8)
  "step\0" // IR(59062, 5)
  "smoothstep\0" // IR(59067, 11)
  "sign\0" // IR(59078, 5)
  "cross\0" // IR(59083, 6)
  "distance\0" // IR(59089, 9)
  "length\0" // IR(59098, 7)
  "normalize\0" // IR(59105, 10)
  "fast_distance\0" // IR(59115, 14)
  "fast_length\0" // IR(59129, 12)
  "fast_normalize\0" // IR(59141, 15)
  "s_abs\0" // IR(59156, 6)
  "s_abs_diff\0" // IR(59162, 11)
  "s_add_sat\0" // IR(59173, 10)
  "u_add_sat\0" // IR(59183, 10)
  "s_hadd\0" // IR(59193, 7)
  "u_hadd\0" // IR(59200, 7)
  "s_rhadd\0" // IR(59207, 8)
  "u_rhadd\0" // IR(59215, 8)
  "s_clamp\0" // IR(59223, 8)
  "u_clamp\0" // IR(59231, 8)
  "clz\0" // IR(59239, 4)
  "ctz\0" // IR(59243, 4)
  "s_mad_hi\0" // IR(59247, 9)
  "u_mad_sat\0" // IR(59256, 10)
  "s_mad_sat\0" // IR(59266, 10)
  "s_max\0" // IR(59276, 6)
  "u_max\0" // IR(59282, 6)
  "s_min\0" // IR(59288, 6)
  "u_min\0" // IR(59294, 6)
  "s_mul_hi\0" // IR(59300, 9)
  "rotate\0" // IR(59309, 7)
  "s_sub_sat\0" // IR(59316, 10)
  "u_sub_sat\0" // IR(59326, 10)
  "u_upsample\0" // IR(59336, 11)
  "s_upsample\0" // IR(59347, 11)
  "popcount\0" // IR(59358, 9)
  "s_mad24\0" // IR(59367, 8)
  "u_mad24\0" // IR(59375, 8)
  "s_mul24\0" // IR(59383, 8)
  "u_mul24\0" // IR(59391, 8)
  "vloadn\0" // IR(59399, 7)
  "vstoren\0" // IR(59406, 8)
  "vload_half\0" // IR(59414, 11)
  "vload_halfn\0" // IR(59425, 12)
  "vstore_half\0" // IR(59437, 12)
  "vstore_half_r\0" // IR(59449, 14)
  "vstore_halfn\0" // IR(59463, 13)
  "vstore_halfn_r\0" // IR(59476, 15)
  "vloada_halfn\0" // IR(59491, 13)
  "vstorea_halfn\0" // IR(59504, 14)
  "vstorea_halfn_r\0" // IR(59518, 16)
  "shuffle\0" // IR(59534, 8)
  "shuffle2\0" // IR(59542, 9)
  "printf\0" // IR(59551, 7)
  "prefetch\0" // IR(59558, 9)
  "bitselect\0" // IR(59567, 10)
  "select\0" // IR(59577, 7)
  "u_abs\0" // IR(59584, 6)
  "u_abs_diff\0" // IR(59590, 11)
  "u_mul_hi\0" // IR(59601, 9)
  "u_mad_hi\0" // IR(59610, 9)
  "CubeFaceIndexAMD\0" // IR(59619, 17)
  "CubeFaceCoordAMD\0" // IR(59636, 17)
  "TimeAMD\0" // IR(59653, 8)
  "SwizzleInvocationsAMD\0" // IR(59661, 22)
  "SwizzleInvocationsMaskedAMD\0" // IR(59683, 28)
  "WriteInvocationAMD\0" // IR(59711, 19)
  "MbcntAMD\0" // IR(59730, 9)
  "InterpolateAtVertexAMD\0" // IR(59739, 23)
  "FMin3AMD\0" // IR(59762, 9)
  "UMin3AMD\0" // IR(59771, 9)
  "SMin3AMD\0" // IR(59780, 9)
  "FMax3AMD\0" // IR(59789, 9)
  "UMax3AMD\0" // IR(59798, 9)
  "SMax3AMD\0" // IR(59807, 9)
  "FMid3AMD\0" // IR(59816, 9)
  "UMid3AMD\0" // IR(59825, 9)
  "SMid3AMD\0" // IR(59834, 9)
  "ARGMAX\0" // IR(59843, 7)
  "AVG_POOL2D\0" // IR(59850, 11)
  "CONV2D\0" // IR(59861, 7)
  "CONV3D\0" // IR(59868, 7)
  "DEPTHWISE_CONV2D\0" // IR(59875, 17)
  "FFT2D\0" // IR(59892, 6)
  "MATMUL\0" // IR(59898, 7)
  "MAX_POOL2D\0" // IR(59905, 11)
  "RFFT2D\0" // IR(59916, 7)
  "TRANSPOSE_CONV2D\0" // IR(59923, 17)
  "CLAMP\0" // IR(59940, 6)
  "ERF\0" // IR(59946, 4)
  "SIGMOID\0" // IR(59950, 8)
  "TANH\0" // IR(59958, 5)
  "ADD\0" // IR(59963, 4)
  "ARITHMETIC_RIGHT_SHIFT\0" // IR(59967, 23)
  "BITWISE_AND\0" // IR(59990, 12)
  "BITWISE_OR\0" // IR(60002, 11)
  "BITWISE_XOR\0" // IR(60013, 12)
  "INTDIV\0" // IR(60025, 7)
  "LOGICAL_AND\0" // IR(60032, 12)
  "LOGICAL_LEFT_SHIFT\0" // IR(60044, 19)
  "LOGICAL_RIGHT_SHIFT\0" // IR(60063, 20)
  "LOGICAL_OR\0" // IR(60083, 11)
  "LOGICAL_XOR\0" // IR(60094, 12)
  "MAXIMUM\0" // IR(60106, 8)
  "MINIMUM\0" // IR(60114, 8)
  "MUL\0" // IR(60122, 4)
  "POW\0" // IR(60126, 4)
  "SUB\0" // IR(60130, 4)
  "TABLE\0" // IR(60134, 6)
  "ABS\0" // IR(60140, 4)
  "BITWISE_NOT\0" // IR(60144, 12)
  "CEIL\0" // IR(60156, 5)
  "CLZ\0" // IR(60161, 4)
  "COS\0" // IR(60165, 4)
  "EXP\0" // IR(60169, 4)
  "FLOOR\0" // IR(60173, 6)
  "LOG\0" // IR(60179, 4)
  "LOGICAL_NOT\0" // IR(60183, 12)
  "NEGATE\0" // IR(60195, 7)
  "RECIPROCAL\0" // IR(60202, 11)
  "RSQRT\0" // IR(60213, 6)
  "SIN\0" // IR(60219, 4)
  "SELECT\0" // IR(60223, 7)
  "EQUAL\0" // IR(60230, 6)
  "GREATER\0" // IR(60236, 8)
  "GREATER_EQUAL\0" // IR(60244, 14)
  "REDUCE_ALL\0" // IR(60258, 11)
  "REDUCE_ANY\0" // IR(60269, 11)
  "REDUCE_MAX\0" // IR(60280, 11)
  "REDUCE_MIN\0" // IR(60291, 11)
  "REDUCE_PRODUCT\0" // IR(60302, 15)
  "REDUCE_SUM\0" // IR(60317, 11)
  "CONCAT\0" // IR(60328, 7)
  "PAD\0" // IR(60335, 4)
  "RESHAPE\0" // IR(60339, 8)
  "REVERSE\0" // IR(60347, 8)
  "SLICE\0" // IR(60355, 6)
  "TILE\0" // IR(60361, 5)
  "TRANSPOSE\0" // IR(60366, 10)
  "GATHER\0" // IR(60376, 7)
  "SCATTER\0" // IR(60383, 8)
  "RESIZE\0" // IR(60391, 7)
  "CAST\0" // IR(60398, 5)
  "RESCALE\0" // IR(60403, 8)
;

// Array of IndexRanges, where each represents a string by referencing
// the kStrings table.
// This array contains all sequences of alias strings used in the grammar.
// This table is referenced by an IndexRange elsewhere, i.e. by the 'aliases'
// field of an instruction or operand description.
static const IndexRange kAliasSpans[] = {
  IR(6490, 27), // 0 PhysicalStorageBuffer64EXT
  IR(7401, 18), // 1 SubgroupEqMaskKHR
  IR(7456, 18), // 2 SubgroupGeMaskKHR
  IR(7489, 18), // 3 SubgroupGtMaskKHR
  IR(7522, 18), // 4 SubgroupLeMaskKHR
  IR(7555, 18), // 5 SubgroupLtMaskKHR
  IR(8529, 12), // 6 BaryCoordNV
  IR(8584, 19), // 7 BaryCoordNoPerspNV
  IR(8615, 15), // 8 FragmentSizeNV
  IR(8672, 22), // 9 InvocationsPerPixelNV
  IR(8800, 11), // 10 LaunchIdNV
  IR(8825, 13), // 11 LaunchSizeNV
  IR(8856, 17), // 12 WorldRayOriginNV
  IR(8894, 20), // 13 WorldRayDirectionNV
  IR(8933, 18), // 14 ObjectRayOriginNV
  IR(8973, 21), // 15 ObjectRayDirectionNV
  IR(9005, 10), // 16 RayTminNV
  IR(9026, 10), // 17 RayTmaxNV
  IR(9059, 22), // 18 InstanceCustomIndexNV
  IR(9098, 16), // 19 ObjectToWorldNV
  IR(9131, 16), // 20 WorldToObjectNV
  IR(9165, 10), // 21 HitKindNV
  IR(9396, 19), // 22 IncomingRayFlagsNV
  IR(9835, 24), // 23 DeviceBarrierValidINTEL
  IR(11318, 28), // 24 StorageUniformBufferBlock16
  IR(11381, 17), // 25 StorageUniform16
  IR(12432, 27), // 26 ShaderViewportIndexLayerNV
  IR(12476, 22), // 27 FragmentBarycentricNV
  IR(12529, 30), // 28 ComputeDerivativeGroupQuadsNV
  IR(12559, 14), // 29 ShadingRateNV
  IR(12603, 29), // 30 GroupNonUniformPartitionedNV
  IR(12649, 20), // 31 ShaderNonUniformEXT
  IR(12692, 26), // 32 RuntimeDescriptorArrayEXT
  IR(12754, 39), // 33 InputAttachmentArrayDynamicIndexingEXT
  IR(12832, 42), // 34 UniformTexelBufferArrayDynamicIndexingEXT
  IR(12913, 42), // 35 StorageTexelBufferArrayDynamicIndexingEXT
  IR(12992, 40), // 36 UniformBufferArrayNonUniformIndexingEXT
  IR(13068, 39), // 37 SampledImageArrayNonUniformIndexingEXT
  IR(13144, 40), // 38 StorageBufferArrayNonUniformIndexingEXT
  IR(13220, 39), // 39 StorageImageArrayNonUniformIndexingEXT
  IR(13298, 42), // 40 InputAttachmentArrayNonUniformIndexingEXT
  IR(13382, 45), // 41 UniformTexelBufferArrayNonUniformIndexingEXT
  IR(13469, 45), // 42 StorageTexelBufferArrayNonUniformIndexingEXT
  IR(13532, 21), // 43 VulkanMemoryModelKHR
  IR(13582, 32), // 44 VulkanMemoryModelDeviceScopeKHR
  IR(13614, 34), // 45 PhysicalStorageBufferAddressesEXT
  IR(13680, 31), // 46 ComputeDerivativeGroupLinearNV
  IR(13884, 28), // 47 DemoteToHelperInvocationEXT
  IR(13964, 29), // 48 RayTracingOpacityMicromapEXT
  IR(14269, 30), // 49 CooperativeMatrixReductionsNV
  IR(14371, 40), // 50 CooperativeMatrixPerElementOperationsNV
  IR(15209, 26), // 51 FPGAMemoryAttributesINTEL
  IR(15288, 32), // 52 ArbitraryPrecisionIntegersINTEL
  IR(15358, 37), // 53 ArbitraryPrecisionFloatingPointINTEL
  IR(15448, 22), // 54 FPGALoopControlsINTEL
  IR(15543, 24), // 55 FPGAMemoryAccessesINTEL
  IR(15595, 27), // 56 FPGAClusterAttributesINTEL
  IR(15637, 14), // 57 LoopFuseINTEL
  IR(15672, 20), // 58 FPGADSPControlINTEL
  IR(15759, 40), // 59 FPGAInvocationPipeliningAttributesINTEL
  IR(15824, 24), // 60 FPGABufferLocationINTEL
  IR(15883, 34), // 61 ArbitraryPrecisionFixedPointINTEL
  IR(15941, 23), // 62 USMStorageClassesINTEL
  IR(15994, 29), // 63 RuntimeAlignedAttributeINTEL
  IR(16037, 13), // 64 IOPipesINTEL
  IR(16070, 19), // 65 BlockingPipesINTEL
  IR(16103, 13), // 66 FPGARegINTEL
  IR(16135, 22), // 67 DotProductInputAllKHR
  IR(16179, 25), // 68 DotProductInput4x8BitKHR
  IR(16232, 31), // 69 DotProductInput4x8BitPackedKHR
  IR(16274, 14), // 70 DotProductKHR
  IR(16488, 13), // 71 OptNoneINTEL
  IR(16582, 18), // 72 SplitBarrierINTEL
  IR(16649, 29), // 73 FPGAClusterAttributesV2INTEL
  IR(16725, 18), // 74 TaskSequenceINTEL
  IR(16784, 24), // 75 FPGALatencyControlINTEL
  IR(16837, 28), // 76 FPGAArgumentInterfacesINTEL
  IR(16931, 35), // 77 GlobalVariableFPGADecorationsINTEL
  IR(18453, 10), // 78 Float16NV
  IR(18474, 10), // 79 Float32NV
  IR(18495, 10), // 80 Float64NV
  IR(18519, 13), // 81 SignedInt8NV
  IR(18547, 14), // 82 SignedInt16NV
  IR(18576, 14), // 83 SignedInt32NV
  IR(18605, 14), // 84 SignedInt64NV
  IR(18635, 15), // 85 UnsignedInt8NV
  IR(18667, 16), // 86 UnsignedInt16NV
  IR(18700, 16), // 87 UnsignedInt32NV
  IR(18733, 16), // 88 UnsignedInt64NV
  IR(18769, 19), // 89 SignedInt8PackedNV
  IR(18810, 21), // 90 UnsignedInt8PackedNV
  IR(18844, 12), // 91 FloatE4M3NV
  IR(18869, 12), // 92 FloatE5M2NV
  IR(19178, 11), // 93 RowMajorNV
  IR(19204, 14), // 94 ColumnMajorNV
  IR(19240, 21), // 95 InferencingOptimalNV
  IR(19280, 18), // 96 TrainingOptimalNV
  IR(20548, 15), // 97 PerPrimitiveNV
  IR(20596, 12), // 98 PerVertexNV
  IR(20619, 14), // 99 NonUniformEXT
  IR(20649, 19), // 100 RestrictPointerEXT
  IR(20683, 18), // 101 AliasedPointerEXT
  IR(21076, 24), // 102 HlslCounterBufferGOOGLE
  IR(21113, 19), // 103 HlslSemanticGOOGLE
  IR(21243, 14), // 104 RegisterINTEL
  IR(21270, 12), // 105 MemoryINTEL
  IR(21297, 14), // 106 NumbanksINTEL
  IR(21327, 15), // 107 BankwidthINTEL
  IR(21365, 22), // 108 MaxPrivateCopiesINTEL
  IR(21404, 16), // 109 SinglepumpINTEL
  IR(21437, 16), // 110 DoublepumpINTEL
  IR(21473, 19), // 111 MaxReplicatesINTEL
  IR(21513, 20), // 112 SimpleDualPortINTEL
  IR(21545, 11), // 113 MergeINTEL
  IR(21613, 14), // 114 BankBitsINTEL
  IR(21648, 20), // 115 ForcePow2DepthINTEL
  IR(21685, 16), // 116 StridesizeINTEL
  IR(21716, 14), // 117 WordsizeINTEL
  IR(21749, 18), // 118 TrueDualPortINTEL
  IR(21787, 19), // 119 BurstCoalesceINTEL
  IR(21822, 15), // 120 CacheSizeINTEL
  IR(21866, 28), // 121 DontStaticallyCoalesceINTEL
  IR(21909, 14), // 122 PrefetchINTEL
  IR(21941, 17), // 123 StallEnableINTEL
  IR(21984, 25), // 124 FuseLoopsInFunctionINTEL
  IR(22029, 19), // 125 MathOpDSPModeINTEL
  IR(22102, 24), // 126 InitiationIntervalINTEL
  IR(22147, 20), // 127 MaxConcurrencyINTEL
  IR(22188, 20), // 128 PipelineEnableINTEL
  IR(22229, 20), // 129 BufferLocationINTEL
  IR(22269, 19), // 130 IOPipeStorageINTEL
  IR(22447, 15), // 131 StallFreeINTEL
  IR(22545, 25), // 132 LatencyControlLabelINTEL
  IR(22601, 30), // 133 LatencyControlConstraintINTEL
  IR(22659, 27), // 134 ConduitKernelArgumentINTEL
  IR(22718, 31), // 135 RegisterMapKernelArgumentINTEL
  IR(22783, 33), // 136 MMHostInterfaceAddressWidthINTEL
  IR(22847, 30), // 137 MMHostInterfaceDataWidthINTEL
  IR(22906, 28), // 138 MMHostInterfaceLatencyINTEL
  IR(23003, 34), // 139 MMHostInterfaceReadWriteModeINTEL
  IR(23067, 29), // 140 MMHostInterfaceMaxBurstINTEL
  IR(23129, 32), // 141 MMHostInterfaceWaitRequestINTEL
  IR(23188, 26), // 142 StableKernelArgumentINTEL
  IR(23331, 14), // 143 InitModeINTEL
  IR(23374, 28), // 144 ImplementInRegisterMapINTEL
  IR(24770, 14), // 145 OutputLinesNV
  IR(24804, 19), // 146 OutputPrimitivesNV
  IR(24847, 23), // 147 DerivativeGroupQuadsNV
  IR(24895, 24), // 148 DerivativeGroupLinearNV
  IR(24938, 18), // 149 OutputTrianglesNV
  IR(25736, 16), // 150 RayGenerationNV
  IR(25768, 15), // 151 IntersectionNV
  IR(25793, 9), // 152 AnyHitNV
  IR(25816, 13), // 153 ClosestHitNV
  IR(25837, 7), // 154 MissNV
  IR(25856, 11), // 155 CallableNV
  IR(26043, 23), // 156 AllowContractFastINTEL
  IR(26079, 18), // 157 AllowReassocINTEL
  IR(26305, 20), // 158 RuntimeAlignedINTEL
  IR(26449, 20), // 159 PartitionedReduceNV
  IR(26497, 27), // 160 PartitionedInclusiveScanNV
  IR(26552, 27), // 161 PartitionedExclusiveScanNV
  IR(26683, 22), // 162 MakeTexelAvailableKHR
  IR(26722, 20), // 163 MakeTexelVisibleKHR
  IR(26758, 19), // 164 NonPrivateTexelKHR
  IR(26791, 17), // 165 VolatileTexelKHR
  IR(27350, 27), // 166 InitOnDeviceReprogramINTEL
  IR(27401, 23), // 167 InitOnDeviceResetINTEL
  IR(27743, 21), // 168 DependencyArrayINTEL
  IR(27783, 18), // 169 LoopCoalesceINTEL
  IR(27823, 21), // 170 MaxInterleavingINTEL
  IR(27871, 26), // 171 SpeculatedIterationsINTEL
  IR(27912, 14), // 172 NoFusionINTEL
  IR(27942, 15), // 173 LoopCountINTEL
  IR(27984, 26), // 174 MaxReinvocationDelayINTEL
  IR(28550, 24), // 175 MakePointerAvailableKHR
  IR(28593, 22), // 176 MakePointerVisibleKHR
  IR(28633, 21), // 177 NonPrivatePointerKHR
  IR(28720, 10), // 178 VulkanKHR
  IR(17982, 5), // 179 None
  IR(28903, 16), // 180 OutputMemoryKHR
  IR(28933, 17), // 181 MakeAvailableKHR
  IR(28962, 15), // 182 MakeVisibleKHR
  IR(29038, 28), // 183 PackedVectorFormat4x8BitKHR
  IR(29353, 24), // 184 SkipBuiltinPrimitivesNV
  IR(29420, 30), // 185 ForceOpacityMicromap2StateEXT
  IR(30571, 15), // 186 QueueFamilyKHR
  IR(30956, 15), // 187 CallableDataNV
  IR(30995, 23), // 188 IncomingCallableDataNV
  IR(31032, 13), // 189 RayPayloadNV
  IR(31061, 15), // 190 HitAttributeNV
  IR(31098, 21), // 191 IncomingRayPayloadNV
  IR(31141, 21), // 192 ShaderRecordBufferNV
  IR(31184, 25), // 193 PhysicalStorageBufferEXT
  IR(31310, 16), // 194 DeviceOnlyINTEL
  IR(31341, 14), // 195 HostOnlyINTEL
  IR(38596, 8), // 196 SDotKHR
  IR(38609, 8), // 197 UDotKHR
  IR(38623, 9), // 198 SUDotKHR
  IR(38643, 14), // 199 SDotAccSatKHR
  IR(38668, 14), // 200 UDotAccSatKHR
  IR(38694, 15), // 201 SUDotAccSatKHR
  IR(41433, 24), // 202 TypeCooperativeVectorNV
  IR(41630, 27), // 203 CooperativeMatrixConvertNV
  IR(41720, 27), // 204 GroupNonUniformPartitionNV
  IR(42802, 21), // 205 ReportIntersectionNV
  IR(42977, 28), // 206 TypeAccelerationStructureNV
  IR(43058, 23), // 207 RayQueryGetClusterIdNV
  IR(43519, 26), // 208 CooperativeMatrixReduceNV
  IR(43714, 32), // 209 CooperativeMatrixPerElementOpNV
  IR(45481, 21), // 210 DecorateStringGOOGLE
  IR(45523, 27), // 211 MemberDecorateStringGOOGLE
  IR(50780, 28), // 212 ArbitraryFloatSinCosPiINTEL
  IR(50833, 24), // 213 ArbitraryFloatCastINTEL
  IR(50889, 31), // 214 ArbitraryFloatCastFromIntINTEL
  IR(50950, 29), // 215 ArbitraryFloatCastToIntINTEL
  IR(51003, 23), // 216 ArbitraryFloatAddINTEL
  IR(51050, 23), // 217 ArbitraryFloatSubINTEL
  IR(51097, 23), // 218 ArbitraryFloatMulINTEL
  IR(51144, 23), // 219 ArbitraryFloatDivINTEL
  IR(51190, 22), // 220 ArbitraryFloatGTINTEL
  IR(51235, 22), // 221 ArbitraryFloatGEINTEL
  IR(51280, 22), // 222 ArbitraryFloatLTINTEL
  IR(51325, 22), // 223 ArbitraryFloatLEINTEL
  IR(51370, 22), // 224 ArbitraryFloatEQINTEL
  IR(51418, 25), // 225 ArbitraryFloatRecipINTEL
  IR(51469, 25), // 226 ArbitraryFloatRSqrtINTEL
  IR(51519, 24), // 227 ArbitraryFloatCbrtINTEL
  IR(51569, 25), // 228 ArbitraryFloatHypotINTEL
  IR(51619, 24), // 229 ArbitraryFloatSqrtINTEL
  IR(52303, 15), // 230 FixedSqrtINTEL
  IR(52335, 16), // 231 FixedRecipINTEL
  IR(52368, 16), // 232 FixedRsqrtINTEL
  IR(52399, 14), // 233 FixedSinINTEL
  IR(52428, 14), // 234 FixedCosINTEL
  IR(52460, 17), // 235 FixedSinCosINTEL
  IR(52494, 16), // 236 FixedSinPiINTEL
  IR(52527, 16), // 237 FixedCosPiINTEL
  IR(52563, 19), // 238 FixedSinCosPiINTEL
  IR(52597, 14), // 239 FixedLogINTEL
  IR(52626, 14), // 240 FixedExpINTEL
  IR(52670, 29), // 241 PtrCastToCrossWorkgroupINTEL
  IR(52729, 29), // 242 CrossWorkgroupCastToPtrINTEL
  IR(52781, 22), // 243 ReadPipeBlockingINTEL
  IR(52827, 23), // 244 WritePipeBlockingINTEL
  IR(53728, 26), // 245 ControlBarrierArriveINTEL
  IR(53776, 24), // 246 ControlBarrierWaitINTEL
  IR(53825, 24), // 247 TaskSequenceCreateINTEL
  IR(53873, 23), // 248 TaskSequenceAsyncINTEL
  IR(53918, 21), // 249 TaskSequenceGetINTEL
  IR(53965, 25), // 250 TaskSequenceReleaseINTEL
  IR(54013, 22), // 251 TypeTaskSequenceINTEL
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
  spv::Capability::CooperativeVectorEXT, // 111
  spv::Capability::VectorAnyINTEL, // 112
  spv::Capability::Int8, // 113
  spv::Capability::FPGAClusterAttributesALTERA, // 114
  spv::Capability::FPGAKernelAttributesINTEL, // 115
  spv::Capability::Subgroup2DBlockIOINTEL, // 116
  spv::Capability::VariableLengthArrayINTEL, // 117
  spv::Capability::UntypedPointersKHR, // 118
  spv::Capability::SpecConditionalINTEL, // 119
  spv::Capability::Int16, // 120
  spv::Capability::AtomicInt16CompareExchangeINTEL, // 121
  spv::Capability::Float16, // 122
  spv::Capability::Float8EXT, // 123
  spv::Capability::CooperativeMatrixLayoutsARM, // 124
  spv::Capability::Shader, // 125
  spv::Capability::Kernel, // 126
  spv::Capability::Shader, // 127
  spv::Capability::UniformDecoration, // 128
  spv::Capability::GeometryStreams, // 129
  spv::Capability::TransformFeedback, // 130
  spv::Capability::Kernel, // 131
  spv::Capability::FloatControls2, // 132
  spv::Capability::ConstantDataKHR, // 133
  spv::Capability::SampleMaskOverrideCoverageNV, // 134
  spv::Capability::GeometryShaderPassthroughNV, // 135
  spv::Capability::MeshShadingNV, // 136
  spv::Capability::MeshShadingEXT, // 137
  spv::Capability::PushConstantBanksNV, // 138
  spv::Capability::ShaderInvocationReorderNV, // 139
  spv::Capability::ShaderInvocationReorderEXT, // 140
  spv::Capability::BindlessTextureNV, // 141
  spv::Capability::CooperativeMatrixConversionsEXT, // 142
  spv::Capability::VectorComputeINTEL, // 143
  spv::Capability::IndirectReferencesINTEL, // 144
  spv::Capability::AsmINTEL, // 145
  spv::Capability::FunctionFloatControlINTEL, // 146
  spv::Capability::FPGAMemoryAttributesALTERA, // 147
  spv::Capability::FPGAMemoryAccessesALTERA, // 148
  spv::Capability::LoopFuseALTERA, // 149
  spv::Capability::FPGADSPControlALTERA, // 150
  spv::Capability::MemoryAccessAliasingINTEL, // 151
  spv::Capability::FPGAInvocationPipeliningAttributesALTERA, // 152
  spv::Capability::FPGABufferLocationALTERA, // 153
  spv::Capability::IOPipesALTERA, // 154
  spv::Capability::FPGAClusterAttributesV2ALTERA, // 155
  spv::Capability::FPMaxErrorINTEL, // 156
  spv::Capability::FPGALatencyControlALTERA, // 157
  spv::Capability::FPGAArgumentInterfacesALTERA, // 158
  spv::Capability::GlobalVariableHostAccessINTEL, // 159
  spv::Capability::GlobalVariableFPGADecorationsALTERA, // 160
  spv::Capability::CacheControlsINTEL, // 161
  spv::Capability::IntrinsicSAMSUNG, // 162
  spv::Capability::TileImageColorReadAccessEXT, // 163
  spv::Capability::Geometry, // 164
  spv::Capability::Tessellation, // 165
  spv::Capability::MeshShadingNV, // 166
  spv::Capability::MeshShadingEXT, // 167
  spv::Capability::Geometry, // 168
  spv::Capability::MeshShadingNV, // 169
  spv::Capability::MeshShadingEXT, // 170
  spv::Capability::SubgroupDispatch, // 171
  spv::Capability::TileImageDepthReadAccessEXT, // 172
  spv::Capability::TileImageStencilReadAccessEXT, // 173
  spv::Capability::SampleMaskPostDepthCoverage, // 174
  spv::Capability::DenormPreserve, // 175
  spv::Capability::DenormFlushToZero, // 176
  spv::Capability::SignedZeroInfNanPreserve, // 177
  spv::Capability::RoundingModeRTE, // 178
  spv::Capability::RoundingModeRTZ, // 179
  spv::Capability::SubgroupSizeQCOM, // 180
  spv::Capability::QuadControlKHR, // 181
  spv::Capability::PoisonFreezeKHR, // 182
  spv::Capability::ComputeDerivativeGroupQuadsKHR, // 183
  spv::Capability::ComputeDerivativeGroupLinearKHR, // 184
  spv::Capability::FragmentShaderPixelInterlockEXT, // 185
  spv::Capability::FragmentShaderSampleInterlockEXT, // 186
  spv::Capability::FragmentShaderShadingRateInterlockEXT, // 187
  spv::Capability::Shader64BitIndexingEXT, // 188
  spv::Capability::ShaderEarlyAndLateFragmentTestsEXT, // 189
  spv::Capability::RoundToInfinityINTEL, // 190
  spv::Capability::KernelAttributesINTEL, // 191
  spv::Capability::FloatControls2, // 192
  spv::Capability::RayTracingOpacityMicromapExecutionModeKHR, // 193
  spv::Capability::FPGAKernelAttributesv2INTEL, // 194
  spv::Capability::RegisterLimitsINTEL, // 195
  spv::Capability::Float6EXT, // 196
  spv::Capability::Float4EXT, // 197
  spv::Capability::Float8UnsignedE8M0EXT, // 198
  spv::Capability::MXInt8EXT, // 199
  spv::Capability::FloatControls2, // 200
  spv::Capability::FPFastMathModeINTEL, // 201
  spv::Capability::OptNoneEXT, // 202
  spv::Capability::RuntimeAlignedAttributeALTERA, // 203
  spv::Capability::Kernel, // 204
  spv::Capability::GroupNonUniformArithmetic, // 205
  spv::Capability::GroupNonUniformBallot, // 206
  spv::Capability::GroupNonUniformClustered, // 207
  spv::Capability::GroupNonUniformPartitionedEXT, // 208
  spv::Capability::ImageGatherExtended, // 209
  spv::Capability::MinLod, // 210
  spv::Capability::VulkanMemoryModel, // 211
  spv::Capability::WeakLinkageAMD, // 212
  spv::Capability::FPGALoopControlsALTERA, // 213
  spv::Capability::Float8MatrixMultiplyAccumulateINTEL, // 214
  spv::Capability::Float4MatrixMultiplyAccumulateINTEL, // 215
  spv::Capability::ArbitraryPrecisionFixedPointALTERA, // 216
  spv::Capability::RawAccessChainsNV, // 217
  spv::Capability::RayTraversalPrimitiveCullingKHR, // 218
  spv::Capability::RayTracingOpacityMicromapKHR, // 219
  spv::Capability::StorageImageExtendedFormats, // 220
  spv::Capability::Int64ImageEXT, // 221
  spv::Capability::VectorImageOperationsQCOM, // 222
  spv::Capability::Shader, // 223
  spv::Capability::VectorComputeINTEL, // 224
  spv::Capability::GenericPointer, // 225
  spv::Capability::FunctionPointersINTEL, // 226
  spv::Capability::USMStorageClassesALTERA, // 227
  spv::Capability::CooperativeMatrixTensorAddressingNV, // 228
  spv::Capability::CooperativeMatrixDecodeVectorNV, // 229
  spv::Capability::TensorsARM, // 230
  spv::Capability::Addresses, // 231
  spv::Capability::PhysicalStorageBufferAddresses, // 232
  spv::Capability::LiteralSampler, // 233
  spv::Capability::Addresses, // 234
  spv::Capability::UntypedPointersKHR, // 235
  spv::Capability::Addresses, // 236
  spv::Capability::VariablePointers, // 237
  spv::Capability::VariablePointersStorageBuffer, // 238
  spv::Capability::PhysicalStorageBufferAddresses, // 239
  spv::Capability::Kernel, // 240
  spv::Capability::ImageQuery, // 241
  spv::Capability::ImageQuery, // 242
  spv::Capability::Shader, // 243
  spv::Capability::BitInstructions, // 244
  spv::Capability::DerivativeControl, // 245
  spv::Capability::Groups, // 246
  spv::Capability::SparseResidency, // 247
  spv::Capability::PipeStorage, // 248
  spv::Capability::NamedBarrier, // 249
  spv::Capability::GroupNonUniformVote, // 250
  spv::Capability::GroupNonUniformBallot, // 251
  spv::Capability::GroupNonUniformShuffle, // 252
  spv::Capability::GroupNonUniformShuffleRelative, // 253
  spv::Capability::GroupNonUniformArithmetic, // 254
  spv::Capability::GroupNonUniformClustered, // 255
  spv::Capability::GroupNonUniformPartitionedEXT, // 256
  spv::Capability::GroupNonUniformQuad, // 257
  spv::Capability::Addresses, // 258
  spv::Capability::VariablePointers, // 259
  spv::Capability::VariablePointersStorageBuffer, // 260
  spv::Capability::GraphARM, // 261
  spv::Capability::BitcastExtractEXT, // 262
  spv::Capability::SubgroupBallotKHR, // 263
  spv::Capability::FMAKHR, // 264
  spv::Capability::SubgroupVoteKHR, // 265
  spv::Capability::GroupNonUniformRotateKHR, // 266
  spv::Capability::RayTracingKHR, // 267
  spv::Capability::RayQueryKHR, // 268
  spv::Capability::DotProduct, // 269
  spv::Capability::ReplicatedCompositesEXT, // 270
  spv::Capability::TextureSampleWeightedQCOM, // 271
  spv::Capability::TextureBoxFilterQCOM, // 272
  spv::Capability::TextureBlockMatchQCOM, // 273
  spv::Capability::CooperativeMatrixConversionQCOM, // 274
  spv::Capability::TextureBlockMatch2QCOM, // 275
  spv::Capability::BFloat16MulAddQCOM, // 276
  spv::Capability::ImageGatherLinearQCOM, // 277
  spv::Capability::ImageGatherExtendedModesQCOM, // 278
  spv::Capability::FragmentMaskAMD, // 279
  spv::Capability::ShaderClockKHR, // 280
  spv::Capability::AbortKHR, // 281
  spv::Capability::RayQueryMultiLevelAccelerationStructureAMDX, // 282
  spv::Capability::ImageFootprintNV, // 283
  spv::Capability::CooperativeVectorNV, // 284
  spv::Capability::LongVectorEXT, // 285
  spv::Capability::CooperativeVectorNV, // 286
  spv::Capability::CooperativeVectorTrainingNV, // 287
  spv::Capability::CooperativeMatrixConversionsEXT, // 288
  spv::Capability::CooperativeMatrixConversionsNV, // 289
  spv::Capability::DisplacementMicromapNV, // 290
  spv::Capability::RayQueryPositionFetchKHR, // 291
  spv::Capability::RayTracingNV, // 292
  spv::Capability::RayTracingKHR, // 293
  spv::Capability::RayQueryKHR, // 294
  spv::Capability::DisplacementMicromapNV, // 295
  spv::Capability::CooperativeMatrixNV, // 296
  spv::Capability::CooperativeMatrixGetCoordinateEXT, // 297
  spv::Capability::FragmentShaderSampleInterlockEXT, // 298
  spv::Capability::FragmentShaderPixelInterlockEXT, // 299
  spv::Capability::FragmentShaderShadingRateInterlockEXT, // 300
  spv::Capability::CooperativeMatrixReductionsEXT, // 301
  spv::Capability::CooperativeMatrixPerElementOperationsEXT, // 302
  spv::Capability::TensorAddressingNV, // 303
  spv::Capability::DemoteToHelperInvocation, // 304
  spv::Capability::CooperativeVectorEXT, // 305
  spv::Capability::CooperativeVectorTrainingEXT, // 306
  spv::Capability::CooperativeMatrixConversionsNV, // 307
  spv::Capability::CooperativeVectorTrainingEXT, // 308
  spv::Capability::SubgroupShuffleINTEL, // 309
  spv::Capability::SubgroupBufferBlockIOINTEL, // 310
  spv::Capability::SubgroupImageBlockIOINTEL, // 311
  spv::Capability::SubgroupImageMediaBlockIOINTEL, // 312
  spv::Capability::IntegerFunctions2INTEL, // 313
  spv::Capability::AtomicFloat16MinMaxEXT, // 314
  spv::Capability::AtomicFloat32MinMaxEXT, // 315
  spv::Capability::AtomicFloat64MinMaxEXT, // 316
  spv::Capability::AtomicFloat16VectorNV, // 317
  spv::Capability::ExpectAssumeKHR, // 318
  spv::Capability::SubgroupAvcMotionEstimationINTEL, // 319
  spv::Capability::SubgroupAvcMotionEstimationINTEL, // 320
  spv::Capability::SubgroupAvcMotionEstimationIntraINTEL, // 321
  spv::Capability::SubgroupAvcMotionEstimationINTEL, // 322
  spv::Capability::SubgroupAvcMotionEstimationChromaINTEL, // 323
  spv::Capability::VariableLengthArrayINTEL, // 324
  spv::Capability::ArbitraryPrecisionFloatingPointALTERA, // 325
  spv::Capability::UnstructuredLoopControlsINTEL, // 326
  spv::Capability::BlockingPipesALTERA, // 327
  spv::Capability::FPGARegALTERA, // 328
  spv::Capability::AtomicFloat16AddEXT, // 329
  spv::Capability::AtomicFloat32AddEXT, // 330
  spv::Capability::AtomicFloat64AddEXT, // 331
  spv::Capability::AtomicFloat16VectorNV, // 332
  spv::Capability::LongCompositesINTEL, // 333
  spv::Capability::BFloat16ConversionINTEL, // 334
  spv::Capability::SplitBarrierEXT, // 335
  spv::Capability::ArithmeticFenceEXT, // 336
  spv::Capability::TaskSequenceALTERA, // 337
  spv::Capability::SubgroupBitcastShuffleINTEL, // 338
  spv::Capability::FloatConversionsFToFINTEL, // 339
  spv::Capability::FloatConversionsFToSINTEL, // 340
  spv::Capability::SubgroupBufferPrefetchINTEL, // 341
  spv::Capability::Subgroup2DBlockTransformINTEL, // 342
  spv::Capability::Subgroup2DBlockTransposeINTEL, // 343
  spv::Capability::SubgroupMatrixMultiplyAccumulateINTEL, // 344
  spv::Capability::TernaryBitwiseFunctionINTEL, // 345
  spv::Capability::UntypedVariableLengthArrayINTEL, // 346
  spv::Capability::FunctionVariantsINTEL, // 347
  spv::Capability::PredicatedIOINTEL, // 348
  spv::Capability::PauseINTEL, // 349
  spv::Capability::GroupUniformArithmeticKHR, // 350
  spv::Capability::TensorFloat32RoundingINTEL, // 351
  spv::Capability::MaskedGatherScatterINTEL, // 352
  spv::Capability::BindlessImagesINTEL, // 353
  spv::Capability::DotProductFloat16AccFloat32VALVE, // 354
  spv::Capability::DotProductBFloat16AccVALVE, // 355
  spv::Capability::DotProductFloat16AccFloat16VALVE, // 356
  spv::Capability::DotProductBFloat16AccVALVE, // 357
  spv::Capability::DotProductFloat8AccFloat32VALVE, // 358
  spv::Capability::Float64, // 359
  spv::Capability::InterpolationFunction, // 360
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
  spvtools::Extension::kSPV_EXT_shader_early_and_late_fragment_tests, // 113
  spvtools::Extension::kSPV_EXT_cooperative_vector, // 114
  spvtools::Extension::kSPV_INTEL_subgroups, // 115
  spvtools::Extension::kSPV_INTEL_media_block_io, // 116
  spvtools::Extension::kSPV_INTEL_float_controls2, // 117
  spvtools::Extension::kSPV_INTEL_shader_integer_functions2, // 118
  spvtools::Extension::kSPV_INTEL_function_pointers, // 119
  spvtools::Extension::kSPV_INTEL_inline_assembly, // 120
  spvtools::Extension::kSPV_EXT_shader_atomic_float_min_max, // 121
  spvtools::Extension::kSPV_INTEL_vector_compute, // 122
  spvtools::Extension::kSPV_KHR_expect_assume, // 123
  spvtools::Extension::kSPV_INTEL_device_side_avc_motion_estimation, // 124
  spvtools::Extension::kSPV_INTEL_variable_length_array, // 125
  spvtools::Extension::kSPV_ALTERA_fpga_memory_attributes, // 126
  spvtools::Extension::kSPV_INTEL_fpga_memory_attributes, // 127
  spvtools::Extension::kSPV_INTEL_fp_fast_math_mode, // 128
  spvtools::Extension::kSPV_ALTERA_arbitrary_precision_integers, // 129
  spvtools::Extension::kSPV_INTEL_arbitrary_precision_integers, // 130
  spvtools::Extension::kSPV_ALTERA_arbitrary_precision_floating_point, // 131
  spvtools::Extension::kSPV_INTEL_arbitrary_precision_floating_point, // 132
  spvtools::Extension::kSPV_INTEL_unstructured_loop_controls, // 133
  spvtools::Extension::kSPV_ALTERA_fpga_loop_controls, // 134
  spvtools::Extension::kSPV_INTEL_fpga_loop_controls, // 135
  spvtools::Extension::kSPV_INTEL_kernel_attributes, // 136
  spvtools::Extension::kSPV_ALTERA_fpga_memory_accesses, // 137
  spvtools::Extension::kSPV_INTEL_fpga_memory_accesses, // 138
  spvtools::Extension::kSPV_ALTERA_fpga_cluster_attributes, // 139
  spvtools::Extension::kSPV_INTEL_fpga_cluster_attributes, // 140
  spvtools::Extension::kSPV_ALTERA_loop_fuse, // 141
  spvtools::Extension::kSPV_INTEL_loop_fuse, // 142
  spvtools::Extension::kSPV_ALTERA_fpga_dsp_control, // 143
  spvtools::Extension::kSPV_INTEL_fpga_dsp_control, // 144
  spvtools::Extension::kSPV_INTEL_memory_access_aliasing, // 145
  spvtools::Extension::kSPV_ALTERA_fpga_invocation_pipelining_attributes, // 146
  spvtools::Extension::kSPV_INTEL_fpga_invocation_pipelining_attributes, // 147
  spvtools::Extension::kSPV_ALTERA_fpga_buffer_location, // 148
  spvtools::Extension::kSPV_INTEL_fpga_buffer_location, // 149
  spvtools::Extension::kSPV_ALTERA_arbitrary_precision_fixed_point, // 150
  spvtools::Extension::kSPV_INTEL_arbitrary_precision_fixed_point, // 151
  spvtools::Extension::kSPV_ALTERA_usm_storage_classes, // 152
  spvtools::Extension::kSPV_INTEL_usm_storage_classes, // 153
  spvtools::Extension::kSPV_ALTERA_runtime_aligned, // 154
  spvtools::Extension::kSPV_INTEL_runtime_aligned, // 155
  spvtools::Extension::kSPV_ALTERA_io_pipes, // 156
  spvtools::Extension::kSPV_INTEL_io_pipes, // 157
  spvtools::Extension::kSPV_ALTERA_blocking_pipes, // 158
  spvtools::Extension::kSPV_INTEL_blocking_pipes, // 159
  spvtools::Extension::kSPV_ALTERA_fpga_reg, // 160
  spvtools::Extension::kSPV_INTEL_fpga_reg, // 161
  spvtools::Extension::kSPV_KHR_integer_dot_product, // 162
  spvtools::Extension::kSPV_KHR_cooperative_matrix, // 163
  spvtools::Extension::kSPV_EXT_replicated_composites, // 164
  spvtools::Extension::kSPV_KHR_bit_instructions, // 165
  spvtools::Extension::kSPV_KHR_subgroup_rotate, // 166
  spvtools::Extension::kSPV_KHR_float_controls2, // 167
  spvtools::Extension::kSPV_KHR_fma, // 168
  spvtools::Extension::kSPV_KHR_opacity_micromap, // 169
  spvtools::Extension::kSPV_EXT_shader_atomic_float_add, // 170
  spvtools::Extension::kSPV_INTEL_long_composites, // 171
  spvtools::Extension::kSPV_EXT_optnone, // 172
  spvtools::Extension::kSPV_INTEL_optnone, // 173
  spvtools::Extension::kSPV_EXT_shader_atomic_float16_add, // 174
  spvtools::Extension::kSPV_INTEL_debug_module, // 175
  spvtools::Extension::kSPV_INTEL_bfloat16_conversion, // 176
  spvtools::Extension::kSPV_EXT_split_barrier, // 177
  spvtools::Extension::kSPV_INTEL_split_barrier, // 178
  spvtools::Extension::kSPV_EXT_arithmetic_fence, // 179
  spvtools::Extension::kSPV_ALTERA_task_sequence, // 180
  spvtools::Extension::kSPV_INTEL_task_sequence, // 181
  spvtools::Extension::kSPV_INTEL_fp_max_error, // 182
  spvtools::Extension::kSPV_ALTERA_fpga_latency_control, // 183
  spvtools::Extension::kSPV_INTEL_fpga_latency_control, // 184
  spvtools::Extension::kSPV_ALTERA_fpga_argument_interfaces, // 185
  spvtools::Extension::kSPV_INTEL_fpga_argument_interfaces, // 186
  spvtools::Extension::kSPV_INTEL_device_barrier, // 187
  spvtools::Extension::kSPV_INTEL_global_variable_host_access, // 188
  spvtools::Extension::kSPV_ALTERA_global_variable_fpga_decorations, // 189
  spvtools::Extension::kSPV_INTEL_global_variable_fpga_decorations, // 190
  spvtools::Extension::kSPV_INTEL_subgroup_bitcast_shuffle, // 191
  spvtools::Extension::kSPV_INTEL_subgroup_matrix_multiply_accumulate_float8, // 192
  spvtools::Extension::kSPV_INTEL_subgroup_matrix_multiply_accumulate_float4, // 193
  spvtools::Extension::kSPV_INTEL_fp_conversions, // 194
  spvtools::Extension::kSPV_INTEL_subgroup_buffer_prefetch, // 195
  spvtools::Extension::kSPV_EXT_bfloat16_arithmetic, // 196
  spvtools::Extension::kSPV_INTEL_2d_block_io, // 197
  spvtools::Extension::kSPV_INTEL_subgroup_matrix_multiply_accumulate, // 198
  spvtools::Extension::kSPV_INTEL_ternary_bitwise_function, // 199
  spvtools::Extension::kSPV_INTEL_function_variants, // 200
  spvtools::Extension::kSPV_INTEL_16bit_atomics, // 201
  spvtools::Extension::kSPV_INTEL_predicated_io, // 202
  spvtools::Extension::kSPV_INTEL_rounded_divide_sqrt, // 203
  spvtools::Extension::kSPV_INTEL_pause, // 204
  spvtools::Extension::kSPV_KHR_uniform_group_instructions, // 205
  spvtools::Extension::kSPV_INTEL_tensor_float32_conversion, // 206
  spvtools::Extension::kSPV_INTEL_masked_gather_scatter, // 207
  spvtools::Extension::kSPV_INTEL_cache_controls, // 208
  spvtools::Extension::kSPV_INTEL_maximum_registers, // 209
  spvtools::Extension::kSPV_INTEL_bindless_images, // 210
  spvtools::Extension::kSPV_VALVE_mixed_float_dot_product, // 211
  spvtools::Extension::kSPV_SAMSUNG_intrinsic, // 212
  spvtools::Extension::kSPV_KHR_no_integer_wrap_decoration, // 213
  spvtools::Extension::kSPV_NV_mesh_shader, // 214
  spvtools::Extension::kSPV_EXT_mesh_shader, // 215
  spvtools::Extension::kSPV_GOOGLE_hlsl_functionality1, // 216
  spvtools::Extension::kSPV_GOOGLE_user_type, // 217
  spvtools::Extension::kSPV_KHR_subgroup_uniform_control_flow, // 218
  spvtools::Extension::kSPV_AMD_shader_early_and_late_fragment_tests, // 219
  spvtools::Extension::kSPV_AMD_shader_early_and_late_fragment_tests, // 220
  spvtools::Extension::kSPV_EXT_shader_stencil_export, // 221
  spvtools::Extension::kSPV_KHR_maximal_reconvergence, // 222
  spvtools::Extension::kSPV_KHR_linkonce_odr, // 223
  spvtools::Extension::kSPV_KHR_storage_buffer_storage_class, // 224
  spvtools::Extension::kSPV_KHR_variable_pointers, // 225
  spvtools::Extension::kSPV_KHR_terminate_invocation, // 226
  spvtools::Extension::kSPV_KHR_relaxed_extended_instruction, // 227
  spvtools::Extension::kSPV_KHR_ray_tracing, // 228
  spvtools::Extension::kSPV_KHR_ray_query, // 229
  spvtools::Extension::kSPV_NV_ray_tracing, // 230
  spvtools::Extension::kSPV_KHR_ray_tracing, // 231
  spvtools::Extension::kSPV_KHR_ray_query, // 232
  spvtools::Extension::kSPV_NV_displacement_micromap, // 233
  spvtools::Extension::kSPV_GOOGLE_decorate_string, // 234
  spvtools::Extension::kSPV_GOOGLE_hlsl_functionality1, // 235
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
  SPV_OPERAND_TYPE_RESULT_ID, // 680
  SPV_OPERAND_TYPE_ID, // 681
  SPV_OPERAND_TYPE_ID, // 682
  SPV_OPERAND_TYPE_ID, // 683
  SPV_OPERAND_TYPE_ID, // 684
  SPV_OPERAND_TYPE_TYPE_ID, // 685
  SPV_OPERAND_TYPE_RESULT_ID, // 686
  SPV_OPERAND_TYPE_ID, // 687
  SPV_OPERAND_TYPE_ID, // 688
  SPV_OPERAND_TYPE_ID, // 689
  SPV_OPERAND_TYPE_ID, // 690
  SPV_OPERAND_TYPE_OPTIONAL_RAW_ACCESS_CHAIN_OPERANDS, // 691
  SPV_OPERAND_TYPE_TYPE_ID, // 692
  SPV_OPERAND_TYPE_RESULT_ID, // 693
  SPV_OPERAND_TYPE_ID, // 694
  SPV_OPERAND_TYPE_ID, // 695
  SPV_OPERAND_TYPE_ID, // 696
  SPV_OPERAND_TYPE_ID, // 697
  SPV_OPERAND_TYPE_OPTIONAL_COOPERATIVE_MATRIX_OPERANDS, // 698
  SPV_OPERAND_TYPE_ID, // 699
  SPV_OPERAND_TYPE_ID, // 700
  SPV_OPERAND_TYPE_ID, // 701
  SPV_OPERAND_TYPE_ID, // 702
  SPV_OPERAND_TYPE_ID, // 703
  SPV_OPERAND_TYPE_TYPE_ID, // 704
  SPV_OPERAND_TYPE_RESULT_ID, // 705
  SPV_OPERAND_TYPE_ID, // 706
  SPV_OPERAND_TYPE_ID, // 707
  SPV_OPERAND_TYPE_LITERAL_STRING, // 708
  SPV_OPERAND_TYPE_LITERAL_STRING, // 709
  SPV_OPERAND_TYPE_TYPE_ID, // 710
  SPV_OPERAND_TYPE_RESULT_ID, // 711
  SPV_OPERAND_TYPE_ID, // 712
  SPV_OPERAND_TYPE_ID, // 713
  SPV_OPERAND_TYPE_ID, // 714
  SPV_OPERAND_TYPE_ID, // 715
  SPV_OPERAND_TYPE_ID, // 716
  SPV_OPERAND_TYPE_ID, // 717
  SPV_OPERAND_TYPE_ID, // 718
  SPV_OPERAND_TYPE_TYPE_ID, // 719
  SPV_OPERAND_TYPE_RESULT_ID, // 720
  SPV_OPERAND_TYPE_ID, // 721
  SPV_OPERAND_TYPE_ID, // 722
  SPV_OPERAND_TYPE_ID, // 723
  SPV_OPERAND_TYPE_ID, // 724
  SPV_OPERAND_TYPE_ID, // 725
  SPV_OPERAND_TYPE_ID, // 726
  SPV_OPERAND_TYPE_ID, // 727
  SPV_OPERAND_TYPE_ID, // 728
  SPV_OPERAND_TYPE_TYPE_ID, // 729
  SPV_OPERAND_TYPE_RESULT_ID, // 730
  SPV_OPERAND_TYPE_ID, // 731
  SPV_OPERAND_TYPE_ID, // 732
  SPV_OPERAND_TYPE_ID, // 733
  SPV_OPERAND_TYPE_ID, // 734
  SPV_OPERAND_TYPE_ID, // 735
  SPV_OPERAND_TYPE_ID, // 736
  SPV_OPERAND_TYPE_ID, // 737
  SPV_OPERAND_TYPE_ID, // 738
  SPV_OPERAND_TYPE_ID, // 739
  SPV_OPERAND_TYPE_ID, // 740
  SPV_OPERAND_TYPE_ID, // 741
  SPV_OPERAND_TYPE_TYPE_ID, // 742
  SPV_OPERAND_TYPE_RESULT_ID, // 743
  SPV_OPERAND_TYPE_ID, // 744
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 745
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 746
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 747
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 748
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 749
  SPV_OPERAND_TYPE_TYPE_ID, // 750
  SPV_OPERAND_TYPE_RESULT_ID, // 751
  SPV_OPERAND_TYPE_ID, // 752
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 753
  SPV_OPERAND_TYPE_ID, // 754
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 755
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 756
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 757
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 758
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 759
  SPV_OPERAND_TYPE_TYPE_ID, // 760
  SPV_OPERAND_TYPE_RESULT_ID, // 761
  SPV_OPERAND_TYPE_ID, // 762
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 763
  SPV_OPERAND_TYPE_ID, // 764
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 765
  SPV_OPERAND_TYPE_VARIABLE_ID, // 766
  SPV_OPERAND_TYPE_TYPE_ID, // 767
  SPV_OPERAND_TYPE_RESULT_ID, // 768
  SPV_OPERAND_TYPE_ID, // 769
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 770
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 771
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 772
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 773
  SPV_OPERAND_TYPE_TYPE_ID, // 774
  SPV_OPERAND_TYPE_RESULT_ID, // 775
  SPV_OPERAND_TYPE_ID, // 776
  SPV_OPERAND_TYPE_ID, // 777
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 778
  SPV_OPERAND_TYPE_ID, // 779
  SPV_OPERAND_TYPE_ID, // 780
  SPV_OPERAND_TYPE_ID, // 781
  SPV_OPERAND_TYPE_ID, // 782
  SPV_OPERAND_TYPE_ID, // 783
  SPV_OPERAND_TYPE_ID, // 784
  SPV_OPERAND_TYPE_ID, // 785
  SPV_OPERAND_TYPE_ID, // 786
  SPV_OPERAND_TYPE_ID, // 787
  SPV_OPERAND_TYPE_ID, // 788
  SPV_OPERAND_TYPE_ID, // 789
  SPV_OPERAND_TYPE_ID, // 790
  SPV_OPERAND_TYPE_ID, // 791
  SPV_OPERAND_TYPE_ID, // 792
  SPV_OPERAND_TYPE_ID, // 793
  SPV_OPERAND_TYPE_ID, // 794
  SPV_OPERAND_TYPE_ID, // 795
  SPV_OPERAND_TYPE_ID, // 796
  SPV_OPERAND_TYPE_ID, // 797
  SPV_OPERAND_TYPE_TYPE_ID, // 798
  SPV_OPERAND_TYPE_RESULT_ID, // 799
  SPV_OPERAND_TYPE_ID, // 800
  SPV_OPERAND_TYPE_ID, // 801
  SPV_OPERAND_TYPE_ID, // 802
  SPV_OPERAND_TYPE_ID, // 803
  SPV_OPERAND_TYPE_OPTIONAL_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS, // 804
  SPV_OPERAND_TYPE_ID, // 805
  SPV_OPERAND_TYPE_EXECUTION_MODEL, // 806
  SPV_OPERAND_TYPE_ID, // 807
  SPV_OPERAND_TYPE_LITERAL_STRING, // 808
  SPV_OPERAND_TYPE_VARIABLE_ID, // 809
  SPV_OPERAND_TYPE_ID, // 810
  SPV_OPERAND_TYPE_CAPABILITY, // 811
  SPV_OPERAND_TYPE_TYPE_ID, // 812
  SPV_OPERAND_TYPE_RESULT_ID, // 813
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 814
  SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER, // 815
  SPV_OPERAND_TYPE_TYPE_ID, // 816
  SPV_OPERAND_TYPE_RESULT_ID, // 817
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 818
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 819
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 820
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 821
  SPV_OPERAND_TYPE_TYPE_ID, // 822
  SPV_OPERAND_TYPE_RESULT_ID, // 823
  SPV_OPERAND_TYPE_VARIABLE_CAPABILITY, // 824
  SPV_OPERAND_TYPE_TYPE_ID, // 825
  SPV_OPERAND_TYPE_RESULT_ID, // 826
  SPV_OPERAND_TYPE_ID, // 827
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 828
  SPV_OPERAND_TYPE_ID, // 829
  SPV_OPERAND_TYPE_ID, // 830
  SPV_OPERAND_TYPE_ID, // 831
  SPV_OPERAND_TYPE_ID, // 832
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 833
  SPV_OPERAND_TYPE_ID, // 834
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 835
  SPV_OPERAND_TYPE_VARIABLE_ID, // 836
  SPV_OPERAND_TYPE_ID, // 837
  SPV_OPERAND_TYPE_ID, // 838
  SPV_OPERAND_TYPE_ID, // 839
  SPV_OPERAND_TYPE_ID, // 840
  SPV_OPERAND_TYPE_ID, // 841
  SPV_OPERAND_TYPE_ID, // 842
  SPV_OPERAND_TYPE_ID, // 843
  SPV_OPERAND_TYPE_ID, // 844
  SPV_OPERAND_TYPE_ID, // 845
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 846
  SPV_OPERAND_TYPE_ID, // 847
  SPV_OPERAND_TYPE_ID, // 848
  SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING, // 849
  SPV_OPERAND_TYPE_ID, // 850
  SPV_OPERAND_TYPE_STORAGE_CLASS, // 851
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 852
  SPV_OPERAND_TYPE_ID, // 853
  SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER, // 854
  SPV_OPERAND_TYPE_ID, // 855
  SPV_OPERAND_TYPE_ID, // 856
  SPV_OPERAND_TYPE_ID, // 857
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 858
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 859
  SPV_OPERAND_TYPE_ID, // 860
  SPV_OPERAND_TYPE_ID, // 861
  SPV_OPERAND_TYPE_ID, // 862
  SPV_OPERAND_TYPE_ID, // 863
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 864
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 865
  SPV_OPERAND_TYPE_ID, // 866
  SPV_OPERAND_TYPE_ID, // 867
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 868
  SPV_OPERAND_TYPE_VARIABLE_ID, // 869
  SPV_OPERAND_TYPE_ID, // 870
  SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE, // 871
  SPV_OPERAND_TYPE_ID, // 872
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 873
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 874
  SPV_OPERAND_TYPE_ID, // 875
  SPV_OPERAND_TYPE_ID, // 876
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 877
  SPV_OPERAND_TYPE_VARIABLE_ID, // 878
  SPV_OPERAND_TYPE_ID, // 879
  SPV_OPERAND_TYPE_ID, // 880
  SPV_OPERAND_TYPE_ID, // 881
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 882
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 883
  SPV_OPERAND_TYPE_ID, // 884
  SPV_OPERAND_TYPE_ID, // 885
  SPV_OPERAND_TYPE_ID, // 886
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 887
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 888
  SPV_OPERAND_TYPE_ID, // 889
  SPV_OPERAND_TYPE_ID, // 890
  SPV_OPERAND_TYPE_ID, // 891
  SPV_OPERAND_TYPE_ID, // 892
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 893
  SPV_OPERAND_TYPE_ID, // 894
  SPV_OPERAND_TYPE_ID, // 895
  SPV_OPERAND_TYPE_ID, // 896
  SPV_OPERAND_TYPE_ID, // 897
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 898
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 899
  SPV_OPERAND_TYPE_ID, // 900
  SPV_OPERAND_TYPE_ID, // 901
  SPV_OPERAND_TYPE_ID, // 902
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 903
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 904
  SPV_OPERAND_TYPE_ID, // 905
  SPV_OPERAND_TYPE_ID, // 906
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 907
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 908
  SPV_OPERAND_TYPE_VARIABLE_ID, // 909
  SPV_OPERAND_TYPE_ID, // 910
  SPV_OPERAND_TYPE_ID, // 911
  SPV_OPERAND_TYPE_ID, // 912
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 913
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 914
  SPV_OPERAND_TYPE_ID, // 915
  SPV_OPERAND_TYPE_ID, // 916
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 917
  SPV_OPERAND_TYPE_ID, // 918
  SPV_OPERAND_TYPE_ID, // 919
  SPV_OPERAND_TYPE_ID, // 920
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 921
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 922
  SPV_OPERAND_TYPE_ID, // 923
  SPV_OPERAND_TYPE_ID, // 924
  SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, // 925
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 926
  SPV_OPERAND_TYPE_ID, // 927
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 928
  SPV_OPERAND_TYPE_ID, // 929
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 930
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 931
  SPV_OPERAND_TYPE_ID, // 932
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 933
  SPV_OPERAND_TYPE_ID, // 934
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 935
  SPV_OPERAND_TYPE_ID, // 936
  SPV_OPERAND_TYPE_ID, // 937
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 938
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 939
  SPV_OPERAND_TYPE_ID, // 940
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 941
  SPV_OPERAND_TYPE_ID, // 942
  SPV_OPERAND_TYPE_ID, // 943
  SPV_OPERAND_TYPE_ID, // 944
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 945
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 946
  SPV_OPERAND_TYPE_ID, // 947
  SPV_OPERAND_TYPE_OPTIONAL_LITERAL_INTEGER, // 948
  SPV_OPERAND_TYPE_DEBUG_OPERATION, // 949
  SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER, // 950
  SPV_OPERAND_TYPE_ID, // 951
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 952
  SPV_OPERAND_TYPE_ID, // 953
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 954
  SPV_OPERAND_TYPE_ID, // 955
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 956
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 957
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 958
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 959
  SPV_OPERAND_TYPE_ID, // 960
  SPV_OPERAND_TYPE_ID, // 961
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 962
  SPV_OPERAND_TYPE_ID, // 963
  SPV_OPERAND_TYPE_ID, // 964
  SPV_OPERAND_TYPE_ID, // 965
  SPV_OPERAND_TYPE_ID, // 966
  SPV_OPERAND_TYPE_ID, // 967
  SPV_OPERAND_TYPE_ID, // 968
  SPV_OPERAND_TYPE_ID, // 969
  SPV_OPERAND_TYPE_ID, // 970
  SPV_OPERAND_TYPE_VARIABLE_ID, // 971
  SPV_OPERAND_TYPE_ID, // 972
  SPV_OPERAND_TYPE_ID, // 973
  SPV_OPERAND_TYPE_ID, // 974
  SPV_OPERAND_TYPE_ID, // 975
  SPV_OPERAND_TYPE_ID, // 976
  SPV_OPERAND_TYPE_ID, // 977
  SPV_OPERAND_TYPE_ID, // 978
  SPV_OPERAND_TYPE_ID, // 979
  SPV_OPERAND_TYPE_ID, // 980
  SPV_OPERAND_TYPE_VARIABLE_ID, // 981
  SPV_OPERAND_TYPE_ID, // 982
  SPV_OPERAND_TYPE_ID, // 983
  SPV_OPERAND_TYPE_ID, // 984
  SPV_OPERAND_TYPE_ID, // 985
  SPV_OPERAND_TYPE_ID, // 986
  SPV_OPERAND_TYPE_ID, // 987
  SPV_OPERAND_TYPE_ID, // 988
  SPV_OPERAND_TYPE_ID, // 989
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 990
  SPV_OPERAND_TYPE_ID, // 991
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
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 1003
  SPV_OPERAND_TYPE_ID, // 1004
  SPV_OPERAND_TYPE_ID, // 1005
  SPV_OPERAND_TYPE_ID, // 1006
  SPV_OPERAND_TYPE_VARIABLE_ID, // 1007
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
  SPV_OPERAND_TYPE_ID, // 1063
  SPV_OPERAND_TYPE_ID, // 1064
  SPV_OPERAND_TYPE_ID, // 1065
  SPV_OPERAND_TYPE_ID, // 1066
  SPV_OPERAND_TYPE_ID, // 1067
  SPV_OPERAND_TYPE_ID, // 1068
  SPV_OPERAND_TYPE_ID, // 1069
  SPV_OPERAND_TYPE_ID, // 1070
  SPV_OPERAND_TYPE_ID, // 1071
  SPV_OPERAND_TYPE_ID, // 1072
  SPV_OPERAND_TYPE_ID, // 1073
  SPV_OPERAND_TYPE_ID, // 1074
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1075
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1076
  SPV_OPERAND_TYPE_ID, // 1077
  SPV_OPERAND_TYPE_SOURCE_LANGUAGE, // 1078
  SPV_OPERAND_TYPE_ID, // 1079
  SPV_OPERAND_TYPE_ID, // 1080
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING, // 1081
  SPV_OPERAND_TYPE_ID, // 1082
  SPV_OPERAND_TYPE_STORAGE_CLASS, // 1083
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1084
  SPV_OPERAND_TYPE_ID, // 1085
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER, // 1086
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1087
  SPV_OPERAND_TYPE_ID, // 1088
  SPV_OPERAND_TYPE_VARIABLE_ID, // 1089
  SPV_OPERAND_TYPE_ID, // 1090
  SPV_OPERAND_TYPE_ID, // 1091
  SPV_OPERAND_TYPE_ID, // 1092
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1093
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1094
  SPV_OPERAND_TYPE_ID, // 1095
  SPV_OPERAND_TYPE_ID, // 1096
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1097
  SPV_OPERAND_TYPE_VARIABLE_ID, // 1098
  SPV_OPERAND_TYPE_ID, // 1099
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE, // 1100
  SPV_OPERAND_TYPE_ID, // 1101
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1102
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1103
  SPV_OPERAND_TYPE_ID, // 1104
  SPV_OPERAND_TYPE_ID, // 1105
  SPV_OPERAND_TYPE_ID, // 1106
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1107
  SPV_OPERAND_TYPE_VARIABLE_ID, // 1108
  SPV_OPERAND_TYPE_ID, // 1109
  SPV_OPERAND_TYPE_ID, // 1110
  SPV_OPERAND_TYPE_ID, // 1111
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1112
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1113
  SPV_OPERAND_TYPE_ID, // 1114
  SPV_OPERAND_TYPE_ID, // 1115
  SPV_OPERAND_TYPE_ID, // 1116
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1117
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 1118
  SPV_OPERAND_TYPE_ID, // 1119
  SPV_OPERAND_TYPE_ID, // 1120
  SPV_OPERAND_TYPE_ID, // 1121
  SPV_OPERAND_TYPE_ID, // 1122
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1123
  SPV_OPERAND_TYPE_ID, // 1124
  SPV_OPERAND_TYPE_ID, // 1125
  SPV_OPERAND_TYPE_ID, // 1126
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1127
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1128
  SPV_OPERAND_TYPE_ID, // 1129
  SPV_OPERAND_TYPE_ID, // 1130
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1131
  SPV_OPERAND_TYPE_ID, // 1132
  SPV_OPERAND_TYPE_ID, // 1133
  SPV_OPERAND_TYPE_ID, // 1134
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1135
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1136
  SPV_OPERAND_TYPE_ID, // 1137
  SPV_OPERAND_TYPE_ID, // 1138
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1139
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1140
  SPV_OPERAND_TYPE_ID, // 1141
  SPV_OPERAND_TYPE_OPTIONAL_ID, // 1142
  SPV_OPERAND_TYPE_ID, // 1143
  SPV_OPERAND_TYPE_ID, // 1144
  SPV_OPERAND_TYPE_ID, // 1145
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1146
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1147
  SPV_OPERAND_TYPE_ID, // 1148
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, // 1149
  SPV_OPERAND_TYPE_OPTIONAL_LITERAL_INTEGER, // 1150
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION, // 1151
  SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER, // 1152
  SPV_OPERAND_TYPE_ID, // 1153
  SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY, // 1154
  SPV_OPERAND_TYPE_ID, // 1155
  SPV_OPERAND_TYPE_ID, // 1156
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1157
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1158
  SPV_OPERAND_TYPE_ID, // 1159
  SPV_OPERAND_TYPE_ID, // 1160
  SPV_OPERAND_TYPE_ID, // 1161
  SPV_OPERAND_TYPE_ID, // 1162
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1163
  SPV_OPERAND_TYPE_ID, // 1164
  SPV_OPERAND_TYPE_ID, // 1165
  SPV_OPERAND_TYPE_ID, // 1166
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1167
  SPV_OPERAND_TYPE_ID, // 1168
  SPV_OPERAND_TYPE_ID, // 1169
  SPV_OPERAND_TYPE_LITERAL_INTEGER, // 1170
  SPV_OPERAND_TYPE_ID, // 1171
  SPV_OPERAND_TYPE_ID, // 1172
  SPV_OPERAND_TYPE_ID, // 1173
  SPV_OPERAND_TYPE_FP_ROUNDING_MODE, // 1174
};
