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

// Forward declarations for file-local helpers used later in this file.
static std::unique_ptr<Instruction>
make_atomic_compare_exchange_impl(Module& module, spv::Op opcode,
                                  uint32_t result_type_id, uint32_t target_id,
                                  uint32_t equal_scope_id,
                                  uint32_t unequal_scope_id,
                                  uint32_t equal_semantics_id,
                                  uint32_t unequal_semantics_id,
                                  uint32_t value_id, uint32_t mask_id);
static std::unique_ptr<Instruction>
make_gnu_unary_op(Module& module, spv::Op opcode,
                  uint32_t result_type_id, spv::GroupOperation group_op,
                  uint32_t operand_id);

// Minimum word count for a SPIR-V opcode according to the spec.
// Returns 0 for unknown opcodes (no minimum required).

// ── Helpers ────────────────────────────────────────────────────────────────
// ── Word count table: fixed-operand opcodes (min == max) ──────────────────
struct WordCountEntry
{
    spv::Op opcode;
    uint16_t wc;
};

inline constexpr std::array<WordCountEntry, 97> word_count_table = {{
    {spv::Op::OpAtomicCompareExchangeWeak, 7},
    {spv::Op::OpAtomicExchange, 7},
    {spv::Op::OpAtomicIDecrement, 6},
    {spv::Op::OpAtomicLoad, 6},
    {spv::Op::OpAtomicStore, 7},
    {spv::Op::OpAtomicUMax, 7},
    {spv::Op::OpAtomicXor, 7},
    {spv::Op::OpBitFieldInsert, 6},
    {spv::Op::OpBitFieldSExtract, 5},
    {spv::Op::OpBitReverse, 4},
    {spv::Op::OpCommitReadPipe, 4},
    {spv::Op::OpCommitWritePipe, 4},
    {spv::Op::OpConstantComposite, 4},
    {spv::Op::OpControlBarrier, 5},
    {spv::Op::OpCopyObject, 4},
    {spv::Op::OpCreateUserEvent, 5},
    {spv::Op::OpExtInst, 5},
    {spv::Op::OpFunction, 6},
    {spv::Op::OpFunctionParameter, 4},
    {spv::Op::OpGroupAsyncCopy, 8},
    {spv::Op::OpGroupBroadcast, 5},
    {spv::Op::OpGroupFAdd, 5},
    {spv::Op::OpGroupFMax, 5},
    {spv::Op::OpGroupFMin, 5},
    {spv::Op::OpGroupIAdd, 5},
    {spv::Op::OpGroupMemberDecorate, 3},
    {spv::Op::OpGroupNonUniformAny, 4},
    {spv::Op::OpGroupNonUniformBallotBitExtract, 5},
    {spv::Op::OpGroupNonUniformBroadcast, 5},
    {spv::Op::OpGroupNonUniformLogicalXor, 5},
    {spv::Op::OpGroupNonUniformShuffleDown, 6},
    {spv::Op::OpGroupNonUniformShuffleXor, 5},
    {spv::Op::OpGroupSMax, 5},
    {spv::Op::OpGroupSMin, 5},
    {spv::Op::OpGroupUMax, 5},
    {spv::Op::OpGroupUMin, 5},
    {spv::Op::OpImage, 4},
    {spv::Op::OpImageDrefGather, 12},
    {spv::Op::OpImageFetch, 9},
    {spv::Op::OpImageGather, 11},
    {spv::Op::OpImageQueryFormat, 5},
    {spv::Op::OpImageQueryLevels, 5},
    {spv::Op::OpImageQueryLod, 7},
    {spv::Op::OpImageQueryOrder, 5},
    {spv::Op::OpImageQuerySamples, 5},
    {spv::Op::OpImageQuerySize, 5},
    {spv::Op::OpImageQuerySizeLod, 6},
    {spv::Op::OpImageRead, 10},
    {spv::Op::OpImageSampleDrefExplicitLod, 12},
    {spv::Op::OpImageSampleDrefImplicitLod, 12},
    {spv::Op::OpImageSampleExplicitLod, 12},
    {spv::Op::OpImageSampleImplicitLod, 11},
    {spv::Op::OpImageSampleProjDrefExplicitLod, 13},
    {spv::Op::OpImageSampleProjDrefImplicitLod, 13},
    {spv::Op::OpImageSampleProjExplicitLod, 13},
    {spv::Op::OpImageSampleProjImplicitLod, 12},
    {spv::Op::OpImageSparseDrefGather, 12},
    {spv::Op::OpImageSparseFetch, 9},
    {spv::Op::OpImageSparseGather, 11},
    {spv::Op::OpImageSparseRead, 10},
    {spv::Op::OpImageSparseSampleDrefExplicitLod, 12},
    {spv::Op::OpImageSparseSampleDrefImplicitLod, 12},
    {spv::Op::OpImageSparseSampleExplicitLod, 12},
    {spv::Op::OpImageSparseSampleImplicitLod, 11},
    {spv::Op::OpImageSparseTexelsResident, 4},
    {spv::Op::OpImageTexelPointer, 6},
    {spv::Op::OpImageWrite, 10},
    {spv::Op::OpLabel, 3},
    {spv::Op::OpLogicalAnd, 5},
    {spv::Op::OpLogicalNot, 4},
    {spv::Op::OpLoopMerge, 4},
    {spv::Op::OpMemberDecorate, 4},
    {spv::Op::OpMemoryBarrier, 4},
    {spv::Op::OpNamedBarrierInitialize, 4},
    {spv::Op::OpNop, 2},
    {spv::Op::OpNot, 4},
    {spv::Op::OpPhi, 7},
    {spv::Op::OpReadPipe, 9},
    {spv::Op::OpReserveReadPipePackets, 6},
    {spv::Op::OpReserveWritePipePackets, 5},
    {spv::Op::OpReservedReadPipe, 11},
    {spv::Op::OpReservedWritePipe, 10},
    {spv::Op::OpReturn, 2},
    {spv::Op::OpSampledImage, 4},
    {spv::Op::OpSelect, 6},
    {spv::Op::OpSpecConstantComposite, 4},
    {spv::Op::OpSpecConstantOp, 4},
    {spv::Op::OpStore, 5},
    {spv::Op::OpTranspose, 4},
    {spv::Op::OpTypeImage, 4},
    {spv::Op::OpTypePipe, 3},
    {spv::Op::OpTypeSampledImage, 4},
    {spv::Op::OpTypeVector, 5},
    {spv::Op::OpUGreaterThanEqual, 5},
    {spv::Op::OpUndef, 3},
    {spv::Op::OpVariable, 4},
    {spv::Op::OpWritePipe, 8}
}};

// Linear scan of the table (97 entries — fast enough for builder paths)
static uint16_t get_word_count_from_table(spv::Op opcode)
{
    for (const auto &entry : word_count_table)
    {
        if (entry.opcode == opcode)
            return entry.wc;
    }
    return 0;
}

static uint16_t get_min_word_count(spv::Op opcode)
{
    switch (opcode)
    {
        // Variable-operand opcodes: return 0 for min (handled in max below)
        case spv::Op::OpDecorate:
        case spv::Op::OpGroupDecorate:
            return 0;
        default:
            return get_word_count_from_table(opcode);
    }
}

static uint16_t get_max_word_count(spv::Op opcode)
{
    switch (opcode)
    {
        // Variable-operand opcodes: return their max word count
        case spv::Op::OpDecorate: return 4;
        case spv::Op::OpGroupDecorate: return 3;
        default:
            return get_word_count_from_table(opcode);
    }
}


std::unique_ptr<Instruction> make_instruction(Module& module,
    uint16_t word_count, spv::Op opcode)
{
    const uint16_t min_wc = get_min_word_count(opcode);
    if (min_wc > 0 && word_count < min_wc)
    {
        debug_print("SPIRV-REWRITER: make_instruction: opcode 0x%x word_count %u < "
            "minimum %u\n", static_cast<unsigned>(opcode),
            static_cast<unsigned>(word_count), static_cast<unsigned>(min_wc));
    }

    const uint16_t max_wc = get_max_word_count(opcode);
    if (max_wc > 0 && word_count > max_wc)
    {
        debug_print("SPIRV-REWRITER: make_instruction: opcode 0x%x word_count %u > "
            "maximum %u\n", static_cast<unsigned>(opcode),
            static_cast<unsigned>(word_count), static_cast<unsigned>(max_wc));
    }

    const uint32_t id = find_next_id(module);
    if (id == 0) return nullptr;

    std::unique_ptr<Instruction> inst(new Instruction(word_count));
    inst->words()[0] = (static_cast<uint32_t>(word_count) << 16) |
                       static_cast<uint32_t>(opcode);

    // Set the result_id in the appropriate position.
    // Most instructions have IdResult at words[1], but some (e.g. OpVariable)
    // have IdResultType at words[1] and IdResult at words[2].
    if (opcode == spv::Op::OpVariable) {
        // OpVariable: [1]=IdResultType, [2]=IdResult, [3]=StorageClass
        inst->words()[2] = id;
    } else {
        // General case: [1]=IdResult
        if (word_count >= 2)
            inst->words()[1] = id;
    }
    inst->opcode() = static_cast<uint32_t>(opcode);
    inst->set_result_id(id);
    inst->set_type_id(0);
    return inst;
}

/**
 * @brief Helper for unary instructions with result type and one operand.
 *
 * Word layout: [0]=wc+opcode, [1]=result_id, [2]=result_type_id, [3]=operand_id
 */
