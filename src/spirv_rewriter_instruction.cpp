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

#include "spirv_rewriter/spirv_rewriter_instruction.hpp"

#include <bit>
#include <cstring>

namespace spirv_rewriter {

// ── Helpers ────────────────────────────────────────────────────────

std::unique_ptr<Instruction> make_instruction(Module& module,
    uint16_t word_count, spv::Op opcode)
{
    const uint32_t id = find_next_id(module);
    if (id == 0) return nullptr;

    std::unique_ptr<Instruction> inst(new Instruction(word_count));
    inst->words()[0] = (static_cast<uint32_t>(word_count) << 16) |
                       static_cast<uint32_t>(opcode);
    inst->words()[1] = id;
    inst->opcode() = static_cast<uint32_t>(opcode);
    inst->set_result_id(id);
    inst->set_type_id(0);
    return inst;
}

// ── Type builders ──────────────────────────────────────────────────

std::unique_ptr<Instruction>
make_type_pointer(Module& module, spv::StorageClass storage_class,
                  uint32_t type_id)
{
    std::unique_ptr<Instruction> inst = make_instruction(module, 4, spv::Op::OpTypePointer);
    inst->words()[2] = static_cast<uint32_t>(storage_class);
    inst->words()[3] = type_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_image(Module& module, uint32_t sampled_type_id,
                spv::Dim dim, bool depth, bool arrayed, bool sampled)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpTypeImage);
    inst->words()[2] = sampled_type_id;
    inst->words()[3] = static_cast<uint32_t>(dim);
    inst->words()[4] = depth ? 1u : 0u;
    inst->words()[5] = arrayed ? 1u : 0u;
    inst->words()[6] = 0u;  // access qualifier
    inst->words()[7] = 0u;  // format (unknown)
    inst->words()[8] = sampled ? 1u : 0u;  // sampled
    return inst;
}

// ── Variable builder ──────────────────────────────────────────────

std::unique_ptr<Instruction>
make_variable(Module& module, uint32_t type_id,
              uint32_t descriptor_set, uint32_t binding)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpVariable);
    inst->words()[2] = type_id;
    inst->words()[3] = 0u;  // storage class (set by caller)
    inst->set_type_id(type_id);

    const uint32_t id = inst->result_id();
    module.add_decoration(id, spv::DecorationDescriptorSet,
                          std::span<const uint32_t>(&descriptor_set, 1));
    module.add_decoration(id, spv::DecorationBinding,
                          std::span<const uint32_t>(&binding, 1));

    return inst;
}

// ── Constant builders ──────────────────────────────────────────────

std::unique_ptr<Instruction>
make_constant_int(Module& module, uint32_t type_id, uint32_t value)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpConstant);
    inst->words()[2] = type_id;
    inst->words()[3] = value;
    inst->set_type_id(type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_constant_int64(Module& module, uint32_t type_id,
                    uint32_t value_hi, uint32_t value_lo)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpConstant);
    inst->words()[2] = type_id;
    inst->words()[3] = value_lo;
    inst->words()[4] = value_hi;
    inst->set_type_id(type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_constant_float(Module& module, uint32_t type_id, float value)
{
    const uint32_t bits = std::bit_cast<uint32_t>(value);
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpConstant);
    inst->words()[2] = type_id;
    inst->words()[3] = bits;
    inst->set_type_id(type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_constant_double(Module& module, uint32_t type_id, double value)
{
    const uint64_t bits = std::bit_cast<uint64_t>(value);
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpConstant);
    inst->words()[2] = type_id;
    inst->words()[3] = static_cast<uint32_t>(bits);        // low
    inst->words()[4] = static_cast<uint32_t>(bits >> 32);  // high
    inst->set_type_id(type_id);
    return inst;
}

// ── Decoration builders ────────────────────────────────────────────

std::unique_ptr<Instruction>
make_decoration_descriptor_set(Module& module, uint32_t target_id,
                               uint32_t descriptor_set)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpDecorate);
    inst->words()[1] = target_id;
    inst->words()[2] = static_cast<uint32_t>(spv::DecorationDescriptorSet);
    inst->words()[3] = descriptor_set;
    return inst;
}

std::unique_ptr<Instruction>
make_decoration_binding(Module& module, uint32_t target_id,
                        uint32_t binding)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpDecorate);
    inst->words()[1] = target_id;
    inst->words()[2] = static_cast<uint32_t>(spv::DecorationBinding);
    inst->words()[3] = binding;
    return inst;
}

// ── Capability builder ─────────────────────────────────────────────

std::unique_ptr<Instruction>
make_capability(Module& module, spv::Capability capability)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpCapability);
    inst->words()[2] = static_cast<uint32_t>(capability);
    return inst;
}

