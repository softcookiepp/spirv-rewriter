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
    // Handles plain Instruction objects from Module::load.
    // Classes that handle a family of opcodes define matching_opcodes()
    // (defaulting to a single-element array with opcode_id()).
    auto check_opcodes = [&](uint32_t op) -> bool {
        if constexpr (requires { T::matching_opcodes(); }) {
            for (uint32_t expected : T::matching_opcodes()) {
                if (op == expected) return true;
            }
            return false;
        } else {
            return op == T::opcode_id();
        }
    };
    if (check_opcodes(inst->opcode())) {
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

// Instruction* overloads — new types
template std::shared_ptr<ReturnInstruction>
    as<ReturnInstruction>(Instruction*);
template std::shared_ptr<BranchConditionalInstruction>
    as<BranchConditionalInstruction>(Instruction*);
template std::shared_ptr<CapabilityInstruction>
    as<CapabilityInstruction>(Instruction*);
template std::shared_ptr<FunctionInstruction>
    as<FunctionInstruction>(Instruction*);
template std::shared_ptr<ExtInstInstruction>
    as<ExtInstInstruction>(Instruction*);
template std::shared_ptr<TypeVectorInstruction>
    as<TypeVectorInstruction>(Instruction*);
template std::shared_ptr<TypeMatrixInstruction>
    as<TypeMatrixInstruction>(Instruction*);
template std::shared_ptr<TypeArrayInstruction>
    as<TypeArrayInstruction>(Instruction*);
template std::shared_ptr<TypePointerInstruction>
    as<TypePointerInstruction>(Instruction*);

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

// unique_ptr<Instruction>& overloads — new types
template std::shared_ptr<ReturnInstruction>
    as<ReturnInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<BranchConditionalInstruction>
    as<BranchConditionalInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<CapabilityInstruction>
    as<CapabilityInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<FunctionInstruction>
    as<FunctionInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<ExtInstInstruction>
    as<ExtInstInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<TypeVectorInstruction>
    as<TypeVectorInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<TypeMatrixInstruction>
    as<TypeMatrixInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<TypeArrayInstruction>
    as<TypeArrayInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<TypePointerInstruction>
    as<TypePointerInstruction>(std::unique_ptr<Instruction>&);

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

// shared_ptr<Instruction>& overloads — new types
template std::shared_ptr<ReturnInstruction>
    as<ReturnInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<BranchConditionalInstruction>
    as<BranchConditionalInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<CapabilityInstruction>
    as<CapabilityInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<FunctionInstruction>
    as<FunctionInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<ExtInstInstruction>
    as<ExtInstInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<TypeVectorInstruction>
    as<TypeVectorInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<TypeMatrixInstruction>
    as<TypeMatrixInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<TypeArrayInstruction>
    as<TypeArrayInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<TypePointerInstruction>
    as<TypePointerInstruction>(std::shared_ptr<Instruction>&);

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
template std::shared_ptr<ReturnInstruction>
    as<ReturnInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<BranchConditionalInstruction>
    as<BranchConditionalInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<CapabilityInstruction>
    as<CapabilityInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<FunctionInstruction>
    as<FunctionInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<ExtInstInstruction>
    as<ExtInstInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<TypeVectorInstruction>
    as<TypeVectorInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<TypeMatrixInstruction>
    as<TypeMatrixInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<TypeArrayInstruction>
    as<TypeArrayInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<TypePointerInstruction>
    as<TypePointerInstruction>(const std::shared_ptr<const Instruction>&);

// ── Intel instruction type explicit instantiations ────────────────────

template std::shared_ptr<UCountZerosInstruction>
    as<UCountZerosInstruction>(Instruction*);
template std::shared_ptr<BFloatConversionInstruction>
    as<BFloatConversionInstruction>(Instruction*);
template std::shared_ptr<ConstantFunctionPointerInstruction>
    as<ConstantFunctionPointerInstruction>(Instruction*);
template std::shared_ptr<FunctionPointerCallInstruction>
    as<FunctionPointerCallInstruction>(Instruction*);
template std::shared_ptr<MaskedGatherInstruction>
    as<MaskedGatherInstruction>(Instruction*);
template std::shared_ptr<MaskedScatterInstruction>
    as<MaskedScatterInstruction>(Instruction*);
template std::shared_ptr<VariableLengthArrayInstruction>
    as<VariableLengthArrayInstruction>(Instruction*);
template std::shared_ptr<SaveMemoryInstruction>
    as<SaveMemoryInstruction>(Instruction*);
template std::shared_ptr<RestoreMemoryInstruction>
    as<RestoreMemoryInstruction>(Instruction*);
template std::shared_ptr<SubgroupSwapInstruction>
    as<SubgroupSwapInstruction>(Instruction*);
template std::shared_ptr<SubgroupBlockInstruction>
    as<SubgroupBlockInstruction>(Instruction*);
template std::shared_ptr<ConvertHandleInstruction>
    as<ConvertHandleInstruction>(Instruction*);
template std::shared_ptr<ClampInstruction>
    as<ClampInstruction>(Instruction*);
template std::shared_ptr<PredicatedInstruction>
    as<PredicatedInstruction>(Instruction*);
template std::shared_ptr<AsmInstruction>
    as<AsmInstruction>(Instruction*);
template std::shared_ptr<SpecConstantInstruction>
    as<SpecConstantInstruction>(Instruction*);
template std::shared_ptr<ConditionalInstruction>
    as<ConditionalInstruction>(Instruction*);
template std::shared_ptr<VmeImageInstruction>
    as<VmeImageInstruction>(Instruction*);
template std::shared_ptr<SimpleInstruction>
    as<SimpleInstruction>(Instruction*);
template std::shared_ptr<ArbitraryFloatInstruction>
    as<ArbitraryFloatInstruction>(Instruction*);
template std::shared_ptr<AvcInstruction>
    as<AvcInstruction>(Instruction*);
template std::shared_ptr<TypeInstruction>
    as<TypeInstruction>(Instruction*);

// unique_ptr<Instruction>& overloads — Intel types
template std::shared_ptr<UCountZerosInstruction>
    as<UCountZerosInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<BFloatConversionInstruction>
    as<BFloatConversionInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<ConstantFunctionPointerInstruction>
    as<ConstantFunctionPointerInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<FunctionPointerCallInstruction>
    as<FunctionPointerCallInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<MaskedGatherInstruction>
    as<MaskedGatherInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<MaskedScatterInstruction>
    as<MaskedScatterInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<VariableLengthArrayInstruction>
    as<VariableLengthArrayInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<SaveMemoryInstruction>
    as<SaveMemoryInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<RestoreMemoryInstruction>
    as<RestoreMemoryInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<SubgroupSwapInstruction>
    as<SubgroupSwapInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<SubgroupBlockInstruction>
    as<SubgroupBlockInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<ConvertHandleInstruction>
    as<ConvertHandleInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<ClampInstruction>
    as<ClampInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<PredicatedInstruction>
    as<PredicatedInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<AsmInstruction>
    as<AsmInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<SpecConstantInstruction>
    as<SpecConstantInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<ConditionalInstruction>
    as<ConditionalInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<VmeImageInstruction>
    as<VmeImageInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<SimpleInstruction>
    as<SimpleInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<ArbitraryFloatInstruction>
    as<ArbitraryFloatInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<AvcInstruction>
    as<AvcInstruction>(std::unique_ptr<Instruction>&);
template std::shared_ptr<TypeInstruction>
    as<TypeInstruction>(std::unique_ptr<Instruction>&);

// shared_ptr<Instruction>& overloads — Intel types
template std::shared_ptr<UCountZerosInstruction>
    as<UCountZerosInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<BFloatConversionInstruction>
    as<BFloatConversionInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<ConstantFunctionPointerInstruction>
    as<ConstantFunctionPointerInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<FunctionPointerCallInstruction>
    as<FunctionPointerCallInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<MaskedGatherInstruction>
    as<MaskedGatherInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<MaskedScatterInstruction>
    as<MaskedScatterInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<VariableLengthArrayInstruction>
    as<VariableLengthArrayInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<SaveMemoryInstruction>
    as<SaveMemoryInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<RestoreMemoryInstruction>
    as<RestoreMemoryInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<SubgroupSwapInstruction>
    as<SubgroupSwapInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<SubgroupBlockInstruction>
    as<SubgroupBlockInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<ConvertHandleInstruction>
    as<ConvertHandleInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<ClampInstruction>
    as<ClampInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<PredicatedInstruction>
    as<PredicatedInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<AsmInstruction>
    as<AsmInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<SpecConstantInstruction>
    as<SpecConstantInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<ConditionalInstruction>
    as<ConditionalInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<VmeImageInstruction>
    as<VmeImageInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<SimpleInstruction>
    as<SimpleInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<ArbitraryFloatInstruction>
    as<ArbitraryFloatInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<AvcInstruction>
    as<AvcInstruction>(std::shared_ptr<Instruction>&);
template std::shared_ptr<TypeInstruction>
    as<TypeInstruction>(std::shared_ptr<Instruction>&);

// shared_ptr<const Instruction>& overloads — Intel types
template std::shared_ptr<UCountZerosInstruction>
    as<UCountZerosInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<BFloatConversionInstruction>
    as<BFloatConversionInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<ConstantFunctionPointerInstruction>
    as<ConstantFunctionPointerInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<FunctionPointerCallInstruction>
    as<FunctionPointerCallInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<MaskedGatherInstruction>
    as<MaskedGatherInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<MaskedScatterInstruction>
    as<MaskedScatterInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<VariableLengthArrayInstruction>
    as<VariableLengthArrayInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<SaveMemoryInstruction>
    as<SaveMemoryInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<RestoreMemoryInstruction>
    as<RestoreMemoryInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<SubgroupSwapInstruction>
    as<SubgroupSwapInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<SubgroupBlockInstruction>
    as<SubgroupBlockInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<ConvertHandleInstruction>
    as<ConvertHandleInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<ClampInstruction>
    as<ClampInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<PredicatedInstruction>
    as<PredicatedInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<AsmInstruction>
    as<AsmInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<SpecConstantInstruction>
    as<SpecConstantInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<ConditionalInstruction>
    as<ConditionalInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<VmeImageInstruction>
    as<VmeImageInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<SimpleInstruction>
    as<SimpleInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<ArbitraryFloatInstruction>
    as<ArbitraryFloatInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<AvcInstruction>
    as<AvcInstruction>(std::shared_ptr<const Instruction>&);
template std::shared_ptr<TypeInstruction>
    as<TypeInstruction>(std::shared_ptr<const Instruction>&);

// const shared_ptr<const Instruction>& overloads — Intel types
template std::shared_ptr<UCountZerosInstruction>
    as<UCountZerosInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<BFloatConversionInstruction>
    as<BFloatConversionInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<ConstantFunctionPointerInstruction>
    as<ConstantFunctionPointerInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<FunctionPointerCallInstruction>
    as<FunctionPointerCallInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<MaskedGatherInstruction>
    as<MaskedGatherInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<MaskedScatterInstruction>
    as<MaskedScatterInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<VariableLengthArrayInstruction>
    as<VariableLengthArrayInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<SaveMemoryInstruction>
    as<SaveMemoryInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<RestoreMemoryInstruction>
    as<RestoreMemoryInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<SubgroupSwapInstruction>
    as<SubgroupSwapInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<SubgroupBlockInstruction>
    as<SubgroupBlockInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<ConvertHandleInstruction>
    as<ConvertHandleInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<ClampInstruction>
    as<ClampInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<PredicatedInstruction>
    as<PredicatedInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<AsmInstruction>
    as<AsmInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<SpecConstantInstruction>
    as<SpecConstantInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<ConditionalInstruction>
    as<ConditionalInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<VmeImageInstruction>
    as<VmeImageInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<SimpleInstruction>
    as<SimpleInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<ArbitraryFloatInstruction>
    as<ArbitraryFloatInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<AvcInstruction>
    as<AvcInstruction>(const std::shared_ptr<const Instruction>&);
template std::shared_ptr<TypeInstruction>
    as<TypeInstruction>(const std::shared_ptr<const Instruction>&);

// ── VariableInstruction ──────────────────────────────────────────────

uint32_t VariableInstruction::storage_class() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 3) ? w[3] : 0u;
}

