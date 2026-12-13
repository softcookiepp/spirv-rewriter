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
 * @file spirv_rewriter_ext_intel.cpp
 * @brief SPIR-V extension instruction builders (INTEL).
 */

#include "spirv_rewriter/spirv_rewriter_instruction_intel.hpp"
#include "spirv_rewriter/spirv_rewriter_core.hpp"
#include "spirv_rewriter/spirv_rewriter_instruction_intel_families.hpp"

namespace spirv_rewriter {
// ── Extension: INTEL (IntegerFunctions2) ────────────────────────────
// Binary ops: [wc, result_type, result, op1, op2]
// Count ops (leading/trailing zeros): [wc, result_type, result, operand]

/**
 * @brief Helper for 4-operand INTEL integer ops (IAddSat, ISubSat, IAverage, etc.).
 * Layout: [wc, result_type, result, operand1, operand2]
 */
static std::unique_ptr<Instruction>
make_intel_int_binary(Module& module, spv::Op opcode,
                      uint32_t result_type_id, uint32_t operand1_id,
                      uint32_t operand2_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand1_id;
    inst->words()[4] = operand2_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Helper for 3-operand INTEL count ops.
 * Layout: [wc, result_type, result, operand]
 */
static std::unique_ptr<Instruction>
make_intel_int_unary(Module& module, spv::Op opcode,
                     uint32_t result_type_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_u_count_leading_zeros_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id)
{
    auto inst = make_instruction(module, 4, spv::Op::OpUCountLeadingZerosINTEL);
    auto typed = spirv_rewriter::as<UCountZerosInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_operand1(operand_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_u_count_trailing_zeros_inTEL(Module& module, uint32_t result_type_id,
                                  uint32_t operand_id)
{
    auto inst = make_instruction(module, 4, spv::Op::OpUCountTrailingZerosINTEL);
    auto typed = spirv_rewriter::as<UCountZerosInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_operand1(operand_id);
    inst->set_type_id(result_type_id);
    return inst;
}

#define INTEL_INT_BINARY(name, opcode) \
std::unique_ptr<Instruction> \
make_ ## name(Module& module, uint32_t result_type_id, \
              uint32_t operand1_id, uint32_t operand2_id) \
{ \
    return make_intel_int_binary(module, spv::Op::Op ## opcode, \
        result_type_id, operand1_id, operand2_id); \
}

INTEL_INT_BINARY(i_add_sat_inTEL, IAddSatINTEL)
INTEL_INT_BINARY(u_add_sat_inTEL, UAddSatINTEL)
INTEL_INT_BINARY(i_sub_sat_inTEL, ISubSatINTEL)
INTEL_INT_BINARY(u_sub_sat_inTEL, USubSatINTEL)
INTEL_INT_BINARY(i_average_inTEL, IAverageINTEL)
INTEL_INT_BINARY(u_average_inTEL, UAverageINTEL)
INTEL_INT_BINARY(i_average_rounded_inTEL, IAverageRoundedINTEL)
INTEL_INT_BINARY(u_average_rounded_inTEL, UAverageRoundedINTEL)
INTEL_INT_BINARY(abs_i_sub_inTEL, AbsISubINTEL)
INTEL_INT_BINARY(abs_u_sub_inTEL, AbsUSubINTEL)
INTEL_INT_BINARY(i_mul_32x16_inTEL, IMul32x16INTEL)
INTEL_INT_BINARY(u_mul_32x16_inTEL, UMul32x16INTEL)

#undef INTEL_INT_BINARY

// ── Extension: INTEL (BFloat16Conversion) ───────────────────────────

std::unique_ptr<Instruction>
make_convert_f_to_bf16_inTEL(Module& module, uint32_t result_type_id,
                             uint32_t float_value_id)
{
    auto inst = make_instruction(module, 4, spv::Op::OpConvertFToBF16INTEL);
    auto typed = spirv_rewriter::as<BFloatConversionInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_value(float_value_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_bf16_to_f_inTEL(Module& module, uint32_t result_type_id,
                             uint32_t bf16_value_id)
{
    auto inst = make_instruction(module, 4, spv::Op::OpConvertBF16ToFINTEL);
    auto typed = spirv_rewriter::as<BFloatConversionInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_value(bf16_value_id);
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (FunctionPointers) ─────────────────────────────

std::unique_ptr<Instruction>
make_constant_function_pointer_inTEL(Module& module, uint32_t result_type_id,
                                     uint32_t function_id)
{
    auto inst = make_instruction(module, 4, spv::Op::OpConstantFunctionPointerINTEL);
    auto typed = spirv_rewriter::as<ConstantFunctionPointerInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_function_id(function_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_function_pointer_call_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t function_id, uint32_t operand_id)
{
    auto inst = make_instruction(module, 5, spv::Op::OpFunctionPointerCallINTEL);
    auto typed = spirv_rewriter::as<FunctionPointerCallInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_function_id(function_id);
    typed->set_operand(operand_id);
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (MaskedGatherScatter) ──────────────────────────

std::unique_ptr<Instruction>
make_masked_gather_inTEL(Module& module, uint32_t result_type_id,
                         uint32_t ptr_vector_id, uint32_t alignment_id,
                         uint32_t mask_id, uint32_t fill_empty_id)
{
    auto inst = make_instruction(module, 7, spv::Op::OpMaskedGatherINTEL);
    auto typed = spirv_rewriter::as<MaskedGatherInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_ptr_vector_id(ptr_vector_id);
    typed->set_alignment_id(alignment_id);
    typed->set_mask_id(mask_id);
    typed->set_fill_empty_id(fill_empty_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_masked_scatter_inTEL(Module& module, uint32_t input_vector_id,
                          uint32_t ptr_vector_id, uint32_t alignment_id,
                          uint32_t mask_id)
{
    auto inst = make_instruction(module, 5, spv::Op::OpMaskedScatterINTEL);
    auto typed = spirv_rewriter::as<MaskedScatterInstruction>(inst);
    typed->set_result_type(input_vector_id);
    typed->set_ptr_vector_id(ptr_vector_id);
    typed->set_alignment_id(alignment_id);
    typed->set_mask_id(mask_id);
    return inst;
}

// ── Extension: INTEL (VariableLengthArray) ──────────────────────────

std::unique_ptr<Instruction>
make_variable_length_array_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t length_id)
{
    auto inst = make_instruction(module, 4, spv::Op::OpVariableLengthArrayINTEL);
    auto typed = spirv_rewriter::as<VariableLengthArrayInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_length_id(length_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_save_memory_inTEL(Module& module, uint32_t ptr_id)
{
    auto inst = make_instruction(module, 2, spv::Op::OpSaveMemoryINTEL);
    auto typed = spirv_rewriter::as<SaveMemoryInstruction>(inst);
    typed->set_ptr_id(ptr_id);
    return inst;
}

std::unique_ptr<Instruction>
make_restore_memory_inTEL(Module& module)
{
    constexpr uint16_t wc = 1;
    return make_instruction(module, wc, spv::Op::OpRestoreMemoryINTEL);
}

// ── Extension: INTEL (SubgroupShuffle) ──────────────────────────────

std::unique_ptr<Instruction>
make_subgroup_shuffle_inTEL(Module& module, uint32_t result_type_id,
                            uint32_t data_id, uint32_t invocation_id)
{
    auto inst = make_instruction(module, 5, spv::Op::OpSubgroupShuffleINTEL);
    auto typed = spirv_rewriter::as<SubgroupSwapInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_current_id(data_id);
    typed->set_next_id(invocation_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_shuffle_down_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t current_id, uint32_t next_id,
                                 uint32_t delta_id)
{
    auto inst = make_instruction(module, 6, spv::Op::OpSubgroupShuffleDownINTEL);
    auto typed = spirv_rewriter::as<SubgroupSwapInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_current_id(current_id);
    typed->set_next_id(next_id);
    typed->set_delta_id(delta_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_shuffle_up_inTEL(Module& module, uint32_t result_type_id,
                               uint32_t previous_id, uint32_t current_id,
                               uint32_t delta_id)
{
    auto inst = make_instruction(module, 6, spv::Op::OpSubgroupShuffleUpINTEL);
    auto typed = spirv_rewriter::as<SubgroupSwapInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_previous_id(previous_id);
    typed->set_current_id(current_id);
    typed->set_delta_id(delta_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_shuffle_xor_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t data_id, uint32_t value_id)
{
    auto inst = make_instruction(module, 5, spv::Op::OpSubgroupShuffleXorINTEL);
    auto typed = spirv_rewriter::as<SubgroupSwapInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_current_id(data_id);
    typed->set_next_id(value_id);
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (SubgroupBuffer/ImageBlockIO) ──────────────────

std::unique_ptr<Instruction>
make_subgroup_block_read_inTEL(Module& module, uint32_t result_type_id,
                               uint32_t ptr_id)
{
    auto inst = make_instruction(module, 4, spv::Op::OpSubgroupBlockReadINTEL);
    auto typed = spirv_rewriter::as<SubgroupBlockInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_ptr_id(ptr_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_block_write_inTEL(Module& module, uint32_t ptr_id,
                                uint32_t data_id)
{
    // SubgroupBlockInstruction setters access words[2]-[8], so resize to 9
    auto inst = make_instruction(module, 3, spv::Op::OpSubgroupBlockWriteINTEL);
    inst->resize(9);
    auto typed = spirv_rewriter::as<SubgroupBlockInstruction>(inst);
    typed->set_ptr_id(ptr_id);
    typed->set_data_id(data_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_image_block_read_inTEL(Module& module, uint32_t result_type_id,
                                     uint32_t image_id,
                                     uint32_t coordinate_id)
{
    // SubgroupBlockInstruction setters access words[2]-[8], so resize to 9
    auto inst = make_instruction(module, 5, spv::Op::OpSubgroupImageBlockReadINTEL);
    inst->resize(9);
    auto typed = spirv_rewriter::as<SubgroupBlockInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_image_id(image_id);
    typed->set_coordinate_id(coordinate_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_image_block_write_inTEL(Module& module, uint32_t image_id,
                                      uint32_t coordinate_id,
                                      uint32_t data_id)
{
    // SubgroupBlockInstruction setters access words[2]-[8], so resize to 9
    auto inst = make_instruction(module, 4, spv::Op::OpSubgroupImageBlockWriteINTEL);
    inst->resize(9);
    auto typed = spirv_rewriter::as<SubgroupBlockInstruction>(inst);
    typed->set_image_id(image_id);
    typed->set_coordinate_id(coordinate_id);
    typed->set_data_id(data_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_image_media_block_read_inTEL(Module& module, uint32_t result_type_id,
                                           uint32_t image_id,
                                           uint32_t coordinate_id,
                                           uint32_t width_id,
                                           uint32_t height_id)
{
    auto inst = make_instruction(module, 7, spv::Op::OpSubgroupImageMediaBlockReadINTEL);
    auto typed = spirv_rewriter::as<SubgroupBlockInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_image_id(image_id);
    typed->set_coordinate_id(coordinate_id);
    typed->set_width_id(width_id);
    typed->set_height_id(height_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_image_media_block_write_inTEL(Module& module,
                                            uint32_t image_id,
                                            uint32_t coordinate_id,
                                            uint32_t width_id,
                                            uint32_t height_id,
                                            uint32_t data_id)
{
    // SubgroupBlockInstruction setters access words[2]-[8], so we resize
    // after make_instruction (which creates 6 words) to 9 before calling setters.
    auto inst = make_instruction(module, 6, spv::Op::OpSubgroupImageMediaBlockWriteINTEL);
    inst->resize(9);
    auto typed = spirv_rewriter::as<SubgroupBlockInstruction>(inst);
    typed->set_image_id(image_id);
    typed->set_coordinate_id(coordinate_id);
    typed->set_width_id(width_id);
    typed->set_height_id(height_id);
    typed->set_data_id(data_id);
    return inst;
}

// ── Extension: INTEL (SubgroupBitcastShuffle + BlockPrefetch) ───────

std::unique_ptr<Instruction>
make_subgroup_bitcast_shuffle_inTEL(Module& module, uint32_t result_type_id,
                                    uint32_t operand_id)
{
    auto inst = make_instruction(module, 4, spv::Op::OpSubgroupBitcastShuffleINTEL);
    auto typed = spirv_rewriter::as<SubgroupSwapInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_current_id(operand_id);
    inst->set_type_id(result_type_id);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_block_prefetch_inTEL(Module& module, uint32_t ptr_id,
                                   uint32_t num_bytes_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupBlockPrefetchINTEL);
    inst->words()[1] = ptr_id;
    inst->words()[2] = num_bytes_id;
    return inst;
}

// ── Extension: INTEL (BindlessImages) ───────────────────────────────

std::unique_ptr<Instruction>
make_convert_handle_to_image_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertHandleToImageINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_handle_to_sampler_inTEL(Module& module, uint32_t result_type_id,
                                     uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertHandleToSamplerINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_handle_to_sampled_image_inTEL(Module& module, uint32_t result_type_id,
                                           uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertHandleToSampledImageINTEL);
    auto typed = spirv_rewriter::as<ConvertHandleInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_handle_id(operand_id);
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (FloatConversions) ─────────────────────────────

std::unique_ptr<Instruction>
make_clamp_convert_f_to_s_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpClampConvertFToSINTEL);
    auto typed = spirv_rewriter::as<ClampInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_convert_id(value_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_round_f_to_tf32_inTEL(Module& module, uint32_t result_type_id,
                           uint32_t float_value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpRoundFToTF32INTEL);
    auto typed = spirv_rewriter::as<SimpleInstruction>(inst);
    typed->set_value_id(float_value_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_stochastic_round_f_to_f_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t value_id, uint32_t seed_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpStochasticRoundFToFINTEL);
    auto typed = spirv_rewriter::as<SimpleInstruction>(inst);
    typed->set_value_id(value_id);
    typed->set_seed_id(seed_id);
    typed->set_next_seed_id(seed_id);  // Next seed = seed for simplicity
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_clamp_stochastic_round_f_to_s_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t value_id,
                                         uint32_t seed_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpClampStochasticRoundFToSINTEL);
    auto typed = spirv_rewriter::as<ClampInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_convert_id(value_id);
    typed->set_seed_id(seed_id);
    typed->set_next_seed_id(seed_id);
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (PredicatedIO) ─────────────────────────────────

std::unique_ptr<Instruction>
make_predicated_store_inTEL(Module& module, uint32_t ptr_id,
                            uint32_t object_id, uint32_t predicate_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpPredicatedStoreINTEL);
    auto typed = spirv_rewriter::as<PredicatedInstruction>(inst);
    typed->set_store_ptr_id(ptr_id);
    typed->set_object_id(object_id);
    typed->set_predicate_id(predicate_id);
    return inst;
}

std::unique_ptr<Instruction>
make_predicated_load_inTEL(Module& module, uint32_t result_type_id,
                           uint32_t ptr_id, uint32_t predicate_id,
                           uint32_t default_value_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpPredicatedLoadINTEL);
    auto typed = spirv_rewriter::as<PredicatedInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_ptr_id(ptr_id);
    typed->set_predicate_id(predicate_id);
    typed->set_default_value_id(default_value_id);
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (AsmCall) ──────────────────────────────────────

std::unique_ptr<Instruction>
make_asm_call_inTEL(Module& module, uint32_t result_type_id,
                    uint32_t asm_id, uint32_t argument_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAsmCallINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = asm_id;
    inst->words()[4] = argument_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (VariableLengthArray variants) ─────────────────

std::unique_ptr<Instruction>
make_untyped_variable_length_array_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t element_type_id,
                                         uint32_t length_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpUntypedVariableLengthArrayINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = element_type_id;
    inst->words()[4] = length_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (FunctionVariants) ─────────────────────────────

std::unique_ptr<Instruction>
make_spec_constant_target_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t target_id, uint32_t features_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSpecConstantTargetINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = target_id;
    inst->words()[4] = features_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_spec_constant_capabilities_inTEL(Module& module, uint32_t result_type_id,
                                      uint32_t capabilities_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSpecConstantCapabilitiesINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = capabilities_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (Subgroup2DBlockIO) ───────────────────────────
// All 2D block ops share a similar layout: element_size, block_w, block_h,
// block_count, src_base_ptr, mem_w, mem_h, mem_pitch, coord, dst_ptr

/**
 * @brief Helper for 10-operand INTEL 2D block read/transform ops.
 * Layout: [wc, elem_size, block_w, block_h, block_count, src_base_ptr,
 *          mem_w, mem_h, mem_pitch, coord, dst_ptr]
 */
static std::unique_ptr<Instruction>
make_intel_2d_block_read(Module& module, spv::Op opcode,
                         uint32_t elem_size_id, uint32_t block_w_id,
                         uint32_t block_h_id, uint32_t block_count_id,
                         uint32_t src_base_id, uint32_t mem_w_id,
                         uint32_t mem_h_id, uint32_t mem_pitch_id,
                         uint32_t coord_id, uint32_t dst_id)
{
    constexpr uint16_t wc = 11;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = elem_size_id;
    inst->words()[2] = block_w_id;
    inst->words()[3] = block_h_id;
    inst->words()[4] = block_count_id;
    inst->words()[5] = src_base_id;
    inst->words()[6] = mem_w_id;
    inst->words()[7] = mem_h_id;
    inst->words()[8] = mem_pitch_id;
    inst->words()[9] = coord_id;
    inst->words()[10] = dst_id;
    return inst;
}

/**
 * @brief Helper for 9-operand INTEL 2D block prefetch ops.
 * Layout: [wc, elem_size, block_w, block_h, block_count, src_base_ptr,
 *          mem_w, mem_h, mem_pitch, coord]
 */
static std::unique_ptr<Instruction>
make_intel_2d_block_prefetch(Module& module, spv::Op opcode,
                             uint32_t elem_size_id, uint32_t block_w_id,
                             uint32_t block_h_id, uint32_t block_count_id,
                             uint32_t src_base_id, uint32_t mem_w_id,
                             uint32_t mem_h_id, uint32_t mem_pitch_id,
                             uint32_t coord_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = elem_size_id;
    inst->words()[2] = block_w_id;
    inst->words()[3] = block_h_id;
    inst->words()[4] = block_count_id;
    inst->words()[5] = src_base_id;
    inst->words()[6] = mem_w_id;
    inst->words()[7] = mem_h_id;
    inst->words()[8] = mem_pitch_id;
    inst->words()[9] = coord_id;
    return inst;
}

/**
 * @brief Helper for 10-operand INTEL 2D block store ops.
 * Layout: [wc, elem_size, block_w, block_h, block_count, src_ptr,
 *          dst_base_ptr, mem_w, mem_h, mem_pitch, coord]
 */
static std::unique_ptr<Instruction>
make_intel_2d_block_store(Module& module, spv::Op opcode,
                          uint32_t elem_size_id, uint32_t block_w_id,
                          uint32_t block_h_id, uint32_t block_count_id,
                          uint32_t src_id, uint32_t dst_base_id,
                          uint32_t mem_w_id, uint32_t mem_h_id,
                          uint32_t mem_pitch_id, uint32_t coord_id)
{
    constexpr uint16_t wc = 11;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = elem_size_id;
    inst->words()[2] = block_w_id;
    inst->words()[3] = block_h_id;
    inst->words()[4] = block_count_id;
    inst->words()[5] = src_id;
    inst->words()[6] = dst_base_id;
    inst->words()[7] = mem_w_id;
    inst->words()[8] = mem_h_id;
    inst->words()[9] = mem_pitch_id;
    inst->words()[10] = coord_id;
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_2d_block_load_inTEL(Module& module, uint32_t elem_size_id,
                                  uint32_t block_w_id, uint32_t block_h_id,
                                  uint32_t block_count_id,
                                  uint32_t src_base_id, uint32_t mem_w_id,
                                  uint32_t mem_h_id, uint32_t mem_pitch_id,
                                  uint32_t coord_id, uint32_t dst_id)
{
    return make_intel_2d_block_read(module, spv::Op::OpSubgroup2DBlockLoadINTEL,
        elem_size_id, block_w_id, block_h_id, block_count_id,
        src_base_id, mem_w_id, mem_h_id, mem_pitch_id, coord_id, dst_id);
}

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
                                            uint32_t dst_id)
{
    return make_intel_2d_block_read(module,
        spv::Op::OpSubgroup2DBlockLoadTransformINTEL,
        elem_size_id, block_w_id, block_h_id, block_count_id,
        src_base_id, mem_w_id, mem_h_id, mem_pitch_id, coord_id, dst_id);
}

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
                                            uint32_t dst_id)
{
    return make_intel_2d_block_read(module,
        spv::Op::OpSubgroup2DBlockLoadTransposeINTEL,
        elem_size_id, block_w_id, block_h_id, block_count_id,
        src_base_id, mem_w_id, mem_h_id, mem_pitch_id, coord_id, dst_id);
}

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
                                      uint32_t coord_id)
{
    return make_intel_2d_block_prefetch(
        module, spv::Op::OpSubgroup2DBlockPrefetchINTEL,
        elem_size_id, block_w_id, block_h_id, block_count_id,
        src_base_id, mem_w_id, mem_h_id, mem_pitch_id, coord_id);
}

std::unique_ptr<Instruction>
make_subgroup_2d_block_store_inTEL(Module& module, uint32_t elem_size_id,
                                   uint32_t block_w_id, uint32_t block_h_id,
                                   uint32_t block_count_id,
                                   uint32_t src_id, uint32_t dst_base_id,
                                   uint32_t mem_w_id, uint32_t mem_h_id,
                                   uint32_t mem_pitch_id, uint32_t coord_id)
{
    return make_intel_2d_block_store(
        module, spv::Op::OpSubgroup2DBlockStoreINTEL,
        elem_size_id, block_w_id, block_h_id, block_count_id,
        src_id, dst_base_id, mem_w_id, mem_h_id, mem_pitch_id, coord_id);
}

// ── Extension: INTEL (SubgroupMatrixMultiplyAccumulate) ────────────

std::unique_ptr<Instruction>
make_subgroup_matrix_multiply_accumulate_inTEL(Module& module,
                                               uint32_t k_dim_id,
                                               uint32_t matrix_a_id,
                                               uint32_t matrix_b_id,
                                               uint32_t matrix_c_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupMatrixMultiplyAccumulateINTEL);
    inst->words()[1] = k_dim_id;
    inst->words()[2] = matrix_a_id;
    inst->words()[3] = matrix_b_id;
    inst->words()[4] = matrix_c_id;
    return inst;
}

// ── Extension: INTEL (SubgroupAvcMotionEstimation) ─────────────────
// Most AVC ops share layout: [wc, result_type, result, payload] or
// [wc, result_type, result, param1, param2]

/**
 * @brief Helper for 3-operand AVC motion estimation ops.
 * Layout: [wc, result_type, result, payload_id]
 */
static std::unique_ptr<Instruction>
make_intel_avc_mce_3operand(Module& module, spv::Op opcode,
                            uint32_t result_type_id, uint32_t payload_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = payload_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Helper for 4-operand AVC motion estimation ops.
 * Layout: [wc, result_type, result, param1_id, param2_id]
 */
static std::unique_ptr<Instruction>
make_intel_avc_mce_4operand(Module& module, spv::Op opcode,
                            uint32_t result_type_id,
                            uint32_t param1_id, uint32_t param2_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = param1_id;
    inst->words()[4] = param2_id;
    inst->set_type_id(result_type_id);
    return inst;
}

#define INTEL_AVC_MCE_3(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, \
            uint32_t payload_id) \
{ \
    return make_intel_avc_mce_3operand(module, spv::Op::Op##opcode, \
        result_type_id, payload_id); \
}

#define INTEL_AVC_MCE_4(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, \
            uint32_t param1_id, uint32_t param2_id) \
{ \
    return make_intel_avc_mce_4operand(module, spv::Op::Op##opcode, \
        result_type_id, param1_id, param2_id); \
}

// MCE payload/result conversion
INTEL_AVC_MCE_3(avc_mce_convert_to_ime_payload_inTEL,
                SubgroupAvcMceConvertToImePayloadINTEL)
INTEL_AVC_MCE_3(avc_mce_convert_to_ime_result_inTEL,
                SubgroupAvcMceConvertToImeResultINTEL)
INTEL_AVC_MCE_3(avc_mce_convert_to_ref_payload_inTEL,
                SubgroupAvcMceConvertToRefPayloadINTEL)
INTEL_AVC_MCE_3(avc_mce_convert_to_ref_result_inTEL,
                SubgroupAvcMceConvertToRefResultINTEL)
INTEL_AVC_MCE_3(avc_mce_convert_to_sic_payload_inTEL,
                SubgroupAvcMceConvertToSicPayloadINTEL)
INTEL_AVC_MCE_3(avc_mce_convert_to_sic_result_inTEL,
                SubgroupAvcMceConvertToSicResultINTEL)
INTEL_AVC_MCE_3(avc_mce_get_motion_vectors_inTEL,
                SubgroupAvcMceGetMotionVectorsINTEL)
INTEL_AVC_MCE_3(avc_mce_get_inter_distortions_inTEL,
                SubgroupAvcMceGetInterDistortionsINTEL)
INTEL_AVC_MCE_3(avc_mce_get_best_inter_distortions_inTEL,
                SubgroupAvcMceGetBestInterDistortionsINTEL)
INTEL_AVC_MCE_3(avc_mce_get_inter_major_shape_inTEL,
                SubgroupAvcMceGetInterMajorShapeINTEL)
INTEL_AVC_MCE_3(avc_mce_get_inter_minor_shape_inTEL,
                SubgroupAvcMceGetInterMinorShapeINTEL)
INTEL_AVC_MCE_3(avc_mce_get_inter_directions_inTEL,
                SubgroupAvcMceGetInterDirectionsINTEL)
INTEL_AVC_MCE_3(avc_mce_get_inter_motion_vector_count_inTEL,
                SubgroupAvcMceGetInterMotionVectorCountINTEL)
INTEL_AVC_MCE_3(avc_mce_get_inter_reference_ids_inTEL,
                SubgroupAvcMceGetInterReferenceIdsINTEL)

// IMCE payload/result conversion
INTEL_AVC_MCE_3(avc_ime_convert_to_mce_payload_inTEL,
                SubgroupAvcImeConvertToMcePayloadINTEL)
INTEL_AVC_MCE_3(avc_ime_convert_to_mce_result_inTEL,
                SubgroupAvcImeConvertToMceResultINTEL)

// IME payload/result conversion
INTEL_AVC_MCE_3(avc_sic_convert_to_mce_payload_inTEL,
                SubgroupAvcSicConvertToMcePayloadINTEL)
INTEL_AVC_MCE_3(avc_sic_convert_to_mce_result_inTEL,
                SubgroupAvcSicConvertToMceResultINTEL)

// IME stream operations
INTEL_AVC_MCE_3(avc_ime_get_single_reference_streamin_inTEL,
                SubgroupAvcImeGetSingleReferenceStreaminINTEL)
INTEL_AVC_MCE_3(avc_ime_get_dual_reference_streamin_inTEL,
                SubgroupAvcImeGetDualReferenceStreaminINTEL)
INTEL_AVC_MCE_3(avc_ime_strip_single_reference_streamout_inTEL,
                SubgroupAvcImeStripSingleReferenceStreamoutINTEL)
INTEL_AVC_MCE_3(avc_ime_strip_dual_reference_streamout_inTEL,
                SubgroupAvcImeStripDualReferenceStreamoutINTEL)
INTEL_AVC_MCE_3(avc_ime_get_truncated_search_indication_inTEL,
                SubgroupAvcImeGetTruncatedSearchIndicationINTEL)
INTEL_AVC_MCE_3(avc_ime_get_unidirectional_early_search_termination_inTEL,
                SubgroupAvcImeGetUnidirectionalEarlySearchTerminationINTEL)
INTEL_AVC_MCE_3(avc_ime_get_weighting_pattern_minimum_motion_vector_inTEL,
                SubgroupAvcImeGetWeightingPatternMinimumMotionVectorINTEL)
INTEL_AVC_MCE_3(avc_ime_get_weighting_pattern_minimum_distortion_inTEL,
                SubgroupAvcImeGetWeightingPatternMinimumDistortionINTEL)

// REF conversion
INTEL_AVC_MCE_3(avc_ref_convert_to_mce_payload_inTEL,
                SubgroupAvcRefConvertToMcePayloadINTEL)
INTEL_AVC_MCE_3(avc_ref_convert_to_mce_result_inTEL,
                SubgroupAvcRefConvertToMceResultINTEL)

// SIC operations
INTEL_AVC_MCE_3(avc_sic_initialize_inTEL, SubgroupAvcSicInitializeINTEL)
INTEL_AVC_MCE_3(avc_sic_set_bilinear_filter_enable_inTEL,
                SubgroupAvcSicSetBilinearFilterEnableINTEL)
INTEL_AVC_MCE_3(avc_sic_get_ipe_luma_shape_inTEL,
                SubgroupAvcSicGetIpeLumaShapeINTEL)
INTEL_AVC_MCE_3(avc_sic_get_best_ipe_luma_distortion_inTEL,
                SubgroupAvcSicGetBestIpeLumaDistortionINTEL)
INTEL_AVC_MCE_3(avc_sic_get_best_ipe_chroma_distortion_inTEL,
                SubgroupAvcSicGetBestIpeChromaDistortionINTEL)
INTEL_AVC_MCE_3(avc_sic_get_packed_ipe_luma_modes_inTEL,
                SubgroupAvcSicGetPackedIpeLumaModesINTEL)
INTEL_AVC_MCE_3(avc_sic_get_ipe_chroma_mode_inTEL,
                SubgroupAvcSicGetIpeChromaModeINTEL)
INTEL_AVC_MCE_3(avc_sic_get_packed_skc_luma_count_threshold_inTEL,
                SubgroupAvcSicGetPackedSkcLumaCountThresholdINTEL)
INTEL_AVC_MCE_3(avc_sic_get_packed_skc_luma_sum_threshold_inTEL,
                SubgroupAvcSicGetPackedSkcLumaSumThresholdINTEL)
INTEL_AVC_MCE_3(avc_sic_get_inter_raw_sads_inTEL,
                SubgroupAvcSicGetInterRawSadsINTEL)

// MCE penalty ops (4 operands)
INTEL_AVC_MCE_4(avc_mce_get_default_inter_base_multi_reference_penalty_inTEL,
                SubgroupAvcMceGetDefaultInterBaseMultiReferencePenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_set_inter_base_multi_reference_penalty_inTEL,
                SubgroupAvcMceSetInterBaseMultiReferencePenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_get_default_inter_shape_penalty_inTEL,
                SubgroupAvcMceGetDefaultInterShapePenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_set_inter_shape_penalty_inTEL,
                SubgroupAvcMceSetInterShapePenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_get_default_inter_direction_penalty_inTEL,
                SubgroupAvcMceGetDefaultInterDirectionPenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_set_inter_direction_penalty_inTEL,
                SubgroupAvcMceSetInterDirectionPenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_get_default_intra_luma_shape_penalty_inTEL,
                SubgroupAvcMceGetDefaultIntraLumaShapePenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_get_default_inter_motion_vector_cost_table_inTEL,
                SubgroupAvcMceGetDefaultInterMotionVectorCostTableINTEL)
INTEL_AVC_MCE_4(avc_mce_get_default_intra_luma_mode_penalty_inTEL,
                SubgroupAvcMceGetDefaultIntraLumaModePenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_set_source_interlaced_field_polarity_inTEL,
                SubgroupAvcMceSetSourceInterlacedFieldPolarityINTEL)
INTEL_AVC_MCE_4(avc_mce_set_single_reference_interlaced_field_polarity_inTEL,
                SubgroupAvcMceSetSingleReferenceInterlacedFieldPolarityINTEL)

// IME ops (4 operands)
INTEL_AVC_MCE_4(ime_ref_window_size_inTEL,
                SubgroupAvcImeRefWindowSizeINTEL)
INTEL_AVC_MCE_4(ime_set_max_motion_vector_count_inTEL,
                SubgroupAvcImeSetMaxMotionVectorCountINTEL)
INTEL_AVC_MCE_4(ime_set_early_search_termination_threshold_inTEL,
                SubgroupAvcImeSetEarlySearchTerminationThresholdINTEL)
INTEL_AVC_MCE_4(ime_set_weighted_sad_inTEL,
                SubgroupAvcImeSetWeightedSadINTEL)
INTEL_AVC_MCE_4(ime_get_streamout_single_reference_major_shape_motion_vectors_inTEL,
                SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeMotionVectorsINTEL)
INTEL_AVC_MCE_4(ime_get_streamout_single_reference_major_shape_distortions_inTEL,
                SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeDistortionsINTEL)
INTEL_AVC_MCE_4(ime_get_streamout_single_reference_major_shape_reference_ids_inTEL,
                SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeReferenceIdsINTEL)
INTEL_AVC_MCE_4(ime_get_border_reached_inTEL,
                SubgroupAvcImeGetBorderReachedINTEL)

// SIC ops (4 operands)
INTEL_AVC_MCE_4(sic_get_motion_vector_mask_inTEL,
                SubgroupAvcSicGetMotionVectorMaskINTEL)
INTEL_AVC_MCE_4(sic_set_intra_luma_shape_penalty_inTEL,
                SubgroupAvcSicSetIntraLumaShapePenaltyINTEL)
INTEL_AVC_MCE_4(sic_set_intra_chroma_mode_cost_function_inTEL,
                SubgroupAvcSicSetIntraChromaModeCostFunctionINTEL)
INTEL_AVC_MCE_4(sic_set_skc_forward_transform_enable_inTEL,
                SubgroupAvcSicSetSkcForwardTransformEnableINTEL)
INTEL_AVC_MCE_4(sic_set_block_based_raw_skip_sad_inTEL,
                SubgroupAvcSicSetBlockBasedRawSkipSadINTEL)
INTEL_AVC_MCE_4(sic_evaluate_ipe_inTEL,
                SubgroupAvcSicEvaluateIpeINTEL)

#undef INTEL_AVC_MCE_3
#undef INTEL_AVC_MCE_4

// ── Extension: INTEL (ConditionalSpecConstants) ─────────────────────

std::unique_ptr<Instruction>
make_conditional_extension_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t extension_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConditionalExtensionINTEL);
    auto typed = spirv_rewriter::as<ConditionalInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_extension_id(extension_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_conditional_entry_point_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t entry_point_id, uint32_t name_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConditionalEntryPointINTEL);
    auto typed = spirv_rewriter::as<ConditionalInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_entry_point_id(entry_point_id);
    typed->set_name_id(name_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_conditional_capability_inTEL(Module& module, uint32_t result_type_id,
                                  uint32_t capability_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConditionalCapabilityINTEL);
    auto typed = spirv_rewriter::as<ConditionalInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_capability_id(capability_id);
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_conditional_copy_object_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t condition_id,
                                   uint32_t true_value_id,
                                   uint32_t false_value_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConditionalCopyObjectINTEL);
    auto typed = spirv_rewriter::as<ConditionalInstruction>(inst);
    typed->set_result_type(result_type_id);
    typed->set_condition_id(condition_id);
    typed->set_true_value_id(true_value_id);
    typed->set_false_value_id(false_value_id);
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (VME Image) ───────────────────────────────────

std::unique_ptr<Instruction>
make_vme_image_inTEL(Module& module, uint32_t result_type_id,
                     uint32_t image_type_id, uint32_t sampler_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpVmeImageINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = image_type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (AvcMotionEstimation continued) ──────────────

/**
 * @brief Helper for 3-operand payload setter ops.
 * Layout: [wc, result_type, result, param, payload_id]
 */
static std::unique_ptr<Instruction>
make_intel_avc_3param_payload(Module& module, spv::Op opcode,
                              uint32_t result_type_id, uint32_t param_id,
                              uint32_t payload_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = param_id;
    inst->words()[4] = payload_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Helper for 5-operand payload ops: [wc, result_type, result, id1, id2, payload_id]
 */
static std::unique_ptr<Instruction>
make_intel_avc_5payload(Module& module, spv::Op opcode,
                        uint32_t result_type_id, uint32_t id1_id,
                        uint32_t id2_id, uint32_t payload_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = id1_id;
    inst->words()[4] = id2_id;
    inst->words()[5] = payload_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Helper for 6-operand payload ops: [wc, result_type, result, id1..id3, payload_id]
 */
static std::unique_ptr<Instruction>
make_intel_avc_6payload(Module& module, spv::Op opcode,
                        uint32_t result_type_id, uint32_t id1_id,
                        uint32_t id2_id, uint32_t id3_id,
                        uint32_t payload_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = id1_id;
    inst->words()[4] = id2_id;
    inst->words()[5] = id3_id;
    inst->words()[6] = payload_id;
    inst->set_type_id(result_type_id);
    return inst;
}

#define INTEL_AVCF_3P(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, \
            uint32_t param_id, uint32_t payload_id) \
{ \
    return make_intel_avc_3param_payload(module, spv::Op::Op##opcode, \
        result_type_id, param_id, payload_id); \
}

#define INTEL_AVCF_5(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, \
            uint32_t id1_id, uint32_t id2_id, uint32_t payload_id) \
{ \
    return make_intel_avc_5payload(module, spv::Op::Op##opcode, \
        result_type_id, id1_id, id2_id, payload_id); \
}

#define INTEL_AVCF_6(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, \
            uint32_t id1_id, uint32_t id2_id, uint32_t id3_id, \
            uint32_t payload_id) \
{ \
    return make_intel_avc_6payload(module, spv::Op::Op##opcode, \
        result_type_id, id1_id, id2_id, id3_id, payload_id); \
}

// 3-param payload setters
INTEL_AVCF_3P(avc_mce_set_ac_only_haar_inTEL,
              SubgroupAvcMceSetAcOnlyHaarINTEL)
INTEL_AVCF_3P(avc_ime_set_unidirectional_mix_disable_inTEL,
              SubgroupAvcImeSetUnidirectionalMixDisableINTEL)
INTEL_AVCF_3P(avc_ref_set_bidirectional_mix_disable_inTEL,
              SubgroupAvcRefSetBidirectionalMixDisableINTEL)
INTEL_AVCF_3P(avc_ref_set_bilinear_filter_enable_inTEL,
              SubgroupAvcRefSetBilinearFilterEnableINTEL)

// 5-operand payload ops
INTEL_AVCF_5(avc_mce_set_dual_reference_interlaced_field_polarities_inTEL,
             SubgroupAvcMceSetDualReferenceInterlacedFieldPolaritiesINTEL)
INTEL_AVCF_5(avc_mce_get_inter_reference_interlaced_field_polarities_inTEL,
             SubgroupAvcMceGetInterReferenceInterlacedFieldPolaritiesINTEL)
INTEL_AVCF_5(avc_ime_initialize_inTEL,
             SubgroupAvcImeInitializeINTEL)
INTEL_AVCF_5(avc_ime_set_single_reference_inTEL,
             SubgroupAvcImeSetSingleReferenceINTEL)
INTEL_AVCF_5(avc_ime_evaluate_with_single_reference_inTEL,
             SubgroupAvcImeEvaluateWithSingleReferenceINTEL)
INTEL_AVCF_5(avc_ime_evaluate_with_single_reference_streamout_inTEL,
             SubgroupAvcImeEvaluateWithSingleReferenceStreamoutINTEL)
INTEL_AVCF_5(avc_ime_get_streamout_dual_reference_major_shape_motion_vectors_inTEL,
             SubgroupAvcImeGetStreamoutDualReferenceMajorShapeMotionVectorsINTEL)
INTEL_AVCF_5(avc_ime_get_streamout_dual_reference_major_shape_distortions_inTEL,
             SubgroupAvcImeGetStreamoutDualReferenceMajorShapeDistortionsINTEL)
INTEL_AVCF_5(avc_ime_get_streamout_dual_reference_major_shape_reference_ids_inTEL,
             SubgroupAvcImeGetStreamoutDualReferenceMajorShapeReferenceIdsINTEL)
INTEL_AVCF_5(avc_ref_evaluate_with_single_reference_inTEL,
             SubgroupAvcRefEvaluateWithSingleReferenceINTEL)
INTEL_AVCF_5(avc_ref_evaluate_with_multi_reference_inTEL,
             SubgroupAvcRefEvaluateWithMultiReferenceINTEL)
INTEL_AVCF_5(avc_sic_evaluate_with_single_reference_inTEL,
             SubgroupAvcSicEvaluateWithSingleReferenceINTEL)
INTEL_AVCF_5(avc_sic_evaluate_with_multi_reference_inTEL,
             SubgroupAvcSicEvaluateWithMultiReferenceINTEL)

// 6-operand payload ops
INTEL_AVCF_6(avc_mce_set_motion_vector_cost_function_inTEL,
             SubgroupAvcMceSetMotionVectorCostFunctionINTEL)
INTEL_AVCF_6(avc_ime_set_dual_reference_inTEL,
             SubgroupAvcImeSetDualReferenceINTEL)
INTEL_AVCF_6(avc_ime_adjust_ref_offset_inTEL,
             SubgroupAvcImeAdjustRefOffsetINTEL)
INTEL_AVCF_6(avc_ime_evaluate_with_dual_reference_inTEL,
             SubgroupAvcImeEvaluateWithDualReferenceINTEL)
INTEL_AVCF_6(avc_ime_evaluate_with_single_reference_streamin_inTEL,
             SubgroupAvcImeEvaluateWithSingleReferenceStreaminINTEL)
INTEL_AVCF_6(avc_ime_evaluate_with_dual_reference_streamout_inTEL,
             SubgroupAvcImeEvaluateWithDualReferenceStreamoutINTEL)
INTEL_AVCF_6(avc_ime_evaluate_with_single_reference_streaminout_inTEL,
             SubgroupAvcImeEvaluateWithSingleReferenceStreaminoutINTEL)
INTEL_AVCF_6(avc_ref_evaluate_with_dual_reference_inTEL,
             SubgroupAvcRefEvaluateWithDualReferenceINTEL)
INTEL_AVCF_6(avc_ref_evaluate_with_multi_reference_interlaced_inTEL,
             SubgroupAvcRefEvaluateWithMultiReferenceInterlacedINTEL)
INTEL_AVCF_6(avc_sic_set_intra_luma_mode_cost_function_inTEL,
             SubgroupAvcSicSetIntraLumaModeCostFunctionINTEL)
INTEL_AVCF_6(avc_sic_evaluate_with_dual_reference_inTEL,
             SubgroupAvcSicEvaluateWithDualReferenceINTEL)
INTEL_AVCF_6(avc_sic_evaluate_with_multi_reference_interlaced_inTEL,
             SubgroupAvcSicEvaluateWithMultiReferenceInterlacedINTEL)

#undef INTEL_AVCF_3P
#undef INTEL_AVCF_5
#undef INTEL_AVCF_6

// ── Extension: INTEL (Asm + Bitwise + Architecture) ──────────────

std::unique_ptr<Instruction>
make_asm_target_inTEL(Module& module, uint32_t result_type_id,
                      uint32_t target_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAsmTargetINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = target_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_asm_inTEL(Module& module, uint32_t result_type_id,
               uint32_t asm_type_id, uint32_t target_id,
               uint32_t instructions_id, uint32_t constraints_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAsmINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = asm_type_id;
    inst->words()[3] = target_id;
    inst->words()[4] = instructions_id;
    inst->words()[5] = constraints_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_bitwise_function_inTEL(Module& module, uint32_t result_type_id,
                            uint32_t a_id, uint32_t b_id,
                            uint32_t c_id, uint32_t lut_index_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpBitwiseFunctionINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = a_id;
    inst->words()[3] = b_id;
    inst->words()[4] = c_id;
    inst->words()[5] = lut_index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_spec_constant_architecture_inTEL(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t category_id,
                                      uint32_t family_id,
                                      uint32_t opcode_id,
                                      uint32_t architecture_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSpecConstantArchitectureINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = category_id;
    inst->words()[3] = family_id;
    inst->words()[4] = opcode_id;
    inst->words()[5] = architecture_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (Penalty Cost Tables) ──────────────────────

std::unique_ptr<Instruction>
make_avc_mce_get_default_high_penalty_cost_table_inTEL(Module& module,
                                                       uint32_t result_type_id,
                                                       uint32_t param_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
                         spv::Op::OpSubgroupAvcMceGetDefaultHighPenaltyCostTableINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = param_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_avc_mce_get_default_medium_penalty_cost_table_inTEL(Module& module,
                                                         uint32_t result_type_id,
                                                         uint32_t param_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcMceGetDefaultMediumPenaltyCostTableINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = param_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_avc_mce_get_default_low_penalty_cost_table_inTEL(Module& module,
                                                      uint32_t result_type_id,
                                                      uint32_t param_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcMceGetDefaultLowPenaltyCostTableINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = param_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_avc_mce_get_default_non_dc_luma_intra_penalty_inTEL(Module& module,
                                                         uint32_t result_type_id,
                                                         uint32_t param_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcMceGetDefaultNonDcLumaIntraPenaltyINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = param_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_avc_mce_get_default_intra_chroma_mode_base_penalty_inTEL(Module& module,
                                                              uint32_t result_type_id,
                                                              uint32_t param_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcMceGetDefaultIntraChromaModeBasePenaltyINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = param_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (Type Ops) ──────────────────────────────────

std::unique_ptr<Instruction>
make_type_avc_ime_payload_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcImePayloadINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ref_payload_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcRefPayloadINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_sic_payload_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcSicPayloadINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_mce_payload_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcMcePayloadINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_mce_result_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcMceResultINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ime_result_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcImeResultINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ime_result_single_reference_streamout_inTEL(
    Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpTypeAvcImeResultSingleReferenceStreamoutINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ime_result_dual_reference_streamout_inTEL(
    Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpTypeAvcImeResultDualReferenceStreamoutINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ime_single_reference_streamin_inTEL(
    Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpTypeAvcImeSingleReferenceStreaminINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ime_dual_reference_streamin_inTEL(Module& module,
                                                uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpTypeAvcImeDualReferenceStreaminINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ref_result_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcRefResultINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_sic_result_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcSicResultINTEL);
    inst->words()[1] = result_id;
    return inst;
}

// ── Extension: INTEL (Other simple ops) ──────────────────────────

std::unique_ptr<Instruction>
make_loop_control_inTEL(Module& module, uint32_t loop_control_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpLoopControlINTEL);
    inst->words()[1] = loop_control_id;
    return inst;
}

std::unique_ptr<Instruction>
make_alias_domain_decl_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAliasDomainDeclINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_vme_image_inTEL(Module& module, uint32_t result_id,
                          uint32_t image_type_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeVmeImageINTEL);
    auto typed = spirv_rewriter::as<VmeImageInstruction>(inst);
    typed->set_result_type(result_id);
    typed->set_image_id(image_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_pause_inTEL(Module& module, uint32_t clocks_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpPauseINTEL);
    inst->words()[1] = clocks_id;
    return inst;
}

// ── Extension: INTEL (Continued composite ops) ───────────────────

std::unique_ptr<Instruction>
make_type_struct_continued_inTEL(Module& module, uint32_t type_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeStructContinuedINTEL);
    inst->words()[1] = type_id;
    return inst;
}

std::unique_ptr<Instruction>
make_constant_composite_continued_inTEL(Module& module, uint32_t operand_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
                         spv::Op::OpConstantCompositeContinuedINTEL);
    inst->words()[1] = operand_id;
    return inst;
}

std::unique_ptr<Instruction>
make_spec_constant_composite_continued_inTEL(Module& module,
                                             uint32_t operand_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSpecConstantCompositeContinuedINTEL);
    inst->words()[1] = operand_id;
    return inst;
}

std::unique_ptr<Instruction>
make_composite_construct_continued_inTEL(Module& module, uint32_t operand_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpCompositeConstructContinuedINTEL);
    inst->words()[1] = operand_id;
    return inst;
}

std::unique_ptr<Instruction>
make_alias_scope_decl_inTEL(Module& module, uint32_t result_id,
                            uint32_t domain_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAliasScopeDeclINTEL);
    inst->words()[1] = result_id;
    inst->words()[2] = domain_id;
    return inst;
}

std::unique_ptr<Instruction>
make_alias_scope_list_decl_inTEL(Module& module, uint32_t result_id,
                                 uint32_t scope1_id, uint32_t scope2_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAliasScopeListDeclINTEL);
    inst->words()[1] = result_id;
    inst->words()[2] = scope1_id;
    inst->words()[3] = scope2_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_buffer_surface_inTEL(Module& module, uint32_t result_id,
                               uint32_t access_qualifier_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeBufferSurfaceINTEL);
    inst->words()[1] = result_id;
    inst->words()[2] = access_qualifier_id;
    return inst;
}

// ── Extension: INTEL (FME/BME Initialize) ────────────────────────

std::unique_ptr<Instruction>
make_fme_initialize_inTEL(Module& module, uint32_t result_type_id,
                          uint32_t src_coord_id, uint32_t mv_id,
                          uint32_t major_shapes_id, uint32_t minor_shapes_id,
                          uint32_t direction_id, uint32_t pixel_res_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupAvcFmeInitializeINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = src_coord_id;
    inst->words()[3] = mv_id;
    inst->words()[4] = major_shapes_id;
    inst->words()[5] = minor_shapes_id;
    inst->words()[6] = direction_id;
    inst->words()[7] = pixel_res_id;
    return inst;
}

std::unique_ptr<Instruction>
make_bme_initialize_inTEL(Module& module, uint32_t result_type_id,
                          uint32_t src_coord_id, uint32_t mv_id,
                          uint32_t major_shapes_id, uint32_t minor_shapes_id,
                          uint32_t direction_id, uint32_t pixel_res_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupAvcBmeInitializeINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = src_coord_id;
    inst->words()[3] = mv_id;
    inst->words()[4] = major_shapes_id;
    inst->words()[5] = minor_shapes_id;
    inst->words()[6] = direction_id;
    inst->words()[7] = pixel_res_id;
    return inst;
}

// ── Extension: INTEL (SicConfigureSkc + SicConfigureIpe) ─────────

std::unique_ptr<Instruction>
make_sic_configure_skc_inTEL(Module& module, uint32_t result_type_id,
                             uint32_t skip_blk_part_id,
                             uint32_t skip_mv_mask_id,
                             uint32_t mv_id,
                             uint32_t bi_weight_id,
                             uint32_t sad_adj_id,
                             uint32_t payload_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupAvcSicConfigureSkcINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = skip_blk_part_id;
    inst->words()[3] = skip_mv_mask_id;
    inst->words()[4] = mv_id;
    inst->words()[5] = bi_weight_id;
    inst->words()[6] = sad_adj_id;
    inst->words()[7] = payload_id;
    return inst;
}

std::unique_ptr<Instruction>
make_sic_configure_ipe_luma_inTEL(Module& module, uint32_t result_type_id,
                                  uint32_t luma_part_mask_id,
                                  uint32_t neighbour_avail_id,
                                  uint32_t left_edge_id,
                                  uint32_t ul_corner_id,
                                  uint32_t upper_edge_id,
                                  uint32_t ur_corner_id,
                                  uint32_t payload_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcSicConfigureIpeLumaINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = luma_part_mask_id;
    inst->words()[3] = neighbour_avail_id;
    inst->words()[4] = left_edge_id;
    inst->words()[5] = ul_corner_id;
    inst->words()[6] = upper_edge_id;
    inst->words()[7] = ur_corner_id;
    inst->words()[8] = payload_id;
    return inst;
}

// ── Extension: INTEL (DualRef Streamin) ──────────────────────────

std::unique_ptr<Instruction>
make_ime_evaluate_with_dual_reference_streamin_inTEL(Module& module,
                                                     uint32_t result_type_id,
                                                     uint32_t src_id,
                                                     uint32_t fwd_id,
                                                     uint32_t bwd_id,
                                                     uint32_t payload_id,
                                                     uint32_t streamin_id)
{
    constexpr uint16_t wc = 8;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcImeEvaluateWithDualReferenceStreaminINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = src_id;
    inst->words()[3] = fwd_id;
    inst->words()[4] = bwd_id;
    inst->words()[5] = payload_id;
    inst->words()[6] = streamin_id;
    return inst;
}

std::unique_ptr<Instruction>
make_ime_evaluate_with_dual_reference_streaminout_inTEL(Module& module,
                                                        uint32_t result_type_id,
                                                        uint32_t src_id,
                                                        uint32_t fwd_id,
                                                        uint32_t bwd_id,
                                                        uint32_t payload_id,
                                                        uint32_t streamin_id)
{
    constexpr uint16_t wc = 8;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcImeEvaluateWithDualReferenceStreaminoutINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = src_id;
    inst->words()[3] = fwd_id;
    inst->words()[4] = bwd_id;
    inst->words()[5] = payload_id;
    inst->words()[6] = streamin_id;
    return inst;
}

// ── Extension: INTEL (ArbitraryFloat - ALTERA) ───────────────────
// Layout for most ops: [wc, result_type, result, A, Ma, Mresult, Subnormal, Rounding, Accuracy]
// ACos variant: [wc, result_type, result, A, M1, Mout, EnableSubnormals, RoundingMode, RoundingAccuracy]
// ATan2/Pow/PowR/PowN: [wc, result_type, result, A, Ma, B, Mb, Mresult, Subnormal]

/**
 * @brief Helper for 9-operand ArbitraryFloat ops: [wc, type, result, A, Ma, Mresult, subnormal, rounding, accuracy]
 */
static std::unique_ptr<Instruction>
make_intel_arbitrary_float_9(Module& module, spv::Op opcode,
                             uint32_t result_type_id, uint32_t a_id,
                             uint32_t ma_id, uint32_t mresult_id,
                             uint32_t subnormal_id, uint32_t rounding_id,
                             uint32_t accuracy_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = result_type_id;
    inst->words()[2] = a_id;
    inst->words()[3] = ma_id;
    inst->words()[4] = mresult_id;
    inst->words()[5] = subnormal_id;
    inst->words()[6] = rounding_id;
    inst->words()[7] = accuracy_id;
    return inst;
}

/**
 * @brief Helper for 8-operand ACos op: [wc, type, result, A, M1, Mout, EnableSubnormals, RoundingMode, RoundingAccuracy]
 */
static std::unique_ptr<Instruction>
make_intel_acos(Module& module, spv::Op opcode,
                uint32_t result_type_id, uint32_t a_id,
                uint32_t m1_id, uint32_t mout_id,
                uint32_t enable_subnormals_id, uint32_t rounding_mode_id,
                uint32_t rounding_accuracy_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = result_type_id;
    inst->words()[2] = a_id;
    inst->words()[3] = m1_id;
    inst->words()[4] = mout_id;
    inst->words()[5] = enable_subnormals_id;
    inst->words()[6] = rounding_mode_id;
    inst->words()[7] = rounding_accuracy_id;
    return inst;
}

/**
 * @brief Helper for 10-operand ATan2/Pow/PowR/PowN ops:
 * [wc, type, result, A, Ma, B, Mb, Mresult, Subnormal]
 */
static std::unique_ptr<Instruction>
make_intel_atan2_pow(Module& module, spv::Op opcode,
                     uint32_t result_type_id, uint32_t a_id,
                     uint32_t ma_id, uint32_t b_id,
                     uint32_t mb_id, uint32_t mresult_id,
                     uint32_t subnormal_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = result_type_id;
    inst->words()[2] = a_id;
    inst->words()[3] = ma_id;
    inst->words()[4] = b_id;
    inst->words()[5] = mb_id;
    inst->words()[6] = mresult_id;
    inst->words()[7] = subnormal_id;
    return inst;
}

#define INTEL_AF_9(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, uint32_t a_id, \
            uint32_t ma_id, uint32_t mresult_id, \
            uint32_t subnormal_id, uint32_t rounding_id, \
            uint32_t accuracy_id) \
{ \
    return make_intel_arbitrary_float_9(module, spv::Op::Op##opcode, \
        result_type_id, a_id, ma_id, mresult_id, \
        subnormal_id, rounding_id, accuracy_id); \
}

#define INTEL_AF_ACOS(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, uint32_t a_id, \
            uint32_t m1_id, uint32_t mout_id, \
            uint32_t enable_subnormals_id, uint32_t rounding_mode_id, \
            uint32_t rounding_accuracy_id) \
{ \
    return make_intel_acos(module, spv::Op::Op##opcode, \
        result_type_id, a_id, m1_id, mout_id, \
        enable_subnormals_id, rounding_mode_id, rounding_accuracy_id); \
}

#define INTEL_AF_10(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, uint32_t a_id, \
            uint32_t ma_id, uint32_t b_id, uint32_t mb_id, \
            uint32_t mresult_id, uint32_t subnormal_id) \
{ \
    return make_intel_atan2_pow(module, spv::Op::Op##opcode, \
        result_type_id, a_id, ma_id, b_id, mb_id, mresult_id, \
        subnormal_id); \
}

INTEL_AF_9(arbitrary_float_log_inTEL, ArbitraryFloatLogINTEL)
INTEL_AF_9(arbitrary_float_log2_inTEL, ArbitraryFloatLog2INTEL)
INTEL_AF_9(arbitrary_float_log10_inTEL, ArbitraryFloatLog10INTEL)
INTEL_AF_9(arbitrary_float_log1p_inTEL, ArbitraryFloatLog1pINTEL)
INTEL_AF_9(arbitrary_float_exp_inTEL, ArbitraryFloatExpINTEL)
INTEL_AF_9(arbitrary_float_exp2_inTEL, ArbitraryFloatExp2INTEL)
INTEL_AF_9(arbitrary_float_exp10_inTEL, ArbitraryFloatExp10INTEL)
INTEL_AF_9(arbitrary_float_expm1_inTEL, ArbitraryFloatExpm1INTEL)
INTEL_AF_9(arbitrary_float_sin_inTEL, ArbitraryFloatSinINTEL)
INTEL_AF_9(arbitrary_float_cos_inTEL, ArbitraryFloatCosINTEL)
INTEL_AF_9(arbitrary_float_sincos_inTEL, ArbitraryFloatSinCosINTEL)
INTEL_AF_9(arbitrary_float_sin_pi_inTEL, ArbitraryFloatSinPiINTEL)
INTEL_AF_9(arbitrary_float_cos_pi_inTEL, ArbitraryFloatCosPiINTEL)
INTEL_AF_9(arbitrary_float_asin_inTEL, ArbitraryFloatASinINTEL)
INTEL_AF_9(arbitrary_float_asin_pi_inTEL, ArbitraryFloatASinPiINTEL)
INTEL_AF_9(arbitrary_float_atan_inTEL, ArbitraryFloatATanINTEL)
INTEL_AF_9(arbitrary_float_atan_pi_inTEL, ArbitraryFloatATanPiINTEL)

INTEL_AF_ACOS(arbitrary_float_acos_inTEL, ArbitraryFloatACosINTEL)
INTEL_AF_ACOS(arbitrary_float_acos_pi_inTEL, ArbitraryFloatACosPiINTEL)

INTEL_AF_10(arbitrary_float_atan2_inTEL, ArbitraryFloatATan2INTEL)
INTEL_AF_10(arbitrary_float_pow_inTEL, ArbitraryFloatPowINTEL)
INTEL_AF_10(arbitrary_float_powr_inTEL, ArbitraryFloatPowRINTEL)
INTEL_AF_10(arbitrary_float_pown_inTEL, ArbitraryFloatPowNINTEL)

#undef INTEL_AF_9
#undef INTEL_AF_ACOS
#undef INTEL_AF_10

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
                                         uint32_t payload_id)
{
    constexpr uint16_t wc = 12;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcSicConfigureIpeLumaChromaINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = luma_part_mask_id;
    inst->words()[3] = neighbour_avail_id;
    inst->words()[4] = left_edge_id;
    inst->words()[5] = ul_corner_id;
    inst->words()[6] = upper_edge_id;
    inst->words()[7] = ur_corner_id;
    inst->words()[8] = payload_id;
    return inst;
}

} // namespace spirv_rewriter
