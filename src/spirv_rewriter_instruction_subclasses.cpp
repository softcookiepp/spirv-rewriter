// MIT License
//
// Copyright (c) 2024 SPIRV-Rewriter contributors
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software is furnished to do so, subject to the following conditions:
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

#include "spirv_rewriter/spirv_rewriter_instruction_subclasses.hpp"

namespace spirv_rewriter {

// ── as<T> template implementation ────────────────────────────────────

/**
 * Shared implementation for all as<T>() overloads.
 * Uses dynamic_cast on Instruction* (which now has virtual destructor)
 * so subclasses created by create_polymorphic_instruction are detected.
 * Falls back to opcode check + static_cast for plain Instruction objects
 * from Module::load.
 */
template<typename T>
std::shared_ptr<T> as_impl(Instruction* inst)
{
    if (!inst) return nullptr;

    // Path 1: dynamic_cast (works because Instruction has virtual destructor)
    // Handles objects from create_polymorphic_instruction
    T* result = dynamic_cast<T*>(inst);
    if (result) return std::shared_ptr<T>(result, [](T*) {});

    // Path 2: opcode check + static_cast
    // Handles plain Instruction objects from Module::load
    if (inst->opcode() == T::opcode_id()) {
        result = static_cast<T*>(static_cast<void*>(inst));
        return std::shared_ptr<T>(result, [](T*) {});
    }

    return nullptr;
}

template<typename T>
std::shared_ptr<T> as(Instruction* inst)
{
    return as_impl<T>(inst);
}

template<typename T>
std::shared_ptr<T> as(std::unique_ptr<Instruction>& inst)
{
    return as_impl<T>(inst.get());
}

template<typename T>
std::shared_ptr<T> as(std::shared_ptr<Instruction>& inst)
{
    if (!inst) return nullptr;
    return as_impl<T>(inst.get());
}

template<typename T>
std::shared_ptr<T> as(std::shared_ptr<const Instruction>& inst)
{
    if (!inst) return nullptr;
    return as_impl<T>(const_cast<Instruction*>(inst.get()));
}

template<typename T>
std::shared_ptr<T> as(const std::shared_ptr<const Instruction>& inst)
{
    if (!inst) return nullptr;
    return as_impl<T>(const_cast<Instruction*>(inst.get()));
}

// ── Explicit template instantiations ─────────────────────────────────

// Instruction* overloads
template std::shared_ptr<VariableInstruction>
    as<VariableInstruction>(Instruction*);
template std::shared_ptr<LoadInstruction>
    as<LoadInstruction>(Instruction*);
template std::shared_ptr<StoreInstruction>
    as<StoreInstruction>(Instruction*);
template std::shared_ptr<DecorateInstruction>
    as<DecorateInstruction>(Instruction*);
template std::shared_ptr<FunctionCallInstruction>
    as<FunctionCallInstruction>(Instruction*);
template std::shared_ptr<ImageReadInstruction>
    as<ImageReadInstruction>(Instruction*);

// unique_ptr<Instruction>& overloads
template std::shared_ptr<VariableInstruction>
    as<VariableInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<LoadInstruction>
    as<LoadInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<StoreInstruction>
    as<StoreInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<DecorateInstruction>
    as<DecorateInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<FunctionCallInstruction>
    as<FunctionCallInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<ImageReadInstruction>
    as<ImageReadInstruction>(std::unique_ptr<Instruction>&);

// shared_ptr<Instruction>& overloads
template std::shared_ptr<VariableInstruction>
    as<VariableInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<LoadInstruction>
    as<LoadInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<StoreInstruction>
    as<StoreInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<DecorateInstruction>
    as<DecorateInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<FunctionCallInstruction>
    as<FunctionCallInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<ImageReadInstruction>
    as<ImageReadInstruction>(std::shared_ptr<Instruction>&);

// shared_ptr<const Instruction>& overloads
template std::shared_ptr<VariableInstruction>
    as<VariableInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<LoadInstruction>
    as<LoadInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<StoreInstruction>
    as<StoreInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<DecorateInstruction>
    as<DecorateInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<FunctionCallInstruction>
    as<FunctionCallInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<ImageReadInstruction>
    as<ImageReadInstruction>(std::shared_ptr<const Instruction>&);

// const shared_ptr<const Instruction>& overloads
template std::shared_ptr<VariableInstruction>
    as<VariableInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<LoadInstruction>
    as<LoadInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<StoreInstruction>
    as<StoreInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<DecorateInstruction>
    as<DecorateInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<FunctionCallInstruction>
    as<FunctionCallInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<ImageReadInstruction>
    as<ImageReadInstruction>(const std::shared_ptr<const Instruction>&);

// ── VariableInstruction ──────────────────────────────────────────────

uint32_t VariableInstruction::storage_class() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 3) ? w[3] : 0u;
}

