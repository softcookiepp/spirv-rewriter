// MIT License
//
// Copyright (c) 2024 SPIRV-Rewriter contributors
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and/or to permit persons to whom the Software is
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
 * @file spirv_rewriter_decomposition.cpp
 * @brief SPIR-V operator decomposition implementations.
 */

#include "spirv_rewriter/spirv_rewriter_decomposition.hpp"
#include "spirv_rewriter/spirv_rewriter_core.hpp"
#include "spirv_rewriter/spirv_rewriter_instruction.hpp"

#include <unordered_set>
#include <utility>

namespace spirv_rewriter
{

// ─── Helper: get operand ID at a given operand index ──────────────────

static inline uint32_t get_operand_id(const Instruction& inst, size_t idx)
{
    const auto& words = inst.words();
    // words[0] = wc+opcode (combined), words[1] = result_id, words[2] = type_id
    // operands start at words[3]
    if (words.size() > 3 + idx)
    {
        return words[3 + idx];
    }
    return 0;
}

// ─── Phase 1: Bit field decompositions ────────────────────────────────

/**
 * @brief Decompose OpBitFieldInsert into bitwise operations.
 *
 * bitfieldInsert(base, insert, offset, count):
 *   mask = (~0u >> count)          → ones in rightmost 'count' positions
 *   mask = mask << offset          → shifted to target position
 *   cleared = base & ~mask         → clear target bits in base
 *   shifted = insert << offset     → align insert value
 *   result = cleared | shifted     → merge
 *
 * Produces 5 replacement instructions (plus 1 constant ~0u).
 */
static DecompositionResult
decompose_bitfield_insert(const Instruction& inst, Module& module) noexcept
{
    // Capture at function entry before NRVO zero-init corrupts inst.words_
    const uint32_t base_id = get_operand_id(inst, 0);
    const uint32_t insert_id = get_operand_id(inst, 1);
    const uint32_t offset_id = get_operand_id(inst, 2);
    const uint32_t count_id = get_operand_id(inst, 3);
    const uint32_t type_id = inst.type_id();
    const uint32_t result_id = inst.result_id();
    debug_print("DEBUG BFI: result_id=%u base=%u insert=%u offset=%u count=%u type=%u\n",
            result_id, base_id, insert_id, offset_id, count_id, type_id);

    // Step 0: Create constant 0xFFFFFFFF for the given type
    debug_print("DEBUG BFI: creating const_ones\n");
    auto const_ones = make_constant_int(module, type_id, 0xFFFFFFFF);
    debug_print_if(!const_ones, "DEBUG BFI: const_ones failed\n");
    const uint32_t const_ones_id = const_ones->result_id();
    debug_print("DEBUG BFI: const_ones_id=%u\n", const_ones_id);
    std::vector<std::unique_ptr<Instruction>> instructions;
    instructions.push_back(std::move(const_ones));

    // Step 1: mask = ~0u >> count
    auto shifted = make_shift_right_logical(module, type_id, const_ones_id, count_id);
    if (!shifted) return {};
    const uint32_t shifted_id = shifted->result_id();
    instructions.push_back(std::move(shifted));

    // Step 2: mask = shifted << offset
    auto mask = make_shift_left_logical(module, type_id, shifted_id, offset_id);
    if (!mask) return {};
    const uint32_t mask_id = mask->result_id();
    instructions.push_back(std::move(mask));

    // Step 3: cleared = base & ~mask
    auto not_mask = make_bitwise_not(module, type_id, mask_id);
    if (!not_mask) return {};
    const uint32_t not_mask_id = not_mask->result_id();
    instructions.push_back(std::move(not_mask));

    auto cleared = make_bitwise_and(module, type_id, base_id, not_mask_id);
    if (!cleared) return {};
    const uint32_t cleared_id = cleared->result_id();
    instructions.push_back(std::move(cleared));

    // Step 4: shifted_insert = insert << offset
    auto shifted_insert = make_shift_left_logical(module, type_id, insert_id, offset_id);
    if (!shifted_insert) return {};
    const uint32_t shifted_insert_id = shifted_insert->result_id();
    instructions.push_back(std::move(shifted_insert));

    // Step 5: result = cleared | shifted_insert
    auto merge = make_bitwise_or(module, type_id, cleared_id, shifted_insert_id);
    if (!merge) return {};
    instructions.push_back(std::move(merge));

    // Build result
    DecompositionResult res;
    res.instructions = std::move(instructions);
    res.id_remap[result_id] = res.instructions.back()->result_id();
    return res;
}

/**
 * @brief Decompose OpBitFieldExtract / OpBitFieldSExtract.
 *
 * bitfieldExtract(base, offset, count):
 *   mask = (~0u >> (32 - count))   → 'count' ones
 *   shifted = base >> offset       → shift base right by offset
 *   result = shifted & mask        → extract low 'count' bits
 *
 * For signed: use OpShiftRightArithmetic.
 * For unsigned: use OpShiftRightLogical.
 *
 * Produces 3 replacement instructions (plus 1 constant ~0u and 1 sub).
 */
__attribute__((noinline)) static DecompositionResult
decompose_bitfield_extract(const Instruction& inst, Module& module,
                           bool is_arithmetic) noexcept
{
    // Capture fields at function entry before NRVO zero-init corrupts inst
    const uint32_t base_id = get_operand_id(inst, 0);
    const uint32_t offset_id = get_operand_id(inst, 1);
    const uint32_t count_id = get_operand_id(inst, 2);
    const uint32_t type_id = inst.type_id();

    // Step 0: Create constant 32 (for 32 - count)
    auto const_32 = make_constant_int(module, type_id, 32);
    if (!const_32) return {};
    const uint32_t const_32_id = const_32->result_id();
    std::vector<std::unique_ptr<Instruction>> instructions;
    instructions.push_back(std::move(const_32));

    // Step 0b: ones_count = 32 - count
    auto ones_count = make_isub(module, type_id, const_32_id, count_id);
    if (!ones_count) return {};
    const uint32_t ones_count_id = ones_count->result_id();
    instructions.push_back(std::move(ones_count));

    // Step 1: mask = ~0u >> ones_count (logical right shift of ~0u gives 'count' ones)
    // Create a constant ~0u = 0xFFFFFFFF
    auto const_ones = make_constant_int(module, type_id, 0xFFFFFFFF);
    if (!const_ones) return {};
    const uint32_t const_ones_id = const_ones->result_id();
    instructions.push_back(std::move(const_ones));

    auto mask = make_shift_right_logical(module, type_id, const_ones_id, ones_count_id);
    if (!mask) return {};
    const uint32_t mask_id = mask->result_id();
    instructions.push_back(std::move(mask));

    // Step 2: shifted = base >> offset
    std::unique_ptr<Instruction> shifted;
    if (is_arithmetic)
    {
        shifted = make_shift_right_arithmetic(module, type_id, base_id, offset_id);
    }
    else
    {
        shifted = make_shift_right_logical(module, type_id, base_id, offset_id);
    }
    if (!shifted) return {};
    const uint32_t shifted_id = shifted->result_id();
    instructions.push_back(std::move(shifted));

    // Step 3: extracted = shifted & mask
    auto extracted = make_bitwise_and(module, type_id, shifted_id, mask_id);
    if (!extracted) return {};
    const uint32_t extracted_id = extracted->result_id();
    instructions.push_back(std::move(extracted));

    // Build result
    DecompositionResult res;
    res.instructions = std::move(instructions);
    res.id_remap[inst.result_id()] = extracted_id;

    return res;
}

// ─── Phase 2: FMA decomposition ───────────────────────────────────────

/**
 * @brief Decompose GLSL.std.450 Fma(a, b, c) into FMul + FAdd.
 *
 * fma(a, b, c) = a * b + c
 *
 * Produces 2 replacement instructions.
 */
static DecompositionResult
decompose_fma(const Instruction& inst, Module& module) noexcept
{
    // Capture at function entry before NRVO zero-init corrupts inst.words_
    const uint32_t a_id = get_operand_id(inst, 0);
    const uint32_t b_id = get_operand_id(inst, 1);
    const uint32_t c_id = get_operand_id(inst, 2);
    const uint32_t type_id = inst.type_id();

    // Step 1: prod = a * b
    auto prod = make_fmul(module, type_id, a_id, b_id);
    if (!prod) return {};
    const uint32_t prod_id = prod->result_id();
    std::vector<std::unique_ptr<Instruction>> instructions;
    instructions.push_back(std::move(prod));

    // Step 2: result = prod + c
    auto sum = make_fadd(module, type_id, prod_id, c_id);
    if (!sum) return {};
    instructions.push_back(std::move(sum));

    // Build result
    DecompositionResult res;
    res.instructions = std::move(instructions);
    res.id_remap[inst.result_id()] = res.instructions.back()->result_id();
    return res;
}

// ─── Phase 2: OpSelect decomposition ──────────────────────────────────

/**
 * @brief Decompose OpSelect(condition, true_val, false_val).
 *
 * For integer types (bool condition):
 *   mask = condition ? ~0u : 0u  (bitcast condition to int)
 *   masked_true = true_val & mask
 *   masked_false = false_val & ~mask
 *   result = masked_true | masked_false
 *
 * Produces 5 replacement instructions (plus 1 bitcast).
 *
 * For float types:
 *   cond_bits = bitcast %int condition
 *   mask = cond_bits << 31  (move sign bit to position)
 *   mask_f = bitcast %float mask  (reinterpret as float)
 *   masked_true = true_val & mask_f
 *   not_mask = ~mask
 *   not_mask_f = bitcast %float not_mask
 *   masked_false = false_val & not_mask_f
 *   result = masked_true | masked_false
 *
 * Produces 8 replacement instructions (plus 2 bitcasts).
 */
static DecompositionResult
decompose_select(const Instruction& inst, Module& module) noexcept
{
    // Capture at function entry before NRVO zero-init
    const uint32_t cond_id = get_operand_id(inst, 0);
    const uint32_t true_val_id = get_operand_id(inst, 1);
    const uint32_t false_val_id = get_operand_id(inst, 2);
    const uint32_t type_id = inst.type_id();

    // Determine if the result type is boolean or something else
    // OpSelect condition is always OpTypeBool
    // The result type is the type of true_val/false_val

    // Check if result type is a scalar int/uint (simple case)
    std::shared_ptr<const Instruction> cond_inst = module.find_by_id(cond_id);
    if (!cond_inst) return {};

    // Check if result type is integer (type_id words[2] = 32 for 32-bit int)
    // We check the result type's component count and bit width
    // For simplicity, check if type_id is used with make_type_int
    // by looking at the instruction that created it
    std::shared_ptr<const Instruction> type_inst =
        module.find_first(spv::Op::OpTypeInt);
    bool is_integer = false;
    if (type_inst)
    {
        const auto& type_words = type_inst->words();
        // OpTypeInt has: opcode, type_id, width (word 2), signed (word 3)
        // Find if this type_id matches
        std::vector<std::shared_ptr<const Instruction>> all_ints =
            module.find_all(spv::Op::OpTypeInt);
        for (const auto& t : all_ints)
        {
            if (t->result_id() == type_id)
            {
                is_integer = true;
                break;
            }
        }
    }

    if (is_integer)
    {
        // Integer path: bitcast bool→int, then bitwise ops
        // Step 1: cond_int = OpBitcast %int condition
        auto cond_int = make_bitcast(module, type_id, cond_id);
        if (!cond_int) return {};
        const uint32_t cond_int_id = cond_int->result_id();

        // Step 2: not_cond = OpINot cond_int (0xFFFFFFFF or 0)
        auto not_cond = make_bitwise_not(module, type_id, cond_int_id);
        if (!not_cond) return {};
        const uint32_t not_cond_id = not_cond->result_id();

        // Step 3: masked_true = true_val & cond_int
        auto masked_true = make_bitwise_and(module, type_id, true_val_id, cond_int_id);
        if (!masked_true) return {};
        const uint32_t masked_true_id = masked_true->result_id();

        // Step 4: masked_false = false_val & not_cond
        auto masked_false = make_bitwise_and(module, type_id, false_val_id, not_cond_id);
        if (!masked_false) return {};
        const uint32_t masked_false_id = masked_false->result_id();

        // Step 5: result = masked_true | masked_false
        auto sel = make_bitwise_or(module, type_id, masked_true_id, masked_false_id);
        if (!sel) return {};
        const uint32_t sel_id = sel->result_id();

        // Build result
        DecompositionResult res;
        res.instructions.push_back(std::move(cond_int));
        res.instructions.push_back(std::move(not_cond));
        res.instructions.push_back(std::move(masked_true));
        res.instructions.push_back(std::move(masked_false));
        res.instructions.push_back(std::move(sel));
        res.id_remap[inst.result_id()] = sel_id;
        return res;
    }
    else
    {
        // Float path: bitcast bool→int→float, use bitwise ops on float bits
        // Find the int type (32-bit)
        std::shared_ptr<const Instruction> int_type_inst =
            module.find_first(spv::Op::OpTypeInt);
        uint32_t int_type_id = 0;
        if (int_type_inst)
        {
            int_type_id = int_type_inst->result_id();
        }
        else
        {
            // Create int32 type if not present
            int_type_id = find_next_id(module);
            auto int_type = make_type_int(module, 32, 0);
            if (int_type)
            {
                int_type->set_result_id(int_type_id);
            }
            else
            {
                return {};
            }
        }

        auto cond_int = make_bitcast(module, int_type_id, cond_id);
        if (!cond_int) return {};
        const uint32_t cond_int_id = cond_int->result_id();

        // Step 2: mask = cond_int << 31 (sign bit = condition bit)
        auto const_31 = make_constant_int(module, int_type_id, 31);
        if (!const_31) return {};
        const uint32_t const_31_id = const_31->result_id();

        auto mask_int = make_shift_left_logical(module, int_type_id, cond_int_id, const_31_id);
        if (!mask_int) return {};
        const uint32_t mask_int_id = mask_int->result_id();

        // Step 3: mask_float = OpBitcast %float mask
        auto mask_float = make_bitcast(module, type_id, mask_int_id);
        if (!mask_float) return {};
        const uint32_t mask_float_id = mask_float->result_id();

        // Step 4: masked_true = true_val & mask_float (bitwise)
        auto masked_true = make_bitwise_and(module, type_id, true_val_id, mask_float_id);
        if (!masked_true) return {};
        const uint32_t masked_true_id = masked_true->result_id();

        // Step 5: not_mask_int = ~mask_int
        auto not_mask_int = make_bitwise_not(module, int_type_id, mask_int_id);
        if (!not_mask_int) return {};
        const uint32_t not_mask_int_id = not_mask_int->result_id();

        // Step 6: not_mask_float = OpBitcast %float not_mask_int
        auto not_mask_float = make_bitcast(module, type_id, not_mask_int_id);
        if (!not_mask_float) return {};
        const uint32_t not_mask_float_id = not_mask_float->result_id();

        // Step 7: masked_false = false_val & not_mask_float
        auto masked_false = make_bitwise_and(module, type_id, false_val_id, not_mask_float_id);
        if (!masked_false) return {};
        const uint32_t masked_false_id = masked_false->result_id();

        // Step 8: result = masked_true | masked_false
        auto sel = make_bitwise_or(module, type_id, masked_true_id, masked_false_id);
        if (!sel) return {};
        const uint32_t sel_id = sel->result_id();

        // Build result
        DecompositionResult res;
        if (int_type_inst)
        {
            // int_type_inst was not moved, it's from module
        }
        else
        {
            // Create int32 type if not present (added to instructions)
            auto int_type = make_type_int(module, 32, 0);
            if (int_type)
            {
                int_type->set_result_id(int_type_id);
                res.instructions.push_back(std::move(int_type));
            }
        }
        res.instructions.push_back(std::move(cond_int));
        res.instructions.push_back(std::move(const_31));
        res.instructions.push_back(std::move(mask_int));
        res.instructions.push_back(std::move(mask_float));
        res.instructions.push_back(std::move(masked_true));
        res.instructions.push_back(std::move(not_mask_int));
        res.instructions.push_back(std::move(not_mask_float));
        res.instructions.push_back(std::move(masked_false));
        res.instructions.push_back(std::move(sel));
        res.id_remap[inst.result_id()] = sel_id;
        return res;
    }
}

// ─── Phase 2: OpAny / OpAll decompositions ───────────────────────────

/**
 * @brief Decompose OpAny(bvecN) into a chain of OpLogicalOr.
 *
 * any(vec) = vec.x | vec.y | vec.z | vec.w  (logical OR chain)
 *
 * For a vec4: 3 logical_or operations.
 * For a vec2: 1 logical_or operation.
 * For a vec3: 2 logical_or operations.
 *
 * Produces N-1 replacement instructions plus N composite_extract instructions.
 */
static DecompositionResult
decompose_any_or_all(const Instruction& inst, Module& module, bool is_any) noexcept
{
    const uint32_t vec_id = get_operand_id(inst, 0);

    // Determine the vector's component count
    // Find the OpTypeVector instruction that produced our result type
    // Use explicit type to force correct NRVO calling convention
    // (auto + NRVO can swap 'this' and hidden return param in some compilers)
    std::vector<std::shared_ptr<const Instruction>> all_vec_types =
        module.find_all(spv::Op::OpTypeVector);
    uint32_t comp_count = 0;
    for (const auto& vt : all_vec_types)
    {
        if (vt->result_id() == inst.type_id())
        {
            // OpTypeVector words: [wc, opcode, result_id, component_type, count]
            const auto& words = vt->words();
            if (words.size() >= 5)
            {
                comp_count = words[4];
            }
            break;
        }
    }

    // If we couldn't determine, default to 4 (vec4 is most common)
    if (comp_count == 0) comp_count = 4;

    if (comp_count == 0) return {};
    if (comp_count == 1)
    {
        // Single component: identity
        DecompositionResult res;
        res.id_remap[inst.result_id()] = vec_id;
        return res;
    }

    // Extract each component with OpCompositeExtract
    std::vector<uint32_t> comp_ids;
    for (uint32_t i = 0; i < comp_count; ++i)
    {
        auto ext = make_composite_extract(module, inst.type_id(), vec_id, i);
        if (!ext) return {};
        comp_ids.push_back(ext->result_id());
    }

    // Chain logical operations (left-associative)
    std::vector<std::unique_ptr<Instruction>> instructions;
    uint32_t acc_id = comp_ids[0];
    for (uint32_t i = 1; i < comp_count; ++i)
    {
        std::unique_ptr<Instruction> combined;
        if (is_any)
        {
            combined = make_logical_or(module, inst.type_id(), acc_id, comp_ids[i]);
        }
        else
        {
            combined = make_logical_and(module, inst.type_id(), acc_id, comp_ids[i]);
        }
        if (!combined) return {};
        const uint32_t combined_id = combined->result_id();
        instructions.push_back(std::move(combined));
        acc_id = combined_id;
    }

    // Build result
    DecompositionResult res;
    res.instructions = std::move(instructions);
    res.id_remap[inst.result_id()] = acc_id;
    return res;
}

// ─── Public API ───────────────────────────────────────────────────────

DecompositionResult DecomposeInstruction(const Instruction& inst,
                                         Module& module) noexcept
{
    if (&inst == nullptr) return DecompositionResult{};
    switch (inst.opcode())
    {
        case spv::Op::OpBitFieldInsert:
        {
            auto result = decompose_bitfield_insert(inst, module);
            return result;
        }

        case spv::Op::OpBitFieldUExtract:
        {
            auto result = decompose_bitfield_extract(inst, module, false);
            return result;
        }

        case spv::Op::OpBitFieldSExtract:
        {
            auto result = decompose_bitfield_extract(inst, module, true);
            return result;
        }

        case spv::Op::OpExtInst:
        {
            // GLSL.std.450 Fma(a, b, c)
            // OpExtInst word layout: [wc+opcode, result_id, type_id, set_id, instr_id, op1, op2, op3]
            // Total = 7 words (wc=7). Fma has 3 operands: a, b, c.
            const auto& words = inst.words();
            if (words.size() >= 7)
            {
                auto result = decompose_fma(inst, module);
                return result;
            }
            break;
        }

        case spv::Op::OpSelect:
        {
            auto result = decompose_select(inst, module);
            return result;
        }

        case spv::Op::OpAny:
        {
            auto result = decompose_any_or_all(inst, module, true);
            return result;
        }

        case spv::Op::OpAll:
        {
            auto result = decompose_any_or_all(inst, module, false);
            return result;
        }

        default:
            break;
    }

    return DecompositionResult{};
}

size_t ReplaceInstruction(uint32_t old_id, Module& module) noexcept
{
    std::shared_ptr<const Instruction> old_inst = module.find_by_id(old_id);
    if (!old_inst) return 0;

    auto decomp = DecomposeInstruction(*old_inst, module);
    if (decomp.instructions.empty()) return 0;

    // Find the iterator by iterating
    std::vector<std::unique_ptr<Instruction>>& all =
        const_cast<std::vector<std::unique_ptr<Instruction>>&>(
            module.instructions());

    std::vector<std::unique_ptr<Instruction>>::iterator pos;
    for (pos = all.begin(); pos != all.end(); ++pos)
    {
        if ((*pos)->result_id() == old_id) break;
    }
    if (pos == all.end()) return 0;

    // Insert replacement instructions before the old one
    for (auto& new_inst : decomp.instructions)
    {
        pos = module.insert(pos, std::move(new_inst));
    }

    // Remap ID references in all instructions
    for (auto& other : module.instructions())
    {
        module.remap_id_references(*other, old_id, decomp.id_remap[old_id]);
    }

    // Erase the old instruction
    module.erase(pos);

    return decomp.instructions.size();
}

} // namespace spirv_rewriter