std::vector<uint32_t> VariableInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    // OpVariable: SPIRV-Tools expects type_id before result_id in the
    // binary (OpVariable layout: [wc+Op, type_id, result_id, storage_class]).
    // Builders set result_id first, so swap if result[1] != type_id_.
    if (result.size() > 2 && result[1] != type_id_) {
        uint32_t tmp = result[1];
        result[1] = result[2];
        result[2] = tmp;
    }

    return result;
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

void LoadInstruction::trim_trailing_zeros() noexcept
{
    // Trim from the underlying vector, then update the span's view.
    std::vector<uint32_t>& vec = words();
    static constexpr uint32_t kIdMemorySemantics = 13; // IdMemorySemantics
    static constexpr uint32_t kOptionalId = 31;        // OptionalId
    while (vec.size() > 4) {
        size_t idx = vec.size() - 1;
        bool is_id_type = false;
        for (const auto& op : operands()) {
            if (op.offset == idx &&
                (op.type == kIdMemorySemantics || op.type == kOptionalId)) {
                is_id_type = true;
                break;
            }
        }
        if (is_id_type && vec[idx] == 0) {
            vec.pop_back();
        } else {
            break;
        }
    }
    // Update word count in words[0]
    const uint32_t opcode = static_cast<uint32_t>(words()[0] & 0xFFFF);
    words()[0] = (static_cast<uint32_t>(words().size()) << 16) | opcode;
    word_count_ = static_cast<uint16_t>(words().size());
}

