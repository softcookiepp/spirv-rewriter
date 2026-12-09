// MIT License
//
// Copyright (c) 2024 SPIRV-Rewriter contributors
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

/**
 * @file spirv_rewriter_ext_ext.cpp
 * @brief SPIR-V extension instruction builders (EXT).
 */

#include "spirv_rewriter/spirv_rewriter_instruction_ext.hpp"
#include "spirv_rewriter/spirv_rewriter_core.hpp"

namespace spirv_rewriter {
// ── Extension: EXT (HitObject — Getters) ──────────────────────────
// All HitObject EXT getters follow: [wc, result_type, result, hitobject]
static std::unique_ptr<Instruction>
make_hitobject_ext_getter(Module& module, spv::Op opcode,
                          uint32_t result_type_id, uint32_t hitobject_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = hitobject_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_hit_kind_ext(Module& module, uint32_t result_type_id,
                                    uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetHitKindEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_primitive_index_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetPrimitiveIndexEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_geometry_index_ext(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetGeometryIndexEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_instance_id_ext(Module& module, uint32_t result_type_id,
                                       uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetInstanceIdEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_instance_custom_index_ext(Module& module,
                                                 uint32_t result_type_id,
                                                 uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetInstanceCustomIndexEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_object_ray_origin_ext(Module& module,
                                             uint32_t result_type_id,
                                             uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetObjectRayOriginEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_object_ray_direction_ext(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetObjectRayDirectionEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_world_ray_direction_ext(Module& module,
                                               uint32_t result_type_id,
                                               uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetWorldRayDirectionEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_world_ray_origin_ext(Module& module,
                                            uint32_t result_type_id,
                                            uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetWorldRayOriginEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_object_to_world_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetObjectToWorldEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_world_to_object_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetWorldToObjectEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_ray_t_max_ext(Module& module, uint32_t result_type_id,
                                     uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetRayTMaxEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_ray_t_min_ext(Module& module, uint32_t result_type_id,
                                     uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetRayTMinEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_shader_binding_table_record_index_ext(
    Module& module, uint32_t result_type_id, uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetShaderBindingTableRecordIndexEXT,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_shader_record_buffer_handle_ext(
    Module& module, uint32_t result_type_id, uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetShaderRecordBufferHandleEXT,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_is_empty_ext(Module& module, uint32_t result_type_id,
                                uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectIsEmptyEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_is_hit_ext(Module& module, uint32_t result_type_id,
                              uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectIsHitEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_is_miss_ext(Module& module, uint32_t result_type_id,
                               uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectIsMissEXT, result_type_id, hitobject_id);
}

/**
 * @brief Create OpHitObjectGetCurrentTimeEXT.
 * Layout: [wc, result_type, result, hitobject]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_get_current_time_ext(Module& module,
                                        uint32_t result_type_id,
                                        uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetCurrentTimeEXT, result_type_id, hitobject_id);
}

/**
 * @brief Create OpHitObjectGetAttributesEXT.
 * Layout: [wc, result_type, result, hitobject, attribute]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_get_attributes_ext(Module& module, uint32_t result_type_id,
                                      uint32_t hitobject_id,
                                      uint32_t attribute_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectGetAttributesEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = hitobject_id;
    inst->words()[4] = attribute_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpHitObjectGetRayFlagsEXT.
 * Layout: [wc, result_type, result, hitobject]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_get_ray_flags_ext(Module& module, uint32_t result_type_id,
                                     uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetRayFlagsEXT, result_type_id, hitobject_id);
}

/**
 * @brief Create OpHitObjectGetIntersectionTriangleVertexPositionsEXT.
 * Layout: [wc, result_type, result, hitobject]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_get_intersection_triangle_vertex_positions_ext(
    Module& module, uint32_t result_type_id, uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetIntersectionTriangleVertexPositionsEXT,
        result_type_id, hitobject_id);
}

// ── Extension: EXT (HitObject — Record/Trace/Execute) ─────────────

/**
 * @brief Create OpHitObjectRecordFromQueryEXT.
 * Layout: [wc, hitobject, rayquery, sbt_record_index, attributes, hit_kind]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_record_from_query_ext(Module& module, uint32_t hitobject_id,
                                         uint32_t rayquery_id,
                                         uint32_t sbt_record_index_id,
                                         uint32_t attributes_id,
                                         uint32_t hit_kind_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectRecordFromQueryEXT);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = rayquery_id;
    inst->words()[3] = sbt_record_index_id;
    inst->words()[4] = attributes_id;
    inst->words()[5] = hit_kind_id;
    return inst;
}

/**
 * @brief Create OpHitObjectRecordMissEXT / OpHitObjectRecordMissMotionEXT.
 * Layout: [wc, hitobject, rayflags, missindex, origin, tmin, direction, payload]
 */
static std::unique_ptr<Instruction>
make_hitobject_ext_record_miss(Module& module, spv::Op opcode,
                               uint32_t hitobject_id, uint32_t rayflags_id,
                               uint32_t missindex_id, uint32_t origin_id,
                               uint32_t tmin_id, uint32_t direction_id,
                               uint32_t payload_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = rayflags_id;
    inst->words()[3] = missindex_id;
    inst->words()[4] = origin_id;
    inst->words()[5] = tmin_id;
    inst->words()[6] = direction_id;
    inst->words()[7] = payload_id;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_ext_record_miss_ext(Module& module, uint32_t hitobject_id,
                                   uint32_t rayflags_id,
                                   uint32_t missindex_id, uint32_t origin_id,
                                   uint32_t tmin_id, uint32_t direction_id,
                                   uint32_t payload_id)
{
    return make_hitobject_ext_record_miss(
        module, spv::Op::OpHitObjectRecordMissEXT,
        hitobject_id, rayflags_id, missindex_id, origin_id, tmin_id,
        direction_id, payload_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_record_miss_motion_ext(Module& module,
                                          uint32_t hitobject_id,
                                          uint32_t rayflags_id,
                                          uint32_t missindex_id,
                                          uint32_t origin_id,
                                          uint32_t tmin_id,
                                          uint32_t direction_id,
                                          uint32_t payload_id)
{
    return make_hitobject_ext_record_miss(
        module, spv::Op::OpHitObjectRecordMissMotionEXT,
        hitobject_id, rayflags_id, missindex_id, origin_id, tmin_id,
        direction_id, payload_id);
}

/**
 * @brief Create OpHitObjectRecordEmptyEXT.
 * Layout: [wc, hitobject]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_record_empty_ext(Module& module, uint32_t hitobject_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectRecordEmptyEXT);
    inst->words()[1] = hitobject_id;
    return inst;
}

/**
 * @brief Create OpHitObjectExecuteShaderEXT.
 * Layout: [wc, hitobject, payload]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_execute_shader_ext(Module& module, uint32_t hitobject_id,
                                      uint32_t payload_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectExecuteShaderEXT);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = payload_id;
    return inst;
}

/**
 * @brief Create OpHitObjectTraceRayEXT / OpHitObjectTraceRayMotionEXT.
 * Layout: [wc, hitobject, accel, rayflags, cullmask, sbtoffset, sbtstride]
 */
static std::unique_ptr<Instruction>
make_hitobject_ext_trace_ray(Module& module, spv::Op opcode,
                             uint32_t hitobject_id, uint32_t accel_id,
                             uint32_t rayflags_id, uint32_t cullmask_id,
                             uint32_t sbtoffset_id, uint32_t sbtstride_id)
{
    constexpr uint16_t wc = 8;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = accel_id;
    inst->words()[3] = rayflags_id;
    inst->words()[4] = cullmask_id;
    inst->words()[5] = sbtoffset_id;
    inst->words()[6] = sbtstride_id;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_ext_trace_ray_ext(Module& module, uint32_t hitobject_id,
                                 uint32_t accel_id, uint32_t rayflags_id,
                                 uint32_t cullmask_id, uint32_t sbtoffset_id,
                                 uint32_t sbtstride_id)
{
    return make_hitobject_ext_trace_ray(
        module, spv::Op::OpHitObjectTraceRayEXT,
        hitobject_id, accel_id, rayflags_id, cullmask_id, sbtoffset_id, sbtstride_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_trace_ray_motion_ext(Module& module, uint32_t hitobject_id,
                                        uint32_t accel_id, uint32_t rayflags_id,
                                        uint32_t cullmask_id,
                                        uint32_t sbtoffset_id,
                                        uint32_t sbtstride_id)
{
    return make_hitobject_ext_trace_ray(
        module, spv::Op::OpHitObjectTraceRayMotionEXT,
        hitobject_id, accel_id, rayflags_id, cullmask_id, sbtoffset_id, sbtstride_id);
}

/**
 * @brief Create OpHitObjectSetShaderBindingTableRecordIndexEXT.
 * Layout: [wc, hitobject, sbt_record_index]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_set_shader_binding_table_record_index_ext(
    Module& module, uint32_t hitobject_id, uint32_t sbt_record_index_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectSetShaderBindingTableRecordIndexEXT);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = sbt_record_index_id;
    return inst;
}

/**
 * @brief Create OpHitObjectReorderExecuteShaderEXT.
 * Layout: [wc, hitobject, payload, hint, bits]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_reorder_execute_shader_ext(Module& module,
                                              uint32_t hitobject_id,
                                              uint32_t payload_id,
                                              uint32_t hint_id,
                                              uint32_t bits_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectReorderExecuteShaderEXT);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = payload_id;
    inst->words()[3] = hint_id;
    inst->words()[4] = bits_id;
    return inst;
}

/**
 * @brief Create OpHitObjectTraceReorderExecuteEXT /
 *        OpHitObjectTraceMotionReorderExecuteEXT.
 * Layout: [wc, hitobject, accel, rayflags, cullmask, sbtoffset, sbtstride]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_trace_reorder_execute_ext(Module& module,
                                             uint32_t hitobject_id,
                                             uint32_t accel_id,
                                             uint32_t rayflags_id,
                                             uint32_t cullmask_id,
                                             uint32_t sbtoffset_id,
                                             uint32_t sbtstride_id,
                                             bool is_motion)
{
    constexpr uint16_t wc = 8;
    spv::Op opcode = is_motion ? spv::Op::OpHitObjectTraceMotionReorderExecuteEXT
                               : spv::Op::OpHitObjectTraceReorderExecuteEXT;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = accel_id;
    inst->words()[3] = rayflags_id;
    inst->words()[4] = cullmask_id;
    inst->words()[5] = sbtoffset_id;
    inst->words()[6] = sbtstride_id;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_ext_trace_reorder_execute_ext(Module& module,
                                             uint32_t hitobject_id,
                                             uint32_t accel_id,
                                             uint32_t rayflags_id,
                                             uint32_t cullmask_id,
                                             uint32_t sbtoffset_id,
                                             uint32_t sbtstride_id)
{
    return make_hitobject_ext_trace_reorder_execute_ext(
        module, hitobject_id, accel_id, rayflags_id, cullmask_id,
        sbtoffset_id, sbtstride_id, false);
}

std::unique_ptr<Instruction>
make_hitobject_ext_trace_motion_reorder_execute_ext(Module& module,
                                                    uint32_t hitobject_id,
                                                    uint32_t accel_id,
                                                    uint32_t rayflags_id,
                                                    uint32_t cullmask_id,
                                                    uint32_t sbtoffset_id,
                                                    uint32_t sbtstride_id)
{
    return make_hitobject_ext_trace_reorder_execute_ext(
        module, hitobject_id, accel_id, rayflags_id, cullmask_id,
        sbtoffset_id, sbtstride_id, true);
}

// ── Extension: EXT (Thread Reorder) ───────────────────────────────

/**
 * @brief Create OpReorderThreadWithHintEXT.
 * Layout: [wc, hint, bits]
 */
std::unique_ptr<Instruction>
make_reorder_thread_with_hint_ext(Module& module, uint32_t hint_id,
                                  uint32_t bits_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpReorderThreadWithHintEXT);
    inst->words()[1] = hint_id;
    inst->words()[2] = bits_id;
    return inst;
}

/**
 * @brief Create OpReorderThreadWithHitObjectEXT.
 * Layout: [wc, hitobject, hint, bits]
 */
std::unique_ptr<Instruction>
make_reorder_thread_with_hitobject_ext(Module& module, uint32_t hitobject_id,
                                       uint32_t hint_id, uint32_t bits_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpReorderThreadWithHitObjectEXT);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = hint_id;
    inst->words()[3] = bits_id;
    return inst;
}

// ── Extension: EXT (Type Declaration) ─────────────────────────────

/**
 * @brief Create OpTypeHitObjectEXT.
 * Layout: [wc, result]
 */
std::unique_ptr<Instruction>
make_type_hitobject_ext(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeHitObjectEXT);
    inst->words()[1] = result_id;
    return inst;
}

/**
 * @brief Create OpTypeBufferEXT.
 * Layout: [wc, result, storage_class]
 */
std::unique_ptr<Instruction>
make_type_buffer_ext(Module& module, uint32_t result_id,
                     spv::StorageClass storage_class)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeBufferEXT);
    inst->words()[1] = result_id;
    inst->words()[2] = static_cast<uint32_t>(storage_class);
    return inst;
}

/**
 * @brief Create OpBufferPointerEXT.
 * Layout: [wc, result_type, result, buffer]
 */
std::unique_ptr<Instruction>
make_buffer_pointer_ext(Module& module, uint32_t result_type_id,
                        uint32_t buffer_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpBufferPointerEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = buffer_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: EXT (Mesh Tasks) ───────────────────────────────────

/**
 * @brief Create OpEmitMeshTasksEXT.
 * Layout: [wc, group_count_x, group_count_y, group_count_z, payload]
 */
std::unique_ptr<Instruction>
make_emit_mesh_tasks_ext(Module& module, uint32_t group_count_x_id,
                         uint32_t group_count_y_id, uint32_t group_count_z_id,
                         uint32_t payload_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpEmitMeshTasksEXT);
    inst->words()[1] = group_count_x_id;
    inst->words()[2] = group_count_y_id;
    inst->words()[3] = group_count_z_id;
    inst->words()[4] = payload_id;
    return inst;
}

/**
 * @brief Create OpSetMeshOutputsEXT.
 * Layout: [wc, vertex_count, primitive_count]
 */
std::unique_ptr<Instruction>
make_set_mesh_outputs_ext(Module& module, uint32_t vertex_count_id,
                          uint32_t primitive_count_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpSetMeshOutputsEXT);
    inst->words()[1] = vertex_count_id;
    inst->words()[2] = primitive_count_id;
    return inst;
}

// ── Extension: EXT (Cooperative Matrix) ───────────────────────────

/**
 * @brief Create OpCooperativeMatrixConvertUseEXT.
 * Layout: [wc, result_type, result, matrix]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_convert_use_ext(Module& module,
                                        uint32_t result_type_id,
                                        uint32_t matrix_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixConvertUseEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = matrix_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixGetCoordinateEXT.
 * Layout: [wc, result_type, result, matrix, index]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_get_coordinate_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t matrix_id,
                                           uint32_t index_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixGetCoordinateEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = matrix_id;
    inst->words()[4] = index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixReduceEXT.
 * Layout: [wc, result_type, result, matrix, reduce_op, combine_func]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_reduce_ext(Module& module, uint32_t result_type_id,
                                   uint32_t matrix_id, uint32_t reduce_op_id,
                                   uint32_t combine_func_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixReduceEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = matrix_id;
    inst->words()[4] = reduce_op_id;
    inst->words()[5] = combine_func_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixPerElementOpEXT.
 * Layout: [wc, result_type, result, matrix, func, operands]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_per_element_op_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t matrix_id,
                                           uint32_t func_id,
                                           uint32_t operands_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixPerElementOpEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = matrix_id;
    inst->words()[4] = func_id;
    inst->words()[5] = operands_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: EXT (Atomic F) ─────────────────────────────────────
// All AtomicF*EXT ops: [wc, result_type, result, pointer, memory_semantics, value]

/**
 * @brief Create OpAtomicFMinEXT / OpAtomicFMaxEXT / OpAtomicFAddEXT.
 * Layout: [wc, result_type, result, pointer, memory_semantics, value]
 */
static std::unique_ptr<Instruction>
make_atomic_f_ext(Module& module, spv::Op opcode,
                  uint32_t result_type_id, uint32_t pointer_id,
                  uint32_t memory_semantics_id, uint32_t value_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pointer_id;
    inst->words()[4] = memory_semantics_id;
    inst->words()[5] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_atomic_f_min_ext(Module& module, uint32_t result_type_id,
                      uint32_t pointer_id, uint32_t memory_semantics_id,
                      uint32_t value_id)
{
    return make_atomic_f_ext(module, spv::Op::OpAtomicFMinEXT, result_type_id,
                             pointer_id, memory_semantics_id, value_id);
}

std::unique_ptr<Instruction>
make_atomic_f_max_ext(Module& module, uint32_t result_type_id,
                      uint32_t pointer_id, uint32_t memory_semantics_id,
                      uint32_t value_id)
{
    return make_atomic_f_ext(module, spv::Op::OpAtomicFMaxEXT, result_type_id,
                             pointer_id, memory_semantics_id, value_id);
}

std::unique_ptr<Instruction>
make_atomic_f_add_ext(Module& module, uint32_t result_type_id,
                      uint32_t pointer_id, uint32_t memory_semantics_id,
                      uint32_t value_id)
{
    return make_atomic_f_ext(module, spv::Op::OpAtomicFAddEXT, result_type_id,
                             pointer_id, memory_semantics_id, value_id);
}

// ── Extension: EXT (Control Barrier) ──────────────────────────────
// ControlBarrier*EXT: [wc, execution_scope, memory_scope, semantics]

/**
 * @brief Create OpControlBarrierArriveEXT / OpControlBarrierWaitEXT.
 * Layout: [wc, execution_scope, memory_scope, semantics]
 */
static std::unique_ptr<Instruction>
make_control_barrier_ext(Module& module, spv::Op opcode,
                         uint32_t execution_scope_id,
                         uint32_t memory_scope_id, uint32_t semantics_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = execution_scope_id;
    inst->words()[2] = memory_scope_id;
    inst->words()[3] = semantics_id;
    return inst;
}

std::unique_ptr<Instruction>
make_control_barrier_arrive_ext(Module& module, uint32_t execution_scope_id,
                                uint32_t memory_scope_id,
                                uint32_t semantics_id)
{
    return make_control_barrier_ext(
        module, spv::Op::OpControlBarrierArriveEXT,
        execution_scope_id, memory_scope_id, semantics_id);
}

std::unique_ptr<Instruction>
make_control_barrier_wait_ext(Module& module, uint32_t execution_scope_id,
                              uint32_t memory_scope_id,
                              uint32_t semantics_id)
{
    return make_control_barrier_ext(
        module, spv::Op::OpControlBarrierWaitEXT,
        execution_scope_id, memory_scope_id, semantics_id);
}

// ── Extension: EXT (Image) ────────────────────────────────────────
// Color/Depth/StencilAttachmentReadEXT: [wc, result_type, result, sample]

/**
 * @brief Create OpColorAttachmentReadEXT / OpDepthAttachmentReadEXT /
 *        OpStencilAttachmentReadEXT.
 * Layout: [wc, result_type, result, sample]
 */
static std::unique_ptr<Instruction>
make_attachment_read_ext(Module& module, spv::Op opcode,
                         uint32_t result_type_id, uint32_t sample_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sample_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_color_attachment_read_ext(Module& module, uint32_t result_type_id,
                               uint32_t sample_id)
{
    return make_attachment_read_ext(
        module, spv::Op::OpColorAttachmentReadEXT, result_type_id, sample_id);
}

std::unique_ptr<Instruction>
make_depth_attachment_read_ext(Module& module, uint32_t result_type_id,
                               uint32_t sample_id)
{
    return make_attachment_read_ext(
        module, spv::Op::OpDepthAttachmentReadEXT, result_type_id, sample_id);
}

std::unique_ptr<Instruction>
make_stencil_attachment_read_ext(Module& module, uint32_t result_type_id,
                                 uint32_t sample_id)
{
    return make_attachment_read_ext(
        module, spv::Op::OpStencilAttachmentReadEXT, result_type_id, sample_id);
}

// ── Extension: EXT (Type) ─────────────────────────────────────────

/**
 * @brief Create OpTypeVectorIdEXT.
 * Layout: [wc, result, component_type, component_count]
 */
std::unique_ptr<Instruction>
make_type_vector_id_ext(Module& module, uint32_t result_id,
                        uint32_t component_type_id,
                        uint32_t component_count_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeVectorIdEXT);
    inst->words()[1] = result_id;
    inst->words()[2] = component_type_id;
    inst->words()[3] = component_count_id;
    return inst;
}

// ── Extension: EXT (Composite Replicate) ──────────────────────────
// All replicate ops: [wc, result_type, result, value]

/**
 * @brief Create OpConstantCompositeReplicateEXT / OpSpecConstantCompositeReplicateEXT /
 *        OpCompositeConstructReplicateEXT.
 * Layout: [wc, result_type, result, value]
 */
static std::unique_ptr<Instruction>
make_replicate_ext(Module& module, spv::Op opcode,
                   uint32_t result_type_id, uint32_t value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_constant_composite_replicate_ext(Module& module, uint32_t result_type_id,
                                      uint32_t value_id)
{
    return make_replicate_ext(module, spv::Op::OpConstantCompositeReplicateEXT,
                              result_type_id, value_id);
}

std::unique_ptr<Instruction>
make_spec_constant_composite_replicate_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t value_id)
{
    return make_replicate_ext(module, spv::Op::OpSpecConstantCompositeReplicateEXT,
                              result_type_id, value_id);
}

std::unique_ptr<Instruction>
make_composite_construct_replicate_ext(Module& module, uint32_t result_type_id,
                                       uint32_t value_id)
{
    return make_replicate_ext(module, spv::Op::OpCompositeConstructReplicateEXT,
                              result_type_id, value_id);
}

// ── Extension: EXT (Other) ────────────────────────────────────────

/**
 * @brief Create OpBitcastExtractEXT.
 * Layout: [wc, result_type, result, base, offset]
 */
std::unique_ptr<Instruction>
make_bitcast_extract_ext(Module& module, uint32_t result_type_id,
                         uint32_t base_id, uint32_t offset_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpBitcastExtractEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    inst->words()[4] = offset_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpUntypedImageTexelPointerEXT.
 * Layout: [wc, result_type, result, image_type, image, coordinate, sample]
 */
std::unique_ptr<Instruction>
make_untyped_image_texel_pointer_ext(Module& module, uint32_t result_type_id,
                                     uint32_t image_type_id,
                                     uint32_t image_id, uint32_t coordinate_id,
                                     uint32_t sample_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpUntypedImageTexelPointerEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = image_type_id;
    inst->words()[4] = image_id;
    inst->words()[5] = coordinate_id;
    inst->words()[6] = sample_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpMemberDecorateIdEXT.
 * Layout: [wc, struct_type, member_literal, decoration]
 */
std::unique_ptr<Instruction>
make_member_decoration_id_ext(Module& module, uint32_t struct_type_id,
                              uint32_t member_id, uint32_t decoration)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpMemberDecorateIdEXT);
    inst->words()[1] = struct_type_id;
    inst->words()[2] = member_id;
    inst->words()[3] = decoration;
    return inst;
}

/**
 * @brief Create OpConstantSizeOfEXT.
 * Layout: [wc, result_type, result, type]
 */
std::unique_ptr<Instruction>
make_constant_size_of_ext(Module& module, uint32_t result_type_id,
                          uint32_t type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpConstantSizeOfEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpGroupNonUniformPartitionEXT.
 * Layout: [wc, result_type, result, value]
 */
std::unique_ptr<Instruction>
make_group_non_uniform_partition_ext(Module& module, uint32_t result_type_id,
                                     uint32_t value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpGroupNonUniformPartitionEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpBeginInvocationInterlockEXT / OpEndInvocationInterlockEXT.
 * Layout: [wc]
 */
static std::unique_ptr<Instruction>
make_invocation_interlock_ext(Module& module, spv::Op opcode)
{
    constexpr uint16_t wc = 1;
    return make_instruction(module, wc, opcode);
}

std::unique_ptr<Instruction>
make_begin_invocation_interlock_ext(Module& module)
{
    return make_invocation_interlock_ext(
        module, spv::Op::OpBeginInvocationInterlockEXT);
}

std::unique_ptr<Instruction>
make_end_invocation_interlock_ext(Module& module)
{
    return make_invocation_interlock_ext(
        module, spv::Op::OpEndInvocationInterlockEXT);
}

/**
 * @brief Create OpIsHelperInvocationEXT.
 * Layout: [wc, result_type, result]
 */
std::unique_ptr<Instruction>
make_is_helper_invocation_ext(Module& module, uint32_t result_type_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpIsHelperInvocationEXT);
    inst->words()[2] = result_type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpArithmeticFenceEXT.
 * Layout: [wc, result_type, result, target]
 */
std::unique_ptr<Instruction>
make_arithmetic_fence_ext(Module& module, uint32_t result_type_id,
                          uint32_t target_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpArithmeticFenceEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = target_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: EXT (DemoteToHelperInvocation) ─────────────────────

/**
 * @brief Create OpDemoteToHelperInvocation.
 * Layout: [wc]
 */
std::unique_ptr<Instruction>
make_demote_to_helper_invocation_ext(Module& module)
{
    constexpr uint16_t wc = 1;
    return make_instruction(module, wc, spv::Op::OpDemoteToHelperInvocation);
}

} // namespace spirv_rewriter
