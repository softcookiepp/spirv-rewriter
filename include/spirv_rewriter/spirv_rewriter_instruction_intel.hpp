#ifndef SPIRV_REWRITER_INSTRUCTION_INTEL_HPP
#define SPIRV_REWRITER_INSTRUCTION_INTEL_HPP

#include "spirv_rewriter/spirv_rewriter_instruction.hpp"
#include "spirv_rewriter/spirv_rewriter_builders.hpp"


namespace spirv_rewriter {

// ── Extension: INTEL (IntegerFunctions2) ───────────────────────────
std::unique_ptr<Instruction>
make_u_count_leading_zeros_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id);
std::unique_ptr<Instruction>
make_u_count_trailing_zeros_inTEL(Module& module, uint32_t result_type_id,
                                  uint32_t operand_id);
std::unique_ptr<Instruction>
make_i_add_sat_inTEL(Module& module, uint32_t result_type_id,
                     uint32_t operand1_id, uint32_t operand2_id);
std::unique_ptr<Instruction>
make_u_add_sat_inTEL(Module& module, uint32_t result_type_id,
                     uint32_t operand1_id, uint32_t operand2_id);
std::unique_ptr<Instruction>
make_i_sub_sat_inTEL(Module& module, uint32_t result_type_id,
                     uint32_t operand1_id, uint32_t operand2_id);
std::unique_ptr<Instruction>
make_u_sub_sat_inTEL(Module& module, uint32_t result_type_id,
                     uint32_t operand1_id, uint32_t operand2_id);
std::unique_ptr<Instruction>
make_i_average_inTEL(Module& module, uint32_t result_type_id,
                     uint32_t operand1_id, uint32_t operand2_id);
std::unique_ptr<Instruction>
make_u_average_inTEL(Module& module, uint32_t result_type_id,
                     uint32_t operand1_id, uint32_t operand2_id);
std::unique_ptr<Instruction>
make_i_average_rounded_inTEL(Module& module, uint32_t result_type_id,
                             uint32_t operand1_id, uint32_t operand2_id);
std::unique_ptr<Instruction>
make_u_average_rounded_inTEL(Module& module, uint32_t result_type_id,
                             uint32_t operand1_id, uint32_t operand2_id);
std::unique_ptr<Instruction>
make_abs_i_sub_inTEL(Module& module, uint32_t result_type_id,
                     uint32_t operand1_id, uint32_t operand2_id);
std::unique_ptr<Instruction>
make_abs_u_sub_inTEL(Module& module, uint32_t result_type_id,
                     uint32_t operand1_id, uint32_t operand2_id);
std::unique_ptr<Instruction>
make_i_mul_32x16_inTEL(Module& module, uint32_t result_type_id,
                       uint32_t operand1_id, uint32_t operand2_id);
std::unique_ptr<Instruction>
make_u_mul_32x16_inTEL(Module& module, uint32_t result_type_id,
                       uint32_t operand1_id, uint32_t operand2_id);

// ── Extension: INTEL (BFloat16Conversion) ──────────────────────────
std::unique_ptr<Instruction>
make_convert_f_to_bf16_inTEL(Module& module, uint32_t result_type_id,
                             uint32_t float_value_id);
std::unique_ptr<Instruction>
make_convert_bf16_to_f_inTEL(Module& module, uint32_t result_type_id,
                             uint32_t bf16_value_id);

// ── Extension: INTEL (FunctionPointers) ────────────────────────────
std::unique_ptr<Instruction>
make_constant_function_pointer_inTEL(Module& module, uint32_t result_type_id,
                                     uint32_t function_id);
std::unique_ptr<Instruction>
make_function_pointer_call_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t function_id, uint32_t operand_id);

// ── Extension: INTEL (MaskedGatherScatter) ─────────────────────────
std::unique_ptr<Instruction>
make_masked_gather_inTEL(Module& module, uint32_t result_type_id,
                         uint32_t ptr_vector_id, uint32_t alignment_id,
                         uint32_t mask_id, uint32_t fill_empty_id);
std::unique_ptr<Instruction>
make_masked_scatter_inTEL(Module& module, uint32_t input_vector_id,
                          uint32_t ptr_vector_id, uint32_t alignment_id,
                          uint32_t mask_id);

// ── Extension: INTEL (VariableLengthArray) ─────────────────────────
std::unique_ptr<Instruction>
make_variable_length_array_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t length_id);
std::unique_ptr<Instruction>
make_save_memory_inTEL(Module& module, uint32_t ptr_id);
std::unique_ptr<Instruction>
make_restore_memory_inTEL(Module& module);

// ── Extension: INTEL (SubgroupShuffle) ─────────────────────────────
std::unique_ptr<Instruction>
make_subgroup_shuffle_inTEL(Module& module, uint32_t result_type_id,
                            uint32_t data_id, uint32_t invocation_id);
std::unique_ptr<Instruction>
make_subgroup_shuffle_down_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t current_id, uint32_t next_id,
                                 uint32_t delta_id);
std::unique_ptr<Instruction>
make_subgroup_shuffle_up_inTEL(Module& module, uint32_t result_type_id,
                               uint32_t previous_id, uint32_t current_id,
                               uint32_t delta_id);
std::unique_ptr<Instruction>
make_subgroup_shuffle_xor_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t data_id, uint32_t value_id);

// ── Extension: INTEL (SubgroupBuffer/ImageBlockIO) ─────────────────
std::unique_ptr<Instruction>
make_subgroup_block_read_inTEL(Module& module, uint32_t result_type_id,
                               uint32_t ptr_id);
std::unique_ptr<Instruction>
make_subgroup_block_write_inTEL(Module& module, uint32_t ptr_id,
                                uint32_t data_id);
std::unique_ptr<Instruction>
make_subgroup_image_block_read_inTEL(Module& module, uint32_t result_type_id,
                                     uint32_t image_id,
                                     uint32_t coordinate_id);
std::unique_ptr<Instruction>
make_subgroup_image_block_write_inTEL(Module& module, uint32_t image_id,
                                      uint32_t coordinate_id,
                                      uint32_t data_id);
std::unique_ptr<Instruction>
make_subgroup_image_media_block_read_inTEL(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t image_id,
                                           uint32_t coordinate_id,
                                           uint32_t width_id,
                                           uint32_t height_id);