std::vector<uint32_t> LoadInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    // OpLoad: SPIRV-Tools expects type_id before result_id.
    // Swap if result[1] != type_id_.
    if (result.size() > 2 && result[1] != type_id_) {
        uint32_t tmp = result[1];
        result[1] = result[2];
        result[2] = tmp;
    }

    return result;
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

void StoreInstruction::trim_trailing_zeros() noexcept
{
    std::vector<uint32_t>& vec = words();
    static constexpr uint32_t kIdMemorySemantics = 13;
    static constexpr uint32_t kOptionalId = 31;
    while (vec.size() > 4) {
        size_t idx = vec.size() - 1;
        bool is_id_type = false;
        for (const auto& op : operands()) {
            if (op.offset == idx &&
                (op.type == kIdMemorySemantics || op.type == kOptionalId)) {
                is_id_type = true;
                break;
            }
        }
        if (is_id_type && vec[idx] == 0) {
            vec.pop_back();
        } else {
            break;
        }
    }
    const uint32_t opcode = static_cast<uint32_t>(words()[0] & 0xFFFF);
    words()[0] = (static_cast<uint32_t>(words().size()) << 16) | opcode;
    word_count_ = static_cast<uint16_t>(words().size());
}

std::vector<uint32_t> StoreInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    // OpStore: SPIRV-Tools expects type_id before result_id.
    // Swap if result[1] != type_id_.
    if (result.size() > 2 && result[1] != type_id_) {
        uint32_t tmp = result[1];
        result[1] = result[2];
        result[2] = tmp;
    }

    return result;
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