// ── Execution mode builder ─────────────────────────────────────────

std::unique_ptr<Instruction>
make_execution_mode(Module& module, uint32_t entry_point_id,
                    spv::ExecutionMode mode,
                    std::span<const uint32_t> operands)
{
    const uint16_t wc = static_cast<uint16_t>(4 + operands.size());
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpExecutionMode);
    inst->words()[2] = entry_point_id;
    inst->words()[3] = static_cast<uint32_t>(mode);
    for (size_t i = 0; i < operands.size(); ++i) {
        inst->words()[4 + i] = operands[i];
    }
    return inst;
}

// ── Array type builder ─────────────────────────────────────────────

std::unique_ptr<Instruction>
make_type_array(Module& module, uint32_t element_type_id,
                uint32_t num_elements_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpTypeArray);
    inst->words()[2] = element_type_id;
    inst->words()[3] = num_elements_id;
    inst->set_type_id(element_type_id);
    return inst;
}

// ── Vector type builder ────────────────────────────────────────────

std::unique_ptr<Instruction>
make_type_vector(Module& module, uint32_t component_type_id,
                 uint32_t component_count)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpTypeVector);
    inst->words()[2] = component_type_id;
    inst->words()[3] = component_count;
    return inst;
}

// ── Bool type builder ──────────────────────────────────────────────

std::unique_ptr<Instruction>
make_type_bool(Module& module)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpTypeBool);
    return inst;
}

// ── Sampler type builder ───────────────────────────────────────────

std::unique_ptr<Instruction>
make_type_sampler(Module& module)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpTypeSampler);
    return inst;
}

// ── Sampled image type builder ─────────────────────────────────────

std::unique_ptr<Instruction>
make_type_sampled_image(Module& module, uint32_t image_type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpTypeSampledImage);
    inst->words()[2] = image_type_id;
    inst->set_type_id(image_type_id);
    return inst;
}

// ── Function type builder ──────────────────────────────────────────

std::unique_ptr<Instruction>
make_type_function(Module& module, uint32_t return_type_id,
                   std::span<const uint32_t> parameter_type_ids)
{
    const uint16_t wc = static_cast<uint16_t>(4 + parameter_type_ids.size());
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpTypeFunction);
    inst->words()[2] = return_type_id;
    inst->set_type_id(return_type_id);
    for (size_t i = 0; i < parameter_type_ids.size(); ++i) {
        inst->words()[3 + i] = parameter_type_ids[i];
    }
    return inst;
}

// ── Struct type builder ────────────────────────────────────────────

std::unique_ptr<Instruction>
make_type_struct(Module& module, std::span<const uint32_t> member_type_ids)
{
    const uint16_t wc = static_cast<uint16_t>(3 + member_type_ids.size());
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpTypeStruct);
    for (size_t i = 0; i < member_type_ids.size(); ++i) {
        inst->words()[2 + i] = member_type_ids[i];
    }
    // Set type_id to the first member if available
    if (!member_type_ids.empty()) {
        inst->set_type_id(member_type_ids[0]);
    }
    return inst;
}

// ── Load builder ───────────────────────────────────────────────────

std::unique_ptr<Instruction>
make_load(Module& module, uint32_t result_type_id, uint32_t pointer_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpLoad);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pointer_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Store builder ──────────────────────────────────────────────────

std::unique_ptr<Instruction>
make_store(Module& module, uint32_t pointer_id, uint32_t value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpStore);
    inst->words()[2] = pointer_id;
    inst->words()[3] = value_id;
    return inst;
}

// ── Generic decoration builder ─────────────────────────────────────

std::unique_ptr<Instruction>
make_decoration(Module& module, uint32_t target_id, spv::Decoration decor,
                std::span<const uint32_t> operands)
{
    const uint16_t wc = static_cast<uint16_t>(4 + operands.size());
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpDecorate);
    inst->words()[1] = target_id;
    inst->words()[2] = static_cast<uint32_t>(decor);
    for (size_t i = 0; i < operands.size(); ++i) {
        inst->words()[3 + i] = operands[i];
    }
    return inst;
}

// ── Member decoration builder ──────────────────────────────────────

std::unique_ptr<Instruction>
make_member_decoration(Module& module, uint32_t struct_type_id,
                       uint32_t member_index, spv::Decoration decor,
                       std::span<const uint32_t> operands)
{
    const uint16_t wc = static_cast<uint16_t>(5 + operands.size());
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpMemberDecorate);
    inst->words()[1] = struct_type_id;
    inst->words()[2] = member_index;
    inst->words()[3] = static_cast<uint32_t>(decor);
    for (size_t i = 0; i < operands.size(); ++i) {
        inst->words()[4 + i] = operands[i];
    }
    return inst;
}

