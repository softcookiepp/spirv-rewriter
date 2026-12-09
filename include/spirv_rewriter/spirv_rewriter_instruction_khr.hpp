#ifndef SPIRV_REWRITER_INSTRUCTION_KHR_HPP
#define SPIRV_REWRITER_INSTRUCTION_KHR_HPP

#include "spirv_rewriter/spirv_rewriter_instruction.hpp"
#include "spirv_rewriter/spirv_rewriter_builders.hpp"


namespace spirv_rewriter {

// ── Extension: KHR (subgroup) ────────────────────────────────────
std::unique_ptr<Instruction>
make_subgroup_ballot_khr(Module& module, uint32_t result_type_id,
                         uint32_t predicate_id);
std::unique_ptr<Instruction>
make_subgroup_first_invocation_khr(Module& module, uint32_t result_type_id,
                                   uint32_t value_id);

// ── Extension: KHR (untyped pointers) ────────────────────────────
std::unique_ptr<Instruction>
make_type_untyped_pointer_khr(Module& module, uint32_t result_type_id,
                              spv::StorageClass storage_class,
                              uint32_t access_id);
std::unique_ptr<Instruction>
make_untyped_variable_khr(Module& module, uint32_t result_type_id,
                          spv::StorageClass storage_class,
                          uint32_t initializer_id);
std::unique_ptr<Instruction>
make_untyped_access_chain_khr(Module& module, uint32_t result_type_id,
                              uint32_t base_id,
                              std::span<const uint32_t> indices);
std::unique_ptr<Instruction>
make_untyped_in_bounds_access_chain_khr(Module& module,
                                        uint32_t result_type_id,
                                        uint32_t base_id,
                                        std::span<const uint32_t> indices);
std::unique_ptr<Instruction>
make_untyped_ptr_access_chain_khr(Module& module, uint32_t result_type_id,
                                  uint32_t base_id,
                                  uint32_t component_type_id,
                                  std::span<const uint32_t> indices);
std::unique_ptr<Instruction>
make_untyped_in_bounds_ptr_access_chain_khr(Module& module,
                                            uint32_t result_type_id,
                                            uint32_t base_id,
                                            uint32_t component_type_id,
                                            std::span<const uint32_t> indices);

// ── Extension: KHR (Subgroup Operations) ─────────────────────────
std::unique_ptr<Instruction>
make_subgroup_all_khr(Module& module, uint32_t result_type_id,
                      uint32_t predicate_id);
std::unique_ptr<Instruction>
make_subgroup_any_khr(Module& module, uint32_t result_type_id,
                      uint32_t predicate_id);
std::unique_ptr<Instruction>
make_subgroup_all_equal_khr(Module& module, uint32_t result_type_id,
                            uint32_t predicate_id);
std::unique_ptr<Instruction>
make_subgroup_read_invocation_khr(Module& module, uint32_t result_type_id,
                                  uint32_t value_id, uint32_t index_id);
std::unique_ptr<Instruction>
make_fma_khr(Module& module, uint32_t result_type_id, uint32_t op1_id,
             uint32_t op2_id, uint32_t op3_id);
std::unique_ptr<Instruction>
make_group_non_uniform_rotate_khr(Module& module, uint32_t result_type_id,
                                  uint32_t scope_id, uint32_t value_id,
                                  uint32_t delta_id, uint32_t cluster_size_id);
std::unique_ptr<Instruction>
make_group_non_uniform_quad_all_khr(Module& module, uint32_t result_type_id,
                                    uint32_t predicate_id);
std::unique_ptr<Instruction>
make_group_non_uniform_quad_any_khr(Module& module, uint32_t result_type_id,
                                    uint32_t predicate_id);

// ── Extension: KHR (Group Uniform Arithmetic) ────────────────────
std::unique_ptr<Instruction>
make_group_imul_khr(Module& module, uint32_t result_type_id,
                    uint32_t scope_id, uint32_t operation_id,
                    uint32_t x_id);
std::unique_ptr<Instruction>
make_group_fmul_khr(Module& module, uint32_t result_type_id,
                    uint32_t scope_id, uint32_t operation_id,
                    uint32_t x_id);
std::unique_ptr<Instruction>
make_group_bitwise_and_khr(Module& module, uint32_t result_type_id,
                           uint32_t scope_id, uint32_t operation_id,
                           uint32_t x_id);
std::unique_ptr<Instruction>
make_group_bitwise_or_khr(Module& module, uint32_t result_type_id,
                          uint32_t scope_id, uint32_t operation_id,
                          uint32_t x_id);
std::unique_ptr<Instruction>
make_group_bitwise_xor_khr(Module& module, uint32_t result_type_id,
                           uint32_t scope_id, uint32_t operation_id,
                           uint32_t x_id);
std::unique_ptr<Instruction>
make_group_logical_and_khr(Module& module, uint32_t result_type_id,
                           uint32_t scope_id, uint32_t operation_id,
                           uint32_t x_id);
std::unique_ptr<Instruction>
make_group_logical_or_khr(Module& module, uint32_t result_type_id,
                          uint32_t scope_id, uint32_t operation_id,
                          uint32_t x_id);
std::unique_ptr<Instruction>
make_group_logical_xor_khr(Module& module, uint32_t result_type_id,
                           uint32_t scope_id, uint32_t operation_id,
                           uint32_t x_id);

// ── Extension: KHR (Dot Products) ────────────────────────────────
std::unique_ptr<Instruction>
make_sdot_khr(Module& module, uint32_t result_type_id, uint32_t a_id,
              uint32_t b_id);
std::unique_ptr<Instruction>
make_udot_khr(Module& module, uint32_t result_type_id, uint32_t a_id,
              uint32_t b_id);
std::unique_ptr<Instruction>
make_sudot_khr(Module& module, uint32_t result_type_id, uint32_t a_id,
               uint32_t b_id);
std::unique_ptr<Instruction>
make_sdot_acc_sat_khr(Module& module, uint32_t result_type_id,
                      uint32_t a_id, uint32_t b_id, uint32_t c_id);
std::unique_ptr<Instruction>
make_udot_acc_sat_khr(Module& module, uint32_t result_type_id,
                      uint32_t a_id, uint32_t b_id, uint32_t c_id);
std::unique_ptr<Instruction>
make_sudot_acc_sat_khr(Module& module, uint32_t result_type_id,
                       uint32_t a_id, uint32_t b_id, uint32_t c_id);

// ── Extension: KHR (Cooperative Matrix) ──────────────────────────
std::unique_ptr<Instruction>
make_type_cooperative_matrix_khr(Module& module, uint32_t result_id,
                                 uint32_t component_type_id,
                                 uint32_t scope_id, uint32_t rows_id,
                                 uint32_t columns_id, uint32_t use_id);
std::unique_ptr<Instruction>
make_cooperative_matrix_load_khr(Module& module, uint32_t result_type_id,
                                 uint32_t pointer_id,
                                 uint32_t memory_layout_id,
                                 uint32_t stride_id);
std::unique_ptr<Instruction>
make_cooperative_matrix_store_khr(Module& module, uint32_t pointer_id,
                                  uint32_t object_id,
                                  uint32_t memory_layout_id,
                                  uint32_t stride_id);
std::unique_ptr<Instruction>
make_cooperative_matrix_mul_add_khr(Module& module, uint32_t result_type_id,
                                    uint32_t a_id, uint32_t b_id,
                                    uint32_t c_id);
std::unique_ptr<Instruction>
make_cooperative_matrix_length_khr(Module& module, uint32_t result_type_id,
                                   uint32_t type_id);

// ── Extension: KHR (Ray Tracing) ─────────────────────────────────
std::unique_ptr<Instruction>
make_type_ray_query_khr(Module& module, uint32_t result_id);
std::unique_ptr<Instruction>
make_ray_query_initialize_khr(Module& module, uint32_t rayquery_id,
                              uint32_t accel_id, uint32_t rayflags_id,
                              uint32_t cullmask_id, uint32_t rayorigin_id,
                              uint32_t raytmin_id, uint32_t raydirection_id,
                              uint32_t raytmax_id);
std::unique_ptr<Instruction>
make_ray_query_terminate_khr(Module& module, uint32_t rayquery_id);
std::unique_ptr<Instruction>
make_ray_query_proceed_khr(Module& module, uint32_t result_type_id,
                           uint32_t rayquery_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_type_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ignore_intersection_khr(Module& module);
std::unique_ptr<Instruction>
make_terminate_ray_khr(Module& module);
std::unique_ptr<Instruction>
make_trace_ray_khr(Module& module, uint32_t accel_id,
                   uint32_t rayflags_id, uint32_t cullmask_id,
                   uint32_t sbtoffset_id, uint32_t sbtstride_id,
                   uint32_t missindex_id, uint32_t rayorigin_id,
                   uint32_t raytmin_id, uint32_t raydirection_id,
                   uint32_t raytmax_id, uint32_t payload_id);
std::unique_ptr<Instruction>
make_execute_callable_khr(Module& module, uint32_t sbtindex_id,
                          uint32_t calldata_id);
std::unique_ptr<Instruction>
make_convert_u_to_acceleration_structure_khr(Module& module,
                                             uint32_t result_type_id,
                                             uint32_t accel_id);
std::unique_ptr<Instruction>
make_report_intersection_khr(Module& module, uint32_t result_type_id,
                             uint32_t hit_id, uint32_t hitkind_id);

// ── Extension: KHR (Clock) ───────────────────────────────────────
std::unique_ptr<Instruction>
make_read_clock_khr(Module& module, uint32_t result_type_id,
                    uint32_t scope_id);

// ── Extension: KHR (RayQuery Getters) ────────────────────────────
std::unique_ptr<Instruction>
make_ray_query_get_ray_t_min_khr(Module& module, uint32_t result_type_id,
                                 uint32_t rayquery_id);
std::unique_ptr<Instruction>
make_ray_query_get_ray_flags_khr(Module& module, uint32_t result_type_id,
                                 uint32_t rayquery_id);
std::unique_ptr<Instruction>
make_ray_query_get_world_ray_direction_khr(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t rayquery_id);
std::unique_ptr<Instruction>
make_ray_query_get_world_ray_origin_khr(Module& module,
                                        uint32_t result_type_id,
                                        uint32_t rayquery_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_t_khr(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t rayquery_id,
                                      uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_instance_custom_index_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_instance_id_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_instance_shader_binding_table_record_offset_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_geometry_index_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_primitive_index_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_barycentrics_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_front_face_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_candidate_aabb_opaque_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_object_ray_direction_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_object_ray_origin_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_object_to_world_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_world_to_object_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_triangle_vertex_positions_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id);

// ── Extension: KHR (RayQuery Control Flow) ───────────────────────
std::unique_ptr<Instruction>
make_ray_query_generate_intersection_khr(Module& module,
                                         uint32_t rayquery_id,
                                         uint32_t hit_t_id);
std::unique_ptr<Instruction>
make_ray_query_confirm_intersection_khr(Module& module,
                                        uint32_t rayquery_id);

// ── Extension: KHR (Type Declaration) ────────────────────────────
std::unique_ptr<Instruction>
make_type_acceleration_structure_khr(Module& module, uint32_t result_id);

// ── Extension: KHR (Untyped Ops) ─────────────────────────────────
std::unique_ptr<Instruction>
make_untyped_array_length_khr(Module& module, uint32_t result_type_id,
                              uint32_t structure_id, uint32_t pointer_id,
                              uint32_t array_member_id);
std::unique_ptr<Instruction>
make_untyped_prefetch_khr(Module& module, uint32_t pointer_type_id,
                          uint32_t pointer_id, uint32_t num_bytes_id,
                          uint32_t rw_id, uint32_t locality_id,
                          uint32_t cache_type_id);
std::unique_ptr<Instruction>
make_untyped_group_async_copy_khr(Module& module, uint32_t result_type_id,
                                  uint32_t execution_id, uint32_t dest_id,
                                  uint32_t src_id, uint32_t elem_bytes_id,
                                  uint32_t num_elems_id, uint32_t stride_id,
                                  uint32_t event_id, uint32_t dest_mem_ops,
                                  uint32_t src_mem_ops);

// ── Extension: KHR (Poison/Freeze/Abort) ─────────────────────────
std::unique_ptr<Instruction>
make_poison_khr(Module& module, uint32_t result_type_id);
std::unique_ptr<Instruction>
make_freeze_khr(Module& module, uint32_t result_type_id, uint32_t value_id);
std::unique_ptr<Instruction>
make_abort_khr(Module& module, uint32_t message_type_id, uint32_t message_id);

// ── Extension: KHR (Constant Data) ───────────────────────────────
std::unique_ptr<Instruction>
make_constant_data_khr(Module& module, uint32_t result_type_id,
                       uint32_t data_literal);
std::unique_ptr<Instruction>
make_spec_constant_data_khr(Module& module, uint32_t result_type_id,
                            uint32_t data_literal);

// ── Extension: KHR (Assume/Expect) ───────────────────────────────
std::unique_ptr<Instruction>
make_assume_true_khr(Module& module, uint32_t condition_id);
std::unique_ptr<Instruction>
make_expect_khr(Module& module, uint32_t result_type_id, uint32_t value_id,
                uint32_t expected_value_id);

// ── Extension: KHR (ExtInstWithForwardRefs) ────────────────────────
std::unique_ptr<Instruction>
make_ext_inst_with_forward_refs_khr(Module& module, uint32_t result_type_id,
                                    uint32_t result_id, uint32_t set_id,
                                    uint32_t instruction_id);
std::unique_ptr<Instruction>
make_ext_inst_with_forward_refs_khr(Module& module, uint32_t result_type_id,
                                    uint32_t result_id, uint32_t set_id,
                                    uint32_t instruction_id,
                                    std::vector<uint32_t> operands);


}  // namespace spirv_rewriter

#endif  // SPIRV_REWRITER_INSTRUCTION_KHR_HPP
