#include "spirv_rewriter_instruction_intel_families.hpp"

#include <span>
#include <vector>

namespace spirv_rewriter {

// ── ArbitraryFloatInstruction ─────────────────────────────────────────
// The constructor is declared/defined in the header.

uint32_t ArbitraryFloatInstruction::result_type() const noexcept
{ return words()[1]; }

uint32_t ArbitraryFloatInstruction::a() const noexcept
{ return words()[2]; }

uint32_t ArbitraryFloatInstruction::ma() const noexcept
{ return words()[3]; }

uint32_t ArbitraryFloatInstruction::mresult() const noexcept
{ return words()[4]; }

uint32_t ArbitraryFloatInstruction::subnormal() const noexcept
{ return words()[5]; }

uint32_t ArbitraryFloatInstruction::rounding() const noexcept
{ return words()[6]; }

uint32_t ArbitraryFloatInstruction::accuracy() const noexcept
{ return words()[7]; }

uint32_t ArbitraryFloatInstruction::m1() const noexcept
{ return words()[8]; }

uint32_t ArbitraryFloatInstruction::mout() const noexcept
{ return words()[9]; }

uint32_t ArbitraryFloatInstruction::enable_subnormals() const noexcept
{ return words()[10]; }

uint32_t ArbitraryFloatInstruction::rounding_mode() const noexcept
{ return words()[11]; }

uint32_t ArbitraryFloatInstruction::rounding_accuracy() const noexcept
{ return words()[12]; }

uint32_t ArbitraryFloatInstruction::b() const noexcept
{ return words()[13]; }

uint32_t ArbitraryFloatInstruction::mb() const noexcept
{ return words()[14]; }

void ArbitraryFloatInstruction::set_result_type(uint32_t id) noexcept
{ words()[1] = id; }

void ArbitraryFloatInstruction::set_a(uint32_t id) noexcept
{ words()[2] = id; }

void ArbitraryFloatInstruction::set_ma(uint32_t id) noexcept
{ words()[3] = id; }

void ArbitraryFloatInstruction::set_mresult(uint32_t id) noexcept
{ words()[4] = id; }

void ArbitraryFloatInstruction::set_subnormal(uint32_t id) noexcept
{ words()[5] = id; }

void ArbitraryFloatInstruction::set_rounding(uint32_t id) noexcept
{ words()[6] = id; }

void ArbitraryFloatInstruction::set_accuracy(uint32_t id) noexcept
{ words()[7] = id; }

void ArbitraryFloatInstruction::set_m1(uint32_t id) noexcept
{ words()[8] = id; }

void ArbitraryFloatInstruction::set_mout(uint32_t id) noexcept
{ words()[9] = id; }

void ArbitraryFloatInstruction::set_enable_subnormals(uint32_t id) noexcept
{ words()[10] = id; }

void ArbitraryFloatInstruction::set_rounding_mode(uint32_t id) noexcept
{ words()[11] = id; }

void ArbitraryFloatInstruction::set_rounding_accuracy(uint32_t id) noexcept
{ words()[12] = id; }

void ArbitraryFloatInstruction::set_b(uint32_t id) noexcept
{ words()[13] = id; }

void ArbitraryFloatInstruction::set_mb(uint32_t id) noexcept
{ words()[14] = id; }

void ArbitraryFloatInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void ArbitraryFloatInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void ArbitraryFloatInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void ArbitraryFloatInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void ArbitraryFloatInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> ArbitraryFloatInstruction::serialize() const
{ return Instruction::serialize(); }

// ── BFloatConversionInstruction ────────────────────────────────────────
// The constructor is declared/defined in the header.

uint32_t BFloatConversionInstruction::result_type() const noexcept
{ return words()[1]; }

uint32_t BFloatConversionInstruction::value() const noexcept
{ return words()[2]; }

void BFloatConversionInstruction::set_result_type(uint32_t id) noexcept
{ words()[1] = id; }

void BFloatConversionInstruction::set_value(uint32_t id) noexcept
{ words()[2] = id; }

void BFloatConversionInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void BFloatConversionInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void BFloatConversionInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void BFloatConversionInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void BFloatConversionInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> BFloatConversionInstruction::serialize() const
{ return Instruction::serialize(); }

// ── AvcInstruction ─────────────────────────────────────────────────────
// The constructor is declared/defined in the header.

uint32_t AvcInstruction::result_type() const noexcept
{ return words()[1]; }

uint32_t AvcInstruction::payload() const noexcept
{ return words()[words().size() - 1]; }

uint32_t AvcInstruction::param1() const noexcept
{ return words()[2]; }

uint32_t AvcInstruction::param2() const noexcept
{ return words()[3]; }

uint32_t AvcInstruction::param3() const noexcept
{ return words()[4]; }

void AvcInstruction::set_result_type(uint32_t id) noexcept
{ words()[1] = id; }

void AvcInstruction::set_payload(uint32_t id) noexcept
{ words()[words().size() - 1] = id; }

void AvcInstruction::set_param1(uint32_t id) noexcept
{ words()[2] = id; }

void AvcInstruction::set_param2(uint32_t id) noexcept
{ words()[3] = id; }

void AvcInstruction::set_param3(uint32_t id) noexcept
{ words()[4] = id; }

void AvcInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void AvcInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void AvcInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void AvcInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void AvcInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> AvcInstruction::serialize() const
{ return Instruction::serialize(); }

// ── TypeInstruction ────────────────────────────────────────────────────
// The constructor is declared/defined in the header.

uint32_t TypeInstruction::result_id() const noexcept
{ return words()[1]; }

void TypeInstruction::set_result_id(uint32_t id) noexcept
{ words()[1] = id; }

void TypeInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void TypeInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void TypeInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void TypeInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> TypeInstruction::serialize() const
{ return Instruction::serialize(); }

// ── SimpleInstruction ──────────────────────────────────────────────────
// The constructor is declared/defined in the header.

uint32_t SimpleInstruction::id() const noexcept
{ return words()[1]; }

uint32_t SimpleInstruction::value_id() const noexcept
{ return words()[2]; }

void SimpleInstruction::set_id(uint32_t id) noexcept
{ words()[1] = id; }

void SimpleInstruction::set_value_id(uint32_t id) noexcept
{ words()[2] = id; }

uint32_t SimpleInstruction::seed_id() const noexcept
{ return words()[4]; }

void SimpleInstruction::set_seed_id(uint32_t id) noexcept
{ words()[4] = id; }

uint32_t SimpleInstruction::next_seed_id() const noexcept
{ return words()[5]; }

void SimpleInstruction::set_next_seed_id(uint32_t id) noexcept
{ words()[5] = id; }

void SimpleInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void SimpleInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void SimpleInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void SimpleInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void SimpleInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> SimpleInstruction::serialize() const
{ return Instruction::serialize(); }

}  // namespace spirv_rewriter
