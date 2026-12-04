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
 * @file spirv_rewriter_instruction.hpp
 * @brief Instruction builders for common SPIR-V opcodes.
 *
 * Provides factory functions that construct SPIR-V instructions from their
 * logical components, so callers don't need to know the exact word layout
 * for each opcode.
 *
 * Usage:
 * @code
 * // Create an OpVariable instruction
 * auto var = spirv_rewriter::make_variable(
 *     module.get(),       // module to allocate IDs from
 *     type_id,            // OpTypePointer for the variable
 *     spv::StorageClassUniform,
 *     0,                  // descriptor set (added as decoration)
 *     0                   // binding (added as decoration)
 * );
 * module->insert(module->end(), std::move(var));
 * @endcode
 */

#ifndef SPIRV_REWRITER_INSTRUCTION_HPP
#define SPIRV_REWRITER_INSTRUCTION_HPP

#include <span>
#include <string_view>
#include <vector>

#include "spirv_rewriter/spirv_rewriter_core.hpp"

namespace spirv_rewriter {

// ── Forward declarations ─────────────────────────────────────────

class Module;

// ── Type builders ──────────────────────────────────────────────────

/**
 * @brief Create an OpTypePointer instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param storage_class SPIR-V storage class.
 * @param type_id The pointed-to type ID.
 * @return New OpTypePointer instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_pointer(Module& module, spv::StorageClass storage_class,
                  uint32_t type_id);

/**
 * @brief Create an OpTypeArray instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param element_type_id ID of the element type.
 * @param num_elements_id ID of the constant specifying the array length.
 * @return New OpTypeArray instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_array(Module& module, uint32_t element_type_id,
                uint32_t num_elements_id);

/**
 * @brief Create an OpTypeVector instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param component_type_id ID of the component type.
 * @param component_count Number of components (2, 3, or 4).
 * @return New OpTypeVector instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_vector(Module& module, uint32_t component_type_id,
                 uint32_t component_count);

/**
 * @brief Create an OpTypeBool instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpTypeBool instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_bool(Module& module);

/**
 * @brief Create an OpTypeSampler instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpTypeSampler instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_sampler(Module& module);

/**
 * @brief Create an OpTypeSampledImage instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param image_type_id ID of the OpTypeImage.
 * @return New OpTypeSampledImage instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_sampled_image(Module& module, uint32_t image_type_id);

/**
 * @brief Create an OpTypeFunction instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param return_type_id ID of the return type.
 * @param parameter_type_ids IDs of the parameter types.
 * @return New OpTypeFunction instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_function(Module& module, uint32_t return_type_id,
                   std::span<const uint32_t> parameter_type_ids);

/**
 * @brief Create an OpTypeStruct instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param member_type_ids IDs of the member types.
 * @return New OpTypeStruct instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_struct(Module& module,
                 std::span<const uint32_t> member_type_ids);

/**
 * @brief Create an OpTypeImage instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param sampled_type ID of the sampled type (e.g. OpTypeFloat).
 * @param dim SPIR-V Dim enumeration (1D, 2D, 3D, Cube, etc.).
 * @param depth Whether the image is a depth image.
 * @param arrayed Whether the image is arrayed.
 * @param sampled Whether the image is sampled.
 * @param sampled_type_id ID of the sampled type (e.g. OpTypeFloat).
 * @return New OpTypeImage instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_image(Module& module, uint32_t sampled_type_id,
                spv::Dim dim, bool depth, bool arrayed, bool sampled);

// ── Variable builders ──────────────────────────────────────────────

/**
 * @brief Create an OpVariable instruction with DescriptorSet and Binding
 *        decorations.
 *
 * Convenience wrapper: creates the OpVariable, adds DescriptorSet and
 * Binding decorations, and returns it ready to insert into the module.
 *
 * @param module Module to allocate the result ID from.
 * @param type_id ID of the OpTypePointer type.
 * @param descriptor_set Descriptor set number.
 * @param binding Binding number.
 * @return New OpVariable instruction (with decorations), or nullptr.
 */
std::unique_ptr<Instruction>
make_variable(Module& module, uint32_t type_id,
              uint32_t descriptor_set, uint32_t binding);

// ── Load / Store builders ──────────────────────────────────────────

/**
 * @brief Create an OpLoad instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param pointer_id ID of the pointer to load from.
 * @return New OpLoad instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_load(Module& module, uint32_t result_type_id, uint32_t pointer_id);

/**
 * @brief Create an OpStore instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param pointer_id ID of the pointer to store to.
 * @param value_id ID of the value to store.
 * @return New OpStore instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_store(Module& module, uint32_t pointer_id, uint32_t value_id);

// ── Constant builders ──────────────────────────────────────────────

/**
 * @brief Create an OpConstant instruction for a scalar integer.
 *
 * @param module Module to allocate the result ID from.
 * @param type_id ID of the integer type (e.g. OpTypeInt).
 * @param value The constant value.
 * @return New OpConstant instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_constant_int(Module& module, uint32_t type_id, uint32_t value);

/**
 * @brief Create an OpConstant instruction for a 64-bit integer.
 *
 * @param module Module to allocate the result ID from.
 * @param type_id ID of the OpTypeInt(64, ...) type.
 * @param value_hi High 32 bits.
 * @param value_lo Low 32 bits.
 * @return New OpConstant instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_constant_int64(Module& module, uint32_t type_id,
                    uint32_t value_hi, uint32_t value_lo);

/**
 * @brief Create an OpConstant instruction for a floating-point value.
 *
 * The value is bit-cast to a 32-bit representation.
 *
 * @param module Module to allocate the result ID from.
 * @param type_id ID of the float type (e.g. OpTypeFloat).
 * @param value Float value (bit-cast to uint32_t).
 * @return New OpConstant instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_constant_float(Module& module, uint32_t type_id, float value);

/**
 * @brief Create an OpConstant instruction for a double-precision float.
 *
 * The value is bit-cast to two 32-bit words (little-endian).
 *
 * @param module Module to allocate the result ID from.
 * @param type_id ID of the OpTypeFloat(64) type.
 * @param value Double value (bit-cast to two uint32_t words).
 * @return New OpConstant instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_constant_double(Module& module, uint32_t type_id, double value);

// ── Decoration builders ────────────────────────────────────────────

/**
 * @brief Create an OpDecorate instruction with DescriptorSet.
 *
 * @param module Module to allocate the result ID from.
 * @param target_id SPIR-V ID to decorate.
 * @param descriptor_set Descriptor set number.
 * @return New OpDecorate instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_decoration_descriptor_set(Module& module, uint32_t target_id,
                               uint32_t descriptor_set);

/**
 * @brief Create an OpDecorate instruction with Binding.
 *
 * @param module Module to allocate the result ID from.
 * @param target_id SPIR-V ID to decorate.
 * @param binding Binding number.
 * @return New OpDecorate instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_decoration_binding(Module& module, uint32_t target_id,
                        uint32_t binding);

// ── Capability builders ────────────────────────────────────────────

/**
 * @brief Create an OpCapability instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param capability The capability enum value.
 * @return New OpCapability instruction (no result ID), or nullptr.
 */
std::unique_ptr<Instruction>
make_capability(Module& module, spv::Capability capability);

// ── Execution mode builders ────────────────────────────────────────

/**
 * @brief Create an OpExecutionMode instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param entry_point_id ID of the entry point function.
 * @param mode The execution mode enum value.
 * @param operands Additional mode-specific operands.
 * @return New OpExecutionMode instruction, or nullptr.
 */
std::unique_ptr<Instruction>
make_execution_mode(Module& module, uint32_t entry_point_id,
                    spv::ExecutionMode mode,
                    std::span<const uint32_t> operands = {});

// ── Decoration builders (generic) ──────────────────────────────────

/**
 * @brief Create a generic OpDecorate instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param target_id SPIR-V ID to decorate.
 * @param decor Decoration kind.
 * @param operands Additional decoration operands.
 * @return New OpDecorate instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_decoration(Module& module, uint32_t target_id, spv::Decoration decor,
                std::span<const uint32_t> operands = {});

/**
 * @brief Create a generic OpMemberDecorate instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param struct_type_id SPIR-V ID of the OpTypeStruct.
 * @param member_index Index of the member to decorate.
 * @param decor Decoration kind.
 * @param operands Additional decoration operands.
 * @return New OpMemberDecorate instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_member_decoration(Module& module, uint32_t struct_type_id,
                       uint32_t member_index, spv::Decoration decor,
                       std::span<const uint32_t> operands = {});

/**
 * @brief Create an OpMemberName instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param struct_type_id SPIR-V ID of the OpTypeStruct.
 * @param member_index Index of the member.
 * @param name Member name.
 * @return New OpMemberName instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_member_name(Module& module, uint32_t struct_type_id,
                 uint32_t member_index, std::string_view name);

// ── Control flow builders ──────────────────────────────────────────

/**
 * @brief Create an OpBranch instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param target_label_id ID of the OpLabel to branch to.
 * @return New OpBranch instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_branch(Module& module, uint32_t target_label_id);

/**
 * @brief Create an OpBranchConditional instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param condition_id ID of the boolean condition.
 * @param true_label_id ID of the true-target OpLabel.
 * @param false_label_id ID of the false-target OpLabel.
 * @return New OpBranchConditional instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_branch_conditional(Module& module, uint32_t condition_id,
                        uint32_t true_label_id, uint32_t false_label_id);

/**
 * @brief Create an OpLabel instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpLabel instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_label(Module& module);

/**
 * @brief Create an OpReturn instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpReturn instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_return(Module& module);

/**
 * @brief Create an OpReturnValue instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param value_id Value to return.
 * @return New OpReturnValue instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_return_value(Module& module, uint32_t value_id);

// ── Unary arithmetic / conversion builders ─────────────────────────

/**
 * @brief Create an OpBitcast instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param source_id ID of the source value.
 * @return New OpBitcast instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_bitcast(Module& module, uint32_t result_type_id, uint32_t source_id);

/**
 * @brief Create an OpSNegate instruction (signed negate).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the signed integer result type.
 * @param operand_id ID of the operand.
 * @return New OpSNegate instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_snegate(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpFNegate instruction (floating-point negate).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the float result type.
 * @param operand_id ID of the operand.
 * @return New OpFNegate instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_fnegate(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpNot instruction (bitwise NOT).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpNot instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_bitwise_not(Module& module, uint32_t result_type_id, uint32_t operand_id);

// ── Binary arithmetic builders ─────────────────────────────────────

/**
 * @brief Create an OpIAdd instruction (integer addition).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the signed integer result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpIAdd instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_iadd(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpISub instruction (integer subtraction).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the signed integer result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpISub instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_isub(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpIMul instruction (integer multiplication).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the signed integer result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpIMul instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_imul(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpSDiv instruction (signed integer division).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the signed integer result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpSDiv instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_sdiv(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpUMod instruction (unsigned remainder).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the unsigned integer result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpUMod instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_umod(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id);

// ── Bitwise / shift builders ───────────────────────────────────────

/**
 * @brief Create an OpBitwiseAnd instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the integer result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpBitwiseAnd instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_bitwise_and(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpBitwiseOr instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the integer result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpBitwiseOr instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_bitwise_or(Module& module, uint32_t result_type_id,
                uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpBitwiseXor instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the integer result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpBitwiseXor instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_bitwise_xor(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpShiftRightLogical instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the unsigned integer result type.
 * @param left_id ID of the left operand (value to shift).
 * @param right_id ID of the right operand (shift amount).
 * @return New OpShiftRightLogical instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_shift_right_logical(Module& module, uint32_t result_type_id,
                         uint32_t left_id, uint32_t right_id);

// ── Comparison builders ────────────────────────────────────────────

/**
 * @brief Create an OpIEqual instruction (integer equality).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpIEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_iequal(Module& module, uint32_t result_type_id,
            uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpINotEqual instruction (integer inequality).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpINotEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_inot_equal(Module& module, uint32_t result_type_id,
                uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpSGreaterThan instruction (signed greater-than).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpSGreaterThan instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_sgreater_than(Module& module, uint32_t result_type_id,
                   uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpSLessThan instruction (signed less-than).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpSLessThan instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_sless_than(Module& module, uint32_t result_type_id,
                uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpSGreaterThanEqual instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpSGreaterThanEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_sgreater_equal(Module& module, uint32_t result_type_id,
                    uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpSLessThanEqual instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpSLessThanEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_sless_equal(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id);

// ── Logical / select builders ──────────────────────────────────────

/**
 * @brief Create an OpLogicalAnd instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpLogicalAnd instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_logical_and(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpLogicalOr instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpLogicalOr instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_logical_or(Module& module, uint32_t result_type_id,
                uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpLogicalNot instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param operand_id ID of the operand.
 * @return New OpLogicalNot instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_logical_not(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpSelect instruction (conditional select).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param condition_id ID of the boolean condition.
 * @param true_id ID of the true-value.
 * @param false_id ID of the false-value.
 * @return New OpSelect instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_select(Module& module, uint32_t result_type_id,
            uint32_t condition_id, uint32_t true_id, uint32_t false_id);

// ── Type builders (additional) ─────────────────────────────────────

/**
 * @brief Create an OpTypeInt instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param width Bit width (e.g. 8, 16, 32, 64).
 * @param signedness true for signed, false for unsigned.
 * @return New OpTypeInt instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_int(Module& module, uint32_t width, bool signedness);

/**
 * @brief Create an OpTypeFloat instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param bits Bit width (e.g. 16, 32, 64).
 * @return New OpTypeFloat instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_float(Module& module, uint32_t bits);

/**
 * @brief Create an OpTypeMatrix instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param component_type_id ID of the component type (must be OpTypeVector).
 * @param column_count Number of columns.
 * @return New OpTypeMatrix instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_matrix(Module& module, uint32_t component_type_id,
                 uint32_t column_count);

/**
 * @brief Create an OpTypeRuntimeArray instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param element_type_id ID of the element type.
 * @return New OpTypeRuntimeArray instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_runtime_array(Module& module, uint32_t element_type_id);

/**
 * @brief Create an OpTypeForwardPointer instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param pointer_type_id ID of the OpTypeForwardPointer to refine.
 * @param storage_class Storage class to resolve.
 * @return New OpTypeForwardPointer instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_forward_pointer(Module& module, uint32_t pointer_type_id,
                          spv::StorageClass storage_class);

/**
 * @brief Create an OpTypeOpaque instruction with a null-terminated name.
 *
 * The name is packed into single words (4 chars per word, null-padded).
 *
 * @param module Module to allocate the result ID from.
 * @param type_name Opaque type name (e.g. "texture2D").
 * @return New OpTypeOpaque instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_opaque(Module& module, std::string_view type_name);

/**
 * @brief Create an OpTypeEvent instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpTypeEvent instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_event(Module& module);

/**
 * @brief Create an OpTypeDeviceEvent instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpTypeDeviceEvent instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_device_event(Module& module);

/**
 * @brief Create an OpTypeReserveId instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpTypeReserveId instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_reserve_id(Module& module);

/**
 * @brief Create an OpTypeQueue instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpTypeQueue instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_queue(Module& module);

/**
 * @brief Create an OpTypePipe instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpTypePipe instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_pipe(Module& module);

/**
 * @brief Create an OpTypePipeStorage instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpTypePipeStorage instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_pipe_storage(Module& module);

/**
 * @brief Create an OpTypeNamedBarrier instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpTypeNamedBarrier instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_type_named_barrier(Module& module);

// ── Constant builders (additional) ─────────────────────────────────

/**
 * @brief Create an OpConstantTrue instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param type_id ID of the boolean type.
 * @return New OpConstantTrue instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_constant_true(Module& module, uint32_t type_id);

/**
 * @brief Create an OpConstantFalse instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param type_id ID of the boolean type.
 * @return New OpConstantFalse instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_constant_false(Module& module, uint32_t type_id);

/**
 * @brief Create an OpConstantNull instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param type_id ID of the type to instantiate as null.
 * @return New OpConstantNull instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_constant_null(Module& module, uint32_t type_id);

/**
 * @brief Create an OpConstantComposite instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param element_ids IDs of the constant composite elements.
 * @return New OpConstantComposite instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_constant_composite(Module& module,
                        std::span<const uint32_t> element_ids);

/**
 * @brief Create an OpConstantSampler instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param null_coordinated_ndc true for Null-Coordinated Non-Deterministic Coverage.
 * @param always true to always return the default value.
 * @param sampler_type_id ID of the sampler type.
 * @return New OpConstantSampler instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_constant_sampler(Module& module, bool null_coordinated_ndc, bool always,
                      uint32_t sampler_type_id);

/**
 * @brief Create an OpSpecConstant instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param type_id ID of the type.
 * @param value The constant value.
 * @return New OpSpecConstant instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_spec_constant(Module& module, uint32_t type_id, uint32_t value);

/**
 * @brief Create an OpSpecConstant instruction for a 64-bit integer.
 *
 * @param module Module to allocate the result ID from.
 * @param type_id ID of the OpTypeInt(64, ...) type.
 * @param value_hi High 32 bits.
 * @param value_lo Low 32 bits.
 * @return New OpSpecConstant instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_spec_constant_int64(Module& module, uint32_t type_id,
                         uint32_t value_hi, uint32_t value_lo);

/**
 * @brief Create an OpSpecConstantComposite instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param type_id ID of the composite type.
 * @param element_ids IDs of the constant composite elements.
 * @return New OpSpecConstantComposite instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_spec_constant_composite(Module& module, uint32_t type_id,
                             std::span<const uint32_t> element_ids);

/**
 * @brief Create an OpSpecConstantOp instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param opcode SPIR-V operation opcode.
 * @param operands Operand IDs.
 * @return New OpSpecConstantOp instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_spec_constant_op(Module& module, uint32_t result_type_id,
                      spv::Op opcode,
                      std::span<const uint32_t> operands = {});

// ── Load/Store extension builders ──────────────────────────────────

/**
 * @brief Create an OpLoad instruction with memory access operands.
 *
 * Word layout: [0]=wc+opcode, [1]=result_id, [2]=result_type_id,
 * [3]=pointer_id, [4]=coherence, [5]=mode, [6]=mask
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param pointer_id ID of the pointer to load from.
 * @param coherence Coherence enum value.
 * @param mode Memory access mode enum.
 * @param mask Bit mask of memory access flags.
 * @return New OpLoad instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_load_ext(Module& module, uint32_t result_type_id, uint32_t pointer_id,
              spv::MemoryAccessMask coherence, spv::MemoryAccessMask mode,
              uint32_t mask);

/**
 * @brief Create an OpStore instruction with memory access operand.
 *
 * @param module Module to allocate the result ID from.
 * @param pointer_id ID of the pointer to store to.
 * @param value_id ID of the value to store.
 * @param coherence Coherence enum value.
 * @param mode Memory access mode.
 * @param mask Bit mask of memory access flags.
 * @return New OpStore instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_store_ext(Module& module, uint32_t pointer_id, uint32_t value_id,
               spv::MemoryAccessMask coherence, spv::MemoryAccessMask mode,
               uint32_t mask);

// ── Image builders ─────────────────────────────────────────────────

/**
 * @brief Create an OpSampledImage instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param image_id ID of the image.
 * @param sampler_id ID of the sampler.
 * @return New OpSampledImage instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_sampled_image(Module& module, uint32_t image_id, uint32_t sampler_id);

/**
 * @brief Create an OpImageRead instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param image_id ID of the image.
 * @param coords_id ID of the coordinates.
 * @param lod_id ID of the level of detail (optional, 0 for no LOD).
 * @return New OpImageRead instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_read(Module& module, uint32_t result_type_id, uint32_t image_id,
                uint32_t coords_id, uint32_t lod_id = 0);

/**
 * @brief Create an OpImageWrite instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param image_id ID of the image.
 * @param coords_id ID of the coordinates.
 * @param value_id ID of the value to write.
 * @param sampled true if the image is a sampled image.
 * @return New OpImageWrite instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_write(Module& module, uint32_t image_id, uint32_t coords_id,
                 uint32_t value_id, bool sampled);

/**
 * @brief Create an OpImageSampleImplicitLod instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param sampled_img_id ID of the sampled image.
 * @param coords_id ID of the coordinates.
 * @return New OpImageSampleImplicitLod instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_sample_implicit_lod(Module& module, uint32_t result_type_id,
                               uint32_t sampled_img_id, uint32_t coords_id);

/**
 * @brief Create an OpImageSampleExplicitLod instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param sampled_img_id ID of the sampled image.
 * @param coords_id ID of the coordinates.
 * @param sampler_id ID of the sampler (for Sampled, Lod, or Off).
 * @param sample_or_lod Sampler ID, LOD, or offset ID depending on Lod parameter.
 * @return New OpImageSampleExplicitLod instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_sample_explicit_lod(Module& module, uint32_t result_type_id,
                               uint32_t sampled_img_id, uint32_t coords_id,
                               uint32_t sampler_id, uint32_t sample_or_lod);

/**
 * @brief Create an OpImageFetch instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param sampled_img_id ID of the sampled image.
 * @param coords_id ID of the coordinates.
 * @param lod_id ID of the level of detail (0 for no LOD).
 * @return New OpImageFetch instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_fetch(Module& module, uint32_t result_type_id,
                 uint32_t sampled_img_id, uint32_t coords_id,
                 uint32_t lod_id = 0);

/**
 * @brief Create an OpImageGather instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param sampled_img_id ID of the sampled image.
 * @param coords_id ID of the coordinates.
 * @param component_id Component index (0-3).
 * @return New OpImageGather instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_gather(Module& module, uint32_t result_type_id,
                  uint32_t sampled_img_id, uint32_t coords_id,
                  uint32_t component_id);

/**
 * @brief Create an OpImageDrefGather instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param sampled_img_id ID of the sampled image.
 * @param coords_id ID of the coordinates.
 * @param dref_id ID of the depth reference.
 * @return New OpImageDrefGather instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_dref_gather(Module& module, uint32_t result_type_id,
                       uint32_t sampled_img_id, uint32_t coords_id,
                       uint32_t dref_id);

/**
 * @brief Create an OpImage instruction.
 *
 * Converts a sampled image back to an image.
 *
 * @param module Module to allocate the result ID from.
 * @param sampled_img_id ID of the sampled image.
 * @return New OpImage instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image(Module& module, uint32_t sampled_img_id);

/**
 * @brief Create an OpImageTexelPointer instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type (OpTypePointer).
 * @param image_id ID of the image.
 * @param coords_id ID of the coordinates.
 * @return New OpImageTexelPointer instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_texel_pointer(Module& module, uint32_t result_type_id,
                         uint32_t image_id, uint32_t coords_id);

// ── Composite builders ─────────────────────────────────────────────

/**
 * @brief Create an OpCompositeConstruct instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param element_ids IDs of the elements to composite.
 * @return New OpCompositeConstruct instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_composite_construct(Module& module,
                         std::span<const uint32_t> element_ids);

/**
 * @brief Create an OpCompositeExtract instruction.
 *
 * Indices are stored as individual uint32_t words.
 *
 * @param module Module to allocate the result ID from.
 * @param type_id ID of the result type.
 * @param composite_id ID of the composite.
 * @param index Index into the composite.
 * @return New OpCompositeExtract instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_composite_extract(Module& module, uint32_t type_id, uint32_t composite_id,
                       uint32_t index);

/**
 * @brief Create an OpCompositeInsert instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param element_id ID of the element to insert.
 * @param composite_id ID of the composite.
 * @param index Index into the composite.
 * @return New OpCompositeInsert instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_composite_insert(Module& module, uint32_t result_type_id,
                      uint32_t element_id, uint32_t composite_id,
                      uint32_t index);

/**
 * @brief Create an OpArrayLength instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the uint result type.
 * @param array_id ID of the pointer to the array.
 * @param member_index Index of the runtime-sized array member.
 * @return New OpArrayLength instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_array_length(Module& module, uint32_t result_type_id,
                  uint32_t array_id, uint32_t member_index);

// ── Access chain builders ──────────────────────────────────────────

/**
 * @brief Create an OpAccessChain instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the pointer result type.
 * @param base_id ID of the base pointer.
 * @param indices IDs of the index operands.
 * @return New OpAccessChain instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_access_chain(Module& module, uint32_t result_type_id, uint32_t base_id,
                  std::span<const uint32_t> indices);

/**
 * @brief Create an OpInBoundsAccessChain instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the pointer result type.
 * @param base_id ID of the base pointer.
 * @param indices IDs of the index operands.
 * @return New OpInBoundsAccessChain instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_in_bounds_access_chain(Module& module, uint32_t result_type_id,
                            uint32_t base_id,
                            std::span<const uint32_t> indices);

/**
 * @brief Create an OpPtrAccessChain instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the pointer result type.
 * @param base_id ID of the base pointer.
 * @param indices IDs of the index operands.
 * @param offset_ids IDs of the offset operands (optional).
 * @return New OpPtrAccessChain instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_ptr_access_chain(Module& module, uint32_t result_type_id, uint32_t base_id,
                      std::span<const uint32_t> indices,
                      std::span<const uint32_t> offset_ids = {});

// ── Conversion builders ────────────────────────────────────────────

/**
 * @brief Create an OpConvertFToU instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the unsigned integer result type.
 * @param operand_id ID of the floating-point operand.
 * @return New OpConvertFToU instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_convert_f_to_u(Module& module, uint32_t result_type_id,
                    uint32_t operand_id);

/**
 * @brief Create an OpConvertFToS instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the signed integer result type.
 * @param operand_id ID of the floating-point operand.
 * @return New OpConvertFToS instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_convert_f_to_s(Module& module, uint32_t result_type_id,
                    uint32_t operand_id);

/**
 * @brief Create an OpConvertSToF instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the floating-point result type.
 * @param operand_id ID of the signed integer operand.
 * @return New OpConvertSToF instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_convert_s_to_f(Module& module, uint32_t result_type_id,
                    uint32_t operand_id);

/**
 * @brief Create an OpConvertUToF instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the floating-point result type.
 * @param operand_id ID of the unsigned integer operand.
 * @return New OpConvertUToF instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_convert_u_to_f(Module& module, uint32_t result_type_id,
                    uint32_t operand_id);

/**
 * @brief Create an OpUConvert instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the unsigned integer result type.
 * @param operand_id ID of the unsigned integer operand.
 * @return New OpUConvert instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_u_convert(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpSConvert instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the signed integer result type.
 * @param operand_id ID of the signed integer operand.
 * @return New OpSConvert instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_s_convert(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpFConvert instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the floating-point result type.
 * @param operand_id ID of the floating-point operand.
 * @return New OpFConvert instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_convert(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpConvertPtrToU instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the unsigned integer result type.
 * @param operand_id ID of the pointer operand.
 * @return New OpConvertPtrToU instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_convert_ptr_to_u(Module& module, uint32_t result_type_id,
                      uint32_t operand_id);

/**
 * @brief Create an OpConvertUToPtr instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the pointer result type.
 * @param operand_id ID of the unsigned integer operand.
 * @return New OpConvertUToPtr instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_convert_u_to_ptr(Module& module, uint32_t result_type_id,
                      uint32_t operand_id);

/**
 * @brief Create an OpPtrCastToGeneric instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the generic pointer result type.
 * @param operand_id ID of the pointer operand.
 * @return New OpPtrCastToGeneric instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_ptr_cast_to_generic(Module& module, uint32_t result_type_id,
                         uint32_t operand_id);

/**
 * @brief Create an OpGenericCastToPtr instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the pointer result type.
 * @param operand_id ID of the generic pointer operand.
 * @return New OpGenericCastToPtr instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_generic_cast_to_ptr(Module& module, uint32_t result_type_id,
                         uint32_t operand_id);

/**
 * @brief Create an OpGenericCastToPtrExplicit instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the pointer result type.
 * @param operand_id ID of the generic pointer operand.
 * @param data_space Data space enum value.
 * @return New OpGenericCastToPtrExplicit instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_generic_cast_to_ptr_explicit(Module& module, uint32_t result_type_id,
                                  uint32_t operand_id,
                                  spv::StorageClass data_space);

// ── Float arithmetic (binary) ──────────────────────────────────────

/**
 * @brief Create an OpFAdd instruction (floating-point addition).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the float result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFAdd instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_fadd(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFSub instruction (floating-point subtraction).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the float result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFSub instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_fsub(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFMul instruction (floating-point multiplication).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the float result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFMul instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_fmul(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFDiv instruction (floating-point division).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the float result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFDiv instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_fdiv(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFRem instruction (floating-point remainder).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the float result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFRem instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_frem(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFMod instruction (floating-point modulus).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the float result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFMod instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_fmod(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id);

// ── Float comparison (ternary) ─────────────────────────────────────

/**
 * @brief Create an OpFOrdEqual instruction (ordered float equality).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFOrdEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_ord_equal(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFOrdNotEqual instruction (ordered float inequality).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFOrdNotEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_ord_not_equal(Module& module, uint32_t result_type_id,
                     uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFOrdLessThan instruction (ordered float less-than).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFOrdLessThan instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_ord_less_than(Module& module, uint32_t result_type_id,
                     uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFOrdGreaterThan instruction (ordered float greater-than).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFOrdGreaterThan instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_ord_greater_than(Module& module, uint32_t result_type_id,
                        uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFOrdLessThanEqual instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFOrdLessThanEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_ord_less_than_equal(Module& module, uint32_t result_type_id,
                           uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFOrdGreaterThanEqual instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFOrdGreaterThanEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_ord_greater_than_equal(Module& module, uint32_t result_type_id,
                              uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFUnordEqual instruction (unordered float equality).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFUnordEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_unord_equal(Module& module, uint32_t result_type_id,
                   uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFUnordNotEqual instruction (unordered float inequality).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFUnordNotEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_unord_not_equal(Module& module, uint32_t result_type_id,
                       uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFUnordLessThan instruction (unordered float less-than).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFUnordLessThan instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_unord_less_than(Module& module, uint32_t result_type_id,
                       uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFUnordGreaterThan instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFUnordGreaterThan instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_unord_greater_than(Module& module, uint32_t result_type_id,
                          uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFUnordLessThanEqual instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFUnordLessThanEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_unord_less_than_equal(Module& module, uint32_t result_type_id,
                             uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpFUnordGreaterThanEqual instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpFUnordGreaterThanEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_unord_greater_than_equal(Module& module, uint32_t result_type_id,
                                uint32_t left_id, uint32_t right_id);

// ── Integer extended arithmetic ────────────────────────────────────

/**
 * @brief Create an OpIAddCarry instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the struct result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @param carry_result_id ID for the carry result.
 * @return New OpIAddCarry instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_i_add_carry(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id,
                 uint32_t carry_result_id);

/**
 * @brief Create an OpISubBorrow instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the struct result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @param borrow_result_id ID for the borrow result.
 * @return New OpISubBorrow instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_i_sub_borrow(Module& module, uint32_t result_type_id,
                  uint32_t left_id, uint32_t right_id,
                  uint32_t borrow_result_id);

/**
 * @brief Create an OpUMulExtended instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the struct result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @param hi_lo_id ID for the high-low result.
 * @return New OpUMulExtended instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_u_mul_extended(Module& module, uint32_t result_type_id,
                    uint32_t left_id, uint32_t right_id,
                    uint32_t hi_lo_id);

/**
 * @brief Create an OpSMulExtended instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the struct result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @param hi_lo_id ID for the high-low result.
 * @return New OpSMulExtended instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_s_mul_extended(Module& module, uint32_t result_type_id,
                    uint32_t left_id, uint32_t right_id,
                    uint32_t hi_lo_id);

// ── FMA (fused multiply-add) ──────────────────────────────────────

/**
 * @brief Create an OpFMA instruction (fused multiply-add: left * right + addend).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the floating-point result type.
 * @param left_id ID of the left operand (multiplicand).
 * @param right_id ID of the right operand (multiplicand).
 * @param addend_id ID of the addend operand.
 * @return New OpFMA instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_fma(Module& module, uint32_t result_type_id,
         uint32_t left_id, uint32_t right_id, uint32_t addend_id);

// ── FReciprocal ────────────────────────────────────────────────────

/**
 * @brief Create an OpFReciprocal instruction (1.0 / x).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the floating-point result type.
 * @param operand_id ID of the floating-point operand.
 * @return New OpFReciprocal instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_f_reciprocal(Module& module, uint32_t result_type_id,
                  uint32_t operand_id);

// ── BitFieldSExtract ───────────────────────────────────────────────

/**
 * @brief Create an OpBitFieldSExtract instruction (signed bit-field extraction).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the signed integer result type.
 * @param base_id ID of the base integer.
 * @param offset_id ID of the signed bit-field offset.
 * @param count_id ID of the signed bit-field count.
 * @return New OpBitFieldSExtract instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_bit_field_s_extract(Module& module, uint32_t result_type_id,
                         uint32_t base_id, uint32_t offset_id,
                         uint32_t count_id);

// ── Bitwise / shift extensions ─────────────────────────────────────

/**
 * @brief Create an OpShiftRightArithmetic instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the signed integer result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpShiftRightArithmetic instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_shift_right_arithmetic(Module& module, uint32_t result_type_id,
                            uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpShiftLeftLogical instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the unsigned integer result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpShiftLeftLogical instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_shift_left_logical(Module& module, uint32_t result_type_id,
                        uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpBitFieldInsert instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param base_id ID of the base value.
 * @param insert_id ID of the value to insert.
 * @param offset_id ID of the offset.
 * @param count_id ID of the count.
 * @return New OpBitFieldInsert instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_bit_field_insert(Module& module, uint32_t result_type_id,
                      uint32_t base_id, uint32_t insert_id,
                      uint32_t offset_id, uint32_t count_id);

/**
 * @brief Create an OpBitFieldExtract instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param base_id ID of the base value.
 * @param offset_id ID of the offset.
 * @param count_id ID of the count.
 * @return New OpBitFieldExtract instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_bit_field_extract(Module& module, uint32_t result_type_id,
                       uint32_t base_id, uint32_t offset_id,
                       uint32_t count_id);

/**
 * @brief Create an OpBitReverse instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpBitReverse instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_bit_reverse(Module& module, uint32_t result_type_id,
                 uint32_t operand_id);

/**
 * @brief Create an OpBitCount instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpBitCount instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_bit_count(Module& module, uint32_t result_type_id, uint32_t operand_id);

// ── Integer comparison ─────────────────────────────────────────────

/**
 * @brief Create an OpUGreaterThan instruction (unsigned greater-than).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpUGreaterThan instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_u_greater_than(Module& module, uint32_t result_type_id,
                    uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpUGreaterThanEqual instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpUGreaterThanEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_u_greater_than_equal(Module& module, uint32_t result_type_id,
                          uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpULessThan instruction (unsigned less-than).
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpULessThan instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_u_less_than(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpULessThanEqual instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpULessThanEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_u_less_than_equal(Module& module, uint32_t result_type_id,
                       uint32_t left_id, uint32_t right_id);

// ── Logical operators ──────────────────────────────────────────────

/**
 * @brief Create an OpLogicalEqual instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpLogicalEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_logical_equal(Module& module, uint32_t result_type_id,
                   uint32_t left_id, uint32_t right_id);

/**
 * @brief Create an OpLogicalNotEqual instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param left_id ID of the left operand.
 * @param right_id ID of the right operand.
 * @return New OpLogicalNotEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_logical_not_equal(Module& module, uint32_t result_type_id,
                       uint32_t left_id, uint32_t right_id);

// ── FP special inspection ──────────────────────────────────────────

/**
 * @brief Create an OpIsNan instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param operand_id ID of the floating-point operand.
 * @return New OpIsNan instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_is_nan(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpIsInf instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param operand_id ID of the floating-point operand.
 * @return New OpIsInf instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_is_inf(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpIsFinite instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param operand_id ID of the floating-point operand.
 * @return New OpIsFinite instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_is_finite(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpIsNormal instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param operand_id ID of the floating-point operand.
 * @return New OpIsNormal instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_is_normal(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpSignBitSet instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param operand_id ID of the operand.
 * @return New OpSignBitSet instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_sign_bit_set(Module& module, uint32_t result_type_id,
                  uint32_t operand_id);

// ── Derivatives ────────────────────────────────────────────────────

/**
 * @brief Create an OpDPdx instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpDPdx instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_dPdx(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpDPdy instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpDPdy instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_dPdy(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpFwidth instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpFwidth instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_fwidth(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpDPdxFine instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpDPdxFine instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_dPdx_fine(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpDPdyFine instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpDPdyFine instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_dPdy_fine(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpFwidthFine instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpFwidthFine instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_fwidth_fine(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpDPdxCoarse instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpDPdxCoarse instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_dPdx_coarse(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpDPdyCoarse instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpDPdyCoarse instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_dPdy_coarse(Module& module, uint32_t result_type_id, uint32_t operand_id);

/**
 * @brief Create an OpFwidthCoarse instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpFwidthCoarse instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_fwidth_coarse(Module& module, uint32_t result_type_id, uint32_t operand_id);

// ── Control flow builders ──────────────────────────────────────────

/**
 * @brief Create an OpLoopMerge instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param merge_id ID of the merge block.
 * @param continuation_id ID of the continuation block.
 * @param loop_control Loop control mask.
 * @param condition_ids IDs of the loop conditions.
 * @return New OpLoopMerge instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_loop_merge(Module& module, uint32_t merge_id, uint32_t continuation_id,
                uint32_t loop_control,
                std::span<const uint32_t> condition_ids = {});

/**
 * @brief Create an OpSelectionMerge instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param merge_id ID of the merge block.
 * @param merge_control Merge control mask.
 * @return New OpSelectionMerge instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_selection_merge(Module& module, uint32_t merge_id, uint32_t merge_control);

/**
 * @brief Create an OpSwitch instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param selector_id ID of the selector.
 * @param false_label_id ID of the default target label.
 * @param pairs Vector of {value, target_label} pairs.
 * @return New OpSwitch instruction, or nullptr if no ID available.
 */
struct SwitchPair
{
    uint32_t value;
    uint32_t target_label;
};

/**
 * @brief Pair of {value_id, selector_label_id} for OpPhi incoming values.
 *
 * Each pair represents one incoming value from a predecessor basic block.
 * The selector_label_id is the label of the predecessor block.
 */
struct PhiIncomingPair
{
    uint32_t value_id;
    uint32_t selector_label_id;
};

std::unique_ptr<Instruction>
make_switch(Module& module, uint32_t selector_id, uint32_t false_label_id,
            std::span<const SwitchPair> pairs);

/**
 * @brief Create an OpPhi instruction.
 *
 * OpPhi is used to represent phi nodes in SPIR-V control flow, selecting
 * a value based on the predecessor block that transferred control.
 *
 * Word layout: [wc+opcode, result_id, result_type_id,
 *               value_1, sel_label_1, value_2, sel_label_2, ...]
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param incoming Vector of {value_id, selector_label_id} pairs — one per
 *                 predecessor basic block. Must not be empty.
 * @return New OpPhi instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_phi(Module& module, uint32_t result_type_id,
         std::span<const PhiIncomingPair> incoming);

/**
 * @brief Create an OpUnreachable instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpUnreachable instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_unreachable(Module& module);

/**
 * @brief Create an OpKill instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpKill instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_kill(Module& module);

/**
 * @brief Create an OpTerminateInvocation instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpTerminateInvocation instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_terminate_invocation(Module& module);

// ── Geometry shader emission ─────────────────────────────────────

/**
 * @brief Create an OpEmitVertex instruction.
 */
std::unique_ptr<Instruction>
make_emit_vertex(Module& module);

/**
 * @brief Create an OpEndPrimitive instruction.
 */
std::unique_ptr<Instruction>
make_end_primitive(Module& module);

/**
 * @brief Create an OpEmitStreamVertex instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param stream_id ID of the stream.
 * @return New OpEmitStreamVertex instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_emit_stream_vertex(Module& module, uint32_t stream_id);

/**
 * @brief Create an OpEndStreamPrimitive instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param stream_id ID of the stream.
 * @return New OpEndStreamPrimitive instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_end_stream_primitive(Module& module, uint32_t stream_id);

// ── Lifetime markers ───────────────────────────────────────────────

/**
 * @brief Create an OpLifetimeStart instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param object_id ID of the object.
 * @param size_id ID of the size (optional, use ~0u for unknown).
 * @return New OpLifetimeStart instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_lifetime_start(Module& module, uint32_t object_id, uint32_t size_id);

/**
 * @brief Create an OpLifetimeStop instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param object_id ID of the object.
 * @return New OpLifetimeStop instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_lifetime_stop(Module& module, uint32_t object_id);

// ── Memory barriers ────────────────────────────────────────────────

/**
 * @brief Create an OpMemoryBarrier instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param memory_semantics_id ID of the memory semantics.
 * @param access_scope Access scope enum value.
 * @return New OpMemoryBarrier instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_memory_barrier(Module& module, uint32_t memory_semantics_id,
                    spv::Scope access_scope);

/**
 * @brief Create an OpControlBarrier instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param execution_scope_id ID of the execution scope.
 * @param memory_scope_id ID of the memory scope.
 * @param depth Depth of the call chain.
 * @return New OpControlBarrier instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_control_barrier(Module& module, uint32_t execution_scope_id,
                     uint32_t memory_scope_id, uint32_t depth);

/**
 * @brief Create an OpCopyMemory instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param destination_id ID of the destination.
 * @param source_id ID of the source.
 * @return New OpCopyMemory instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_copy_memory(Module& module, uint32_t destination_id,
                 uint32_t source_id);

/**
 * @brief Create an OpCopyMemorySized instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param destination_id ID of the destination.
 * @param source_id ID of the source.
 * @param size_id ID of the size.
 * @return New OpCopyMemorySized instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_copy_memory_sized(Module& module, uint32_t destination_id,
                       uint32_t source_id, uint32_t size_id);

// ── Atomic builders ────────────────────────────────────────────────

/**
 * @brief Create an OpAtomicLoad instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @return New OpAtomicLoad instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_load(Module& module, uint32_t result_type_id, uint32_t target_id,
                 uint32_t scope_id, uint32_t semantics_id);

/**
 * @brief Create an OpAtomicStore instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @param value_id ID of the value to store.
 * @return New OpAtomicStore instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_store(Module& module, uint32_t target_id, uint32_t scope_id,
                  uint32_t semantics_id, uint32_t value_id);

/**
 * @brief Create an OpAtomicExchange instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @param value_id ID of the value to exchange.
 * @return New OpAtomicExchange instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_exchange(Module& module, uint32_t result_type_id,
                     uint32_t target_id, uint32_t scope_id,
                     uint32_t semantics_id, uint32_t value_id);

/**
 * @brief Create an OpAtomicCompareExchange instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param equal_scope_id ID of the equality scope.
 * @param unequal_scope_id ID of the inequality scope.
 * @param equal_semantics_id ID of the equal semantics.
 * @param unequal_semantics_id ID of the unequal semantics.
 * @param value_id ID of the value to compare.
 * @param mask_id ID of the value mask.
 * @return New OpAtomicCompareExchange instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_compare_exchange(
    Module& module, uint32_t result_type_id, uint32_t target_id,
    uint32_t equal_scope_id, uint32_t unequal_scope_id,
    uint32_t equal_semantics_id, uint32_t unequal_semantics_id,
    uint32_t value_id, uint32_t mask_id);

/**
 * @brief Create an OpAtomicCompareExchangeWeak instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param equal_scope_id ID of the equality scope.
 * @param unequal_scope_id ID of the inequality scope.
 * @param equal_semantics_id ID of the equal semantics.
 * @param unequal_semantics_id ID of the unequal semantics.
 * @param value_id ID of the value to compare.
 * @param mask_id ID of the value mask.
 * @return New OpAtomicCompareExchangeWeak instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_compare_exchange_weak(
    Module& module, uint32_t result_type_id, uint32_t target_id,
    uint32_t equal_scope_id, uint32_t unequal_scope_id,
    uint32_t equal_semantics_id, uint32_t unequal_semantics_id,
    uint32_t value_id, uint32_t mask_id);

/**
 * @brief Create an OpAtomicIIncrement instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @return New OpAtomicIIncrement instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_i_increment(Module& module, uint32_t result_type_id,
                        uint32_t target_id, uint32_t scope_id,
                        uint32_t semantics_id);

/**
 * @brief Create an OpAtomicIDecrement instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @return New OpAtomicIDecrement instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_i_decrement(Module& module, uint32_t result_type_id,
                        uint32_t target_id, uint32_t scope_id,
                        uint32_t semantics_id);

/**
 * @brief Create an OpAtomicIAdd instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @param value_id ID of the value.
 * @return New OpAtomicIAdd instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_i_add(Module& module, uint32_t result_type_id, uint32_t target_id,
                  uint32_t scope_id, uint32_t semantics_id,
                  uint32_t value_id);

/**
 * @brief Create an OpAtomicISub instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @param value_id ID of the value.
 * @return New OpAtomicISub instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_i_sub(Module& module, uint32_t result_type_id, uint32_t target_id,
                  uint32_t scope_id, uint32_t semantics_id,
                  uint32_t value_id);

/**
 * @brief Create an OpAtomicSMin instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @param value_id ID of the value.
 * @return New OpAtomicSMin instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_s_min(Module& module, uint32_t result_type_id, uint32_t target_id,
                  uint32_t scope_id, uint32_t semantics_id,
                  uint32_t value_id);

/**
 * @brief Create an OpAtomicUMin instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @param value_id ID of the value.
 * @return New OpAtomicUMin instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_u_min(Module& module, uint32_t result_type_id, uint32_t target_id,
                  uint32_t scope_id, uint32_t semantics_id,
                  uint32_t value_id);

/**
 * @brief Create an OpAtomicSMax instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @param value_id ID of the value.
 * @return New OpAtomicSMax instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_s_max(Module& module, uint32_t result_type_id, uint32_t target_id,
                  uint32_t scope_id, uint32_t semantics_id,
                  uint32_t value_id);

/**
 * @brief Create an OpAtomicUMax instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @param value_id ID of the value.
 * @return New OpAtomicUMax instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_u_max(Module& module, uint32_t result_type_id, uint32_t target_id,
                  uint32_t scope_id, uint32_t semantics_id,
                  uint32_t value_id);

/**
 * @brief Create an OpAtomicAnd instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @param value_id ID of the value.
 * @return New OpAtomicAnd instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_and(Module& module, uint32_t result_type_id, uint32_t target_id,
                uint32_t scope_id, uint32_t semantics_id, uint32_t value_id);

/**
 * @brief Create an OpAtomicOr instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @param value_id ID of the value.
 * @return New OpAtomicOr instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_or(Module& module, uint32_t result_type_id, uint32_t target_id,
               uint32_t scope_id, uint32_t semantics_id, uint32_t value_id);

/**
 * @brief Create an OpAtomicXor instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param target_id ID of the target.
 * @param scope_id ID of the scope.
 * @param semantics_id ID of the memory semantics.
 * @param value_id ID of the value.
 * @return New OpAtomicXor instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_atomic_xor(Module& module, uint32_t result_type_id, uint32_t target_id,
                uint32_t scope_id, uint32_t semantics_id, uint32_t value_id);

// ── Group Non-Uniform vote ─────────────────────────────────────────

/**
 * @brief Create an OpGroupNonUniformElect instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpGroupNonUniformElect instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_elect(Module& module);

/**
 * @brief Create an OpGroupNonUniformAll instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformAll instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_all(Module& module, uint32_t result_type_id,
                           uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformAny instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformAny instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_any(Module& module, uint32_t result_type_id,
                           uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformAllEqual instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformAllEqual instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_all_equal(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id);

// ── Group Non-Uniform broadcast ────────────────────────────────────

/**
 * @brief Create an OpGroupNonUniformBroadcast instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @param id_id ID of the ID operand.
 * @return New OpGroupNonUniformBroadcast instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_broadcast(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id, uint32_t id_id);

/**
 * @brief Create an OpGroupNonUniformBroadcastFirst instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformBroadcastFirst instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_broadcast_first(Module& module, uint32_t result_type_id,
                                       uint32_t operand_id);

// ── Group Non-Uniform ballot ───────────────────────────────────────

/**
 * @brief Create an OpGroupNonUniformBallot instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param predicate_id ID of the predicate.
 * @return New OpGroupNonUniformBallot instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_ballot(Module& module, uint32_t result_type_id,
                              uint32_t predicate_id);

/**
 * @brief Create an OpGroupNonUniformInverseBallot instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param ballot_id ID of the ballot.
 * @return New OpGroupNonUniformInverseBallot instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_inverse_ballot(Module& module, uint32_t result_type_id,
                                      uint32_t ballot_id);

/**
 * @brief Create an OpGroupNonUniformBallotBitExtract instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param ballot_id ID of the ballot.
 * @param bit_id ID of the bit index.
 * @return New OpGroupNonUniformBallotBitExtract instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_ballot_bit_extract(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t ballot_id,
                                          uint32_t bit_id);

// ── Group Non-Uniform reduce/scan ──────────────────────────────────

/**
 * @brief Create an OpGroupNonUniformReduce instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformReduce instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_reduce(Module& module, uint32_t result_type_id,
                              spv::GroupOperation group_op,
                              uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformInclusiveScan instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformInclusiveScan instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_inclusive_scan(Module& module, uint32_t result_type_id,
                                      spv::GroupOperation group_op,
                                      uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformExclusiveScan instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformExclusiveScan instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_exclusive_scan(Module& module, uint32_t result_type_id,
                                      spv::GroupOperation group_op,
                                      uint32_t operand_id);

// ── Group Non-Uniform shuffle ──────────────────────────────────────

/**
 * @brief Create an OpGroupNonUniformShuffle instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @param id_id ID of the ID operand.
 * @return New OpGroupNonUniformShuffle instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_shuffle(Module& module, uint32_t result_type_id,
                               uint32_t operand_id, uint32_t id_id);

/**
 * @brief Create an OpGroupNonUniformShuffleXor instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @param id_id ID of the ID operand.
 * @return New OpGroupNonUniformShuffleXor instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_shuffle_xor(Module& module, uint32_t result_type_id,
                                   uint32_t operand_id, uint32_t id_id);

/**
 * @brief Create an OpGroupNonUniformShuffleUp instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @param offset_id ID of the offset.
 * @return New OpGroupNonUniformShuffleUp instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_shuffle_up(Module& module, uint32_t result_type_id,
                                  uint32_t operand_id, uint32_t offset_id);

/**
 * @brief Create an OpGroupNonUniformShuffleDown instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @param offset_id ID of the offset.
 * @return New OpGroupNonUniformShuffleDown instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_shuffle_down(Module& module, uint32_t result_type_id,
                                    uint32_t operand_id, uint32_t offset_id);

// ── Group Non-Uniform arithmetic ───────────────────────────────────

/**
 * @brief Create an OpGroupNonUniformIAdd instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformIAdd instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_i_add(Module& module, uint32_t result_type_id,
                             spv::GroupOperation group_op,
                             uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformFAdd instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformFAdd instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_f_add(Module& module, uint32_t result_type_id,
                             spv::GroupOperation group_op,
                             uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformIMul instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformIMul instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_imul(Module& module, uint32_t result_type_id,
                            spv::GroupOperation group_op,
                            uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformFMul instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformFMul instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_fmul(Module& module, uint32_t result_type_id,
                            spv::GroupOperation group_op,
                            uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformSMin instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformSMin instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_s_min(Module& module, uint32_t result_type_id,
                             spv::GroupOperation group_op,
                             uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformUMin instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformUMin instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_u_min(Module& module, uint32_t result_type_id,
                             spv::GroupOperation group_op,
                             uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformFMin instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformFMin instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_fmin(Module& module, uint32_t result_type_id,
                            spv::GroupOperation group_op,
                            uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformSMax instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformSMax instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_s_max(Module& module, uint32_t result_type_id,
                             spv::GroupOperation group_op,
                             uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformUMax instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformUMax instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_u_max(Module& module, uint32_t result_type_id,
                             spv::GroupOperation group_op,
                             uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformFMax instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformFMax instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_fmax(Module& module, uint32_t result_type_id,
                            spv::GroupOperation group_op,
                            uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformBitwiseAnd instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformBitwiseAnd instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_bitwise_and(Module& module, uint32_t result_type_id,
                                   spv::GroupOperation group_op,
                                   uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformBitwiseOr instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformBitwiseOr instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_bitwise_or(Module& module, uint32_t result_type_id,
                                  spv::GroupOperation group_op,
                                  uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformBitwiseXor instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformBitwiseXor instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_bitwise_xor(Module& module, uint32_t result_type_id,
                                   spv::GroupOperation group_op,
                                   uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformLogicalAnd instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformLogicalAnd instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_logical_and(Module& module, uint32_t result_type_id,
                                   spv::GroupOperation group_op,
                                   uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformLogicalOr instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformLogicalOr instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_logical_or(Module& module, uint32_t result_type_id,
                                  spv::GroupOperation group_op,
                                  uint32_t operand_id);

/**
 * @brief Create an OpGroupNonUniformLogicalXor instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param group_op Group operation enum value.
 * @param operand_id ID of the operand.
 * @return New OpGroupNonUniformLogicalXor instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_logical_xor(Module& module, uint32_t result_type_id,
                                   spv::GroupOperation group_op,
                                   uint32_t operand_id);

// ── Memory model / entry point ─────────────────────────────────────

/**
 * @brief Create an OpMemoryModel instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param address_model_id ID of the address model type.
 * @param memory_model_id Memory model enum value.
 * @return New OpMemoryModel instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_memory_model(Module& module, uint32_t address_model_id,
                  spv::MemoryModel memory_model_id);

/**
 * @brief Create an OpEntryPoint instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param capabilities_id ID of the capabilities list.
 * @param entry_point_id ID of the entry point function.
 * @param name Entry point name (packed into words).
 * @param execution_mode_ids IDs of execution modes.
 * @return New OpEntryPoint instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_entry_point(Module& module, uint32_t capabilities_id,
                 uint32_t entry_point_id, std::string_view name,
                 std::span<const uint32_t> execution_mode_ids = {});

/**
 * @brief Create an OpExecutionModeId instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param entry_point_id ID of the entry point function.
 * @param mode_id Execution mode enum value.
 * @param operands Additional mode-specific operands.
 * @return New OpExecutionModeId instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_execution_mode_id(Module& module, uint32_t entry_point_id,
                       uint32_t mode_id,
                       std::span<const uint32_t> operands = {});

// ── Subgroup (Intel) ───────────────────────────────────────────────

/**
 * @brief Create an OpSubgroupMaskedBroadcastINTEL instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param value_id ID of the value.
 * @param mask_id ID of the mask.
 * @return New OpSubgroupMaskedBroadcastINTEL instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_subgroup_masked_broadcast_inTEL(Module& module, uint32_t result_type_id,
                                     uint32_t value_id, uint32_t mask_id);

// ── Pipes ──────────────────────────────────────────────────────────

/**
 * @brief Create an OpReadPipe instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param pipe_id ID of the pipe.
 * @param ptr_id ID of the pointer to the pipe storage.
 * @param flags_id ID of the read flags.
 * @return New OpReadPipe instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_read_pipe(Module& module, uint32_t result_type_id, uint32_t pipe_id,
               uint32_t ptr_id, uint32_t flags_id);

/**
 * @brief Create an OpWritePipe instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param pipe_id ID of the pipe.
 * @param ptr_id ID of the pointer to the pipe storage.
 * @param flags_id ID of the write flags.
 * @param value_id ID of the value to write.
 * @return New OpWritePipe instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_write_pipe(Module& module, uint32_t pipe_id, uint32_t ptr_id,
                uint32_t flags_id, uint32_t value_id);

/**
 * @brief Create an OpReservedReadPipe instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param pipe_id ID of the pipe.
 * @param flags_id ID of the read flags.
 * @param reserv_id ID of the reservation object.
 * @return New OpReservedReadPipe instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_reserved_read_pipe(Module& module, uint32_t result_type_id,
                        uint32_t pipe_id, uint32_t flags_id,
                        uint32_t reserv_id);

/**
 * @brief Create an OpReservedWritePipe instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param pipe_id ID of the pipe.
 * @param flags_id ID of the write flags.
 * @param reserv_id ID of the reservation object.
 * @param value_id ID of the value to write.
 * @return New OpReservedWritePipe instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_reserved_write_pipe(Module& module, uint32_t pipe_id, uint32_t flags_id,
                         uint32_t reserv_id, uint32_t value_id);

/**
 * @brief Create an OpReserveReadPipe instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param pipe_id ID of the pipe.
 * @param flags_id ID of the reserve flags.
 * @return New OpReserveReadPipe instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_reserve_read_pipe(Module& module, uint32_t result_type_id,
                       uint32_t pipe_id, uint32_t flags_id);

/**
 * @brief Create an OpReserveWritePipe instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param pipe_id ID of the pipe.
 * @param flags_id ID of the reserve flags.
 * @return New OpReserveWritePipe instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_reserve_write_pipe(Module& module, uint32_t pipe_id, uint32_t flags_id);

/**
 * @brief Create an OpCommitReadPipe instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param pipe_id ID of the pipe.
 * @param reserv_id ID of the reservation object.
 * @return New OpCommitReadPipe instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_commit_read_pipe(Module& module, uint32_t pipe_id, uint32_t reserv_id);

/**
 * @brief Create an OpCommitWritePipe instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param pipe_id ID of the pipe.
 * @param reserv_id ID of the reservation object.
 * @return New OpCommitWritePipe instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_commit_write_pipe(Module& module, uint32_t pipe_id, uint32_t reserv_id);

/**
 * @brief Create an OpIsReadPipeReserv instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param reserv_id ID of the reservation object.
 * @return New OpIsReadPipeReserv instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_is_read_pipe_reserv(Module& module, uint32_t result_type_id,
                         uint32_t reserv_id);

/**
 * @brief Create an OpIsWritePipeReserv instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param reserv_id ID of the reservation object.
 * @return New OpIsWritePipeReserv instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_is_write_pipe_reserv(Module& module, uint32_t result_type_id,
                          uint32_t reserv_id);

/**
 * @brief Create an OpReceivePipeSymbols instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param pipe_id ID of the pipe.
 * @param flags_id ID of the receive flags.
 * @param reserv_id ID of the reservation object.
 * @return New OpReceivePipeSymbols instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_receive_pipe_symbols(Module& module, uint32_t result_type_id,
                          uint32_t pipe_id, uint32_t flags_id,
                          uint32_t reserv_id);

/**
 * @brief Create an OpSendPipeSymbols instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param pipe_id ID of the pipe.
 * @param flags_id ID of the send flags.
 * @param reserv_id ID of the reservation object.
 * @return New OpSendPipeSymbols instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_send_pipe_symbols(Module& module, uint32_t pipe_id, uint32_t flags_id,
                       uint32_t reserv_id);

// ── Device Enqueue / Event ─────────────────────────────────────────

/**
 * @brief Create an OpEnqueueKernel instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the event result type.
 * @param queue_id ID of the command queue.
 * @param global_work_size_id ID of the global work size.
 * @param local_work_size_id ID of the local work size.
 * @param num_events Number of wait events.
 * @param wait_event_id ID of the wait events (or ~0u if none).
 * @param callback_func_id ID of the callback function.
 * @param callback_data_id ID of the callback data.
 * @param args_id ID of the arguments.
 * @param args_size_id ID of the arguments size.
 * @return New OpEnqueueKernel instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_enqueue_kernel(Module& module, uint32_t result_type_id, uint32_t queue_id,
                    uint32_t global_work_size_id, uint32_t local_work_size_id,
                    uint32_t num_events, uint32_t wait_event_id,
                    uint32_t callback_func_id, uint32_t callback_data_id,
                    uint32_t args_id, uint32_t args_size_id);

/**
 * @brief Create an OpFinishedKernel instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param kernel_event_id ID of the kernel event.
 * @return New OpFinishedKernel instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_finished_kernel(Module& module, uint32_t result_type_id,
                     uint32_t kernel_event_id);

/**
 * @brief Create an OpIsValidUserEvent instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the boolean result type.
 * @param event_id ID of the user event.
 * @return New OpIsValidUserEvent instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_is_valid_user_event(Module& module, uint32_t result_type_id,
                         uint32_t event_id);

/**
 * @brief Create an OpEvent instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the event type.
 * @param work_group_exec_status_id ID of the work group execution status.
 * @return New OpEvent instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_event(Module& module, uint32_t result_type_id,
           uint32_t work_group_exec_status_id);

// ── Named Barrier ──────────────────────────────────────────────────

/**
 * @brief Create an OpNamedBarrierWait instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param barrier_id ID of the named barrier.
 * @param bar_control Barrier control mask.
 * @return New OpNamedBarrierWait instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_named_barrier_wait(Module& module, uint32_t barrier_id,
                        uint32_t bar_control);

/**
 * @brief Create an OpNamedBarrierSignal instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param barrier_id ID of the named barrier.
 * @return New OpNamedBarrierSignal instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_named_barrier_signal(Module& module, uint32_t barrier_id);

// ── Image queries ──────────────────────────────────────────────────

/**
 * @brief Create an OpImageQueryFormat instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param image_id ID of the image.
 * @param sampled_id ID of the sampled type.
 * @return New OpImageQueryFormat instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_query_format(Module& module, uint32_t result_type_id,
                        uint32_t image_id, uint32_t sampled_id);

/**
 * @brief Create an OpImageQueryOrder instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param image_id ID of the image.
 * @return New OpImageQueryOrder instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_query_order(Module& module, uint32_t result_type_id,
                       uint32_t image_id);

/**
 * @brief Create an OpImageQuerySizeLod instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param image_id ID of the image.
 * @param lod_id ID of the level of detail.
 * @return New OpImageQuerySizeLod instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_query_size_lod(Module& module, uint32_t result_type_id,
                          uint32_t image_id, uint32_t lod_id);

/**
 * @brief Create an OpImageQuerySize instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param image_id ID of the image.
 * @return New OpImageQuerySize instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_query_size(Module& module, uint32_t result_type_id,
                      uint32_t image_id);

/**
 * @brief Create an OpImageQueryLod instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param sampled_img_id ID of the sampled image.
 * @param coords_id ID of the coordinates.
 * @return New OpImageQueryLod instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_query_lod(Module& module, uint32_t result_type_id,
                     uint32_t sampled_img_id, uint32_t coords_id);

/**
 * @brief Create an OpImageQueryLevels instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param sampled_img_id ID of the sampled image.
 * @return New OpImageQueryLevels instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_query_levels(Module& module, uint32_t result_type_id,
                        uint32_t sampled_img_id);

/**
 * @brief Create an OpImageQuerySamples instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param sampled_img_id ID of the sampled image.
 * @return New OpImageQuerySamples instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_query_samples(Module& module, uint32_t result_type_id,
                         uint32_t sampled_img_id);

// ── Layout / decoration group ──────────────────────────────────────

/**
 * @brief Create an OpLayout instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param target_id ID of the target to decorate.
 * @param layout_id ID of the layout.
 * @param mode Layout mode enum value.
 * @return New OpLayout instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_layout(Module& module, uint32_t target_id, uint32_t layout_id,
            spv::StorageClass mode);

/**
 * @brief Create an OpDecorationGroup instruction.
 *
 * @param module Module to allocate the result ID from.
 * @return New OpDecorationGroup instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_decoration_group(Module& module);

/**
 * @brief Create an OpGroupDecorate instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param group_id ID of the decoration group.
 * @param targets IDs of the targets to decorate.
 * @param decor Decoration kind.
 * @param operands Additional decoration operands.
 * @return New OpGroupDecorate instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_decorate(Module& module, uint32_t group_id,
                    std::span<const uint32_t> targets, spv::Decoration decor,
                    std::span<const uint32_t> operands = {});

/**
 * @brief Create an OpGroupMemberDecorate instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param group_id ID of the decoration group.
 * @param targets IDs of the target structs.
 * @param member_indices Member indices for each target.
 * @param decor Decoration kind.
 * @param operands Additional decoration operands.
 * @return New OpGroupMemberDecorate instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_group_member_decorate(Module& module, uint32_t group_id,
                           std::span<const uint32_t> targets,
                           std::span<const uint32_t> member_indices,
                           spv::Decoration decor,
                           std::span<const uint32_t> operands = {});

// ── ExtInst ────────────────────────────────────────────────────────

/**
 * @brief Create an OpExtInst instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param set_id ID of the extended instruction set.
 * @param instruction_id Instruction ID within the set.
 * @param operands Operand IDs.
 * @return New OpExtInst instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_extinst(Module& module, uint32_t result_type_id, uint32_t set_id,
             uint32_t instruction_id,
             std::span<const uint32_t> operands = {});

// ── Image read with offset / extensions ────────────────────────────

/**
 * @brief Create an OpImageReadOffset instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param image_id ID of the image.
 * @param coords_id ID of the coordinates.
 * @param offset_id ID of the offset.
 * @param lod_id ID of the level of detail (0 for no LOD).
 * @return New OpImageReadOffset instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_read_offset(Module& module, uint32_t result_type_id,
                       uint32_t image_id, uint32_t coords_id,
                       uint32_t offset_id, uint32_t lod_id = 0);

/**
 * @brief Create an OpImageSampleWeightedQCOM instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param image_id ID of the image.
 * @param coords_id ID of the coordinates.
 * @param sampler_id ID of the sampler.
 * @return New OpImageSampleWeightedQCOM instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_sample_weighted_qfoxVK(Module& module, uint32_t result_type_id,
                                  uint32_t image_id, uint32_t coords_id,
                                  uint32_t sampler_id);

/**
 * @brief Create an OpImageSampleLodOffsetQCOM instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param image_id ID of the image.
 * @param coords_id ID of the coordinates.
 * @param sampler_id ID of the sampler.
 * @param lod_id ID of the level of detail.
 * @return New OpImageSampleLodOffsetQCOM instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_image_sample_lod_offset_qfoxVK(Module& module, uint32_t result_type_id,
                                    uint32_t image_id, uint32_t coords_id,
                                    uint32_t sampler_id, uint32_t lod_id);

// ── SPV_EXT_arithmetic_shader_Bfloat16 ─────────────────────────────

/**
 * @brief Create an OpConversionBfloat16 instruction.
 *
 * @param module Module to allocate the result ID from.
 * @param result_type_id ID of the result type.
 * @param operand_id ID of the operand.
 * @return New OpConversionBfloat16 instruction, or nullptr if no ID available.
 */
std::unique_ptr<Instruction>
make_conversion_bfloat16(Module& module, uint32_t result_type_id,
                         uint32_t operand_id);


// Image sample LOD type enum
enum class ImageSampleLodType { Implicit, Explicit };

/**
 * @brief Create an OpFunctionEnd instruction (function terminator).
 */
std::unique_ptr<Instruction>
make_function_end(Module& module);

/**
 * @brief Create an OpFunctionCall instruction.
 * @param result_type_id Return type ID.
 * @param callee_id OpTypeFunction result ID.
 * @param args Argument IDs matching the callee's parameters.
 */
std::unique_ptr<Instruction>
make_function_call(Module& module, uint32_t result_type_id,
                   uint32_t callee_id, std::span<const uint32_t> args);

/**
 * @brief Create an OpImageSample* instruction (all LOD modes).
 */
std::unique_ptr<Instruction>
make_image_sample(Module& module, uint32_t result_type_id,
                  uint32_t sampled_image_id, uint32_t coords_id,
                  ImageSampleLodType lod_type, uint32_t lod_id,
                  uint32_t bias_id, uint32_t dref_id);

/**
 * @brief Create OpVectorExtractDynamic.
 */
std::unique_ptr<Instruction>
make_vector_extract_dynamic(Module& module, uint32_t result_type_id,
                            uint32_t vector_id, uint32_t index_id);

/**
 * @brief Create OpVectorInsertDynamic.
 */
std::unique_ptr<Instruction>
make_vector_insert_dynamic(Module& module, uint32_t result_type_id,
                           uint32_t vector_id, uint32_t component_id,
                           uint32_t index_id);

/**
 * @brief Create OpVectorShuffle.
 */
std::unique_ptr<Instruction>
make_vector_shuffle(Module& module, uint32_t result_type_id,
                    uint32_t vec1_id, uint32_t vec2_id,
                    std::span<const uint32_t> components);

/**
 * @brief Matrix × scalar.
 */
std::unique_ptr<Instruction>
make_matrix_times_scalar(Module& module, uint32_t result_type_id,
                         uint32_t matrix_id, uint32_t scalar_id);

/**
 * @brief Vector × matrix.
 */
std::unique_ptr<Instruction>
make_vector_times_matrix(Module& module, uint32_t result_type_id,
                         uint32_t vector_id, uint32_t matrix_id);

/**
 * @brief Matrix × vector.
 */
std::unique_ptr<Instruction>
make_matrix_times_vector(Module& module, uint32_t result_type_id,
                         uint32_t matrix_id, uint32_t vector_id);

/**
 * @brief Matrix × matrix.
 */
std::unique_ptr<Instruction>
make_matrix_times_matrix(Module& module, uint32_t result_type_id,
                         uint32_t lhs_id, uint32_t rhs_id);

/**
 * @brief Pipe query: GetNumPipePackets.
 */
std::unique_ptr<Instruction>
make_get_num_pipe_packets(Module& module, uint32_t result_type_id,
                          uint32_t pipe_id);

/**
 * @brief Pipe query: GetMaxPipePackets.
 */
std::unique_ptr<Instruction>
make_get_max_pipe_packets(Module& module, uint32_t result_type_id,
                          uint32_t pipe_id);

/**
 * @brief Group pipe reserve: OpGroupReserveReadPipePackets / OpGroupReserveWritePipePackets.
 */
std::unique_ptr<Instruction>
make_group_reserve_pipe_packets(Module& module, uint32_t result_type_id,
                                uint32_t pipe_id, uint32_t flags_id,
                                spv::Op opcode);

/**
 * @brief Group pipe commit: OpGroupCommitReadPipe / OpGroupCommitWritePipe.
 */
std::unique_ptr<Instruction>
make_group_commit_pipe(Module& module, uint32_t result_type_id,
                       uint32_t pipe_id, uint32_t reserv_id,
                       spv::Op opcode);

/**
 * @brief Create OpCreatePipeFromPipeStorage.
 */
std::unique_ptr<Instruction>
make_create_pipe_from_pipe_storage(Module& module, uint32_t result_type_id,
                                   uint32_t pipe_storage_id,
                                   uint32_t constant_id);

/**
 * @brief Create OpGetKernelLocalSizeForSubgroupCount.
 */
std::unique_ptr<Instruction>
make_get_kernel_local_size_for_subgroup_count(Module& module,
                                              uint32_t result_type_id,
                                              uint32_t execution_mode_id,
                                              uint32_t local_size_id,
                                              uint32_t subgroup_count_id);

/**
 * @brief Create OpGetKernelMaxNumSubgroups.
 */
std::unique_ptr<Instruction>
make_get_kernel_max_num_subgroups(Module& module, uint32_t result_type_id,
                                  uint32_t execution_mode_id);

/**
 * @brief Create OpBuildNDRange.
 */
std::unique_ptr<Instruction>
make_build_n_d_range(Module& module, uint32_t result_type_id,
                     uint32_t global_size_id, uint32_t local_size_id,
                     uint32_t global_offset_id);

/**
 * @brief Create OpGetDefaultQueue.
 */
std::unique_ptr<Instruction>
make_get_default_queue(Module& module, uint32_t result_type_id);

/**
 * @brief Create OpGroupWaitEvents.
 */
std::unique_ptr<Instruction>
make_group_wait_events(Module& module, uint32_t num_events_id,
                       std::span<const uint32_t> event_ids);

/**
 * @brief Create OpGroupAsyncCopy.
 */
std::unique_ptr<Instruction>
make_group_async_copy(Module& module, uint32_t result_type_id,
                      uint32_t dest_id, uint32_t src_id,
                      uint32_t num_elements_id, uint32_t stride_id,
                      uint32_t event_id);

/**
 * @brief Create OpDemoteToHelperInvocation.
 */
std::unique_ptr<Instruction>
make_demote_to_helper_invocation(Module& module);

/**
 * @brief Create OpCopyLogical.
 */
std::unique_ptr<Instruction>
make_copy_logical(Module& module, uint32_t result_type_id,
                  uint32_t operand_id);

/**
 * @brief Create OpPtrEqual / OpPtrNotEqual / OpPtrDiff.
 */
std::unique_ptr<Instruction>
make_ptr_equal(Module& module, uint32_t result_type_id,
               uint32_t ptr1_id, uint32_t ptr2_id);
std::unique_ptr<Instruction>
make_ptr_not_equal(Module& module, uint32_t result_type_id,
                   uint32_t ptr1_id, uint32_t ptr2_id);
std::unique_ptr<Instruction>
make_ptr_diff(Module& module, uint32_t result_type_id,
              uint32_t ptr1_id, uint32_t ptr2_id);

/**
 * @brief Create OpLessOrGreater / OpOrdered / OpUnordered.
 */
std::unique_ptr<Instruction>
make_less_or_greater(Module& module, uint32_t result_type_id,
                     uint32_t lhs_id, uint32_t rhs_id);
std::unique_ptr<Instruction>
make_ordered(Module& module, uint32_t result_type_id,
             uint32_t lhs_id, uint32_t rhs_id);
std::unique_ptr<Instruction>
make_unordered(Module& module, uint32_t result_type_id,
               uint32_t lhs_id, uint32_t rhs_id);

/**
 * @brief Create OpQuantizeToF16.
 */
std::unique_ptr<Instruction>
make_quantize_to_f16(Module& module, uint32_t result_type_id,
                     uint32_t operand_id);

/**
 * @brief Create OpSatConvertSToU / OpSatConvertUToS.
 */
std::unique_ptr<Instruction>
make_sat_convert(Module& module, spv::Op opcode, uint32_t result_type_id,
                 uint32_t operand_id);

/**
 * @brief Create OpSRem / OpSMod / OpFRem / OpFMod.
 */
std::unique_ptr<Instruction>
make_modulo(Module& module, spv::Op opcode, uint32_t result_type_id,
            uint32_t lhs_id, uint32_t rhs_id);

/**
 * @brief Create OpGenericPtrMemSemantics.
 */
std::unique_ptr<Instruction>
make_generic_ptr_mem_semantics(Module& module, uint32_t result_type_id,
                               uint32_t ptr_id);

/**
 * @brief Create OpInBoundsPtrAccessChain.
 */
std::unique_ptr<Instruction>
make_in_bounds_ptr_access_chain(Module& module, uint32_t result_type_id,
                                uint32_t base_id,
                                std::span<const uint32_t> indices);

/**
 * @brief Create OpModuleProcessed.
 */
std::unique_ptr<Instruction>
make_module_processed(Module& module, uint32_t string_id);

/**
 * @brief Create OpDecorateId.
 */
std::unique_ptr<Instruction>
make_decoration_id(Module& module, uint32_t target_id, spv::Decoration decor,
                   uint32_t id_operand);

/**
 * @brief Create OpConstantPipeStorage.
 */
std::unique_ptr<Instruction>
make_constant_pipe_storage(Module& module, uint32_t result_type_id,
                           uint32_t constants_id, uint32_t flags);

/**
 * @brief Create OpSizeOf.
 */
std::unique_ptr<Instruction>
make_size_of(Module& module, uint32_t result_type_id, uint32_t pointer_id);

/**
 * @brief Create OpGroupNonUniformQuadBroadcast.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_quad_broadcast(Module& module, uint32_t result_type_id,
                                      uint32_t operand_id, uint32_t id_id);

/**
 * @brief Create OpGroupNonUniformQuadSwap.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_quad_swap(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id);

/**
 * @brief Create OpGroupNonUniformBallotBitCount.
 */
std::unique_ptr<Instruction>
make_group_non_uniform_ballot_count(Module& module, uint32_t result_type_id,
                                    uint32_t ballot_id, uint32_t bit_id);

// ── Dot products (Intel DOT) ───────────────────────────────────────
std::unique_ptr<Instruction>
make_dot(Module& module, uint32_t result_type_id,
         uint32_t lhs_id, uint32_t rhs_id);
std::unique_ptr<Instruction>
make_sdott(Module& module, uint32_t result_type_id,
           uint32_t lhs_id, uint32_t rhs_id);
std::unique_ptr<Instruction>
make_udott(Module& module, uint32_t result_type_id,
           uint32_t lhs_id, uint32_t rhs_id);
std::unique_ptr<Instruction>
make_sudott(Module& module, uint32_t result_type_id,
            uint32_t lhs_id, uint32_t rhs_id);
std::unique_ptr<Instruction>
make_sdott_acc_sat(Module& module, uint32_t result_type_id,
                   uint32_t lhs_id, uint32_t rhs_id,
                   uint32_t acc_id);
std::unique_ptr<Instruction>
make_udott_acc_sat(Module& module, uint32_t result_type_id,
                   uint32_t lhs_id, uint32_t rhs_id,
                   uint32_t acc_id);
std::unique_ptr<Instruction>
make_sudott_acc_sat(Module& module, uint32_t result_type_id,
                    uint32_t lhs_id, uint32_t rhs_id,
                    uint32_t acc_id);

// ── Integer arithmetic ─────────────────────────────────────────────
std::unique_ptr<Instruction>
make_udiv(Module& module, uint32_t result_type_id,
          uint32_t lhs_id, uint32_t rhs_id);
std::unique_ptr<Instruction>
make_srem(Module& module, uint32_t result_type_id,
          uint32_t lhs_id, uint32_t rhs_id);
std::unique_ptr<Instruction>
make_smod(Module& module, uint32_t result_type_id,
          uint32_t lhs_id, uint32_t rhs_id);

// ── Logical any/all ────────────────────────────────────────────────
std::unique_ptr<Instruction>
make_any(Module& module, uint32_t result_type_id,
         uint32_t operand_id);
std::unique_ptr<Instruction>
make_all(Module& module, uint32_t result_type_id,
         uint32_t operand_id);

// ── Atomic flags ───────────────────────────────────────────────────
std::unique_ptr<Instruction>
make_atomic_flag_test_and_set(Module& module,
                              uint32_t result_type_id,
                              uint32_t target_id,
                              uint32_t scope_id);
std::unique_ptr<Instruction>
make_atomic_flag_clear(Module& module,
                       uint32_t result_type_id,
                       uint32_t target_id,
                       uint32_t scope_id,
                       uint32_t mask_id);

// ── Signed comparisons ─────────────────────────────────────────────
std::unique_ptr<Instruction>
make_sgreater_than(Module& module, uint32_t result_type_id,
                   uint32_t lhs_id, uint32_t rhs_id);
std::unique_ptr<Instruction>
make_sgreater_than_equal(Module& module, uint32_t result_type_id,
                         uint32_t lhs_id, uint32_t rhs_id);
std::unique_ptr<Instruction>
make_sless_than(Module& module, uint32_t result_type_id,
                uint32_t lhs_id, uint32_t rhs_id);
std::unique_ptr<Instruction>
make_sless_than_equal(Module& module, uint32_t result_type_id,
                      uint32_t lhs_id, uint32_t rhs_id);

// ── Convert: QuantizeToF16, SatConvert ─────────────────────────────
std::unique_ptr<Instruction>
make_quantize_to_f16(Module& module, uint32_t result_type_id,
                     uint32_t operand_id);
std::unique_ptr<Instruction>
make_sat_convert_sto_u(Module& module, uint32_t result_type_id,
                       uint32_t operand_id);
std::unique_ptr<Instruction>
make_sat_convert_uto_s(Module& module, uint32_t result_type_id,
                       uint32_t operand_id);

// ── CopyObject, Undef, Not ─────────────────────────────────────────
std::unique_ptr<Instruction>
make_copy_object(Module& module, uint32_t result_type_id,
                 uint32_t operand_id);
std::unique_ptr<Instruction>
make_undef(Module& module, uint32_t result_type_id);
std::unique_ptr<Instruction>
make_not(Module& module, uint32_t result_type_id,
         uint32_t operand_id);

// ── Transpose, VectorTimesScalar, OuterProduct ─────────────────────
std::unique_ptr<Instruction>
make_transpose(Module& module, uint32_t result_type_id,
               uint32_t operand_id);
std::unique_ptr<Instruction>
make_vector_times_scalar(Module& module, uint32_t result_type_id,
                         uint32_t vector_id,
                         uint32_t scalar_id);
std::unique_ptr<Instruction>
make_outer_product(Module& module, uint32_t result_type_id,
                   uint32_t lhs_id, uint32_t rhs_id);

// ── Source / Debug ─────────────────────────────────────────────────
std::unique_ptr<Instruction>
make_source(Module& module, uint32_t result_type_id,
            uint32_t string_id);
std::unique_ptr<Instruction>
make_name(Module& module, uint32_t target_id,
          uint32_t string_id);
std::unique_ptr<Instruction>
make_string(Module& module, uint32_t string_id);
std::unique_ptr<Instruction>
make_line(Module& module, uint32_t result_type_id,
          uint32_t line_id, uint32_t column_id);
std::unique_ptr<Instruction>
make_no_line(Module& module);
std::unique_ptr<Instruction>
make_extension(Module& module, uint32_t string_id);
std::unique_ptr<Instruction>
make_extinst_import(Module& module, uint32_t string_id);
std::unique_ptr<Instruction>
make_extinst(Module& module, uint32_t result_type_id,
             uint32_t set_id, uint32_t instruction_id,
             std::span<const uint32_t> operands);

// ── TypeVoid ───────────────────────────────────────────────────────
std::unique_ptr<Instruction>
make_type_void(Module& module);

// ── NamedBarriers ──────────────────────────────────────────────────
std::unique_ptr<Instruction>
make_named_barrier_initialize(Module& module,
                              uint32_t result_type_id,
                              uint32_t barrier_id,
                              uint32_t exec_scope_id,
                              uint32_t local_size_id);
std::unique_ptr<Instruction>
make_memory_named_barrier(Module& module,
                          uint32_t result_type_id,
                          uint32_t barrier_id,
                          uint32_t exec_scope_id,
                          uint32_t memory_semantics_id);

// ── IsValidReserveId ───────────────────────────────────────────────
std::unique_ptr<Instruction>
make_is_valid_reserve_id(Module& module,
                         uint32_t result_type_id,
                         uint32_t pipe_storage_id);

// ── Function / FunctionParameter ───────────────────────────────────
std::unique_ptr<Instruction>
make_function(Module& module, uint32_t result_type_id,
              uint32_t function_type_id,
              uint32_t linkage_type_id);
std::unique_ptr<Instruction>
make_function_parameter(Module& module,
                        uint32_t result_type_id);

// ── Group operations (OpGroup*) ──────────────────────────────────────
std::unique_ptr<Instruction>
make_group_all(Module& module, uint32_t result_type_id,
               uint32_t operand_id);
std::unique_ptr<Instruction>
make_group_any(Module& module, uint32_t result_type_id,
               uint32_t operand_id);
std::unique_ptr<Instruction>
make_group_broadcast(Module& module, uint32_t result_type_id,
                     uint32_t operand_id, uint32_t id_id,
                     uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_i_add(Module& module, uint32_t result_type_id,
                 uint32_t operand_id, uint32_t group_id,
                 uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_f_add(Module& module, uint32_t result_type_id,
                 uint32_t operand_id, uint32_t group_id,
                 uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_fmin(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_um_in(Module& module, uint32_t result_type_id,
                 uint32_t operand_id, uint32_t group_id,
                 uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_smin(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_umax(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_smax(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_f_max(Module& module, uint32_t result_type_id,
                 uint32_t operand_id, uint32_t group_id,
                 uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_imul(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_fmul(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_i_and(Module& module, uint32_t result_type_id,
                 uint32_t operand_id, uint32_t group_id,
                 uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_i_or(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_i_xor(Module& module, uint32_t result_type_id,
                 uint32_t operand_id, uint32_t group_id,
                 uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_logical_and(Module& module, uint32_t result_type_id,
                       uint32_t operand_id, uint32_t group_id,
                       uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_logical_or(Module& module, uint32_t result_type_id,
                      uint32_t operand_id, uint32_t group_id,
                      uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_logical_xor(Module& module, uint32_t result_type_id,
                       uint32_t operand_id, uint32_t group_id,
                       uint32_t scope_id);

// ── Decorations ──────────────────────────────────────────────────────
// ── BitFieldUExtract ─────────────────────────────────────────────────
std::unique_ptr<Instruction>
make_bit_field_uextract(Module& module, uint32_t result_type_id,
                        uint32_t base_id, uint32_t offset_id,
                        uint32_t count_id);

// ── SpecConstantTrue/False ───────────────────────────────────────────
std::unique_ptr<Instruction>
make_spec_constant_true(Module& module, uint32_t result_type_id);
std::unique_ptr<Instruction>
make_spec_constant_false(Module& module, uint32_t result_type_id);

// ── Pipe/Enqueue ─────────────────────────────────────────────────────
std::unique_ptr<Instruction>
make_reserve_read_pipe_packets(Module& module, uint32_t result_type_id,
                               uint32_t pipe_storage_id,
                               uint32_t dim_id, uint32_t packed_dims_id);
std::unique_ptr<Instruction>
make_reserve_write_pipe_packets(Module& module, uint32_t result_type_id,
                                uint32_t pipe_storage_id,
                                uint32_t dim_id, uint32_t packed_dims_id);
std::unique_ptr<Instruction>
make_group_commit_read_pipe(Module& module,
                            uint32_t pipe_storage_id,
                            uint32_t group_id,
                            uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_commit_write_pipe(Module& module,
                             uint32_t pipe_storage_id,
                             uint32_t group_id,
                             uint32_t scope_id);
std::unique_ptr<Instruction>
make_enqueue_marker(Module& module, uint32_t result_type_id,
                    uint32_t event_setup_id, uint32_t queue_id,
                    uint32_t work_dim_id, uint32_t global_offset_id,
                    uint32_t global_work_offset_id,
                    uint32_t global_work_size_id,
                    uint32_t local_work_size_id,
                    uint32_t num_events_id,
                    uint32_t events_ptr_id);

// ── Source/Debug continuations ───────────────────────────────────────
std::unique_ptr<Instruction>
make_source_continued(Module& module,
                      std::span<const uint32_t> fragment);
std::unique_ptr<Instruction>
make_source_extension(Module& module, uint32_t string_id);

// ── Sparse image sampling ──────────────────────────────────────────
std::unique_ptr<Instruction>
make_image_sparse_sample_implicit_lod(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t sampled_img_id,
                                      uint32_t coords_id);
std::unique_ptr<Instruction>
make_image_sparse_sample_explicit_lod(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t sampled_img_id,
                                      uint32_t coords_id,
                                      uint32_t sampler_id,
                                      uint32_t sample_or_lod_id);
std::unique_ptr<Instruction>
make_image_sparse_sample_dref_implicit_lod(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t sampled_img_id,
                                           uint32_t coords_id,
                                           uint32_t dref_id);
std::unique_ptr<Instruction>
make_image_sparse_sample_dref_explicit_lod(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t sampled_img_id,
                                           uint32_t coords_id,
                                           uint32_t sampler_id,
                                           uint32_t sample_or_lod_id,
                                           uint32_t dref_id);
std::unique_ptr<Instruction>
make_image_sparse_sample_proj_implicit_lod(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t sampled_img_id,
                                           uint32_t coords_id);
std::unique_ptr<Instruction>
make_image_sparse_sample_proj_explicit_lod(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t sampled_img_id,
                                           uint32_t coords_id,
                                           uint32_t sampler_id,
                                           uint32_t sample_or_lod_id);
std::unique_ptr<Instruction>
make_image_sparse_sample_proj_dref_implicit_lod(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t sampled_img_id,
                                                uint32_t coords_id,
                                                uint32_t dref_id);
std::unique_ptr<Instruction>
make_image_sparse_sample_proj_dref_explicit_lod(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t sampled_img_id,
                                                uint32_t coords_id,
                                                uint32_t sampler_id,
                                                uint32_t sample_or_lod_id,
                                                uint32_t dref_id);
std::unique_ptr<Instruction>
make_image_sparse_fetch(Module& module, uint32_t result_type_id,
                        uint32_t sampled_img_id, uint32_t coords_id,
                        uint32_t lod_id);
std::unique_ptr<Instruction>
make_image_sparse_gather(Module& module, uint32_t result_type_id,
                         uint32_t sampled_img_id, uint32_t coords_id,
                         uint32_t component_id, uint32_t offset_id);
std::unique_ptr<Instruction>
make_image_sparse_dref_gather(Module& module, uint32_t result_type_id,
                              uint32_t sampled_img_id, uint32_t coords_id,
                              uint32_t dref_id, uint32_t offset_id);
std::unique_ptr<Instruction>
make_image_sparse_texels_resident(Module& module, uint32_t result_type_id,
                                  uint32_t operand_id);
std::unique_ptr<Instruction>
make_image_sparse_read(Module& module, uint32_t result_type_id,
                       uint32_t image_id, uint32_t coords_id,
                       uint32_t sample_or_lod_id);

// ── Non-sparse image Dref/Proj sampling ────────────────────────────
std::unique_ptr<Instruction>
make_image_sample_dref_implicit_lod(Module& module,
                                    uint32_t result_type_id,
                                    uint32_t sampled_img_id,
                                    uint32_t coords_id,
                                    uint32_t dref_id);
std::unique_ptr<Instruction>
make_image_sample_dref_explicit_lod(Module& module,
                                    uint32_t result_type_id,
                                    uint32_t sampled_img_id,
                                    uint32_t coords_id,
                                    uint32_t sampler_id,
                                    uint32_t sample_or_lod_id,
                                    uint32_t dref_id);
std::unique_ptr<Instruction>
make_image_sample_proj_implicit_lod(Module& module,
                                    uint32_t result_type_id,
                                    uint32_t sampled_img_id,
                                    uint32_t coords_id);
std::unique_ptr<Instruction>
make_image_sample_proj_explicit_lod(Module& module,
                                    uint32_t result_type_id,
                                    uint32_t sampled_img_id,
                                    uint32_t coords_id,
                                    uint32_t sampler_id,
                                    uint32_t sample_or_lod_id);
std::unique_ptr<Instruction>
make_image_sample_proj_dref_implicit_lod(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t sampled_img_id,
                                         uint32_t coords_id,
                                         uint32_t dref_id);
std::unique_ptr<Instruction>
make_image_sample_proj_dref_explicit_lod(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t sampled_img_id,
                                         uint32_t coords_id,
                                         uint32_t sampler_id,
                                         uint32_t sample_or_lod_id,
                                         uint32_t dref_id);

// ── GroupWaitEvents / GroupAsyncCopy ───────────────────────────────
std::unique_ptr<Instruction>
make_group_wait_events(Module& module,
                       uint32_t num_events_id,
                       uint32_t events_ptr_id);
std::unique_ptr<Instruction>
make_group_async_copy(Module& module, uint32_t result_type_id,
                      uint32_t event_setup_id, uint32_t event_id,
                      uint32_t queue_id, uint32_t work_dim_id,
                      uint32_t global_offset_id,
                      uint32_t global_work_offset_id,
                      uint32_t global_work_size_id,
                      uint32_t local_work_size_id,
                      uint32_t num_events_id,
                      uint32_t events_ptr_id);

// ── Event ops ──────────────────────────────────────────────────────
std::unique_ptr<Instruction>
make_retain_event(Module& module, uint32_t result_type_id,
                  uint32_t event_id);
std::unique_ptr<Instruction>
make_release_event(Module& module, uint32_t result_type_id,
                   uint32_t event_id);
std::unique_ptr<Instruction>
make_create_user_event(Module& module, uint32_t result_type_id);
std::unique_ptr<Instruction>
make_is_valid_event(Module& module, uint32_t result_type_id,
                    uint32_t event_id);
std::unique_ptr<Instruction>
make_set_user_event_status(Module& module, uint32_t event_id,
                           uint32_t exec_scope_id, uint32_t status_id);
std::unique_ptr<Instruction>
make_capture_event_profiling_info(Module& module, uint32_t event_id,
                                  uint32_t profiling_info_id);

// ── Group/NonUniform BallotFindLSB/MSB ─────────────────────────────
std::unique_ptr<Instruction>
make_group_non_uniform_ballot_find_lsb(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t ballot_id,
                                       uint32_t bit_id);
std::unique_ptr<Instruction>
make_group_non_uniform_ballot_find_msb(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t ballot_id,
                                       uint32_t bit_id);

// ── Extension: NonUniformAMD (8) ───────────────────────────────────
std::unique_ptr<Instruction>
make_group_non_uniform_amd_i_add(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id, uint32_t group_id,
                                 uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_non_uniform_amd_f_add(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id, uint32_t group_id,
                                 uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_non_uniform_amd_fmin(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_non_uniform_amd_umin(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_non_uniform_amd_smin(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_non_uniform_amd_fmax(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_non_uniform_amd_umax(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id);
std::unique_ptr<Instruction>
make_group_non_uniform_amd_smax(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id);

// ── Extension: VALVE (3) ─────────────────────────────────────────
std::unique_ptr<Instruction>
make_f_dot2_mix_acc32_valve(Module& module, uint32_t result_type_id,
                            uint32_t a_id, uint32_t b_id, uint32_t c_id);
std::unique_ptr<Instruction>
make_f_dot2_mix_acc16_valve(Module& module, uint32_t result_type_id,
                            uint32_t a_id, uint32_t b_id, uint32_t c_id);
std::unique_ptr<Instruction>
make_f_dot4_mix_acc32_valve(Module& module, uint32_t result_type_id,
                            uint32_t a_id, uint32_t b_id, uint32_t c_id);

// ── Extension: GOOGLE (2) ────────────────────────────────────────
std::unique_ptr<Instruction>
make_decoration_string_google(Module& module, uint32_t target_id,
                              uint32_t decoration, uint32_t string_id);
std::unique_ptr<Instruction>
make_member_decoration_string_google(Module& module, uint32_t struct_id,
                                     uint32_t member_id, uint32_t decoration,
                                     uint32_t string_id);

// ── Extension: QCOM ──────────────────────────────────────────────
std::unique_ptr<Instruction>
make_image_box_filter_qcom(Module& module, uint32_t result_type_id,
                           uint32_t sampled_img_id, uint32_t coords_id,
                           uint32_t component_id, uint32_t size_id);
std::unique_ptr<Instruction>
make_image_block_match_ssd_qcom(Module& module, uint32_t result_type_id,
                                uint32_t sampled_img_id, uint32_t coords_id,
                                uint32_t component_id,
                                uint32_t window_size_id,
                                uint32_t block_size_id, uint32_t offset_id);
std::unique_ptr<Instruction>
make_image_block_match_sad_qcom(Module& module, uint32_t result_type_id,
                                uint32_t sampled_img_id, uint32_t coords_id,
                                uint32_t component_id,
                                uint32_t window_size_id,
                                uint32_t block_size_id, uint32_t offset_id);
std::unique_ptr<Instruction>
make_image_block_match_window_ssd_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t sampled_img_id, uint32_t coords_id,
                                       uint32_t component_id,
                                       uint32_t window_size_id,
                                       uint32_t block_size_id,
                                       uint32_t offset_id);
std::unique_ptr<Instruction>
make_image_block_match_window_sad_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t sampled_img_id, uint32_t coords_id,
                                       uint32_t component_id,
                                       uint32_t window_size_id,
                                       uint32_t block_size_id,
                                       uint32_t offset_id);
std::unique_ptr<Instruction>
make_image_block_match_gather_ssd_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t sampled_img_id, uint32_t coords_id,
                                       uint32_t component_id,
                                       uint32_t window_size_id,
                                       uint32_t block_size_id,
                                       uint32_t offset_id);
std::unique_ptr<Instruction>
make_image_block_match_gather_sad_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t sampled_img_id, uint32_t coords_id,
                                       uint32_t component_id,
                                       uint32_t window_size_id,
                                       uint32_t block_size_id,
                                       uint32_t offset_id);
std::unique_ptr<Instruction>
make_bfloat16_mul_add_qcom(Module& module, uint32_t result_type_id,
                           uint32_t a_id, uint32_t b_id, uint32_t c_id);
std::unique_ptr<Instruction>
make_image_vector_read_qcom(Module& module, uint32_t result_type_id,
                            uint32_t sampled_img_id, uint32_t coords_id,
                            uint32_t component_id);
std::unique_ptr<Instruction>
make_image_vector_write_qcom(Module& module, uint32_t sampled_img_id,
                             uint32_t coords_id, uint32_t component_id,
                             uint32_t value_id);
std::unique_ptr<Instruction>
make_bit_cast_array_qcom(Module& module, uint32_t result_type_id,
                         uint32_t source_id);
std::unique_ptr<Instruction>
make_extract_sub_array_qcom(Module& module, uint32_t result_type_id,
                            uint32_t src_id, uint32_t lsb_id);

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

// ── Extension: QCOM (CoopMat + ImageGather) ──────────────────────
std::unique_ptr<Instruction>
make_composite_construct_coop_mat_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t source_array_id);
std::unique_ptr<Instruction>
make_composite_extract_coop_mat_qcom(Module& module,
                                     uint32_t result_type_id,
                                     uint32_t source_matrix_id);
std::unique_ptr<Instruction>
make_image_gather_qcom(Module& module, uint32_t result_type_id,
                       uint32_t sampled_img_id, uint32_t coords_id,
                       uint32_t component_id, uint32_t mode_id,
                       uint32_t image_operands_mask,
                       std::span<const uint32_t> image_operands);

// ── Extension: AMDX (Node Payloads + MLA) ────────────────────────
std::unique_ptr<Instruction>
make_type_node_payload_array_amdx(Module& module, uint32_t result_id,
                                  uint32_t payload_type_id);
std::unique_ptr<Instruction>
make_allocate_node_payloads_amdx(Module& module, uint32_t result_type_id,
                                 uint32_t visibility_scope_id,
                                 uint32_t payload_count_id,
                                 uint32_t node_index_id);
std::unique_ptr<Instruction>
make_enqueue_node_payloads_amdx(Module& module, uint32_t payload_array_id);
std::unique_ptr<Instruction>
make_finish_writing_node_payload_amdx(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t payload_id);
std::unique_ptr<Instruction>
make_node_payload_array_length_amdx(Module& module, uint32_t result_type_id,
                                    uint32_t payload_array_id);
std::unique_ptr<Instruction>
make_is_node_payload_valid_amdx(Module& module, uint32_t result_type_id,
                                uint32_t payload_type_id,
                                uint32_t node_index_id);
std::unique_ptr<Instruction>
make_constant_string_amdx(Module& module, const std::string& string_value);
std::unique_ptr<Instruction>
make_spec_constant_string_amdx(Module& module, const std::string& string_value);

// ── Extension: AMDX (At-Level Ray Query Getters) ─────────────────
std::unique_ptr<Instruction>
make_get_instance_custom_index_at_level_amdx(Module& module,
                                             uint32_t result_type_id,
                                             uint32_t level_id);
std::unique_ptr<Instruction>
make_get_instance_id_at_level_amdx(Module& module, uint32_t result_type_id,
                                   uint32_t level_id);
std::unique_ptr<Instruction>
make_get_object_to_world_at_level_amdx(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t level_id);
std::unique_ptr<Instruction>
make_get_world_to_object_at_level_amdx(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t level_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_instance_level_amdx(Module& module,
                                                    uint32_t result_type_id,
                                                    uint32_t ray_query_id,
                                                    uint32_t intersection_id,
                                                    uint32_t level_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_instance_custom_index_at_level_amdx(
    Module& module, uint32_t result_type_id, uint32_t ray_query_id,
    uint32_t intersection_id, uint32_t level_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_instance_id_at_level_amdx(Module& module,
                                                          uint32_t result_type_id,
                                                          uint32_t ray_query_id,
                                                          uint32_t intersection_id,
                                                          uint32_t level_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_object_to_world_at_level_amdx(
    Module& module, uint32_t result_type_id, uint32_t ray_query_id,
    uint32_t intersection_id, uint32_t level_id);
std::unique_ptr<Instruction>
make_ray_query_get_intersection_world_to_object_at_level_amdx(
    Module& module, uint32_t result_type_id, uint32_t ray_query_id,
    uint32_t intersection_id, uint32_t level_id);

// ── Extension: ARM (Tensor Ops) ────────────────────────────────
std::unique_ptr<Instruction>
make_type_tensor_arm(Module& module, uint32_t result_id,
                     uint32_t element_type_id, uint32_t rank_id,
                     std::span<const uint32_t> shape_ids);
std::unique_ptr<Instruction>
make_tensor_read_arm(Module& module, uint32_t result_type_id,
                     uint32_t tensor_id,
                     std::span<const uint32_t> coord_ids);
std::unique_ptr<Instruction>
make_tensor_write_arm(Module& module, uint32_t tensor_id, uint32_t value_id,
                      std::span<const uint32_t> coord_ids);
std::unique_ptr<Instruction>
make_tensor_query_size_arm(Module& module, uint32_t result_type_id,
                           uint32_t tensor_id, uint32_t coordinate_id);

// ── Extension: ARM (Graph Ops) ─────────────────────────────────
std::unique_ptr<Instruction>
make_type_graph_arm(Module& module, uint32_t result_id,
                    uint32_t num_inputs_id,
                    std::span<const uint32_t> in_out_type_ids);
std::unique_ptr<Instruction>
make_graph_constant_arm(Module& module, uint32_t result_type_id,
                        uint32_t value_id);
std::unique_ptr<Instruction>
make_graph_entry_point_arm(Module& module, uint32_t graph_id,
                           const std::string& name_string);
std::unique_ptr<Instruction>
make_graph_arm(Module& module, uint32_t result_type_id,
               uint32_t graph_type_id);
std::unique_ptr<Instruction>
make_graph_input_arm(Module& module, uint32_t result_type_id,
                     uint32_t index_id);
std::unique_ptr<Instruction>
make_graph_set_output_arm(Module& module, uint32_t value_id,
                          uint32_t index_id);
std::unique_ptr<Instruction>
make_graph_end_arm(Module& module);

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

// ── Extension: EXT (DemoteToHelperInvocation) ─────────────────────
std::unique_ptr<Instruction>
make_demote_to_helper_invocation_ext(Module& module);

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

// ── Extension: QCOM (ImageGather + SampleWeighted) ───────────────
std::unique_ptr<Instruction>
make_image_gather_qcom(Module& module, uint32_t result_type_id,
                       uint32_t sampled_img_id, uint32_t coords_id,
                       uint32_t component_id, uint32_t mode_id);
std::unique_ptr<Instruction>
make_image_sample_weighted_qcom(Module& module, uint32_t result_type_id,
                                uint32_t texture_id, uint32_t coords_id,
                                uint32_t weights_id);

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

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_INSTRUCTION_HPP
