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
    inst->set_type_id(0);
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
    inst->set_type_id(0);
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

} // namespace spirv_rewriter