std::unique_ptr<Instruction>
make_unary(Module& module, uint16_t word_count, spv::Op opcode,
           uint32_t result_type_id, uint32_t operand_id)
{
    std::unique_ptr<Instruction> inst = make_instruction(module, word_count, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Helper for binary instructions with result type and two operands.
 *
 * Word layout: [0]=wc+opcode, [1]=result_id, [2]=result_type_id, [3]=left_id, [4]=right_id
 */
std::unique_ptr<Instruction>
make_binary(Module& module, uint16_t word_count, spv::Op opcode,
            uint32_t result_type_id, uint32_t left_id, uint32_t right_id)
{
    std::unique_ptr<Instruction> inst = make_instruction(module, word_count, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Helper for ternary instructions with result type and three operands.
 *
 * Word layout: [0]=wc+opcode, [1]=result_id, [2]=result_type_id, [3]=op1_id, [4]=op2_id, [5]=op3_id
 */
std::unique_ptr<Instruction>
make_ternary(Module& module, uint16_t word_count, spv::Op opcode,
             uint32_t result_type_id, uint32_t op1_id, uint32_t op2_id, uint32_t op3_id)
{
    std::unique_ptr<Instruction> inst = make_instruction(module, word_count, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = op1_id;
    inst->words()[4] = op2_id;
    inst->words()[5] = op3_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Type builders ──────────────────────────────────────────────────

/**
 * @brief Helper for two-operand type instructions (OpTypePointer, OpTypeArray, etc.)
 *
 * Word layout: [0]=wc+opcode, [1]=result_id, [2]=op1, [3]=op2
 */
std::unique_ptr<Instruction>
make_two_operand_type(Module& module, uint16_t word_count, spv::Op opcode,
                      uint32_t op1, uint32_t op2, bool set_type_id)
{
    std::unique_ptr<Instruction> inst = make_instruction(module, word_count, opcode);
    inst->words()[2] = op1;
    inst->words()[3] = op2;
    if (set_type_id) {
        inst->set_type_id(op1);
    }
    return inst;
}

std::unique_ptr<Instruction>
make_type_pointer(Module& module, spv::StorageClass storage_class,
                  uint32_t type_id)
{
    return make_two_operand_type(module, 4, spv::Op::OpTypePointer,
                                 static_cast<uint32_t>(storage_class), type_id, false);
}

std::unique_ptr<Instruction>
make_type_array(Module& module, uint32_t element_type_id,
                uint32_t num_elements_id)
{
    return make_two_operand_type(module, 4, spv::Op::OpTypeArray,
                                 element_type_id, num_elements_id, true);
}

std::unique_ptr<Instruction>
make_type_vector(Module& module, uint32_t component_type_id,
                 uint32_t component_count)
{
    // OpTypeVector: [wc+Op, Result Id, Component Type, Component Count] = 4 words
    // The SpirvTools parser reads words[1] as result_id and words[2] as component_type.
    std::unique_ptr<Instruction> inst(new Instruction(4));
    inst->mutable_words()[0] = (4U << 16) | spv::Op::OpTypeVector;
    inst->mutable_words()[1] = find_next_id(module); // result id (SpirvTools parser reads this as result_id)
    inst->mutable_words()[2] = component_type_id;    // component type (SpirvTools parser reads this as component_type)
    inst->mutable_words()[3] = component_count;
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpTypeVector);
    inst->set_result_id(inst->mutable_words()[1]);
    inst->set_type_id(component_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_type_sampled_image(Module& module, uint32_t image_type_id)
{
    return make_two_operand_type(module, 4, spv::Op::OpTypeSampledImage,
                                 image_type_id, 0, true);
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

// ── Function type builder ──────────────────────────────────────────

std::unique_ptr<Instruction>
make_type_function(Module& module, uint32_t return_type_id,
                   std::span<const uint32_t> parameter_type_ids)
{
    const uint16_t wc = static_cast<uint16_t>(4 + parameter_type_ids.size());
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpTypeFunction);
    inst->words()[2] = return_type_id;
    for (size_t i = 0; i < parameter_type_ids.size(); ++i) {
        inst->words()[3 + i] = parameter_type_ids[i];
    }
    inst->set_type_id(return_type_id);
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

std::unique_ptr<Instruction>
make_type_bool(Module& module)
{
    return make_instruction(module, 3, spv::Op::OpTypeBool);
}

std::unique_ptr<Instruction>
make_type_sampler(Module& module)
{
    return make_instruction(module, 3, spv::Op::OpTypeSampler);
}

// ── Variable builder ──────────────────────────────────────────────

std::unique_ptr<Instruction>
make_variable(Module& module, uint32_t type_id,
              uint32_t descriptor_set, uint32_t binding)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpVariable);
    // OpVariable word layout (per SPIR-V grammar):
    //   [0]=wc+opcode, [1]=IdResultType (the pointer type), [2]=IdResult, [3]=StorageClass
    // make_instruction already set words()[1]=id (result_id) and
    // set_result_id(id) which sets IdResult at offset 2.
    // We need to: set IdResultType at offset 1 to type_id, and keep IdResult at offset 2.
    inst->words()[1] = type_id;  // IdResultType = pointer type
    inst->words()[3] = 0u;       // storage class (set by caller)
    inst->set_type_id(type_id);

    const uint32_t id = inst->result_id();
    debug_print("make_variable: id=%u type_id=%u words[1]=%u\n", id, type_id, inst->words()[1]);
    debug_print("make_variable: id=%u\n", id);
    module.add_decoration(id, spv::DecorationDescriptorSet,
                          std::span<const uint32_t>(&descriptor_set, 1));
    debug_print("make_variable: after add_decoration1\n");
    module.add_decoration(id, spv::DecorationBinding,
                          std::span<const uint32_t>(&binding, 1));
    debug_print("make_variable: after add_decoration2\n");

    return inst;
}

// ── Constant builders ──────────────────────────────────────────────

/**
 * @brief Helper for single-value OpConstant instructions.
 *
 * Word layout: [0]=wc+opcode, [1]=result_id, [2]=type_id, [3]=value
 */
std::unique_ptr<Instruction>
make_constant(Module& module, uint16_t word_count, uint32_t type_id,
              uint32_t value)
{
    std::unique_ptr<Instruction> inst = make_instruction(module, word_count, spv::Op::OpConstant);
    inst->words()[2] = type_id;
    inst->words()[3] = value;
    inst->set_type_id(type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_constant_int(Module& module, uint32_t type_id, uint32_t value)
{
    return make_constant(module, 4, type_id, value);
}

std::unique_ptr<Instruction>
make_constant_int64(Module& module, uint32_t type_id,
                    uint32_t value_hi, uint32_t value_lo)
{
    std::unique_ptr<Instruction> inst = make_constant(module, 5, type_id, value_lo);
    inst->words()[4] = value_hi;
    return inst;
}

std::unique_ptr<Instruction>
make_constant_float(Module& module, uint32_t type_id, float value)
{
    return make_constant(module, 4, type_id, std::bit_cast<uint32_t>(value));
}

std::unique_ptr<Instruction>
make_constant_double(Module& module, uint32_t type_id, double value)
{
    const uint64_t bits = std::bit_cast<uint64_t>(value);
    std::unique_ptr<Instruction> inst = make_constant(module, 5, type_id,
                                                      static_cast<uint32_t>(bits));
    inst->words()[4] = static_cast<uint32_t>(bits >> 32);
    return inst;
}

// ── Decoration builders ────────────────────────────────────────────

/**
 * @brief Helper for single-operand decoration instructions (OpDecorate).
 *
 * Word layout: [0]=wc+opcode, [1]=target_id, [2]=decoration, [3]=operand
 */
std::unique_ptr<Instruction>
make_single_operand_decoration(Module& module, uint32_t target_id,
                               spv::Decoration decor, uint32_t operand)
{
    std::unique_ptr<Instruction> inst = make_instruction(module, 4, spv::Op::OpDecorate);
    inst->words()[1] = target_id;
    inst->words()[2] = static_cast<uint32_t>(decor);
    inst->words()[3] = operand;
    return inst;
}

std::unique_ptr<Instruction>
make_decoration_descriptor_set(Module& module, uint32_t target_id,
                               uint32_t descriptor_set)
{
    return make_single_operand_decoration(module, target_id,
                                          spv::DecorationDescriptorSet, descriptor_set);
}

std::unique_ptr<Instruction>
make_decoration_binding(Module& module, uint32_t target_id,
                        uint32_t binding)
{
    return make_single_operand_decoration(module, target_id,
                                          spv::DecorationBinding, binding);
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
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc, spv::Op::OpReturnValue);
    inst->words()[2] = value_id;
    return inst;
}

// ── Unary arithmetic / conversion builders ─────────────────────────

#define MAKE_UNARY(fn_name, opcode) \
std::unique_ptr<Instruction> \
make_##fn_name(Module& module, uint32_t result_type_id, uint32_t operand_id) \
{ \
    return make_unary(module, 4, spv::Op::opcode, result_type_id, operand_id); \
}
MAKE_UNARY(bitcast, OpBitcast)
MAKE_UNARY(snegate, OpSNegate)
MAKE_UNARY(fnegate, OpFNegate)
MAKE_UNARY(bitwise_not, OpNot)
MAKE_UNARY(logical_not, OpLogicalNot)
#undef MAKE_UNARY

// ── Binary arithmetic builders ─────────────────────────────────────

#define MAKE_BINARY(fn_name, opcode) \
std::unique_ptr<Instruction> \
make_##fn_name(Module& module, uint32_t result_type_id, \
               uint32_t left_id, uint32_t right_id) \
{ \
    return make_binary(module, 5, spv::Op::opcode, result_type_id, left_id, right_id); \
}
MAKE_BINARY(iadd, OpIAdd)
MAKE_BINARY(isub, OpISub)
MAKE_BINARY(imul, OpIMul)
MAKE_BINARY(sdiv, OpSDiv)
MAKE_BINARY(umod, OpUMod)
MAKE_BINARY(fadd, OpFAdd)
MAKE_BINARY(fsub, OpFSub)
MAKE_BINARY(fmul, OpFMul)
MAKE_BINARY(fdiv, OpFDiv)
MAKE_BINARY(frem, OpFRem)
MAKE_BINARY(fmod, OpFMod)
MAKE_BINARY(bitwise_and, OpBitwiseAnd)
MAKE_BINARY(bitwise_or, OpBitwiseOr)
MAKE_BINARY(bitwise_xor, OpBitwiseXor)
MAKE_BINARY(shift_right_logical, OpShiftRightLogical)
MAKE_BINARY(shift_left_logical, OpShiftLeftLogical)
MAKE_BINARY(shift_right_arithmetic, OpShiftRightArithmetic)
MAKE_BINARY(iequal, OpIEqual)
MAKE_BINARY(inot_equal, OpINotEqual)
MAKE_BINARY(sgreater_than, OpSGreaterThan)
MAKE_BINARY(sless_than, OpSLessThan)
MAKE_BINARY(sgreater_equal, OpSGreaterThanEqual)
MAKE_BINARY(sless_equal, OpSLessThanEqual)
MAKE_BINARY(logical_and, OpLogicalAnd)
MAKE_BINARY(logical_or, OpLogicalOr)
MAKE_BINARY(logical_not, OpLogicalNot)
MAKE_BINARY(u_greater_than, OpUGreaterThan)
MAKE_BINARY(u_greater_than_equal, OpUGreaterThanEqual)
MAKE_BINARY(u_less_than, OpULessThan)
MAKE_BINARY(u_less_than_equal, OpULessThanEqual)
MAKE_BINARY(f_ord_equal, OpFOrdEqual)
MAKE_BINARY(f_ord_not_equal, OpFOrdNotEqual)
MAKE_BINARY(f_ord_less_than, OpFOrdLessThan)
MAKE_BINARY(f_ord_greater_than, OpFOrdGreaterThan)
MAKE_BINARY(f_ord_less_than_equal, OpFOrdLessThanEqual)
MAKE_BINARY(f_ord_greater_than_equal, OpFOrdGreaterThanEqual)
MAKE_BINARY(f_unord_equal, OpFUnordEqual)
MAKE_BINARY(f_unord_not_equal, OpFUnordNotEqual)
MAKE_BINARY(f_unord_less_than, OpFUnordLessThan)
MAKE_BINARY(f_unord_greater_than, OpFUnordGreaterThan)
MAKE_BINARY(f_unord_less_than_equal, OpFUnordLessThanEqual)
MAKE_BINARY(f_unord_greater_than_equal, OpFUnordGreaterThanEqual)
#undef MAKE_BINARY

// ── Ternary builders ───────────────────────────────────────────────

#define MAKE_TERNARY(fn_name, opcode) \
std::unique_ptr<Instruction> \
make_##fn_name(Module& module, uint32_t result_type_id, \
               uint32_t a_id, uint32_t b_id, uint32_t c_id) \
{ \
    return make_ternary(module, 6, spv::Op::opcode, result_type_id, a_id, b_id, c_id); \
}
MAKE_TERNARY(select, OpSelect)
#undef MAKE_TERNARY

// ── Type builders (additional) ─────────────────────────────────────

std::unique_ptr<Instruction>
make_type_int(Module& module, uint32_t width, bool signedness)
{
    // OpTypeInt: [wc+Op, ResultId, ResultType(0), Width, Signedness] = 5 words
    // The SpirvTools parser reads IdResultType from words[2] and LiteralInteger(width) from words[3].
    std::unique_ptr<Instruction> inst(new Instruction(5));
    inst->mutable_words()[0] = (5U << 16) | spv::Op::OpTypeInt;
    inst->mutable_words()[1] = find_next_id(module);  // result_id
    inst->mutable_words()[2] = 0;                     // result_type (0 for basic types)
    inst->mutable_words()[3] = width;                 // width
    inst->mutable_words()[4] = signedness ? 1u : 0u; // signedness
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpTypeInt);
    inst->set_result_id(inst->mutable_words()[1]);
    inst->set_type_id(0);
    return inst;
}

std::unique_ptr<Instruction>
make_type_float(Module& module, uint32_t bits)
{
    // OpTypeFloat: [wc+Op, ResultId, Width, FpEncoding=0] = 4 words
    // The SpirvTools SPIR-V 1.6 parser reads width from words[2] when
    // FpEncoding (words[3]) is 0 (unset).
    std::unique_ptr<Instruction> inst(new Instruction(4));
    inst->mutable_words()[0] = (4U << 16) | spv::Op::OpTypeFloat;
    inst->mutable_words()[1] = find_next_id(module);  // result_id
    inst->mutable_words()[2] = bits;                  // width (parser reads here when FpEnc=0)
    inst->mutable_words()[3] = 0;                     // FpEncoding (0 = unset)
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpTypeFloat);
    inst->set_result_id(inst->mutable_words()[1]);
    inst->set_type_id(0);
    return inst;
}

std::unique_ptr<Instruction>
make_type_matrix(Module& module, uint32_t component_vec_id,
                 uint32_t column_count)
{
    // SPIR-V 1.3+ OpTypeMatrix: [wc+Op, IdResultType, IdResult, IdRef(ColumnType), LitInt]
    // = 5 words.
    // For a matrix, the result_type is the column type (the vector).
    uint32_t column_type_id = component_vec_id;  // fallback
    uint32_t result_type_id = component_vec_id;  // result_type = column vector type
    auto vec = module.find_by_id(component_vec_id);
    if (vec && vec->opcode() == static_cast<uint32_t>(spv::Op::OpTypeVector)
        && vec->words().size() > 2)
    {
        // component type is at words[2] in a standard 4-word OpTypeVector
        column_type_id = vec->words()[2];
    }

    uint32_t result_id = find_next_id(module);
    std::unique_ptr<Instruction> inst(new Instruction(5));
    inst->mutable_words()[0] = (5U << 16) | static_cast<uint32_t>(spv::Op::OpTypeMatrix);
    inst->mutable_words()[1] = result_type_id;      // IdResultType (column vector type)
    inst->mutable_words()[2] = result_id;            // IdResult
    inst->mutable_words()[3] = column_type_id;       // IdRef (column type)
    inst->mutable_words()[4] = column_count;         // LiteralInteger
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpTypeMatrix);
    inst->set_result_id(result_id);
    inst->set_type_id(column_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_type_runtime_array(Module& module, uint32_t element_type_id)
{
    return make_two_operand_type(module, 4, spv::Op::OpTypeRuntimeArray,
                                 element_type_id, 0u, false);
}

std::unique_ptr<Instruction>
make_type_forward_pointer(Module& module, uint32_t pointer_type_id,
                          spv::StorageClass storage_class)
{
    // OpTypeForwardPointer has no result ID
    const uint16_t wc = 4;
    std::unique_ptr<Instruction> inst(new Instruction(wc));
    inst->words()[0] = (static_cast<uint32_t>(wc) << 16) |
                       static_cast<uint32_t>(spv::Op::OpTypeForwardPointer);
    inst->words()[2] = pointer_type_id;
    inst->words()[3] = static_cast<uint32_t>(storage_class);
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpTypeForwardPointer);
    inst->set_result_id(0);
    inst->set_type_id(0);
    return inst;
}

std::unique_ptr<Instruction>
make_type_opaque(Module& module, std::string_view type_name)
{
    // Name is packed into words: 4 chars per word, null-padded
    std::vector<uint32_t> name_words;
    const size_t padded_len = (type_name.size() + 3) & ~3u;
    for (size_t i = 0; i < padded_len; i += 4) {
        uint32_t word = 0;
        for (int j = 0; j < 4; ++j) {
            if (i + j < type_name.size()) {
                word |= static_cast<uint32_t>(
                            static_cast<unsigned char>(type_name[i + j])) << (j * 8);
            }
        }
        name_words.push_back(word);
    }

    const uint16_t wc = static_cast<uint16_t>(3 + name_words.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeOpaque);
    for (size_t i = 0; i < name_words.size(); ++i) {
        inst->words()[2 + i] = name_words[i];
    }
    return inst;
}

std::unique_ptr<Instruction>
make_type_event(Module& module)
{
    return make_instruction(module, 3, spv::Op::OpTypeEvent);
}

std::unique_ptr<Instruction>
make_type_device_event(Module& module)
{
    return make_instruction(module, 3, spv::Op::OpTypeDeviceEvent);
}

std::unique_ptr<Instruction>
make_type_reserve_id(Module& module)
{
    return make_instruction(module, 3, spv::Op::OpTypeReserveId);
}

std::unique_ptr<Instruction>
make_type_queue(Module& module)
{
    return make_instruction(module, 3, spv::Op::OpTypeQueue);
}

std::unique_ptr<Instruction>
make_type_pipe(Module& module)
{
    return make_instruction(module, 3, spv::Op::OpTypePipe);
}

std::unique_ptr<Instruction>
make_type_pipe_storage(Module& module)
{
    return make_instruction(module, 3, spv::Op::OpTypePipeStorage);
}

std::unique_ptr<Instruction>
make_type_named_barrier(Module& module)
{
    return make_instruction(module, 3, spv::Op::OpTypeNamedBarrier);
}

// ── Constant builders (additional) ─────────────────────────────────

std::unique_ptr<Instruction>
make_constant_true(Module& module, uint32_t type_id)
{
    std::unique_ptr<Instruction> inst =
        make_instruction(module, 3, spv::Op::OpConstantTrue);
    inst->words()[2] = type_id;
    inst->set_type_id(type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_constant_false(Module& module, uint32_t type_id)
{
    std::unique_ptr<Instruction> inst =
        make_instruction(module, 3, spv::Op::OpConstantFalse);
    inst->words()[2] = type_id;
    inst->set_type_id(type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_constant_null(Module& module, uint32_t type_id)
{
    std::unique_ptr<Instruction> inst =
        make_instruction(module, 3, spv::Op::OpConstantNull);
    inst->words()[2] = type_id;
    inst->set_type_id(type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_constant_composite(Module& module,
                        std::span<const uint32_t> element_ids)
{
    if (element_ids.empty()) return nullptr;

    // Look up the type of the first element to derive the composite type.
    auto first_inst = module.find_by_id(element_ids[0]);
    if (!first_inst) return nullptr;
    uint32_t elem_type_id = first_inst->type_id();

    // Reserve a unique composite type ID before creating the array type.
    // We use a temporary ID for the array type that won't clash with
    // the pre-assigned result ID used by the caller (fold_constants).
    uint32_t composite_type_id = spirv_rewriter::find_next_id(module);
    size_t len = element_ids.size();

    // Use OpTypeArray: %array_type = OpTypeArray %elem_type %len
    {
        std::unique_ptr<Instruction> arr_type(new Instruction(4));
        arr_type->mutable_words()[0] = (4U << 16) | static_cast<uint32_t>(spv::Op::OpTypeArray);
        arr_type->mutable_words()[1] = composite_type_id;  // result_id
        arr_type->mutable_words()[2] = elem_type_id;       // type_id (element type)
        arr_type->mutable_words()[3] = len;
        arr_type->opcode() = static_cast<uint32_t>(spv::Op::OpTypeArray);
        arr_type->set_result_id(composite_type_id);
        arr_type->set_type_id(elem_type_id);

        Instruction::Operand ops[] = {
            {1, static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID), "IdResult"},
            {2, static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID), "IdType"},
            {3, static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_LITERAL_INTEGER), "Length"},
        };
        arr_type->set_operands(std::vector<Instruction::Operand>(ops, ops+3));
        module.insert(module.end(), std::move(arr_type));
    }

    const uint16_t wc = static_cast<uint16_t>(2 + element_ids.size());
    std::unique_ptr<Instruction> inst(new Instruction(wc));
    inst->mutable_words()[0] = (static_cast<uint32_t>(wc) << 16) | static_cast<uint32_t>(spv::Op::OpConstantComposite);
    inst->mutable_words()[1] = composite_type_id;  // type_id
    for (size_t i = 0; i < element_ids.size(); ++i) {
        inst->mutable_words()[2 + i] = element_ids[i];
    }
    inst->opcode() = static_cast<uint32_t>(spv::Op::OpConstantComposite);
    inst->set_result_id(composite_type_id);  // share same ID as array type
    inst->set_type_id(composite_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_constant_sampler(Module& module, bool null_coordinated_ndc, bool always,
                      uint32_t sampler_type_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConstantSampler);
    inst->words()[2] = sampler_type_id;
    inst->words()[3] = null_coordinated_ndc ? 1u : 0u;
    inst->words()[4] = always ? 1u : 0u;
    return inst;
}

std::unique_ptr<Instruction>
make_spec_constant(Module& module, uint32_t type_id, uint32_t value)
{
    std::unique_ptr<Instruction> inst =
        make_instruction(module, 4, spv::Op::OpSpecConstant);
    inst->words()[2] = type_id;
    inst->words()[3] = value;
    inst->set_type_id(type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_spec_constant_int64(Module& module, uint32_t type_id,
                         uint32_t value_hi, uint32_t value_lo)
{
    std::unique_ptr<Instruction> inst =
        make_instruction(module, 5, spv::Op::OpSpecConstant);
    inst->words()[2] = type_id;
    inst->words()[3] = value_lo;
    inst->words()[4] = value_hi;
    inst->set_type_id(type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_spec_constant_composite(Module& module, uint32_t type_id,
                             std::span<const uint32_t> element_ids)
{
    const uint16_t wc = static_cast<uint16_t>(3 + element_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSpecConstantComposite);
    for (size_t i = 0; i < element_ids.size(); ++i) {
        inst->words()[2 + i] = element_ids[i];
    }
    return inst;
}

std::unique_ptr<Instruction>
make_spec_constant_op(Module& module, uint32_t result_type_id,
                      spv::Op opcode, std::span<const uint32_t> operands)
{
    const uint16_t wc = static_cast<uint16_t>(4 + operands.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSpecConstantOp);
    inst->words()[2] = result_type_id;
    inst->words()[3] = static_cast<uint32_t>(opcode);
    for (size_t i = 0; i < operands.size(); ++i) {
        inst->words()[4 + i] = operands[i];
    }
    return inst;
}

// ── Load/Store extension builders ──────────────────────────────────

std::unique_ptr<Instruction>
make_load_ext(Module& module, uint32_t result_type_id, uint32_t pointer_id,
              spv::MemoryAccessMask coherence, spv::MemoryAccessMask mode,
              uint32_t mask)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpLoad);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pointer_id;
    inst->words()[4] = static_cast<uint32_t>(coherence);
    inst->words()[5] = static_cast<uint32_t>(mode);
    inst->words()[6] = mask;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_store_ext(Module& module, uint32_t pointer_id, uint32_t value_id,
               spv::MemoryAccessMask coherence, spv::MemoryAccessMask mode,
               uint32_t mask)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpStore);
    inst->words()[2] = pointer_id;
    inst->words()[3] = value_id;
    inst->words()[4] = static_cast<uint32_t>(coherence) |
                     (static_cast<uint32_t>(mode) << 16) |
                     (mask << 16);
    return inst;
}

// ── Image builders ─────────────────────────────────────────────────

std::unique_ptr<Instruction>
make_sampled_image(Module& module, uint32_t image_id, uint32_t sampler_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSampledImage);
    inst->words()[2] = image_id;
    inst->words()[3] = sampler_id;
    return inst;
}

std::unique_ptr<Instruction>
make_image_read(Module& module, uint32_t result_type_id, uint32_t image_id,
                uint32_t coords_id, uint32_t lod_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageRead);
    inst->words()[2] = result_type_id;
    inst->words()[3] = image_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = 0u;  // sampled (true = 1, false = 0) — placeholder
    inst->words()[6] = lod_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_write(Module& module, uint32_t image_id, uint32_t coords_id,
                 uint32_t value_id, bool sampled)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageWrite);
    inst->words()[2] = image_id;
    inst->words()[3] = coords_id;
    inst->words()[4] = value_id;
    inst->words()[5] = sampled ? 1u : 0u;
    return inst;
}

std::unique_ptr<Instruction>
make_image_sample_implicit_lod(Module& module, uint32_t result_type_id,
                               uint32_t sampled_img_id, uint32_t coords_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageSampleImplicitLod);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_sample_explicit_lod(Module& module, uint32_t result_type_id,
                               uint32_t sampled_img_id, uint32_t coords_id,
                               uint32_t sampler_id, uint32_t sample_or_lod)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageSampleExplicitLod);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = sampler_id;
    inst->words()[6] = sample_or_lod;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_fetch(Module& module, uint32_t result_type_id,
                 uint32_t sampled_img_id, uint32_t coords_id,
                 uint32_t lod_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageFetch);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = lod_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_gather(Module& module, uint32_t result_type_id,
                  uint32_t sampled_img_id, uint32_t coords_id,
                  uint32_t component_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageGather);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = component_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_dref_gather(Module& module, uint32_t result_type_id,
                       uint32_t sampled_img_id, uint32_t coords_id,
                       uint32_t dref_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageDrefGather);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = dref_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image(Module& module, uint32_t sampled_img_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImage);
    inst->words()[2] = sampled_img_id;
    return inst;
}

std::unique_ptr<Instruction>
make_image_texel_pointer(Module& module, uint32_t result_type_id,
                         uint32_t image_id, uint32_t coords_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageTexelPointer);
    inst->words()[2] = result_type_id;
    inst->words()[3] = image_id;
    inst->words()[4] = coords_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Composite builders ─────────────────────────────────────────────

std::unique_ptr<Instruction>
make_composite_construct(Module& module,
                         std::span<const uint32_t> element_ids)
{
    const uint16_t wc = static_cast<uint16_t>(3 + element_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCompositeConstruct);
    for (size_t i = 0; i < element_ids.size(); ++i) {
        inst->words()[3 + i] = element_ids[i];
    }
    return inst;
}

std::unique_ptr<Instruction>
make_composite_extract(Module& module, uint32_t type_id, uint32_t composite_id,
                       uint32_t index)
{
    constexpr uint16_t base_wc = 4;  // opcode+wc, result_id, type_id, composite_id
    const uint16_t wc = base_wc + 1;  // +1 index word
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCompositeExtract);
    inst->words()[2] = type_id;
    inst->words()[3] = composite_id;
    inst->words()[4] = index;
    inst->set_type_id(type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_composite_insert(Module& module, uint32_t result_type_id,
                      uint32_t element_id, uint32_t composite_id,
                      uint32_t index)
{
    constexpr uint16_t base_wc = 5;
    const uint16_t wc = base_wc + 1;  // +1 index word
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCompositeInsert);
    inst->words()[2] = result_type_id;
    inst->words()[3] = element_id;
    inst->words()[4] = composite_id;
    inst->words()[5] = index;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_array_length(Module& module, uint32_t result_type_id,
                  uint32_t array_id, uint32_t member_index)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpArrayLength);
    inst->words()[2] = result_type_id;
    inst->words()[3] = array_id;
    inst->words()[4] = member_index;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Access chain builders ──────────────────────────────────────────

std::unique_ptr<Instruction>
make_access_chain(Module& module, uint32_t result_type_id, uint32_t base_id,
                  std::span<const uint32_t> indices)
{
    const uint16_t wc = static_cast<uint16_t>(4 + indices.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAccessChain);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    for (size_t i = 0; i < indices.size(); ++i) {
        inst->words()[4 + i] = indices[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_in_bounds_access_chain(Module& module, uint32_t result_type_id,
                            uint32_t base_id,
                            std::span<const uint32_t> indices)
{
    const uint16_t wc = static_cast<uint16_t>(4 + indices.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpInBoundsAccessChain);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    for (size_t i = 0; i < indices.size(); ++i) {
        inst->words()[4 + i] = indices[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_ptr_access_chain(Module& module, uint32_t result_type_id, uint32_t base_id,
                      std::span<const uint32_t> indices,
                      std::span<const uint32_t> offset_ids)
{
    const uint16_t wc = static_cast<uint16_t>(6 + indices.size() +
                                              offset_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpPtrAccessChain);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    size_t offset = 4;
    for (size_t i = 0; i < indices.size(); ++i) {
        inst->words()[offset++] = indices[i];
    }
    inst->words()[offset++] = 0u;  // padding
    for (size_t i = 0; i < offset_ids.size(); ++i) {
        inst->words()[offset++] = offset_ids[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Conversion builders ────────────────────────────────────────────

#define MAKE_UNARY(fn_name, opcode) \
std::unique_ptr<Instruction> \
make_##fn_name(Module& module, uint32_t result_type_id, uint32_t operand_id) \
{ \
    return make_unary(module, 4, spv::Op::opcode, result_type_id, operand_id); \
}
MAKE_UNARY(convert_f_to_u, OpConvertFToU)
MAKE_UNARY(convert_f_to_s, OpConvertFToS)
MAKE_UNARY(convert_s_to_f, OpConvertSToF)
MAKE_UNARY(convert_u_to_f, OpConvertUToF)
MAKE_UNARY(u_convert, OpUConvert)
MAKE_UNARY(s_convert, OpSConvert)
MAKE_UNARY(f_convert, OpFConvert)
MAKE_UNARY(convert_ptr_to_u, OpConvertPtrToU)
MAKE_UNARY(convert_u_to_ptr, OpConvertUToPtr)
MAKE_UNARY(ptr_cast_to_generic, OpPtrCastToGeneric)
MAKE_UNARY(generic_cast_to_ptr, OpGenericCastToPtr)
MAKE_UNARY(bit_reverse, OpBitReverse)
MAKE_UNARY(bit_count, OpBitCount)
#undef MAKE_UNARY

// ── Float arithmetic (binary) ──────────────────────────────────────
// (already defined above via the first MAKE_BINARY block)

// ── Float comparison ───────────────────────────────────────────────
// (already defined above via the first MAKE_BINARY block)

#undef MAKE_BINARY

// ── Integer extended arithmetic ────────────────────────────────────

std::unique_ptr<Instruction>
make_i_add_carry(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id,
                 uint32_t carry_result_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpIAddCarry);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->words()[5] = carry_result_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_i_sub_borrow(Module& module, uint32_t result_type_id,
                  uint32_t left_id, uint32_t right_id,
                  uint32_t borrow_result_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpISubBorrow);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->words()[5] = borrow_result_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_u_mul_extended(Module& module, uint32_t result_type_id,
                    uint32_t left_id, uint32_t right_id,
                    uint32_t hi_lo_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpUMulExtended);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->words()[5] = hi_lo_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_s_mul_extended(Module& module, uint32_t result_type_id,
                    uint32_t left_id, uint32_t right_id,
                    uint32_t hi_lo_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSMulExtended);
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->words()[5] = hi_lo_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── FMA (fused multiply-add) ──────────────────────────────────────

/**
 * @brief Create OpFMA (fused multiply-add).
 * Word layout: [wc+opcode, result_id, result_type, left_id, right_id, addend_id]
 */
std::unique_ptr<Instruction>
make_fma(Module& module, uint32_t result_type_id,
         uint32_t left_id, uint32_t right_id, uint32_t addend_id)
{
    // OpFMA opcode 136 — core SPIR-V 1.5 but not in vendored spirv.hpp
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, static_cast<spv::Op>(136));
    inst->words()[2] = result_type_id;
    inst->words()[3] = left_id;
    inst->words()[4] = right_id;
    inst->words()[5] = addend_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── FReciprocal ────────────────────────────────────────────────────

/**
 * @brief Create OpFReciprocal.
 * Word layout: [wc+opcode, result_id, result_type, operand_id]
 */
std::unique_ptr<Instruction>
make_f_reciprocal(Module& module, uint32_t result_type_id,
                  uint32_t operand_id)
{
    // OpFReciprocal opcode 145 — core SPIR-V but not in vendored spirv.hpp
    return make_unary(module, 4, static_cast<spv::Op>(145), result_type_id,
                      operand_id);
}

// ── BitFieldSExtract ───────────────────────────────────────────────

/**
 * @brief Create OpBitFieldSExtract (signed).
 * Word layout: [wc+opcode, result_id, result_type, base_id, offset_id, count_id]
 */
std::unique_ptr<Instruction>
make_bit_field_s_extract(Module& module, uint32_t result_type_id,
                         uint32_t base_id, uint32_t offset_id,
                         uint32_t count_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpBitFieldSExtract);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    inst->words()[4] = offset_id;
    inst->words()[5] = count_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Bitwise / shift extensions ─────────────────────────────────────

std::unique_ptr<Instruction>
make_bit_field_insert(Module& module, uint32_t result_type_id,
                      uint32_t base_id, uint32_t insert_id,
                      uint32_t offset_id, uint32_t count_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpBitFieldInsert);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    inst->words()[4] = insert_id;
    inst->words()[5] = offset_id;
    inst->words()[6] = count_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_bit_field_extract(Module& module, uint32_t result_type_id,
                       uint32_t base_id, uint32_t offset_id,
                       uint32_t count_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc,
        spv::Op::OpBitFieldUExtract);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    inst->words()[4] = offset_id;
    inst->words()[5] = count_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Logical operators ──────────────────────────────────────────────

#define MAKE_BINARY(fn_name, opcode) \
std::unique_ptr<Instruction> \
make_##fn_name(Module& module, uint32_t result_type_id, \
               uint32_t left_id, uint32_t right_id) \
{ \
    return make_binary(module, 5, spv::Op::opcode, result_type_id, left_id, right_id); \
}
MAKE_BINARY(logical_equal, OpLogicalEqual)
MAKE_BINARY(logical_not_equal, OpLogicalNotEqual)
#undef MAKE_BINARY

// ── FP special inspection ──────────────────────────────────────────

#define MAKE_UNARY(fn_name, opcode) \
std::unique_ptr<Instruction> \
make_##fn_name(Module& module, uint32_t result_type_id, uint32_t operand_id) \
{ \
    return make_unary(module, 4, spv::Op::opcode, result_type_id, operand_id); \
}
MAKE_UNARY(is_nan, OpIsNan)
MAKE_UNARY(is_inf, OpIsInf)
MAKE_UNARY(is_finite, OpIsFinite)
MAKE_UNARY(is_normal, OpIsNormal)
MAKE_UNARY(sign_bit_set, OpSignBitSet)

// ── Derivatives ────────────────────────────────────────────────────

MAKE_UNARY(dPdx, OpDPdx)
MAKE_UNARY(dPdy, OpDPdy)
MAKE_UNARY(fwidth, OpFwidth)
MAKE_UNARY(dPdx_fine, OpDPdxFine)
MAKE_UNARY(dPdy_fine, OpDPdyFine)
MAKE_UNARY(fwidth_fine, OpFwidthFine)
MAKE_UNARY(dPdx_coarse, OpDPdxCoarse)
MAKE_UNARY(dPdy_coarse, OpDPdyCoarse)
MAKE_UNARY(fwidth_coarse, OpFwidthCoarse)
#undef MAKE_UNARY

// ── Control flow builders ──────────────────────────────────────────

std::unique_ptr<Instruction>
make_loop_merge(Module& module, uint32_t merge_id, uint32_t continuation_id,
                uint32_t loop_control,
                std::span<const uint32_t> condition_ids)
{
    const uint16_t wc = static_cast<uint16_t>(4 + condition_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpLoopMerge);
    inst->words()[1] = merge_id;
    inst->words()[2] = continuation_id;
    inst->words()[3] = loop_control;
    for (size_t i = 0; i < condition_ids.size(); ++i) {
        inst->words()[4 + i] = condition_ids[i];
    }
    return inst;
}

std::unique_ptr<Instruction>
make_selection_merge(Module& module, uint32_t merge_id, uint32_t merge_control)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSelectionMerge);
    inst->words()[1] = merge_id;
    inst->words()[2] = merge_control;
    return inst;
}

std::unique_ptr<Instruction>
make_phi(Module& module, uint32_t result_type_id,
         std::span<const PhiIncomingPair> incoming)
{
    const uint16_t wc = static_cast<uint16_t>(4 + incoming.size() * 2);
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpPhi);
    inst->words()[2] = result_type_id;
    size_t offset = 3;
    for (size_t i = 0; i < incoming.size(); ++i) {
        inst->words()[offset++] = incoming[i].value_id;
        inst->words()[offset++] = incoming[i].selector_label_id;
    }
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_switch(Module& module, uint32_t selector_id, uint32_t false_label_id,
            std::span<const SwitchPair> pairs)
{
    const uint16_t wc = static_cast<uint16_t>(4 + pairs.size() * 2);
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSwitch);
    inst->words()[2] = selector_id;
    inst->words()[3] = false_label_id;
    size_t offset = 4;
    for (size_t i = 0; i < pairs.size(); ++i) {
        inst->words()[offset++] = pairs[i].value;
        inst->words()[offset++] = pairs[i].target_label;
    }
    return inst;
}

std::unique_ptr<Instruction>
make_unreachable(Module& module)
{
    constexpr uint16_t wc = 1;
    return make_instruction(module, wc, spv::Op::OpUnreachable);
}

std::unique_ptr<Instruction>
make_kill(Module& module)
{
    constexpr uint16_t wc = 1;
    return make_instruction(module, wc, spv::Op::OpKill);
}

std::unique_ptr<Instruction>
make_terminate_invocation(Module& module)
{
    constexpr uint16_t wc = 1;
    return make_instruction(module, wc, spv::Op::OpTerminateInvocation);
}

// ── Geometry shader emission ─────────────────────────────────────

/**
 * @brief Create OpEmitVertex / OpEndPrimitive / OpEmitStreamVertex /
 *        OpEndStreamPrimitive.
 */
static std::unique_ptr<Instruction>
make_emit_primitive(Module& module, spv::Op opcode)
{
    constexpr uint16_t wc = 2;
    return make_instruction(module, wc, opcode);
}

/**
 * @brief Create OpEmitStreamVertex / OpEndStreamPrimitive (with stream).
 * Word layout: [wc+opcode, stream_id]
 */
static std::unique_ptr<Instruction>
make_emit_stream(Module& module, spv::Op opcode, uint32_t stream_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = stream_id;
    return inst;
}

std::unique_ptr<Instruction>
make_emit_vertex(Module& module)
{
    return make_emit_primitive(module, spv::Op::OpEmitVertex);
}

std::unique_ptr<Instruction>
make_end_primitive(Module& module)
{
    return make_emit_primitive(module, spv::Op::OpEndPrimitive);
}

std::unique_ptr<Instruction>
make_emit_stream_vertex(Module& module, uint32_t stream_id)
{
    return make_emit_stream(module, spv::Op::OpEmitStreamVertex, stream_id);
}

std::unique_ptr<Instruction>
make_end_stream_primitive(Module& module, uint32_t stream_id)
{
    return make_emit_stream(module, spv::Op::OpEndStreamPrimitive, stream_id);
}

// ── Lifetime markers ───────────────────────────────────────────────

std::unique_ptr<Instruction>
make_lifetime_start(Module& module, uint32_t object_id, uint32_t size_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpLifetimeStart);
    inst->words()[2] = object_id;
    inst->words()[3] = size_id;
    return inst;
}

std::unique_ptr<Instruction>
make_lifetime_stop(Module& module, uint32_t object_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpLifetimeStop);
    inst->words()[2] = object_id;
    return inst;
}

// ── Memory barriers ────────────────────────────────────────────────

std::unique_ptr<Instruction>
make_memory_barrier(Module& module, uint32_t memory_semantics_id,
                    spv::Scope access_scope)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpMemoryBarrier);
    inst->words()[1] = memory_semantics_id;
    inst->words()[2] = static_cast<uint32_t>(access_scope);
    return inst;
}

std::unique_ptr<Instruction>
make_control_barrier(Module& module, uint32_t execution_scope_id,
                     uint32_t memory_scope_id, uint32_t depth)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpControlBarrier);
    inst->words()[1] = execution_scope_id;
    inst->words()[2] = memory_scope_id;
    inst->words()[3] = depth;
    return inst;
}

std::unique_ptr<Instruction>
make_copy_memory(Module& module, uint32_t destination_id, uint32_t source_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCopyMemory);
    inst->words()[2] = destination_id;
    inst->words()[3] = source_id;
    return inst;
}

std::unique_ptr<Instruction>
make_copy_memory_sized(Module& module, uint32_t destination_id,
                       uint32_t source_id, uint32_t size_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCopyMemorySized);
    inst->words()[2] = destination_id;
    inst->words()[3] = source_id;
    inst->words()[4] = size_id;
    return inst;
}

