#include "spirv_rewriter_instruction_intel.hpp"

#include <cstdint>
#include <span>
#include <vector>

namespace spirv_rewriter {

// Vtable/typeinfo emission: explicitly defaulted destructors need a definition
// in the translation unit for RTTI (dynamic_cast) to work.
MaskedScatterInstruction::~MaskedScatterInstruction() = default;

// ── OpUCountLeadingZerosINTEL / OpUCountTrailingZerosINTEL ──────────
// The constructor is declared/defined in the header.
// The constructor is declared/defined in the header.

uint32_t UCountZerosInstruction::result_type() const noexcept
{ return words()[2]; }

uint32_t UCountZerosInstruction::operand1() const noexcept
{ return words()[3]; }

uint32_t UCountZerosInstruction::operand2() const noexcept
{ return words()[4]; }

void UCountZerosInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void UCountZerosInstruction::set_operand1(uint32_t id) noexcept
{ words()[3] = id; }

void UCountZerosInstruction::set_operand2(uint32_t id) noexcept
{ words()[4] = id; }

void UCountZerosInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void UCountZerosInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void UCountZerosInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void UCountZerosInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void UCountZerosInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> UCountZerosInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpConstantFunctionPointerINTEL ──────────────────────────────────

uint32_t ConstantFunctionPointerInstruction::result_type() const noexcept
{ return words()[2]; }

uint32_t ConstantFunctionPointerInstruction::function_id() const noexcept
{ return words()[3]; }

void ConstantFunctionPointerInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void ConstantFunctionPointerInstruction::set_function_id(uint32_t id) noexcept
{ words()[3] = id; }

void ConstantFunctionPointerInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void ConstantFunctionPointerInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void ConstantFunctionPointerInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void ConstantFunctionPointerInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void ConstantFunctionPointerInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> ConstantFunctionPointerInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpFunctionPointerCallINTEL ──────────────────────────────────────

uint32_t FunctionPointerCallInstruction::result_type() const noexcept
{ return words()[2]; }

uint32_t FunctionPointerCallInstruction::function_id() const noexcept
{ return words()[3]; }

uint32_t FunctionPointerCallInstruction::operand() const noexcept
{ return words()[4]; }

void FunctionPointerCallInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void FunctionPointerCallInstruction::set_function_id(uint32_t id) noexcept
{ words()[3] = id; }

void FunctionPointerCallInstruction::set_operand(uint32_t id) noexcept
{ words()[4] = id; }

void FunctionPointerCallInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void FunctionPointerCallInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void FunctionPointerCallInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void FunctionPointerCallInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void FunctionPointerCallInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> FunctionPointerCallInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpMaskedGatherINTEL / OpMaskedScatterINTEL ────────────────────────

uint32_t MaskedGatherInstruction::result_type() const noexcept
{ return words()[2]; }

uint32_t MaskedGatherInstruction::ptr_vector_id() const noexcept
{ return words()[3]; }

uint32_t MaskedGatherInstruction::alignment_id() const noexcept
{ return words()[4]; }

uint32_t MaskedGatherInstruction::mask_id() const noexcept
{ return words()[5]; }

uint32_t MaskedGatherInstruction::fill_empty_id() const noexcept
{ return words()[6]; }

void MaskedGatherInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void MaskedGatherInstruction::set_ptr_vector_id(uint32_t id) noexcept
{ words()[3] = id; }

void MaskedGatherInstruction::set_alignment_id(uint32_t id) noexcept
{ words()[4] = id; }

void MaskedGatherInstruction::set_mask_id(uint32_t id) noexcept
{ words()[5] = id; }

void MaskedGatherInstruction::set_fill_empty_id(uint32_t id) noexcept
{ words()[6] = id; }

void MaskedGatherInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void MaskedGatherInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void MaskedGatherInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void MaskedGatherInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void MaskedGatherInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> MaskedGatherInstruction::serialize() const
{ return Instruction::serialize(); }

uint32_t MaskedScatterInstruction::input_vector_id() const noexcept
{ return words()[2]; }

void MaskedScatterInstruction::set_input_vector_id(uint32_t id) noexcept
{ words()[2] = id; }

uint32_t MaskedScatterInstruction::result_type() const noexcept
{ return words()[2]; }

void MaskedScatterInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void MaskedScatterInstruction::set_ptr_vector_id(uint32_t id) noexcept
{ words()[3] = id; }

void MaskedScatterInstruction::set_alignment_id(uint32_t id) noexcept
{ words()[4] = id; }

void MaskedScatterInstruction::set_mask_id(uint32_t id) noexcept
{ words()[5] = id; }

uint32_t MaskedScatterInstruction::fill_empty_id() const noexcept
{ return words()[2]; }

void MaskedScatterInstruction::set_fill_empty_id(uint32_t id) noexcept
{ words()[2] = id; }

void MaskedScatterInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void MaskedScatterInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void MaskedScatterInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void MaskedScatterInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void MaskedScatterInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> MaskedScatterInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpVariableLengthArrayINTEL ──────────────────────────────────────

uint32_t VariableLengthArrayInstruction::result_type() const noexcept
{ return words()[2]; }

uint32_t VariableLengthArrayInstruction::length_id() const noexcept
{ return words()[3]; }

void VariableLengthArrayInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void VariableLengthArrayInstruction::set_length_id(uint32_t id) noexcept
{ words()[3] = id; }

void VariableLengthArrayInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void VariableLengthArrayInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void VariableLengthArrayInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void VariableLengthArrayInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void VariableLengthArrayInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> VariableLengthArrayInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpSaveMemoryINTEL / OpRestoreMemoryINTEL ──────────────────────────

uint32_t SaveMemoryInstruction::ptr_id() const noexcept
{ return words()[1]; }

void SaveMemoryInstruction::set_ptr_id(uint32_t id) noexcept
{ words()[1] = id; }

void SaveMemoryInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void SaveMemoryInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void SaveMemoryInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void SaveMemoryInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void SaveMemoryInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> SaveMemoryInstruction::serialize() const
{ return Instruction::serialize(); }

void RestoreMemoryInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void RestoreMemoryInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void RestoreMemoryInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void RestoreMemoryInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void RestoreMemoryInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> RestoreMemoryInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpSubgroupSwapINTEL ─────────────────────────────────────────────

uint32_t SubgroupSwapInstruction::result_type() const noexcept
{ return words()[2]; }

uint32_t SubgroupSwapInstruction::current_id() const noexcept
{ return words()[3]; }

uint32_t SubgroupSwapInstruction::next_id() const noexcept
{ return words()[4]; }

uint32_t SubgroupSwapInstruction::delta_id() const noexcept
{ return words()[5]; }

void SubgroupSwapInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void SubgroupSwapInstruction::set_current_id(uint32_t id) noexcept
{ words()[3] = id; }

void SubgroupSwapInstruction::set_next_id(uint32_t id) noexcept
{ words()[4] = id; }

void SubgroupSwapInstruction::set_delta_id(uint32_t id) noexcept
{ words()[5] = id; }

void SubgroupSwapInstruction::set_previous_id(uint32_t id) noexcept
{ words()[5] = id; }

void SubgroupSwapInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void SubgroupSwapInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void SubgroupSwapInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void SubgroupSwapInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void SubgroupSwapInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> SubgroupSwapInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpSubgroupBlockRead/Write/ImageBlockIO/BitcastSwap/Prefetch INTEL ─

uint32_t SubgroupBlockInstruction::result_type() const noexcept
{ return words()[2]; }

uint32_t SubgroupBlockInstruction::data_id() const noexcept
{ return words()[3]; }

uint32_t SubgroupBlockInstruction::ptr_id() const noexcept
{ return words()[4]; }

uint32_t SubgroupBlockInstruction::image_id() const noexcept
{ return words()[5]; }

uint32_t SubgroupBlockInstruction::coordinate_id() const noexcept
{ return words()[6]; }

uint32_t SubgroupBlockInstruction::width_id() const noexcept
{ return words()[7]; }

uint32_t SubgroupBlockInstruction::height_id() const noexcept
{ return words()[8]; }

void SubgroupBlockInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void SubgroupBlockInstruction::set_data_id(uint32_t id) noexcept
{ words()[3] = id; }

void SubgroupBlockInstruction::set_ptr_id(uint32_t id) noexcept
{ words()[4] = id; }

void SubgroupBlockInstruction::set_image_id(uint32_t id) noexcept
{ words()[5] = id; }

void SubgroupBlockInstruction::set_coordinate_id(uint32_t id) noexcept
{ words()[6] = id; }

void SubgroupBlockInstruction::set_width_id(uint32_t id) noexcept
{ words()[7] = id; }

void SubgroupBlockInstruction::set_height_id(uint32_t id) noexcept
{ words()[8] = id; }

void SubgroupBlockInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void SubgroupBlockInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void SubgroupBlockInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void SubgroupBlockInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void SubgroupBlockInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> SubgroupBlockInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpConvertHandleToImage/Sampler/SampledImage INTEL ────────────────

uint32_t ConvertHandleInstruction::result_type() const noexcept
{ return words()[2]; }

uint32_t ConvertHandleInstruction::handle_id() const noexcept
{ return words()[3]; }

void ConvertHandleInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void ConvertHandleInstruction::set_handle_id(uint32_t id) noexcept
{ words()[3] = id; }

void ConvertHandleInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void ConvertHandleInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void ConvertHandleInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void ConvertHandleInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void ConvertHandleInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> ConvertHandleInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpClampConvertFToSINTEL / OpClampStochasticRoundFToSINTEL ─────────

uint32_t ClampInstruction::result_type() const noexcept
{ return words()[2]; }

uint32_t ClampInstruction::convert_id() const noexcept
{ return words()[3]; }

uint32_t ClampInstruction::seed_id() const noexcept
{ return words()[4]; }

void ClampInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void ClampInstruction::set_convert_id(uint32_t id) noexcept
{ words()[3] = id; }

void ClampInstruction::set_seed_id(uint32_t id) noexcept
{ words()[4] = id; }

void ClampInstruction::set_next_seed_id(uint32_t id) noexcept
{ words()[5] = id; }

void ClampInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void ClampInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void ClampInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void ClampInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void ClampInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> ClampInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpPredicatedStoreINTEL / OpPredicatedLoadINTEL ────────────────────

uint32_t PredicatedInstruction::result_type() const noexcept
{ return words()[2]; }

uint32_t PredicatedInstruction::ptr_id() const noexcept
{ return words()[3]; }

uint32_t PredicatedInstruction::predicate_id() const noexcept
{ return words()[4]; }

uint32_t PredicatedInstruction::default_value_id() const noexcept
{ return words()[5]; }

uint32_t PredicatedInstruction::object_id() const noexcept
{ return words()[3]; }

uint32_t PredicatedInstruction::store_ptr_id() const noexcept
{ return words()[3]; }

void PredicatedInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void PredicatedInstruction::set_ptr_id(uint32_t id) noexcept
{ words()[3] = id; }

void PredicatedInstruction::set_predicate_id(uint32_t id) noexcept
{ words()[4] = id; }

void PredicatedInstruction::set_default_value_id(uint32_t id) noexcept
{ words()[5] = id; }

void PredicatedInstruction::set_object_id(uint32_t id) noexcept
{ words()[3] = id; }

void PredicatedInstruction::set_store_ptr_id(uint32_t id) noexcept
{ words()[3] = id; }

void PredicatedInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void PredicatedInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void PredicatedInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void PredicatedInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void PredicatedInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> PredicatedInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpAsmCallINTEL / OpAsmTargetINTEL ────────────────────────────────

uint32_t AsmInstruction::result_type() const noexcept
{ return words()[2]; }

uint32_t AsmInstruction::assembly_id() const noexcept
{ return words()[3]; }

void AsmInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void AsmInstruction::set_assembly_id(uint32_t id) noexcept
{ words()[3] = id; }

void AsmInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void AsmInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void AsmInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void AsmInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void AsmInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> AsmInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpSpecConstantTargetINTEL / OpSpecConstantCapabilitiesINTEL ──────

uint32_t SpecConstantInstruction::result_type() const noexcept
{ return words()[2]; }

void SpecConstantInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void SpecConstantInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void SpecConstantInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void SpecConstantInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void SpecConstantInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void SpecConstantInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> SpecConstantInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpConditionalCapabilityINTEL / OpConditionalCopyObjectINTEL /
// OpConditionalEntryPointINTEL / OpConditionalExtensionINTEL ──────────

uint32_t ConditionalInstruction::result_type() const noexcept
{ return words()[2]; }

uint32_t ConditionalInstruction::condition_id() const noexcept
{ return words()[3]; }

uint32_t ConditionalInstruction::extension_id() const noexcept
{ return words()[3]; }

uint32_t ConditionalInstruction::entry_point_id() const noexcept
{ return words()[3]; }

uint32_t ConditionalInstruction::name_id() const noexcept
{ return words()[4]; }

uint32_t ConditionalInstruction::true_value_id() const noexcept
{ return words()[4]; }

uint32_t ConditionalInstruction::false_value_id() const noexcept
{ return words()[5]; }

uint32_t ConditionalInstruction::capability_id() const noexcept
{ return words()[3]; }

void ConditionalInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void ConditionalInstruction::set_condition_id(uint32_t id) noexcept
{ words()[3] = id; }

void ConditionalInstruction::set_extension_id(uint32_t id) noexcept
{ words()[3] = id; }

void ConditionalInstruction::set_entry_point_id(uint32_t id) noexcept
{ words()[3] = id; }

void ConditionalInstruction::set_name_id(uint32_t id) noexcept
{ words()[4] = id; }

void ConditionalInstruction::set_true_value_id(uint32_t id) noexcept
{ words()[4] = id; }

void ConditionalInstruction::set_false_value_id(uint32_t id) noexcept
{ words()[5] = id; }

void ConditionalInstruction::set_capability_id(uint32_t id) noexcept
{ words()[3] = id; }

void ConditionalInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void ConditionalInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void ConditionalInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void ConditionalInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void ConditionalInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> ConditionalInstruction::serialize() const
{ return Instruction::serialize(); }

// ── OpVMEImageINTEL ──────────────────────────────────────────────────

uint32_t VmeImageInstruction::result_type() const noexcept
{ return words()[2]; }

uint32_t VmeImageInstruction::image_id() const noexcept
{ return words()[3]; }

uint32_t VmeImageInstruction::coordinate_id() const noexcept
{ return words()[4]; }

uint32_t VmeImageInstruction::width_id() const noexcept
{ return words()[5]; }

uint32_t VmeImageInstruction::height_id() const noexcept
{ return words()[6]; }

uint32_t VmeImageInstruction::data_id() const noexcept
{ return words()[7]; }

void VmeImageInstruction::set_result_type(uint32_t id) noexcept
{ words()[2] = id; }

void VmeImageInstruction::set_image_id(uint32_t id) noexcept
{ words()[3] = id; }

void VmeImageInstruction::set_coordinate_id(uint32_t id) noexcept
{ words()[4] = id; }

void VmeImageInstruction::set_width_id(uint32_t id) noexcept
{ words()[5] = id; }

void VmeImageInstruction::set_height_id(uint32_t id) noexcept
{ words()[6] = id; }

void VmeImageInstruction::set_data_id(uint32_t id) noexcept
{ words()[7] = id; }

void VmeImageInstruction::mutate(
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{ Instruction::mutate(mutator); }

void VmeImageInstruction::set_result_id(uint32_t id) noexcept
{ Instruction::set_result_id(id); }

void VmeImageInstruction::set_type_id(uint32_t id) noexcept
{ Instruction::set_type_id(id); }

void VmeImageInstruction::remap_id_references(
    uint32_t old_id, uint32_t new_id) noexcept
{ remap_id_references(old_id, new_id); }

void VmeImageInstruction::trim_trailing_zeros() noexcept
{ trim_trailing_zeros(); }

std::vector<uint32_t> VmeImageInstruction::serialize() const
{ return Instruction::serialize(); }

}  // namespace spirv_rewriter
