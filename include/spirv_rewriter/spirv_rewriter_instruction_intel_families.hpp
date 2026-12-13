#ifndef SPIRV_REWRITER_INSTRUCTION_INTEL_FAMILIES_HPP
#define SPIRV_REWRITER_INSTRUCTION_INTEL_FAMILIES_HPP

#include "spirv_rewriter/spirv_rewriter_instruction_subclasses.hpp"
#include "spirv_rewriter/spirv_rewriter_instruction.hpp"

namespace spirv_rewriter {

// ── Extension: INTEL (ArbitraryFloat / ACE) ──────────────────────────
/**
 * @brief ArbitraryFloatInstruction — typed word access for arbitrary-precision
 * float functions (log, exp, sin, cos, acos, atan2, pow, ...).
 *
 * Layout families:
 *   [wc, result_type, A, Ma, Mresult, Subnormal, Rounding, Accuracy]
 *   [wc, result_type, A, M1, Mout, EnableSubnormals, RoundingMode,
 *    RoundingAccuracy]  (acos variants)
 *   [wc, result_type, A, Ma, B, Mb, Mresult, Subnormal]  (atan2/pow)
 */
class ArbitraryFloatInstruction : public Instruction {
public:
    virtual ~ArbitraryFloatInstruction() = default;
    ArbitraryFloatInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpArbitraryFloatLogINTEL); }

    uint32_t result_type() const noexcept;
    uint32_t a() const noexcept;
    uint32_t ma() const noexcept;
    uint32_t mresult() const noexcept;
    uint32_t subnormal() const noexcept;
    uint32_t rounding() const noexcept;
    uint32_t accuracy() const noexcept;
    uint32_t m1() const noexcept;
    uint32_t mout() const noexcept;
    uint32_t enable_subnormals() const noexcept;
    uint32_t rounding_mode() const noexcept;
    uint32_t rounding_accuracy() const noexcept;
    uint32_t b() const noexcept;
    uint32_t mb() const noexcept;

    void set_result_type(uint32_t id) noexcept;
    void set_a(uint32_t id) noexcept;
    void set_ma(uint32_t id) noexcept;
    void set_mresult(uint32_t id) noexcept;
    void set_subnormal(uint32_t id) noexcept;
    void set_rounding(uint32_t id) noexcept;
    void set_accuracy(uint32_t id) noexcept;
    void set_m1(uint32_t id) noexcept;
    void set_mout(uint32_t id) noexcept;
    void set_enable_subnormals(uint32_t id) noexcept;
    void set_rounding_mode(uint32_t id) noexcept;
    void set_rounding_accuracy(uint32_t id) noexcept;
    void set_b(uint32_t id) noexcept;
    void set_mb(uint32_t id) noexcept;

    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

// ── Extension: INTEL (BFloat16Conversion) ────────────────────────────
/**
 * @brief BFloatConversionInstruction — typed word access for BF16 conversion
 * instructions (OpConvertFToBF16INTEL, OpConvertBF16ToFINTEL).
 */
class BFloatConversionInstruction : public Instruction {
public:
    virtual ~BFloatConversionInstruction() = default;
    BFloatConversionInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpConvertFToBF16INTEL); }

    static constexpr std::array<uint32_t, 2> matching_opcodes()
    {
        return {
            static_cast<uint32_t>(spv::Op::OpConvertFToBF16INTEL),
            static_cast<uint32_t>(spv::Op::OpConvertBF16ToFINTEL)
        };
    }

    uint32_t result_type() const noexcept;
    uint32_t value() const noexcept;

    void set_result_type(uint32_t id) noexcept;
    void set_value(uint32_t id) noexcept;

    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

// ── Extension: INTEL (AVC Motion Estimation) ─────────────────────────
/**
 * @brief AvcInstruction — typed word access for AVC motion-estimation
 * instructions. Layouts: [wc, result_type, result, param..., payload] where the
 * payload sits at the final word of each family.
 */