// ── Atomic builders ────────────────────────────────────────────────

// ── Atomic arithmetic helper ───────────────────────────────────────────
// Consolidated helper for OpAtomicIAdd, OpAtomicISub, OpAtomicSMin,
// OpAtomicUMin, OpAtomicSMax, OpAtomicUMax, OpAtomicAnd, OpAtomicOr,
// OpAtomicXor — all share identical layout:
// [wc+opcode, result_id, result_type, target, scope, semantics, value]

static std::unique_ptr<Instruction>
make_atomic_arithmetic(Module& module, spv::Op opcode,
                       uint32_t result_type_id, uint32_t target_id,
                       uint32_t scope_id, uint32_t semantics_id,
                       uint32_t value_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = target_id;
    inst->words()[4] = scope_id;
    inst->words()[5] = semantics_id;
    inst->words()[6] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_atomic_load(Module& module, uint32_t result_type_id, uint32_t target_id,
                 uint32_t scope_id, uint32_t semantics_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAtomicLoad);
    inst->words()[2] = result_type_id;
    inst->words()[3] = target_id;
    inst->words()[4] = scope_id;
    inst->words()[5] = semantics_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_atomic_store(Module& module, uint32_t target_id, uint32_t scope_id,
                  uint32_t semantics_id, uint32_t value_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAtomicStore);
    inst->words()[1] = scope_id;
    inst->words()[2] = target_id;
    inst->words()[3] = semantics_id;
    inst->words()[4] = value_id;
    return inst;
}