// ── Member name builder ────────────────────────────────────────────

std::unique_ptr<Instruction>
make_member_name(Module& module, uint32_t struct_type_id,
                 uint32_t member_index, std::string_view name)
{
    // Name is stored as words of 4 characters each, null-padded
    std::vector<uint32_t> name_words;
    const size_t padded_len = (name.size() + 3) & ~3u; // round up to multiple of 4
    for (size_t i = 0; i < padded_len; i += 4) {
        uint32_t word = 0;
        for (int j = 0; j < 4; ++j) {
            if (i + j < name.size()) {
                word |= static_cast<uint32_t>(static_cast<unsigned char>(name[i + j])) << (j * 8);
            }
        }
        name_words.push_back(word);
    }

    const uint16_t wc = static_cast<uint16_t>(4 + name_words.size());
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpMemberName);
    inst->words()[1] = struct_type_id;
    inst->words()[2] = member_index;
    for (size_t i = 0; i < name_words.size(); ++i) {
        inst->words()[3 + i] = name_words[i];
    }
    return inst;
}

// ── Branch builder ─────────────────────────────────────────────────

std::unique_ptr<Instruction>
make_branch(Module& module, uint32_t target_label_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpBranch);
    inst->words()[2] = target_label_id;
    return inst;
}

// ── Branch conditional builder ─────────────────────────────────────

std::unique_ptr<Instruction>
make_branch_conditional(Module& module, uint32_t condition_id,
                        uint32_t true_label_id, uint32_t false_label_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpBranchConditional);
    inst->words()[2] = condition_id;
    inst->words()[3] = true_label_id;
    inst->words()[4] = false_label_id;
    return inst;
}

// ── Label builder ──────────────────────────────────────────────────

std::unique_ptr<Instruction>
make_label(Module& module)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpLabel);
    return inst;
}

// ── Return builder ─────────────────────────────────────────────────

std::unique_ptr<Instruction>
make_return(Module& module)
{
    constexpr uint16_t wc = 1;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpReturn);
    return inst;
}

// ── Return value builder ───────────────────────────────────────────

std::unique_ptr<Instruction>
make_return_value(Module& module, uint32_t value_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpReturnValue);
    inst->words()[2] = value_id;
    return inst;
}

// ── Unary arithmetic / conversion builders ─────────────────────────

std::unique_ptr<Instruction>
make_bitcast(Module& module, uint32_t result_type_id, uint32_t source_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpBitcast);
    inst->words()[2] = result_type_id;
    inst->words()[3] = source_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_snegate(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpSNegate);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_fnegate(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpFNegate);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_bitwise_not(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpNot);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Binary arithmetic builders ─────────────────────────────────────

std::unique_ptr<Instruction>
make_iadd(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpIAdd);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_isub(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpISub);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_imul(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpIMul);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_sdiv(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpSDiv);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_umod(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpUMod);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Bitwise / shift builders ───────────────────────────────────────

std::unique_ptr<Instruction>
make_bitwise_and(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpBitwiseAnd);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_bitwise_or(Module& module, uint32_t result_type_id,
                uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpBitwiseOr);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_bitwise_xor(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpBitwiseXor);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_shift_right_logical(Module& module, uint32_t result_type_id,
                         uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpShiftRightLogical);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Comparison builders ────────────────────────────────────────────

std::unique_ptr<Instruction>
make_iequal(Module& module, uint32_t result_type_id,
            uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpIEqual);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_inot_equal(Module& module, uint32_t result_type_id,
                uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpINotEqual);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_sgreater_than(Module& module, uint32_t result_type_id,
                   uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpSGreaterThan);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_sless_than(Module& module, uint32_t result_type_id,
                uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpSLessThan);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_sgreater_equal(Module& module, uint32_t result_type_id,
                    uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpSGreaterThanEqual);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_sless_equal(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpSLessThanEqual);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Logical / select builders ──────────────────────────────────────

std::unique_ptr<Instruction>
make_logical_and(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpLogicalAnd);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_logical_or(Module& module, uint32_t result_type_id,
                uint32_t left_id, uint32_t right_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpLogicalOr);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_logical_not(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpLogicalNot);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_select(Module& module, uint32_t result_type_id,
            uint32_t condition_id, uint32_t true_id, uint32_t false_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpSelect);
    inst->words()[2] = result_type_id;
    inst->words()[3] = condition_id;
    inst->words()[4] = true_id;
    inst->words()[5] = false_id;
    inst->set_type_id(result_type_id);
    return inst;
}

} // namespace spirv_rewriter
