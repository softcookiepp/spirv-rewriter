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

/**
 * @file spirv_rewriter_instruction_subclasses.hpp
 * @brief Instruction subclasses with typed operand accessors.
 *
 * Provides a thin subclass hierarchy over Instruction so that each opcode
 * carries its own typed accessors (e.g. VariableInstruction::storage_class()).
 * This replaces raw word-index magic numbers with self-documenting methods.
 *
 * Current subclasses:
 *   VariableInstruction          — OpVariable (storage_class)
 *   LoadInstruction              — OpLoad (pointer, volatile flag)
 *   StoreInstruction             — OpStore (pointer, value, volatile flag)
 *   DecorateInstruction          — OpDecorate (target, decoration, operands)
 *   FunctionCallInstruction      — OpFunctionCall (function, arguments)
 *   ImageReadInstruction         — OpImageRead (image, coordinate, lod)
 *   ReturnInstruction            — OpReturnValue (returned value)
 *   BranchConditionalInstruction — OpBranchConditional (condition, targets)
 *   CapabilityInstruction        — OpCapability (capability kind)
 *   FunctionInstruction          — OpFunction (function_control, function_type)
 *   ExtInstInstruction           — OpExtInst (extinst_set, selector, args)
 *   TypeVectorInstruction        — OpTypeVector (component_type, component_count)
 *   TypeMatrixInstruction        — OpTypeMatrix (column_type)
 *   TypeArrayInstruction         — OpTypeArray (element_type, size)
 *   TypePointerInstruction       — OpTypePointer (storage_class, type)
 *
 * Usage:
 * @code
 * for (const std::unique_ptr<Instruction>& inst : module->instructions()) {
 *     if (auto var = spirv_rewriter::as<VariableInstruction>(inst.get())) {
 *         uint32_t sc = var->storage_class();
 *     }
 * }
 * @endcode
 */

#ifndef SPIRV_REWRITER_INSTRUCTION_SUBCLASSES_HPP
#define SPIRV_REWRITER_INSTRUCTION_SUBCLASSES_HPP

#include <memory>
#include <span>
#include <vector>
#include <spirv/unified1/spirv.hpp>
#include "spirv_rewriter/spirv_rewriter_core.hpp"

namespace spirv_rewriter {

// ── as<T> helper templates ───────────────────────────────────────────

/**
 * @brief Cast a generic Instruction* to a subclass shared_ptr.
 *
 * Checks the instruction's opcode against T::opcode_id(). If it matches,
 * the raw pointer is cast to T* and wrapped in a shared_ptr with a no-op
 * deleter (so the Module-owned instruction is not deleted).
 *
 * @tparam T One of the instruction subclass types (must have static opcode_id()).
 * @param inst The Instruction to check.
 * @return shared_ptr<T> wrapping inst, or nullptr if opcode doesn't match.
 */
template<typename T>
std::shared_ptr<T> as(Instruction* inst);

/**
 * @brief Cast a unique_ptr<Instruction> to a subclass shared_ptr.
 */
template<typename T>
std::shared_ptr<T> as(std::unique_ptr<Instruction>& inst);

/**
 * @brief Cast a shared_ptr<Instruction> to a subclass shared_ptr.
 */
template<typename T>
std::shared_ptr<T> as(std::shared_ptr<Instruction>& inst);

/**
 * @brief Cast a shared_ptr<const Instruction> to a subclass shared_ptr.
 */
template<typename T>
std::shared_ptr<T> as(std::shared_ptr<const Instruction>& inst);

/**
 * @brief Cast a const shared_ptr<const Instruction> to a subclass shared_ptr.
 */
template<typename T>
std::shared_ptr<T> as(const std::shared_ptr<const Instruction>& inst);

// ── VariableInstruction (OpVariable) ─────────────────────────────────

/**
 * @brief OpVariable with typed storage_class accessor.
 */
class VariableInstruction : public Instruction {
public:
    VariableInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpVariable); }

    /// Storage class (e.g. UniformConstant, Uniform, StorageBuffer).
    uint32_t storage_class() const noexcept;

    /// Serialize this OpVariable: copy words, fix word count, swap
    /// IdResultType/IdResult for SPIR-V compliance (parser expects
    /// type_id before result_id for OpVariable).
    std::vector<uint32_t> serialize() const override;
};

// ── LoadInstruction (OpLoad) ─────────────────────────────────────────

/**
 * @brief OpLoad with typed pointer accessor and volatile flag.
 */
