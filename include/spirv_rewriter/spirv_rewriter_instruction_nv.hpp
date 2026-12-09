#ifndef SPIRV_REWRITER_INSTRUCTION_NV_HPP
#define SPIRV_REWRITER_INSTRUCTION_NV_HPP

#include "spirv_rewriter/spirv_rewriter_instruction.hpp"
#include "spirv_rewriter/spirv_rewriter_builders.hpp"


namespace spirv_rewriter {

// ── Extension: NV HitObject ──────────────────────────────────────
std::unique_ptr<Instruction>
make_hitobject_get_world_to_object_nv(Module& module, uint32_t result_type_id,
                                      uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_object_to_world_nv(Module& module, uint32_t result_type_id,
                                      uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_object_ray_direction_nv(Module& module, uint32_t result_type_id,
                                           uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_object_ray_origin_nv(Module& module, uint32_t result_type_id,
                                        uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_world_ray_direction_nv(Module& module, uint32_t result_type_id,
                                          uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_world_ray_origin_nv(Module& module, uint32_t result_type_id,
                                       uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_ray_t_max_nv(Module& module, uint32_t result_type_id,
                                uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_ray_t_min_nv(Module& module, uint32_t result_type_id,
                                uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_hit_kind_nv(Module& module, uint32_t result_type_id,
                               uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_primitive_index_nv(Module& module, uint32_t result_type_id,
                                      uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_geometry_index_nv(Module& module, uint32_t result_type_id,
                                     uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_instance_id_nv(Module& module, uint32_t result_type_id,
                                  uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_instance_custom_index_nv(Module& module, uint32_t result_type_id,
                                            uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_is_empty_nv(Module& module, uint32_t result_type_id,
                           uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_is_hit_nv(Module& module, uint32_t result_type_id,
                         uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_is_miss_nv(Module& module, uint32_t result_type_id,
                          uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_current_time_nv(Module& module, uint32_t result_type_id,
                                   uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_shader_binding_table_record_index_nv(
    Module& module, uint32_t result_type_id, uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_shader_record_buffer_handle_nv(
    Module& module, uint32_t result_type_id, uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_record_empty_nv(Module& module, uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_trace_ray_nv(Module& module, uint32_t hitobject_id,
                            uint32_t ray_desc_id, uint32_t flags_id,
                            uint32_t ray_t_min_id, uint32_t ray_t_max_id,
                            uint32_t closest_hit_id, uint32_t miss_id,
                            uint32_t intersection_id, uint32_t callable_id,
                            uint32_t payload_id);
std::unique_ptr<Instruction>
make_hitobject_record_hit_nv(Module& module, uint32_t hitobject_id,
                             uint32_t ray_desc_id, uint32_t hit_kind_id,
                             uint32_t geometry_index_id,
                             uint32_t primitive_index_id,
                             uint32_t intersection_id, uint32_t callable_id,
                             uint32_t miss_id, uint32_t closest_hit_id,
                             uint32_t ray_t_min_id, uint32_t ray_t_max_id,
                             uint32_t payload_id, uint32_t attributes_id);
std::unique_ptr<Instruction>
make_hitobject_record_hit_with_index_nv(Module& module, uint32_t hitobject_id,
                                        uint32_t ray_desc_id, uint32_t hit_kind_id,
                                        uint32_t geometry_index_id,
                                        uint32_t primitive_index_id,
                                        uint32_t intersection_id, uint32_t callable_id,
                                        uint32_t miss_id, uint32_t closest_hit_id,
                                        uint32_t ray_t_min_id, uint32_t ray_t_max_id,
                                        uint32_t payload_id, uint32_t attributes_id,
                                        uint32_t hit_index_id);
std::unique_ptr<Instruction>
make_hitobject_record_miss_nv(Module& module, uint32_t hitobject_id,
                              uint32_t ray_desc_id, uint32_t miss_id,
                              uint32_t intersection_id, uint32_t callable_id,
                              uint32_t payload_id);
std::unique_ptr<Instruction>
make_hitobject_execute_shader_nv(Module& module, uint32_t hitobject_id,
                                 uint32_t intersection_id, uint32_t callable_id,
                                 uint32_t payload_id);

// ── Extension: NV (HitObject Motion) ─────────────────────────────
std::unique_ptr<Instruction>
make_hitobject_record_hit_motion_nv(Module& module, uint32_t hitobject_id,
                                    uint32_t accel_id, uint32_t instance_id,
                                    uint32_t primitive_id,
                                    uint32_t geometry_index_id);
std::unique_ptr<Instruction>
make_hitobject_record_hit_with_index_motion_nv(
    Module& module, uint32_t hitobject_id, uint32_t accel_id,
    uint32_t instance_id, uint32_t primitive_id,
    uint32_t geometry_index_id);
std::unique_ptr<Instruction>
make_hitobject_record_miss_motion_nv(Module& module, uint32_t hitobject_id,
                                     uint32_t sbt_index_id,
                                     uint32_t origin_id, uint32_t tmin_id,
                                     uint32_t direction_id,
                                     uint32_t payload_id);
std::unique_ptr<Instruction>
make_hitobject_trace_ray_motion_nv(Module& module, uint32_t hitobject_id,
                                   uint32_t accel_id, uint32_t rayflags_id,
                                   uint32_t cullmask_id,
                                   uint32_t sbt_record_offset_id,
                                   uint32_t sbt_stride_id,
                                   uint32_t miss_index_id,
                                   uint32_t payload_id);

// ── Extension: NV (HitObject Sphere/LSS Getters) ─────────────────
std::unique_ptr<Instruction>
make_hitobject_get_sphere_position_nv(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_sphere_radius_nv(Module& module, uint32_t result_type_id,
                                    uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_lss_positions_nv(Module& module, uint32_t result_type_id,
                                    uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_lss_radii_nv(Module& module, uint32_t result_type_id,
                                uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_is_sphere_hit_nv(Module& module, uint32_t result_type_id,
                                uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_is_lss_hit_nv(Module& module, uint32_t result_type_id,
                             uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_get_attributes_nv(Module& module, uint32_t result_type_id,
                                 uint32_t hitobject_id,
                                 uint32_t attribute_id);
std::unique_ptr<Instruction>
make_hitobject_get_cluster_id_nv(Module& module, uint32_t result_type_id,
                                 uint32_t hitobject_id);

// ── Extension: NV (Thread Reorder) ───────────────────────────────
std::unique_ptr<Instruction>
make_reorder_thread_with_hitobject_nv(Module& module, uint32_t hitobject_id,
                                      uint32_t hint_id, uint32_t bits_id);
std::unique_ptr<Instruction>
make_reorder_thread_with_hint_nv(Module& module, uint32_t hint_id,
                                 uint32_t bits_id);

// ── Extension: NV (Type Declaration) ─────────────────────────────
std::unique_ptr<Instruction>
make_type_hitobject_nv(Module& module, uint32_t result_id);
std::unique_ptr<Instruction>
make_type_cooperative_matrix_nv(Module& module, uint32_t result_id,
                                uint32_t component_type_id,
                                uint32_t execution_scope_id,
                                uint32_t rows_id, uint32_t columns_id);

// ── Extension: NV (RayQuery Sphere/LSS Getters) ──────────────────
std::unique_ptr<Instruction>
make_ray_query_get_intersection_sphere_position_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_sphere_radius_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_lss_positions_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_lss_radii_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_lss_hit_value_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_is_sphere_hit_nv(Module& module, uint32_t result_type_id,
                                uint32_t rayquery_id, uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_is_lss_hit_nv(Module& module, uint32_t result_type_id,
                             uint32_t rayquery_id, uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_cluster_id_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);

// ── Extension: NV (Ray Tracing) ──────────────────────────────────
std::unique_ptr<Instruction>
make_ignore_intersection_nv(Module& module);
std::unique_ptr<Instruction>
make_terminate_ray_nv(Module& module);
std::unique_ptr<Instruction>
make_trace_nv(Module& module, uint32_t accel_id, uint32_t rayflags_id,
              uint32_t cullmask_id, uint32_t sbtoffset_id,
              uint32_t sbtstride_id);
std::unique_ptr<Instruction>
make_trace_motion_nv(Module& module, uint32_t accel_id,
                     uint32_t rayflags_id, uint32_t cullmask_id,
                     uint32_t sbtoffset_id, uint32_t sbtstride_id);
std::unique_ptr<Instruction>
make_trace_ray_motion_nv(Module& module, uint32_t accel_id,
                         uint32_t rayflags_id, uint32_t cullmask_id,
                         uint32_t sbtoffset_id, uint32_t sbtstride_id,
                         uint32_t miss_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_execute_callable_nv(Module& module, uint32_t sbtindex_id,
                         uint32_t calldata_id);
std::unique_ptr<Instruction>
make_write_packed_primitive_indices_4x8_nv(Module& module,
                                           uint32_t index_offset_id,
                                           uint32_t packed_indices_id);
std::unique_ptr<Instruction>
make_fetch_micro_triangle_vertex_position_nv(Module& module,
                                             uint32_t result_type_id,
                                             uint32_t accel_id,
                                             uint32_t instance_id,
                                             uint32_t geometry_index_id);
std::unique_ptr<Instruction>
make_fetch_micro_triangle_vertex_barycentric_nv(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t accel_id,
                                                uint32_t instance_id,
                                                uint32_t geometry_index_id);

// ── Extension: NV (Cooperative Matrix) ───────────────────────────
std::unique_ptr<Instruction>
make_cooperative_matrix_transpose_nv(Module& module,
                                     uint32_t result_type_id,
                                     uint32_t matrix_id);
std::unique_ptr<Instruction>
make_cooperative_matrix_load_nv(Module& module, uint32_t result_type_id,
                                uint32_t pointer_id, uint32_t stride_id,
                                uint32_t column_major_id);
std::unique_ptr<Instruction>
make_cooperative_matrix_store_nv(Module& module, uint32_t pointer_id,
                                 uint32_t object_id, uint32_t stride_id,
                                 uint32_t column_major_id);
std::unique_ptr<Instruction>
make_cooperative_matrix_mul_add_nv(Module& module, uint32_t result_type_id,
                                   uint32_t a_id, uint32_t b_id,
                                   uint32_t c_id);
std::unique_ptr<Instruction>
make_cooperative_matrix_length_nv(Module& module, uint32_t result_type_id,
                                  uint32_t type_id);

// ── Extension: NV (Image) ────────────────────────────────────────
std::unique_ptr<Instruction>
make_image_sample_footprint_nv(Module& module, uint32_t result_type_id,
                               uint32_t sampled_img_id,
                               uint32_t coords_id, uint32_t granularity_id);

// ── Extension: NV (TensorAddressing) ──────────────────────────────
std::unique_ptr<Instruction>
make_type_tensor_layout_nv(Module& module, uint32_t result_id,
                           uint32_t dim_id, uint32_t clamp_mode_id);
std::unique_ptr<Instruction>
make_type_tensor_view_nv(Module& module, uint32_t result_id,
                         uint32_t dim_id, uint32_t has_dims_id,
                         uint32_t layout_id);
std::unique_ptr<Instruction>
make_create_tensor_layout_nv(Module& module, uint32_t result_type_id,
                             uint32_t result_id);
std::unique_ptr<Instruction>
make_tensor_layout_set_dimension_nv(Module& module, uint32_t result_type_id,
                                    uint32_t result_id,
                                    uint32_t tensor_layout_id,
                                    uint32_t dim_id);
std::unique_ptr<Instruction>
make_tensor_layout_set_stride_nv(Module& module, uint32_t result_type_id,
                                 uint32_t result_id,
                                 uint32_t tensor_layout_id,
                                 uint32_t stride_id);
std::unique_ptr<Instruction>
make_create_tensor_view_nv(Module& module, uint32_t result_type_id,
                           uint32_t result_id);

// ── Extension: NV (TensorAddressing continued) ───────────────────
std::unique_ptr<Instruction>
make_tensor_layout_set_clamp_value_nv(Module& module, uint32_t result_type_id,
                                      uint32_t result_id,
                                      uint32_t tensor_layout_id,
                                      uint32_t value_id);
std::unique_ptr<Instruction>
make_tensor_layout_set_block_size_nv(Module& module, uint32_t result_type_id,
                                     uint32_t result_id,
                                     uint32_t tensor_layout_id,
                                     uint32_t block_size_id);
std::unique_ptr<Instruction>
make_tensor_view_set_dimension_nv(Module& module, uint32_t result_type_id,
                                  uint32_t result_id,
                                  uint32_t tensor_view_id,
                                  uint32_t dim_id);
std::unique_ptr<Instruction>
make_tensor_view_set_stride_nv(Module& module, uint32_t result_type_id,
                               uint32_t result_id,
                               uint32_t tensor_view_id,
                               uint32_t stride_id);
std::unique_ptr<Instruction>
make_tensor_view_set_clip_nv(Module& module, uint32_t result_type_id,
                             uint32_t result_id,
                             uint32_t tensor_view_id,
                             uint32_t dimension_id,
                             uint32_t clamp_value_id,
                             uint32_t clamp_enabled_id,
                             uint32_t memory_access_id);
std::unique_ptr<Instruction>
make_tensor_layout_slice_nv(Module& module, uint32_t result_type_id,
                            uint32_t result_id,
                            uint32_t tensor_layout_id,
                            uint32_t operands_id);

// ── Extension: NV (SamplerImageAddressingMode) ───────────────────
std::unique_ptr<Instruction>
make_sampler_image_addressing_mode_nv(Module& module, uint32_t bit_width_id);

// ── Extension: NV (CooperativeVector) ────────────────────────────
std::unique_ptr<Instruction>
make_cooperative_vector_reduce_sum_accumulate_nv(Module& module,
                                                 uint32_t result_type_id,
                                                 uint32_t pointer_id,
                                                 uint32_t offset_id,
                                                 uint32_t v_id);
std::unique_ptr<Instruction>
make_cooperative_vector_matrix_mul_add_nv(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t result_id,
                                          uint32_t a_id, uint32_t b_id);
std::unique_ptr<Instruction>
make_cooperative_vector_store_nv(Module& module, uint32_t result_type_id,
                                 uint32_t result_id, uint32_t pointer_id,
                                 uint32_t object_id, uint32_t stride_id,
                                 uint32_t col_major_id);
std::unique_ptr<Instruction>
make_cooperative_vector_load_nv(Module& module, uint32_t result_type_id,
                                uint32_t result_id, uint32_t memory_id,
                                uint32_t tensor_id, uint32_t memory_access_id);

// ── Extension: NV (BindlessTexture) ──────────────────────────────
std::unique_ptr<Instruction>
make_convert_u_to_image_nv(Module& module, uint32_t result_type_id,
                           uint32_t result_id, uint32_t operand_id);
std::unique_ptr<Instruction>
make_convert_u_to_sampler_nv(Module& module, uint32_t result_type_id,
                             uint32_t result_id, uint32_t operand_id);
std::unique_ptr<Instruction>
make_convert_u_to_sampled_image_nv(Module& module, uint32_t result_type_id,
                                   uint32_t result_id, uint32_t operand_id);
std::unique_ptr<Instruction>
make_convert_image_to_u_nv(Module& module, uint32_t result_type_id,
                           uint32_t result_id, uint32_t image_id);
std::unique_ptr<Instruction>
make_convert_sampler_to_u_nv(Module& module, uint32_t result_type_id,
                             uint32_t result_id, uint32_t sampler_id);
std::unique_ptr<Instruction>
make_convert_sampled_image_to_u_nv(Module& module, uint32_t result_type_id,
                                   uint32_t result_id,
                                   uint32_t sampled_image_id);

// ── Extension: NV (TensorAddressing - type/create/set ops) ──────
std::unique_ptr<Instruction>
make_cooperative_vector_outer_product_accumulate_nv(Module& module,
                                                    uint32_t result_type_id,
                                                    uint32_t result_id,
                                                    uint32_t vec_a_id,
                                                    uint32_t vec_b_id,
                                                    uint32_t layout_id,
                                                    uint32_t accum_id,
                                                    uint32_t subnormal_id);

// ── Extension: NV (CooperativeMatrix TensorAddressing) ─────────
std::unique_ptr<Instruction>
make_cooperative_matrix_load_tensor_nv(Module& module, uint32_t result_type_id,
                                       uint32_t result_id, uint32_t memory_id,
                                       uint32_t tensor_id, uint32_t offset_id,
                                       uint32_t memory_access_id,
                                       uint32_t tensor_addressing_id);
std::unique_ptr<Instruction>
make_cooperative_matrix_store_tensor_nv(Module& module, uint32_t result_type_id,
                                        uint32_t result_id, uint32_t memory_id,
                                        uint32_t tensor_id,
                                        uint32_t memory_access_id,
                                        uint32_t tensor_addressing_id);

// ── Extension: NV (CooperativeVector matrix mul/mul-add) ───────
std::unique_ptr<Instruction>
make_cooperative_vector_matrix_mul_nv(Module& module, uint32_t result_type_id,
                                      uint32_t result_id, uint32_t lhs_id,
                                      uint32_t rhs_id, uint32_t layout0_id,
                                      uint32_t layout1_id,
                                      uint32_t subnormal0_id,
                                      uint32_t rounding0_id,
                                      uint32_t accuracy0_id,
                                      uint32_t layout2_id, uint32_t layout3_id,
                                      uint32_t subnormal1_id,
                                      uint32_t rounding1_id,
                                      uint32_t accuracy1_id);
std::unique_ptr<Instruction>
make_cooperative_vector_matrix_mul_add_nv(Module& module, uint32_t result_type_id,
                                          uint32_t result_id, uint32_t lhs_id,
                                          uint32_t rhs_id, uint32_t layout0_id,
                                          uint32_t layout1_id,
                                          uint32_t subnormal0_id,
                                          uint32_t rounding0_id,
                                          uint32_t accuracy0_id,
                                          uint32_t layout2_id, uint32_t layout3_id,
                                          uint32_t subnormal1_id,
                                          uint32_t rounding1_id,
                                          uint32_t accuracy1_id);


}  // namespace spirv_rewriter

#endif  // SPIRV_REWRITER_INSTRUCTION_NV_HPP