std::unique_ptr<Instruction>
make_atomic_exchange(Module& module, uint32_t result_type_id,
                     uint32_t target_id, uint32_t scope_id,
                     uint32_t semantics_id, uint32_t value_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAtomicExchange);
    inst->words()[2] = result_type_id;
    inst->words()[3] = target_id;
    inst->words()[4] = scope_id;
    inst->words()[5] = semantics_id;
    inst->words()[6] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Atomic compare_exchange helper ─────────────────────────────────
// Consolidated helper for OpAtomicCompareExchange and
// OpAtomicCompareExchangeWeak — both share identical layout:
// [wc+opcode, result_id, result_type, target,
//  equal_scope, unequal_scope, equal_semantics, unequal_semantics,
//  value, mask]

static std::unique_ptr<Instruction>
make_atomic_compare_exchange_impl(Module& module, spv::Op opcode,
                                  uint32_t result_type_id, uint32_t target_id,
                                  uint32_t equal_scope_id,
                                  uint32_t unequal_scope_id,
                                  uint32_t equal_semantics_id,
                                  uint32_t unequal_semantics_id,
                                  uint32_t value_id, uint32_t mask_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = target_id;
    inst->words()[4] = equal_scope_id;
    inst->words()[5] = unequal_scope_id;
    inst->words()[6] = equal_semantics_id;
    inst->words()[7] = unequal_semantics_id;
    inst->words()[8] = value_id;
    inst->words()[9] = mask_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_atomic_compare_exchange(
    Module& module, uint32_t result_type_id, uint32_t target_id,
    uint32_t equal_scope_id, uint32_t unequal_scope_id,
    uint32_t equal_semantics_id, uint32_t unequal_semantics_id,
    uint32_t value_id, uint32_t mask_id)
{
    return make_atomic_compare_exchange_impl(module,
        spv::Op::OpAtomicCompareExchange,
        result_type_id, target_id, equal_scope_id, unequal_scope_id,
        equal_semantics_id, unequal_semantics_id, value_id, mask_id);
}

std::unique_ptr<Instruction>
make_atomic_compare_exchange_weak(
    Module& module, uint32_t result_type_id, uint32_t target_id,
    uint32_t equal_scope_id, uint32_t unequal_scope_id,
    uint32_t equal_semantics_id, uint32_t unequal_semantics_id,
    uint32_t value_id, uint32_t mask_id)
{
    return make_atomic_compare_exchange_impl(module,
        spv::Op::OpAtomicCompareExchangeWeak,
        result_type_id, target_id, equal_scope_id, unequal_scope_id,
        equal_semantics_id, unequal_semantics_id, value_id, mask_id);
}

std::unique_ptr<Instruction>
make_atomic_i_increment(Module& module, uint32_t result_type_id,
                        uint32_t target_id, uint32_t scope_id,
                        uint32_t semantics_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAtomicIIncrement);
    inst->words()[2] = result_type_id;
    inst->words()[3] = target_id;
    inst->words()[4] = scope_id;
    inst->words()[5] = semantics_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_atomic_i_decrement(Module& module, uint32_t result_type_id,
                        uint32_t target_id, uint32_t scope_id,
                        uint32_t semantics_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAtomicIDecrement);
    inst->words()[2] = result_type_id;
    inst->words()[3] = target_id;
    inst->words()[4] = scope_id;
    inst->words()[5] = semantics_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Atomic arithmetic wrappers ──────────────────────────────────────────
// Each is a thin wrapper delegating to make_atomic_arithmetic.

std::unique_ptr<Instruction>
make_atomic_i_add(Module& module, uint32_t result_type_id, uint32_t target_id,
                  uint32_t scope_id, uint32_t semantics_id, uint32_t value_id)
{
    return make_atomic_arithmetic(module, spv::Op::OpAtomicIAdd,
        result_type_id, target_id, scope_id, semantics_id, value_id);
}

std::unique_ptr<Instruction>
make_atomic_i_sub(Module& module, uint32_t result_type_id, uint32_t target_id,
                  uint32_t scope_id, uint32_t semantics_id, uint32_t value_id)
{
    return make_atomic_arithmetic(module, spv::Op::OpAtomicISub,
        result_type_id, target_id, scope_id, semantics_id, value_id);
}

std::unique_ptr<Instruction>
make_atomic_s_min(Module& module, uint32_t result_type_id, uint32_t target_id,
                  uint32_t scope_id, uint32_t semantics_id, uint32_t value_id)
{
    return make_atomic_arithmetic(module, spv::Op::OpAtomicSMin,
        result_type_id, target_id, scope_id, semantics_id, value_id);
}

std::unique_ptr<Instruction>
make_atomic_u_min(Module& module, uint32_t result_type_id, uint32_t target_id,
                  uint32_t scope_id, uint32_t semantics_id, uint32_t value_id)
{
    return make_atomic_arithmetic(module, spv::Op::OpAtomicUMin,
        result_type_id, target_id, scope_id, semantics_id, value_id);
}

std::unique_ptr<Instruction>
make_atomic_s_max(Module& module, uint32_t result_type_id, uint32_t target_id,
                  uint32_t scope_id, uint32_t semantics_id, uint32_t value_id)
{
    return make_atomic_arithmetic(module, spv::Op::OpAtomicSMax,
        result_type_id, target_id, scope_id, semantics_id, value_id);
}

std::unique_ptr<Instruction>
make_atomic_u_max(Module& module, uint32_t result_type_id, uint32_t target_id,
                  uint32_t scope_id, uint32_t semantics_id, uint32_t value_id)
{
    return make_atomic_arithmetic(module, spv::Op::OpAtomicUMax,
        result_type_id, target_id, scope_id, semantics_id, value_id);
}

std::unique_ptr<Instruction>
make_atomic_and(Module& module, uint32_t result_type_id, uint32_t target_id,
                uint32_t scope_id, uint32_t semantics_id, uint32_t value_id)
{
    return make_atomic_arithmetic(module, spv::Op::OpAtomicAnd,
        result_type_id, target_id, scope_id, semantics_id, value_id);
}

std::unique_ptr<Instruction>
make_atomic_or(Module& module, uint32_t result_type_id, uint32_t target_id,
               uint32_t scope_id, uint32_t semantics_id, uint32_t value_id)
{
    return make_atomic_arithmetic(module, spv::Op::OpAtomicOr,
        result_type_id, target_id, scope_id, semantics_id, value_id);
}

std::unique_ptr<Instruction>
make_atomic_xor(Module& module, uint32_t result_type_id, uint32_t target_id,
                uint32_t scope_id, uint32_t semantics_id, uint32_t value_id)
{
    return make_atomic_arithmetic(module, spv::Op::OpAtomicXor,
        result_type_id, target_id, scope_id, semantics_id, value_id);
}


// ── Group Non-Uniform vote ─────────────────────────────────────────

std::unique_ptr<Instruction>
make_group_non_uniform_elect(Module& module)
{
    // OpGroupNonUniformElect: wc=3, has result type and result
    std::unique_ptr<Instruction> inst = make_instruction(module, 3, spv::Op::OpGroupNonUniformElect);
    // No additional operands, result_type_id will be set by caller or left 0
    return inst;
}

std::unique_ptr<Instruction>
make_group_non_uniform_all(Module& module, uint32_t result_type_id,
                           uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformAll);
    inst->words()[2] = operand_id;
    return inst;
}

std::unique_ptr<Instruction>
make_group_non_uniform_any(Module& module, uint32_t result_type_id,
                           uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformAny);
    inst->words()[2] = operand_id;
    return inst;
}

std::unique_ptr<Instruction>
make_group_non_uniform_all_equal(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformAllEqual);
    inst->words()[2] = operand_id;
    return inst;
}

// ── Group Non-Uniform broadcast ────────────────────────────────────

std::unique_ptr<Instruction>
make_group_non_uniform_broadcast(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id, uint32_t id_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformBroadcast);
    inst->words()[2] = operand_id;
    inst->words()[3] = id_id;
    return inst;
}

std::unique_ptr<Instruction>
make_group_non_uniform_broadcast_first(Module& module, uint32_t result_type_id,
                                       uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformBroadcastFirst);
    inst->words()[2] = operand_id;
    return inst;
}

// ── Group Non-Uniform ballot ───────────────────────────────────────

std::unique_ptr<Instruction>
make_group_non_uniform_ballot(Module& module, uint32_t result_type_id,
                              uint32_t predicate_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformBallot);
    inst->words()[2] = predicate_id;
    return inst;
}

std::unique_ptr<Instruction>
make_group_non_uniform_inverse_ballot(Module& module, uint32_t result_type_id,
                                      uint32_t ballot_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformInverseBallot);
    inst->words()[2] = ballot_id;
    return inst;
}

std::unique_ptr<Instruction>
make_group_non_uniform_ballot_bit_extract(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t ballot_id,
                                          uint32_t bit_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformBallotBitExtract);
    inst->words()[2] = ballot_id;
    inst->words()[3] = bit_id;
    return inst;
}

// ── Group Non-Uniform reduce/scan ──────────────────────────────────

std::unique_ptr<Instruction>
make_group_non_uniform_reduce(Module& module, uint32_t result_type_id,
                              spv::GroupOperation group_op,
                              uint32_t operand_id)
{
    return make_gnu_unary_op(module, static_cast<spv::Op>(3354),
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_inclusive_scan(Module& module, uint32_t result_type_id,
                                      spv::GroupOperation group_op,
                                      uint32_t operand_id)
{
    return make_gnu_unary_op(module, static_cast<spv::Op>(3355),
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_exclusive_scan(Module& module, uint32_t result_type_id,
                                      spv::GroupOperation group_op,
                                      uint32_t operand_id)
{
    return make_gnu_unary_op(module, static_cast<spv::Op>(3356),
        result_type_id, group_op, operand_id);
}

// ── Group Non-Uniform shuffle ──────────────────────────────────────

std::unique_ptr<Instruction>
make_group_non_uniform_shuffle(Module& module, uint32_t result_type_id,
                               uint32_t operand_id, uint32_t id_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformShuffle);
    inst->words()[2] = operand_id;
    inst->words()[3] = id_id;
    return inst;
}

std::unique_ptr<Instruction>
make_group_non_uniform_shuffle_xor(Module& module, uint32_t result_type_id,
                                   uint32_t operand_id, uint32_t id_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformShuffleXor);
    inst->words()[2] = operand_id;
    inst->words()[3] = id_id;
    return inst;
}

std::unique_ptr<Instruction>
make_group_non_uniform_shuffle_up(Module& module, uint32_t result_type_id,
                                  uint32_t operand_id, uint32_t offset_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformShuffleUp);
    inst->words()[2] = operand_id;
    inst->words()[3] = offset_id;
    return inst;
}

std::unique_ptr<Instruction>
make_group_non_uniform_shuffle_down(Module& module, uint32_t result_type_id,
                                    uint32_t operand_id, uint32_t offset_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformShuffleDown);
    inst->words()[2] = operand_id;
    inst->words()[3] = offset_id;
    return inst;
}

// ── Group Non-Uniform arithmetic ───────────────────────────────────

// ── GNU unary-op helper ──────────────────────────────────────────────────
// Consolidated helper for all GroupNonUniform unary-op instructions that
// take (result_type_id, group_op, operand_id) with identical layout:
// [wc+opcode, result_id, group_op, operand_id]

static std::unique_ptr<Instruction>
make_gnu_unary_op(Module& module, spv::Op opcode,
                  uint32_t result_type_id, spv::GroupOperation group_op,
                  uint32_t operand_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = static_cast<uint32_t>(group_op);
    inst->words()[3] = operand_id;
    return inst;
}

// ── Group Non-Uniform arithmetic ───────────────────────────────────
// Each is a thin wrapper delegating to make_gnu_unary_op.