std::vector<uint32_t> DecorateInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    return result;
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

std::vector<uint32_t> FunctionCallInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    // OpFunctionCall spec: [wc+Op, result_type, result_id, function_id, ...]
    // Builder sets result_id first, so swap if result[1] != type_id_.
    if (result.size() > 2 && result[1] != type_id_) {
        uint32_t tmp = result[1];
        result[1] = result[2];
        result[2] = tmp;
    }

    return result;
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

std::vector<uint32_t> ImageReadInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    // OpImageRead spec: [wc+Op, result_type, result_id, image, coordinate, ...]
    // Builder sets result_id first, so swap if result[1] != type_id_.
    if (result.size() > 2 && result[1] != type_id_) {
        uint32_t tmp = result[1];
        result[1] = result[2];
        result[2] = tmp;
    }

    return result;
}

// ── ReturnInstruction ────────────────────────────────────────────────

uint32_t ReturnInstruction::value() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 2) ? w[2] : 0u;
}

std::vector<uint32_t> ReturnInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    // OpReturnValue spec: [wc+Op, type_id, result_id, value]
    // Builder sets result_id first, so swap if result[1] != type_id_.
    if (result.size() > 2 && result[1] != type_id_) {
        uint32_t tmp = result[1];
        result[1] = result[2];
        result[2] = tmp;
    }

    return result;
}

