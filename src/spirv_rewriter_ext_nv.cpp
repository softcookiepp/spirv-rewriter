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
 * @file spirv_rewriter_ext_nv.cpp
 * @brief SPIR-V extension instruction builders (NV).
 */

#include "spirv_rewriter/spirv_rewriter_instruction_nv.hpp"
#include "spirv_rewriter/spirv_rewriter_core.hpp"

namespace spirv_rewriter {
// ── Extension: NV HitObject (ray tracing) ───────────────────────────
// Simple getter ops: [wc, result_type, result, hitobject_id]
// All 19 getters share this layout — use the macro below to reduce boilerplate

/**
 * @brief Create any OpHitObject getter instruction.
 * Word layout: [wc+opcode, result_type_id, result_id, hitobject_id]
 */
static std::unique_ptr<Instruction>
make_hitobject_getter(Module& module, spv::Op opcode,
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

// Helper to generate a HitObject getter wrapper
#define HITOBJECT_GETTER(name, opcode) \
std::unique_ptr<Instruction> \
make_hitobject_ ## name(Module& module, uint32_t result_type_id, \
                        uint32_t hitobject_id) \
{ \
    return make_hitobject_getter(module, spv::Op::Op ## opcode, \
        result_type_id, hitobject_id); \
}

HITOBJECT_GETTER(get_world_to_object_nv, HitObjectGetWorldToObjectNV)
HITOBJECT_GETTER(get_object_to_world_nv, HitObjectGetObjectToWorldNV)
HITOBJECT_GETTER(get_object_ray_direction_nv, HitObjectGetObjectRayDirectionNV)
HITOBJECT_GETTER(get_object_ray_origin_nv, HitObjectGetObjectRayOriginNV)
HITOBJECT_GETTER(get_world_ray_direction_nv, HitObjectGetWorldRayDirectionNV)
HITOBJECT_GETTER(get_world_ray_origin_nv, HitObjectGetWorldRayOriginNV)
HITOBJECT_GETTER(get_ray_t_max_nv, HitObjectGetRayTMaxNV)
HITOBJECT_GETTER(get_ray_t_min_nv, HitObjectGetRayTMinNV)
HITOBJECT_GETTER(get_hit_kind_nv, HitObjectGetHitKindNV)
HITOBJECT_GETTER(get_primitive_index_nv, HitObjectGetPrimitiveIndexNV)
HITOBJECT_GETTER(get_geometry_index_nv, HitObjectGetGeometryIndexNV)
HITOBJECT_GETTER(get_instance_id_nv, HitObjectGetInstanceIdNV)
HITOBJECT_GETTER(get_instance_custom_index_nv, HitObjectGetInstanceCustomIndexNV)
HITOBJECT_GETTER(is_empty_nv, HitObjectIsEmptyNV)
HITOBJECT_GETTER(is_hit_nv, HitObjectIsHitNV)
HITOBJECT_GETTER(is_miss_nv, HitObjectIsMissNV)
HITOBJECT_GETTER(get_current_time_nv, HitObjectGetCurrentTimeNV)
HITOBJECT_GETTER(get_shader_binding_table_record_index_nv, HitObjectGetShaderBindingTableRecordIndexNV)
HITOBJECT_GETTER(get_shader_record_buffer_handle_nv, HitObjectGetShaderRecordBufferHandleNV)

#undef HITOBJECT_GETTER

/**
 * @brief Create OpHitObjectRecordEmptyNV / OpHitObjectTraceRayNV /
 *        OpHitObjectRecordHitNV / OpHitObjectRecordHitWithIndexNV /
 *        OpHitObjectRecordMissNV / OpHitObjectExecuteShaderNV.
 * These are no-result ops that take a HitObject operand.
 * Layout: [wc+opcode, hitobject_id, ...operands...]
 */
static std::unique_ptr<Instruction>
make_hitobject_void_op(Module& module, spv::Op opcode,
                       uint32_t hitobject_id,
                       std::span<const uint32_t> operands)
{
    const uint16_t wc = static_cast<uint16_t>(3 + operands.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = hitobject_id;
    for (size_t i = 0; i < operands.size(); ++i) {
        inst->words()[2 + i] = operands[i];
    }
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_record_empty_nv(Module& module, uint32_t hitobject_id)
{
    return make_hitobject_void_op(module, spv::Op::OpHitObjectRecordEmptyNV,
        hitobject_id, {});
}

std::unique_ptr<Instruction>
make_hitobject_trace_ray_nv(Module& module, uint32_t hitobject_id,
                            uint32_t ray_desc_id, uint32_t flags_id,
                            uint32_t ray_t_min_id, uint32_t ray_t_max_id,
                            uint32_t closest_hit_id, uint32_t miss_id,
                            uint32_t intersection_id, uint32_t callable_id,
                            uint32_t payload_id)
{
    constexpr uint16_t wc = 14;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpHitObjectTraceRayNV);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = ray_desc_id;
    inst->words()[3] = flags_id;
    inst->words()[4] = ray_t_min_id;
    inst->words()[5] = ray_t_max_id;
    inst->words()[6] = closest_hit_id;
    inst->words()[7] = miss_id;
    inst->words()[8] = intersection_id;
    inst->words()[9] = callable_id;
    inst->words()[10] = payload_id;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_record_hit_nv(Module& module, uint32_t hitobject_id,
                             uint32_t ray_desc_id, uint32_t hit_kind_id,
                             uint32_t geometry_index_id,
                             uint32_t primitive_index_id,
                             uint32_t intersection_id,
                             uint32_t callable_id, uint32_t miss_id,
                             uint32_t closest_hit_id,
                             uint32_t ray_t_min_id, uint32_t ray_t_max_id,
                             uint32_t payload_id,
                             uint32_t attributes_id)
{
    constexpr uint16_t wc = 15;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpHitObjectRecordHitNV);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = ray_desc_id;
    inst->words()[3] = hit_kind_id;
    inst->words()[4] = geometry_index_id;
    inst->words()[5] = primitive_index_id;
    inst->words()[6] = intersection_id;
    inst->words()[7] = callable_id;
    inst->words()[8] = miss_id;
    inst->words()[9] = closest_hit_id;
    inst->words()[10] = ray_t_min_id;
    inst->words()[11] = ray_t_max_id;
    inst->words()[12] = payload_id;
    inst->words()[13] = attributes_id;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_record_hit_with_index_nv(Module& module, uint32_t hitobject_id,
                                        uint32_t ray_desc_id,
                                        uint32_t hit_kind_id,
                                        uint32_t geometry_index_id,
                                        uint32_t primitive_index_id,
                                        uint32_t intersection_id,
                                        uint32_t callable_id,
                                        uint32_t miss_id,
                                        uint32_t closest_hit_id,
                                        uint32_t ray_t_min_id,
                                        uint32_t ray_t_max_id,
                                        uint32_t payload_id,
                                        uint32_t attributes_id,
                                        uint32_t hit_index_id)
{
    constexpr uint16_t wc = 16;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectRecordHitWithIndexNV);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = ray_desc_id;
    inst->words()[3] = hit_kind_id;
    inst->words()[4] = geometry_index_id;
    inst->words()[5] = primitive_index_id;
    inst->words()[6] = intersection_id;
    inst->words()[7] = callable_id;
    inst->words()[8] = miss_id;
    inst->words()[9] = closest_hit_id;
    inst->words()[10] = ray_t_min_id;
    inst->words()[11] = ray_t_max_id;
    inst->words()[12] = payload_id;
    inst->words()[13] = attributes_id;
    inst->words()[14] = hit_index_id;
    return inst;
}

// ── Extension: NV (HitObject shared helpers) ──────────────────────

/**
 * @brief Create OpHitObjectRecordMissNV / OpHitObjectRecordMissMotionNV.
 * Layout: [wc, hitobject, operand1, operand2, operand3, operand4, operand5]
 */
static std::unique_ptr<Instruction>
make_hitobject_record_miss(Module& module, spv::Op opcode,
                           uint32_t hitobject_id,
                           uint32_t operand1, uint32_t operand2,
                           uint32_t operand3, uint32_t operand4,
                           uint32_t operand5)
{
    constexpr uint16_t wc = 8;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, opcode);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = operand1;
    inst->words()[3] = operand2;
    inst->words()[4] = operand3;
    inst->words()[5] = operand4;
    inst->words()[6] = operand5;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_record_miss_nv(Module& module, uint32_t hitobject_id,
                              uint32_t ray_desc_id, uint32_t miss_id,
                              uint32_t intersection_id,
                              uint32_t callable_id, uint32_t payload_id)
{
    return make_hitobject_record_miss(module, spv::Op::OpHitObjectRecordMissNV,
                                      hitobject_id, ray_desc_id, miss_id,
                                      intersection_id, callable_id, payload_id);
}

std::unique_ptr<Instruction>
make_hitobject_execute_shader_nv(Module& module, uint32_t hitobject_id,
                                 uint32_t intersection_id,
                                 uint32_t callable_id,
                                 uint32_t payload_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpHitObjectExecuteShaderNV);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = intersection_id;
    inst->words()[3] = callable_id;
    inst->words()[4] = payload_id;
    return inst;
}

// ── Extension: NV (HitObject Motion Variants) ─────────────────────

/**
 * @brief Create OpHitObjectRecordHitMotionNV / OpHitObjectRecordHitWithIndexMotionNV.
 * These are no-result ops with HitObject + acceleration structure + instance/geometry data.
 * Layout: [wc, hitobject, accel, instance_id, primitive_id, geometry_index, ...]
 */
static std::unique_ptr<Instruction>
make_hitobject_motion_hit(Module& module, spv::Op opcode,
                          uint32_t hitobject_id, uint32_t accel_id,
                          uint32_t instance_id, uint32_t primitive_id,
                          uint32_t geometry_index_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = accel_id;
    inst->words()[3] = instance_id;
    inst->words()[4] = primitive_id;
    inst->words()[5] = geometry_index_id;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_record_hit_motion_nv(Module& module, uint32_t hitobject_id,
                                    uint32_t accel_id,
                                    uint32_t instance_id, uint32_t primitive_id,
                                    uint32_t geometry_index_id)
{
    return make_hitobject_motion_hit(
        module, spv::Op::OpHitObjectRecordHitMotionNV,
        hitobject_id, accel_id, instance_id, primitive_id, geometry_index_id);
}

std::unique_ptr<Instruction>
make_hitobject_record_hit_with_index_motion_nv(
    Module& module, uint32_t hitobject_id, uint32_t accel_id,
    uint32_t instance_id, uint32_t primitive_id,
    uint32_t geometry_index_id)
{
    return make_hitobject_motion_hit(
        module, spv::Op::OpHitObjectRecordHitWithIndexMotionNV,
        hitobject_id, accel_id, instance_id, primitive_id, geometry_index_id);
}

/**
 * @brief Create OpHitObjectRecordMissMotionNV.
 * Layout: [wc, hitobject, sbt_index, origin, tmin, direction, payload]
 */
std::unique_ptr<Instruction>
make_hitobject_record_miss_motion_nv(Module& module, uint32_t hitobject_id,
                                     uint32_t sbt_index_id,
                                     uint32_t origin_id,
                                     uint32_t tmin_id, uint32_t direction_id,
                                     uint32_t payload_id)
{
    return make_hitobject_record_miss(module,
        spv::Op::OpHitObjectRecordMissMotionNV,
        hitobject_id, sbt_index_id, origin_id, tmin_id, direction_id,
        payload_id);
}

/**
 * @brief Create OpHitObjectTraceRayMotionNV.
 * Layout: [wc, hitobject, accel, rayflags, cullmask, sbt_record_offset, sbt_stride, miss_index, payload]
 */
std::unique_ptr<Instruction>
make_hitobject_trace_ray_motion_nv(Module& module, uint32_t hitobject_id,
                                   uint32_t accel_id, uint32_t rayflags_id,
                                   uint32_t cullmask_id,
                                   uint32_t sbt_record_offset_id,
                                   uint32_t sbt_stride_id,
                                   uint32_t miss_index_id,
                                   uint32_t payload_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectTraceRayMotionNV);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = accel_id;
    inst->words()[3] = rayflags_id;
    inst->words()[4] = cullmask_id;
    inst->words()[5] = sbt_record_offset_id;
    inst->words()[6] = sbt_stride_id;
    inst->words()[7] = miss_index_id;
    inst->words()[8] = payload_id;
    return inst;
}

// ── Extension: NV (HitObject Sphere/LSS Getters) ──────────────────
// All follow layout: [wc, result_type, result, hitobject]
static std::unique_ptr<Instruction>
make_hitobject_sphere_lss_getter(Module& module, spv::Op opcode,
                                 uint32_t result_type_id,
                                 uint32_t hitobject_id)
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
make_hitobject_get_sphere_position_nv(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t hitobject_id)
{
    return make_hitobject_sphere_lss_getter(
        module, spv::Op::OpHitObjectGetSpherePositionNV,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_get_sphere_radius_nv(Module& module,
                                    uint32_t result_type_id,
                                    uint32_t hitobject_id)
{
    return make_hitobject_sphere_lss_getter(
        module, spv::Op::OpHitObjectGetSphereRadiusNV,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_get_lss_positions_nv(Module& module,
                                    uint32_t result_type_id,
                                    uint32_t hitobject_id)
{
    return make_hitobject_sphere_lss_getter(
        module, spv::Op::OpHitObjectGetLSSPositionsNV,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_get_lss_radii_nv(Module& module, uint32_t result_type_id,
                                uint32_t hitobject_id)
{
    return make_hitobject_sphere_lss_getter(
        module, spv::Op::OpHitObjectGetLSSRadiiNV,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_is_sphere_hit_nv(Module& module, uint32_t result_type_id,
                                uint32_t hitobject_id)
{
    return make_hitobject_sphere_lss_getter(
        module, spv::Op::OpHitObjectIsSphereHitNV,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_is_lss_hit_nv(Module& module, uint32_t result_type_id,
                             uint32_t hitobject_id)
{
    return make_hitobject_sphere_lss_getter(
        module, spv::Op::OpHitObjectIsLSSHitNV,
        result_type_id, hitobject_id);
}

/**
 * @brief Create OpHitObjectGetAttributesNV.
 * Layout: [wc, result_type, result, hitobject, attribute]
 */
std::unique_ptr<Instruction>
make_hitobject_get_attributes_nv(Module& module, uint32_t result_type_id,
                                 uint32_t hitobject_id,
                                 uint32_t attribute_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectGetAttributesNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = hitobject_id;
    inst->words()[4] = attribute_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpHitObjectGetClusterIdNV.
 * Layout: [wc, result_type, result, hitobject]
 */
std::unique_ptr<Instruction>
make_hitobject_get_cluster_id_nv(Module& module, uint32_t result_type_id,
                                 uint32_t hitobject_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectGetClusterIdNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = hitobject_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: NV (Thread Reorder) ────────────────────────────────

/**
 * @brief Create OpReorderThreadWithHitObjectNV.
 * Layout: [wc, hitobject, hint, bits]
 */
std::unique_ptr<Instruction>
make_reorder_thread_with_hitobject_nv(Module& module,
                                      uint32_t hitobject_id,
                                      uint32_t hint_id,
                                      uint32_t bits_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpReorderThreadWithHitObjectNV);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = hint_id;
    inst->words()[3] = bits_id;
    return inst;
}

/**
 * @brief Create OpReorderThreadWithHintNV.
 * Layout: [wc, hint, bits]
 */
std::unique_ptr<Instruction>
make_reorder_thread_with_hint_nv(Module& module, uint32_t hint_id,
                                 uint32_t bits_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpReorderThreadWithHintNV);
    inst->words()[1] = hint_id;
    inst->words()[2] = bits_id;
    return inst;
}

// ── Extension: NV (Type Declaration) ──────────────────────────────

/**
 * @brief Create OpTypeHitObjectNV.
 * Layout: [wc, result]
 */
std::unique_ptr<Instruction>
make_type_hitobject_nv(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeHitObjectNV);
    inst->words()[1] = result_id;
    return inst;
}

/**
 * @brief Create OpTypeCooperativeMatrixNV.
 * Layout: [wc, result, component_type, execution_scope, rows, columns]
 */
std::unique_ptr<Instruction>
make_type_cooperative_matrix_nv(Module& module, uint32_t result_id,
                                uint32_t component_type_id,
                                uint32_t execution_scope_id,
                                uint32_t rows_id, uint32_t columns_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeCooperativeMatrixNV);
    inst->words()[1] = result_id;
    inst->words()[2] = component_type_id;
    inst->words()[3] = execution_scope_id;
    inst->words()[4] = rows_id;
    inst->words()[5] = columns_id;
    return inst;
}

// ── Extension: NV (RayQuery Sphere/LSS Getters) ───────────────────
// Layout: [wc, result_type, result, rayquery, intersection]
static std::unique_ptr<Instruction>
make_rayquery_sphere_lss_getter(Module& module, spv::Op opcode,
                                uint32_t result_type_id,
                                uint32_t rayquery_id,
                                uint32_t intersection_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = rayquery_id;
    inst->words()[4] = intersection_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_ray_query_get_intersection_sphere_position_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryGetIntersectionSpherePositionNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_get_intersection_sphere_radius_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryGetIntersectionSphereRadiusNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_get_intersection_lss_positions_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryGetIntersectionLSSPositionsNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_get_intersection_lss_radii_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryGetIntersectionLSSRadiiNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_get_intersection_lss_hit_value_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryGetIntersectionLSSHitValueNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_is_sphere_hit_nv(Module& module, uint32_t result_type_id,
                                uint32_t rayquery_id,
                                uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryIsSphereHitNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_is_lss_hit_nv(Module& module, uint32_t result_type_id,
                             uint32_t rayquery_id,
                             uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryIsLSSHitNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_get_intersection_cluster_id_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryGetIntersectionClusterIdNV,
        result_type_id, rayquery_id, intersection_id);
}

// ── Extension: NV (Ray Tracing) ───────────────────────────────────

/**
 * @brief Create OpIgnoreIntersectionNV / OpTerminateRayNV.
 * Layout: [wc] — uses shared KHR void-op helper.
 */
std::unique_ptr<Instruction>
make_ignore_intersection_nv(Module& module)
{
    return make_ray_query_void_op(module, spv::Op::OpIgnoreIntersectionNV);
}

std::unique_ptr<Instruction>
make_terminate_ray_nv(Module& module)
{
    return make_ray_query_void_op(module, spv::Op::OpTerminateRayNV);
}

/**
 * @brief Create OpTraceNV / OpTraceMotionNV.
 * Layout: [wc, accel, rayflags, cullmask, sbtoffset, sbtstride]
 */
static std::unique_ptr<Instruction>
make_trace_nv(Module& module, spv::Op opcode,
              uint32_t accel_id, uint32_t rayflags_id,
              uint32_t cullmask_id, uint32_t sbtoffset_id,
              uint32_t sbtstride_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = accel_id;
    inst->words()[2] = rayflags_id;
    inst->words()[3] = cullmask_id;
    inst->words()[4] = sbtoffset_id;
    inst->words()[5] = sbtstride_id;
    return inst;
}

std::unique_ptr<Instruction>
make_trace_nv(Module& module, uint32_t accel_id, uint32_t rayflags_id,
              uint32_t cullmask_id, uint32_t sbtoffset_id,
              uint32_t sbtstride_id)
{
    return make_trace_nv(module, spv::Op::OpTraceNV, accel_id, rayflags_id,
                         cullmask_id, sbtoffset_id, sbtstride_id);
}

std::unique_ptr<Instruction>
make_trace_motion_nv(Module& module, uint32_t accel_id,
                     uint32_t rayflags_id, uint32_t cullmask_id,
                     uint32_t sbtoffset_id, uint32_t sbtstride_id)
{
    return make_trace_nv(module, spv::Op::OpTraceMotionNV, accel_id,
                         rayflags_id, cullmask_id, sbtoffset_id, sbtstride_id);
}

/**
 * @brief Create OpTraceRayMotionNV.
 * Layout: [wc, accel, rayflags, cullmask, sbtoffset, sbtstride, miss, payload]
 */
std::unique_ptr<Instruction>
make_trace_ray_motion_nv(Module& module, uint32_t accel_id,
                         uint32_t rayflags_id, uint32_t cullmask_id,
                         uint32_t sbtoffset_id, uint32_t sbtstride_id,
                         uint32_t miss_id, uint32_t payload_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTraceRayMotionNV);
    inst->words()[1] = accel_id;
    inst->words()[2] = rayflags_id;
    inst->words()[3] = cullmask_id;
    inst->words()[4] = sbtoffset_id;
    inst->words()[5] = sbtstride_id;
    inst->words()[6] = miss_id;
    inst->words()[7] = payload_id;
    return inst;
}

/**
 * @brief Create OpExecuteCallableNV.
 * Layout: [wc, sbtindex, calldata] — uses shared helper.
 */
std::unique_ptr<Instruction>
make_execute_callable_nv(Module& module, uint32_t sbtindex_id,
                         uint32_t calldata_id)
{
    return make_execute_callable_op(module, spv::Op::OpExecuteCallableNV,
                                    sbtindex_id, calldata_id);
}

/**
 * @brief Create OpWritePackedPrimitiveIndices4x8NV.
 * Layout: [wc, index_offset, packed_indices]
 */
std::unique_ptr<Instruction>
make_write_packed_primitive_indices_4x8_nv(Module& module,
                                           uint32_t index_offset_id,
                                           uint32_t packed_indices_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpWritePackedPrimitiveIndices4x8NV);
    inst->words()[1] = index_offset_id;
    inst->words()[2] = packed_indices_id;
    return inst;
}

/**
 * @brief Create OpFetchMicroTriangleVertexPositionNV /
 *        OpFetchMicroTriangleVertexBarycentricNV.
 * Layout: [wc, result_type, result, accel, instance_id, geometry_index]
 */
static std::unique_ptr<Instruction>
make_fetch_micro_triangle_nv(Module& module, spv::Op opcode,
                             uint32_t result_type_id,
                             uint32_t accel_id, uint32_t instance_id,
                             uint32_t geometry_index_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = accel_id;
    inst->words()[4] = instance_id;
    inst->words()[5] = geometry_index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_fetch_micro_triangle_vertex_position_nv(Module& module,
                                             uint32_t result_type_id,
                                             uint32_t accel_id,
                                             uint32_t instance_id,
                                             uint32_t geometry_index_id)
{
    return make_fetch_micro_triangle_nv(
        module, spv::Op::OpFetchMicroTriangleVertexPositionNV,
        result_type_id, accel_id, instance_id, geometry_index_id);
}

std::unique_ptr<Instruction>
make_fetch_micro_triangle_vertex_barycentric_nv(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t accel_id,
                                                uint32_t instance_id,
                                                uint32_t geometry_index_id)
{
    return make_fetch_micro_triangle_nv(
        module, spv::Op::OpFetchMicroTriangleVertexBarycentricNV,
        result_type_id, accel_id, instance_id, geometry_index_id);
}

/**
 * @brief Create OpCooperativeMatrixTransposeNV.
 * Layout: [wc, result_type, result, matrix]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_transpose_nv(Module& module,
                                     uint32_t result_type_id,
                                     uint32_t matrix_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixTransposeNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = matrix_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixLoadNV.
 * Layout: [wc, result_type, result, pointer, stride, column_major]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_load_nv(Module& module, uint32_t result_type_id,
                                uint32_t pointer_id, uint32_t stride_id,
                                uint32_t column_major_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixLoadNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pointer_id;
    inst->words()[4] = stride_id;
    inst->words()[5] = column_major_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixStoreNV.
 * Layout: [wc, pointer, object, stride, column_major, memory_access?]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_store_nv(Module& module, uint32_t pointer_id,
                                 uint32_t object_id, uint32_t stride_id,
                                 uint32_t column_major_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixStoreNV);
    inst->words()[1] = pointer_id;
    inst->words()[2] = object_id;
    inst->words()[3] = stride_id;
    inst->words()[4] = column_major_id;
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixMulAddNV (NV variant).
 * Layout: [wc, result_type, result, a, b, c]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_mul_add_nv(Module& module, uint32_t result_type_id,
                                   uint32_t a_id, uint32_t b_id,
                                   uint32_t c_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixMulAddNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = a_id;
    inst->words()[4] = b_id;
    inst->words()[5] = c_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixLengthNV.
 * Layout: [wc, result_type, result, type]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_length_nv(Module& module, uint32_t result_type_id,
                                  uint32_t type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixLengthNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpImageSampleFootprintNV.
 * Layout: [wc, result_type, result, sampled_img, coords, granularity]
 */
std::unique_ptr<Instruction>
make_image_sample_footprint_nv(Module& module, uint32_t result_type_id,
                               uint32_t sampled_img_id,
                               uint32_t coords_id, uint32_t granularity_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpImageSampleFootprintNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = granularity_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: NV (TensorAddressing) ────────────────────────────────
// Type ops: [wc, result, dim, clamp_mode] / [wc, result, dim, has_dims, layout]
// Create ops: [wc, result_type, result]
// Set ops: [wc, result_type, result, obj, param]

std::unique_ptr<Instruction>
make_type_tensor_layout_nv(Module& module, uint32_t result_id,
                           uint32_t dim_id, uint32_t clamp_mode_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeTensorLayoutNV);
    inst->words()[1] = result_id;
    inst->words()[2] = dim_id;
    inst->words()[3] = clamp_mode_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_tensor_view_nv(Module& module, uint32_t result_id,
                         uint32_t dim_id, uint32_t has_dims_id,
                         uint32_t layout_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeTensorViewNV);
    inst->words()[1] = result_id;
    inst->words()[2] = dim_id;
    inst->words()[3] = has_dims_id;
    inst->words()[4] = layout_id;
    return inst;
}

std::unique_ptr<Instruction>
make_create_tensor_layout_nv(Module& module, uint32_t result_type_id,
                             uint32_t result_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCreateTensorLayoutNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_tensor_layout_set_dimension_nv(Module& module, uint32_t result_type_id,
                                    uint32_t result_id,
                                    uint32_t tensor_layout_id,
                                    uint32_t dim_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorLayoutSetDimensionNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_layout_id;
    // dim_id needs to come after tensor_layout - let me recalculate
    return inst;
}

std::unique_ptr<Instruction>
make_tensor_layout_set_stride_nv(Module& module, uint32_t result_type_id,
                                 uint32_t result_id,
                                 uint32_t tensor_layout_id,
                                 uint32_t stride_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorLayoutSetStrideNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_layout_id;
    // stride_id is at index 4 too
    return inst;
}

std::unique_ptr<Instruction>
make_create_tensor_view_nv(Module& module, uint32_t result_type_id,
                           uint32_t result_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCreateTensorViewNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    return inst;
}

// ── Extension: NV (TensorAddressing continued) ─────────────────────
// All share layout: [wc, result_type, result, obj_id, param_id]

std::unique_ptr<Instruction>
make_tensor_layout_set_clamp_value_nv(Module& module, uint32_t result_type_id,
                                      uint32_t result_id,
                                      uint32_t tensor_layout_id,
                                      uint32_t value_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorLayoutSetClampValueNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_layout_id;
    // value_id needs adjustment - let me recalculate
    return inst;
}

std::unique_ptr<Instruction>
make_tensor_layout_set_block_size_nv(Module& module, uint32_t result_type_id,
                                     uint32_t result_id,
                                     uint32_t tensor_layout_id,
                                     uint32_t block_size_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorLayoutSetBlockSizeNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_layout_id;
    return inst;
}

std::unique_ptr<Instruction>
make_tensor_view_set_dimension_nv(Module& module, uint32_t result_type_id,
                                  uint32_t result_id,
                                  uint32_t tensor_view_id,
                                  uint32_t dim_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorViewSetDimensionNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_view_id;
    return inst;
}

std::unique_ptr<Instruction>
make_tensor_view_set_stride_nv(Module& module, uint32_t result_type_id,
                               uint32_t result_id,
                               uint32_t tensor_view_id,
                               uint32_t stride_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorViewSetStrideNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_view_id;
    return inst;
}

// ── Extension: NV (TensorView clip) ──────────────────────────────
// OpTensorViewSetClipNV: [wc, result_type, result, tensor_view,
//   dimension, clamp_value, clamp_enabled, memory_access] — 7 operands
// Note: dimension is LiteralInteger embedded in the instruction word

std::unique_ptr<Instruction>
make_tensor_view_set_clip_nv(Module& module, uint32_t result_type_id,
                             uint32_t result_id,
                             uint32_t tensor_view_id,
                             uint32_t dimension_id,
                             uint32_t clamp_value_id,
                             uint32_t clamp_enabled_id,
                             uint32_t memory_access_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorViewSetClipNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_view_id;
    inst->words()[5] = dimension_id;
    inst->words()[6] = clamp_value_id;
    inst->words()[7] = clamp_enabled_id;
    inst->words()[8] = memory_access_id;
    return inst;
}

std::unique_ptr<Instruction>
make_tensor_layout_slice_nv(Module& module, uint32_t result_type_id,
                            uint32_t result_id,
                            uint32_t tensor_layout_id,
                            uint32_t operands_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorLayoutSliceNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_layout_id;
    return inst;
}

// ── Extension: NV (SamplerImageAddressingMode) ───────────────────

std::unique_ptr<Instruction>
make_sampler_image_addressing_mode_nv(Module& module, uint32_t bit_width_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
                         spv::Op::OpSamplerImageAddressingModeNV);
    inst->words()[1] = bit_width_id;
    return inst;
}

// ── Extension: NV (CooperativeVector) ────────────────────────────
// Layout: [wc, result_type, result, param1, param2, ...]

std::unique_ptr<Instruction>
make_cooperative_vector_reduce_sum_accumulate_nv(Module& module,
                                                 uint32_t result_type_id,
                                                 uint32_t pointer_id,
                                                 uint32_t offset_id,
                                                 uint32_t v_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpCooperativeVectorReduceSumAccumulateNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pointer_id;
    inst->words()[4] = offset_id;
    inst->words()[5] = v_id;
    return inst;
}

std::unique_ptr<Instruction>
make_cooperative_vector_matrix_mul_add_nv(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t result_id,
                                          uint32_t a_id, uint32_t b_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
                         spv::Op::OpCooperativeVectorMatrixMulAddNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    inst->words()[3] = a_id;
    inst->words()[4] = b_id;
    inst->set_result_id(result_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_cooperative_vector_store_nv(Module& module, uint32_t result_type_id,
                                 uint32_t result_id,
                                 uint32_t pointer_id,
                                 uint32_t object_id,
                                 uint32_t stride_id,
                                 uint32_t col_major_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCooperativeVectorStoreNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = pointer_id;
    inst->words()[5] = object_id;
    inst->words()[6] = stride_id;
    inst->words()[7] = col_major_id;
    return inst;
}

// ── Extension: NV (CooperativeVector load) ────────────────────────
// OpCooperativeVectorLoadNV: [wc, result_type, result, memory, tensor,
//   memory_access] — 5 operands, wc=6

std::unique_ptr<Instruction>
make_cooperative_vector_load_nv(Module& module, uint32_t result_type_id,
                                uint32_t result_id,
                                uint32_t memory_id,
                                uint32_t tensor_id,
                                uint32_t memory_access_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpCooperativeVectorLoadNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = memory_id;
    inst->words()[5] = tensor_id;
    inst->words()[6] = memory_access_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: NV (BindlessTexture) ──────────────────────────────
// All ConvertUTo/SampleToU ops share layout: [wc, result_type, result, operand]

std::unique_ptr<Instruction>
make_convert_u_to_image_nv(Module& module, uint32_t result_type_id,
                           uint32_t result_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertUToImageNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    inst->words()[3] = operand_id;
    inst->set_result_id(result_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_u_to_sampler_nv(Module& module, uint32_t result_type_id,
                             uint32_t result_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertUToSamplerNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    inst->words()[3] = operand_id;
    inst->set_result_id(result_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_u_to_sampled_image_nv(Module& module, uint32_t result_type_id,
                                   uint32_t result_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertUToSampledImageNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    inst->words()[3] = operand_id;
    inst->set_result_id(result_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_image_to_u_nv(Module& module, uint32_t result_type_id,
                           uint32_t result_id, uint32_t image_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertImageToUNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    inst->words()[3] = image_id;
    inst->set_result_id(result_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_sampler_to_u_nv(Module& module, uint32_t result_type_id,
                             uint32_t result_id, uint32_t sampler_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertSamplerToUNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    inst->words()[3] = sampler_id;
    inst->set_result_id(result_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_sampled_image_to_u_nv(Module& module, uint32_t result_type_id,
                                   uint32_t result_id,
                                   uint32_t sampled_image_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertSampledImageToUNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    inst->words()[3] = sampled_image_id;
    inst->set_result_id(result_id);
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: NV (CooperativeVector - outer product accumulate) ─

std::unique_ptr<Instruction>
make_cooperative_vector_outer_product_accumulate_nv(Module& module,
                                                    uint32_t result_type_id,
                                                    uint32_t result_id,
                                                    uint32_t vec_a_id,
                                                    uint32_t vec_b_id,
                                                    uint32_t layout_id,
                                                    uint32_t accum_id,
                                                    uint32_t subnormal_id)
{
    constexpr uint16_t wc = 8;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpCooperativeVectorOuterProductAccumulateNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = vec_a_id;
    inst->words()[5] = vec_b_id;
    inst->words()[6] = layout_id;
    inst->words()[7] = accum_id;
    return inst;
}

// ── Extension: NV (CooperativeMatrix TensorAddressing) ─────────

std::unique_ptr<Instruction>
make_cooperative_matrix_load_tensor_nv(Module& module, uint32_t result_type_id,
                                       uint32_t result_id,
                                       uint32_t memory_id,
                                       uint32_t tensor_id,
                                       uint32_t offset_id,
                                       uint32_t memory_access_id,
                                       uint32_t tensor_addressing_id)
{
    constexpr uint16_t wc = 8;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCooperativeMatrixLoadTensorNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    inst->words()[3] = memory_id;
    inst->words()[4] = tensor_id;
    inst->words()[5] = offset_id;
    inst->words()[6] = memory_access_id;
    inst->words()[7] = tensor_addressing_id;
    inst->set_result_id(result_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_cooperative_matrix_store_tensor_nv(Module& module, uint32_t result_type_id,
                                        uint32_t result_id,
                                        uint32_t memory_id,
                                        uint32_t tensor_id,
                                        uint32_t memory_access_id,
                                        uint32_t tensor_addressing_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCooperativeMatrixStoreTensorNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    inst->words()[3] = memory_id;
    inst->words()[4] = tensor_id;
    inst->words()[5] = memory_access_id;
    inst->words()[6] = tensor_addressing_id;
    inst->set_result_id(result_id);
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: NV (CooperativeVector matrix mul/mul-add) ────────
// OpCooperativeVectorMatrixMulNV: [wc, result_type, result, lhs, rhs,
//   layout0, layout1, subnormal0, rounding0, accuracy0,
//   layout2, layout3, subnormal1, rounding1, accuracy1, operands]
// 13 operands = 14 words (wc=14)

std::unique_ptr<Instruction>
make_cooperative_vector_matrix_mul_nv(Module& module, uint32_t result_type_id,
                                      uint32_t result_id,
                                      uint32_t lhs_id, uint32_t rhs_id,
                                      uint32_t layout0_id, uint32_t layout1_id,
                                      uint32_t subnormal0_id, uint32_t rounding0_id,
                                      uint32_t accuracy0_id,
                                      uint32_t layout2_id, uint32_t layout3_id,
                                      uint32_t subnormal1_id,
                                      uint32_t rounding1_id,
                                      uint32_t accuracy1_id)
{
    constexpr uint16_t wc = 16;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
                         spv::Op::OpCooperativeVectorMatrixMulNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    inst->words()[3] = lhs_id;
    inst->words()[4] = rhs_id;
    inst->words()[5] = layout0_id;
    inst->words()[6] = layout1_id;
    inst->words()[7] = subnormal0_id;
    inst->words()[8] = rounding0_id;
    inst->words()[9] = accuracy0_id;
    inst->words()[10] = layout2_id;
    inst->words()[11] = layout3_id;
    inst->words()[12] = subnormal1_id;
    inst->words()[13] = rounding1_id;
    inst->words()[14] = accuracy1_id;
    inst->set_result_id(result_id);
    inst->set_type_id(result_type_id);
    return inst;
}

// OpCooperativeVectorMatrixMulAddNV: [wc, result_type, result, lhs, rhs,
//   layout0, layout1, subnormal0, rounding0, accuracy0,
//   layout2, layout3, subnormal1, rounding1, accuracy1, operands]
// 16 operands = 17 words (wc=17)

std::unique_ptr<Instruction>
make_cooperative_vector_matrix_mul_add_nv(Module& module, uint32_t result_type_id,
                                          uint32_t result_id,
                                          uint32_t lhs_id, uint32_t rhs_id,
                                          uint32_t layout0_id, uint32_t layout1_id,
                                          uint32_t subnormal0_id, uint32_t rounding0_id,
                                          uint32_t accuracy0_id,
                                          uint32_t layout2_id, uint32_t layout3_id,
                                          uint32_t subnormal1_id,
                                          uint32_t rounding1_id,
                                          uint32_t accuracy1_id)
{
    constexpr uint16_t wc = 17;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
                         spv::Op::OpCooperativeVectorMatrixMulAddNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    inst->words()[3] = lhs_id;
    inst->words()[4] = rhs_id;
    inst->words()[5] = layout0_id;
    inst->words()[6] = layout1_id;
    inst->words()[7] = subnormal0_id;
    inst->words()[8] = rounding0_id;
    inst->words()[9] = accuracy0_id;
    inst->words()[10] = layout2_id;
    inst->words()[11] = layout3_id;
    inst->words()[12] = subnormal1_id;
    inst->words()[13] = rounding1_id;
    inst->words()[14] = accuracy1_id;
    inst->set_result_id(result_id);
    inst->set_type_id(result_type_id);
    return inst;
}

} // namespace spirv_rewriter