std::unique_ptr<Instruction>
make_group_non_uniform_i_add(Module& module, uint32_t result_type_id,
                             spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformIAdd,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_f_add(Module& module, uint32_t result_type_id,
                             spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformFAdd,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_imul(Module& module, uint32_t result_type_id,
                            spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformIMul,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_fmul(Module& module, uint32_t result_type_id,
                            spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformFMul,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_s_min(Module& module, uint32_t result_type_id,
                             spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformSMin,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_u_min(Module& module, uint32_t result_type_id,
                             spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformUMin,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_fmin(Module& module, uint32_t result_type_id,
                            spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformFMin,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_s_max(Module& module, uint32_t result_type_id,
                             spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformSMax,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_u_max(Module& module, uint32_t result_type_id,
                             spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformUMax,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_fmax(Module& module, uint32_t result_type_id,
                            spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformFMax,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_bitwise_and(Module& module, uint32_t result_type_id,
                                   spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformBitwiseAnd,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_bitwise_or(Module& module, uint32_t result_type_id,
                                  spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformBitwiseOr,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_bitwise_xor(Module& module, uint32_t result_type_id,
                                   spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformBitwiseXor,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_logical_and(Module& module, uint32_t result_type_id,
                                   spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformLogicalAnd,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_logical_or(Module& module, uint32_t result_type_id,
                                  spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformLogicalOr,
        result_type_id, group_op, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_logical_xor(Module& module, uint32_t result_type_id,
                                   spv::GroupOperation group_op,
                             uint32_t operand_id)
{
    return make_gnu_unary_op(module, spv::Op::OpGroupNonUniformLogicalXor,
        result_type_id, group_op, operand_id);
}


// ── Memory model / entry point ─────────────────────────────────────

std::unique_ptr<Instruction>
make_memory_model(Module& module, uint32_t address_model_id,
                  spv::MemoryModel memory_model_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpMemoryModel);
    inst->words()[2] = address_model_id;
    inst->words()[3] = static_cast<uint32_t>(memory_model_id);
    return inst;
}

std::unique_ptr<Instruction>
make_entry_point(Module& module, uint32_t capabilities_id,
                 uint32_t entry_point_id, std::string_view name,
                 std::span<const uint32_t> execution_mode_ids)
{
    // Name is packed into words: 4 chars per word, null-padded
    std::vector<uint32_t> name_words;
    const size_t padded_len = (name.size() + 3) & ~3u;
    for (size_t i = 0; i < padded_len; i += 4) {
        uint32_t word = 0;
        for (int j = 0; j < 4; ++j) {
            if (i + j < name.size()) {
                word |= static_cast<uint32_t>(
                            static_cast<unsigned char>(name[i + j])) << (j * 8);
            }
        }
        name_words.push_back(word);
    }

    const uint16_t wc = static_cast<uint16_t>(4 + name_words.size() +
                                              execution_mode_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpEntryPoint);
    inst->words()[2] = capabilities_id;
    inst->words()[3] = entry_point_id;
    size_t offset = 4;
    for (size_t i = 0; i < name_words.size(); ++i) {
        inst->words()[offset++] = name_words[i];
    }
    for (size_t i = 0; i < execution_mode_ids.size(); ++i) {
        inst->words()[offset++] = execution_mode_ids[i];
    }
    return inst;
}

std::unique_ptr<Instruction>
make_execution_mode_id(Module& module, uint32_t entry_point_id,
                       uint32_t mode_id,
                       std::span<const uint32_t> operands)
{
    const uint16_t wc = static_cast<uint16_t>(4 + operands.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpExecutionModeId);
    inst->words()[2] = entry_point_id;
    inst->words()[3] = mode_id;
    for (size_t i = 0; i < operands.size(); ++i) {
        inst->words()[4 + i] = operands[i];
    }
    return inst;
}

// ── Subgroup (Intel) ───────────────────────────────────────────────

std::unique_ptr<Instruction>
make_subgroup_masked_broadcast_inTEL(Module& module, uint32_t result_type_id,
                                     uint32_t value_id, uint32_t mask_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc,
        spv::Op::OpDecorateStringGOOGLE);
    inst->words()[2] = value_id;
    inst->words()[3] = mask_id;
    return inst;
}

// ── Pipes ──────────────────────────────────────────────────────────

std::unique_ptr<Instruction>
make_read_pipe(Module& module, uint32_t result_type_id, uint32_t pipe_id,
               uint32_t ptr_id, uint32_t flags_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpReadPipe);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pipe_id;
    inst->words()[4] = ptr_id;
    inst->words()[5] = flags_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_write_pipe(Module& module, uint32_t pipe_id, uint32_t ptr_id,
                uint32_t flags_id, uint32_t value_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpWritePipe);
    inst->words()[2] = pipe_id;
    inst->words()[3] = ptr_id;
    inst->words()[4] = flags_id;
    inst->words()[5] = value_id;
    return inst;
}

std::unique_ptr<Instruction>
make_reserved_read_pipe(Module& module, uint32_t result_type_id,
                        uint32_t pipe_id, uint32_t flags_id,
                        uint32_t reserv_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpReservedReadPipe);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pipe_id;
    inst->words()[4] = flags_id;
    inst->words()[5] = reserv_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_reserved_write_pipe(Module& module, uint32_t pipe_id, uint32_t flags_id,
                         uint32_t reserv_id, uint32_t value_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpReservedWritePipe);
    inst->words()[2] = pipe_id;
    inst->words()[3] = flags_id;
    inst->words()[4] = reserv_id;
    inst->words()[5] = value_id;
    return inst;
}

std::unique_ptr<Instruction>
make_reserve_read_pipe(Module& module, uint32_t result_type_id,
                       uint32_t pipe_id, uint32_t flags_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpReserveReadPipePackets);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pipe_id;
    inst->words()[4] = flags_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_reserve_write_pipe(Module& module, uint32_t pipe_id, uint32_t flags_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpReserveWritePipePackets);
    inst->words()[2] = pipe_id;
    inst->words()[3] = flags_id;
    return inst;
}

std::unique_ptr<Instruction>
make_commit_read_pipe(Module& module, uint32_t pipe_id, uint32_t reserv_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCommitReadPipe);
    inst->words()[2] = pipe_id;
    inst->words()[3] = reserv_id;
    return inst;
}

std::unique_ptr<Instruction>
make_commit_write_pipe(Module& module, uint32_t pipe_id, uint32_t reserv_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCommitWritePipe);
    inst->words()[2] = pipe_id;
    inst->words()[3] = reserv_id;
    return inst;
}

std::unique_ptr<Instruction>
make_is_read_pipe_reserv(Module& module, uint32_t result_type_id,
                         uint32_t reserv_id)
{
    // OpIsReadPipeReserv — opcode 5333 from SPV_EXT_shader_pipe_receive
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc,
        static_cast<spv::Op>(5333));
    inst->words()[2] = reserv_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_is_write_pipe_reserv(Module& module, uint32_t result_type_id,
                          uint32_t reserv_id)
{
    // OpIsWritePipeReserv — opcode 5334 from SPV_EXT_shader_pipe_receive
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc,
        static_cast<spv::Op>(5334));
    inst->words()[2] = reserv_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_receive_pipe_symbols(Module& module, uint32_t result_type_id,
                          uint32_t pipe_id, uint32_t flags_id,
                          uint32_t reserv_id)
{
    // OpReceivePipeSymbols — opcode 5335 from SPV_EXT_shader_pipe_receive
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc,
        static_cast<spv::Op>(5335));
    inst->words()[2] = pipe_id;
    inst->words()[3] = flags_id;
    inst->words()[4] = reserv_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_send_pipe_symbols(Module& module, uint32_t pipe_id, uint32_t flags_id,
                       uint32_t reserv_id)
{
    // OpSendPipeSymbols — opcode 5336 from SPV_EXT_shader_pipe_receive
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc,
        static_cast<spv::Op>(5336));
    inst->words()[2] = pipe_id;
    inst->words()[3] = flags_id;
    inst->words()[4] = reserv_id;
    return inst;
}

// ── Device Enqueue / Event ─────────────────────────────────────────

std::unique_ptr<Instruction>
make_enqueue_kernel(Module& module, uint32_t result_type_id, uint32_t queue_id,
                    uint32_t global_work_size_id, uint32_t local_work_size_id,
                    uint32_t num_events, uint32_t wait_event_id,
                    uint32_t callback_func_id, uint32_t callback_data_id,
                    uint32_t args_id, uint32_t args_size_id)
{
    constexpr uint16_t wc = 13;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpEnqueueKernel);
    inst->words()[2] = queue_id;
    inst->words()[3] = global_work_size_id;
    inst->words()[4] = local_work_size_id;
    inst->words()[5] = num_events;
    inst->words()[6] = wait_event_id;
    inst->words()[7] = callback_func_id;
    inst->words()[8] = callback_data_id;
    inst->words()[9] = args_id;
    inst->words()[10] = args_size_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_finished_kernel(Module& module, uint32_t result_type_id,
                     uint32_t kernel_event_id)
{
    // OpFinishKernel — opcode 416 from SPV_KHR_shader_clock (not in vendored spirv.hpp)
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, static_cast<spv::Op>(416));
    inst->words()[2] = kernel_event_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_is_valid_user_event(Module& module, uint32_t result_type_id,
                         uint32_t event_id)
{
    // OpIsValidUserEvent — opcode 291 from core SPIR-V (not in vendored spirv.hpp)
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, static_cast<spv::Op>(291));
    inst->words()[2] = event_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_event(Module& module, uint32_t result_type_id,
           uint32_t work_group_exec_status_id)
{
    constexpr uint16_t wc = 5;
    // OpCreateUserEvent — opcode 290 from core SPIR-V (not in vendored spirv.hpp)
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, static_cast<spv::Op>(290));
    inst->words()[2] = work_group_exec_status_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Named Barrier ──────────────────────────────────────────────────

std::unique_ptr<Instruction>
make_named_barrier_wait(Module& module, uint32_t barrier_id,
                        uint32_t bar_control)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpNamedBarrierInitialize);
    inst->words()[2] = barrier_id;
    inst->words()[3] = bar_control;
    return inst;
}

std::unique_ptr<Instruction>
make_named_barrier_signal(Module& module, uint32_t barrier_id)
{
    // OpNamedBarrierSignal — opcode 309 from core SPIR-V (not in vendored spirv.hpp)
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, static_cast<spv::Op>(309));
    inst->words()[2] = barrier_id;
    return inst;
}

// ── Image queries ──────────────────────────────────────────────────

std::unique_ptr<Instruction>
make_image_query_format(Module& module, uint32_t result_type_id,
                        uint32_t image_id, uint32_t sampled_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageQueryFormat);
    inst->words()[2] = image_id;
    inst->words()[3] = sampled_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_query_order(Module& module, uint32_t result_type_id,
                       uint32_t image_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageQueryOrder);
    inst->words()[2] = image_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_query_size_lod(Module& module, uint32_t result_type_id,
                          uint32_t image_id, uint32_t lod_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageQuerySizeLod);
    inst->words()[2] = image_id;
    inst->words()[3] = lod_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_query_size(Module& module, uint32_t result_type_id,
                      uint32_t image_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageQuerySize);
    inst->words()[2] = image_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_query_lod(Module& module, uint32_t result_type_id,
                     uint32_t sampled_img_id, uint32_t coords_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageQueryLod);
    inst->words()[2] = sampled_img_id;
    inst->words()[3] = coords_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_query_levels(Module& module, uint32_t result_type_id,
                        uint32_t sampled_img_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageQueryLevels);
    inst->words()[2] = sampled_img_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_query_samples(Module& module, uint32_t result_type_id,
                         uint32_t sampled_img_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageQuerySamples);
    inst->words()[2] = sampled_img_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Layout / decoration group ──────────────────────────────────────

std::unique_ptr<Instruction>
make_layout(Module& module, uint32_t target_id, uint32_t layout_id,
            spv::StorageClass mode)
{
    // OpLayout — opcode 108 from SPV_KHR_storage_control_storage
    constexpr uint16_t wc = 5;
    // SPV_KHR_storage_control_storage: OpLayout = opcode 108 (not in spirv.hpp)
    std::unique_ptr<Instruction> inst = make_instruction(module, wc,
        static_cast<spv::Op>(108));
    inst->words()[2] = target_id;
    inst->words()[3] = layout_id;
    inst->words()[4] = static_cast<uint32_t>(mode);
    return inst;
}

std::unique_ptr<Instruction>
make_decoration_group(Module& module)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpDecorationGroup);
    return inst;
}

std::unique_ptr<Instruction>
make_group_decorate(Module& module, uint32_t group_id,
                    std::span<const uint32_t> targets, spv::Decoration decor,
                    std::span<const uint32_t> operands)
{
    // OpGroupDecorate: [wc+opcode, group_id, targets..., decor, operands...]
    const uint16_t wc = static_cast<uint16_t>(2 + targets.size() + 1 +
                                              operands.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupDecorate);
    inst->words()[1] = group_id;
    size_t offset = 2;
    for (size_t i = 0; i < targets.size(); ++i) {
        inst->words()[offset++] = targets[i];
    }
    inst->words()[offset++] = static_cast<uint32_t>(decor);
    for (size_t i = 0; i < operands.size(); ++i) {
        inst->words()[offset++] = operands[i];
    }
    return inst;
}

std::unique_ptr<Instruction>
make_group_member_decorate(Module& module, uint32_t group_id,
                           std::span<const uint32_t> targets,
                           std::span<const uint32_t> member_indices,
                           spv::Decoration decor,
                           std::span<const uint32_t> operands)
{
    // OpGroupMemberDecorate: [wc+opcode, group_id, targets..., member_indices..., decor, operands...]
    const uint16_t wc = static_cast<uint16_t>(2 + targets.size() +
                                              member_indices.size() +
                                              1 + operands.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupMemberDecorate);
    inst->words()[1] = group_id;
    size_t offset = 2;
    for (size_t i = 0; i < targets.size(); ++i) {
        inst->words()[offset++] = targets[i];
    }
    for (size_t i = 0; i < member_indices.size(); ++i) {
        inst->words()[offset++] = member_indices[i];
    }
    inst->words()[offset++] = static_cast<uint32_t>(decor);
    for (size_t i = 0; i < operands.size(); ++i) {
        inst->words()[offset++] = operands[i];
    }
    return inst;
}

// ── ExtInst ────────────────────────────────────────────────────────

std::unique_ptr<Instruction>
make_extinst(Module& module, uint32_t result_type_id, uint32_t set_id,
             uint32_t instruction_id, std::span<const uint32_t> operands)
{
    const uint16_t wc = static_cast<uint16_t>(5 + operands.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpExtInst);
    inst->words()[2] = result_type_id;
    inst->words()[3] = set_id;
    inst->words()[4] = instruction_id;
    for (size_t i = 0; i < operands.size(); ++i) {
        inst->words()[5 + i] = operands[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Image read with offset / extensions ────────────────────────────

std::unique_ptr<Instruction>
make_image_read_offset(Module& module, uint32_t result_type_id,
                       uint32_t image_id, uint32_t coords_id,
                       uint32_t offset_id, uint32_t lod_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc,
        spv::Op::OpImageWrite);
    inst->words()[2] = result_type_id;
    inst->words()[3] = image_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = offset_id;
    inst->words()[6] = lod_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_sample_weighted_qfoxVK(Module& module, uint32_t result_type_id,
                                  uint32_t image_id, uint32_t coords_id,
                                  uint32_t sampler_id)
{
    // OpImageSampleWeightedQCOM — opcode 4480 from SPV_QCOM_fragment_shader_bilinear_collection
    // Note: the builder name uses QFOVK per spec, but the enum is QCOM
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc,
        spv::Op::OpImageSampleWeightedQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = image_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = sampler_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_sample_lod_offset_qfoxVK(Module& module, uint32_t result_type_id,
                                    uint32_t image_id, uint32_t coords_id,
                                    uint32_t sampler_id, uint32_t lod_id)
{
    // OpImageBoxFilterQCOM — opcode 4481
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc,
        spv::Op::OpImageBoxFilterQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = image_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = sampler_id;
    inst->words()[6] = lod_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── SPV_EXT_arithmetic_shader_Bfloat16 ─────────────────────────────

std::unique_ptr<Instruction>
make_conversion_bfloat16(Module& module, uint32_t result_type_id,
                         uint32_t operand_id)
{
    // OpTypeStructContinuedINTEL — opcode 6090 from SPV_INTEL_long_constant_composite
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(module, wc,
        spv::Op::OpTypeStructContinuedINTEL);
    inst->words()[2] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Function terminator ──────────────────────────────────────────

std::unique_ptr<Instruction>
make_function_end(Module& module)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpFunctionEnd);
    return inst;
}

std::unique_ptr<Instruction>
make_function_call(Module& module, uint32_t result_type_id,
                   uint32_t callee_id, std::span<const uint32_t> args)
{
    const uint16_t wc = static_cast<uint16_t>(6 + args.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpFunctionCall);
    inst->words()[2] = result_type_id;
    inst->words()[3] = callee_id;
    for (size_t i = 0; i < args.size(); ++i) {
        inst->words()[4 + i] = args[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Image sample builders ────────────────────────────────────────

std::unique_ptr<Instruction>
make_image_sample(Module& module, uint32_t result_type_id,
                  uint32_t sampled_image_id, uint32_t coords_id,
                  ImageSampleLodType lod_type, uint32_t lod_id,
                  uint32_t bias_id, uint32_t dref_id)
{
    uint16_t wc = 5;
    if (lod_type == ImageSampleLodType::Explicit && lod_id != 0) ++wc;
    if (bias_id != 0) ++wc;
    if (dref_id != 0) ++wc;

    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageSampleImplicitLod);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_image_id;
    inst->words()[4] = coords_id;

    size_t w = 5;
    if (lod_type == ImageSampleLodType::Explicit && lod_id != 0)
        inst->words()[w++] = lod_id;
    if (bias_id != 0)
        inst->words()[w++] = bias_id;
    if (dref_id != 0)
        inst->words()[w++] = dref_id;

    return inst;
}

// ── Vector/matrix builders ───────────────────────────────────────

std::unique_ptr<Instruction>
make_vector_extract_dynamic(Module& module, uint32_t result_type_id,
                            uint32_t vector_id, uint32_t index_id)
{
    return make_ternary(module, 5, spv::Op::OpVectorExtractDynamic,
        result_type_id, vector_id, index_id, 0);
}

std::unique_ptr<Instruction>
make_vector_insert_dynamic(Module& module, uint32_t result_type_id,
                           uint32_t vector_id, uint32_t component_id,
                           uint32_t index_id)
{
    return make_ternary(module, 6, spv::Op::OpVectorInsertDynamic,
        result_type_id, vector_id, component_id, index_id);
}

std::unique_ptr<Instruction>
make_vector_shuffle(Module& module, uint32_t result_type_id,
                    uint32_t vec1_id, uint32_t vec2_id,
                    std::span<const uint32_t> components)
{
    const uint16_t wc = static_cast<uint16_t>(6 + components.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpVectorShuffle);
    inst->words()[2] = result_type_id;
    inst->words()[3] = vec1_id;
    inst->words()[4] = vec2_id;
    for (size_t i = 0; i < components.size(); ++i) {
        inst->words()[5 + i] = components[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_matrix_times_scalar(Module& module, uint32_t result_type_id,
                         uint32_t matrix_id, uint32_t scalar_id)
{
    return make_binary(module, 5, spv::Op::OpMatrixTimesScalar,
        result_type_id, matrix_id, scalar_id);
}

std::unique_ptr<Instruction>
make_vector_times_matrix(Module& module, uint32_t result_type_id,
                         uint32_t vector_id, uint32_t matrix_id)
{
    return make_binary(module, 5, spv::Op::OpVectorTimesMatrix,
        result_type_id, vector_id, matrix_id);
}

std::unique_ptr<Instruction>
make_matrix_times_vector(Module& module, uint32_t result_type_id,
                         uint32_t matrix_id, uint32_t vector_id)
{
    return make_binary(module, 5, spv::Op::OpMatrixTimesVector,
        result_type_id, matrix_id, vector_id);
}

std::unique_ptr<Instruction>
make_matrix_times_matrix(Module& module, uint32_t result_type_id,
                         uint32_t lhs_id, uint32_t rhs_id)
{
    return make_binary(module, 5, spv::Op::OpMatrixTimesMatrix,
        result_type_id, lhs_id, rhs_id);
}

// ── Pipe/Enqueue builders ────────────────────────────────────────

std::unique_ptr<Instruction>
make_get_num_pipe_packets(Module& module, uint32_t result_type_id,
                          uint32_t pipe_id)
{
    return make_unary(module, 5, spv::Op::OpGetNumPipePackets,
        result_type_id, pipe_id);
}

std::unique_ptr<Instruction>
make_get_max_pipe_packets(Module& module, uint32_t result_type_id,
                          uint32_t pipe_id)
{
    return make_unary(module, 5, spv::Op::OpGetMaxPipePackets,
        result_type_id, pipe_id);
}

std::unique_ptr<Instruction>
make_group_reserve_pipe_packets(Module& module, uint32_t result_type_id,
                                uint32_t pipe_id, uint32_t flags_id,
                                spv::Op opcode)
{
    return make_ternary(module, 6, opcode,
        result_type_id, pipe_id, flags_id, 0);
}

std::unique_ptr<Instruction>
make_group_commit_pipe(Module& module, uint32_t result_type_id,
                       uint32_t pipe_id, uint32_t reserv_id,
                       spv::Op opcode)
{
    return make_ternary(module, 6, opcode,
        result_type_id, pipe_id, reserv_id, 0);
}

std::unique_ptr<Instruction>
make_create_pipe_from_pipe_storage(Module& module, uint32_t result_type_id,
                                   uint32_t pipe_storage_id,
                                   uint32_t constant_id)
{
    return make_ternary(module, 6, spv::Op::OpCreatePipeFromPipeStorage,
        result_type_id, pipe_storage_id, constant_id, 0);
}

std::unique_ptr<Instruction>
make_get_kernel_local_size_for_subgroup_count(Module& module,
                                              uint32_t result_type_id,
                                              uint32_t execution_mode_id,
                                              uint32_t local_size_id,
                                              uint32_t subgroup_count_id)
{
    return make_ternary(module, 6,
        spv::Op::OpGetKernelLocalSizeForSubgroupCount,
        result_type_id, execution_mode_id, local_size_id, subgroup_count_id);
}

std::unique_ptr<Instruction>
make_get_kernel_max_num_subgroups(Module& module, uint32_t result_type_id,
                                  uint32_t execution_mode_id)
{
    return make_unary(module, 5, spv::Op::OpGetKernelMaxNumSubgroups,
        result_type_id, execution_mode_id);
}

std::unique_ptr<Instruction>
make_build_n_d_range(Module& module, uint32_t result_type_id,
                     uint32_t global_size_id, uint32_t local_size_id,
                     uint32_t global_offset_id)
{
    return make_ternary(module, 6, spv::Op::OpBuildNDRange,
        result_type_id, global_size_id, local_size_id, global_offset_id);
}

std::unique_ptr<Instruction>
make_get_default_queue(Module& module, uint32_t result_type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGetDefaultQueue);
    return inst;
}

// ── Group wait events ────────────────────────────────────────────

std::unique_ptr<Instruction>
make_group_wait_events(Module& module, uint32_t num_events_id,
                       std::span<const uint32_t> event_ids)
{
    const uint16_t wc = static_cast<uint16_t>(2 + event_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupWaitEvents);
    size_t offset = 2;
    for (size_t i = 0; i < event_ids.size(); ++i) {
        inst->words()[offset++] = event_ids[i];
    }
    return inst;
}

// ── Group async copy ─────────────────────────────────────────────

std::unique_ptr<Instruction>
make_group_async_copy(Module& module, uint32_t result_type_id,
                      uint32_t dest_id, uint32_t src_id,
                      uint32_t num_elements_id, uint32_t stride_id,
                      uint32_t event_id)
{
    constexpr uint16_t wc = 8;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupAsyncCopy);
    inst->words()[2] = result_type_id;
    inst->words()[3] = dest_id;
    inst->words()[4] = src_id;
    inst->words()[5] = num_elements_id;
    inst->words()[6] = stride_id;
    inst->words()[7] = event_id;
    return inst;
}

// ── Misc core opcodes ────────────────────────────────────────────

std::unique_ptr<Instruction>
make_demote_to_helper_invocation(Module& module)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpDemoteToHelperInvocation);
    return inst;
}

std::unique_ptr<Instruction>
make_copy_logical(Module& module, uint32_t result_type_id,
                  uint32_t operand_id)
{
    return make_unary(module, 5, spv::Op::OpCopyLogical,
        result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_ptr_equal(Module& module, uint32_t result_type_id,
               uint32_t ptr1_id, uint32_t ptr2_id)
{
    return make_binary(module, 5, spv::Op::OpPtrEqual,
        result_type_id, ptr1_id, ptr2_id);
}

std::unique_ptr<Instruction>
make_ptr_not_equal(Module& module, uint32_t result_type_id,
                   uint32_t ptr1_id, uint32_t ptr2_id)
{
    return make_binary(module, 5, spv::Op::OpPtrNotEqual,
        result_type_id, ptr1_id, ptr2_id);
}

std::unique_ptr<Instruction>
make_ptr_diff(Module& module, uint32_t result_type_id,
              uint32_t ptr1_id, uint32_t ptr2_id)
{
    return make_binary(module, 5, spv::Op::OpPtrDiff,
        result_type_id, ptr1_id, ptr2_id);
}

std::unique_ptr<Instruction>
make_less_or_greater(Module& module, uint32_t result_type_id,
                     uint32_t lhs_id, uint32_t rhs_id)
{
    return make_binary(module, 5, spv::Op::OpLessOrGreater,
        result_type_id, lhs_id, rhs_id);
}

std::unique_ptr<Instruction>
make_ordered(Module& module, uint32_t result_type_id,
             uint32_t lhs_id, uint32_t rhs_id)
{
    return make_binary(module, 5, spv::Op::OpOrdered,
        result_type_id, lhs_id, rhs_id);
}

std::unique_ptr<Instruction>
make_unordered(Module& module, uint32_t result_type_id,
               uint32_t lhs_id, uint32_t rhs_id)
{
    return make_binary(module, 5, spv::Op::OpUnordered,
        result_type_id, lhs_id, rhs_id);
}

std::unique_ptr<Instruction>
make_quantize_to_f16(Module& module, uint32_t result_type_id,
                     uint32_t operand_id)
{
    return make_unary(module, 5, spv::Op::OpQuantizeToF16,
        result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_sat_convert(Module& module, spv::Op opcode, uint32_t result_type_id,
                 uint32_t operand_id)
{
    return make_unary(module, 5, opcode, result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_modulo(Module& module, spv::Op opcode, uint32_t result_type_id,
            uint32_t lhs_id, uint32_t rhs_id)
{
    return make_binary(module, 5, opcode, result_type_id, lhs_id, rhs_id);
}

std::unique_ptr<Instruction>
make_generic_ptr_mem_semantics(Module& module, uint32_t result_type_id,
                               uint32_t ptr_id)
{
    return make_unary(module, 5, spv::Op::OpGenericPtrMemSemantics,
        result_type_id, ptr_id);
}

std::unique_ptr<Instruction>
make_in_bounds_ptr_access_chain(Module& module, uint32_t result_type_id,
                                uint32_t base_id,
                                std::span<const uint32_t> indices)
{
    const uint16_t wc = static_cast<uint16_t>(5 + indices.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpInBoundsPtrAccessChain);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    for (size_t i = 0; i < indices.size(); ++i) {
        inst->words()[4 + i] = indices[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_module_processed(Module& module, uint32_t string_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpModuleProcessed);
    inst->words()[2] = string_id;
    return inst;
}

std::unique_ptr<Instruction>
make_decoration_id(Module& module, uint32_t target_id, spv::Decoration decor,
                   uint32_t id_operand)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpDecorateId);
    inst->words()[1] = target_id;
    inst->words()[2] = static_cast<uint32_t>(decor);
    inst->words()[3] = id_operand;
    return inst;
}

std::unique_ptr<Instruction>
make_constant_pipe_storage(Module& module, uint32_t result_type_id,
                           uint32_t constants_id, uint32_t flags)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConstantPipeStorage);
    inst->words()[2] = result_type_id;
    inst->words()[3] = constants_id;
    inst->words()[4] = flags;
    return inst;
}

std::unique_ptr<Instruction>
make_size_of(Module& module, uint32_t result_type_id, uint32_t pointer_id)
{
    return make_unary(module, 5, spv::Op::OpSizeOf,
        result_type_id, pointer_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_quad_broadcast(Module& module, uint32_t result_type_id,
                                      uint32_t operand_id, uint32_t id_id)
{
    return make_ternary(module, 5, spv::Op::OpGroupNonUniformQuadBroadcast,
        result_type_id, operand_id, id_id, 0);
}

std::unique_ptr<Instruction>
make_group_non_uniform_quad_swap(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id)
{
    return make_unary(module, 5, spv::Op::OpGroupNonUniformQuadSwap,
        result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_ballot_count(Module& module, uint32_t result_type_id,
                                    uint32_t ballot_id, uint32_t bit_id)
{
    if (bit_id != 0) {
        return make_ternary(module, 6, spv::Op::OpGroupNonUniformBallotBitCount,
            result_type_id, ballot_id, bit_id, 0);
    }
    return make_unary(module, 5, spv::Op::OpGroupNonUniformBallotBitCount,
        result_type_id, ballot_id);
}

// ── Dot products (Intel DOT opcodes) ───────────────────────────────

/**
 * @brief Create OpDot / OpSDot / OpUDot / OpSUDot.
 * Word layout: [wc+opcode, result_id, result_type, lhs, rhs]
 */
static std::unique_ptr<Instruction>
make_dot_impl(Module& module, spv::Op opcode, uint32_t result_type_id,
              uint32_t lhs_id, uint32_t rhs_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = lhs_id;
    inst->words()[4] = rhs_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_dot(Module& module, uint32_t result_type_id,
         uint32_t lhs_id, uint32_t rhs_id)
{
    return make_dot_impl(module, spv::Op::OpDot,
        result_type_id, lhs_id, rhs_id);
}

std::unique_ptr<Instruction>
make_sdott(Module& module, uint32_t result_type_id,
           uint32_t lhs_id, uint32_t rhs_id)
{
    return make_dot_impl(module, spv::Op::OpSDot,
        result_type_id, lhs_id, rhs_id);
}

std::unique_ptr<Instruction>
make_udott(Module& module, uint32_t result_type_id,
           uint32_t lhs_id, uint32_t rhs_id)
{
    return make_dot_impl(module, spv::Op::OpUDot,
        result_type_id, lhs_id, rhs_id);
}

std::unique_ptr<Instruction>
make_sudott(Module& module, uint32_t result_type_id,
            uint32_t lhs_id, uint32_t rhs_id)
{
    return make_dot_impl(module, spv::Op::OpSUDot,
        result_type_id, lhs_id, rhs_id);
}

/**
 * @brief Create OpSDotAccSat / OpUDotAccSat / OpSUDotAccSat.
 * Word layout: [wc+opcode, result_id, result_type, lhs, rhs, acc]
 */
static std::unique_ptr<Instruction>
make_dot_acc_sat_impl(Module& module, spv::Op opcode,
                      uint32_t result_type_id,
                      uint32_t lhs_id, uint32_t rhs_id,
                      uint32_t acc_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = lhs_id;
    inst->words()[4] = rhs_id;
    inst->words()[5] = acc_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_sdott_acc_sat(Module& module, uint32_t result_type_id,
                   uint32_t lhs_id, uint32_t rhs_id,
                   uint32_t acc_id)
{
    return make_dot_acc_sat_impl(module, spv::Op::OpSDotAccSat,
        result_type_id, lhs_id, rhs_id, acc_id);
}

std::unique_ptr<Instruction>
make_udott_acc_sat(Module& module, uint32_t result_type_id,
                   uint32_t lhs_id, uint32_t rhs_id,
                   uint32_t acc_id)
{
    return make_dot_acc_sat_impl(module, spv::Op::OpUDotAccSat,
        result_type_id, lhs_id, rhs_id, acc_id);
}

std::unique_ptr<Instruction>
make_sudott_acc_sat(Module& module, uint32_t result_type_id,
                    uint32_t lhs_id, uint32_t rhs_id,
                    uint32_t acc_id)
{
    return make_dot_acc_sat_impl(module, spv::Op::OpSUDotAccSat,
        result_type_id, lhs_id, rhs_id, acc_id);
}

// ── Integer arithmetic ─────────────────────────────────────────────

/**
 * @brief Create OpUDiv / OpSRem / OpSMod.
 * Word layout: [wc+opcode, result_id, result_type, lhs, rhs]
 */
static std::unique_ptr<Instruction>
make_int_arith(Module& module, spv::Op opcode,
               uint32_t result_type_id, uint32_t lhs_id,
               uint32_t rhs_id)
{
    return make_binary(module, 5, opcode,
        result_type_id, lhs_id, rhs_id);
}

std::unique_ptr<Instruction>
make_udiv(Module& module, uint32_t result_type_id,
          uint32_t lhs_id, uint32_t rhs_id)
{
    return make_int_arith(module, spv::Op::OpUDiv,
        result_type_id, lhs_id, rhs_id);
}

std::unique_ptr<Instruction>
make_srem(Module& module, uint32_t result_type_id,
          uint32_t lhs_id, uint32_t rhs_id)
{
    return make_int_arith(module, spv::Op::OpSRem,
        result_type_id, lhs_id, rhs_id);
}

std::unique_ptr<Instruction>
make_smod(Module& module, uint32_t result_type_id,
          uint32_t lhs_id, uint32_t rhs_id)
{
    return make_int_arith(module, spv::Op::OpSMod,
        result_type_id, lhs_id, rhs_id);
}

// ── Logical any/all ────────────────────────────────────────────────

/**
 * @brief Create OpAny / OpAll.
 * Word layout: [wc+opcode, result_id, result_type, operand]
 */
static std::unique_ptr<Instruction>
make_logical_bool(Module& module, spv::Op opcode,
                  uint32_t result_type_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_any(Module& module, uint32_t result_type_id,
         uint32_t operand_id)
{
    return make_logical_bool(module, spv::Op::OpAny,
        result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_all(Module& module, uint32_t result_type_id,
         uint32_t operand_id)
{
    return make_logical_bool(module, spv::Op::OpAll,
        result_type_id, operand_id);
}

// ── Atomic flags ───────────────────────────────────────────────────

/**
 * @brief Create OpAtomicFlagTestAndSet / OpAtomicFlagClear.
 * Word layout: [wc+opcode, result_id, result_type, target, scope]
 * OpAtomicFlagClear additionally needs mask at word[4].
 */
std::unique_ptr<Instruction>
make_atomic_flag_test_and_set(Module& module,
                              uint32_t result_type_id,
                              uint32_t target_id,
                              uint32_t scope_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAtomicFlagTestAndSet);
    inst->words()[2] = result_type_id;
    inst->words()[3] = target_id;
    inst->words()[4] = scope_id;
    return inst;
}

std::unique_ptr<Instruction>
make_atomic_flag_clear(Module& module,
                       uint32_t result_type_id,
                       uint32_t target_id,
                       uint32_t scope_id,
                       uint32_t mask_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAtomicFlagClear);
    inst->words()[2] = result_type_id;
    inst->words()[3] = target_id;
    inst->words()[4] = scope_id;
    inst->words()[5] = mask_id;
    return inst;
}

// ── Convert: QuantizeToF16, SatConvert ─────────────────────────────

/**
 * @brief Create OpSatConvertSToU / OpSatConvertUToS.
 * Word layout: [wc+opcode, result_id, result_type, operand]
 */
static std::unique_ptr<Instruction>
make_sat_convert_impl(Module& module, spv::Op opcode,
                      uint32_t result_type_id,
                      uint32_t operand_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_sat_convert_sto_u(Module& module, uint32_t result_type_id,
                       uint32_t operand_id)
{
    return make_sat_convert_impl(module,
        spv::Op::OpSatConvertSToU,
        result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_sat_convert_uto_s(Module& module, uint32_t result_type_id,
                       uint32_t operand_id)
{
    return make_sat_convert_impl(module,
        spv::Op::OpSatConvertUToS,
        result_type_id, operand_id);
}

// ── CopyObject, Undef, Not, INotEqual ─────────────────────────────

/**
 * @brief Create OpCopyObject.
 * Word layout: [wc+opcode, result_id, result_type, operand]
 */
std::unique_ptr<Instruction>
make_copy_object(Module& module, uint32_t result_type_id,
                 uint32_t operand_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCopyObject);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpUndef.
 * Word layout: [wc+opcode, result_id, result_type]
 */
std::unique_ptr<Instruction>
make_undef(Module& module, uint32_t result_type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpUndef);
    inst->words()[2] = result_type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpNot.
 * Word layout: [wc+opcode, result_id, result_type, operand]
 */
std::unique_ptr<Instruction>
make_not(Module& module, uint32_t result_type_id,
         uint32_t operand_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpNot);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// INotEqual is already covered by make_inot_equal
// OpINotEqual → make_inot_equal (already exists)

// ── Transpose, VectorTimesScalar, OuterProduct ─────────────────────

/**
 * @brief Create OpTranspose.
 * Word layout: [wc+opcode, result_id, result_type, operand]
 */
std::unique_ptr<Instruction>
make_transpose(Module& module, uint32_t result_type_id,
               uint32_t operand_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTranspose);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_vector_times_scalar(Module& module, uint32_t result_type_id,
                         uint32_t vector_id,
                         uint32_t scalar_id)
{
    return make_binary(module, 5,
        spv::Op::OpVectorTimesScalar,
        result_type_id, vector_id, scalar_id);
}

std::unique_ptr<Instruction>
make_outer_product(Module& module, uint32_t result_type_id,
                   uint32_t lhs_id, uint32_t rhs_id)
{
    return make_binary(module, 5, spv::Op::OpOuterProduct,
        result_type_id, lhs_id, rhs_id);
}

// ── Source / Debug builders ────────────────────────────────────────

/**
 * @brief Create OpSource.
 * Word layout: [wc+opcode, result_type, string_id]
 */
std::unique_ptr<Instruction>
make_source(Module& module, uint32_t result_type_id,
            uint32_t string_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSource);
    inst->words()[2] = result_type_id;
    inst->words()[3] = string_id;
    return inst;
}

/**
 * @brief Create OpName.
 * Word layout: [wc+opcode, target_id, string_id]
 */
std::unique_ptr<Instruction>
make_name(Module& module, uint32_t target_id,
          uint32_t string_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpName);
    inst->words()[1] = target_id;
    inst->words()[2] = string_id;
    return inst;
}

/**
 * @brief Create OpString.
 * Word layout: [wc+opcode, result_id, string_id]
 */
std::unique_ptr<Instruction>
make_string(Module& module, uint32_t string_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpString);
    inst->words()[1] = string_id;
    return inst;
}

/**
 * @brief Create OpLine / OpNoLine.
 * OpLine: [wc+opcode, result_type, line, column]
 * OpNoLine: [wc+opcode]
 */
std::unique_ptr<Instruction>
make_line(Module& module, uint32_t result_type_id,
          uint32_t line_id, uint32_t column_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpLine);
    inst->words()[1] = result_type_id;
    inst->words()[2] = line_id;
    inst->words()[3] = column_id;
    inst->set_result_id(0);
    return inst;
}

std::unique_ptr<Instruction>
make_no_line(Module& module)
{
    constexpr uint16_t wc = 2;
    return make_instruction(module, wc, spv::Op::OpNoLine);
}

/**
 * @brief Create OpExtension.
 * Word layout: [wc+opcode, string_id]
 */
std::unique_ptr<Instruction>
make_extension(Module& module, uint32_t string_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpExtension);
    inst->words()[1] = string_id;
    return inst;
}

/**
 * @brief Create OpExtInstImport.
 * Word layout: [wc+opcode, result_id, string_id]
 */
std::unique_ptr<Instruction>
make_extinst_import(Module& module, uint32_t string_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpExtInstImport);
    inst->words()[1] = string_id;
    return inst;
}

// ── TypeVoid ───────────────────────────────────────────────────────

/**
 * @brief Create OpTypeVoid.
 * Word layout: [wc+opcode, result_id]
 */
std::unique_ptr<Instruction>
make_type_void(Module& module)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeVoid);
    return inst;
}

// ── NamedBarriers ──────────────────────────────────────────────────

/**
 * @brief Create OpNamedBarrierInitialize.
 * Word layout: [wc+opcode, result_id, result_type, barrier_id, exec_scope, local_size]
 */
std::unique_ptr<Instruction>
make_named_barrier_initialize(Module& module,
                              uint32_t result_type_id,
                              uint32_t barrier_id,
                              uint32_t exec_scope_id,
                              uint32_t local_size_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpNamedBarrierInitialize);
    inst->words()[2] = result_type_id;
    inst->words()[3] = barrier_id;
    inst->words()[4] = exec_scope_id;
    inst->words()[5] = local_size_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpMemoryNamedBarrier.
 * Word layout: [wc+opcode, result_type, barrier_id, exec_scope, memory_semantics]
 */
std::unique_ptr<Instruction>
make_memory_named_barrier(Module& module,
                          uint32_t result_type_id,
                          uint32_t barrier_id,
                          uint32_t exec_scope_id,
                          uint32_t memory_semantics_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpMemoryNamedBarrier);
    inst->words()[2] = result_type_id;
    inst->words()[3] = barrier_id;
    inst->words()[4] = exec_scope_id;
    inst->words()[5] = memory_semantics_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── IsValidReserveId ───────────────────────────────────────────────

/**
 * @brief Create OpIsValidReserveId.
 * Word layout: [wc+opcode, result_id, result_type, pipe_storage_id]
 */
std::unique_ptr<Instruction>
make_is_valid_reserve_id(Module& module,
                         uint32_t result_type_id,
                         uint32_t pipe_storage_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpIsValidReserveId);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pipe_storage_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Function / FunctionParameter ───────────────────────────────────

/**
 * @brief Create OpFunction.
 * Word layout: [wc+opcode, result_id, result_type, function_type_id, linkage_type]
 */
std::unique_ptr<Instruction>
make_function(Module& module, uint32_t result_type_id,
              uint32_t function_type_id,
              uint32_t linkage_type_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpFunction);
    inst->words()[2] = result_type_id;
    inst->words()[3] = function_type_id;
    inst->words()[4] = linkage_type_id;
    return inst;
}

/**
 * @brief Create OpFunctionParameter.
 * Word layout: [wc+opcode, result_id, result_type]
 */
std::unique_ptr<Instruction>
make_function_parameter(Module& module,
                        uint32_t result_type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpFunctionParameter);
    inst->words()[2] = result_type_id;
    return inst;
}

// ── Group operations (OpGroup*) ──────────────────────────────────────

/**
 * @brief Create OpGroupAll / OpGroupAny.
 * Word layout: [wc+opcode, result_id, result_type, operand]
 */
static std::unique_ptr<Instruction>
make_group_bool_op(Module& module, spv::Op opcode,
                   uint32_t result_type_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_group_all(Module& module, uint32_t result_type_id,
               uint32_t operand_id)
{
    return make_group_bool_op(module, spv::Op::OpGroupAll,
        result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_group_any(Module& module, uint32_t result_type_id,
               uint32_t operand_id)
{
    return make_group_bool_op(module, spv::Op::OpGroupAny,
        result_type_id, operand_id);
}

/**
 * @brief Create OpGroupBroadcast.
 * Word layout: [wc+opcode, result_id, result_type, operand, id, scope]
 */
std::unique_ptr<Instruction>
make_group_broadcast(Module& module, uint32_t result_type_id,
                     uint32_t operand_id, uint32_t id_id,
                     uint32_t scope_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupBroadcast);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->words()[4] = id_id;
    inst->words()[5] = scope_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpGroupIAdd / OpGroupFAdd / OpGroupFMin / OpGroupUMin /
 *        OpGroupSMin / OpGroupUMax / OpGroupSMax / OpGroupIMul /
 *        OpGroupFMul / OpGroupIAnd / OpGroupIOr / OpGroupIXor /
 *        OpGroupLogicalAnd / OpGroupLogicalOr / OpGroupLogicalXor.
 * Word layout: [wc+opcode, result_id, result_type, operand, group, scope]
 */
static std::unique_ptr<Instruction>
make_group_arithmetic(Module& module, spv::Op opcode,
                      uint32_t result_type_id, uint32_t operand_id,
                      uint32_t group_id, uint32_t scope_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->words()[4] = group_id;
    inst->words()[5] = scope_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_group_i_add(Module& module, uint32_t result_type_id,
                 uint32_t operand_id, uint32_t group_id,
                 uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupIAdd,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_f_add(Module& module, uint32_t result_type_id,
                 uint32_t operand_id, uint32_t group_id,
                 uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupFAdd,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_fmin(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupFMin,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_um_in(Module& module, uint32_t result_type_id,
                 uint32_t operand_id, uint32_t group_id,
                 uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupUMin,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_smin(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupSMin,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_umax(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupUMax,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_smax(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupSMax,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_f_max(Module& module, uint32_t result_type_id,
                 uint32_t operand_id, uint32_t group_id,
                 uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupFMax,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_imul(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupIMulKHR,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_fmul(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupFMulKHR,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_i_and(Module& module, uint32_t result_type_id,
                 uint32_t operand_id, uint32_t group_id,
                 uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupBitwiseAndKHR,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_i_or(Module& module, uint32_t result_type_id,
                uint32_t operand_id, uint32_t group_id,
                uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupBitwiseOrKHR,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_i_xor(Module& module, uint32_t result_type_id,
                 uint32_t operand_id, uint32_t group_id,
                 uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupBitwiseXorKHR,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_logical_and(Module& module, uint32_t result_type_id,
                       uint32_t operand_id, uint32_t group_id,
                       uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupLogicalAndKHR,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_logical_or(Module& module, uint32_t result_type_id,
                      uint32_t operand_id, uint32_t group_id,
                      uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupLogicalOrKHR,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_logical_xor(Module& module, uint32_t result_type_id,
                       uint32_t operand_id, uint32_t group_id,
                       uint32_t scope_id)
{
    return make_group_arithmetic(module, spv::Op::OpGroupLogicalXorKHR,
        result_type_id, operand_id, group_id, scope_id);
}

// ── BitFieldUExtract ─────────────────────────────────────────────────

/**
 * @brief Create OpBitFieldUExtract.
 * Word layout: [wc+opcode, result_id, result_type, base_id, offset_id, count_id]
 */
std::unique_ptr<Instruction>
make_bit_field_uextract(Module& module, uint32_t result_type_id,
                        uint32_t base_id, uint32_t offset_id,
                        uint32_t count_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpBitFieldUExtract);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    inst->words()[4] = offset_id;
    inst->words()[5] = count_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── SpecConstantTrue/False ───────────────────────────────────────────

/**
 * @brief Create OpSpecConstantTrue / OpSpecConstantFalse.
 * Word layout: [wc+opcode, result_id, result_type]
 */
std::unique_ptr<Instruction>
make_spec_constant_true(Module& module, uint32_t result_type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSpecConstantTrue);
    inst->words()[2] = result_type_id;
    return inst;
}

std::unique_ptr<Instruction>
make_spec_constant_false(Module& module, uint32_t result_type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSpecConstantFalse);
    inst->words()[2] = result_type_id;
    return inst;
}

// ── Pipe/Enqueue ─────────────────────────────────────────────────────

/**
 * @brief Create OpReserveReadPipePackets / OpReserveWritePipePackets.
 * Word layout: [wc+opcode, result_id, result_type, pipe_storage_id, dim, packed_dims]
 */
static std::unique_ptr<Instruction>
make_reserve_pipe(Module& module, spv::Op opcode,
                  uint32_t result_type_id, uint32_t pipe_storage_id,
                  uint32_t dim_id, uint32_t packed_dims_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pipe_storage_id;
    inst->words()[4] = dim_id;
    inst->words()[5] = packed_dims_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_reserve_read_pipe_packets(Module& module, uint32_t result_type_id,
                               uint32_t pipe_storage_id,
                               uint32_t dim_id, uint32_t packed_dims_id)
{
    return make_reserve_pipe(module, spv::Op::OpReserveReadPipePackets,
        result_type_id, pipe_storage_id, dim_id, packed_dims_id);
}

std::unique_ptr<Instruction>
make_reserve_write_pipe_packets(Module& module, uint32_t result_type_id,
                                uint32_t pipe_storage_id,
                                uint32_t dim_id, uint32_t packed_dims_id)
{
    return make_reserve_pipe(module, spv::Op::OpReserveWritePipePackets,
        result_type_id, pipe_storage_id, dim_id, packed_dims_id);
}

/**
 * @brief Create OpGroupCommitReadPipe / OpGroupCommitWritePipe.
 * Word layout: [wc+opcode, pipe_storage_id, group_id, scope_id]
 */
static std::unique_ptr<Instruction>
make_commit_pipe(Module& module, spv::Op opcode,
                 uint32_t pipe_storage_id, uint32_t group_id,
                 uint32_t scope_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = pipe_storage_id;
    inst->words()[2] = group_id;
    inst->words()[3] = scope_id;
    return inst;
}

std::unique_ptr<Instruction>
make_group_commit_read_pipe(Module& module,
                            uint32_t pipe_storage_id,
                            uint32_t group_id,
                            uint32_t scope_id)
{
    return make_commit_pipe(module, spv::Op::OpGroupCommitReadPipe,
        pipe_storage_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_commit_write_pipe(Module& module,
                             uint32_t pipe_storage_id,
                             uint32_t group_id,
                             uint32_t scope_id)
{
    return make_commit_pipe(module, spv::Op::OpGroupCommitWritePipe,
        pipe_storage_id, group_id, scope_id);
}

/**
 * @brief Create OpEnqueueMarker.
 * Word layout: [wc+opcode, event_setup_id, event_id, queue_id, work_dim_id,
 *               global_offset_id, global_work_offset_id, global_work_size_id,
 *               local_work_size_id, num_events_id, events_ptr_id]
 */
std::unique_ptr<Instruction>
make_enqueue_marker(Module& module, uint32_t result_type_id,
                    uint32_t event_setup_id, uint32_t queue_id,
                    uint32_t work_dim_id, uint32_t global_offset_id,
                    uint32_t global_work_offset_id,
                    uint32_t global_work_size_id,
                    uint32_t local_work_size_id,
                    uint32_t num_events_id,
                    uint32_t events_ptr_id)
{
    constexpr uint16_t wc = 12;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpEnqueueMarker);
    inst->words()[2] = event_setup_id;
    inst->words()[3] = queue_id;
    inst->words()[4] = work_dim_id;
    inst->words()[5] = global_offset_id;
    inst->words()[6] = global_work_offset_id;
    inst->words()[7] = global_work_size_id;
    inst->words()[8] = local_work_size_id;
    inst->words()[9] = num_events_id;
    inst->words()[10] = events_ptr_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Source/Debug continuations ───────────────────────────────────────

/**
 * @brief Create OpSourceContinued.
 * Word layout: [wc+opcode, string_fragment]
 */
std::unique_ptr<Instruction>
make_source_continued(Module& module,
                      std::span<const uint32_t> fragment)
{
    const uint16_t wc = static_cast<uint16_t>(2 + fragment.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSourceContinued);
    for (size_t i = 0; i < fragment.size(); ++i) {
        inst->words()[1 + i] = fragment[i];
    }
    return inst;
}

/**
 * @brief Create OpSourceExtension.
 * Word layout: [wc+opcode, string_id]
 */
std::unique_ptr<Instruction>
make_source_extension(Module& module, uint32_t string_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSourceExtension);
    inst->words()[1] = string_id;
    return inst;
}

// ── Sparse image sampling ───────────────────────────────────────────

/**
 * @brief Create OpImageSparseSampleImplicitLod / OpImageSparseSampleExplicitLod.
 * Implicit: [wc, result_type, sampled_img, coords, bias?]
 * Explicit: [wc, result_type, sampled_img, coords, sampler, sample_or_lod, dref?]
 */
std::unique_ptr<Instruction>
make_image_sparse_sample(Module& module, spv::Op opcode,
                         uint32_t result_type_id,
                         uint32_t sampled_img_id, uint32_t coords_id,
                         uint32_t sampler_id,
                         uint32_t sample_or_lod_id,
                         uint32_t bias_id, uint32_t dref_id)
{
    uint16_t wc = 5;
    if (opcode == spv::Op::OpImageSparseSampleExplicitLod) {
        wc = 6;
        if (dref_id != 0) ++wc;
    } else if (opcode == spv::Op::OpImageSparseSampleDrefImplicitLod ||
               opcode == spv::Op::OpImageSparseSampleProjDrefImplicitLod) {
        wc = 6;
    } else if (opcode == spv::Op::OpImageSparseSampleDrefExplicitLod ||
               opcode == spv::Op::OpImageSparseSampleProjDrefExplicitLod) {
        wc = 7;
    }

    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;

    size_t w = 5;
    if (opcode == spv::Op::OpImageSparseSampleExplicitLod ||
        opcode == spv::Op::OpImageSparseSampleProjExplicitLod ||
        opcode == spv::Op::OpImageSparseSampleDrefExplicitLod ||
        opcode == spv::Op::OpImageSparseSampleProjDrefExplicitLod) {
        inst->words()[w++] = sampler_id;
        inst->words()[w++] = sample_or_lod_id;
    }
    if (bias_id != 0) {
        inst->words()[w++] = bias_id;
    }
    if (dref_id != 0 &&
        (opcode == spv::Op::OpImageSparseSampleExplicitLod ||
         opcode == spv::Op::OpImageSparseSampleDrefExplicitLod ||
         opcode == spv::Op::OpImageSparseSampleProjExplicitLod ||
         opcode == spv::Op::OpImageSparseSampleProjDrefExplicitLod)) {
        inst->words()[w++] = dref_id;
    }
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_sparse_sample_implicit_lod(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t sampled_img_id,
                                      uint32_t coords_id)
{
    return make_image_sparse_sample(module,
        spv::Op::OpImageSparseSampleImplicitLod,
        result_type_id, sampled_img_id, coords_id,
        0, 0, 0, 0);
}

std::unique_ptr<Instruction>
make_image_sparse_sample_explicit_lod(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t sampled_img_id,
                                      uint32_t coords_id,
                                      uint32_t sampler_id,
                                      uint32_t sample_or_lod_id)
{
    return make_image_sparse_sample(module,
        spv::Op::OpImageSparseSampleExplicitLod,
        result_type_id, sampled_img_id, coords_id,
        sampler_id, sample_or_lod_id, 0, 0);
}

std::unique_ptr<Instruction>
make_image_sparse_sample_dref_implicit_lod(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t sampled_img_id,
                                           uint32_t coords_id,
                                           uint32_t dref_id)
{
    return make_image_sparse_sample(module,
        spv::Op::OpImageSparseSampleDrefImplicitLod,
        result_type_id, sampled_img_id, coords_id,
        0, 0, 0, dref_id);
}

std::unique_ptr<Instruction>
make_image_sparse_sample_dref_explicit_lod(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t sampled_img_id,
                                           uint32_t coords_id,
                                           uint32_t sampler_id,
                                           uint32_t sample_or_lod_id,
                                           uint32_t dref_id)
{
    return make_image_sparse_sample(module,
        spv::Op::OpImageSparseSampleDrefExplicitLod,
        result_type_id, sampled_img_id, coords_id,
        sampler_id, sample_or_lod_id, 0, dref_id);
}

std::unique_ptr<Instruction>
make_image_sparse_sample_proj_implicit_lod(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t sampled_img_id,
                                           uint32_t coords_id)
{
    return make_image_sparse_sample(module,
        spv::Op::OpImageSparseSampleProjImplicitLod,
        result_type_id, sampled_img_id, coords_id,
        0, 0, 0, 0);
}

std::unique_ptr<Instruction>
make_image_sparse_sample_proj_explicit_lod(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t sampled_img_id,
                                           uint32_t coords_id,
                                           uint32_t sampler_id,
                                           uint32_t sample_or_lod_id)
{
    return make_image_sparse_sample(module,
        spv::Op::OpImageSparseSampleProjExplicitLod,
        result_type_id, sampled_img_id, coords_id,
        sampler_id, sample_or_lod_id, 0, 0);
}

std::unique_ptr<Instruction>
make_image_sparse_sample_proj_dref_implicit_lod(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t sampled_img_id,
                                                uint32_t coords_id,
                                                uint32_t dref_id)
{
    return make_image_sparse_sample(module,
        spv::Op::OpImageSparseSampleProjDrefImplicitLod,
        result_type_id, sampled_img_id, coords_id,
        0, 0, 0, dref_id);
}

std::unique_ptr<Instruction>
make_image_sparse_sample_proj_dref_explicit_lod(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t sampled_img_id,
                                                uint32_t coords_id,
                                                uint32_t sampler_id,
                                                uint32_t sample_or_lod_id,
                                                uint32_t dref_id)
{
    return make_image_sparse_sample(module,
        spv::Op::OpImageSparseSampleProjDrefExplicitLod,
        result_type_id, sampled_img_id, coords_id,
        sampler_id, sample_or_lod_id, 0, dref_id);
}

/**
 * @brief Create OpImageSparseFetch.
 * Word layout: [wc+opcode, result_id, result_type, sampled_img_id, coords_id, lod_id]
 */
std::unique_ptr<Instruction>
make_image_sparse_fetch(Module& module, uint32_t result_type_id,
                        uint32_t sampled_img_id, uint32_t coords_id,
                        uint32_t lod_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageSparseFetch);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = lod_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpImageSparseGather / OpImageSparseDrefGather.
 * Word layout: [wc+opcode, result_id, result_type, sampled_img_id, coords_id,
 *               component/dref_id, offset_id]
 */
static std::unique_ptr<Instruction>
make_image_sparse_gather(Module& module, spv::Op opcode,
                         uint32_t result_type_id,
                         uint32_t sampled_img_id, uint32_t coords_id,
                         uint32_t component_id, uint32_t offset_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = component_id;
    inst->words()[6] = offset_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_sparse_gather(Module& module, uint32_t result_type_id,
                         uint32_t sampled_img_id, uint32_t coords_id,
                         uint32_t component_id, uint32_t offset_id)
{
    return make_image_sparse_gather(module,
        spv::Op::OpImageSparseGather,
        result_type_id, sampled_img_id, coords_id,
        component_id, offset_id);
}

std::unique_ptr<Instruction>
make_image_sparse_dref_gather(Module& module, uint32_t result_type_id,
                              uint32_t sampled_img_id, uint32_t coords_id,
                              uint32_t dref_id, uint32_t offset_id)
{
    return make_image_sparse_gather(module,
        spv::Op::OpImageSparseDrefGather,
        result_type_id, sampled_img_id, coords_id,
        dref_id, offset_id);
}

/**
 * @brief Create OpImageSparseTexelsResident.
 * Word layout: [wc+opcode, result_id, result_type, operand]
 */
std::unique_ptr<Instruction>
make_image_sparse_texels_resident(Module& module, uint32_t result_type_id,
                                  uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageSparseTexelsResident);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpImageSparseRead.
 * Word layout: [wc+opcode, result_id, result_type, image_id, coords_id, sample_or_lod]
 */
std::unique_ptr<Instruction>
make_image_sparse_read(Module& module, uint32_t result_type_id,
                       uint32_t image_id, uint32_t coords_id,
                       uint32_t sample_or_lod_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageSparseRead);
    inst->words()[2] = result_type_id;
    inst->words()[3] = image_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = sample_or_lod_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Non-sparse image Dref/Proj sampling ─────────────────────────────
// Layouts match the sparse variants but with different opcodes.

/**
 * @brief Create OpImageSampleDrefImplicitLod / OpImageSampleDrefExplicitLod /
 *        OpImageSampleProjImplicitLod / OpImageSampleProjExplicitLod /
 *        OpImageSampleProjDrefImplicitLod / OpImageSampleProjDrefExplicitLod.
 */
std::unique_ptr<Instruction>
make_image_sample_dref_proj(Module& module, spv::Op opcode,
                            uint32_t result_type_id,
                            uint32_t sampled_img_id, uint32_t coords_id,
                            uint32_t sampler_id,
                            uint32_t sample_or_lod_id,
                            uint32_t dref_id)
{
    uint16_t wc = 5;
    bool has_proj = (opcode == spv::Op::OpImageSampleProjImplicitLod ||
                     opcode == spv::Op::OpImageSampleProjExplicitLod ||
                     opcode == spv::Op::OpImageSampleProjDrefImplicitLod ||
                     opcode == spv::Op::OpImageSampleProjDrefExplicitLod);
    bool has_dref = (opcode == spv::Op::OpImageSampleDrefImplicitLod ||
                     opcode == spv::Op::OpImageSampleDrefExplicitLod ||
                     opcode == spv::Op::OpImageSampleProjDrefImplicitLod ||
                     opcode == spv::Op::OpImageSampleProjDrefExplicitLod);
    bool explicit_lod = (opcode == spv::Op::OpImageSampleExplicitLod ||
                         opcode == spv::Op::OpImageSampleDrefExplicitLod ||
                         opcode == spv::Op::OpImageSampleProjExplicitLod ||
                         opcode == spv::Op::OpImageSampleProjDrefExplicitLod);

    // Calculate word count
    if (explicit_lod) {
        wc = 6;
        if (has_dref) ++wc;
    } else if (has_dref) {
        wc = 6;
    }

    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;

    size_t w = 5;
    if (explicit_lod) {
        inst->words()[w++] = sampler_id;
        inst->words()[w++] = sample_or_lod_id;
    }
    if (has_dref) {
        inst->words()[w++] = dref_id;
    }
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_sample_dref_implicit_lod(Module& module,
                                    uint32_t result_type_id,
                                    uint32_t sampled_img_id,
                                    uint32_t coords_id,
                                    uint32_t dref_id)
{
    return make_image_sample_dref_proj(module,
        spv::Op::OpImageSampleDrefImplicitLod,
        result_type_id, sampled_img_id, coords_id,
        0, 0, dref_id);
}

std::unique_ptr<Instruction>
make_image_sample_dref_explicit_lod(Module& module,
                                    uint32_t result_type_id,
                                    uint32_t sampled_img_id,
                                    uint32_t coords_id,
                                    uint32_t sampler_id,
                                    uint32_t sample_or_lod_id,
                                    uint32_t dref_id)
{
    return make_image_sample_dref_proj(module,
        spv::Op::OpImageSampleDrefExplicitLod,
        result_type_id, sampled_img_id, coords_id,
        sampler_id, sample_or_lod_id, dref_id);
}

std::unique_ptr<Instruction>
make_image_sample_proj_implicit_lod(Module& module,
                                    uint32_t result_type_id,
                                    uint32_t sampled_img_id,
                                    uint32_t coords_id)
{
    return make_image_sample_dref_proj(module,
        spv::Op::OpImageSampleProjImplicitLod,
        result_type_id, sampled_img_id, coords_id,
        0, 0, 0);
}

std::unique_ptr<Instruction>
make_image_sample_proj_explicit_lod(Module& module,
                                    uint32_t result_type_id,
                                    uint32_t sampled_img_id,
                                    uint32_t coords_id,
                                    uint32_t sampler_id,
                                    uint32_t sample_or_lod_id)
{
    return make_image_sample_dref_proj(module,
        spv::Op::OpImageSampleProjExplicitLod,
        result_type_id, sampled_img_id, coords_id,
        sampler_id, sample_or_lod_id, 0);
}

std::unique_ptr<Instruction>
make_image_sample_proj_dref_implicit_lod(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t sampled_img_id,
                                         uint32_t coords_id,
                                         uint32_t dref_id)
{
    return make_image_sample_dref_proj(module,
        spv::Op::OpImageSampleProjDrefImplicitLod,
        result_type_id, sampled_img_id, coords_id,
        0, 0, dref_id);
}

std::unique_ptr<Instruction>
make_image_sample_proj_dref_explicit_lod(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t sampled_img_id,
                                         uint32_t coords_id,
                                         uint32_t sampler_id,
                                         uint32_t sample_or_lod_id,
                                         uint32_t dref_id)
{
    return make_image_sample_dref_proj(module,
        spv::Op::OpImageSampleProjDrefExplicitLod,
        result_type_id, sampled_img_id, coords_id,
        sampler_id, sample_or_lod_id, dref_id);
}

// ── GroupWaitEvents / GroupAsyncCopy ────────────────────────────────

/**
 * @brief Create OpGroupWaitEvents.
 * Word layout: [wc+opcode, num_events_id, events_ptr_id]
 */
std::unique_ptr<Instruction>
make_group_wait_events(Module& module,
                       uint32_t num_events_id,
                       uint32_t events_ptr_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupWaitEvents);
    inst->words()[1] = num_events_id;
    inst->words()[2] = events_ptr_id;
    return inst;
}

/**
 * @brief Create OpGroupAsyncCopy.
 * Word layout: [wc+opcode, result_type, result_id,
 *               event_setup_id, event_id, queue_id, work_dim_id,
 *               global_offset_id, global_work_offset_id,
 *               global_work_size_id, local_work_size_id,
 *               num_events_id, events_ptr_id]
 */
std::unique_ptr<Instruction>
make_group_async_copy(Module& module, uint32_t result_type_id,
                      uint32_t event_setup_id, uint32_t event_id,
                      uint32_t queue_id, uint32_t work_dim_id,
                      uint32_t global_offset_id,
                      uint32_t global_work_offset_id,
                      uint32_t global_work_size_id,
                      uint32_t local_work_size_id,
                      uint32_t num_events_id,
                      uint32_t events_ptr_id)
{
    constexpr uint16_t wc = 14;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupAsyncCopy);
    inst->words()[2] = result_type_id;
    inst->words()[3] = event_setup_id;
    inst->words()[4] = event_id;
    inst->words()[5] = queue_id;
    inst->words()[6] = work_dim_id;
    inst->words()[7] = global_offset_id;
    inst->words()[8] = global_work_offset_id;
    inst->words()[9] = global_work_size_id;
    inst->words()[10] = local_work_size_id;
    inst->words()[11] = num_events_id;
    inst->words()[12] = events_ptr_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Event ops ────────────────────────────────────────────────────────

/**
 * @brief Create OpRetainEvent / OpReleaseEvent.
 * Word layout: [wc+opcode, result_id, result_type, event_id]
 */
static std::unique_ptr<Instruction>
make_event_retain_release(Module& module, spv::Op opcode,
                          uint32_t result_type_id,
                          uint32_t event_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = event_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_retain_event(Module& module, uint32_t result_type_id,
                  uint32_t event_id)
{
    return make_event_retain_release(module, spv::Op::OpRetainEvent,
        result_type_id, event_id);
}

std::unique_ptr<Instruction>
make_release_event(Module& module, uint32_t result_type_id,
                   uint32_t event_id)
{
    return make_event_retain_release(module, spv::Op::OpReleaseEvent,
        result_type_id, event_id);
}

/**
 * @brief Create OpCreateUserEvent.
 * Word layout: [wc+opcode, result_id, result_type]
 */
std::unique_ptr<Instruction>
make_create_user_event(Module& module, uint32_t result_type_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCreateUserEvent);
    inst->words()[2] = result_type_id;
    return inst;
}

/**
 * @brief Create OpIsValidEvent.
 * Word layout: [wc+opcode, result_id, result_type, event_id]
 */
std::unique_ptr<Instruction>
make_is_valid_event(Module& module, uint32_t result_type_id,
                    uint32_t event_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpIsValidEvent);
    inst->words()[2] = result_type_id;
    inst->words()[3] = event_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpSetUserEventStatus.
 * Word layout: [wc+opcode, event_id, exec_scope, status]
 */
std::unique_ptr<Instruction>
make_set_user_event_status(Module& module, uint32_t event_id,
                           uint32_t exec_scope_id, uint32_t status_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSetUserEventStatus);
    inst->words()[1] = event_id;
    inst->words()[2] = exec_scope_id;
    inst->words()[3] = status_id;
    return inst;
}

/**
 * @brief Create OpCaptureEventProfilingInfo.
 * Word layout: [wc+opcode, event_id, event_profiling_info_id]
 */
std::unique_ptr<Instruction>
make_capture_event_profiling_info(Module& module, uint32_t event_id,
                                  uint32_t profiling_info_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpCaptureEventProfilingInfo);
    inst->words()[1] = event_id;
    inst->words()[2] = profiling_info_id;
    return inst;
}

// ── Group/NonUniform BallotFindLSB/MSB ───────────────────────────────

/**
 * @brief Create OpGroupNonUniformBallotFindLSB / OpGroupNonUniformBallotFindMSB.
 * Word layout: [wc+opcode, result_id, result_type, ballot_id, bit_id]
 * Note: bit_id is optional (0 means all bits)
 */
static std::unique_ptr<Instruction>
make_ballot_find(Module& module, spv::Op opcode,
                 uint32_t result_type_id,
                 uint32_t ballot_id, uint32_t bit_id)
{
    uint16_t wc = bit_id != 0 ? 6 : 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = ballot_id;
    if (bit_id != 0) {
        inst->words()[4] = bit_id;
    }
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_group_non_uniform_ballot_find_lsb(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t ballot_id,
                                       uint32_t bit_id)
{
    return make_ballot_find(module, spv::Op::OpGroupNonUniformBallotFindLSB,
        result_type_id, ballot_id, bit_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_ballot_find_msb(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t ballot_id,
                                       uint32_t bit_id)
{
    return make_ballot_find(module, spv::Op::OpGroupNonUniformBallotFindMSB,
        result_type_id, ballot_id, bit_id);
}

} // namespace spirv_rewriter