class LoadInstruction : public Instruction {
public:
    LoadInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpLoad); }

    /// The pointer being loaded from.
    uint32_t pointer() const noexcept;

    /// Whether this load has memory semantics (volatile).
    bool is_volatile() const noexcept;

    /// Trim trailing optional operands that are zero (GPU driver rejects
    /// ID=0).  Mutates words_ in place.
    void trim_trailing_zeros() noexcept;

    /// Serialize this OpLoad: copy words, fix word count, swap
    /// IdResultType/IdResult when needed.
    std::vector<uint32_t> serialize() const override;
};

// ── StoreInstruction (OpStore) ───────────────────────────────────────

/**
 * @brief OpStore with typed pointer and value accessors.
 */
class StoreInstruction : public Instruction {
public:
    StoreInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpStore); }

    /// The pointer being stored to.
    uint32_t pointer() const noexcept;

    /// The value being stored.
    uint32_t value() const noexcept;

    /// Whether this store has memory semantics (volatile).
    bool is_volatile() const noexcept;

    /// Trim trailing zero ID operands (GPU driver rejects Id=0).
    void trim_trailing_zeros() noexcept;

    /// Serialize this OpStore: copy words, fix word count, swap
    /// IdResultType/IdResult when needed.
    std::vector<uint32_t> serialize() const override;
};

// ── DecorateInstruction (OpDecorate) ────────────────────────────────

/**
 * @brief OpDecorate with typed target and decoration accessor.
 */
class DecorateInstruction : public Instruction {
public:
    DecorateInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpDecorate); }

    /// The target ID being decorated.
    uint32_t target() const noexcept;

    /// The decoration kind (spv::Decoration enum value).
    uint32_t decoration() const noexcept;

    /// Additional operands after the decoration kind.
    std::span<const uint32_t> operands() const noexcept;

    /// Serialize this OpDecorate: copy words, fix word count.
    std::vector<uint32_t> serialize() const override;
};

// ── FunctionCallInstruction (OpFunctionCall) ─────────────────────────

/**
 * @brief OpFunctionCall with typed function and argument accessors.
 */
class FunctionCallInstruction : public Instruction {
public:
    FunctionCallInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpFunctionCall); }

    /// The function being called (OpFunction result_id).
    uint32_t function() const noexcept;

    /// Argument IDs passed to the function call.
    std::span<const uint32_t> arguments() const noexcept;

    /// Number of arguments.
    uint32_t argument_count() const noexcept;

    /// Serialize this OpFunctionCall: copy words, fix word count.
    std::vector<uint32_t> serialize() const override;
};

// ── ImageReadInstruction (OpImageRead) ───────────────────────────────

/**
 * @brief OpImageRead with typed image, coordinate, and LOD accessors.
 */
class ImageReadInstruction : public Instruction {
public:
    ImageReadInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpImageRead); }

    /// The image sample being read.
    uint32_t image() const noexcept;

    /// The coordinate (vector ID) used for the read.
    uint32_t coordinate() const noexcept;

    /// LOD level, or 0 if not present.
    uint32_t lod() const noexcept;

    /// Whether ImageOperands is present.
    bool has_image_operands() const noexcept;

    /// Serialize this OpImageRead: copy words, fix word count.
    std::vector<uint32_t> serialize() const override;
};

// ── ReturnInstruction (OpReturnValue) ────────────────────────────────

/**
 * @brief OpReturnValue with typed returned value accessor.
 */
class ReturnInstruction : public Instruction {
public:
    ReturnInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpReturnValue); }

    /// The value being returned (0 if void return).
    uint32_t value() const noexcept;

    /// Serialize this OpReturnValue: copy words, fix word count.
    std::vector<uint32_t> serialize() const override;
};

// ── BranchConditionalInstruction (OpBranchConditional) ───────────────

/**
 * @brief OpBranchConditional with typed condition and target accessors.
 */
class BranchConditionalInstruction : public Instruction {
public:
    BranchConditionalInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpBranchConditional); }

    /// The condition ID being tested.
    uint32_t condition() const noexcept;

    /// Target block ID for true branch.
    uint32_t true_target() const noexcept;

    /// Target block ID for false branch.
    uint32_t false_target() const noexcept;

    /// Serialize this OpBranchConditional: copy words, fix word count.
    std::vector<uint32_t> serialize() const override;
};

// ── CapabilityInstruction (OpCapability) ─────────────────────────────

/**
 * @brief OpCapability with typed capability accessor.
 */