// ── LoadInstruction ──────────────────────────────────────────────────

uint32_t LoadInstruction::pointer() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 3) ? w[3] : 0u;
}

bool LoadInstruction::is_volatile() const noexcept
{
    for (const auto& op : operands()) {
        if (op.type == 13u) return true;
    }
    return false;
}

// ── StoreInstruction ─────────────────────────────────────────────────

uint32_t StoreInstruction::pointer() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 1) ? w[1] : 0u;
}

uint32_t StoreInstruction::value() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 2) ? w[2] : 0u;
}

bool StoreInstruction::is_volatile() const noexcept
{
    for (const auto& op : operands()) {
        if (op.type == 13u) return true;
    }
    return false;
}

// ── DecorateInstruction ──────────────────────────────────────────────

uint32_t DecorateInstruction::target() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 1) ? w[1] : 0u;
}

uint32_t DecorateInstruction::decoration() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 2) ? w[2] : 0u;
}

std::span<const uint32_t> DecorateInstruction::operands() const noexcept
{
    std::span<const uint32_t> w = words();
    if (w.size() > 3) return std::span<const uint32_t>(w.data() + 3, w.size() - 3);
    return std::span<const uint32_t>();
}

// ── FunctionCallInstruction ──────────────────────────────────────────

uint32_t FunctionCallInstruction::function() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 3) ? w[3] : 0u;
}

std::span<const uint32_t> FunctionCallInstruction::arguments() const noexcept
{
    std::span<const uint32_t> w = words();
    if (w.size() > 4) return std::span<const uint32_t>(w.data() + 4, w.size() - 4);
    return std::span<const uint32_t>();
}

uint32_t FunctionCallInstruction::argument_count() const noexcept
{
    return static_cast<uint32_t>(arguments().size());
}

// ── ImageReadInstruction ─────────────────────────────────────────────

uint32_t ImageReadInstruction::image() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 3) ? w[3] : 0u;
}

uint32_t ImageReadInstruction::coordinate() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 4) ? w[4] : 0u;
}

uint32_t ImageReadInstruction::lod() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 5) ? w[5] : 0u;
}

bool ImageReadInstruction::has_image_operands() const noexcept
{
    for (const auto& op : operands()) {
        if (op.type == 36u) return true;
    }
    return false;
}

// ── Instruction factory ──────────────────────────────────────────────

std::unique_ptr<Instruction> create_polymorphic_instruction(
    std::span<const uint32_t> words)
{
    if (words.size() < 1) return nullptr;

    const uint32_t opcode_val = static_cast<uint32_t>(words[0] & 0xFFFF);
    const spv::Op opcode = static_cast<spv::Op>(opcode_val);

    std::unique_ptr<Instruction> inst = Module::create_instruction(words);
    if (!inst) return nullptr;

    std::vector<uint32_t> words_data(inst->words().begin(), inst->words().end());
    std::vector<Instruction::Operand> ops_data(inst->operands().begin(), inst->operands().end());

    switch (opcode) {
        case spv::Op::OpVariable:
            return std::make_unique<VariableInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        case spv::Op::OpLoad:
            return std::make_unique<LoadInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        case spv::Op::OpStore:
            return std::make_unique<StoreInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        case spv::Op::OpDecorate:
            return std::make_unique<DecorateInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        case spv::Op::OpFunctionCall:
            return std::make_unique<FunctionCallInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        case spv::Op::OpImageRead:
            return std::make_unique<ImageReadInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        default:
            return std::make_unique<Instruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
    }
}

} // namespace spirv_rewriter
