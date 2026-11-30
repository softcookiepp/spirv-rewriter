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

static void build_word_count_word(uint32_t wc, spv::Op opcode,
                                  std::vector<uint32_t>& words) {
    words[0] = (wc << 16) | static_cast<uint32_t>(opcode);
}

// ── Type builders ──────────────────────────────────────────────────

std::unique_ptr<Instruction>
make_type_pointer(Module& module, spv::StorageClass storage_class,
                  uint32_t type_id) {
    const uint32_t id = find_next_id(module);
    if (id == 0) return nullptr;

    auto inst = std::unique_ptr<Instruction>(new Instruction(4));
    inst->words()[0] = (4 << 16) | static_cast<uint32_t>(spv::Op::OpTypePointer);
    inst->words()[1] = id;
    inst->words()[2] = static_cast<uint32_t>(storage_class);
    inst->words()[3] = type_id;
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpTypePointer);
    inst->set_result_id(id);
    inst->set_type_id(0);

    return inst;
}

std::unique_ptr<Instruction>
make_type_image(Module& module, uint32_t sampled_type_id,
                spv::Dim dim, bool depth, bool arrayed, bool sampled) {
    const uint32_t id = find_next_id(module);
    if (id == 0) return nullptr;

    // OpTypeImage: [opcode+count, result, sampled_type, dim, depth, arrayed,
    //               access_qualifier, format, sampler]
    // access_qualifier = 0, format = 0 (unknown), sampler = 0 (sampled)
    constexpr uint16_t wc = 9;
    auto inst = std::unique_ptr<Instruction>(new Instruction(wc));
    inst->words()[0] = (wc << 16) | static_cast<uint32_t>(spv::Op::OpTypeImage);
    inst->words()[1] = id;
    inst->words()[2] = sampled_type_id;
    inst->words()[3] = static_cast<uint32_t>(dim);
    inst->words()[4] = depth ? 1u : 0u;
    inst->words()[5] = arrayed ? 1u : 0u;
    inst->words()[6] = 0u; // access qualifier
    inst->words()[7] = 0u; // format (unknown)
    inst->words()[8] = sampled ? 1u : 0u; // sampled
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpTypeImage);
    inst->set_result_id(id);
    inst->set_type_id(0);

    return inst;
}

// ── Variable builder ──────────────────────────────────────────────

std::unique_ptr<Instruction>
make_variable(Module& module, uint32_t type_id,
              uint32_t descriptor_set, uint32_t binding) {
    const uint32_t id = find_next_id(module);
    if (id == 0) return nullptr;

    // OpVariable: [opcode+count, result_id, type_id, storage_class]
    constexpr uint16_t wc = 4;
    auto inst = std::unique_ptr<Instruction>(new Instruction(wc));
    inst->words()[0] = (wc << 16) | static_cast<uint32_t>(spv::Op::OpVariable);
    inst->words()[1] = id;
    inst->words()[2] = type_id;
    inst->words()[3] = 0u; // storage class (will be set by caller)
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpVariable);
    inst->set_result_id(id);
    inst->set_type_id(type_id);

    // Add decorations
    module.add_decoration(id, spv::DecorationDescriptorSet,
                          std::span<const uint32_t>(&descriptor_set, 1));
    module.add_decoration(id, spv::DecorationBinding,
                          std::span<const uint32_t>(&binding, 1));

    return inst;
}

// ── Constant builders ──────────────────────────────────────────────

std::unique_ptr<Instruction>
make_constant_int(Module& module, uint32_t type_id, uint32_t value) {
    const uint32_t id = find_next_id(module);
    if (id == 0) return nullptr;

    constexpr uint16_t wc = 4;
    auto inst = std::unique_ptr<Instruction>(new Instruction(wc));
    inst->words()[0] = (wc << 16) | static_cast<uint32_t>(spv::Op::OpConstant);
    inst->words()[1] = id;
    inst->words()[2] = type_id;
    inst->words()[3] = value;
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpConstant);
    inst->set_result_id(id);
    inst->set_type_id(type_id);

    return inst;
}

std::unique_ptr<Instruction>
make_constant_int64(Module& module, uint32_t type_id,
                    uint32_t value_hi, uint32_t value_lo) {
    const uint32_t id = find_next_id(module);
    if (id == 0) return nullptr;

    constexpr uint16_t wc = 5;
    auto inst = std::unique_ptr<Instruction>(new Instruction(wc));
    inst->words()[0] = (wc << 16) | static_cast<uint32_t>(spv::Op::OpConstant);
    inst->words()[1] = id;
    inst->words()[2] = type_id;
    inst->words()[3] = value_lo;
    inst->words()[4] = value_hi;
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpConstant);
    inst->set_result_id(id);
    inst->set_type_id(type_id);

    return inst;
}