std::unique_ptr<Instruction>
make_subgroup_image_media_block_write_inTEL(Module& module,
                                            uint32_t image_id,
                                            uint32_t coordinate_id,
                                            uint32_t width_id,
                                            uint32_t height_id,
                                            uint32_t data_id);

// ── Extension: INTEL (SubgroupBitcastShuffle + BlockPrefetch) ──────
std::unique_ptr<Instruction>
make_subgroup_bitcast_shuffle_inTEL(Module& module, uint32_t result_type_id,
                                    uint32_t operand_id);
std::unique_ptr<Instruction>
make_subgroup_block_prefetch_inTEL(Module& module, uint32_t ptr_id,
                                   uint32_t num_bytes_id);

// ── Extension: INTEL (BindlessImages) ──────────────────────────────
std::unique_ptr<Instruction>
make_convert_handle_to_image_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t operand_id);
std::unique_ptr<Instruction>
make_convert_handle_to_sampler_inTEL(Module& module, uint32_t result_type_id,
                                     uint32_t operand_id);
std::unique_ptr<Instruction>
make_convert_handle_to_sampled_image_inTEL(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t operand_id);

// ── Extension: INTEL (FloatConversions) ────────────────────────────
std::unique_ptr<Instruction>
make_clamp_convert_f_to_s_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t value_id);
std::unique_ptr<Instruction>
make_round_f_to_tf32_inTEL(Module& module, uint32_t result_type_id,
                           uint32_t float_value_id);
std::unique_ptr<Instruction>
make_stochastic_round_f_to_f_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t value_id, uint32_t seed_id);
std::unique_ptr<Instruction>
make_clamp_stochastic_round_f_to_s_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t value_id,
                                         uint32_t seed_id);

// ── Extension: INTEL (PredicatedIO) ────────────────────────────────
std::unique_ptr<Instruction>
make_predicated_store_inTEL(Module& module, uint32_t ptr_id,
                            uint32_t object_id, uint32_t predicate_id);
std::unique_ptr<Instruction>
make_predicated_load_inTEL(Module& module, uint32_t result_type_id,
                           uint32_t ptr_id, uint32_t predicate_id,
                           uint32_t default_value_id);

// ── Extension: INTEL (AsmCall) ─────────────────────────────────────
std::unique_ptr<Instruction>
make_asm_call_inTEL(Module& module, uint32_t result_type_id,
                    uint32_t asm_id, uint32_t argument_id);

// ── Extension: INTEL (VariableLengthArray variants) ────────────────
std::unique_ptr<Instruction>
make_untyped_variable_length_array_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t element_type_id,
                                         uint32_t length_id);

// ── Extension: INTEL (FunctionVariants) ────────────────────────────
std::unique_ptr<Instruction>
make_spec_constant_target_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t target_id, uint32_t features_id);
std::unique_ptr<Instruction>
make_spec_constant_capabilities_inTEL(Module& module, uint32_t result_type_id,
                                      uint32_t capabilities_id);

// ── Extension: INTEL (Subgroup2DBlockIO) ──────────────────────────
std::unique_ptr<Instruction>
make_subgroup_2d_block_load_inTEL(Module& module, uint32_t elem_size_id,
                                  uint32_t block_w_id, uint32_t block_h_id,
                                  uint32_t block_count_id,
                                  uint32_t src_base_id, uint32_t mem_w_id,
                                  uint32_t mem_h_id, uint32_t mem_pitch_id,
                                  uint32_t coord_id, uint32_t dst_id);
std::unique_ptr<Instruction>
make_subgroup_2d_block_load_transform_inTEL(Module& module,
                                            uint32_t elem_size_id,
                                            uint32_t block_w_id,
                                            uint32_t block_h_id,
                                            uint32_t block_count_id,
                                            uint32_t src_base_id,
                                            uint32_t mem_w_id,
                                            uint32_t mem_h_id,
                                            uint32_t mem_pitch_id,
                                            uint32_t coord_id,
                                            uint32_t dst_id);
std::unique_ptr<Instruction>
make_subgroup_2d_block_load_transpose_inTEL(Module& module,
                                            uint32_t elem_size_id,
                                            uint32_t block_w_id,
                                            uint32_t block_h_id,
                                            uint32_t block_count_id,
                                            uint32_t src_base_id,
                                            uint32_t mem_w_id,
                                            uint32_t mem_h_id,
                                            uint32_t mem_pitch_id,
                                            uint32_t coord_id,
                                            uint32_t dst_id);
std::unique_ptr<Instruction>
make_subgroup_2d_block_prefetch_inTEL(Module& module,
                                      uint32_t elem_size_id,
                                      uint32_t block_w_id,
                                      uint32_t block_h_id,
                                      uint32_t block_count_id,
                                      uint32_t src_base_id,
                                      uint32_t mem_w_id,
                                      uint32_t mem_h_id,
                                      uint32_t mem_pitch_id,
                                      uint32_t coord_id);
std::unique_ptr<Instruction>
make_subgroup_2d_block_store_inTEL(Module& module, uint32_t elem_size_id,
                                   uint32_t block_w_id, uint32_t block_h_id,
                                   uint32_t block_count_id,
                                   uint32_t src_id, uint32_t dst_base_id,
                                   uint32_t mem_w_id, uint32_t mem_h_id,
                                   uint32_t mem_pitch_id, uint32_t coord_id);

// ── Extension: INTEL (SubgroupMatrixMultiplyAccumulate) ───────────
std::unique_ptr<Instruction>
make_subgroup_matrix_multiply_accumulate_inTEL(Module& module,
                                               uint32_t k_dim_id,
                                               uint32_t matrix_a_id,
                                               uint32_t matrix_b_id,
                                               uint32_t matrix_c_id);