// ── BranchConditionalInstruction ─────────────────────────────────────

uint32_t BranchConditionalInstruction::condition() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 2) ? w[2] : 0u;
}

uint32_t BranchConditionalInstruction::true_target() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 3) ? w[3] : 0u;
}

uint32_t BranchConditionalInstruction::false_target() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 4) ? w[4] : 0u;
}

std::vector<uint32_t> BranchConditionalInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    // OpBranchConditional spec: [wc+Op, result_type, result_id, condition,
    // true_label, false_label]
    // Builder sets result_id first, so swap if result[1] != type_id_.
    if (result.size() > 2 && result[1] != type_id_) {
        uint32_t tmp = result[1];
        result[1] = result[2];
        result[2] = tmp;
    }

    return result;
}

// ── CapabilityInstruction ────────────────────────────────────────────

spv::Capability CapabilityInstruction::capability() const noexcept
{
    std::span<const uint32_t> w = words();
    // OpCapability: capability value is at words()[2] when created by
    // make_instruction (3-word layout: [wc+Op, result_id=0, capability]).
    // Falls back to words()[1] for 2-word instructions from add_capability.
    if (w.size() > 2) return static_cast<spv::Capability>(w[2]);
    if (w.size() > 1) return static_cast<spv::Capability>(w[1]);
    return spv::Capability::CapabilityMax;
}

std::vector<uint32_t> CapabilityInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    return result;
}

// ── FunctionInstruction ──────────────────────────────────────────────

uint32_t FunctionInstruction::function_control() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 3) ? w[3] : 0u;
}

uint32_t FunctionInstruction::function_type_id() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 4) ? w[4] : 0u;
}

std::vector<uint32_t> FunctionInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    return result;
}

// ── ExtInstInstruction ───────────────────────────────────────────────

uint32_t ExtInstInstruction::extinst_set_id() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 3) ? w[3] : 0u;
}

uint32_t ExtInstInstruction::selector() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 4) ? w[4] : 0u;
}

std::span<const uint32_t> ExtInstInstruction::arguments() const noexcept
{
    std::span<const uint32_t> w = words();
    if (w.size() > 5) return std::span<const uint32_t>(w.data() + 5, w.size() - 5);
    return std::span<const uint32_t>();
}

std::vector<uint32_t> ExtInstInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    return result;
}

// ── TypeVectorInstruction ────────────────────────────────────────────

uint32_t TypeVectorInstruction::component_type() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 3) ? w[3] : 0u;
}

uint32_t TypeVectorInstruction::component_count() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 4) ? w[4] : 0u;
}

std::vector<uint32_t> TypeVectorInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    return result;
}

// ── TypeMatrixInstruction ───────────────────────────────────────────

uint32_t TypeMatrixInstruction::column_type() const noexcept
{
    std::span<const uint32_t> w = words();
    // 5-word layout (make_type_matrix): words()[3] = column type
    // 4-word layout (parser): words()[2] = column type
    if (w.size() > 3) return w[3];
    if (w.size() > 2) return w[2];
    return 0u;
}

uint32_t TypeMatrixInstruction::column_count() const noexcept
{
    std::span<const uint32_t> w = words();
    // 5-word layout: words()[4] = column count
    // 4-word layout: words()[3] = column count
    if (w.size() > 4) return w[4];
    if (w.size() > 3) return w[3];
    return 0u;
}

std::vector<uint32_t> TypeMatrixInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    return result;
}

// ── TypeArrayInstruction ─────────────────────────────────────────────

uint32_t TypeArrayInstruction::element_type() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 1) ? w[1] : 0u;
}

uint32_t TypeArrayInstruction::size() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 2) ? w[2] : 0u;
}

std::vector<uint32_t> TypeArrayInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    return result;
}

