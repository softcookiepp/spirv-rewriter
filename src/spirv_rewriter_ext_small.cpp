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
 * @file spirv_rewriter_ext_small.cpp
 * @brief SPIR-V extension instruction builders (NonUniformAMD, VALVE, GOOGLE, QCOM, AMDX, ARM).
 */

#include "spirv_rewriter/spirv_rewriter_instruction.hpp"
#include "spirv_rewriter/spirv_rewriter_core.hpp"

namespace spirv_rewriter {

// ── Shared static helpers (used by KHR + NV ray tracing) ───────────────

/**
 * @brief Create any ray-query void op: OpIgnoreIntersection, OpTerminateRay, etc.
 * Layout: [wc] — no operands.
 */
static std::unique_ptr<Instruction>
make_ray_query_void_op(Module& module, spv::Op opcode)
{
    constexpr uint16_t wc = 1;
    return make_instruction(module, wc, opcode);
}

/**
 * @brief Create OpExecuteCallableKHR / OpExecuteCallableNV.
 * Layout: [wc, sbtindex, calldata]
 */
static std::unique_ptr<Instruction>
make_execute_callable_op(Module& module, spv::Op opcode,
                         uint32_t sbtindex_id,
                         uint32_t calldata_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = sbtindex_id;
    inst->words()[2] = calldata_id;
    return inst;
}

// ── Extension: NonUniformAMD (8) ─────────────────────────────────────
// Simple group arithmetic ops that share the same layout as Group ops

/**
 * @brief Create any OpGroup*NonUniformAMD instruction.
 * Word layout: [wc+opcode, result_type, result, operand, group, scope]
 */
static std::unique_ptr<Instruction>
make_group_non_uniform_amd(Module& module, spv::Op opcode,
                           uint32_t result_type_id, uint32_t operand_id,
                           uint32_t group_id, uint32_t scope_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->words()[4] = group_id;
    inst->words()[5] = scope_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_i_add(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id, uint32_t group_id,
                                 uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupIAddNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_f_add(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id, uint32_t group_id,
                                 uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupFAddNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_fmin(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupFMinNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_umin(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupUMinNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_smin(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupSMinNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_fmax(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupFMaxNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_umax(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupUMaxNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_smax(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupSMaxNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

// ── Extension: VALVE (3) ─────────────────────────────────────────────
// FDot2MixAcc and FDot4MixAcc — fused dot product with accumulation

/**
 * @brief Create OpFDot2MixAcc32VALVE / OpFDot2MixAcc16VALVE /
 *        OpFDot4MixAcc32VALVE.
 * Word layout: [wc+opcode, result_type, result, a, b, c]
 */
static std::unique_ptr<Instruction>
make_valve_fdot_mix(Module& module, spv::Op opcode,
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
make_f_dot2_mix_acc32_valve(Module& module, uint32_t result_type_id,
                            uint32_t a_id, uint32_t b_id,
                            uint32_t c_id)
{
    return make_valve_fdot_mix(module, spv::Op::OpFDot2MixAcc32VALVE,
        result_type_id, a_id, b_id, c_id);
}

std::unique_ptr<Instruction>
make_f_dot2_mix_acc16_valve(Module& module, uint32_t result_type_id,
                            uint32_t a_id, uint32_t b_id,
                            uint32_t c_id)
{
    return make_valve_fdot_mix(module, spv::Op::OpFDot2MixAcc16VALVE,
        result_type_id, a_id, b_id, c_id);
}

std::unique_ptr<Instruction>
make_f_dot4_mix_acc32_valve(Module& module, uint32_t result_type_id,
                            uint32_t a_id, uint32_t b_id,
                            uint32_t c_id)
{
    return make_valve_fdot_mix(module, spv::Op::OpFDot4MixAcc32VALVE,
        result_type_id, a_id, b_id, c_id);
}

// ── Extension: GOOGLE (2) ────────────────────────────────────────────
// DecorateString / MemberDecorateString — decoration with string operand

/**
 * @brief Create OpDecorateStringGOOGLE / OpMemberDecorateStringGOOGLE.
 * These use the same layouts as OpDecorate / OpMemberDecorate but with
 * a string ID operand instead of an integer decoration/operand.
 */
std::unique_ptr<Instruction>
make_decoration_string_google(Module& module, uint32_t target_id,
                              uint32_t decoration, uint32_t string_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpDecorateStringGOOGLE);
    inst->words()[1] = target_id;
    inst->words()[2] = decoration;
    inst->words()[3] = string_id;
    return inst;
}

std::unique_ptr<Instruction>
make_member_decoration_string_google(Module& module, uint32_t struct_id,
                                     uint32_t member_id, uint32_t decoration,
                                     uint32_t string_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpMemberDecorateStringGOOGLE);
    inst->words()[1] = struct_id;
    inst->words()[2] = member_id;
    inst->words()[3] = decoration;
    inst->words()[4] = string_id;
    return inst;
}

// ── Extension: QCOM (image block matching) ───────────────────────────
// These follow similar layouts to image operations

/**
 * @brief Create OpImageBoxFilterQCOM.
 * Word layout: [wc+opcode, result_type, result, sampled_img, coords,
 *               component, size]
 */
std::unique_ptr<Instruction>
make_image_box_filter_qcom(Module& module, uint32_t result_type_id,
                           uint32_t sampled_img_id, uint32_t coords_id,
                           uint32_t component_id, uint32_t size_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageBoxFilterQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = component_id;
    inst->words()[6] = size_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpImageBlockMatchSSDQCOM / OpImageBlockMatchSADQCOM /
 *        OpImageBlockMatchWindowSSDQCOM / OpImageBlockMatchWindowSADQCOM /
 *        OpImageBlockMatchGatherSSDQCOM / OpImageBlockMatchGatherSADQCOM.
 * Layout: [wc, result_type, result, img, coords, component, window_size,
 *          block_size, offset_id]
 */
static std::unique_ptr<Instruction>
make_image_block_match_qcom(Module& module, spv::Op opcode,
                            uint32_t result_type_id, uint32_t sampled_img_id,
                            uint32_t coords_id, uint32_t component_id,
                            uint32_t window_size_id,
                            uint32_t block_size_id, uint32_t offset_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = component_id;
    inst->words()[6] = window_size_id;
    inst->words()[7] = block_size_id;
    inst->words()[8] = offset_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_block_match_ssd_qcom(Module& module, uint32_t result_type_id,
                                uint32_t sampled_img_id, uint32_t coords_id,
                                uint32_t component_id,
                                uint32_t window_size_id,
                                uint32_t block_size_id, uint32_t offset_id)
{
    return make_image_block_match_qcom(
        module, spv::Op::OpImageBlockMatchSSDQCOM,
        result_type_id, sampled_img_id, coords_id, component_id,
        window_size_id, block_size_id, offset_id);
}

std::unique_ptr<Instruction>
make_image_block_match_sad_qcom(Module& module, uint32_t result_type_id,
                                uint32_t sampled_img_id, uint32_t coords_id,
                                uint32_t component_id,
                                uint32_t window_size_id,
                                uint32_t block_size_id, uint32_t offset_id)
{
    return make_image_block_match_qcom(
        module, spv::Op::OpImageBlockMatchSADQCOM,
        result_type_id, sampled_img_id, coords_id, component_id,
        window_size_id, block_size_id, offset_id);
}

std::unique_ptr<Instruction>
make_image_block_match_window_ssd_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t sampled_img_id,
                                       uint32_t coords_id,
                                       uint32_t component_id,
                                       uint32_t window_size_id,
                                       uint32_t block_size_id,
                                       uint32_t offset_id)
{
    return make_image_block_match_qcom(
        module, spv::Op::OpImageBlockMatchWindowSSDQCOM,
        result_type_id, sampled_img_id, coords_id, component_id,
        window_size_id, block_size_id, offset_id);
}

std::unique_ptr<Instruction>
make_image_block_match_window_sad_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t sampled_img_id,
                                       uint32_t coords_id,
                                       uint32_t component_id,
                                       uint32_t window_size_id,
                                       uint32_t block_size_id,
                                       uint32_t offset_id)
{
    return make_image_block_match_qcom(
        module, spv::Op::OpImageBlockMatchWindowSADQCOM,
        result_type_id, sampled_img_id, coords_id, component_id,
        window_size_id, block_size_id, offset_id);
}

std::unique_ptr<Instruction>
make_image_block_match_gather_ssd_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t sampled_img_id,
                                       uint32_t coords_id,
                                       uint32_t component_id,
                                       uint32_t window_size_id,
                                       uint32_t block_size_id,
                                       uint32_t offset_id)
{
    return make_image_block_match_qcom(
        module, spv::Op::OpImageBlockMatchGatherSSDQCOM,
        result_type_id, sampled_img_id, coords_id, component_id,
        window_size_id, block_size_id, offset_id);
}

std::unique_ptr<Instruction>
make_image_block_match_gather_sad_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t sampled_img_id,
                                       uint32_t coords_id,
                                       uint32_t component_id,
                                       uint32_t window_size_id,
                                       uint32_t block_size_id,
                                       uint32_t offset_id)
{
    return make_image_block_match_qcom(
        module, spv::Op::OpImageBlockMatchGatherSADQCOM,
        result_type_id, sampled_img_id, coords_id, component_id,
        window_size_id, block_size_id, offset_id);
}

/**
 * @brief Create OpBFloat16MulAddQCOM.
 * Word layout: [wc+opcode, result_type, result, a, b, c]
 */
std::unique_ptr<Instruction>
make_bfloat16_mul_add_qcom(Module& module, uint32_t result_type_id,
                           uint32_t a_id, uint32_t b_id,
                           uint32_t c_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpBFloat16MulAddQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = a_id;
    inst->words()[4] = b_id;
    inst->words()[5] = c_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpImageVectorReadQCOM / OpImageVectorWriteQCOM.
 * Layout: [wc, result_type, result, img, coords, component]
 */
std::unique_ptr<Instruction>
make_image_vector_read_qcom(Module& module, uint32_t result_type_id,
                            uint32_t sampled_img_id, uint32_t coords_id,
                            uint32_t component_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageVectorReadQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = component_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpImageVectorWriteQCOM.
 * Layout: [wc, img, coords, component, value]
 */
std::unique_ptr<Instruction>
make_image_vector_write_qcom(Module& module, uint32_t sampled_img_id,
                             uint32_t coords_id, uint32_t component_id,
                             uint32_t value_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageVectorWriteQCOM);
    inst->words()[1] = sampled_img_id;
    inst->words()[2] = coords_id;
    inst->words()[3] = component_id;
    inst->words()[4] = value_id;
    return inst;
}

/**
 * @brief Create OpBitCastArrayQCOM.
 * Layout: [wc, result_type, result, source]
 */
std::unique_ptr<Instruction>
make_bit_cast_array_qcom(Module& module, uint32_t result_type_id,
                         uint32_t source_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpBitCastArrayQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = source_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpExtractSubArrayQCOM.
 * Layout: [wc, result_type, result, src, lsb]
 */
std::unique_ptr<Instruction>
make_extract_sub_array_qcom(Module& module, uint32_t result_type_id,
                            uint32_t src_id, uint32_t lsb_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpExtractSubArrayQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = src_id;
    inst->words()[4] = lsb_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: QCOM (CoopMat + ImageGather) ──────────────────────────

/**
 * @brief Create OpCompositeConstructCoopMatQCOM.
 * Layout: [wc, result_type, result, source_array]
 */
std::unique_ptr<Instruction>
make_composite_construct_coop_mat_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t source_array_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCompositeConstructCoopMatQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = source_array_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCompositeExtractCoopMatQCOM.
 * Layout: [wc, result_type, result, source_matrix]
 */
std::unique_ptr<Instruction>
make_composite_extract_coop_mat_qcom(Module& module,
                                     uint32_t result_type_id,
                                     uint32_t source_matrix_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCompositeExtractCoopMatQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = source_matrix_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpImageGatherQCOM.
 * Layout: [wc, result_type, result, sampled_img, coords, component, mode,
 *          ...image_operands]
 */
std::unique_ptr<Instruction>
make_image_gather_qcom(Module& module, uint32_t result_type_id,
                       uint32_t sampled_img_id, uint32_t coords_id,
                       uint32_t component_id, uint32_t mode_id,
                       uint32_t image_operands_mask,
                       std::span<const uint32_t> image_operands)
{
    const uint16_t wc = static_cast<uint16_t>(
        7 + image_operands.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageGatherQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = component_id;
    inst->words()[6] = mode_id;
    if (image_operands_mask != 0) {
        inst->words()[7] = image_operands_mask;
        for (size_t i = 0; i < image_operands.size(); ++i) {
            inst->words()[8 + i] = image_operands[i];
        }
    }
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: AMDX (Node Payloads + MLA) ────────────────────────────

/**
 * @brief Create OpTypeNodePayloadArrayAMDX.
 * Layout: [wc, result, payload_type]
 */
std::unique_ptr<Instruction>
make_type_node_payload_array_amdx(Module& module, uint32_t result_id,
                                  uint32_t payload_type_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeNodePayloadArrayAMDX);
    inst->words()[1] = result_id;
    inst->words()[2] = payload_type_id;
    return inst;
}

/**
 * @brief Create OpAllocateNodePayloadsAMDX.
 * Layout: [wc, result_type, result, visibility_scope, payload_count,
 *          node_index]
 */
std::unique_ptr<Instruction>
make_allocate_node_payloads_amdx(Module& module, uint32_t result_type_id,
                                 uint32_t visibility_scope_id,
                                 uint32_t payload_count_id,
                                 uint32_t node_index_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAllocateNodePayloadsAMDX);
    inst->words()[2] = result_type_id;
    inst->words()[3] = visibility_scope_id;
    inst->words()[4] = payload_count_id;
    inst->words()[5] = node_index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpEnqueueNodePayloadsAMDX.
 * Layout: [wc, payload_array]
 */
std::unique_ptr<Instruction>
make_enqueue_node_payloads_amdx(Module& module, uint32_t payload_array_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpEnqueueNodePayloadsAMDX);
    inst->words()[1] = payload_array_id;
    return inst;
}

/**
 * @brief Create OpFinishWritingNodePayloadAMDX.
 * Layout: [wc, result_type, result, payload]
 */
std::unique_ptr<Instruction>
make_finish_writing_node_payload_amdx(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t payload_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpFinishWritingNodePayloadAMDX);
    inst->words()[2] = result_type_id;
    inst->words()[3] = payload_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpNodePayloadArrayLengthAMDX.
 * Layout: [wc, result_type, result, payload_array]
 */
std::unique_ptr<Instruction>
make_node_payload_array_length_amdx(Module& module, uint32_t result_type_id,
                                    uint32_t payload_array_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpNodePayloadArrayLengthAMDX);
    inst->words()[2] = result_type_id;
    inst->words()[3] = payload_array_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpIsNodePayloadValidAMDX.
 * Layout: [wc, result_type, result, payload_type, node_index]
 */
std::unique_ptr<Instruction>
make_is_node_payload_valid_amdx(Module& module, uint32_t result_type_id,
                                uint32_t payload_type_id,
                                uint32_t node_index_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpIsNodePayloadValidAMDX);
    inst->words()[2] = result_type_id;
    inst->words()[3] = payload_type_id;
    inst->words()[4] = node_index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpConstantStringAMDX / OpSpecConstantStringAMDX.
 * Layout: [wc, result_id, literal_string]
 */
static std::unique_ptr<Instruction>
make_amdx_string(Module& module, spv::Op opcode,
                 const std::string& string_value)
{
    constexpr uint16_t min_wc = 2;
    // String words are word-aligned (each word holds up to 4 chars)
    const uint32_t string_words =
        static_cast<uint32_t>((string_value.size() + 3) / 4);
    const uint16_t wc = static_cast<uint16_t>(min_wc + string_words);
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    // Store string bytes word-aligned
    for (uint32_t i = 0; i < string_value.size(); ++i) {
        const uint32_t word_idx = 2 + i / 4;
        const uint32_t byte_idx = i % 4;
        inst->words()[word_idx] |=
            (static_cast<uint32_t>(
                 static_cast<unsigned char>(string_value[i]))
             << (byte_idx * 8));
    }
    return inst;
}

std::unique_ptr<Instruction>
make_constant_string_amdx(Module& module,
                          const std::string& string_value)
{
    return make_amdx_string(module, spv::Op::OpConstantStringAMDX,
                            string_value);
}

std::unique_ptr<Instruction>
make_spec_constant_string_amdx(Module& module,
                               const std::string& string_value)
{
    return make_amdx_string(module, spv::Op::OpSpecConstantStringAMDX,
                            string_value);
}

// MLA ops: simple getters with level parameter
// Layout: [wc, result_type, result_id, level_id]
#define AMDX_MLA_GETTER(name, opcode) \
std::unique_ptr<Instruction> \
make_ ## name(Module& module, uint32_t result_type_id, uint32_t level_id) \
{ \
    constexpr uint16_t wc = 4; \
    std::unique_ptr<Instruction> inst = \
        make_instruction(module, wc, spv::Op::Op ## opcode); \
    inst->words()[2] = result_type_id; \
    inst->words()[3] = level_id; \
    inst->set_type_id(result_type_id); \
    return inst; \
}

AMDX_MLA_GETTER(get_instance_custom_index_at_level_amdx,
                GetInstanceCustomIndexAtLevelAMDX)
AMDX_MLA_GETTER(get_instance_id_at_level_amdx, GetInstanceIdAtLevelAMDX)
AMDX_MLA_GETTER(get_object_to_world_at_level_amdx,
                GetObjectToWorldAtLevelAMDX)
AMDX_MLA_GETTER(get_world_to_object_at_level_amdx,
                GetWorldToObjectAtLevelAMDX)

#undef AMDX_MLA_GETTER

// RayQuery MLA ops: [wc, result_type, result_id, ray_query, intersection, level]
#define AMDX_RAYQUERY_MLA_GETTER(name, opcode) \
std::unique_ptr<Instruction> \
make_ ## name(Module& module, uint32_t result_type_id, \
              uint32_t ray_query_id, uint32_t intersection_id, \
              uint32_t level_id) \
{ \
    constexpr uint16_t wc = 6; \
    std::unique_ptr<Instruction> inst = \
        make_instruction(module, wc, spv::Op::Op ## opcode); \
    inst->words()[2] = result_type_id; \
    inst->words()[3] = ray_query_id; \
    inst->words()[4] = intersection_id; \
    inst->words()[5] = level_id; \
    inst->set_type_id(result_type_id); \
    return inst; \
}

AMDX_RAYQUERY_MLA_GETTER(ray_query_get_intersection_instance_level_amdx,
                         RayQueryGetIntersectionInstanceLevelAMDX)
AMDX_RAYQUERY_MLA_GETTER(
    ray_query_get_intersection_instance_custom_index_at_level_amdx,
    RayQueryGetIntersectionInstanceCustomIndexAtLevelAMDX)
AMDX_RAYQUERY_MLA_GETTER(
    ray_query_get_intersection_instance_id_at_level_amdx,
    RayQueryGetIntersectionInstanceIdAtLevelAMDX)
AMDX_RAYQUERY_MLA_GETTER(
    ray_query_get_intersection_object_to_world_at_level_amdx,
    RayQueryGetIntersectionObjectToWorldAtLevelAMDX)
AMDX_RAYQUERY_MLA_GETTER(
    ray_query_get_intersection_world_to_object_at_level_amdx,
    RayQueryGetIntersectionWorldToObjectAtLevelAMDX)

#undef AMDX_RAYQUERY_MLA_GETTER

// ── Extension: ARM (Tensor Ops) ──────────────────────────────────────

/**
 * @brief Create OpTypeTensorARM.
 * Layout: [wc, result, element_type, rank?, shape...]
 */
std::unique_ptr<Instruction>
make_type_tensor_arm(Module& module, uint32_t result_id,
                     uint32_t element_type_id,
                     uint32_t rank_id,
                     std::span<const uint32_t> shape_ids)
{
    const uint16_t wc = static_cast<uint16_t>(3 + (rank_id != 0 ? 1 : 0)
                                               + shape_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeTensorARM);
    inst->words()[1] = result_id;
    inst->words()[2] = element_type_id;
    uint32_t idx = 3;
    if (rank_id != 0) {
        inst->words()[idx++] = rank_id;
    }
    for (uint32_t sid : shape_ids) {
        inst->words()[idx++] = sid;
    }
    return inst;
}

/**
 * @brief Create OpTensorReadARM.
 * Layout: [wc, result_type, result, tensor, coord0, coord1, ...]
 */
std::unique_ptr<Instruction>
make_tensor_read_arm(Module& module, uint32_t result_type_id,
                     uint32_t tensor_id,
                     std::span<const uint32_t> coord_ids)
{
    const uint16_t wc = static_cast<uint16_t>(4 + coord_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorReadARM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = tensor_id;
    for (size_t i = 0; i < coord_ids.size(); ++i) {
        inst->words()[4 + i] = coord_ids[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpTensorWriteARM.
 * Layout: [wc, tensor, coord0, coord1, ..., value]
 */
std::unique_ptr<Instruction>
make_tensor_write_arm(Module& module, uint32_t tensor_id,
                      uint32_t value_id,
                      std::span<const uint32_t> coord_ids)
{
    const uint16_t wc = static_cast<uint16_t>(3 + coord_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorWriteARM);
    inst->words()[1] = tensor_id;
    for (size_t i = 0; i < coord_ids.size(); ++i) {
        inst->words()[2 + i] = coord_ids[i];
    }
    inst->words()[2 + coord_ids.size()] = value_id;
    return inst;
}

/**
 * @brief Create OpTensorQuerySizeARM.
 * Layout: [wc, result_type, result, tensor, coordinate]
 */
std::unique_ptr<Instruction>
make_tensor_query_size_arm(Module& module, uint32_t result_type_id,
                           uint32_t tensor_id, uint32_t coordinate_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorQuerySizeARM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = tensor_id;
    inst->words()[4] = coordinate_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: ARM (Graph Ops) ───────────────────────────────────────

/**
 * @brief Create OpTypeGraphARM.
 * Layout: [wc, result, num_inputs, in_out_type0, in_out_type1, ...]
 */
std::unique_ptr<Instruction>
make_type_graph_arm(Module& module, uint32_t result_id,
                    uint32_t num_inputs_id,
                    std::span<const uint32_t> in_out_type_ids)
{
    const uint16_t wc = static_cast<uint16_t>(
        3 + in_out_type_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeGraphARM);
    inst->words()[1] = result_id;
    inst->words()[2] = num_inputs_id;
    for (size_t i = 0; i < in_out_type_ids.size(); ++i) {
        inst->words()[3 + i] = in_out_type_ids[i];
    }
    return inst;
}

/**
 * @brief Create OpGraphConstantARM.
 * Layout: [wc, result_type, result_id, value_id]
 */
std::unique_ptr<Instruction>
make_graph_constant_arm(Module& module, uint32_t result_type_id,
                        uint32_t value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGraphConstantARM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpGraphEntryPointARM.
 * Layout: [wc, graph_id, literal_string]
 */
std::unique_ptr<Instruction>
make_graph_entry_point_arm(Module& module, uint32_t graph_id,
                           const std::string& name_string)
{
    const uint32_t name_words =
        static_cast<uint32_t>((name_string.size() + 3) / 4);
    const uint16_t wc = static_cast<uint16_t>(2 + name_words);
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGraphEntryPointARM);
    inst->words()[1] = graph_id;
    // Store string bytes word-aligned
    for (uint32_t i = 0; i < name_string.size(); ++i) {
        const uint32_t word_idx = 2 + i / 4;
        const uint32_t byte_idx = i % 4;
        inst->words()[word_idx] |=
            (static_cast<uint32_t>(
                 static_cast<unsigned char>(name_string[i]))
             << (byte_idx * 8));
    }
    return inst;
}

/**
 * @brief Create OpGraphARM.
 * Layout: [wc, result_type, result_id, graph_type]
 */
std::unique_ptr<Instruction>
make_graph_arm(Module& module, uint32_t result_type_id,
               uint32_t graph_type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGraphARM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = graph_type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpGraphInputARM.
 * Layout: [wc, result_type, result_id, index_id]
 */
std::unique_ptr<Instruction>
make_graph_input_arm(Module& module, uint32_t result_type_id,
                     uint32_t index_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGraphInputARM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpGraphSetOutputARM.
 * Layout: [wc, value_id, index_id]
 */
std::unique_ptr<Instruction>
make_graph_set_output_arm(Module& module, uint32_t value_id,
                          uint32_t index_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGraphSetOutputARM);
    inst->words()[1] = value_id;
    inst->words()[2] = index_id;
    return inst;
}

/**
 * @brief Create OpGraphEndARM.
 * Layout: [wc]
 */
std::unique_ptr<Instruction>
make_graph_end_arm(Module& module)
{
    constexpr uint16_t wc = 1;
    return make_instruction(module, wc, spv::Op::OpGraphEndARM);
}

// ── Extension: QCOM (ImageGather + SampleWeighted) ────────────────

std::unique_ptr<Instruction>
make_image_gather_qcom(Module& module, uint32_t result_type_id,
                       uint32_t sampled_img_id, uint32_t coords_id,
                       uint32_t component_id, uint32_t mode_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageGatherQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = component_id;
    inst->words()[6] = mode_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_sample_weighted_qcom(Module& module, uint32_t result_type_id,
                                uint32_t texture_id, uint32_t coords_id,
                                uint32_t weights_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageSampleWeightedQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = texture_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = weights_id;
    inst->set_type_id(result_type_id);
    return inst;
}

} // namespace spirv_rewriter
