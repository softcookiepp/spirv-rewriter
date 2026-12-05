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
 * @file spirv_rewriter_ext_khr.cpp
 * @brief SPIR-V extension instruction builders (KHR).
 */

#include "spirv_rewriter/spirv_rewriter_instruction.hpp"
#include "spirv_rewriter/spirv_rewriter_core.hpp"
#include "spirv_rewriter_ext_small.cpp"

namespace spirv_rewriter {
// ── Extension: KHR (subgroup ops) ────────────────────────────────────

/**
 * @brief Create OpSubgroupBallotKHR / OpSubgroupFirstInvocationKHR.
 * SubgroupBallot: [wc, result_type, result, predicate]
 * FirstInvocation: [wc, result_type, result, value]
 */
std::unique_ptr<Instruction>
make_subgroup_ballot_khr(Module& module, uint32_t result_type_id,
                         uint32_t predicate_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupBallotKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = predicate_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_first_invocation_khr(Module& module, uint32_t result_type_id,
                                   uint32_t value_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupFirstInvocationKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (untyped pointers) ────────────────────────────────

/**
 * @brief Create OpTypeUntypedPointerKHR.
 * Layout: [wc, result_type, storage_class, access]
 */
std::unique_ptr<Instruction>
make_type_untyped_pointer_khr(Module& module, uint32_t result_type_id,
                              spv::StorageClass storage_class,
                              uint32_t access_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeUntypedPointerKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = static_cast<uint32_t>(storage_class);
    inst->words()[4] = access_id;
    return inst;
}

/**
 * @brief Create OpUntypedVariableKHR.
 * Layout: [wc, result_type, result, storage_class, init? (id)]
 */
std::unique_ptr<Instruction>
make_untyped_variable_khr(Module& module, uint32_t result_type_id,
                          spv::StorageClass storage_class,
                          uint32_t initializer_id)
{
    const uint16_t wc = initializer_id != 0 ? 5 : 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpUntypedVariableKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = static_cast<uint32_t>(storage_class);
    if (initializer_id != 0) {
        inst->words()[4] = initializer_id;
    }
    return inst;
}

/**
 * @brief Create OpUntypedAccessChainKHR / OpUntypedInBoundsAccessChainKHR.
 * Layout: [wc, result_type, result, base, ...indices]
 */
std::unique_ptr<Instruction>
make_untyped_access_chain_khr(Module& module, spv::Op opcode,
                              uint32_t result_type_id, uint32_t base_id,
                              std::span<const uint32_t> indices)
{
    const uint16_t wc = static_cast<uint16_t>(4 + indices.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    for (size_t i = 0; i < indices.size(); ++i) {
        inst->words()[4 + i] = indices[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_untyped_access_chain_khr(Module& module, uint32_t result_type_id,
                              uint32_t base_id,
                              std::span<const uint32_t> indices)
{
    return make_untyped_access_chain_khr(
        module, spv::Op::OpUntypedAccessChainKHR,
        result_type_id, base_id, indices);
}

std::unique_ptr<Instruction>
make_untyped_in_bounds_access_chain_khr(Module& module,
                                        uint32_t result_type_id,
                                        uint32_t base_id,
                                        std::span<const uint32_t> indices)
{
    return make_untyped_access_chain_khr(
        module, spv::Op::OpUntypedInBoundsAccessChainKHR,
        result_type_id, base_id, indices);
}

/**
 * @brief Create OpUntypedPtrAccessChainKHR / OpUntypedInBoundsPtrAccessChainKHR.
 * Layout: [wc, result_type, result, base, component_type, ...indices]
 */
std::unique_ptr<Instruction>
make_untyped_ptr_access_chain_khr(Module& module, spv::Op opcode,
                                  uint32_t result_type_id,
                                  uint32_t base_id,
                                  uint32_t component_type_id,
                                  std::span<const uint32_t> indices)
{
    const uint16_t wc = static_cast<uint16_t>(5 + indices.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    inst->words()[4] = component_type_id;
    for (size_t i = 0; i < indices.size(); ++i) {
        inst->words()[5 + i] = indices[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_untyped_ptr_access_chain_khr(Module& module, uint32_t result_type_id,
                                  uint32_t base_id,
                                  uint32_t component_type_id,
                                  std::span<const uint32_t> indices)
{
    return make_untyped_ptr_access_chain_khr(
        module, spv::Op::OpUntypedPtrAccessChainKHR,
        result_type_id, base_id, component_type_id, indices);
}

std::unique_ptr<Instruction>
make_untyped_in_bounds_ptr_access_chain_khr(Module& module,
                                            uint32_t result_type_id,
                                            uint32_t base_id,
                                            uint32_t component_type_id,
                                            std::span<const uint32_t> indices)
{
    return make_untyped_ptr_access_chain_khr(
        module, spv::Op::OpUntypedInBoundsPtrAccessChainKHR,
        result_type_id, base_id, component_type_id, indices);
}

// ── Extension: KHR (Subgroup Operations) ────────────────────────────

/**
 * @brief Create OpSubgroupAllKHR / OpSubgroupAnyKHR / OpSubgroupAllEqualKHR
 *        OpGroupNonUniformQuadAllKHR / OpGroupNonUniformQuadAnyKHR.
 * Layout: [wc, result_type, result, predicate]
 */
static std::unique_ptr<Instruction>
make_subgroup_predicate(Module& module, spv::Op opcode,
                        uint32_t result_type_id, uint32_t predicate_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = predicate_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_all_khr(Module& module, uint32_t result_type_id,
                      uint32_t predicate_id)
{
    return make_subgroup_predicate(
        module, spv::Op::OpSubgroupAllKHR, result_type_id, predicate_id);
}

std::unique_ptr<Instruction>
make_subgroup_any_khr(Module& module, uint32_t result_type_id,
                      uint32_t predicate_id)
{
    return make_subgroup_predicate(
        module, spv::Op::OpSubgroupAnyKHR, result_type_id, predicate_id);
}

std::unique_ptr<Instruction>
make_subgroup_all_equal_khr(Module& module, uint32_t result_type_id,
                            uint32_t predicate_id)
{
    return make_subgroup_predicate(
        module, spv::Op::OpSubgroupAllEqualKHR, result_type_id, predicate_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_quad_all_khr(Module& module, uint32_t result_type_id,
                                    uint32_t predicate_id)
{
    return make_subgroup_predicate(
        module, spv::Op::OpGroupNonUniformQuadAllKHR,
        result_type_id, predicate_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_quad_any_khr(Module& module, uint32_t result_type_id,
                                    uint32_t predicate_id)
{
    return make_subgroup_predicate(
        module, spv::Op::OpGroupNonUniformQuadAnyKHR,
        result_type_id, predicate_id);
}

/**
 * @brief Create OpSubgroupReadInvocationKHR.
 * Layout: [wc, result_type, result, value, index]
 */
std::unique_ptr<Instruction>
make_subgroup_read_invocation_khr(Module& module, uint32_t result_type_id,
                                  uint32_t value_id, uint32_t index_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupReadInvocationKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->words()[4] = index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpFmaKHR.
 * Layout: [wc, result_type, result, op1, op2, op3]
 */
std::unique_ptr<Instruction>
make_fma_khr(Module& module, uint32_t result_type_id, uint32_t op1_id,
             uint32_t op2_id, uint32_t op3_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpFmaKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = op1_id;
    inst->words()[4] = op2_id;
    inst->words()[5] = op3_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpGroupNonUniformRotateKHR.
 * Layout: [wc, result_type, result, scope, value, delta, cluster_size?]
 */
std::unique_ptr<Instruction>
make_group_non_uniform_rotate_khr(Module& module, uint32_t result_type_id,
                                  uint32_t scope_id, uint32_t value_id,
                                  uint32_t delta_id, uint32_t cluster_size_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformRotateKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = scope_id;
    inst->words()[4] = value_id;
    inst->words()[5] = delta_id;
    inst->words()[6] = cluster_size_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpGroupIMulKHR / OpGroupFMulKHR / OpGroupBitwiseAndKHR /
 *        OpGroupBitwiseOrKHR / OpGroupBitwiseXorKHR / OpGroupLogicalAndKHR /
 *        OpGroupLogicalOrKHR / OpGroupLogicalXorKHR.
 * Layout: [wc, result_type, result, scope, operation, x]
 */
static std::unique_ptr<Instruction>
make_group_uniform_arithmetic_khr(Module& module, spv::Op opcode,
                                  uint32_t result_type_id,
                                  uint32_t scope_id,
                                  uint32_t operation_id,
                                  uint32_t x_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = scope_id;
    inst->words()[4] = operation_id;
    inst->words()[5] = x_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_group_imul_khr(Module& module, uint32_t result_type_id,
                    uint32_t scope_id, uint32_t operation_id,
                    uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupIMulKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_fmul_khr(Module& module, uint32_t result_type_id,
                    uint32_t scope_id, uint32_t operation_id,
                    uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupFMulKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_bitwise_and_khr(Module& module, uint32_t result_type_id,
                           uint32_t scope_id, uint32_t operation_id,
                           uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupBitwiseAndKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_bitwise_or_khr(Module& module, uint32_t result_type_id,
                          uint32_t scope_id, uint32_t operation_id,
                          uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupBitwiseOrKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_bitwise_xor_khr(Module& module, uint32_t result_type_id,
                           uint32_t scope_id, uint32_t operation_id,
                           uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupBitwiseXorKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_logical_and_khr(Module& module, uint32_t result_type_id,
                           uint32_t scope_id, uint32_t operation_id,
                           uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupLogicalAndKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_logical_or_khr(Module& module, uint32_t result_type_id,
                          uint32_t scope_id, uint32_t operation_id,
                          uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupLogicalOrKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_logical_xor_khr(Module& module, uint32_t result_type_id,
                           uint32_t scope_id, uint32_t operation_id,
                           uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupLogicalXorKHR, result_type_id, scope_id,
        operation_id, x_id);
}

// ── Extension: KHR (Dot Products) ──────────────────────────────────

/**
 * @brief Create OpSDotKHR / OpUDotKHR / OpSUDotKHR.
 * Layout: [wc, result_type, result, a, b]
 */
static std::unique_ptr<Instruction>
make_dot_khr(Module& module, spv::Op opcode,
             uint32_t result_type_id, uint32_t a_id, uint32_t b_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = a_id;
    inst->words()[4] = b_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_sdot_khr(Module& module, uint32_t result_type_id, uint32_t a_id,
              uint32_t b_id)
{
    return make_dot_khr(module, spv::Op::OpSDotKHR, result_type_id, a_id,
                        b_id);
}

std::unique_ptr<Instruction>
make_udot_khr(Module& module, uint32_t result_type_id, uint32_t a_id,
              uint32_t b_id)
{
    return make_dot_khr(module, spv::Op::OpUDotKHR, result_type_id, a_id,
                        b_id);
}

std::unique_ptr<Instruction>
make_sudot_khr(Module& module, uint32_t result_type_id, uint32_t a_id,
               uint32_t b_id)
{
    return make_dot_khr(module, spv::Op::OpSUDotKHR, result_type_id, a_id,
                        b_id);
}

/**
 * @brief Create OpSDotAccSatKHR / OpUDotAccSatKHR / OpSUDotAccSatKHR.
 * Layout: [wc, result_type, result, a, b, c]
 */
static std::unique_ptr<Instruction>
make_dot_acc_sat_khr(Module& module, spv::Op opcode,
                     uint32_t result_type_id, uint32_t a_id,
                     uint32_t b_id, uint32_t c_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = a_id;
    inst->words()[4] = b_id;
    inst->words()[5] = c_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_sdot_acc_sat_khr(Module& module, uint32_t result_type_id,
                      uint32_t a_id, uint32_t b_id, uint32_t c_id)
{
    return make_dot_acc_sat_khr(module, spv::Op::OpSDotAccSatKHR,
                                result_type_id, a_id, b_id, c_id);
}

std::unique_ptr<Instruction>
make_udot_acc_sat_khr(Module& module, uint32_t result_type_id,
                      uint32_t a_id, uint32_t b_id, uint32_t c_id)
{
    return make_dot_acc_sat_khr(module, spv::Op::OpUDotAccSatKHR,
                                result_type_id, a_id, b_id, c_id);
}

std::unique_ptr<Instruction>
make_sudot_acc_sat_khr(Module& module, uint32_t result_type_id,
                       uint32_t a_id, uint32_t b_id, uint32_t c_id)
{
    return make_dot_acc_sat_khr(module, spv::Op::OpSUDotAccSatKHR,
                                result_type_id, a_id, b_id, c_id);
}

// ── Extension: KHR (Cooperative Matrix) ────────────────────────────

/**
 * @brief Create OpTypeCooperativeMatrixKHR.
 * Layout: [wc, result, component_type, scope, rows, columns, use]
 */
std::unique_ptr<Instruction>
make_type_cooperative_matrix_khr(Module& module, uint32_t result_id,
                                 uint32_t component_type_id,
                                 uint32_t scope_id, uint32_t rows_id,
                                 uint32_t columns_id, uint32_t use_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeCooperativeMatrixKHR);
    inst->words()[1] = result_id;
    inst->words()[2] = component_type_id;
    inst->words()[3] = scope_id;
    inst->words()[4] = rows_id;
    inst->words()[5] = columns_id;
    inst->words()[6] = use_id;
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixLoadKHR.
 * Layout: [wc, result_type, result, pointer, memory_layout, stride?]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_load_khr(Module& module, uint32_t result_type_id,
                                 uint32_t pointer_id,
                                 uint32_t memory_layout_id,
                                 uint32_t stride_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixLoadKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pointer_id;
    inst->words()[4] = memory_layout_id;
    inst->words()[5] = stride_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixStoreKHR.
 * Layout: [wc, pointer, object, memory_layout, stride]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_store_khr(Module& module, uint32_t pointer_id,
                                  uint32_t object_id,
                                  uint32_t memory_layout_id,
                                  uint32_t stride_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixStoreKHR);
    inst->words()[1] = pointer_id;
    inst->words()[2] = object_id;
    inst->words()[3] = memory_layout_id;
    inst->words()[4] = stride_id;
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixMulAddKHR.
 * Layout: [wc, result_type, result, a, b, c]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_mul_add_khr(Module& module, uint32_t result_type_id,
                                    uint32_t a_id, uint32_t b_id,
                                    uint32_t c_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixMulAddKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = a_id;
    inst->words()[4] = b_id;
    inst->words()[5] = c_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixLengthKHR.
 * Layout: [wc, result_type, result, type]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_length_khr(Module& module, uint32_t result_type_id,
                                   uint32_t type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixLengthKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (Ray Tracing) ───────────────────────────────────

/**
 * @brief Create OpTypeRayQueryKHR.
 * Layout: [wc, result]
 */
std::unique_ptr<Instruction>
make_type_ray_query_khr(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeRayQueryKHR);
    inst->words()[1] = result_id;
    return inst;
}

/**
 * @brief Create OpRayQueryInitializeKHR.
 * Layout: [wc, rayquery, accel, rayflags, cullmask, rayorigin, raytmin,
 *          raydirection, raytmax]
 */
std::unique_ptr<Instruction>
make_ray_query_initialize_khr(Module& module, uint32_t rayquery_id,
                              uint32_t accel_id, uint32_t rayflags_id,
                              uint32_t cullmask_id, uint32_t rayorigin_id,
                              uint32_t raytmin_id, uint32_t raydirection_id,
                              uint32_t raytmax_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryInitializeKHR);
    inst->words()[1] = rayquery_id;
    inst->words()[2] = accel_id;
    inst->words()[3] = rayflags_id;
    inst->words()[4] = cullmask_id;
    inst->words()[5] = rayorigin_id;
    inst->words()[6] = raytmin_id;
    inst->words()[7] = raydirection_id;
    inst->words()[8] = raytmax_id;
    return inst;
}

/**
 * @brief Create OpRayQueryTerminateKHR.
 * Layout: [wc, rayquery]
 */
std::unique_ptr<Instruction>
make_ray_query_terminate_khr(Module& module, uint32_t rayquery_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryTerminateKHR);
    inst->words()[1] = rayquery_id;
    return inst;
}

/**
 * @brief Create OpRayQueryProceedKHR.
 * Layout: [wc, result_type, result, rayquery]
 */
std::unique_ptr<Instruction>
make_ray_query_proceed_khr(Module& module, uint32_t result_type_id,
                           uint32_t rayquery_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryProceedKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = rayquery_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpRayQueryGetIntersectionTypeKHR.
 * Layout: [wc, result_type, result, rayquery, intersection]
 */
std::unique_ptr<Instruction>
make_ray_query_get_intersection_type_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryGetIntersectionTypeKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = rayquery_id;
    inst->words()[4] = intersection_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_ignore_intersection_khr(Module& module)
{
    return make_ray_query_void_op(module, spv::Op::OpIgnoreIntersectionKHR);
}

std::unique_ptr<Instruction>
make_terminate_ray_khr(Module& module)
{
    return make_ray_query_void_op(module, spv::Op::OpTerminateRayKHR);
}

/**
 * @brief Create OpTraceRayKHR.
 * Layout: [wc, accel, rayflags, cullmask, sbtoffset, sbtstride,
 *          missindex, rayorigin, raytmin, raydirection, raytmax, payload]
 */
std::unique_ptr<Instruction>
make_trace_ray_khr(Module& module, uint32_t accel_id,
                   uint32_t rayflags_id, uint32_t cullmask_id,
                   uint32_t sbtoffset_id, uint32_t sbtstride_id,
                   uint32_t missindex_id, uint32_t rayorigin_id,
                   uint32_t raytmin_id, uint32_t raydirection_id,
                   uint32_t raytmax_id, uint32_t payload_id)
{
    constexpr uint16_t wc = 13;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTraceRayKHR);
    inst->words()[1] = accel_id;
    inst->words()[2] = rayflags_id;
    inst->words()[3] = cullmask_id;
    inst->words()[4] = sbtoffset_id;
    inst->words()[5] = sbtstride_id;
    inst->words()[6] = missindex_id;
    inst->words()[7] = rayorigin_id;
    inst->words()[8] = raytmin_id;
    inst->words()[9] = raydirection_id;
    inst->words()[10] = raytmax_id;
    inst->words()[11] = payload_id;
    return inst;
}

std::unique_ptr<Instruction>
make_execute_callable_khr(Module& module, uint32_t sbtindex_id,
                           uint32_t calldata_id)
{
    return make_execute_callable_op(module, spv::Op::OpExecuteCallableKHR,
                                    sbtindex_id, calldata_id);
}

/**
 * @brief Create OpConvertUToAccelerationStructureKHR.
 * Layout: [wc, result_type, result, accel]
 */
std::unique_ptr<Instruction>
make_convert_u_to_acceleration_structure_khr(Module& module,
                                             uint32_t result_type_id,
                                             uint32_t accel_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpConvertUToAccelerationStructureKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = accel_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpReportIntersectionKHR.
 * Layout: [wc, result_type, result, hit, hitkind]
 */
std::unique_ptr<Instruction>
make_report_intersection_khr(Module& module, uint32_t result_type_id,
                             uint32_t hit_id, uint32_t hitkind_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpReportIntersectionKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = hit_id;
    inst->words()[4] = hitkind_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (Clock) ─────────────────────────────────────────

/**
 * @brief Create OpReadClockKHR.
 * Layout: [wc, result_type, result, scope]
 */
std::unique_ptr<Instruction>
make_read_clock_khr(Module& module, uint32_t result_type_id,
                    uint32_t scope_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpReadClockKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = scope_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (Remaining RayQuery Getters) ───────────────────
// Most RayQuery getters share the layout:
// [wc, result_type, result, rayquery, intersection?]
// Intersection param present for all GetIntersection* ops.
// No intersection param for GetRayTMin, GetRayFlags, GetWorldRay*, etc.

/**
 * @brief Create any RayQuery getter: GetRayTMin, GetRayFlags,
 *        GetWorldRayDirection/Origin, GetIntersection*.
 * Layout A (rayquery only): [wc, result_type, result, rayquery]
 * Layout B (rayquery + intersection): [wc, result_type, result, rayquery, intersection]
 */
static std::unique_ptr<Instruction>
make_rayquery_getter(Module& module, spv::Op opcode,
                     uint32_t result_type_id, uint32_t rayquery_id,
                     uint32_t intersection_id)
{
    const uint16_t wc = intersection_id != 0 ? 6 : 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = rayquery_id;
    if (intersection_id != 0) {
        inst->words()[4] = intersection_id;
        inst->words()[5] = 0; // placeholder for intersection
        // Fix wc if needed — actually wc already accounts for it
    } else {
        // For 5-word ops: [wc, result_type, result, rayquery]
        // No extra word needed
    }
    inst->set_type_id(result_type_id);
    return inst;
}

// RayQuery getters WITHOUT intersection parameter
#define RAYQUERY_GETTER_NO_INTERSECTION(name, opcode) \
std::unique_ptr<Instruction> \
make_ray_query_get_ ## name(Module& module, uint32_t result_type_id, \
                            uint32_t rayquery_id) \
{ \
    constexpr uint16_t wc = 5; \
    std::unique_ptr<Instruction> inst = \
        make_instruction(module, wc, spv::Op::Op ## opcode); \
    inst->words()[2] = result_type_id; \
    inst->words()[3] = rayquery_id; \
    inst->set_type_id(result_type_id); \
    return inst; \
}

RAYQUERY_GETTER_NO_INTERSECTION(ray_t_min_khr, RayQueryGetRayTMinKHR)
RAYQUERY_GETTER_NO_INTERSECTION(ray_flags_khr, RayQueryGetRayFlagsKHR)
RAYQUERY_GETTER_NO_INTERSECTION(world_ray_direction_khr,
                                RayQueryGetWorldRayDirectionKHR)
RAYQUERY_GETTER_NO_INTERSECTION(world_ray_origin_khr,
                                RayQueryGetWorldRayOriginKHR)

#undef RAYQUERY_GETTER_NO_INTERSECTION

// RayQuery getters WITH intersection parameter
#define RAYQUERY_INTERSECTION_GETTER(name, opcode) \
std::unique_ptr<Instruction> \
make_ray_query_get_ ## name(Module& module, uint32_t result_type_id, \
                            uint32_t rayquery_id, uint32_t intersection_id) \
{ \
    constexpr uint16_t wc = 6; \
    std::unique_ptr<Instruction> inst = \
        make_instruction(module, wc, spv::Op::Op ## opcode); \
    inst->words()[2] = result_type_id; \
    inst->words()[3] = rayquery_id; \
    inst->words()[4] = intersection_id; \
    inst->set_type_id(result_type_id); \
    return inst; \
}

RAYQUERY_INTERSECTION_GETTER(intersection_t_khr,
                             RayQueryGetIntersectionTKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_instance_custom_index_khr,
                             RayQueryGetIntersectionInstanceCustomIndexKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_instance_id_khr,
                             RayQueryGetIntersectionInstanceIdKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_instance_shader_binding_table_record_offset_khr,
                             RayQueryGetIntersectionInstanceShaderBindingTableRecordOffsetKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_geometry_index_khr,
                             RayQueryGetIntersectionGeometryIndexKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_primitive_index_khr,
                             RayQueryGetIntersectionPrimitiveIndexKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_barycentrics_khr,
                             RayQueryGetIntersectionBarycentricsKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_front_face_khr,
                             RayQueryGetIntersectionFrontFaceKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_object_ray_direction_khr,
                             RayQueryGetIntersectionObjectRayDirectionKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_object_ray_origin_khr,
                             RayQueryGetIntersectionObjectRayOriginKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_object_to_world_khr,
                             RayQueryGetIntersectionObjectToWorldKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_world_to_object_khr,
                             RayQueryGetIntersectionWorldToObjectKHR)

#undef RAYQUERY_INTERSECTION_GETTER

// Special: GetIntersectionCandidateAABBOpaqueKHR — no intersection param
std::unique_ptr<Instruction>
make_ray_query_get_intersection_candidate_aabb_opaque_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryGetIntersectionCandidateAABBOpaqueKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = rayquery_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// Special: GetIntersectionTriangleVertexPositionsKHR
std::unique_ptr<Instruction>
make_ray_query_get_intersection_triangle_vertex_positions_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc,
        spv::Op::OpRayQueryGetIntersectionTriangleVertexPositionsKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = rayquery_id;
    inst->words()[4] = intersection_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (RayQuery Control Flow) ────────────────────────

/**
 * @brief Create OpRayQueryGenerateIntersectionKHR.
 * Layout: [wc, rayquery, hit_t]
 */
std::unique_ptr<Instruction>
make_ray_query_generate_intersection_khr(Module& module,
                                         uint32_t rayquery_id,
                                         uint32_t hit_t_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryGenerateIntersectionKHR);
    inst->words()[1] = rayquery_id;
    inst->words()[2] = hit_t_id;
    return inst;
}

/**
 * @brief Create OpRayQueryConfirmIntersectionKHR.
 * Layout: [wc, rayquery]
 */
std::unique_ptr<Instruction>
make_ray_query_confirm_intersection_khr(Module& module,
                                        uint32_t rayquery_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryConfirmIntersectionKHR);
    inst->words()[1] = rayquery_id;
    return inst;
}

// ── Extension: KHR (Type Declaration) ─────────────────────────────

/**
 * @brief Create OpTypeAccelerationStructureKHR.
 * Layout: [wc, result]
 */
std::unique_ptr<Instruction>
make_type_acceleration_structure_khr(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeAccelerationStructureKHR);
    inst->words()[1] = result_id;
    return inst;
}

// ── Extension: KHR (Untyped Ops) ──────────────────────────────────

/**
 * @brief Create OpUntypedArrayLengthKHR.
 * Layout: [wc, result_type, result, structure, pointer, array_member]
 */
std::unique_ptr<Instruction>
make_untyped_array_length_khr(Module& module, uint32_t result_type_id,
                              uint32_t structure_id, uint32_t pointer_id,
                              uint32_t array_member_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpUntypedArrayLengthKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = structure_id;
    inst->words()[4] = pointer_id;
    inst->words()[5] = array_member_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpUntypedPrefetchKHR.
 * Layout: [wc, pointer_type, pointer, num_bytes, rw, locality, cache_type]
 */
std::unique_ptr<Instruction>
make_untyped_prefetch_khr(Module& module, uint32_t pointer_type_id,
                          uint32_t pointer_id, uint32_t num_bytes_id,
                          uint32_t rw_id, uint32_t locality_id,
                          uint32_t cache_type_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpUntypedPrefetchKHR);
    inst->words()[1] = pointer_type_id;
    inst->words()[2] = pointer_id;
    inst->words()[3] = num_bytes_id;
    inst->words()[4] = rw_id;
    inst->words()[5] = locality_id;
    inst->words()[6] = cache_type_id;
    return inst;
}

/**
 * @brief Create OpUntypedGroupAsyncCopyKHR.
 * Layout: [wc, result_type, result, execution, dest, src, elem_bytes,
 *          num_elems, stride, event, dest_mem_ops, src_mem_ops]
 */
std::unique_ptr<Instruction>
make_untyped_group_async_copy_khr(Module& module, uint32_t result_type_id,
                                  uint32_t execution_id,
                                  uint32_t dest_id, uint32_t src_id,
                                  uint32_t elem_bytes_id,
                                  uint32_t num_elems_id,
                                  uint32_t stride_id, uint32_t event_id,
                                  uint32_t dest_mem_ops,
                                  uint32_t src_mem_ops)
{
    constexpr uint16_t wc = 12;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpUntypedGroupAsyncCopyKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = execution_id;
    inst->words()[4] = dest_id;
    inst->words()[5] = src_id;
    inst->words()[6] = elem_bytes_id;
    inst->words()[7] = num_elems_id;
    inst->words()[8] = stride_id;
    inst->words()[9] = event_id;
    inst->words()[10] = dest_mem_ops;
    inst->words()[11] = src_mem_ops;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (Poison/Freeze/Abort) ──────────────────────────

/**
 * @brief Create OpPoisonKHR.
 * Layout: [wc, result_type, result]
 */
std::unique_ptr<Instruction>
make_poison_khr(Module& module, uint32_t result_type_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpPoisonKHR);
    inst->words()[2] = result_type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpFreezeKHR.
 * Layout: [wc, result_type, result, value]
 */
std::unique_ptr<Instruction>
make_freeze_khr(Module& module, uint32_t result_type_id,
                uint32_t value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpFreezeKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpAbortKHR.
 * Layout: [wc, message_type, message]
 */
std::unique_ptr<Instruction>
make_abort_khr(Module& module, uint32_t message_type_id,
               uint32_t message_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAbortKHR);
    inst->words()[1] = message_type_id;
    inst->words()[2] = message_id;
    return inst;
}

// ── Extension: KHR (Constant Data) ────────────────────────────────

/**
 * @brief Create OpConstantDataKHR / OpSpecConstantDataKHR.
 * Layout: [wc, result_type, result, literal_data]
 */
static std::unique_ptr<Instruction>
make_constant_data_khr(Module& module, spv::Op opcode,
                       uint32_t result_type_id, uint32_t data_literal)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = data_literal;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_constant_data_khr(Module& module, uint32_t result_type_id,
                       uint32_t data_literal)
{
    return make_constant_data_khr(
        module, spv::Op::OpConstantDataKHR, result_type_id, data_literal);
}

std::unique_ptr<Instruction>
make_spec_constant_data_khr(Module& module, uint32_t result_type_id,
                            uint32_t data_literal)
{
    return make_constant_data_khr(
        module, spv::Op::OpSpecConstantDataKHR, result_type_id, data_literal);
}

// ── Extension: KHR (Assume/Expect) ────────────────────────────────

/**
 * @brief Create OpAssumeTrueKHR.
 * Layout: [wc, condition]
 */
std::unique_ptr<Instruction>
make_assume_true_khr(Module& module, uint32_t condition_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAssumeTrueKHR);
    inst->words()[1] = condition_id;
    return inst;
}

/**
 * @brief Create OpExpectKHR.
 * Layout: [wc, result_type, result, value, expected_value]
 */
std::unique_ptr<Instruction>
make_expect_khr(Module& module, uint32_t result_type_id,
                uint32_t value_id, uint32_t expected_value_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpExpectKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->words()[4] = expected_value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (ExtInstWithForwardRefs) ────────────────────────

/**
 * @brief Create OpExtInstWithForwardRefsKHR.
 * Layout: [wc, result_type, result, set, instruction]
 * For ops with additional operands, use the overload with std::vector.
 */
std::unique_ptr<Instruction>
make_ext_inst_with_forward_refs_khr(Module& module, uint32_t result_type_id,
                                    uint32_t result_id, uint32_t set_id,
                                    uint32_t instruction_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpExtInstWithForwardRefsKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = set_id;
    inst->words()[5] = instruction_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpExtInstWithForwardRefsKHR with explicit operand count.
 * Layout: [wc, result_type, result, set, instruction, op1, op2, ...]
 */
std::unique_ptr<Instruction>
make_ext_inst_with_forward_refs_khr(Module& module, uint32_t result_type_id,
                                    uint32_t result_id, uint32_t set_id,
                                    uint32_t instruction_id,
                                    std::vector<uint32_t> operands)
{
    const uint16_t wc = static_cast<uint16_t>(5 + operands.size());
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpExtInstWithForwardRefsKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = set_id;
    inst->words()[5] = instruction_id;
    for (uint32_t i = 0; i < operands.size(); ++i) {
        inst->words()[6 + i] = operands[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

} // namespace spirv_rewriter