// ── TypePointerInstruction ───────────────────────────────────────────

uint32_t TypePointerInstruction::storage_class() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 2) ? w[2] : 0u;
}

uint32_t TypePointerInstruction::type() const noexcept
{
    std::span<const uint32_t> w = words();
    return (w.size() > 3) ? w[3] : 0u;
}

std::vector<uint32_t> TypePointerInstruction::serialize() const
{
    std::vector<uint32_t> result = words_;
    if (result.empty()) {
        return result;
    }

    // Fix word count in first word to match actual size.
    uint32_t raw = result[0];
    uint32_t opcode_val = raw & 0xFFFF;
    uint32_t new_raw = (static_cast<uint32_t>(result.size()) << 16) | opcode_val;
    if (new_raw != raw) {
        result[0] = new_raw;
    }

    return result;
}

// ── Word-manipulation implementations ──────────────────────────────

/**
 * @brief Replace every occurrence of old_id with new_id in this instruction's
 *        raw words, then re-sync cached result_id_/type_id_ fields.
 *
 * Implemented uniformly so every subclass exposes the same typed facade; the
 * operand offsets are handled by the base Instruction::refresh_id_fields()
 * after mutation. Module-level remapping (Module::remap_id_references) now
 * delegates this word-level work to the polymorphic subclass.
 */
void VariableInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void VariableInstruction::set_storage_class(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 3) {
        w[3] = id;
    }
}

// ── LoadInstruction word manipulation ──────────────────────────────────

void LoadInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void LoadInstruction::set_pointer(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 3) {
        w[3] = id;
    }
}

void LoadInstruction::set_volatile(bool volatile_flag) noexcept
{
    std::span<uint32_t> w = mutable_words();
    for (const auto& op : operands()) {
        if (op.type == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID)) {
            if (op.offset < w.size()) {
                w[op.offset] = (volatile_flag ? 1u : 0u);
            }
            break;
        }
    }
}

// ── StoreInstruction word manipulation ─────────────────────────────────

void StoreInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void StoreInstruction::set_pointer(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 1) {
        w[1] = id;
    }
}

void StoreInstruction::set_value(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 2) {
        w[2] = id;
    }
}

void StoreInstruction::set_volatile(bool volatile_flag) noexcept
{
    std::span<uint32_t> w = mutable_words();
    for (const auto& op : operands()) {
        if (op.type == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID)) {
            if (op.offset < w.size()) {
                w[op.offset] = (volatile_flag ? 1u : 0u);
            }
            break;
        }
    }
}

// ── DecorateInstruction word manipulation ───────────────────────────────

void DecorateInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void DecorateInstruction::set_target(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 3) {
        w[3] = id;
    }
}

void DecorateInstruction::set_decoration(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 4) {
        w[4] = id;
    }
}

// ── FunctionCallInstruction word manipulation ─────────────────────────

void FunctionCallInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void FunctionCallInstruction::set_function(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 4) {
        w[4] = id;
    }
    refresh_id_fields();
}

void FunctionCallInstruction::set_arguments(std::span<const uint32_t> args) noexcept
{
    std::span<uint32_t> w = mutable_words();
    size_t offset = 5;
    for (uint32_t arg : args) {
        if (offset < w.size()) {
            w[offset++] = arg;
        }
    }
    refresh_id_fields();
}

// ── ImageReadInstruction word manipulation ─────────────────────────────

void ImageReadInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void ImageReadInstruction::set_image(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 3) {
        w[3] = id;
    }
}

void ImageReadInstruction::set_coordinate(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 4) {
        w[4] = id;
    }
    refresh_id_fields();
}

void ImageReadInstruction::set_lod(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 5) {
        w[5] = id;
    }
}

// ── ReturnInstruction word manipulation ─────────────────────────────────

void ReturnInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void ReturnInstruction::set_value(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 4) {
        w[4] = id;
    }
}

// ── BranchConditionalInstruction word manipulation ──────────────────────

void BranchConditionalInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void BranchConditionalInstruction::set_condition(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 4) {
        w[4] = id;
    }
    refresh_id_fields();
}

void BranchConditionalInstruction::set_true_target(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 5) {
        w[5] = id;
    }
    refresh_id_fields();
}