// ── Extension: INTEL (SubgroupAvcMotionEstimation) ──────────────
std::unique_ptr<Instruction>
make_avc_mce_convert_to_ime_payload_inTEL(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_convert_to_ime_result_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_convert_to_ref_payload_inTEL(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_convert_to_ref_result_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_convert_to_sic_payload_inTEL(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_convert_to_sic_result_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_get_motion_vectors_inTEL(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_get_inter_distortions_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_get_best_inter_distortions_inTEL(Module& module,
                                              uint32_t result_type_id,
                                              uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_get_inter_major_shape_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_get_inter_minor_shape_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_get_inter_directions_inTEL(Module& module,
                                        uint32_t result_type_id,
                                        uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_get_inter_motion_vector_count_inTEL(Module& module,
                                                 uint32_t result_type_id,
                                                 uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_get_inter_reference_ids_inTEL(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_convert_to_mce_payload_inTEL(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_convert_to_mce_result_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_convert_to_mce_payload_inTEL(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_convert_to_mce_result_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_get_single_reference_streamin_inTEL(Module& module,
                                                 uint32_t result_type_id,
                                                 uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_get_dual_reference_streamin_inTEL(Module& module,
                                               uint32_t result_type_id,
                                               uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_strip_single_reference_streamout_inTEL(Module& module,
                                                    uint32_t result_type_id,
                                                    uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_strip_dual_reference_streamout_inTEL(Module& module,
                                                  uint32_t result_type_id,
                                                  uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_get_truncated_search_indication_inTEL(Module& module,
                                                   uint32_t result_type_id,
                                                   uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_get_unidirectional_early_search_termination_inTEL(
    Module& module, uint32_t result_type_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_get_weighting_pattern_minimum_motion_vector_inTEL(
    Module& module, uint32_t result_type_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_get_weighting_pattern_minimum_distortion_inTEL(
    Module& module, uint32_t result_type_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ref_convert_to_mce_payload_inTEL(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ref_convert_to_mce_result_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_initialize_inTEL(Module& module, uint32_t result_type_id,
                              uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_set_bilinear_filter_enable_inTEL(Module& module,
                                              uint32_t result_type_id,
                                              uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_get_ipe_luma_shape_inTEL(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_get_best_ipe_luma_distortion_inTEL(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_get_best_ipe_chroma_distortion_inTEL(Module& module,
                                                  uint32_t result_type_id,
                                                  uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_get_packed_ipe_luma_modes_inTEL(Module& module,
                                             uint32_t result_type_id,
                                             uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_get_ipe_chroma_mode_inTEL(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_get_packed_skc_luma_count_threshold_inTEL(Module& module,
                                                       uint32_t result_type_id,
                                                       uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_get_packed_skc_luma_sum_threshold_inTEL(Module& module,
                                                     uint32_t result_type_id,
                                                     uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_get_inter_raw_sads_inTEL(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_get_default_inter_base_multi_reference_penalty_inTEL(
    Module& module, uint32_t result_type_id, uint32_t param1_id,
    uint32_t param2_id);
std::unique_ptr<Instruction>
make_avc_mce_set_inter_base_multi_reference_penalty_inTEL(
    Module& module, uint32_t result_type_id, uint32_t param1_id,
    uint32_t param2_id);
std::unique_ptr<Instruction>
make_avc_mce_get_default_inter_shape_penalty_inTEL(Module& module,
                                                   uint32_t result_type_id,
                                                   uint32_t param1_id,
                                                   uint32_t param2_id);
std::unique_ptr<Instruction>
make_avc_mce_set_inter_shape_penalty_inTEL(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t param1_id,
                                           uint32_t param2_id);
std::unique_ptr<Instruction>
make_avc_mce_get_default_inter_direction_penalty_inTEL(Module& module,
                                                       uint32_t result_type_id,
                                                       uint32_t param1_id,
                                                       uint32_t param2_id);
std::unique_ptr<Instruction>
make_avc_mce_set_inter_direction_penalty_inTEL(Module& module,
                                               uint32_t result_type_id,
                                               uint32_t param1_id,
                                               uint32_t param2_id);
std::unique_ptr<Instruction>
make_avc_mce_get_default_intra_luma_shape_penalty_inTEL(Module& module,
                                                        uint32_t result_type_id,
                                                        uint32_t param1_id,
                                                        uint32_t param2_id);
std::unique_ptr<Instruction>
make_avc_mce_get_default_inter_motion_vector_cost_table_inTEL(Module& module,
                                                              uint32_t result_type_id,
                                                              uint32_t param1_id,
                                                              uint32_t param2_id);
std::unique_ptr<Instruction>
make_avc_mce_get_default_intra_luma_mode_penalty_inTEL(Module& module,
                                                       uint32_t result_type_id,
                                                       uint32_t param1_id,
                                                       uint32_t param2_id);
std::unique_ptr<Instruction>
make_avc_mce_set_source_interlaced_field_polarity_inTEL(Module& module,
                                                        uint32_t result_type_id,
                                                        uint32_t param1_id,
                                                        uint32_t param2_id);
std::unique_ptr<Instruction>
make_avc_mce_set_single_reference_interlaced_field_polarity_inTEL(
    Module& module, uint32_t result_type_id, uint32_t param1_id,
    uint32_t param2_id);
std::unique_ptr<Instruction>
make_ime_ref_window_size_inTEL(Module& module, uint32_t result_type_id,
                               uint32_t param1_id, uint32_t param2_id);
std::unique_ptr<Instruction>
make_ime_set_max_motion_vector_count_inTEL(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t param1_id,
                                           uint32_t param2_id);
std::unique_ptr<Instruction>
make_ime_set_early_search_termination_threshold_inTEL(Module& module,
                                                      uint32_t result_type_id,
                                                      uint32_t param1_id,
                                                      uint32_t param2_id);
std::unique_ptr<Instruction>
make_ime_set_weighted_sad_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t param1_id, uint32_t param2_id);
std::unique_ptr<Instruction>
make_ime_get_streamout_single_reference_major_shape_motion_vectors_inTEL(
    Module& module, uint32_t result_type_id, uint32_t param1_id,
    uint32_t param2_id);
std::unique_ptr<Instruction>
make_ime_get_streamout_single_reference_major_shape_distortions_inTEL(
    Module& module, uint32_t result_type_id, uint32_t param1_id,
    uint32_t param2_id);
std::unique_ptr<Instruction>
make_ime_get_streamout_single_reference_major_shape_reference_ids_inTEL(
    Module& module, uint32_t result_type_id, uint32_t param1_id,
    uint32_t param2_id);
std::unique_ptr<Instruction>
make_ime_get_border_reached_inTEL(Module& module, uint32_t result_type_id,
                                  uint32_t param1_id, uint32_t param2_id);
std::unique_ptr<Instruction>
make_sic_get_motion_vector_mask_inTEL(Module& module, uint32_t result_type_id,
                                      uint32_t param1_id, uint32_t param2_id);
std::unique_ptr<Instruction>
make_sic_set_intra_luma_shape_penalty_inTEL(Module& module,
                                            uint32_t result_type_id,
                                            uint32_t param1_id,
                                            uint32_t param2_id);
std::unique_ptr<Instruction>
make_sic_set_intra_chroma_mode_cost_function_inTEL(Module& module,
                                                   uint32_t result_type_id,
                                                   uint32_t param1_id,
                                                   uint32_t param2_id);
std::unique_ptr<Instruction>
make_sic_set_skc_forward_transform_enable_inTEL(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t param1_id,
                                                uint32_t param2_id);
std::unique_ptr<Instruction>
make_sic_set_block_based_raw_skip_sad_inTEL(Module& module,
                                            uint32_t result_type_id,
                                            uint32_t param1_id,
                                            uint32_t param2_id);
std::unique_ptr<Instruction>
make_sic_evaluate_ipe_inTEL(Module& module, uint32_t result_type_id,
                            uint32_t param1_id, uint32_t param2_id);

// ── Extension: INTEL (ConditionalSpecConstants) ──────────────────
std::unique_ptr<Instruction>
make_conditional_extension_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t extension_id);
std::unique_ptr<Instruction>
make_conditional_entry_point_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t entry_point_id,
                                   uint32_t name_id);
std::unique_ptr<Instruction>
make_conditional_capability_inTEL(Module& module, uint32_t result_type_id,
                                  uint32_t capability_id);
std::unique_ptr<Instruction>
make_conditional_copy_object_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t condition_id,
                                   uint32_t true_value_id,
                                   uint32_t false_value_id);

// ── Extension: INTEL (VMEImage) ──────────────────────────────────
std::unique_ptr<Instruction>
make_vme_image_inTEL(Module& module, uint32_t result_type_id,
                     uint32_t image_type_id, uint32_t sampler_id);

// ── Extension: INTEL (AvcMotionEstimation continued) ─────────────
std::unique_ptr<Instruction>
make_avc_mce_set_ac_only_haar_inTEL(Module& module, uint32_t result_type_id,
                                    uint32_t param_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_set_unidirectional_mix_disable_inTEL(Module& module,
                                                  uint32_t result_type_id,
                                                  uint32_t param_id,
                                                  uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ref_set_bidirectional_mix_disable_inTEL(Module& module,
                                                 uint32_t result_type_id,
                                                 uint32_t param_id,
                                                 uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ref_set_bilinear_filter_enable_inTEL(Module& module,
                                              uint32_t result_type_id,
                                              uint32_t param_id,
                                              uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_set_dual_reference_interlaced_field_polarities_inTEL(
    Module& module, uint32_t result_type_id, uint32_t id1_id,
    uint32_t id2_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_get_inter_reference_interlaced_field_polarities_inTEL(
    Module& module, uint32_t result_type_id, uint32_t id1_id,
    uint32_t id2_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_initialize_inTEL(Module& module, uint32_t result_type_id,
                              uint32_t id1_id, uint32_t id2_id,
                              uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_set_single_reference_inTEL(Module& module,
                                        uint32_t result_type_id,
                                        uint32_t id1_id, uint32_t id2_id,
                                        uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_evaluate_with_single_reference_inTEL(Module& module,
                                                  uint32_t result_type_id,
                                                  uint32_t id1_id,
                                                  uint32_t id2_id,
                                                  uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_evaluate_with_single_reference_streamout_inTEL(
    Module& module, uint32_t result_type_id, uint32_t id1_id,
    uint32_t id2_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_get_streamout_dual_reference_major_shape_motion_vectors_inTEL(
    Module& module, uint32_t result_type_id, uint32_t id1_id,
    uint32_t id2_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_get_streamout_dual_reference_major_shape_distortions_inTEL(
    Module& module, uint32_t result_type_id, uint32_t id1_id,
    uint32_t id2_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_get_streamout_dual_reference_major_shape_reference_ids_inTEL(
    Module& module, uint32_t result_type_id, uint32_t id1_id,
    uint32_t id2_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ref_evaluate_with_single_reference_inTEL(Module& module,
                                                  uint32_t result_type_id,
                                                  uint32_t id1_id,
                                                  uint32_t id2_id,
                                                  uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ref_evaluate_with_multi_reference_inTEL(Module& module,
                                                 uint32_t result_type_id,
                                                 uint32_t id1_id,
                                                 uint32_t id2_id,
                                                 uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_evaluate_with_single_reference_inTEL(Module& module,
                                                  uint32_t result_type_id,
                                                  uint32_t id1_id,
                                                  uint32_t id2_id,
                                                  uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_evaluate_with_multi_reference_inTEL(Module& module,
                                                 uint32_t result_type_id,
                                                 uint32_t id1_id,
                                                 uint32_t id2_id,
                                                 uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_mce_set_motion_vector_cost_function_inTEL(Module& module,
                                                   uint32_t result_type_id,
                                                   uint32_t id1_id,
                                                   uint32_t id2_id,
                                                   uint32_t id3_id,
                                                   uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_set_dual_reference_inTEL(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t id1_id, uint32_t id2_id,
                                      uint32_t id3_id,
                                      uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_adjust_ref_offset_inTEL(Module& module,
                                     uint32_t result_type_id,
                                     uint32_t id1_id, uint32_t id2_id,
                                     uint32_t id3_id,
                                     uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_evaluate_with_dual_reference_inTEL(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t id1_id,
                                                uint32_t id2_id,
                                                uint32_t id3_id,
                                                uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_evaluate_with_single_reference_streamin_inTEL(Module& module,
                                                           uint32_t result_type_id,
                                                           uint32_t id1_id,
                                                           uint32_t id2_id,
                                                           uint32_t id3_id,
                                                           uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_evaluate_with_dual_reference_streamout_inTEL(Module& module,
                                                          uint32_t result_type_id,
                                                          uint32_t id1_id,
                                                          uint32_t id2_id,
                                                          uint32_t id3_id,
                                                          uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ime_evaluate_with_single_reference_streaminout_inTEL(
    Module& module, uint32_t result_type_id, uint32_t id1_id,
    uint32_t id2_id, uint32_t id3_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ref_evaluate_with_dual_reference_inTEL(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t id1_id,
                                                uint32_t id2_id,
                                                uint32_t id3_id,
                                                uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_ref_evaluate_with_multi_reference_interlaced_inTEL(
    Module& module, uint32_t result_type_id, uint32_t id1_id,
    uint32_t id2_id, uint32_t id3_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_set_intra_luma_mode_cost_function_inTEL(Module& module,
                                                     uint32_t result_type_id,
                                                     uint32_t id1_id,
                                                     uint32_t id2_id,
                                                     uint32_t id3_id,
                                                     uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_evaluate_with_dual_reference_inTEL(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t id1_id,
                                                uint32_t id2_id,
                                                uint32_t id3_id,
                                                uint32_t payload_id);
std::unique_ptr<Instruction>
make_avc_sic_evaluate_with_multi_reference_interlaced_inTEL(
    Module& module, uint32_t result_type_id, uint32_t id1_id,
    uint32_t id2_id, uint32_t id3_id, uint32_t payload_id);

// ── Extension: INTEL (Asm + Bitwise + Architecture) ─────────────
std::unique_ptr<Instruction>
make_asm_target_inTEL(Module& module, uint32_t result_type_id,
                      uint32_t target_id);
std::unique_ptr<Instruction>
make_asm_inTEL(Module& module, uint32_t result_type_id,
               uint32_t asm_type_id, uint32_t target_id,
               uint32_t instructions_id, uint32_t constraints_id);
std::unique_ptr<Instruction>
make_bitwise_function_inTEL(Module& module, uint32_t result_type_id,
                            uint32_t a_id, uint32_t b_id,
                            uint32_t c_id, uint32_t lut_index_id);
std::unique_ptr<Instruction>
make_spec_constant_architecture_inTEL(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t category_id,
                                      uint32_t family_id,
                                      uint32_t opcode_id,
                                      uint32_t architecture_id);

// ── Extension: INTEL (Penalty Cost Tables) ───────────────────────
std::unique_ptr<Instruction>
make_avc_mce_get_default_high_penalty_cost_table_inTEL(
    Module& module, uint32_t result_type_id, uint32_t param_id);
std::unique_ptr<Instruction>
make_avc_mce_get_default_medium_penalty_cost_table_inTEL(
    Module& module, uint32_t result_type_id, uint32_t param_id);
std::unique_ptr<Instruction>
make_avc_mce_get_default_low_penalty_cost_table_inTEL(
    Module& module, uint32_t result_type_id, uint32_t param_id);
std::unique_ptr<Instruction>
make_avc_mce_get_default_non_dc_luma_intra_penalty_inTEL(
    Module& module, uint32_t result_type_id, uint32_t param_id);
std::unique_ptr<Instruction>
make_avc_mce_get_default_intra_chroma_mode_base_penalty_inTEL(
    Module& module, uint32_t result_type_id, uint32_t param_id);

// ── Extension: INTEL (AvcType) ───────────────────────────────────
std::unique_ptr<Instruction>
make_type_avc_ime_payload_inTEL(Module& module, uint32_t result_id);
std::unique_ptr<Instruction>
make_type_avc_ref_payload_inTEL(Module& module, uint32_t result_id);
std::unique_ptr<Instruction>
make_type_avc_sic_payload_inTEL(Module& module, uint32_t result_id);
std::unique_ptr<Instruction>
make_type_avc_mce_payload_inTEL(Module& module, uint32_t result_id);
std::unique_ptr<Instruction>
make_type_avc_mce_result_inTEL(Module& module, uint32_t result_id);
std::unique_ptr<Instruction>
make_type_avc_ime_result_inTEL(Module& module, uint32_t result_id);
std::unique_ptr<Instruction>
make_type_avc_ime_result_single_reference_streamout_inTEL(
    Module& module, uint32_t result_id);
std::unique_ptr<Instruction>
make_type_avc_ime_result_dual_reference_streamout_inTEL(
    Module& module, uint32_t result_id);
std::unique_ptr<Instruction>
make_type_avc_ime_single_reference_streamin_inTEL(Module& module,
                                                  uint32_t result_id);
std::unique_ptr<Instruction>
make_type_avc_ime_dual_reference_streamin_inTEL(Module& module,
                                                uint32_t result_id);
std::unique_ptr<Instruction>
make_type_avc_ref_result_inTEL(Module& module, uint32_t result_id);
std::unique_ptr<Instruction>
make_type_avc_sic_result_inTEL(Module& module, uint32_t result_id);

// ── Extension: INTEL (Other simple ops) ──────────────────────────
std::unique_ptr<Instruction>
make_loop_control_inTEL(Module& module, uint32_t loop_control_id);
std::unique_ptr<Instruction>
make_alias_domain_decl_inTEL(Module& module, uint32_t result_id);
std::unique_ptr<Instruction>
make_type_vme_image_inTEL(Module& module, uint32_t result_id,
                          uint32_t image_type_id);
std::unique_ptr<Instruction>
make_pause_inTEL(Module& module, uint32_t clocks_id);

// ── Extension: INTEL (Continued composites) ──────────────────────
std::unique_ptr<Instruction>
make_type_struct_continued_inTEL(Module& module, uint32_t type_id);
std::unique_ptr<Instruction>
make_constant_composite_continued_inTEL(Module& module, uint32_t operand_id);
std::unique_ptr<Instruction>
make_spec_constant_composite_continued_inTEL(Module& module,
                                             uint32_t operand_id);
std::unique_ptr<Instruction>
make_composite_construct_continued_inTEL(Module& module, uint32_t operand_id);
std::unique_ptr<Instruction>
make_alias_scope_decl_inTEL(Module& module, uint32_t result_id,
                            uint32_t domain_id);
std::unique_ptr<Instruction>
make_alias_scope_list_decl_inTEL(Module& module, uint32_t result_id,
                                 uint32_t scope1_id, uint32_t scope2_id);
std::unique_ptr<Instruction>
make_type_buffer_surface_inTEL(Module& module, uint32_t result_id,
                               uint32_t access_qualifier_id);

// ── Extension: INTEL (FME/BME Initialize) ────────────────────────
std::unique_ptr<Instruction>
make_fme_initialize_inTEL(Module& module, uint32_t result_type_id,
                          uint32_t src_coord_id, uint32_t mv_id,
                          uint32_t major_shapes_id, uint32_t minor_shapes_id,
                          uint32_t direction_id, uint32_t pixel_res_id);
std::unique_ptr<Instruction>
make_bme_initialize_inTEL(Module& module, uint32_t result_type_id,
                          uint32_t src_coord_id, uint32_t mv_id,
                          uint32_t major_shapes_id, uint32_t minor_shapes_id,
                          uint32_t direction_id, uint32_t pixel_res_id);

// ── Extension: INTEL (SicConfigure) ──────────────────────────────
std::unique_ptr<Instruction>
make_sic_configure_skc_inTEL(Module& module, uint32_t result_type_id,
                             uint32_t skip_blk_part_id,
                             uint32_t skip_mv_mask_id, uint32_t mv_id,
                             uint32_t bi_weight_id, uint32_t sad_adj_id,
                             uint32_t payload_id);
std::unique_ptr<Instruction>
make_sic_configure_ipe_luma_inTEL(Module& module, uint32_t result_type_id,
                                  uint32_t luma_part_mask_id,
                                  uint32_t neighbour_avail_id,
                                  uint32_t left_edge_id,
                                  uint32_t ul_corner_id,
                                  uint32_t upper_edge_id,
                                  uint32_t ur_corner_id,
                                  uint32_t payload_id);

// ── Extension: INTEL (DualRef Streamin) ──────────────────────────
std::unique_ptr<Instruction>
make_ime_evaluate_with_dual_reference_streamin_inTEL(
    Module& module, uint32_t result_type_id, uint32_t src_id,
    uint32_t fwd_id, uint32_t bwd_id, uint32_t payload_id,
    uint32_t streamin_id);
std::unique_ptr<Instruction>
make_ime_evaluate_with_dual_reference_streaminout_inTEL(
    Module& module, uint32_t result_type_id, uint32_t src_id,
    uint32_t fwd_id, uint32_t bwd_id, uint32_t payload_id,
    uint32_t streamin_id);

// ── Extension: INTEL (ArbitraryFloat ALTERA) ─────────────────────
std::unique_ptr<Instruction>
make_arbitrary_float_log_inTEL(Module& module, uint32_t result_type_id,
                               uint32_t a_id, uint32_t ma_id,
                               uint32_t mresult_id, uint32_t subnormal_id,
                               uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_log2_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t a_id, uint32_t ma_id,
                                uint32_t mresult_id, uint32_t subnormal_id,
                                uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_log10_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t a_id, uint32_t ma_id,
                                 uint32_t mresult_id, uint32_t subnormal_id,
                                 uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_log1p_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t a_id, uint32_t ma_id,
                                 uint32_t mresult_id, uint32_t subnormal_id,
                                 uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_exp_inTEL(Module& module, uint32_t result_type_id,
                               uint32_t a_id, uint32_t ma_id,
                               uint32_t mresult_id, uint32_t subnormal_id,
                               uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_exp2_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t a_id, uint32_t ma_id,
                                uint32_t mresult_id, uint32_t subnormal_id,
                                uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_exp10_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t a_id, uint32_t ma_id,
                                 uint32_t mresult_id, uint32_t subnormal_id,
                                 uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_expm1_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t a_id, uint32_t ma_id,
                                 uint32_t mresult_id, uint32_t subnormal_id,
                                 uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_sin_inTEL(Module& module, uint32_t result_type_id,
                               uint32_t a_id, uint32_t ma_id,
                               uint32_t mresult_id, uint32_t subnormal_id,
                               uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_cos_inTEL(Module& module, uint32_t result_type_id,
                               uint32_t a_id, uint32_t ma_id,
                               uint32_t mresult_id, uint32_t subnormal_id,
                               uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_sincos_inTEL(Module& module, uint32_t result_type_id,
                                  uint32_t a_id, uint32_t ma_id,
                                  uint32_t mresult_id, uint32_t subnormal_id,
                                  uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_sin_pi_inTEL(Module& module, uint32_t result_type_id,
                                  uint32_t a_id, uint32_t ma_id,
                                  uint32_t mresult_id, uint32_t subnormal_id,
                                  uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_cos_pi_inTEL(Module& module, uint32_t result_type_id,
                                  uint32_t a_id, uint32_t ma_id,
                                  uint32_t mresult_id, uint32_t subnormal_id,
                                  uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_asin_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t a_id, uint32_t ma_id,
                                uint32_t mresult_id, uint32_t subnormal_id,
                                uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_asin_pi_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t a_id, uint32_t ma_id,
                                   uint32_t mresult_id, uint32_t subnormal_id,
                                   uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_acos_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t a_id, uint32_t m1_id,
                                uint32_t mout_id,
                                uint32_t enable_subnormals_id,
                                uint32_t rounding_mode_id,
                                uint32_t rounding_accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_atan_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t a_id, uint32_t ma_id,
                                uint32_t mresult_id, uint32_t subnormal_id,
                                uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_atan_pi_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t a_id, uint32_t ma_id,
                                   uint32_t mresult_id, uint32_t subnormal_id,
                                   uint32_t rounding_id, uint32_t accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_acos_pi_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t a_id, uint32_t m1_id,
                                   uint32_t mout_id,
                                   uint32_t enable_subnormals_id,
                                   uint32_t rounding_mode_id,
                                   uint32_t rounding_accuracy_id);
std::unique_ptr<Instruction>
make_arbitrary_float_atan2_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t a_id, uint32_t ma_id,
                                 uint32_t b_id, uint32_t mb_id,
                                 uint32_t mresult_id, uint32_t subnormal_id);
std::unique_ptr<Instruction>
make_arbitrary_float_pow_inTEL(Module& module, uint32_t result_type_id,
                               uint32_t a_id, uint32_t ma_id,
                               uint32_t b_id, uint32_t mb_id,
                               uint32_t mresult_id, uint32_t subnormal_id);
std::unique_ptr<Instruction>
make_arbitrary_float_powr_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t a_id, uint32_t ma_id,
                                uint32_t b_id, uint32_t mb_id,
                                uint32_t mresult_id, uint32_t subnormal_id);
std::unique_ptr<Instruction>
make_arbitrary_float_pown_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t a_id, uint32_t ma_id,
                                uint32_t b_id, uint32_t mb_id,
                                uint32_t mresult_id, uint32_t subnormal_id);

// ── Extension: INTEL (SicConfigureIpeLumaChroma) ─────────────────
std::unique_ptr<Instruction>
make_sic_configure_ipe_luma_chroma_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t luma_part_mask_id,
                                         uint32_t neighbour_avail_id,
                                         uint32_t left_edge_id,
                                         uint32_t ul_corner_id,
                                         uint32_t upper_edge_id,
                                         uint32_t ur_corner_id,
                                         uint32_t payload_id);

// ── Instruction subclasses: Extension INTEL ───────────────────────────
// Typed accessors + word facades for every INTEL instruction family, so that
// instruction-specific word handling lives in the Instruction subclasses.

class UCountZerosInstruction : public Instruction {
public:
    virtual ~UCountZerosInstruction() = default;
    UCountZerosInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id(uint32_t opcode)
    {
        switch (opcode) {
        case static_cast<uint32_t>(spv::Op::OpUCountLeadingZerosINTEL):
            return static_cast<uint32_t>(spv::Op::OpUCountLeadingZerosINTEL);
        case static_cast<uint32_t>(spv::Op::OpUCountTrailingZerosINTEL):
            return static_cast<uint32_t>(spv::Op::OpUCountTrailingZerosINTEL);
        default:
            return static_cast<uint32_t>(spv::Op::OpUCountZerosINTEL);
        }
    }

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpUCountZerosINTEL); }

    static constexpr std::array<uint32_t, 3> matching_opcodes()
    {
        return {
            static_cast<uint32_t>(spv::Op::OpUCountZerosINTEL),
            static_cast<uint32_t>(spv::Op::OpUCountLeadingZerosINTEL),
            static_cast<uint32_t>(spv::Op::OpUCountTrailingZerosINTEL)
        };
    }

    uint32_t result_type() const noexcept;
    uint32_t operand1() const noexcept;
    uint32_t operand2() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void set_operand1(uint32_t id) noexcept;
    void set_operand2(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class ConstantFunctionPointerInstruction : public Instruction {
public:
    virtual ~ConstantFunctionPointerInstruction() = default;
    ConstantFunctionPointerInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpConstantFunctionPointerINTEL); }

    uint32_t result_type() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    uint32_t function_id() const noexcept;
    void set_function_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class FunctionPointerCallInstruction : public Instruction {
public:
    virtual ~FunctionPointerCallInstruction() = default;
    FunctionPointerCallInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpFunctionPointerCallINTEL); }

    uint32_t result_type() const noexcept;
    uint32_t function_id() const noexcept;
    uint32_t operand() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void set_function_id(uint32_t id) noexcept;
    void set_operand(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class MaskedGatherInstruction : public Instruction {
public:
    virtual ~MaskedGatherInstruction() = default;
    MaskedGatherInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpMaskedGatherINTEL); }

    uint32_t result_type() const noexcept;
    uint32_t ptr_vector_id() const noexcept;
    uint32_t alignment_id() const noexcept;
    uint32_t mask_id() const noexcept;
    uint32_t fill_empty_id() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void set_ptr_vector_id(uint32_t id) noexcept;
    void set_alignment_id(uint32_t id) noexcept;
    void set_mask_id(uint32_t id) noexcept;
    void set_fill_empty_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class MaskedScatterInstruction : public Instruction {
public:
    virtual ~MaskedScatterInstruction();
    MaskedScatterInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpMaskedScatterINTEL); }

    uint32_t input_vector_id() const noexcept;
    void set_input_vector_id(uint32_t id) noexcept;
    uint32_t result_type() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void set_ptr_vector_id(uint32_t id) noexcept;
    void set_alignment_id(uint32_t id) noexcept;
    void set_mask_id(uint32_t id) noexcept;
    uint32_t fill_empty_id() const noexcept;
    void set_fill_empty_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class VariableLengthArrayInstruction : public Instruction {
public:
    virtual ~VariableLengthArrayInstruction() = default;
    VariableLengthArrayInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpVariableLengthArrayINTEL); }

    uint32_t result_type() const noexcept;
    uint32_t length_id() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void set_length_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class SaveMemoryInstruction : public Instruction {
public:
    virtual ~SaveMemoryInstruction() = default;
    SaveMemoryInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpSaveMemoryINTEL); }

    uint32_t ptr_id() const noexcept;
    void set_ptr_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class RestoreMemoryInstruction : public Instruction {
public:
    virtual ~RestoreMemoryInstruction() = default;
    RestoreMemoryInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpRestoreMemoryINTEL); }

    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class SubgroupSwapInstruction : public Instruction {
public:
    virtual ~SubgroupSwapInstruction() = default;
    SubgroupSwapInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpSubgroupSwapINTEL); }

    static constexpr std::array<uint32_t, 5> matching_opcodes()
    {
        return {
            static_cast<uint32_t>(spv::Op::OpSubgroupSwapINTEL),
            static_cast<uint32_t>(spv::Op::OpSubgroupShuffleINTEL),
            static_cast<uint32_t>(spv::Op::OpSubgroupShuffleDownINTEL),
            static_cast<uint32_t>(spv::Op::OpSubgroupShuffleUpINTEL),
            static_cast<uint32_t>(spv::Op::OpSubgroupShuffleXorINTEL)
        };
    }

    uint32_t result_type() const noexcept;
    uint32_t current_id() const noexcept;
    uint32_t next_id() const noexcept;
    uint32_t delta_id() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void set_current_id(uint32_t id) noexcept;
    void set_next_id(uint32_t id) noexcept;
    void set_delta_id(uint32_t id) noexcept;
    void set_previous_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class SubgroupBlockInstruction : public Instruction {
public:
    virtual ~SubgroupBlockInstruction() = default;
    SubgroupBlockInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpSubgroupBlockReadINTEL); }

    static constexpr std::array<uint32_t, 6> matching_opcodes()
    {
        return {
            static_cast<uint32_t>(spv::Op::OpSubgroupBlockReadINTEL),
            static_cast<uint32_t>(spv::Op::OpSubgroupBlockWriteINTEL),
            static_cast<uint32_t>(spv::Op::OpSubgroupImageBlockReadINTEL),
            static_cast<uint32_t>(spv::Op::OpSubgroupImageBlockWriteINTEL),
            static_cast<uint32_t>(spv::Op::OpSubgroupImageMediaBlockReadINTEL),
            static_cast<uint32_t>(spv::Op::OpSubgroupImageMediaBlockWriteINTEL)
        };
    }

    uint32_t result_type() const noexcept;
    uint32_t data_id() const noexcept;
    uint32_t ptr_id() const noexcept;
    uint32_t image_id() const noexcept;
    uint32_t coordinate_id() const noexcept;
    uint32_t width_id() const noexcept;
    uint32_t height_id() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void set_data_id(uint32_t id) noexcept;
    void set_ptr_id(uint32_t id) noexcept;
    void set_image_id(uint32_t id) noexcept;
    void set_coordinate_id(uint32_t id) noexcept;
    void set_width_id(uint32_t id) noexcept;
    void set_height_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class ConvertHandleInstruction : public Instruction {
public:
    virtual ~ConvertHandleInstruction() = default;
    ConvertHandleInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpConvertHandleToImageINTEL); }

    static constexpr std::array<uint32_t, 3> matching_opcodes()
    {
        return {
            static_cast<uint32_t>(spv::Op::OpConvertHandleToImageINTEL),
            static_cast<uint32_t>(spv::Op::OpConvertHandleToSamplerINTEL),
            static_cast<uint32_t>(spv::Op::OpConvertHandleToSampledImageINTEL)
        };
    }

    uint32_t result_type() const noexcept;
    uint32_t handle_id() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void set_handle_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class ClampInstruction : public Instruction {
public:
    virtual ~ClampInstruction() = default;
    ClampInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpClampConvertFToSINTEL); }

    static constexpr std::array<uint32_t, 2> matching_opcodes()
    {
        return {
            static_cast<uint32_t>(spv::Op::OpClampConvertFToSINTEL),
            static_cast<uint32_t>(spv::Op::OpClampStochasticRoundFToSINTEL)
        };
    }

    uint32_t result_type() const noexcept;
    uint32_t convert_id() const noexcept;
    uint32_t seed_id() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void set_convert_id(uint32_t id) noexcept;
    void set_seed_id(uint32_t id) noexcept;
    void set_next_seed_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class PredicatedInstruction : public Instruction {
public:
    virtual ~PredicatedInstruction() = default;
    PredicatedInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpPredicatedStoreINTEL); }

    static constexpr std::array<uint32_t, 2> matching_opcodes()
    {
        return {
            static_cast<uint32_t>(spv::Op::OpPredicatedStoreINTEL),
            static_cast<uint32_t>(spv::Op::OpPredicatedLoadINTEL)
        };
    }

    uint32_t result_type() const noexcept;
    uint32_t ptr_id() const noexcept;
    uint32_t predicate_id() const noexcept;
    uint32_t default_value_id() const noexcept;
    uint32_t object_id() const noexcept;
    uint32_t store_ptr_id() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void set_ptr_id(uint32_t id) noexcept;
    void set_predicate_id(uint32_t id) noexcept;
    void set_default_value_id(uint32_t id) noexcept;
    void set_object_id(uint32_t id) noexcept;
    void set_store_ptr_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class AsmInstruction : public Instruction {
public:
    virtual ~AsmInstruction() = default;
    AsmInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpAsmCallINTEL); }

    uint32_t result_type() const noexcept;
    uint32_t assembly_id() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void set_assembly_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class SpecConstantInstruction : public Instruction {
public:
    virtual ~SpecConstantInstruction() = default;
    SpecConstantInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpSpecConstantTargetINTEL); }

    uint32_t result_type() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class ConditionalInstruction : public Instruction {
public:
    virtual ~ConditionalInstruction() = default;
    ConditionalInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpConditionalCapabilityINTEL); }

    static constexpr std::array<uint32_t, 4> matching_opcodes()
    {
        return {
            static_cast<uint32_t>(spv::Op::OpConditionalCapabilityINTEL),
            static_cast<uint32_t>(spv::Op::OpConditionalExtensionINTEL),
            static_cast<uint32_t>(spv::Op::OpConditionalEntryPointINTEL),
            static_cast<uint32_t>(spv::Op::OpConditionalCopyObjectINTEL)
        };
    }

    uint32_t result_type() const noexcept;
    uint32_t condition_id() const noexcept;
    uint32_t extension_id() const noexcept;
    uint32_t entry_point_id() const noexcept;
    uint32_t name_id() const noexcept;
    uint32_t true_value_id() const noexcept;
    uint32_t false_value_id() const noexcept;
    uint32_t capability_id() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void set_condition_id(uint32_t id) noexcept;
    void set_extension_id(uint32_t id) noexcept;
    void set_entry_point_id(uint32_t id) noexcept;
    void set_name_id(uint32_t id) noexcept;
    void set_true_value_id(uint32_t id) noexcept;
    void set_false_value_id(uint32_t id) noexcept;
    void set_capability_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

class VmeImageInstruction : public Instruction {
public:
    virtual ~VmeImageInstruction() = default;
    VmeImageInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpVmeImageINTEL); }

    uint32_t result_type() const noexcept;
    uint32_t image_id() const noexcept;
    uint32_t coordinate_id() const noexcept;
    uint32_t width_id() const noexcept;
    uint32_t height_id() const noexcept;
    uint32_t data_id() const noexcept;
    void set_result_type(uint32_t id) noexcept;
    void set_image_id(uint32_t id) noexcept;
    void set_coordinate_id(uint32_t id) noexcept;
    void set_width_id(uint32_t id) noexcept;
    void set_height_id(uint32_t id) noexcept;
    void set_data_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

}  // namespace spirv_rewriter

#endif  // SPIRV_REWRITER_INSTRUCTION_INTEL_HPP
