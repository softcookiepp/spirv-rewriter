#ifndef SPIRV_REWRITER_INSTRUCTION_EXT_HPP
#define SPIRV_REWRITER_INSTRUCTION_EXT_HPP

#include "spirv_rewriter/spirv_rewriter_instruction.hpp"
#include "spirv_rewriter/spirv_rewriter_builders.hpp"


namespace spirv_rewriter {

// ── Extension: EXT (HitObject — Getters) ──────────────────────────
std::unique_ptr<Instruction>
make_hitobject_ext_get_hit_kind_ext(Module& module, uint32_t result_type_id,
                                    uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_primitive_index_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_geometry_index_ext(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_instance_id_ext(Module& module, uint32_t result_type_id,
                                       uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_instance_custom_index_ext(Module& module,
                                                 uint32_t result_type_id,
                                                 uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_object_ray_origin_ext(Module& module,
                                             uint32_t result_type_id,
                                             uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_object_ray_direction_ext(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_world_ray_direction_ext(Module& module,
                                               uint32_t result_type_id,
                                               uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_world_ray_origin_ext(Module& module,
                                            uint32_t result_type_id,
                                            uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_object_to_world_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_world_to_object_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_ray_t_max_ext(Module& module, uint32_t result_type_id,
                                     uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_ray_t_min_ext(Module& module, uint32_t result_type_id,
                                     uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_shader_binding_table_record_index_ext(
    Module& module, uint32_t result_type_id, uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_shader_record_buffer_handle_ext(
    Module& module, uint32_t result_type_id, uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_is_empty_ext(Module& module, uint32_t result_type_id,
                                uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_is_hit_ext(Module& module, uint32_t result_type_id,
                              uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_is_miss_ext(Module& module, uint32_t result_type_id,
                               uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_current_time_ext(Module& module,
                                        uint32_t result_type_id,
                                        uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_attributes_ext(Module& module, uint32_t result_type_id,
                                      uint32_t hitobject_id,
                                      uint32_t attribute_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_ray_flags_ext(Module& module, uint32_t result_type_id,
                                     uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_get_intersection_triangle_vertex_positions_ext(
    Module& module, uint32_t result_type_id, uint32_t hitobject_id);

// ── Extension: EXT (HitObject — Record/Trace/Execute) ─────────────
std::unique_ptr<Instruction>
make_hitobject_ext_record_from_query_ext(Module& module, uint32_t hitobject_id,
                                         uint32_t rayquery_id,
                                         uint32_t sbt_record_index_id,
                                         uint32_t attributes_id,
                                         uint32_t hit_kind_id);
std::unique_ptr<Instruction>
make_hitobject_ext_record_miss_ext(Module& module, uint32_t hitobject_id,
                                   uint32_t rayflags_id,
                                   uint32_t missindex_id, uint32_t origin_id,
                                   uint32_t tmin_id, uint32_t direction_id,
                                   uint32_t payload_id);
std::unique_ptr<Instruction>
make_hitobject_ext_record_miss_motion_ext(Module& module,
                                          uint32_t hitobject_id,
                                          uint32_t rayflags_id,
                                          uint32_t missindex_id,
                                          uint32_t origin_id,
                                          uint32_t tmin_id,
                                          uint32_t direction_id,
                                          uint32_t payload_id);
std::unique_ptr<Instruction>
make_hitobject_ext_record_empty_ext(Module& module, uint32_t hitobject_id);
std::unique_ptr<Instruction>
make_hitobject_ext_execute_shader_ext(Module& module, uint32_t hitobject_id,
                                      uint32_t payload_id);
std::unique_ptr<Instruction>
make_hitobject_ext_trace_ray_ext(Module& module, uint32_t hitobject_id,
                                 uint32_t accel_id, uint32_t rayflags_id,
                                 uint32_t cullmask_id, uint32_t sbtoffset_id,
                                 uint32_t sbtstride_id);
std::unique_ptr<Instruction>
make_hitobject_ext_trace_ray_motion_ext(Module& module, uint32_t hitobject_id,
                                        uint32_t accel_id, uint32_t rayflags_id,
                                        uint32_t cullmask_id,
                                        uint32_t sbtoffset_id,
                                        uint32_t sbtstride_id);
std::unique_ptr<Instruction>
make_hitobject_ext_set_shader_binding_table_record_index_ext(
    Module& module, uint32_t hitobject_id, uint32_t sbt_record_index_id);
std::unique_ptr<Instruction>
make_hitobject_ext_reorder_execute_shader_ext(Module& module,
                                              uint32_t hitobject_id,
                                              uint32_t payload_id,
                                              uint32_t hint_id,
                                              uint32_t bits_id);
std::unique_ptr<Instruction>
make_hitobject_ext_trace_reorder_execute_ext(Module& module,
                                             uint32_t hitobject_id,
                                             uint32_t accel_id,
                                             uint32_t rayflags_id,
                                             uint32_t cullmask_id,
                                             uint32_t sbtoffset_id,
                                             uint32_t sbtstride_id);
std::unique_ptr<Instruction>
make_hitobject_ext_trace_motion_reorder_execute_ext(Module& module,
                                                    uint32_t hitobject_id,
                                                    uint32_t accel_id,
                                                    uint32_t rayflags_id,
                                                    uint32_t cullmask_id,
                                                    uint32_t sbtoffset_id,
                                                    uint32_t sbtstride_id);

// ── Extension: EXT (Thread Reorder) ───────────────────────────────
std::unique_ptr<Instruction>
make_reorder_thread_with_hint_ext(Module& module, uint32_t hint_id,
                                  uint32_t bits_id);
std::unique_ptr<Instruction>
make_reorder_thread_with_hitobject_ext(Module& module, uint32_t hitobject_id,
                                       uint32_t hint_id, uint32_t bits_id);

// ── Extension: EXT (Type Declaration) ─────────────────────────────
std::unique_ptr<Instruction>
make_type_hitobject_ext(Module& module, uint32_t result_id);
std::unique_ptr<Instruction>
make_type_buffer_ext(Module& module, uint32_t result_id,
                     spv::StorageClass storage_class);
std::unique_ptr<Instruction>
make_buffer_pointer_ext(Module& module, uint32_t result_type_id,
                        uint32_t buffer_id);

// ── Extension: EXT (Mesh Tasks) ───────────────────────────────────
std::unique_ptr<Instruction>
make_emit_mesh_tasks_ext(Module& module, uint32_t group_count_x_id,
                         uint32_t group_count_y_id, uint32_t group_count_z_id,
                         uint32_t payload_id);
std::unique_ptr<Instruction>
make_set_mesh_outputs_ext(Module& module, uint32_t vertex_count_id,
                          uint32_t primitive_count_id);

// ── Extension: EXT (Cooperative Matrix) ───────────────────────────
std::unique_ptr<Instruction>
make_cooperative_matrix_convert_use_ext(Module& module,
                                        uint32_t result_type_id,
                                        uint32_t matrix_id);
std::unique_ptr<Instruction>
make_cooperative_matrix_get_coordinate_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t matrix_id,
                                           uint32_t index_id);
std::unique_ptr<Instruction>
make_cooperative_matrix_reduce_ext(Module& module, uint32_t result_type_id,
                                   uint32_t matrix_id, uint32_t reduce_op_id,
                                   uint32_t combine_func_id);
std::unique_ptr<Instruction>
make_cooperative_matrix_per_element_op_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t matrix_id,
                                           uint32_t func_id,
                                           uint32_t operands_id);

// ── Extension: EXT (Atomic F) ─────────────────────────────────────
std::unique_ptr<Instruction>
make_atomic_f_min_ext(Module& module, uint32_t result_type_id,
                      uint32_t pointer_id, uint32_t memory_semantics_id,
                      uint32_t value_id);
std::unique_ptr<Instruction>
make_atomic_f_max_ext(Module& module, uint32_t result_type_id,
                      uint32_t pointer_id, uint32_t memory_semantics_id,
                      uint32_t value_id);
std::unique_ptr<Instruction>
make_atomic_f_add_ext(Module& module, uint32_t result_type_id,
                      uint32_t pointer_id, uint32_t memory_semantics_id,
                      uint32_t value_id);

// ── Extension: EXT (Control Barrier) ──────────────────────────────
std::unique_ptr<Instruction>
make_control_barrier_arrive_ext(Module& module, uint32_t execution_scope_id,
                                uint32_t memory_scope_id,
                                uint32_t semantics_id);
std::unique_ptr<Instruction>
make_control_barrier_wait_ext(Module& module, uint32_t execution_scope_id,
                              uint32_t memory_scope_id,
                              uint32_t semantics_id);

// ── Extension: EXT (Image) ────────────────────────────────────────
std::unique_ptr<Instruction>
make_color_attachment_read_ext(Module& module, uint32_t result_type_id,
                               uint32_t sample_id);
std::unique_ptr<Instruction>
make_depth_attachment_read_ext(Module& module, uint32_t result_type_id,
                               uint32_t sample_id);
std::unique_ptr<Instruction>
make_stencil_attachment_read_ext(Module& module, uint32_t result_type_id,
                                 uint32_t sample_id);

// ── Extension: EXT (Type) ─────────────────────────────────────────
std::unique_ptr<Instruction>
make_type_vector_id_ext(Module& module, uint32_t result_id,
                        uint32_t component_type_id,
                        uint32_t component_count_id);

// ── Extension: EXT (Composite Replicate) ──────────────────────────
std::unique_ptr<Instruction>
make_constant_composite_replicate_ext(Module& module, uint32_t result_type_id,
                                      uint32_t value_id);
std::unique_ptr<Instruction>
make_spec_constant_composite_replicate_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t value_id);
std::unique_ptr<Instruction>
make_composite_construct_replicate_ext(Module& module, uint32_t result_type_id,
                                       uint32_t value_id);

// ── Extension: EXT (Other) ────────────────────────────────────────
std::unique_ptr<Instruction>
make_bitcast_extract_ext(Module& module, uint32_t result_type_id,
                         uint32_t base_id, uint32_t offset_id);
std::unique_ptr<Instruction>
make_untyped_image_texel_pointer_ext(Module& module, uint32_t result_type_id,
                                     uint32_t image_type_id,
                                     uint32_t image_id, uint32_t coordinate_id,
                                     uint32_t sample_id);
std::unique_ptr<Instruction>
make_member_decoration_id_ext(Module& module, uint32_t struct_type_id,
                              uint32_t member_id, uint32_t decoration);
std::unique_ptr<Instruction>
make_constant_size_of_ext(Module& module, uint32_t result_type_id,
                          uint32_t type_id);
std::unique_ptr<Instruction>
make_group_non_uniform_partition_ext(Module& module, uint32_t result_type_id,
                                     uint32_t value_id);
std::unique_ptr<Instruction>
make_begin_invocation_interlock_ext(Module& module);
std::unique_ptr<Instruction>
make_end_invocation_interlock_ext(Module& module);
std::unique_ptr<Instruction>
make_is_helper_invocation_ext(Module& module, uint32_t result_type_id);
std::unique_ptr<Instruction>
make_arithmetic_fence_ext(Module& module, uint32_t result_type_id,
                          uint32_t target_id);

// ── Extension: EXT (DemoteToHelperInvocation) ─────────────────────
std::unique_ptr<Instruction>
make_demote_to_helper_invocation_ext(Module& module);


}  // namespace spirv_rewriter

#endif  // SPIRV_REWRITER_INSTRUCTION_EXT_HPP