class AvcInstruction : public Instruction {
public:
    virtual ~AvcInstruction() = default;
    AvcInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpSubgroupAvcMceInitializeINTEL); }

    uint32_t result_type() const noexcept;

    /// Payload ID (final word of the instruction).
    uint32_t payload() const noexcept;

    /// First parameter ID.
    uint32_t param1() const noexcept;

    /// Second parameter ID.
    uint32_t param2() const noexcept;

    /// Third parameter ID.
    uint32_t param3() const noexcept;

    void set_result_type(uint32_t id) noexcept;
    void set_payload(uint32_t id) noexcept;
    void set_param1(uint32_t id) noexcept;
    void set_param2(uint32_t id) noexcept;
    void set_param3(uint32_t id) noexcept;

    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

// ── Extension: INTEL (Type Ops) ──────────────────────────────────────
/**
 * @brief TypeInstruction — typed word access for type-related INTEL
 * instructions (result ID held at word index 1).
 */
class TypeInstruction : public Instruction {
public:
    virtual ~TypeInstruction() = default;
    TypeInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpTypeAvcImePayloadINTEL); }

    uint32_t result_id() const noexcept;

    /// Set the result ID.
    void set_result_id(uint32_t id) noexcept;

    /// Set the type ID.
    void set_type_id(uint32_t id) noexcept;

    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;

    /// Re-sync cached result_id_ / type_id_ from raw words using the
    /// SPIRV-Tools operands_ list. Call this after any raw-word mutation
    /// that does not go through set_result_id() / set_type_id().
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;

    /// Trim trailing zero ID operands (GPU driver rejects Id=0).
    void trim_trailing_zeros() noexcept;

    /// Serialize this instruction: copy words, fix word count, swap
    /// IdResultType/IdResult for SPIR-V compliance (parser expects
    /// type_id before result_id for this opcode).
    std::vector<uint32_t> serialize() const override;
};

// ── Extension: INTEL (Simple / Decorator-like ops) ────────────────────
/**
 * @brief SimpleInstruction — typed word access for simple INTEL instructions
 * carrying a single ID at word index 1.
 */
class SimpleInstruction : public Instruction {
public:
    virtual ~SimpleInstruction() = default;
    SimpleInstruction(uint32_t word_count, uint32_t opcode,
        uint32_t result_id, uint32_t type_id,
        std::vector<uint32_t> words, std::vector<Operand> operands)
        : Instruction(word_count, opcode, result_id, type_id,
                      std::move(words), std::move(operands)) {}

    static constexpr uint32_t opcode_id()
    { return static_cast<uint32_t>(spv::Op::OpLoopControlINTEL); }

    static constexpr std::array<uint32_t, 4> matching_opcodes()
    {
        return {
            static_cast<uint32_t>(spv::Op::OpLoopControlINTEL),
            static_cast<uint32_t>(spv::Op::OpRoundFToTF32INTEL),
            static_cast<uint32_t>(spv::Op::OpStochasticRoundFToFINTEL),
            static_cast<uint32_t>(spv::Op::OpPauseINTEL)
        };
    }

    uint32_t id() const noexcept;

    void set_id(uint32_t id) noexcept;
    uint32_t value_id() const noexcept;
    void set_value_id(uint32_t id) noexcept;
    uint32_t seed_id() const noexcept;
    void set_seed_id(uint32_t id) noexcept;
    uint32_t next_seed_id() const noexcept;
    void set_next_seed_id(uint32_t id) noexcept;
    void mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept;
    void set_result_id(uint32_t id) noexcept;
    void set_type_id(uint32_t id) noexcept;
    void remap_id_references(uint32_t old_id, uint32_t new_id) noexcept;
    void trim_trailing_zeros() noexcept;
    std::vector<uint32_t> serialize() const override;
};

}  // namespace spirv_rewriter

#endif  // SPIRV_REWRITER_INSTRUCTION_INTEL_FAMILIES_HPP