void BranchConditionalInstruction::set_false_target(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 6) {
        w[6] = id;
    }
    refresh_id_fields();
}

// ── CapabilityInstruction word manipulation ─────────────────────────────

void CapabilityInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void CapabilityInstruction::set_capability(spv::Capability cap) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 3) {
        w[3] = static_cast<uint32_t>(cap);
    }
}

// ── FunctionInstruction word manipulation ──────────────────────────────

void FunctionInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void FunctionInstruction::set_function_control(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 4) {
        w[4] = id;
    }
    refresh_id_fields();
}

void FunctionInstruction::set_function_type_id(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 5) {
        w[5] = id;
    }
    refresh_id_fields();
}

// ── ExtInstInstruction word manipulation ────────────────────────────────

void ExtInstInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void ExtInstInstruction::set_extinst_set_id(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 4) {
        w[4] = id;
    }
    refresh_id_fields();
}

void ExtInstInstruction::set_selector(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 5) {
        w[5] = id;
    }
    refresh_id_fields();
}

void ExtInstInstruction::set_arguments(std::span<const uint32_t> args) noexcept
{
    std::span<uint32_t> w = mutable_words();
    size_t offset = 6;
    for (uint32_t arg : args) {
        if (offset < w.size()) {
            w[offset++] = arg;
        }
    }
    refresh_id_fields();
}

// ── TypeVectorInstruction word manipulation ─────────────────────────────

void TypeVectorInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void TypeVectorInstruction::set_component_type(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 4) {
        w[4] = id;
    }
    refresh_id_fields();
}

void TypeVectorInstruction::set_component_count(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 5) {
        w[5] = id;
    }
}

// ── TypeMatrixInstruction word manipulation ─────────────────────────────

void TypeMatrixInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void TypeMatrixInstruction::set_column_type(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 4) {
        w[4] = id;
    }
    refresh_id_fields();
}

void TypeMatrixInstruction::set_column_count(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 5) {
        w[5] = id;
    }
}

// ── TypeArrayInstruction word manipulation ─────────────────────────────

void TypeArrayInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void TypeArrayInstruction::set_element_type(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 4) {
        w[4] = id;
    }
    refresh_id_fields();
}

void TypeArrayInstruction::set_size(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 5) {
        w[5] = id;
    }
    refresh_id_fields();
}

// ── TypePointerInstruction word manipulation ─────────────────────────────

void TypePointerInstruction::remap_id_references(uint32_t old_id, uint32_t new_id) noexcept
{
    if (old_id == new_id) return;
    std::span<uint32_t> w = mutable_words();
    for (size_t i = 0; i < w.size(); ++i) {
        if (w[i] == old_id) {
            w[i] = new_id;
        }
    }
    refresh_id_fields();
}

void TypePointerInstruction::set_storage_class(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 3) {
        w[3] = id;
    }
}

void TypePointerInstruction::set_type(uint32_t id) noexcept
{
    std::span<uint32_t> w = mutable_words();
    if (w.size() > 4) {
        w[4] = id;
    }
    refresh_id_fields();
}

// ── Instruction factory ───────────────────────────────────────────────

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
        case spv::Op::OpReturnValue:
            return std::make_unique<ReturnInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        case spv::Op::OpBranchConditional:
            return std::make_unique<BranchConditionalInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        case spv::Op::OpCapability:
            return std::make_unique<CapabilityInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        case spv::Op::OpFunction:
            return std::make_unique<FunctionInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        case spv::Op::OpExtInst:
            return std::make_unique<ExtInstInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        case spv::Op::OpTypeVector:
            return std::make_unique<TypeVectorInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        case spv::Op::OpTypeMatrix:
            return std::make_unique<TypeMatrixInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        case spv::Op::OpTypeArray:
            return std::make_unique<TypeArrayInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        case spv::Op::OpTypePointer:
            return std::make_unique<TypePointerInstruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
        default:
            return std::make_unique<Instruction>(
                inst->word_count(), inst->opcode(), inst->result_id(),
                inst->type_id(), std::move(words_data), std::move(ops_data));
    }
}

} // namespace spirv_rewriter