std::unique_ptr<Instruction>
make_constant_float(Module& module, uint32_t type_id, float value) {
    const uint32_t id = find_next_id(module);
    if (id == 0) return nullptr;

    const uint32_t bits = std::bit_cast<uint32_t>(value);
    constexpr uint16_t wc = 4;
    auto inst = std::unique_ptr<Instruction>(new Instruction(wc));
    inst->words()[0] = (wc << 16) | static_cast<uint32_t>(spv::Op::OpConstant);
    inst->words()[1] = id;
    inst->words()[2] = type_id;
    inst->words()[3] = bits;
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpConstant);
    inst->set_result_id(id);
    inst->set_type_id(type_id);

    return inst;
}

std::unique_ptr<Instruction>
make_constant_double(Module& module, uint32_t type_id, double value) {
    const uint32_t id = find_next_id(module);
    if (id == 0) return nullptr;

    const uint64_t bits = std::bit_cast<uint64_t>(value);
    constexpr uint16_t wc = 5;
    auto inst = std::unique_ptr<Instruction>(new Instruction(wc));
    inst->words()[0] = (wc << 16) | static_cast<uint32_t>(spv::Op::OpConstant);
    inst->words()[1] = id;
    inst->words()[2] = type_id;
    inst->words()[3] = static_cast<uint32_t>(bits);        // low
    inst->words()[4] = static_cast<uint32_t>(bits >> 32);  // high
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpConstant);
    inst->set_result_id(id);
    inst->set_type_id(type_id);

    return inst;
}

// ── Decoration builders ────────────────────────────────────────────

std::unique_ptr<Instruction>
make_decoration_descriptor_set(Module& module, uint32_t target_id,
                               uint32_t descriptor_set) {
    const uint32_t id = find_next_id(module);
    if (id == 0) return nullptr;

    constexpr uint16_t wc = 4;
    auto inst = std::unique_ptr<Instruction>(new Instruction(wc));
    inst->words()[0] = (wc << 16) | static_cast<uint32_t>(spv::Op::OpDecorate);
    inst->words()[1] = target_id;
    inst->words()[2] = static_cast<uint32_t>(spv::DecorationDescriptorSet);
    inst->words()[3] = descriptor_set;
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpDecorate);
    inst->set_result_id(id);
    inst->set_type_id(0);

    return inst;
}

std::unique_ptr<Instruction>
make_decoration_binding(Module& module, uint32_t target_id,
                        uint32_t binding) {
    const uint32_t id = find_next_id(module);
    if (id == 0) return nullptr;

    constexpr uint16_t wc = 4;
    auto inst = std::unique_ptr<Instruction>(new Instruction(wc));
    inst->words()[0] = (wc << 16) | static_cast<uint32_t>(spv::Op::OpDecorate);
    inst->words()[1] = target_id;
    inst->words()[2] = static_cast<uint32_t>(spv::DecorationBinding);
    inst->words()[3] = binding;
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpDecorate);
    inst->set_result_id(id);
    inst->set_type_id(0);

    return inst;
}

// ── Capability builder ─────────────────────────────────────────────

std::unique_ptr<Instruction>
make_capability(Module& module, spv::Capability capability) {
    const uint32_t id = find_next_id(module);
    if (id == 0) return nullptr;

    constexpr uint16_t wc = 3;
    auto inst = std::unique_ptr<Instruction>(new Instruction(wc));
    inst->words()[0] = (wc << 16) | static_cast<uint32_t>(spv::Op::OpCapability);
    inst->words()[1] = id;
    inst->words()[2] = static_cast<uint32_t>(capability);
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpCapability);
    inst->set_result_id(id);
    inst->set_type_id(0);

    return inst;
}

// ── Execution mode builder ─────────────────────────────────────────

std::unique_ptr<Instruction>
make_execution_mode(Module& module, uint32_t entry_point_id,
                    spv::ExecutionMode mode,
                    std::span<const uint32_t> operands) {
    const uint16_t wc = static_cast<uint16_t>(4 + operands.size());
    const uint32_t id = find_next_id(module);
    if (id == 0) return nullptr;

    auto inst = std::unique_ptr<Instruction>(new Instruction(wc));
    inst->words()[0] = (wc << 16) | static_cast<uint32_t>(spv::Op::OpExecutionMode);
    inst->words()[1] = id;
    inst->words()[2] = entry_point_id;
    inst->words()[3] = static_cast<uint32_t>(mode);
    for (size_t i = 0; i < operands.size(); ++i) {
        inst->words()[4 + i] = operands[i];
    }
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpExecutionMode);
    inst->set_result_id(id);
    inst->set_type_id(0);

    return inst;
}

} // namespace spirv_rewriter
