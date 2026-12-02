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

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_INSTRUCTION_HPP