class CapabilityInstruction : public Instruction {
public:
    CapabilityInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpCapability); }

    /// The SPIR-V capability being declared.
    spv::Capability capability() const noexcept;

    /// Serialize this OpCapability: copy words, fix word count.
    std::vector<uint32_t> serialize() const override;
};

// ── FunctionInstruction (OpFunction) ─────────────────────────────────

/**
 * @brief OpFunction with typed function_control and function_type accessors.
 */
class FunctionInstruction : public Instruction {
public:
    FunctionInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpFunction); }

    /// Function control mask (0 = None, or FunctionControl bits).
    uint32_t function_control() const noexcept;

    /// Function type ID (OpTypeFunction result_id).
    uint32_t function_type_id() const noexcept;

    /// Serialize this OpFunction: copy words, fix word count.
    std::vector<uint32_t> serialize() const override;
};

// ── ExtInstInstruction (OpExtInst) ────────────────────────────────────

/**
 * @brief OpExtInst with typed extended instruction set, selector, and args.
 */
class ExtInstInstruction : public Instruction {
public:
    ExtInstInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpExtInst); }

    /// ID of the extended instruction set declaration.
    uint32_t extinst_set_id() const noexcept;

    /// Instruction selector within the set.
    uint32_t selector() const noexcept;

    /// Argument IDs passed to the extended instruction.
    std::span<const uint32_t> arguments() const noexcept;

    /// Serialize this OpExtInst: copy words, fix word count.
    std::vector<uint32_t> serialize() const override;
};

// ── TypeVectorInstruction (OpTypeVector) ──────────────────────────────

/**
 * @brief OpTypeVector with typed component_type and component_count.
 */
class TypeVectorInstruction : public Instruction {
public:
    TypeVectorInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpTypeVector); }

    /// Component type ID (e.g. OpTypeFloat result_id).
    uint32_t component_type() const noexcept;

    /// Number of components (e.g. 2, 3, 4 for vec2/vec3/vec4).
    uint32_t component_count() const noexcept;

    /// Serialize this OpTypeVector: copy words, fix word count.
    std::vector<uint32_t> serialize() const override;
};

// ── TypeMatrixInstruction (OpTypeMatrix) ─────────────────────────────

/**
 * @brief OpTypeMatrix with typed column_type accessor.
 */
class TypeMatrixInstruction : public Instruction {
public:
    TypeMatrixInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpTypeMatrix); }

    /// Column type ID (must be OpTypeVector).
    uint32_t column_type() const noexcept;

    /// Column count (literal integer).
    uint32_t column_count() const noexcept;

    /// Serialize this OpTypeMatrix: copy words, fix word count.
    std::vector<uint32_t> serialize() const override;
};

// ── TypeArrayInstruction (OpTypeArray) ───────────────────────────────

/**
 * @brief OpTypeArray with typed element_type and size accessors.
 */
class TypeArrayInstruction : public Instruction {
public:
    TypeArrayInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpTypeArray); }

    /// Element type ID.
    uint32_t element_type() const noexcept;

    /// Size ID (constant OpConstant result_id).
    uint32_t size() const noexcept;

    /// Serialize this OpTypeArray: copy words, fix word count.
    std::vector<uint32_t> serialize() const override;
};

// ── TypePointerInstruction (OpTypePointer) ───────────────────────────

/**
 * @brief OpTypePointer with typed storage_class and type accessors.
 */
class TypePointerInstruction : public Instruction {
public:
    TypePointerInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpTypePointer); }

    /// Storage class (e.g. Uniform, StorageBuffer).
    uint32_t storage_class() const noexcept;

    /// Pointed-to type ID.
    uint32_t type() const noexcept;

    /// Serialize this OpTypePointer: copy words, fix word count.
    std::vector<uint32_t> serialize() const override;
};

// ── Instruction factory ──────────────────────────────────────────────

/**
 * @brief Parse words and return a subclass-aware Instruction.
 *
 * Like Module::create_instruction() but returns the appropriate
 * subclass type (VariableInstruction, LoadInstruction, etc.) so that
 * dynamic_cast/as<T> works.
 *
 * @param words Raw SPIR-V words starting with the opcode word count header.
 * @return std::unique_ptr<Instruction> on success (subclassed), nullptr on failure.
 */
std::unique_ptr<Instruction> create_polymorphic_instruction(
    std::span<const uint32_t> words);

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_INSTRUCTION_SUBCLASSES_HPP
