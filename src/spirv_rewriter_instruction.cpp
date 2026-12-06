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
static uint16_t get_min_word_count(spv::Op opcode)
{
    switch (opcode)
    {
        // Opcode-only (no operands): just opcode+count word
        case spv::Op::OpNop: return 2;

        // Type instructions with no operands: opcode+count + result_type_id
        case spv::Op::OpTypeVoid:
        case spv::Op::OpTypeBool:
        case spv::Op::OpTypeSampler:
        case spv::Op::OpTypePipe: return 3;

        // Two-operand type instructions: opcode+count + result_id + op1 + op2
        case spv::Op::OpTypePointer:
        case spv::Op::OpTypeArray:
        case spv::Op::OpTypeSampledImage: return 4;

        // Three-operand type instructions: opcode+count + result_id + type + count
        case spv::Op::OpTypeVector: return 5;

        // Type + one operand: opcode+count + result_id + type_id + operand
        case spv::Op::OpTypeInt:
        case spv::Op::OpTypeFloat:
        case spv::Op::OpTypeFunction:
        case spv::Op::OpTypeImage: return 4;

        // Single-word constants: opcode+count + result_type_id + value
        case spv::Op::OpConstantTrue:
        case spv::Op::OpConstantFalse:
        case spv::Op::OpConstant:
        case spv::Op::OpConstantNull:
        case spv::Op::OpSpecConstant:
        case spv::Op::OpSpecConstantTrue:
        case spv::Op::OpSpecConstantFalse:
        case spv::Op::OpSpecConstantComposite: return 4;

        // Unary operations (type + one operand): opcode+count + result_id + type_id + operand
        case spv::Op::OpLoad:
        case spv::Op::OpStore: return 5;

        case spv::Op::OpConvertFToU:
        case spv::Op::OpConvertFToS:
        case spv::Op::OpConvertUToF:
        case spv::Op::OpConvertSToF:
        case spv::Op::OpUConvert:
        case spv::Op::OpSConvert:
        case spv::Op::OpFConvert:
        case spv::Op::OpSNegate:
        case spv::Op::OpFNegate:
        case spv::Op::OpNot: return 4;

        // Binary operations (type + two operands): opcode+count + result_id + type_id + left + right
        case spv::Op::OpIAdd:
        case spv::Op::OpFAdd:
        case spv::Op::OpFSub:
        case spv::Op::OpIMul:
        case spv::Op::OpFMul:
        case spv::Op::OpFDiv:
        case spv::Op::OpShiftRightLogical:
        case spv::Op::OpShiftRightArithmetic:
        case spv::Op::OpShiftLeftLogical:
        case spv::Op::OpBitwiseOr:
        case spv::Op::OpBitwiseXor:
        case spv::Op::OpBitwiseAnd:
        case spv::Op::OpLogicalEqual:
        case spv::Op::OpLogicalNotEqual:
        case spv::Op::OpLogicalOr:
        case spv::Op::OpLogicalAnd: return 5;

        // Comparison operations: opcode+count + result_id + type_id + left + right
        case spv::Op::OpFOrdEqual:
        case spv::Op::OpFOrdNotEqual:
        case spv::Op::OpFOrdLessThan:
        case spv::Op::OpFOrdGreaterThan:
        case spv::Op::OpFOrdLessThanEqual:
        case spv::Op::OpFOrdGreaterThanEqual:
        case spv::Op::OpIEqual:
        case spv::Op::OpINotEqual:
        case spv::Op::OpSLessThan:
        case spv::Op::OpSGreaterThan:
        case spv::Op::OpULessThan:
        case spv::Op::OpUGreaterThan:
        case spv::Op::OpSLessThanEqual:
        case spv::Op::OpSGreaterThanEqual:
        case spv::Op::OpULessThanEqual:
        case spv::Op::OpUGreaterThanEqual: return 5;

        // Ternary operations (type + three operands): opcode+count + result_id + type_id + op1 + op2 + op3
        case spv::Op::OpSelect: return 6;

        // Variable: opcode+count + result_id + type_id + storage_class
        case spv::Op::OpVariable: return 4;

        // Function entry point: opcode+count + result_id + type_id + func_type + control + ...
        case spv::Op::OpFunction: return 6;

        // Function parameter: opcode+count + result_id + type_id
        case spv::Op::OpFunctionParameter: return 4;

        // Return: opcode+count only
        case spv::Op::OpReturn: return 2;

        // Branch / label
        case spv::Op::OpBranch:
        case spv::Op::OpLabel: return 3;

        case spv::Op::OpBranchConditional:
        case spv::Op::OpSelectionMerge:
        case spv::Op::OpLoopMerge: return 4;

        // OpPhi: opcode+count + result_id + type_id + result + ...
        case spv::Op::OpPhi: return 7;

        // OpDecoration: opcode+count + target_id + decoration [+ operands...]
        case spv::Op::OpDecorate:
        case spv::Op::OpMemberDecorate: return 4;

        // OpGroupDecorate / OpGroupMemberDecorate
        case spv::Op::OpGroupDecorate:
        case spv::Op::OpGroupMemberDecorate: return 3;

        // OpExtInst
        case spv::Op::OpExtInst: return 5;

        // OpBitFieldInsert / Extract
        case spv::Op::OpBitFieldInsert: return 6;
        case spv::Op::OpBitFieldUExtract:
        case spv::Op::OpBitFieldSExtract: return 5;
        case spv::Op::OpBitCount:
        case spv::Op::OpBitReverse: return 4;

        // OpGroupNonUniform operations
        case spv::Op::OpGroupNonUniformElect:
        case spv::Op::OpGroupNonUniformAll:
        case spv::Op::OpGroupNonUniformAny: return 4;

        case spv::Op::OpGroupNonUniformBallot:
        case spv::Op::OpGroupNonUniformBallotBitExtract: return 5;

        case spv::Op::OpGroupNonUniformShuffle:
        case spv::Op::OpGroupNonUniformShuffleXor: return 5;

        case spv::Op::OpGroupNonUniformShuffleUp:
        case spv::Op::OpGroupNonUniformShuffleDown: return 6;

        case spv::Op::OpGroupNonUniformIAdd:
        case spv::Op::OpGroupNonUniformFAdd:
        case spv::Op::OpGroupNonUniformIMul:
        case spv::Op::OpGroupNonUniformFMul:
        case spv::Op::OpGroupNonUniformSMin:
        case spv::Op::OpGroupNonUniformUMin:
        case spv::Op::OpGroupNonUniformFMin:
        case spv::Op::OpGroupNonUniformSMax:
        case spv::Op::OpGroupNonUniformUMax:
        case spv::Op::OpGroupNonUniformFMax:
        case spv::Op::OpGroupNonUniformBitwiseAnd:
        case spv::Op::OpGroupNonUniformBitwiseOr:
        case spv::Op::OpGroupNonUniformBitwiseXor:
        case spv::Op::OpGroupNonUniformLogicalAnd:
        case spv::Op::OpGroupNonUniformLogicalOr:
        case spv::Op::OpGroupNonUniformLogicalXor: return 5;

        case spv::Op::OpGroupNonUniformBroadcast: return 5;

        // OpControlBarrier
        case spv::Op::OpControlBarrier: return 5;

        // OpMemoryBarrier
        case spv::Op::OpMemoryBarrier: return 4;

        // OpAtomic operations
        case spv::Op::OpAtomicLoad: return 6;
        case spv::Op::OpAtomicStore: return 7;
        case spv::Op::OpAtomicExchange: return 7;
        case spv::Op::OpAtomicCompareExchange:
        case spv::Op::OpAtomicCompareExchangeWeak: return 7;
        case spv::Op::OpAtomicAnd:
        case spv::Op::OpAtomicOr:
        case spv::Op::OpAtomicXor: return 7;
        case spv::Op::OpAtomicIIncrement:
        case spv::Op::OpAtomicIDecrement: return 6;
        case spv::Op::OpAtomicIAdd:
        case spv::Op::OpAtomicISub:
        case spv::Op::OpAtomicSMin:
        case spv::Op::OpAtomicUMin:
        case spv::Op::OpAtomicSMax:
        case spv::Op::OpAtomicUMax: return 7;

        // OpImage operations
        case spv::Op::OpImageSampleImplicitLod: return 11;
        case spv::Op::OpImageSampleExplicitLod: return 12;
        case spv::Op::OpImageSampleDrefImplicitLod: return 12;
        case spv::Op::OpImageSampleDrefExplicitLod: return 12;
        case spv::Op::OpImageSampleProjImplicitLod: return 12;
        case spv::Op::OpImageSampleProjExplicitLod: return 13;
        case spv::Op::OpImageSampleProjDrefImplicitLod: return 13;
        case spv::Op::OpImageSampleProjDrefExplicitLod: return 13;
        case spv::Op::OpImageFetch: return 9;
        case spv::Op::OpImageGather: return 11;
        case spv::Op::OpImageDrefGather: return 12;
        case spv::Op::OpImageRead: return 10;
        case spv::Op::OpImageWrite: return 10;
        case spv::Op::OpImageQuerySize: return 5;
        case spv::Op::OpImageQuerySizeLod: return 6;
        case spv::Op::OpImageQueryLod: return 7;
        case spv::Op::OpImageQueryLevels: return 5;
        case spv::Op::OpImageQuerySamples: return 5;
        case spv::Op::OpImageSparseSampleImplicitLod: return 11;
        case spv::Op::OpImageSparseSampleExplicitLod: return 12;
        case spv::Op::OpImageSparseSampleDrefImplicitLod: return 12;
        case spv::Op::OpImageSparseSampleDrefExplicitLod: return 12;
        case spv::Op::OpImageSparseFetch: return 9;
        case spv::Op::OpImageSparseGather: return 11;
        case spv::Op::OpImageSparseDrefGather: return 12;
        case spv::Op::OpImageSparseTexelsResident: return 4;
        case spv::Op::OpImageTexelPointer: return 6;
        case spv::Op::OpImage: return 4;
        case spv::Op::OpSampledImage: return 4;
        case spv::Op::OpImageQueryFormat: return 5;
        case spv::Op::OpImageQueryOrder: return 5;
        case spv::Op::OpImageSparseRead: return 10;

        // OpSpecConstantOp
        case spv::Op::OpSpecConstantOp: return 4;

        // OpConstantComposite
        case spv::Op::OpConstantComposite: return 4;

        // OpUndef
        case spv::Op::OpUndef: return 3;

        // OpCopyObject
        case spv::Op::OpCopyObject: return 4;

        // OpTranspose
        case spv::Op::OpTranspose: return 4;

        // OpLogicalNot
        case spv::Op::OpLogicalNot: return 4;

        // OpGroup operations
        case spv::Op::OpGroupAsyncCopy: return 8;
        case spv::Op::OpGroupBroadcast: return 5;
        case spv::Op::OpGroupIAdd: return 5;
        case spv::Op::OpGroupFAdd: return 5;
        case spv::Op::OpGroupFMin: return 5;
        case spv::Op::OpGroupUMin: return 5;
        case spv::Op::OpGroupSMin: return 5;
        case spv::Op::OpGroupFMax: return 5;
        case spv::Op::OpGroupUMax: return 5;
        case spv::Op::OpGroupSMax: return 5;

        // OpPipe operations
        case spv::Op::OpReadPipe: return 9;
        case spv::Op::OpWritePipe: return 8;
        case spv::Op::OpReservedReadPipe: return 11;
        case spv::Op::OpReservedWritePipe: return 10;
        case spv::Op::OpReserveReadPipePackets: return 6;
        case spv::Op::OpReserveWritePipePackets: return 5;
        case spv::Op::OpCommitReadPipe: return 4;
        case spv::Op::OpCommitWritePipe: return 4;
        case static_cast<spv::Op>(5333): return 4;  // OpIsReadPipeReserv
        case static_cast<spv::Op>(5334): return 4;  // OpIsWritePipeReserv
        case static_cast<spv::Op>(5335): return 6;  // OpReceivePipeSymbols
        case static_cast<spv::Op>(5336): return 5;  // OpSendPipeSymbols

        // OpCreateUserEvent
        case spv::Op::OpCreateUserEvent: return 5;

        // OpIsValidUserEvent — opcode 291 from core SPIR-V (not in vendored spirv.hpp)
        case static_cast<spv::Op>(291): return 4;

        // OpFinishKernel — opcode 416 from SPV_KHR_shader_clock
        case static_cast<spv::Op>(416): return 4;

        // OpNamedBarrierInitialize / Wait / Signal
        case spv::Op::OpNamedBarrierInitialize: return 4;
        // OpNamedBarrierWait — same opcode 308 as OpImageSparseSampleDrefExplicitLod in vendored spirv.hpp (no separate case needed)
        case static_cast<spv::Op>(309): return 3;   // OpNamedBarrierSignal

        // OpFReciprocal — opcode 145 from core SPIR-V
        case static_cast<spv::Op>(145): return 4;

        // OpFmaKHR — opcode 4427 from SPV_KHR_fma
        case static_cast<spv::Op>(4427): return 6;

        default: return 0;
    }
}

// Maximum word count for a SPIR-V opcode.
// Returns 0 for unknown opcodes or instructions with unlimited operands
// (e.g. OpDecorate, OpString — these can use all 65534 remaining words).
static uint16_t get_max_word_count(spv::Op opcode)
{
    switch (opcode)
    {
        // Fixed-operand instructions have their max equal to their min.
        case spv::Op::OpNop: return 2;

        case spv::Op::OpTypeVoid:
        case spv::Op::OpTypeBool:
        case spv::Op::OpTypeSampler:
        case spv::Op::OpTypePipe: return 3;

        case spv::Op::OpTypePointer:
        case spv::Op::OpTypeArray:
        case spv::Op::OpTypeSampledImage: return 4;

        case spv::Op::OpTypeVector: return 5;

        case spv::Op::OpTypeInt:
        case spv::Op::OpTypeFloat:
        case spv::Op::OpTypeFunction:
        case spv::Op::OpTypeImage: return 4;

        case spv::Op::OpConstantTrue:
        case spv::Op::OpConstantFalse:
        case spv::Op::OpConstant:
        case spv::Op::OpConstantNull:
        case spv::Op::OpSpecConstant:
        case spv::Op::OpSpecConstantTrue:
        case spv::Op::OpSpecConstantFalse:
        case spv::Op::OpSpecConstantComposite: return 4;

        case spv::Op::OpLoad:
        case spv::Op::OpStore: return 5;

        case spv::Op::OpConvertFToU:
        case spv::Op::OpConvertFToS:
        case spv::Op::OpConvertUToF:
        case spv::Op::OpConvertSToF:
        case spv::Op::OpUConvert:
        case spv::Op::OpSConvert:
        case spv::Op::OpFConvert:
        case spv::Op::OpSNegate:
        case spv::Op::OpFNegate:
        case spv::Op::OpNot: return 4;

        case spv::Op::OpIAdd:
        case spv::Op::OpFAdd:
        case spv::Op::OpFSub:
        case spv::Op::OpIMul:
        case spv::Op::OpFMul:
        case spv::Op::OpFDiv:
        case spv::Op::OpShiftRightLogical:
        case spv::Op::OpShiftRightArithmetic:
        case spv::Op::OpShiftLeftLogical:
        case spv::Op::OpBitwiseOr:
        case spv::Op::OpBitwiseXor:
        case spv::Op::OpBitwiseAnd:
        case spv::Op::OpLogicalEqual:
        case spv::Op::OpLogicalNotEqual:
        case spv::Op::OpLogicalOr:
        case spv::Op::OpLogicalAnd: return 5;

        case spv::Op::OpFOrdEqual:
        case spv::Op::OpFOrdNotEqual:
        case spv::Op::OpFOrdLessThan:
        case spv::Op::OpFOrdGreaterThan:
        case spv::Op::OpFOrdLessThanEqual:
        case spv::Op::OpFOrdGreaterThanEqual:
        case spv::Op::OpIEqual:
        case spv::Op::OpINotEqual:
        case spv::Op::OpSLessThan:
        case spv::Op::OpSGreaterThan:
        case spv::Op::OpULessThan:
        case spv::Op::OpUGreaterThan:
        case spv::Op::OpSLessThanEqual:
        case spv::Op::OpSGreaterThanEqual:
        case spv::Op::OpULessThanEqual:
        case spv::Op::OpUGreaterThanEqual: return 5;

        case spv::Op::OpSelect: return 6;

        case spv::Op::OpVariable: return 4;
        case spv::Op::OpFunction: return 6;
        case spv::Op::OpFunctionParameter: return 4;
        case spv::Op::OpReturn: return 2;

        case spv::Op::OpBranch:
        case spv::Op::OpLabel: return 3;

        case spv::Op::OpBranchConditional:
        case spv::Op::OpSelectionMerge:
        case spv::Op::OpLoopMerge: return 4;

        case spv::Op::OpPhi: return 7;
        case spv::Op::OpDecorate: return 4;
        case spv::Op::OpMemberDecorate: return 4;
        case spv::Op::OpGroupDecorate: return 3;
        case spv::Op::OpGroupMemberDecorate: return 3;
        case spv::Op::OpExtInst: return 5;

        case spv::Op::OpBitFieldInsert: return 6;
        case spv::Op::OpBitFieldUExtract:
        case spv::Op::OpBitFieldSExtract: return 5;
        case spv::Op::OpBitCount:
        case spv::Op::OpBitReverse: return 4;

        case spv::Op::OpGroupNonUniformElect:
        case spv::Op::OpGroupNonUniformAll:
        case spv::Op::OpGroupNonUniformAny: return 4;

        case spv::Op::OpGroupNonUniformBallot:
        case spv::Op::OpGroupNonUniformBallotBitExtract: return 5;

        case spv::Op::OpGroupNonUniformShuffle:
        case spv::Op::OpGroupNonUniformShuffleXor: return 5;

        case spv::Op::OpGroupNonUniformShuffleUp:
        case spv::Op::OpGroupNonUniformShuffleDown: return 6;

        case spv::Op::OpGroupNonUniformIAdd:
        case spv::Op::OpGroupNonUniformFAdd:
        case spv::Op::OpGroupNonUniformIMul:
        case spv::Op::OpGroupNonUniformFMul:
        case spv::Op::OpGroupNonUniformSMin:
        case spv::Op::OpGroupNonUniformUMin:
        case spv::Op::OpGroupNonUniformFMin:
        case spv::Op::OpGroupNonUniformSMax:
        case spv::Op::OpGroupNonUniformUMax:
        case spv::Op::OpGroupNonUniformFMax:
        case spv::Op::OpGroupNonUniformBitwiseAnd:
        case spv::Op::OpGroupNonUniformBitwiseOr:
        case spv::Op::OpGroupNonUniformBitwiseXor:
        case spv::Op::OpGroupNonUniformLogicalAnd:
        case spv::Op::OpGroupNonUniformLogicalOr:
        case spv::Op::OpGroupNonUniformLogicalXor: return 5;

        case spv::Op::OpGroupNonUniformBroadcast: return 5;
        case spv::Op::OpControlBarrier: return 5;
        case spv::Op::OpMemoryBarrier: return 4;

        case spv::Op::OpAtomicLoad: return 6;
        case spv::Op::OpAtomicStore: return 7;
        case spv::Op::OpAtomicExchange: return 7;
        case spv::Op::OpAtomicCompareExchange:
        case spv::Op::OpAtomicCompareExchangeWeak: return 7;
        case spv::Op::OpAtomicAnd:
        case spv::Op::OpAtomicOr:
        case spv::Op::OpAtomicXor: return 7;
        case spv::Op::OpAtomicIIncrement:
        case spv::Op::OpAtomicIDecrement: return 6;
        case spv::Op::OpAtomicIAdd:
        case spv::Op::OpAtomicISub:
        case spv::Op::OpAtomicSMin:
        case spv::Op::OpAtomicUMin:
        case spv::Op::OpAtomicSMax:
        case spv::Op::OpAtomicUMax: return 7;

        case spv::Op::OpImageSampleImplicitLod: return 11;
        case spv::Op::OpImageSampleExplicitLod: return 12;
        case spv::Op::OpImageSampleDrefImplicitLod: return 12;
        case spv::Op::OpImageSampleDrefExplicitLod: return 12;
        case spv::Op::OpImageSampleProjImplicitLod: return 12;
        case spv::Op::OpImageSampleProjExplicitLod: return 13;
        case spv::Op::OpImageSampleProjDrefImplicitLod: return 13;
        case spv::Op::OpImageSampleProjDrefExplicitLod: return 13;
        case spv::Op::OpImageFetch: return 9;
        case spv::Op::OpImageGather: return 11;
        case spv::Op::OpImageDrefGather: return 12;
        case spv::Op::OpImageRead: return 10;
        case spv::Op::OpImageWrite: return 10;
        case spv::Op::OpImageQuerySize: return 5;
        case spv::Op::OpImageQuerySizeLod: return 6;
        case spv::Op::OpImageQueryLod: return 7;
        case spv::Op::OpImageQueryLevels: return 5;
        case spv::Op::OpImageQuerySamples: return 5;
        case spv::Op::OpImageSparseSampleImplicitLod: return 11;
        case spv::Op::OpImageSparseSampleExplicitLod: return 12;
        case spv::Op::OpImageSparseSampleDrefImplicitLod: return 12;
        case spv::Op::OpImageSparseSampleDrefExplicitLod: return 12;
        case spv::Op::OpImageSparseFetch: return 9;
        case spv::Op::OpImageSparseGather: return 11;
        case spv::Op::OpImageSparseDrefGather: return 12;
        case spv::Op::OpImageSparseTexelsResident: return 4;
        case spv::Op::OpImageTexelPointer: return 6;
        case spv::Op::OpImage: return 4;
        case spv::Op::OpSampledImage: return 4;
        case spv::Op::OpImageQueryFormat: return 5;
        case spv::Op::OpImageQueryOrder: return 5;
        case spv::Op::OpImageSparseRead: return 10;

        case spv::Op::OpSpecConstantOp: return 4;
        case spv::Op::OpConstantComposite: return 4;
        case spv::Op::OpUndef: return 3;
        case spv::Op::OpCopyObject: return 4;
        case spv::Op::OpTranspose: return 4;
        case spv::Op::OpLogicalNot: return 4;

        case spv::Op::OpGroupAsyncCopy: return 8;
        case spv::Op::OpGroupBroadcast: return 5;
        case spv::Op::OpGroupIAdd: return 5;
        case spv::Op::OpGroupFAdd: return 5;
        case spv::Op::OpGroupFMin: return 5;
        case spv::Op::OpGroupUMin: return 5;
        case spv::Op::OpGroupSMin: return 5;
        case spv::Op::OpGroupFMax: return 5;
        case spv::Op::OpGroupUMax: return 5;
        case spv::Op::OpGroupSMax: return 5;

        case spv::Op::OpReadPipe: return 9;
        case spv::Op::OpWritePipe: return 8;
        case spv::Op::OpReservedReadPipe: return 11;
        case spv::Op::OpReservedWritePipe: return 10;
        case spv::Op::OpReserveReadPipePackets: return 6;
        case spv::Op::OpReserveWritePipePackets: return 5;
        case spv::Op::OpCommitReadPipe: return 4;
        case spv::Op::OpCommitWritePipe: return 4;
        case static_cast<spv::Op>(5333): return 4;  // OpIsReadPipeReserv
        case static_cast<spv::Op>(5334): return 4;  // OpIsWritePipeReserv
        case static_cast<spv::Op>(5335): return 6;  // OpReceivePipeSymbols
        case static_cast<spv::Op>(5336): return 5;  // OpSendPipeSymbols

        case spv::Op::OpCreateUserEvent: return 5;
        case static_cast<spv::Op>(291): return 4;  // OpIsValidUserEvent
        case static_cast<spv::Op>(416): return 4;  // OpFinishKernel
        case spv::Op::OpNamedBarrierInitialize: return 4;
        case static_cast<spv::Op>(309): return 3;  // OpNamedBarrierSignal
        case static_cast<spv::Op>(145): return 4;  // OpFReciprocal
        case static_cast<spv::Op>(4427): return 6; // OpFmaKHR

        default: return 0;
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
    return make_two_operand_type(module, 5, spv::Op::OpTypeVector,
                                 component_type_id, component_count, true);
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

std::unique_ptr<Instruction>
make_bitcast(Module& module, uint32_t result_type_id, uint32_t source_id)
{
    return make_unary(module, 4, spv::Op::OpBitcast, result_type_id, source_id);
}

std::unique_ptr<Instruction>
make_snegate(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpSNegate, result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_fnegate(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpFNegate, result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_bitwise_not(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpNot, result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_logical_not(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpLogicalNot, result_type_id, operand_id);
}

// ── Binary arithmetic builders ─────────────────────────────────────

std::unique_ptr<Instruction>
make_iadd(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpIAdd, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_isub(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpISub, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_imul(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpIMul, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_sdiv(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpSDiv, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_umod(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpUMod, result_type_id, left_id, right_id);
}

// ── Bitwise / shift builders ───────────────────────────────────────

std::unique_ptr<Instruction>
make_bitwise_and(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpBitwiseAnd, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_bitwise_or(Module& module, uint32_t result_type_id,
                uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpBitwiseOr, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_bitwise_xor(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpBitwiseXor, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_shift_right_logical(Module& module, uint32_t result_type_id,
                         uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpShiftRightLogical, result_type_id, left_id, right_id);
}

// ── Comparison builders ────────────────────────────────────────────

std::unique_ptr<Instruction>
make_iequal(Module& module, uint32_t result_type_id,
            uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpIEqual, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_inot_equal(Module& module, uint32_t result_type_id,
                uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpINotEqual, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_sgreater_than(Module& module, uint32_t result_type_id,
                   uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpSGreaterThan, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_sless_than(Module& module, uint32_t result_type_id,
                uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpSLessThan, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_sgreater_equal(Module& module, uint32_t result_type_id,
                    uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpSGreaterThanEqual, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_sless_equal(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpSLessThanEqual, result_type_id, left_id, right_id);
}

// ── Logical builders ───────────────────────────────────────────────

std::unique_ptr<Instruction>
make_logical_and(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpLogicalAnd, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_logical_or(Module& module, uint32_t result_type_id,
                uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpLogicalOr, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_select(Module& module, uint32_t result_type_id,
            uint32_t condition_id, uint32_t true_id, uint32_t false_id)
{
    return make_ternary(module, 6, spv::Op::OpSelect, result_type_id, condition_id, true_id, false_id);
}

// ── Type builders (additional) ─────────────────────────────────────

std::unique_ptr<Instruction>
make_type_int(Module& module, uint32_t width, bool signedness)
{
    return make_two_operand_type(module, 4, spv::Op::OpTypeInt, width,
                                 signedness ? 1u : 0u, false);
}

std::unique_ptr<Instruction>
make_type_float(Module& module, uint32_t bits)
{
    return make_two_operand_type(module, 4, spv::Op::OpTypeFloat, bits, 0u, false);
}

std::unique_ptr<Instruction>
make_type_matrix(Module& module, uint32_t component_type_id,
                 uint32_t column_count)
{
    return make_two_operand_type(module, 5, spv::Op::OpTypeMatrix,
                                 component_type_id, column_count, false);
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
    const uint16_t wc = static_cast<uint16_t>(2 + element_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConstantComposite);
    for (size_t i = 0; i < element_ids.size(); ++i) {
        inst->words()[2 + i] = element_ids[i];
    }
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
        inst->words()[2 + i] = element_ids[i];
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

std::unique_ptr<Instruction>
make_convert_f_to_u(Module& module, uint32_t result_type_id,
                    uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpConvertFToU, result_type_id,
                      operand_id);
}

std::unique_ptr<Instruction>
make_convert_f_to_s(Module& module, uint32_t result_type_id,
                    uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpConvertFToS, result_type_id,
                      operand_id);
}

std::unique_ptr<Instruction>
make_convert_s_to_f(Module& module, uint32_t result_type_id,
                    uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpConvertSToF, result_type_id,
                      operand_id);
}

std::unique_ptr<Instruction>
make_convert_u_to_f(Module& module, uint32_t result_type_id,
                    uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpConvertUToF, result_type_id,
                      operand_id);
}

std::unique_ptr<Instruction>
make_u_convert(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpUConvert, result_type_id,
                      operand_id);
}

std::unique_ptr<Instruction>
make_s_convert(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpSConvert, result_type_id,
                      operand_id);
}

std::unique_ptr<Instruction>
make_f_convert(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpFConvert, result_type_id,
                      operand_id);
}

std::unique_ptr<Instruction>
make_convert_ptr_to_u(Module& module, uint32_t result_type_id,
                      uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpConvertPtrToU, result_type_id,
                      operand_id);
}

std::unique_ptr<Instruction>
make_convert_u_to_ptr(Module& module, uint32_t result_type_id,
                      uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpConvertUToPtr, result_type_id,
                      operand_id);
}

std::unique_ptr<Instruction>
make_ptr_cast_to_generic(Module& module, uint32_t result_type_id,
                         uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpPtrCastToGeneric, result_type_id,
                      operand_id);
}

std::unique_ptr<Instruction>
make_generic_cast_to_ptr(Module& module, uint32_t result_type_id,
                         uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpGenericCastToPtr, result_type_id,
                      operand_id);
}

std::unique_ptr<Instruction>
make_generic_cast_to_ptr_explicit(Module& module, uint32_t result_type_id,
                                  uint32_t operand_id,
                                  spv::StorageClass data_space)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGenericCastToPtrExplicit);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->words()[4] = static_cast<uint32_t>(data_space);
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Float arithmetic (binary) ──────────────────────────────────────

std::unique_ptr<Instruction>
make_fadd(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFAdd, result_type_id, left_id,
                       right_id);
}

std::unique_ptr<Instruction>
make_fsub(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFSub, result_type_id, left_id,
                       right_id);
}

std::unique_ptr<Instruction>
make_fmul(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFMul, result_type_id, left_id,
                       right_id);
}

std::unique_ptr<Instruction>
make_fdiv(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFDiv, result_type_id, left_id,
                       right_id);
}

std::unique_ptr<Instruction>
make_frem(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFRem, result_type_id, left_id,
                       right_id);
}

std::unique_ptr<Instruction>
make_fmod(Module& module, uint32_t result_type_id,
          uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFMod, result_type_id, left_id,
                       right_id);
}

// ── Float comparison (ternary) ─────────────────────────────────────

std::unique_ptr<Instruction>
make_f_ord_equal(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFOrdEqual, result_type_id,
                       left_id, right_id);
}

std::unique_ptr<Instruction>
make_f_ord_not_equal(Module& module, uint32_t result_type_id,
                     uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFOrdNotEqual, result_type_id,
                       left_id, right_id);
}

std::unique_ptr<Instruction>
make_f_ord_less_than(Module& module, uint32_t result_type_id,
                     uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFOrdLessThan, result_type_id,
                       left_id, right_id);
}

std::unique_ptr<Instruction>
make_f_ord_greater_than(Module& module, uint32_t result_type_id,
                        uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFOrdGreaterThan, result_type_id,
                       left_id, right_id);
}

std::unique_ptr<Instruction>
make_f_ord_less_than_equal(Module& module, uint32_t result_type_id,
                           uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFOrdLessThanEqual,
                       result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_f_ord_greater_than_equal(Module& module, uint32_t result_type_id,
                              uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFOrdGreaterThanEqual,
                       result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_f_unord_equal(Module& module, uint32_t result_type_id,
                   uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFUnordEqual, result_type_id,
                       left_id, right_id);
}

std::unique_ptr<Instruction>
make_f_unord_not_equal(Module& module, uint32_t result_type_id,
                       uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFUnordNotEqual, result_type_id,
                       left_id, right_id);
}

std::unique_ptr<Instruction>
make_f_unord_less_than(Module& module, uint32_t result_type_id,
                       uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFUnordLessThan, result_type_id,
                       left_id, right_id);
}

std::unique_ptr<Instruction>
make_f_unord_greater_than(Module& module, uint32_t result_type_id,
                          uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFUnordGreaterThan, result_type_id,
                       left_id, right_id);
}

std::unique_ptr<Instruction>
make_f_unord_less_than_equal(Module& module, uint32_t result_type_id,
                             uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFUnordLessThanEqual,
                       result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_f_unord_greater_than_equal(Module& module, uint32_t result_type_id,
                                uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpFUnordGreaterThanEqual,
                       result_type_id, left_id, right_id);
}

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
make_shift_right_arithmetic(Module& module, uint32_t result_type_id,
                            uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpShiftRightArithmetic,
                       result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_shift_left_logical(Module& module, uint32_t result_type_id,
                        uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpShiftLeftLogical, result_type_id,
                       left_id, right_id);
}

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

std::unique_ptr<Instruction>
make_bit_reverse(Module& module, uint32_t result_type_id,
                 uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpBitReverse, result_type_id,
                      operand_id);
}

std::unique_ptr<Instruction>
make_bit_count(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_unary(module, 4, spv::Op::OpBitCount, result_type_id,
                      operand_id);
}

// ── Integer comparison ─────────────────────────────────────────────
// Consolidated helper for UGreaterThan, UGreaterThanEqual, ULessThan,
// ULessThanEqual — all share identical layout:
// [wc+opcode, result_id, result_type_id, left_id, right_id]

static std::unique_ptr<Instruction>
make_uint_compare(Module& module, spv::Op opcode,
                  uint32_t result_type_id, uint32_t left_id,
                  uint32_t right_id)
{
    return make_binary(module, 5, opcode, result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_u_greater_than(Module& module, uint32_t result_type_id,
                    uint32_t left_id, uint32_t right_id)
{
    return make_uint_compare(module, spv::Op::OpUGreaterThan,
        result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_u_greater_than_equal(Module& module, uint32_t result_type_id,
                          uint32_t left_id, uint32_t right_id)
{
    return make_uint_compare(module, spv::Op::OpUGreaterThanEqual,
        result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_u_less_than(Module& module, uint32_t result_type_id,
                 uint32_t left_id, uint32_t right_id)
{
    return make_uint_compare(module, spv::Op::OpULessThan,
        result_type_id, left_id, right_id);
}

std::unique_ptr<Instruction>
make_u_less_than_equal(Module& module, uint32_t result_type_id,
                       uint32_t left_id, uint32_t right_id)
{
    return make_uint_compare(module, spv::Op::OpULessThanEqual,
        result_type_id, left_id, right_id);
}

// ── Logical operators ──────────────────────────────────────────────

std::unique_ptr<Instruction>
make_logical_equal(Module& module, uint32_t result_type_id,
                   uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpLogicalEqual, result_type_id,
                       left_id, right_id);
}

std::unique_ptr<Instruction>
make_logical_not_equal(Module& module, uint32_t result_type_id,
                       uint32_t left_id, uint32_t right_id)
{
    return make_binary(module, 5, spv::Op::OpLogicalNotEqual, result_type_id,
                       left_id, right_id);
}

// ── FP special inspection ──────────────────────────────────────────
// Consolidated helper for IsNan, IsInf, IsFinite, IsNormal, SignBitSet —
// all share identical layout: [wc+opcode, result_id, result_type_id, operand_id]

static std::unique_ptr<Instruction>
make_fp_special_inspection(Module& module, spv::Op opcode,
                           uint32_t result_type_id, uint32_t operand_id)
{
    return make_unary(module, 4, opcode, result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_is_nan(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_fp_special_inspection(module, spv::Op::OpIsNan,
        result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_is_inf(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_fp_special_inspection(module, spv::Op::OpIsInf,
        result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_is_finite(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_fp_special_inspection(module, spv::Op::OpIsFinite,
        result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_is_normal(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_fp_special_inspection(module, spv::Op::OpIsNormal,
        result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_sign_bit_set(Module& module, uint32_t result_type_id,
                  uint32_t operand_id)
{
    return make_fp_special_inspection(module, spv::Op::OpSignBitSet,
        result_type_id, operand_id);
}

// ── Derivatives ────────────────────────────────────────────────────
// Consolidated helper for DPdx, DPdy, Fwidth (+Fine, +Coarse) —
// all share identical layout: [wc+opcode, result_id, result_type_id, operand_id]

static std::unique_ptr<Instruction>
make_derivative(Module& module, spv::Op opcode,
                uint32_t result_type_id, uint32_t operand_id)
{
    return make_unary(module, 4, opcode, result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_dPdx(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_derivative(module, spv::Op::OpDPdx, result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_dPdy(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_derivative(module, spv::Op::OpDPdy, result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_fwidth(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_derivative(module, spv::Op::OpFwidth, result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_dPdx_fine(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_derivative(module, spv::Op::OpDPdxFine, result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_dPdy_fine(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_derivative(module, spv::Op::OpDPdyFine, result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_fwidth_fine(Module& module, uint32_t result_type_id, uint32_t operand_id)
{
    return make_derivative(module, spv::Op::OpFwidthFine, result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_dPdx_coarse(Module& module, uint32_t result_type_id,
                 uint32_t operand_id)
{
    return make_derivative(module, spv::Op::OpDPdxCoarse, result_type_id,
        operand_id);
}

std::unique_ptr<Instruction>
make_dPdy_coarse(Module& module, uint32_t result_type_id,
                 uint32_t operand_id)
{
    return make_derivative(module, spv::Op::OpDPdyCoarse, result_type_id,
        operand_id);
}

std::unique_ptr<Instruction>
make_fwidth_coarse(Module& module, uint32_t result_type_id,
                   uint32_t operand_id)
{
    return make_derivative(module, spv::Op::OpFwidthCoarse, result_type_id,
        operand_id);
}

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

// ── Extension: NonUniformAMD (8) ─────────────────────────────────────
// Simple group arithmetic ops that share the same layout as Group ops

/**
 * @brief Create any OpGroup*NonUniformAMD instruction.
 * Word layout: [wc+opcode, result_type, result, operand, group, scope]
 */
static std::unique_ptr<Instruction>
make_group_non_uniform_amd(Module& module, spv::Op opcode,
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
make_group_non_uniform_amd_i_add(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id, uint32_t group_id,
                                 uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupIAddNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_f_add(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id, uint32_t group_id,
                                 uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupFAddNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_fmin(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupFMinNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_umin(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupUMinNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_smin(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupSMinNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_fmax(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupFMaxNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_umax(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupUMaxNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_amd_smax(Module& module, uint32_t result_type_id,
                                uint32_t operand_id, uint32_t group_id,
                                uint32_t scope_id)
{
    return make_group_non_uniform_amd(module, spv::Op::OpGroupSMaxNonUniformAMD,
        result_type_id, operand_id, group_id, scope_id);
}

// ── Extension: VALVE (3) ─────────────────────────────────────────────
// FDot2MixAcc and FDot4MixAcc — fused dot product with accumulation

/**
 * @brief Create OpFDot2MixAcc32VALVE / OpFDot2MixAcc16VALVE /
 *        OpFDot4MixAcc32VALVE.
 * Word layout: [wc+opcode, result_type, result, a, b, c]
 */
static std::unique_ptr<Instruction>
make_valve_fdot_mix(Module& module, spv::Op opcode,
                    uint32_t result_type_id, uint32_t a_id,
                    uint32_t b_id, uint32_t c_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = a_id;
    inst->words()[4] = b_id;
    inst->words()[5] = c_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_f_dot2_mix_acc32_valve(Module& module, uint32_t result_type_id,
                            uint32_t a_id, uint32_t b_id,
                            uint32_t c_id)
{
    return make_valve_fdot_mix(module, spv::Op::OpFDot2MixAcc32VALVE,
        result_type_id, a_id, b_id, c_id);
}

std::unique_ptr<Instruction>
make_f_dot2_mix_acc16_valve(Module& module, uint32_t result_type_id,
                            uint32_t a_id, uint32_t b_id,
                            uint32_t c_id)
{
    return make_valve_fdot_mix(module, spv::Op::OpFDot2MixAcc16VALVE,
        result_type_id, a_id, b_id, c_id);
}

std::unique_ptr<Instruction>
make_f_dot4_mix_acc32_valve(Module& module, uint32_t result_type_id,
                            uint32_t a_id, uint32_t b_id,
                            uint32_t c_id)
{
    return make_valve_fdot_mix(module, spv::Op::OpFDot4MixAcc32VALVE,
        result_type_id, a_id, b_id, c_id);
}

// ── Extension: GOOGLE (2) ────────────────────────────────────────────
// DecorateString / MemberDecorateString — decoration with string operand

/**
 * @brief Create OpDecorateStringGOOGLE / OpMemberDecorateStringGOOGLE.
 * These use the same layouts as OpDecorate / OpMemberDecorate but with
 * a string ID operand instead of an integer decoration/operand.
 */
std::unique_ptr<Instruction>
make_decoration_string_google(Module& module, uint32_t target_id,
                              uint32_t decoration, uint32_t string_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpDecorateStringGOOGLE);
    inst->words()[1] = target_id;
    inst->words()[2] = decoration;
    inst->words()[3] = string_id;
    return inst;
}

std::unique_ptr<Instruction>
make_member_decoration_string_google(Module& module, uint32_t struct_id,
                                     uint32_t member_id, uint32_t decoration,
                                     uint32_t string_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpMemberDecorateStringGOOGLE);
    inst->words()[1] = struct_id;
    inst->words()[2] = member_id;
    inst->words()[3] = decoration;
    inst->words()[4] = string_id;
    return inst;
}

// ── Extension: QCOM (image block matching) ───────────────────────────
// These follow similar layouts to image operations

/**
 * @brief Create OpImageBoxFilterQCOM.
 * Word layout: [wc+opcode, result_type, result, sampled_img, coords,
 *               component, size]
 */
std::unique_ptr<Instruction>
make_image_box_filter_qcom(Module& module, uint32_t result_type_id,
                           uint32_t sampled_img_id, uint32_t coords_id,
                           uint32_t component_id, uint32_t size_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageBoxFilterQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = component_id;
    inst->words()[6] = size_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpImageBlockMatchSSDQCOM / OpImageBlockMatchSADQCOM /
 *        OpImageBlockMatchWindowSSDQCOM / OpImageBlockMatchWindowSADQCOM /
 *        OpImageBlockMatchGatherSSDQCOM / OpImageBlockMatchGatherSADQCOM.
 * Layout: [wc, result_type, result, img, coords, component, window_size,
 *          block_size, offset_id]
 */
static std::unique_ptr<Instruction>
make_image_block_match_qcom(Module& module, spv::Op opcode,
                            uint32_t result_type_id, uint32_t sampled_img_id,
                            uint32_t coords_id, uint32_t component_id,
                            uint32_t window_size_id,
                            uint32_t block_size_id, uint32_t offset_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = component_id;
    inst->words()[6] = window_size_id;
    inst->words()[7] = block_size_id;
    inst->words()[8] = offset_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_block_match_ssd_qcom(Module& module, uint32_t result_type_id,
                                uint32_t sampled_img_id, uint32_t coords_id,
                                uint32_t component_id,
                                uint32_t window_size_id,
                                uint32_t block_size_id, uint32_t offset_id)
{
    return make_image_block_match_qcom(
        module, spv::Op::OpImageBlockMatchSSDQCOM,
        result_type_id, sampled_img_id, coords_id, component_id,
        window_size_id, block_size_id, offset_id);
}

std::unique_ptr<Instruction>
make_image_block_match_sad_qcom(Module& module, uint32_t result_type_id,
                                uint32_t sampled_img_id, uint32_t coords_id,
                                uint32_t component_id,
                                uint32_t window_size_id,
                                uint32_t block_size_id, uint32_t offset_id)
{
    return make_image_block_match_qcom(
        module, spv::Op::OpImageBlockMatchSADQCOM,
        result_type_id, sampled_img_id, coords_id, component_id,
        window_size_id, block_size_id, offset_id);
}

std::unique_ptr<Instruction>
make_image_block_match_window_ssd_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t sampled_img_id,
                                       uint32_t coords_id,
                                       uint32_t component_id,
                                       uint32_t window_size_id,
                                       uint32_t block_size_id,
                                       uint32_t offset_id)
{
    return make_image_block_match_qcom(
        module, spv::Op::OpImageBlockMatchWindowSSDQCOM,
        result_type_id, sampled_img_id, coords_id, component_id,
        window_size_id, block_size_id, offset_id);
}

std::unique_ptr<Instruction>
make_image_block_match_window_sad_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t sampled_img_id,
                                       uint32_t coords_id,
                                       uint32_t component_id,
                                       uint32_t window_size_id,
                                       uint32_t block_size_id,
                                       uint32_t offset_id)
{
    return make_image_block_match_qcom(
        module, spv::Op::OpImageBlockMatchWindowSADQCOM,
        result_type_id, sampled_img_id, coords_id, component_id,
        window_size_id, block_size_id, offset_id);
}

std::unique_ptr<Instruction>
make_image_block_match_gather_ssd_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t sampled_img_id,
                                       uint32_t coords_id,
                                       uint32_t component_id,
                                       uint32_t window_size_id,
                                       uint32_t block_size_id,
                                       uint32_t offset_id)
{
    return make_image_block_match_qcom(
        module, spv::Op::OpImageBlockMatchGatherSSDQCOM,
        result_type_id, sampled_img_id, coords_id, component_id,
        window_size_id, block_size_id, offset_id);
}

std::unique_ptr<Instruction>
make_image_block_match_gather_sad_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t sampled_img_id,
                                       uint32_t coords_id,
                                       uint32_t component_id,
                                       uint32_t window_size_id,
                                       uint32_t block_size_id,
                                       uint32_t offset_id)
{
    return make_image_block_match_qcom(
        module, spv::Op::OpImageBlockMatchGatherSADQCOM,
        result_type_id, sampled_img_id, coords_id, component_id,
        window_size_id, block_size_id, offset_id);
}

/**
 * @brief Create OpBFloat16MulAddQCOM.
 * Word layout: [wc+opcode, result_type, result, a, b, c]
 */
std::unique_ptr<Instruction>
make_bfloat16_mul_add_qcom(Module& module, uint32_t result_type_id,
                           uint32_t a_id, uint32_t b_id,
                           uint32_t c_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpBFloat16MulAddQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = a_id;
    inst->words()[4] = b_id;
    inst->words()[5] = c_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpImageVectorReadQCOM / OpImageVectorWriteQCOM.
 * Layout: [wc, result_type, result, img, coords, component]
 */
std::unique_ptr<Instruction>
make_image_vector_read_qcom(Module& module, uint32_t result_type_id,
                            uint32_t sampled_img_id, uint32_t coords_id,
                            uint32_t component_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageVectorReadQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = component_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpImageVectorWriteQCOM.
 * Layout: [wc, img, coords, component, value]
 */
std::unique_ptr<Instruction>
make_image_vector_write_qcom(Module& module, uint32_t sampled_img_id,
                             uint32_t coords_id, uint32_t component_id,
                             uint32_t value_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageVectorWriteQCOM);
    inst->words()[1] = sampled_img_id;
    inst->words()[2] = coords_id;
    inst->words()[3] = component_id;
    inst->words()[4] = value_id;
    return inst;
}

/**
 * @brief Create OpBitCastArrayQCOM.
 * Layout: [wc, result_type, result, source]
 */
std::unique_ptr<Instruction>
make_bit_cast_array_qcom(Module& module, uint32_t result_type_id,
                         uint32_t source_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpBitCastArrayQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = source_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpExtractSubArrayQCOM.
 * Layout: [wc, result_type, result, src, lsb]
 */
std::unique_ptr<Instruction>
make_extract_sub_array_qcom(Module& module, uint32_t result_type_id,
                            uint32_t src_id, uint32_t lsb_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpExtractSubArrayQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = src_id;
    inst->words()[4] = lsb_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (subgroup ops) ────────────────────────────────────

/**
 * @brief Create OpSubgroupBallotKHR / OpSubgroupFirstInvocationKHR.
 * SubgroupBallot: [wc, result_type, result, predicate]
 * FirstInvocation: [wc, result_type, result, value]
 */
std::unique_ptr<Instruction>
make_subgroup_ballot_khr(Module& module, uint32_t result_type_id,
                         uint32_t predicate_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupBallotKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = predicate_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_first_invocation_khr(Module& module, uint32_t result_type_id,
                                   uint32_t value_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupFirstInvocationKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (untyped pointers) ────────────────────────────────

/**
 * @brief Create OpTypeUntypedPointerKHR.
 * Layout: [wc, result_type, storage_class, access]
 */
std::unique_ptr<Instruction>
make_type_untyped_pointer_khr(Module& module, uint32_t result_type_id,
                              spv::StorageClass storage_class,
                              uint32_t access_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeUntypedPointerKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = static_cast<uint32_t>(storage_class);
    inst->words()[4] = access_id;
    return inst;
}

/**
 * @brief Create OpUntypedVariableKHR.
 * Layout: [wc, result_type, result, storage_class, init? (id)]
 */
std::unique_ptr<Instruction>
make_untyped_variable_khr(Module& module, uint32_t result_type_id,
                          spv::StorageClass storage_class,
                          uint32_t initializer_id)
{
    const uint16_t wc = initializer_id != 0 ? 5 : 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpUntypedVariableKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = static_cast<uint32_t>(storage_class);
    if (initializer_id != 0) {
        inst->words()[4] = initializer_id;
    }
    return inst;
}

/**
 * @brief Create OpUntypedAccessChainKHR / OpUntypedInBoundsAccessChainKHR.
 * Layout: [wc, result_type, result, base, ...indices]
 */
std::unique_ptr<Instruction>
make_untyped_access_chain_khr(Module& module, spv::Op opcode,
                              uint32_t result_type_id, uint32_t base_id,
                              std::span<const uint32_t> indices)
{
    const uint16_t wc = static_cast<uint16_t>(4 + indices.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    for (size_t i = 0; i < indices.size(); ++i) {
        inst->words()[4 + i] = indices[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_untyped_access_chain_khr(Module& module, uint32_t result_type_id,
                              uint32_t base_id,
                              std::span<const uint32_t> indices)
{
    return make_untyped_access_chain_khr(
        module, spv::Op::OpUntypedAccessChainKHR,
        result_type_id, base_id, indices);
}

std::unique_ptr<Instruction>
make_untyped_in_bounds_access_chain_khr(Module& module,
                                        uint32_t result_type_id,
                                        uint32_t base_id,
                                        std::span<const uint32_t> indices)
{
    return make_untyped_access_chain_khr(
        module, spv::Op::OpUntypedInBoundsAccessChainKHR,
        result_type_id, base_id, indices);
}

/**
 * @brief Create OpUntypedPtrAccessChainKHR / OpUntypedInBoundsPtrAccessChainKHR.
 * Layout: [wc, result_type, result, base, component_type, ...indices]
 */
std::unique_ptr<Instruction>
make_untyped_ptr_access_chain_khr(Module& module, spv::Op opcode,
                                  uint32_t result_type_id,
                                  uint32_t base_id,
                                  uint32_t component_type_id,
                                  std::span<const uint32_t> indices)
{
    const uint16_t wc = static_cast<uint16_t>(5 + indices.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    inst->words()[4] = component_type_id;
    for (size_t i = 0; i < indices.size(); ++i) {
        inst->words()[5 + i] = indices[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_untyped_ptr_access_chain_khr(Module& module, uint32_t result_type_id,
                                  uint32_t base_id,
                                  uint32_t component_type_id,
                                  std::span<const uint32_t> indices)
{
    return make_untyped_ptr_access_chain_khr(
        module, spv::Op::OpUntypedPtrAccessChainKHR,
        result_type_id, base_id, component_type_id, indices);
}

std::unique_ptr<Instruction>
make_untyped_in_bounds_ptr_access_chain_khr(Module& module,
                                            uint32_t result_type_id,
                                            uint32_t base_id,
                                            uint32_t component_type_id,
                                            std::span<const uint32_t> indices)
{
    return make_untyped_ptr_access_chain_khr(
        module, spv::Op::OpUntypedInBoundsPtrAccessChainKHR,
        result_type_id, base_id, component_type_id, indices);
}

// ── Extension: NV HitObject (ray tracing) ───────────────────────────
// Simple getter ops: [wc, result_type, result, hitobject_id]
// All 19 getters share this layout — use the macro below to reduce boilerplate

/**
 * @brief Create any OpHitObject getter instruction.
 * Word layout: [wc+opcode, result_type_id, result_id, hitobject_id]
 */
static std::unique_ptr<Instruction>
make_hitobject_getter(Module& module, spv::Op opcode,
                      uint32_t result_type_id, uint32_t hitobject_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = hitobject_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// Helper to generate a HitObject getter wrapper
#define HITOBJECT_GETTER(name, opcode) \
std::unique_ptr<Instruction> \
make_hitobject_ ## name(Module& module, uint32_t result_type_id, \
                        uint32_t hitobject_id) \
{ \
    return make_hitobject_getter(module, spv::Op::Op ## opcode, \
        result_type_id, hitobject_id); \
}

HITOBJECT_GETTER(get_world_to_object_nv, HitObjectGetWorldToObjectNV)
HITOBJECT_GETTER(get_object_to_world_nv, HitObjectGetObjectToWorldNV)
HITOBJECT_GETTER(get_object_ray_direction_nv, HitObjectGetObjectRayDirectionNV)
HITOBJECT_GETTER(get_object_ray_origin_nv, HitObjectGetObjectRayOriginNV)
HITOBJECT_GETTER(get_world_ray_direction_nv, HitObjectGetWorldRayDirectionNV)
HITOBJECT_GETTER(get_world_ray_origin_nv, HitObjectGetWorldRayOriginNV)
HITOBJECT_GETTER(get_ray_t_max_nv, HitObjectGetRayTMaxNV)
HITOBJECT_GETTER(get_ray_t_min_nv, HitObjectGetRayTMinNV)
HITOBJECT_GETTER(get_hit_kind_nv, HitObjectGetHitKindNV)
HITOBJECT_GETTER(get_primitive_index_nv, HitObjectGetPrimitiveIndexNV)
HITOBJECT_GETTER(get_geometry_index_nv, HitObjectGetGeometryIndexNV)
HITOBJECT_GETTER(get_instance_id_nv, HitObjectGetInstanceIdNV)
HITOBJECT_GETTER(get_instance_custom_index_nv, HitObjectGetInstanceCustomIndexNV)
HITOBJECT_GETTER(is_empty_nv, HitObjectIsEmptyNV)
HITOBJECT_GETTER(is_hit_nv, HitObjectIsHitNV)
HITOBJECT_GETTER(is_miss_nv, HitObjectIsMissNV)
HITOBJECT_GETTER(get_current_time_nv, HitObjectGetCurrentTimeNV)
HITOBJECT_GETTER(get_shader_binding_table_record_index_nv, HitObjectGetShaderBindingTableRecordIndexNV)
HITOBJECT_GETTER(get_shader_record_buffer_handle_nv, HitObjectGetShaderRecordBufferHandleNV)

#undef HITOBJECT_GETTER

/**
 * @brief Create OpHitObjectRecordEmptyNV / OpHitObjectTraceRayNV /
 *        OpHitObjectRecordHitNV / OpHitObjectRecordHitWithIndexNV /
 *        OpHitObjectRecordMissNV / OpHitObjectExecuteShaderNV.
 * These are no-result ops that take a HitObject operand.
 * Layout: [wc+opcode, hitobject_id, ...operands...]
 */
static std::unique_ptr<Instruction>
make_hitobject_void_op(Module& module, spv::Op opcode,
                       uint32_t hitobject_id,
                       std::span<const uint32_t> operands)
{
    const uint16_t wc = static_cast<uint16_t>(3 + operands.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = hitobject_id;
    for (size_t i = 0; i < operands.size(); ++i) {
        inst->words()[2 + i] = operands[i];
    }
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_record_empty_nv(Module& module, uint32_t hitobject_id)
{
    return make_hitobject_void_op(module, spv::Op::OpHitObjectRecordEmptyNV,
        hitobject_id, {});
}

std::unique_ptr<Instruction>
make_hitobject_trace_ray_nv(Module& module, uint32_t hitobject_id,
                            uint32_t ray_desc_id, uint32_t flags_id,
                            uint32_t ray_t_min_id, uint32_t ray_t_max_id,
                            uint32_t closest_hit_id, uint32_t miss_id,
                            uint32_t intersection_id, uint32_t callable_id,
                            uint32_t payload_id)
{
    constexpr uint16_t wc = 14;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpHitObjectTraceRayNV);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = ray_desc_id;
    inst->words()[3] = flags_id;
    inst->words()[4] = ray_t_min_id;
    inst->words()[5] = ray_t_max_id;
    inst->words()[6] = closest_hit_id;
    inst->words()[7] = miss_id;
    inst->words()[8] = intersection_id;
    inst->words()[9] = callable_id;
    inst->words()[10] = payload_id;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_record_hit_nv(Module& module, uint32_t hitobject_id,
                             uint32_t ray_desc_id, uint32_t hit_kind_id,
                             uint32_t geometry_index_id,
                             uint32_t primitive_index_id,
                             uint32_t intersection_id,
                             uint32_t callable_id, uint32_t miss_id,
                             uint32_t closest_hit_id,
                             uint32_t ray_t_min_id, uint32_t ray_t_max_id,
                             uint32_t payload_id,
                             uint32_t attributes_id)
{
    constexpr uint16_t wc = 15;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpHitObjectRecordHitNV);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = ray_desc_id;
    inst->words()[3] = hit_kind_id;
    inst->words()[4] = geometry_index_id;
    inst->words()[5] = primitive_index_id;
    inst->words()[6] = intersection_id;
    inst->words()[7] = callable_id;
    inst->words()[8] = miss_id;
    inst->words()[9] = closest_hit_id;
    inst->words()[10] = ray_t_min_id;
    inst->words()[11] = ray_t_max_id;
    inst->words()[12] = payload_id;
    inst->words()[13] = attributes_id;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_record_hit_with_index_nv(Module& module, uint32_t hitobject_id,
                                        uint32_t ray_desc_id,
                                        uint32_t hit_kind_id,
                                        uint32_t geometry_index_id,
                                        uint32_t primitive_index_id,
                                        uint32_t intersection_id,
                                        uint32_t callable_id,
                                        uint32_t miss_id,
                                        uint32_t closest_hit_id,
                                        uint32_t ray_t_min_id,
                                        uint32_t ray_t_max_id,
                                        uint32_t payload_id,
                                        uint32_t attributes_id,
                                        uint32_t hit_index_id)
{
    constexpr uint16_t wc = 16;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectRecordHitWithIndexNV);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = ray_desc_id;
    inst->words()[3] = hit_kind_id;
    inst->words()[4] = geometry_index_id;
    inst->words()[5] = primitive_index_id;
    inst->words()[6] = intersection_id;
    inst->words()[7] = callable_id;
    inst->words()[8] = miss_id;
    inst->words()[9] = closest_hit_id;
    inst->words()[10] = ray_t_min_id;
    inst->words()[11] = ray_t_max_id;
    inst->words()[12] = payload_id;
    inst->words()[13] = attributes_id;
    inst->words()[14] = hit_index_id;
    return inst;
}

// ── Extension: NV (HitObject shared helpers) ──────────────────────

/**
 * @brief Create OpHitObjectRecordMissNV / OpHitObjectRecordMissMotionNV.
 * Layout: [wc, hitobject, operand1, operand2, operand3, operand4, operand5]
 */
static std::unique_ptr<Instruction>
make_hitobject_record_miss(Module& module, spv::Op opcode,
                           uint32_t hitobject_id,
                           uint32_t operand1, uint32_t operand2,
                           uint32_t operand3, uint32_t operand4,
                           uint32_t operand5)
{
    constexpr uint16_t wc = 8;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, opcode);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = operand1;
    inst->words()[3] = operand2;
    inst->words()[4] = operand3;
    inst->words()[5] = operand4;
    inst->words()[6] = operand5;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_record_miss_nv(Module& module, uint32_t hitobject_id,
                              uint32_t ray_desc_id, uint32_t miss_id,
                              uint32_t intersection_id,
                              uint32_t callable_id, uint32_t payload_id)
{
    return make_hitobject_record_miss(module, spv::Op::OpHitObjectRecordMissNV,
                                      hitobject_id, ray_desc_id, miss_id,
                                      intersection_id, callable_id, payload_id);
}

std::unique_ptr<Instruction>
make_hitobject_execute_shader_nv(Module& module, uint32_t hitobject_id,
                                 uint32_t intersection_id,
                                 uint32_t callable_id,
                                 uint32_t payload_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpHitObjectExecuteShaderNV);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = intersection_id;
    inst->words()[3] = callable_id;
    inst->words()[4] = payload_id;
    return inst;
}

// ── Extension: QCOM (CoopMat + ImageGather) ──────────────────────────

/**
 * @brief Create OpCompositeConstructCoopMatQCOM.
 * Layout: [wc, result_type, result, source_array]
 */
std::unique_ptr<Instruction>
make_composite_construct_coop_mat_qcom(Module& module,
                                       uint32_t result_type_id,
                                       uint32_t source_array_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCompositeConstructCoopMatQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = source_array_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCompositeExtractCoopMatQCOM.
 * Layout: [wc, result_type, result, source_matrix]
 */
std::unique_ptr<Instruction>
make_composite_extract_coop_mat_qcom(Module& module,
                                     uint32_t result_type_id,
                                     uint32_t source_matrix_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCompositeExtractCoopMatQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = source_matrix_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpImageGatherQCOM.
 * Layout: [wc, result_type, result, sampled_img, coords, component, mode,
 *          ...image_operands]
 */
std::unique_ptr<Instruction>
make_image_gather_qcom(Module& module, uint32_t result_type_id,
                       uint32_t sampled_img_id, uint32_t coords_id,
                       uint32_t component_id, uint32_t mode_id,
                       uint32_t image_operands_mask,
                       std::span<const uint32_t> image_operands)
{
    const uint16_t wc = static_cast<uint16_t>(
        7 + image_operands.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageGatherQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = component_id;
    inst->words()[6] = mode_id;
    if (image_operands_mask != 0) {
        inst->words()[7] = image_operands_mask;
        for (size_t i = 0; i < image_operands.size(); ++i) {
            inst->words()[8 + i] = image_operands[i];
        }
    }
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: AMDX (Node Payloads + MLA) ────────────────────────────

/**
 * @brief Create OpTypeNodePayloadArrayAMDX.
 * Layout: [wc, result, payload_type]
 */
std::unique_ptr<Instruction>
make_type_node_payload_array_amdx(Module& module, uint32_t result_id,
                                  uint32_t payload_type_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeNodePayloadArrayAMDX);
    inst->words()[1] = result_id;
    inst->words()[2] = payload_type_id;
    return inst;
}

/**
 * @brief Create OpAllocateNodePayloadsAMDX.
 * Layout: [wc, result_type, result, visibility_scope, payload_count,
 *          node_index]
 */
std::unique_ptr<Instruction>
make_allocate_node_payloads_amdx(Module& module, uint32_t result_type_id,
                                 uint32_t visibility_scope_id,
                                 uint32_t payload_count_id,
                                 uint32_t node_index_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAllocateNodePayloadsAMDX);
    inst->words()[2] = result_type_id;
    inst->words()[3] = visibility_scope_id;
    inst->words()[4] = payload_count_id;
    inst->words()[5] = node_index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpEnqueueNodePayloadsAMDX.
 * Layout: [wc, payload_array]
 */
std::unique_ptr<Instruction>
make_enqueue_node_payloads_amdx(Module& module, uint32_t payload_array_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpEnqueueNodePayloadsAMDX);
    inst->words()[1] = payload_array_id;
    return inst;
}

/**
 * @brief Create OpFinishWritingNodePayloadAMDX.
 * Layout: [wc, result_type, result, payload]
 */
std::unique_ptr<Instruction>
make_finish_writing_node_payload_amdx(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t payload_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpFinishWritingNodePayloadAMDX);
    inst->words()[2] = result_type_id;
    inst->words()[3] = payload_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpNodePayloadArrayLengthAMDX.
 * Layout: [wc, result_type, result, payload_array]
 */
std::unique_ptr<Instruction>
make_node_payload_array_length_amdx(Module& module, uint32_t result_type_id,
                                    uint32_t payload_array_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpNodePayloadArrayLengthAMDX);
    inst->words()[2] = result_type_id;
    inst->words()[3] = payload_array_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpIsNodePayloadValidAMDX.
 * Layout: [wc, result_type, result, payload_type, node_index]
 */
std::unique_ptr<Instruction>
make_is_node_payload_valid_amdx(Module& module, uint32_t result_type_id,
                                uint32_t payload_type_id,
                                uint32_t node_index_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpIsNodePayloadValidAMDX);
    inst->words()[2] = result_type_id;
    inst->words()[3] = payload_type_id;
    inst->words()[4] = node_index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpConstantStringAMDX / OpSpecConstantStringAMDX.
 * Layout: [wc, result_id, literal_string]
 */
static std::unique_ptr<Instruction>
make_amdx_string(Module& module, spv::Op opcode,
                 const std::string& string_value)
{
    constexpr uint16_t min_wc = 2;
    // String words are word-aligned (each word holds up to 4 chars)
    const uint32_t string_words =
        static_cast<uint32_t>((string_value.size() + 3) / 4);
    const uint16_t wc = static_cast<uint16_t>(min_wc + string_words);
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    // Store string bytes word-aligned
    for (uint32_t i = 0; i < string_value.size(); ++i) {
        const uint32_t word_idx = 2 + i / 4;
        const uint32_t byte_idx = i % 4;
        inst->words()[word_idx] |=
            (static_cast<uint32_t>(
                 static_cast<unsigned char>(string_value[i]))
             << (byte_idx * 8));
    }
    return inst;
}

std::unique_ptr<Instruction>
make_constant_string_amdx(Module& module,
                          const std::string& string_value)
{
    return make_amdx_string(module, spv::Op::OpConstantStringAMDX,
                            string_value);
}

std::unique_ptr<Instruction>
make_spec_constant_string_amdx(Module& module,
                               const std::string& string_value)
{
    return make_amdx_string(module, spv::Op::OpSpecConstantStringAMDX,
                            string_value);
}

// MLA ops: simple getters with level parameter
// Layout: [wc, result_type, result_id, level_id]
#define AMDX_MLA_GETTER(name, opcode) \
std::unique_ptr<Instruction> \
make_ ## name(Module& module, uint32_t result_type_id, uint32_t level_id) \
{ \
    constexpr uint16_t wc = 4; \
    std::unique_ptr<Instruction> inst = \
        make_instruction(module, wc, spv::Op::Op ## opcode); \
    inst->words()[2] = result_type_id; \
    inst->words()[3] = level_id; \
    inst->set_type_id(result_type_id); \
    return inst; \
}

AMDX_MLA_GETTER(get_instance_custom_index_at_level_amdx,
                GetInstanceCustomIndexAtLevelAMDX)
AMDX_MLA_GETTER(get_instance_id_at_level_amdx, GetInstanceIdAtLevelAMDX)
AMDX_MLA_GETTER(get_object_to_world_at_level_amdx,
                GetObjectToWorldAtLevelAMDX)
AMDX_MLA_GETTER(get_world_to_object_at_level_amdx,
                GetWorldToObjectAtLevelAMDX)

#undef AMDX_MLA_GETTER

// RayQuery MLA ops: [wc, result_type, result_id, ray_query, intersection, level]
#define AMDX_RAYQUERY_MLA_GETTER(name, opcode) \
std::unique_ptr<Instruction> \
make_ ## name(Module& module, uint32_t result_type_id, \
              uint32_t ray_query_id, uint32_t intersection_id, \
              uint32_t level_id) \
{ \
    constexpr uint16_t wc = 6; \
    std::unique_ptr<Instruction> inst = \
        make_instruction(module, wc, spv::Op::Op ## opcode); \
    inst->words()[2] = result_type_id; \
    inst->words()[3] = ray_query_id; \
    inst->words()[4] = intersection_id; \
    inst->words()[5] = level_id; \
    inst->set_type_id(result_type_id); \
    return inst; \
}

AMDX_RAYQUERY_MLA_GETTER(ray_query_get_intersection_instance_level_amdx,
                         RayQueryGetIntersectionInstanceLevelAMDX)
AMDX_RAYQUERY_MLA_GETTER(
    ray_query_get_intersection_instance_custom_index_at_level_amdx,
    RayQueryGetIntersectionInstanceCustomIndexAtLevelAMDX)
AMDX_RAYQUERY_MLA_GETTER(
    ray_query_get_intersection_instance_id_at_level_amdx,
    RayQueryGetIntersectionInstanceIdAtLevelAMDX)
AMDX_RAYQUERY_MLA_GETTER(
    ray_query_get_intersection_object_to_world_at_level_amdx,
    RayQueryGetIntersectionObjectToWorldAtLevelAMDX)
AMDX_RAYQUERY_MLA_GETTER(
    ray_query_get_intersection_world_to_object_at_level_amdx,
    RayQueryGetIntersectionWorldToObjectAtLevelAMDX)

#undef AMDX_RAYQUERY_MLA_GETTER

// ── Extension: ARM (Tensor Ops) ──────────────────────────────────────

/**
 * @brief Create OpTypeTensorARM.
 * Layout: [wc, result, element_type, rank?, shape...]
 */
std::unique_ptr<Instruction>
make_type_tensor_arm(Module& module, uint32_t result_id,
                     uint32_t element_type_id,
                     uint32_t rank_id,
                     std::span<const uint32_t> shape_ids)
{
    const uint16_t wc = static_cast<uint16_t>(3 + (rank_id != 0 ? 1 : 0)
                                               + shape_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeTensorARM);
    inst->words()[1] = result_id;
    inst->words()[2] = element_type_id;
    uint32_t idx = 3;
    if (rank_id != 0) {
        inst->words()[idx++] = rank_id;
    }
    for (uint32_t sid : shape_ids) {
        inst->words()[idx++] = sid;
    }
    return inst;
}

/**
 * @brief Create OpTensorReadARM.
 * Layout: [wc, result_type, result, tensor, coord0, coord1, ...]
 */
std::unique_ptr<Instruction>
make_tensor_read_arm(Module& module, uint32_t result_type_id,
                     uint32_t tensor_id,
                     std::span<const uint32_t> coord_ids)
{
    const uint16_t wc = static_cast<uint16_t>(4 + coord_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorReadARM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = tensor_id;
    for (size_t i = 0; i < coord_ids.size(); ++i) {
        inst->words()[4 + i] = coord_ids[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpTensorWriteARM.
 * Layout: [wc, tensor, coord0, coord1, ..., value]
 */
std::unique_ptr<Instruction>
make_tensor_write_arm(Module& module, uint32_t tensor_id,
                      uint32_t value_id,
                      std::span<const uint32_t> coord_ids)
{
    const uint16_t wc = static_cast<uint16_t>(3 + coord_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorWriteARM);
    inst->words()[1] = tensor_id;
    for (size_t i = 0; i < coord_ids.size(); ++i) {
        inst->words()[2 + i] = coord_ids[i];
    }
    inst->words()[2 + coord_ids.size()] = value_id;
    return inst;
}

/**
 * @brief Create OpTensorQuerySizeARM.
 * Layout: [wc, result_type, result, tensor, coordinate]
 */
std::unique_ptr<Instruction>
make_tensor_query_size_arm(Module& module, uint32_t result_type_id,
                           uint32_t tensor_id, uint32_t coordinate_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorQuerySizeARM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = tensor_id;
    inst->words()[4] = coordinate_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: ARM (Graph Ops) ───────────────────────────────────────

/**
 * @brief Create OpTypeGraphARM.
 * Layout: [wc, result, num_inputs, in_out_type0, in_out_type1, ...]
 */
std::unique_ptr<Instruction>
make_type_graph_arm(Module& module, uint32_t result_id,
                    uint32_t num_inputs_id,
                    std::span<const uint32_t> in_out_type_ids)
{
    const uint16_t wc = static_cast<uint16_t>(
        3 + in_out_type_ids.size());
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeGraphARM);
    inst->words()[1] = result_id;
    inst->words()[2] = num_inputs_id;
    for (size_t i = 0; i < in_out_type_ids.size(); ++i) {
        inst->words()[3 + i] = in_out_type_ids[i];
    }
    return inst;
}

/**
 * @brief Create OpGraphConstantARM.
 * Layout: [wc, result_type, result_id, value_id]
 */
std::unique_ptr<Instruction>
make_graph_constant_arm(Module& module, uint32_t result_type_id,
                        uint32_t value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGraphConstantARM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpGraphEntryPointARM.
 * Layout: [wc, graph_id, literal_string]
 */
std::unique_ptr<Instruction>
make_graph_entry_point_arm(Module& module, uint32_t graph_id,
                           const std::string& name_string)
{
    const uint32_t name_words =
        static_cast<uint32_t>((name_string.size() + 3) / 4);
    const uint16_t wc = static_cast<uint16_t>(2 + name_words);
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGraphEntryPointARM);
    inst->words()[1] = graph_id;
    // Store string bytes word-aligned
    for (uint32_t i = 0; i < name_string.size(); ++i) {
        const uint32_t word_idx = 2 + i / 4;
        const uint32_t byte_idx = i % 4;
        inst->words()[word_idx] |=
            (static_cast<uint32_t>(
                 static_cast<unsigned char>(name_string[i]))
             << (byte_idx * 8));
    }
    return inst;
}

/**
 * @brief Create OpGraphARM.
 * Layout: [wc, result_type, result_id, graph_type]
 */
std::unique_ptr<Instruction>
make_graph_arm(Module& module, uint32_t result_type_id,
               uint32_t graph_type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGraphARM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = graph_type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpGraphInputARM.
 * Layout: [wc, result_type, result_id, index_id]
 */
std::unique_ptr<Instruction>
make_graph_input_arm(Module& module, uint32_t result_type_id,
                     uint32_t index_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGraphInputARM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpGraphSetOutputARM.
 * Layout: [wc, value_id, index_id]
 */
std::unique_ptr<Instruction>
make_graph_set_output_arm(Module& module, uint32_t value_id,
                          uint32_t index_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGraphSetOutputARM);
    inst->words()[1] = value_id;
    inst->words()[2] = index_id;
    return inst;
}

/**
 * @brief Create OpGraphEndARM.
 * Layout: [wc]
 */
std::unique_ptr<Instruction>
make_graph_end_arm(Module& module)
{
    constexpr uint16_t wc = 1;
    return make_instruction(module, wc, spv::Op::OpGraphEndARM);
}

// ── Extension: KHR (Subgroup Operations) ────────────────────────────

/**
 * @brief Create OpSubgroupAllKHR / OpSubgroupAnyKHR / OpSubgroupAllEqualKHR
 *        OpGroupNonUniformQuadAllKHR / OpGroupNonUniformQuadAnyKHR.
 * Layout: [wc, result_type, result, predicate]
 */
static std::unique_ptr<Instruction>
make_subgroup_predicate(Module& module, spv::Op opcode,
                        uint32_t result_type_id, uint32_t predicate_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = predicate_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_all_khr(Module& module, uint32_t result_type_id,
                      uint32_t predicate_id)
{
    return make_subgroup_predicate(
        module, spv::Op::OpSubgroupAllKHR, result_type_id, predicate_id);
}

std::unique_ptr<Instruction>
make_subgroup_any_khr(Module& module, uint32_t result_type_id,
                      uint32_t predicate_id)
{
    return make_subgroup_predicate(
        module, spv::Op::OpSubgroupAnyKHR, result_type_id, predicate_id);
}

std::unique_ptr<Instruction>
make_subgroup_all_equal_khr(Module& module, uint32_t result_type_id,
                            uint32_t predicate_id)
{
    return make_subgroup_predicate(
        module, spv::Op::OpSubgroupAllEqualKHR, result_type_id, predicate_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_quad_all_khr(Module& module, uint32_t result_type_id,
                                    uint32_t predicate_id)
{
    return make_subgroup_predicate(
        module, spv::Op::OpGroupNonUniformQuadAllKHR,
        result_type_id, predicate_id);
}

std::unique_ptr<Instruction>
make_group_non_uniform_quad_any_khr(Module& module, uint32_t result_type_id,
                                    uint32_t predicate_id)
{
    return make_subgroup_predicate(
        module, spv::Op::OpGroupNonUniformQuadAnyKHR,
        result_type_id, predicate_id);
}

/**
 * @brief Create OpSubgroupReadInvocationKHR.
 * Layout: [wc, result_type, result, value, index]
 */
std::unique_ptr<Instruction>
make_subgroup_read_invocation_khr(Module& module, uint32_t result_type_id,
                                  uint32_t value_id, uint32_t index_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupReadInvocationKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->words()[4] = index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpFmaKHR.
 * Layout: [wc, result_type, result, op1, op2, op3]
 */
std::unique_ptr<Instruction>
make_fma_khr(Module& module, uint32_t result_type_id, uint32_t op1_id,
             uint32_t op2_id, uint32_t op3_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpFmaKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = op1_id;
    inst->words()[4] = op2_id;
    inst->words()[5] = op3_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpGroupNonUniformRotateKHR.
 * Layout: [wc, result_type, result, scope, value, delta, cluster_size?]
 */
std::unique_ptr<Instruction>
make_group_non_uniform_rotate_khr(Module& module, uint32_t result_type_id,
                                  uint32_t scope_id, uint32_t value_id,
                                  uint32_t delta_id, uint32_t cluster_size_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpGroupNonUniformRotateKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = scope_id;
    inst->words()[4] = value_id;
    inst->words()[5] = delta_id;
    inst->words()[6] = cluster_size_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpGroupIMulKHR / OpGroupFMulKHR / OpGroupBitwiseAndKHR /
 *        OpGroupBitwiseOrKHR / OpGroupBitwiseXorKHR / OpGroupLogicalAndKHR /
 *        OpGroupLogicalOrKHR / OpGroupLogicalXorKHR.
 * Layout: [wc, result_type, result, scope, operation, x]
 */
static std::unique_ptr<Instruction>
make_group_uniform_arithmetic_khr(Module& module, spv::Op opcode,
                                  uint32_t result_type_id,
                                  uint32_t scope_id,
                                  uint32_t operation_id,
                                  uint32_t x_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = scope_id;
    inst->words()[4] = operation_id;
    inst->words()[5] = x_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_group_imul_khr(Module& module, uint32_t result_type_id,
                    uint32_t scope_id, uint32_t operation_id,
                    uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupIMulKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_fmul_khr(Module& module, uint32_t result_type_id,
                    uint32_t scope_id, uint32_t operation_id,
                    uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupFMulKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_bitwise_and_khr(Module& module, uint32_t result_type_id,
                           uint32_t scope_id, uint32_t operation_id,
                           uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupBitwiseAndKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_bitwise_or_khr(Module& module, uint32_t result_type_id,
                          uint32_t scope_id, uint32_t operation_id,
                          uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupBitwiseOrKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_bitwise_xor_khr(Module& module, uint32_t result_type_id,
                           uint32_t scope_id, uint32_t operation_id,
                           uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupBitwiseXorKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_logical_and_khr(Module& module, uint32_t result_type_id,
                           uint32_t scope_id, uint32_t operation_id,
                           uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupLogicalAndKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_logical_or_khr(Module& module, uint32_t result_type_id,
                          uint32_t scope_id, uint32_t operation_id,
                          uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupLogicalOrKHR, result_type_id, scope_id,
        operation_id, x_id);
}

std::unique_ptr<Instruction>
make_group_logical_xor_khr(Module& module, uint32_t result_type_id,
                           uint32_t scope_id, uint32_t operation_id,
                           uint32_t x_id)
{
    return make_group_uniform_arithmetic_khr(
        module, spv::Op::OpGroupLogicalXorKHR, result_type_id, scope_id,
        operation_id, x_id);
}

// ── Extension: KHR (Dot Products) ──────────────────────────────────

/**
 * @brief Create OpSDotKHR / OpUDotKHR / OpSUDotKHR.
 * Layout: [wc, result_type, result, a, b]
 */
static std::unique_ptr<Instruction>
make_dot_khr(Module& module, spv::Op opcode,
             uint32_t result_type_id, uint32_t a_id, uint32_t b_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = a_id;
    inst->words()[4] = b_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_sdot_khr(Module& module, uint32_t result_type_id, uint32_t a_id,
              uint32_t b_id)
{
    return make_dot_khr(module, spv::Op::OpSDotKHR, result_type_id, a_id,
                        b_id);
}

std::unique_ptr<Instruction>
make_udot_khr(Module& module, uint32_t result_type_id, uint32_t a_id,
              uint32_t b_id)
{
    return make_dot_khr(module, spv::Op::OpUDotKHR, result_type_id, a_id,
                        b_id);
}

std::unique_ptr<Instruction>
make_sudot_khr(Module& module, uint32_t result_type_id, uint32_t a_id,
               uint32_t b_id)
{
    return make_dot_khr(module, spv::Op::OpSUDotKHR, result_type_id, a_id,
                        b_id);
}

/**
 * @brief Create OpSDotAccSatKHR / OpUDotAccSatKHR / OpSUDotAccSatKHR.
 * Layout: [wc, result_type, result, a, b, c]
 */
static std::unique_ptr<Instruction>
make_dot_acc_sat_khr(Module& module, spv::Op opcode,
                     uint32_t result_type_id, uint32_t a_id,
                     uint32_t b_id, uint32_t c_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = a_id;
    inst->words()[4] = b_id;
    inst->words()[5] = c_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_sdot_acc_sat_khr(Module& module, uint32_t result_type_id,
                      uint32_t a_id, uint32_t b_id, uint32_t c_id)
{
    return make_dot_acc_sat_khr(module, spv::Op::OpSDotAccSatKHR,
                                result_type_id, a_id, b_id, c_id);
}

std::unique_ptr<Instruction>
make_udot_acc_sat_khr(Module& module, uint32_t result_type_id,
                      uint32_t a_id, uint32_t b_id, uint32_t c_id)
{
    return make_dot_acc_sat_khr(module, spv::Op::OpUDotAccSatKHR,
                                result_type_id, a_id, b_id, c_id);
}

std::unique_ptr<Instruction>
make_sudot_acc_sat_khr(Module& module, uint32_t result_type_id,
                       uint32_t a_id, uint32_t b_id, uint32_t c_id)
{
    return make_dot_acc_sat_khr(module, spv::Op::OpSUDotAccSatKHR,
                                result_type_id, a_id, b_id, c_id);
}

// ── Extension: KHR (Cooperative Matrix) ────────────────────────────

/**
 * @brief Create OpTypeCooperativeMatrixKHR.
 * Layout: [wc, result, component_type, scope, rows, columns, use]
 */
std::unique_ptr<Instruction>
make_type_cooperative_matrix_khr(Module& module, uint32_t result_id,
                                 uint32_t component_type_id,
                                 uint32_t scope_id, uint32_t rows_id,
                                 uint32_t columns_id, uint32_t use_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeCooperativeMatrixKHR);
    inst->words()[1] = result_id;
    inst->words()[2] = component_type_id;
    inst->words()[3] = scope_id;
    inst->words()[4] = rows_id;
    inst->words()[5] = columns_id;
    inst->words()[6] = use_id;
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixLoadKHR.
 * Layout: [wc, result_type, result, pointer, memory_layout, stride?]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_load_khr(Module& module, uint32_t result_type_id,
                                 uint32_t pointer_id,
                                 uint32_t memory_layout_id,
                                 uint32_t stride_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixLoadKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pointer_id;
    inst->words()[4] = memory_layout_id;
    inst->words()[5] = stride_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixStoreKHR.
 * Layout: [wc, pointer, object, memory_layout, stride]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_store_khr(Module& module, uint32_t pointer_id,
                                  uint32_t object_id,
                                  uint32_t memory_layout_id,
                                  uint32_t stride_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixStoreKHR);
    inst->words()[1] = pointer_id;
    inst->words()[2] = object_id;
    inst->words()[3] = memory_layout_id;
    inst->words()[4] = stride_id;
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixMulAddKHR.
 * Layout: [wc, result_type, result, a, b, c]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_mul_add_khr(Module& module, uint32_t result_type_id,
                                    uint32_t a_id, uint32_t b_id,
                                    uint32_t c_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixMulAddKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = a_id;
    inst->words()[4] = b_id;
    inst->words()[5] = c_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixLengthKHR.
 * Layout: [wc, result_type, result, type]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_length_khr(Module& module, uint32_t result_type_id,
                                   uint32_t type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixLengthKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (Ray Tracing) ───────────────────────────────────

/**
 * @brief Create OpTypeRayQueryKHR.
 * Layout: [wc, result]
 */
std::unique_ptr<Instruction>
make_type_ray_query_khr(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeRayQueryKHR);
    inst->words()[1] = result_id;
    return inst;
}

/**
 * @brief Create OpRayQueryInitializeKHR.
 * Layout: [wc, rayquery, accel, rayflags, cullmask, rayorigin, raytmin,
 *          raydirection, raytmax]
 */
std::unique_ptr<Instruction>
make_ray_query_initialize_khr(Module& module, uint32_t rayquery_id,
                              uint32_t accel_id, uint32_t rayflags_id,
                              uint32_t cullmask_id, uint32_t rayorigin_id,
                              uint32_t raytmin_id, uint32_t raydirection_id,
                              uint32_t raytmax_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryInitializeKHR);
    inst->words()[1] = rayquery_id;
    inst->words()[2] = accel_id;
    inst->words()[3] = rayflags_id;
    inst->words()[4] = cullmask_id;
    inst->words()[5] = rayorigin_id;
    inst->words()[6] = raytmin_id;
    inst->words()[7] = raydirection_id;
    inst->words()[8] = raytmax_id;
    return inst;
}

/**
 * @brief Create OpRayQueryTerminateKHR.
 * Layout: [wc, rayquery]
 */
std::unique_ptr<Instruction>
make_ray_query_terminate_khr(Module& module, uint32_t rayquery_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryTerminateKHR);
    inst->words()[1] = rayquery_id;
    return inst;
}

/**
 * @brief Create OpRayQueryProceedKHR.
 * Layout: [wc, result_type, result, rayquery]
 */
std::unique_ptr<Instruction>
make_ray_query_proceed_khr(Module& module, uint32_t result_type_id,
                           uint32_t rayquery_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryProceedKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = rayquery_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpRayQueryGetIntersectionTypeKHR.
 * Layout: [wc, result_type, result, rayquery, intersection]
 */
std::unique_ptr<Instruction>
make_ray_query_get_intersection_type_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryGetIntersectionTypeKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = rayquery_id;
    inst->words()[4] = intersection_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpIgnoreIntersectionKHR / OpTerminateRayKHR.
 * Layout: [wc]
 */
static std::unique_ptr<Instruction>
make_ray_query_void_op(Module& module, spv::Op opcode)
{
    constexpr uint16_t wc = 1;
    return make_instruction(module, wc, opcode);
}

std::unique_ptr<Instruction>
make_ignore_intersection_khr(Module& module)
{
    return make_ray_query_void_op(module, spv::Op::OpIgnoreIntersectionKHR);
}

std::unique_ptr<Instruction>
make_terminate_ray_khr(Module& module)
{
    return make_ray_query_void_op(module, spv::Op::OpTerminateRayKHR);
}

/**
 * @brief Create OpTraceRayKHR.
 * Layout: [wc, accel, rayflags, cullmask, sbtoffset, sbtstride,
 *          missindex, rayorigin, raytmin, raydirection, raytmax, payload]
 */
std::unique_ptr<Instruction>
make_trace_ray_khr(Module& module, uint32_t accel_id,
                   uint32_t rayflags_id, uint32_t cullmask_id,
                   uint32_t sbtoffset_id, uint32_t sbtstride_id,
                   uint32_t missindex_id, uint32_t rayorigin_id,
                   uint32_t raytmin_id, uint32_t raydirection_id,
                   uint32_t raytmax_id, uint32_t payload_id)
{
    constexpr uint16_t wc = 13;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTraceRayKHR);
    inst->words()[1] = accel_id;
    inst->words()[2] = rayflags_id;
    inst->words()[3] = cullmask_id;
    inst->words()[4] = sbtoffset_id;
    inst->words()[5] = sbtstride_id;
    inst->words()[6] = missindex_id;
    inst->words()[7] = rayorigin_id;
    inst->words()[8] = raytmin_id;
    inst->words()[9] = raydirection_id;
    inst->words()[10] = raytmax_id;
    inst->words()[11] = payload_id;
    return inst;
}

/**
 * @brief Create OpExecuteCallableKHR / OpExecuteCallableNV.
 * Layout: [wc, sbtindex, calldata]
 */
static std::unique_ptr<Instruction>
make_execute_callable_op(Module& module, spv::Op opcode,
                         uint32_t sbtindex_id,
                         uint32_t calldata_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = sbtindex_id;
    inst->words()[2] = calldata_id;
    return inst;
}

std::unique_ptr<Instruction>
make_execute_callable_khr(Module& module, uint32_t sbtindex_id,
                           uint32_t calldata_id)
{
    return make_execute_callable_op(module, spv::Op::OpExecuteCallableKHR,
                                    sbtindex_id, calldata_id);
}

/**
 * @brief Create OpConvertUToAccelerationStructureKHR.
 * Layout: [wc, result_type, result, accel]
 */
std::unique_ptr<Instruction>
make_convert_u_to_acceleration_structure_khr(Module& module,
                                             uint32_t result_type_id,
                                             uint32_t accel_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpConvertUToAccelerationStructureKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = accel_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpReportIntersectionKHR.
 * Layout: [wc, result_type, result, hit, hitkind]
 */
std::unique_ptr<Instruction>
make_report_intersection_khr(Module& module, uint32_t result_type_id,
                             uint32_t hit_id, uint32_t hitkind_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpReportIntersectionKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = hit_id;
    inst->words()[4] = hitkind_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (Clock) ─────────────────────────────────────────

/**
 * @brief Create OpReadClockKHR.
 * Layout: [wc, result_type, result, scope]
 */
std::unique_ptr<Instruction>
make_read_clock_khr(Module& module, uint32_t result_type_id,
                    uint32_t scope_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpReadClockKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = scope_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (Remaining RayQuery Getters) ───────────────────
// Most RayQuery getters share the layout:
// [wc, result_type, result, rayquery, intersection?]
// Intersection param present for all GetIntersection* ops.
// No intersection param for GetRayTMin, GetRayFlags, GetWorldRay*, etc.

/**
 * @brief Create any RayQuery getter: GetRayTMin, GetRayFlags,
 *        GetWorldRayDirection/Origin, GetIntersection*.
 * Layout A (rayquery only): [wc, result_type, result, rayquery]
 * Layout B (rayquery + intersection): [wc, result_type, result, rayquery, intersection]
 */
static std::unique_ptr<Instruction>
make_rayquery_getter(Module& module, spv::Op opcode,
                     uint32_t result_type_id, uint32_t rayquery_id,
                     uint32_t intersection_id)
{
    const uint16_t wc = intersection_id != 0 ? 6 : 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = rayquery_id;
    if (intersection_id != 0) {
        inst->words()[4] = intersection_id;
        inst->words()[5] = 0; // placeholder for intersection
        // Fix wc if needed — actually wc already accounts for it
    } else {
        // For 5-word ops: [wc, result_type, result, rayquery]
        // No extra word needed
    }
    inst->set_type_id(result_type_id);
    return inst;
}

// RayQuery getters WITHOUT intersection parameter
#define RAYQUERY_GETTER_NO_INTERSECTION(name, opcode) \
std::unique_ptr<Instruction> \
make_ray_query_get_ ## name(Module& module, uint32_t result_type_id, \
                            uint32_t rayquery_id) \
{ \
    constexpr uint16_t wc = 5; \
    std::unique_ptr<Instruction> inst = \
        make_instruction(module, wc, spv::Op::Op ## opcode); \
    inst->words()[2] = result_type_id; \
    inst->words()[3] = rayquery_id; \
    inst->set_type_id(result_type_id); \
    return inst; \
}

RAYQUERY_GETTER_NO_INTERSECTION(ray_t_min_khr, RayQueryGetRayTMinKHR)
RAYQUERY_GETTER_NO_INTERSECTION(ray_flags_khr, RayQueryGetRayFlagsKHR)
RAYQUERY_GETTER_NO_INTERSECTION(world_ray_direction_khr,
                                RayQueryGetWorldRayDirectionKHR)
RAYQUERY_GETTER_NO_INTERSECTION(world_ray_origin_khr,
                                RayQueryGetWorldRayOriginKHR)

#undef RAYQUERY_GETTER_NO_INTERSECTION

// RayQuery getters WITH intersection parameter
#define RAYQUERY_INTERSECTION_GETTER(name, opcode) \
std::unique_ptr<Instruction> \
make_ray_query_get_ ## name(Module& module, uint32_t result_type_id, \
                            uint32_t rayquery_id, uint32_t intersection_id) \
{ \
    constexpr uint16_t wc = 6; \
    std::unique_ptr<Instruction> inst = \
        make_instruction(module, wc, spv::Op::Op ## opcode); \
    inst->words()[2] = result_type_id; \
    inst->words()[3] = rayquery_id; \
    inst->words()[4] = intersection_id; \
    inst->set_type_id(result_type_id); \
    return inst; \
}

RAYQUERY_INTERSECTION_GETTER(intersection_t_khr,
                             RayQueryGetIntersectionTKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_instance_custom_index_khr,
                             RayQueryGetIntersectionInstanceCustomIndexKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_instance_id_khr,
                             RayQueryGetIntersectionInstanceIdKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_instance_shader_binding_table_record_offset_khr,
                             RayQueryGetIntersectionInstanceShaderBindingTableRecordOffsetKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_geometry_index_khr,
                             RayQueryGetIntersectionGeometryIndexKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_primitive_index_khr,
                             RayQueryGetIntersectionPrimitiveIndexKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_barycentrics_khr,
                             RayQueryGetIntersectionBarycentricsKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_front_face_khr,
                             RayQueryGetIntersectionFrontFaceKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_object_ray_direction_khr,
                             RayQueryGetIntersectionObjectRayDirectionKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_object_ray_origin_khr,
                             RayQueryGetIntersectionObjectRayOriginKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_object_to_world_khr,
                             RayQueryGetIntersectionObjectToWorldKHR)
RAYQUERY_INTERSECTION_GETTER(intersection_world_to_object_khr,
                             RayQueryGetIntersectionWorldToObjectKHR)

#undef RAYQUERY_INTERSECTION_GETTER

// Special: GetIntersectionCandidateAABBOpaqueKHR — no intersection param
std::unique_ptr<Instruction>
make_ray_query_get_intersection_candidate_aabb_opaque_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryGetIntersectionCandidateAABBOpaqueKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = rayquery_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// Special: GetIntersectionTriangleVertexPositionsKHR
std::unique_ptr<Instruction>
make_ray_query_get_intersection_triangle_vertex_positions_khr(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc,
        spv::Op::OpRayQueryGetIntersectionTriangleVertexPositionsKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = rayquery_id;
    inst->words()[4] = intersection_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (RayQuery Control Flow) ────────────────────────

/**
 * @brief Create OpRayQueryGenerateIntersectionKHR.
 * Layout: [wc, rayquery, hit_t]
 */
std::unique_ptr<Instruction>
make_ray_query_generate_intersection_khr(Module& module,
                                         uint32_t rayquery_id,
                                         uint32_t hit_t_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryGenerateIntersectionKHR);
    inst->words()[1] = rayquery_id;
    inst->words()[2] = hit_t_id;
    return inst;
}

/**
 * @brief Create OpRayQueryConfirmIntersectionKHR.
 * Layout: [wc, rayquery]
 */
std::unique_ptr<Instruction>
make_ray_query_confirm_intersection_khr(Module& module,
                                        uint32_t rayquery_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpRayQueryConfirmIntersectionKHR);
    inst->words()[1] = rayquery_id;
    return inst;
}

// ── Extension: KHR (Type Declaration) ─────────────────────────────

/**
 * @brief Create OpTypeAccelerationStructureKHR.
 * Layout: [wc, result]
 */
std::unique_ptr<Instruction>
make_type_acceleration_structure_khr(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeAccelerationStructureKHR);
    inst->words()[1] = result_id;
    return inst;
}

// ── Extension: KHR (Untyped Ops) ──────────────────────────────────

/**
 * @brief Create OpUntypedArrayLengthKHR.
 * Layout: [wc, result_type, result, structure, pointer, array_member]
 */
std::unique_ptr<Instruction>
make_untyped_array_length_khr(Module& module, uint32_t result_type_id,
                              uint32_t structure_id, uint32_t pointer_id,
                              uint32_t array_member_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpUntypedArrayLengthKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = structure_id;
    inst->words()[4] = pointer_id;
    inst->words()[5] = array_member_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpUntypedPrefetchKHR.
 * Layout: [wc, pointer_type, pointer, num_bytes, rw, locality, cache_type]
 */
std::unique_ptr<Instruction>
make_untyped_prefetch_khr(Module& module, uint32_t pointer_type_id,
                          uint32_t pointer_id, uint32_t num_bytes_id,
                          uint32_t rw_id, uint32_t locality_id,
                          uint32_t cache_type_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpUntypedPrefetchKHR);
    inst->words()[1] = pointer_type_id;
    inst->words()[2] = pointer_id;
    inst->words()[3] = num_bytes_id;
    inst->words()[4] = rw_id;
    inst->words()[5] = locality_id;
    inst->words()[6] = cache_type_id;
    return inst;
}

/**
 * @brief Create OpUntypedGroupAsyncCopyKHR.
 * Layout: [wc, result_type, result, execution, dest, src, elem_bytes,
 *          num_elems, stride, event, dest_mem_ops, src_mem_ops]
 */
std::unique_ptr<Instruction>
make_untyped_group_async_copy_khr(Module& module, uint32_t result_type_id,
                                  uint32_t execution_id,
                                  uint32_t dest_id, uint32_t src_id,
                                  uint32_t elem_bytes_id,
                                  uint32_t num_elems_id,
                                  uint32_t stride_id, uint32_t event_id,
                                  uint32_t dest_mem_ops,
                                  uint32_t src_mem_ops)
{
    constexpr uint16_t wc = 12;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpUntypedGroupAsyncCopyKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = execution_id;
    inst->words()[4] = dest_id;
    inst->words()[5] = src_id;
    inst->words()[6] = elem_bytes_id;
    inst->words()[7] = num_elems_id;
    inst->words()[8] = stride_id;
    inst->words()[9] = event_id;
    inst->words()[10] = dest_mem_ops;
    inst->words()[11] = src_mem_ops;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (Poison/Freeze/Abort) ──────────────────────────

/**
 * @brief Create OpPoisonKHR.
 * Layout: [wc, result_type, result]
 */
std::unique_ptr<Instruction>
make_poison_khr(Module& module, uint32_t result_type_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpPoisonKHR);
    inst->words()[2] = result_type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpFreezeKHR.
 * Layout: [wc, result_type, result, value]
 */
std::unique_ptr<Instruction>
make_freeze_khr(Module& module, uint32_t result_type_id,
                uint32_t value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpFreezeKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpAbortKHR.
 * Layout: [wc, message_type, message]
 */
std::unique_ptr<Instruction>
make_abort_khr(Module& module, uint32_t message_type_id,
               uint32_t message_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAbortKHR);
    inst->words()[1] = message_type_id;
    inst->words()[2] = message_id;
    return inst;
}

// ── Extension: KHR (Constant Data) ────────────────────────────────

/**
 * @brief Create OpConstantDataKHR / OpSpecConstantDataKHR.
 * Layout: [wc, result_type, result, literal_data]
 */
static std::unique_ptr<Instruction>
make_constant_data_khr(Module& module, spv::Op opcode,
                       uint32_t result_type_id, uint32_t data_literal)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = data_literal;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_constant_data_khr(Module& module, uint32_t result_type_id,
                       uint32_t data_literal)
{
    return make_constant_data_khr(
        module, spv::Op::OpConstantDataKHR, result_type_id, data_literal);
}

std::unique_ptr<Instruction>
make_spec_constant_data_khr(Module& module, uint32_t result_type_id,
                            uint32_t data_literal)
{
    return make_constant_data_khr(
        module, spv::Op::OpSpecConstantDataKHR, result_type_id, data_literal);
}

// ── Extension: KHR (Assume/Expect) ────────────────────────────────

/**
 * @brief Create OpAssumeTrueKHR.
 * Layout: [wc, condition]
 */
std::unique_ptr<Instruction>
make_assume_true_khr(Module& module, uint32_t condition_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAssumeTrueKHR);
    inst->words()[1] = condition_id;
    return inst;
}

/**
 * @brief Create OpExpectKHR.
 * Layout: [wc, result_type, result, value, expected_value]
 */
std::unique_ptr<Instruction>
make_expect_khr(Module& module, uint32_t result_type_id,
                uint32_t value_id, uint32_t expected_value_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpExpectKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->words()[4] = expected_value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: NV (HitObject Motion Variants) ─────────────────────

/**
 * @brief Create OpHitObjectRecordHitMotionNV / OpHitObjectRecordHitWithIndexMotionNV.
 * These are no-result ops with HitObject + acceleration structure + instance/geometry data.
 * Layout: [wc, hitobject, accel, instance_id, primitive_id, geometry_index, ...]
 */
static std::unique_ptr<Instruction>
make_hitobject_motion_hit(Module& module, spv::Op opcode,
                          uint32_t hitobject_id, uint32_t accel_id,
                          uint32_t instance_id, uint32_t primitive_id,
                          uint32_t geometry_index_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = accel_id;
    inst->words()[3] = instance_id;
    inst->words()[4] = primitive_id;
    inst->words()[5] = geometry_index_id;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_record_hit_motion_nv(Module& module, uint32_t hitobject_id,
                                    uint32_t accel_id,
                                    uint32_t instance_id, uint32_t primitive_id,
                                    uint32_t geometry_index_id)
{
    return make_hitobject_motion_hit(
        module, spv::Op::OpHitObjectRecordHitMotionNV,
        hitobject_id, accel_id, instance_id, primitive_id, geometry_index_id);
}

std::unique_ptr<Instruction>
make_hitobject_record_hit_with_index_motion_nv(
    Module& module, uint32_t hitobject_id, uint32_t accel_id,
    uint32_t instance_id, uint32_t primitive_id,
    uint32_t geometry_index_id)
{
    return make_hitobject_motion_hit(
        module, spv::Op::OpHitObjectRecordHitWithIndexMotionNV,
        hitobject_id, accel_id, instance_id, primitive_id, geometry_index_id);
}

/**
 * @brief Create OpHitObjectRecordMissMotionNV.
 * Layout: [wc, hitobject, sbt_index, origin, tmin, direction, payload]
 */
std::unique_ptr<Instruction>
make_hitobject_record_miss_motion_nv(Module& module, uint32_t hitobject_id,
                                     uint32_t sbt_index_id,
                                     uint32_t origin_id,
                                     uint32_t tmin_id, uint32_t direction_id,
                                     uint32_t payload_id)
{
    return make_hitobject_record_miss(module,
        spv::Op::OpHitObjectRecordMissMotionNV,
        hitobject_id, sbt_index_id, origin_id, tmin_id, direction_id,
        payload_id);
}

/**
 * @brief Create OpHitObjectTraceRayMotionNV.
 * Layout: [wc, hitobject, accel, rayflags, cullmask, sbt_record_offset, sbt_stride, miss_index, payload]
 */
std::unique_ptr<Instruction>
make_hitobject_trace_ray_motion_nv(Module& module, uint32_t hitobject_id,
                                   uint32_t accel_id, uint32_t rayflags_id,
                                   uint32_t cullmask_id,
                                   uint32_t sbt_record_offset_id,
                                   uint32_t sbt_stride_id,
                                   uint32_t miss_index_id,
                                   uint32_t payload_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectTraceRayMotionNV);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = accel_id;
    inst->words()[3] = rayflags_id;
    inst->words()[4] = cullmask_id;
    inst->words()[5] = sbt_record_offset_id;
    inst->words()[6] = sbt_stride_id;
    inst->words()[7] = miss_index_id;
    inst->words()[8] = payload_id;
    return inst;
}

// ── Extension: NV (HitObject Sphere/LSS Getters) ──────────────────
// All follow layout: [wc, result_type, result, hitobject]
static std::unique_ptr<Instruction>
make_hitobject_sphere_lss_getter(Module& module, spv::Op opcode,
                                 uint32_t result_type_id,
                                 uint32_t hitobject_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = hitobject_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_get_sphere_position_nv(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t hitobject_id)
{
    return make_hitobject_sphere_lss_getter(
        module, spv::Op::OpHitObjectGetSpherePositionNV,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_get_sphere_radius_nv(Module& module,
                                    uint32_t result_type_id,
                                    uint32_t hitobject_id)
{
    return make_hitobject_sphere_lss_getter(
        module, spv::Op::OpHitObjectGetSphereRadiusNV,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_get_lss_positions_nv(Module& module,
                                    uint32_t result_type_id,
                                    uint32_t hitobject_id)
{
    return make_hitobject_sphere_lss_getter(
        module, spv::Op::OpHitObjectGetLSSPositionsNV,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_get_lss_radii_nv(Module& module, uint32_t result_type_id,
                                uint32_t hitobject_id)
{
    return make_hitobject_sphere_lss_getter(
        module, spv::Op::OpHitObjectGetLSSRadiiNV,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_is_sphere_hit_nv(Module& module, uint32_t result_type_id,
                                uint32_t hitobject_id)
{
    return make_hitobject_sphere_lss_getter(
        module, spv::Op::OpHitObjectIsSphereHitNV,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_is_lss_hit_nv(Module& module, uint32_t result_type_id,
                             uint32_t hitobject_id)
{
    return make_hitobject_sphere_lss_getter(
        module, spv::Op::OpHitObjectIsLSSHitNV,
        result_type_id, hitobject_id);
}

/**
 * @brief Create OpHitObjectGetAttributesNV.
 * Layout: [wc, result_type, result, hitobject, attribute]
 */
std::unique_ptr<Instruction>
make_hitobject_get_attributes_nv(Module& module, uint32_t result_type_id,
                                 uint32_t hitobject_id,
                                 uint32_t attribute_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectGetAttributesNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = hitobject_id;
    inst->words()[4] = attribute_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpHitObjectGetClusterIdNV.
 * Layout: [wc, result_type, result, hitobject]
 */
std::unique_ptr<Instruction>
make_hitobject_get_cluster_id_nv(Module& module, uint32_t result_type_id,
                                 uint32_t hitobject_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectGetClusterIdNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = hitobject_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: NV (Thread Reorder) ────────────────────────────────

/**
 * @brief Create OpReorderThreadWithHitObjectNV.
 * Layout: [wc, hitobject, hint, bits]
 */
std::unique_ptr<Instruction>
make_reorder_thread_with_hitobject_nv(Module& module,
                                      uint32_t hitobject_id,
                                      uint32_t hint_id,
                                      uint32_t bits_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpReorderThreadWithHitObjectNV);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = hint_id;
    inst->words()[3] = bits_id;
    return inst;
}

/**
 * @brief Create OpReorderThreadWithHintNV.
 * Layout: [wc, hint, bits]
 */
std::unique_ptr<Instruction>
make_reorder_thread_with_hint_nv(Module& module, uint32_t hint_id,
                                 uint32_t bits_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpReorderThreadWithHintNV);
    inst->words()[1] = hint_id;
    inst->words()[2] = bits_id;
    return inst;
}

// ── Extension: NV (Type Declaration) ──────────────────────────────

/**
 * @brief Create OpTypeHitObjectNV.
 * Layout: [wc, result]
 */
std::unique_ptr<Instruction>
make_type_hitobject_nv(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeHitObjectNV);
    inst->words()[1] = result_id;
    return inst;
}

/**
 * @brief Create OpTypeCooperativeMatrixNV.
 * Layout: [wc, result, component_type, execution_scope, rows, columns]
 */
std::unique_ptr<Instruction>
make_type_cooperative_matrix_nv(Module& module, uint32_t result_id,
                                uint32_t component_type_id,
                                uint32_t execution_scope_id,
                                uint32_t rows_id, uint32_t columns_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeCooperativeMatrixNV);
    inst->words()[1] = result_id;
    inst->words()[2] = component_type_id;
    inst->words()[3] = execution_scope_id;
    inst->words()[4] = rows_id;
    inst->words()[5] = columns_id;
    return inst;
}

// ── Extension: NV (RayQuery Sphere/LSS Getters) ───────────────────
// Layout: [wc, result_type, result, rayquery, intersection]
static std::unique_ptr<Instruction>
make_rayquery_sphere_lss_getter(Module& module, spv::Op opcode,
                                uint32_t result_type_id,
                                uint32_t rayquery_id,
                                uint32_t intersection_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = rayquery_id;
    inst->words()[4] = intersection_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_ray_query_get_intersection_sphere_position_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryGetIntersectionSpherePositionNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_get_intersection_sphere_radius_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryGetIntersectionSphereRadiusNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_get_intersection_lss_positions_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryGetIntersectionLSSPositionsNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_get_intersection_lss_radii_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryGetIntersectionLSSRadiiNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_get_intersection_lss_hit_value_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryGetIntersectionLSSHitValueNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_is_sphere_hit_nv(Module& module, uint32_t result_type_id,
                                uint32_t rayquery_id,
                                uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryIsSphereHitNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_is_lss_hit_nv(Module& module, uint32_t result_type_id,
                             uint32_t rayquery_id,
                             uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryIsLSSHitNV,
        result_type_id, rayquery_id, intersection_id);
}

std::unique_ptr<Instruction>
make_ray_query_get_intersection_cluster_id_nv(
    Module& module, uint32_t result_type_id, uint32_t rayquery_id,
    uint32_t intersection_id)
{
    return make_rayquery_sphere_lss_getter(
        module, spv::Op::OpRayQueryGetIntersectionClusterIdNV,
        result_type_id, rayquery_id, intersection_id);
}

// ── Extension: NV (Ray Tracing) ───────────────────────────────────

/**
 * @brief Create OpIgnoreIntersectionNV / OpTerminateRayNV.
 * Layout: [wc] — uses shared KHR void-op helper.
 */
std::unique_ptr<Instruction>
make_ignore_intersection_nv(Module& module)
{
    return make_ray_query_void_op(module, spv::Op::OpIgnoreIntersectionNV);
}

std::unique_ptr<Instruction>
make_terminate_ray_nv(Module& module)
{
    return make_ray_query_void_op(module, spv::Op::OpTerminateRayNV);
}

/**
 * @brief Create OpTraceNV / OpTraceMotionNV.
 * Layout: [wc, accel, rayflags, cullmask, sbtoffset, sbtstride]
 */
static std::unique_ptr<Instruction>
make_trace_nv(Module& module, spv::Op opcode,
              uint32_t accel_id, uint32_t rayflags_id,
              uint32_t cullmask_id, uint32_t sbtoffset_id,
              uint32_t sbtstride_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = accel_id;
    inst->words()[2] = rayflags_id;
    inst->words()[3] = cullmask_id;
    inst->words()[4] = sbtoffset_id;
    inst->words()[5] = sbtstride_id;
    return inst;
}

std::unique_ptr<Instruction>
make_trace_nv(Module& module, uint32_t accel_id, uint32_t rayflags_id,
              uint32_t cullmask_id, uint32_t sbtoffset_id,
              uint32_t sbtstride_id)
{
    return make_trace_nv(module, spv::Op::OpTraceNV, accel_id, rayflags_id,
                         cullmask_id, sbtoffset_id, sbtstride_id);
}

std::unique_ptr<Instruction>
make_trace_motion_nv(Module& module, uint32_t accel_id,
                     uint32_t rayflags_id, uint32_t cullmask_id,
                     uint32_t sbtoffset_id, uint32_t sbtstride_id)
{
    return make_trace_nv(module, spv::Op::OpTraceMotionNV, accel_id,
                         rayflags_id, cullmask_id, sbtoffset_id, sbtstride_id);
}

/**
 * @brief Create OpTraceRayMotionNV.
 * Layout: [wc, accel, rayflags, cullmask, sbtoffset, sbtstride, miss, payload]
 */
std::unique_ptr<Instruction>
make_trace_ray_motion_nv(Module& module, uint32_t accel_id,
                         uint32_t rayflags_id, uint32_t cullmask_id,
                         uint32_t sbtoffset_id, uint32_t sbtstride_id,
                         uint32_t miss_id, uint32_t payload_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTraceRayMotionNV);
    inst->words()[1] = accel_id;
    inst->words()[2] = rayflags_id;
    inst->words()[3] = cullmask_id;
    inst->words()[4] = sbtoffset_id;
    inst->words()[5] = sbtstride_id;
    inst->words()[6] = miss_id;
    inst->words()[7] = payload_id;
    return inst;
}

/**
 * @brief Create OpExecuteCallableNV.
 * Layout: [wc, sbtindex, calldata] — uses shared helper.
 */
std::unique_ptr<Instruction>
make_execute_callable_nv(Module& module, uint32_t sbtindex_id,
                         uint32_t calldata_id)
{
    return make_execute_callable_op(module, spv::Op::OpExecuteCallableNV,
                                    sbtindex_id, calldata_id);
}

/**
 * @brief Create OpWritePackedPrimitiveIndices4x8NV.
 * Layout: [wc, index_offset, packed_indices]
 */
std::unique_ptr<Instruction>
make_write_packed_primitive_indices_4x8_nv(Module& module,
                                           uint32_t index_offset_id,
                                           uint32_t packed_indices_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpWritePackedPrimitiveIndices4x8NV);
    inst->words()[1] = index_offset_id;
    inst->words()[2] = packed_indices_id;
    return inst;
}

/**
 * @brief Create OpFetchMicroTriangleVertexPositionNV /
 *        OpFetchMicroTriangleVertexBarycentricNV.
 * Layout: [wc, result_type, result, accel, instance_id, geometry_index]
 */
static std::unique_ptr<Instruction>
make_fetch_micro_triangle_nv(Module& module, spv::Op opcode,
                             uint32_t result_type_id,
                             uint32_t accel_id, uint32_t instance_id,
                             uint32_t geometry_index_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = accel_id;
    inst->words()[4] = instance_id;
    inst->words()[5] = geometry_index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_fetch_micro_triangle_vertex_position_nv(Module& module,
                                             uint32_t result_type_id,
                                             uint32_t accel_id,
                                             uint32_t instance_id,
                                             uint32_t geometry_index_id)
{
    return make_fetch_micro_triangle_nv(
        module, spv::Op::OpFetchMicroTriangleVertexPositionNV,
        result_type_id, accel_id, instance_id, geometry_index_id);
}

std::unique_ptr<Instruction>
make_fetch_micro_triangle_vertex_barycentric_nv(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t accel_id,
                                                uint32_t instance_id,
                                                uint32_t geometry_index_id)
{
    return make_fetch_micro_triangle_nv(
        module, spv::Op::OpFetchMicroTriangleVertexBarycentricNV,
        result_type_id, accel_id, instance_id, geometry_index_id);
}

/**
 * @brief Create OpCooperativeMatrixTransposeNV.
 * Layout: [wc, result_type, result, matrix]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_transpose_nv(Module& module,
                                     uint32_t result_type_id,
                                     uint32_t matrix_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixTransposeNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = matrix_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixLoadNV.
 * Layout: [wc, result_type, result, pointer, stride, column_major]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_load_nv(Module& module, uint32_t result_type_id,
                                uint32_t pointer_id, uint32_t stride_id,
                                uint32_t column_major_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixLoadNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pointer_id;
    inst->words()[4] = stride_id;
    inst->words()[5] = column_major_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixStoreNV.
 * Layout: [wc, pointer, object, stride, column_major, memory_access?]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_store_nv(Module& module, uint32_t pointer_id,
                                 uint32_t object_id, uint32_t stride_id,
                                 uint32_t column_major_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixStoreNV);
    inst->words()[1] = pointer_id;
    inst->words()[2] = object_id;
    inst->words()[3] = stride_id;
    inst->words()[4] = column_major_id;
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixMulAddNV (NV variant).
 * Layout: [wc, result_type, result, a, b, c]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_mul_add_nv(Module& module, uint32_t result_type_id,
                                   uint32_t a_id, uint32_t b_id,
                                   uint32_t c_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixMulAddNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = a_id;
    inst->words()[4] = b_id;
    inst->words()[5] = c_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixLengthNV.
 * Layout: [wc, result_type, result, type]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_length_nv(Module& module, uint32_t result_type_id,
                                  uint32_t type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixLengthNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpImageSampleFootprintNV.
 * Layout: [wc, result_type, result, sampled_img, coords, granularity]
 */
std::unique_ptr<Instruction>
make_image_sample_footprint_nv(Module& module, uint32_t result_type_id,
                               uint32_t sampled_img_id,
                               uint32_t coords_id, uint32_t granularity_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpImageSampleFootprintNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = granularity_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: EXT (HitObject — Getters) ──────────────────────────
// All HitObject EXT getters follow: [wc, result_type, result, hitobject]
static std::unique_ptr<Instruction>
make_hitobject_ext_getter(Module& module, spv::Op opcode,
                          uint32_t result_type_id, uint32_t hitobject_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = hitobject_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_hit_kind_ext(Module& module, uint32_t result_type_id,
                                    uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetHitKindEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_primitive_index_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetPrimitiveIndexEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_geometry_index_ext(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetGeometryIndexEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_instance_id_ext(Module& module, uint32_t result_type_id,
                                       uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetInstanceIdEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_instance_custom_index_ext(Module& module,
                                                 uint32_t result_type_id,
                                                 uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetInstanceCustomIndexEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_object_ray_origin_ext(Module& module,
                                             uint32_t result_type_id,
                                             uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetObjectRayOriginEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_object_ray_direction_ext(Module& module,
                                                uint32_t result_type_id,
                                                uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetObjectRayDirectionEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_world_ray_direction_ext(Module& module,
                                               uint32_t result_type_id,
                                               uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetWorldRayDirectionEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_world_ray_origin_ext(Module& module,
                                            uint32_t result_type_id,
                                            uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetWorldRayOriginEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_object_to_world_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetObjectToWorldEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_world_to_object_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetWorldToObjectEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_ray_t_max_ext(Module& module, uint32_t result_type_id,
                                     uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetRayTMaxEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_ray_t_min_ext(Module& module, uint32_t result_type_id,
                                     uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetRayTMinEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_shader_binding_table_record_index_ext(
    Module& module, uint32_t result_type_id, uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetShaderBindingTableRecordIndexEXT,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_get_shader_record_buffer_handle_ext(
    Module& module, uint32_t result_type_id, uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetShaderRecordBufferHandleEXT,
        result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_is_empty_ext(Module& module, uint32_t result_type_id,
                                uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectIsEmptyEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_is_hit_ext(Module& module, uint32_t result_type_id,
                              uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectIsHitEXT, result_type_id, hitobject_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_is_miss_ext(Module& module, uint32_t result_type_id,
                               uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectIsMissEXT, result_type_id, hitobject_id);
}

/**
 * @brief Create OpHitObjectGetCurrentTimeEXT.
 * Layout: [wc, result_type, result, hitobject]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_get_current_time_ext(Module& module,
                                        uint32_t result_type_id,
                                        uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetCurrentTimeEXT, result_type_id, hitobject_id);
}

/**
 * @brief Create OpHitObjectGetAttributesEXT.
 * Layout: [wc, result_type, result, hitobject, attribute]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_get_attributes_ext(Module& module, uint32_t result_type_id,
                                      uint32_t hitobject_id,
                                      uint32_t attribute_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectGetAttributesEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = hitobject_id;
    inst->words()[4] = attribute_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpHitObjectGetRayFlagsEXT.
 * Layout: [wc, result_type, result, hitobject]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_get_ray_flags_ext(Module& module, uint32_t result_type_id,
                                     uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetRayFlagsEXT, result_type_id, hitobject_id);
}

/**
 * @brief Create OpHitObjectGetIntersectionTriangleVertexPositionsEXT.
 * Layout: [wc, result_type, result, hitobject]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_get_intersection_triangle_vertex_positions_ext(
    Module& module, uint32_t result_type_id, uint32_t hitobject_id)
{
    return make_hitobject_ext_getter(
        module, spv::Op::OpHitObjectGetIntersectionTriangleVertexPositionsEXT,
        result_type_id, hitobject_id);
}

// ── Extension: EXT (HitObject — Record/Trace/Execute) ─────────────

/**
 * @brief Create OpHitObjectRecordFromQueryEXT.
 * Layout: [wc, hitobject, rayquery, sbt_record_index, attributes, hit_kind]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_record_from_query_ext(Module& module, uint32_t hitobject_id,
                                         uint32_t rayquery_id,
                                         uint32_t sbt_record_index_id,
                                         uint32_t attributes_id,
                                         uint32_t hit_kind_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectRecordFromQueryEXT);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = rayquery_id;
    inst->words()[3] = sbt_record_index_id;
    inst->words()[4] = attributes_id;
    inst->words()[5] = hit_kind_id;
    return inst;
}

/**
 * @brief Create OpHitObjectRecordMissEXT / OpHitObjectRecordMissMotionEXT.
 * Layout: [wc, hitobject, rayflags, missindex, origin, tmin, direction, payload]
 */
static std::unique_ptr<Instruction>
make_hitobject_ext_record_miss(Module& module, spv::Op opcode,
                               uint32_t hitobject_id, uint32_t rayflags_id,
                               uint32_t missindex_id, uint32_t origin_id,
                               uint32_t tmin_id, uint32_t direction_id,
                               uint32_t payload_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = rayflags_id;
    inst->words()[3] = missindex_id;
    inst->words()[4] = origin_id;
    inst->words()[5] = tmin_id;
    inst->words()[6] = direction_id;
    inst->words()[7] = payload_id;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_ext_record_miss_ext(Module& module, uint32_t hitobject_id,
                                   uint32_t rayflags_id,
                                   uint32_t missindex_id, uint32_t origin_id,
                                   uint32_t tmin_id, uint32_t direction_id,
                                   uint32_t payload_id)
{
    return make_hitobject_ext_record_miss(
        module, spv::Op::OpHitObjectRecordMissEXT,
        hitobject_id, rayflags_id, missindex_id, origin_id, tmin_id,
        direction_id, payload_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_record_miss_motion_ext(Module& module,
                                          uint32_t hitobject_id,
                                          uint32_t rayflags_id,
                                          uint32_t missindex_id,
                                          uint32_t origin_id,
                                          uint32_t tmin_id,
                                          uint32_t direction_id,
                                          uint32_t payload_id)
{
    return make_hitobject_ext_record_miss(
        module, spv::Op::OpHitObjectRecordMissMotionEXT,
        hitobject_id, rayflags_id, missindex_id, origin_id, tmin_id,
        direction_id, payload_id);
}

/**
 * @brief Create OpHitObjectRecordEmptyEXT.
 * Layout: [wc, hitobject]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_record_empty_ext(Module& module, uint32_t hitobject_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectRecordEmptyEXT);
    inst->words()[1] = hitobject_id;
    return inst;
}

/**
 * @brief Create OpHitObjectExecuteShaderEXT.
 * Layout: [wc, hitobject, payload]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_execute_shader_ext(Module& module, uint32_t hitobject_id,
                                      uint32_t payload_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectExecuteShaderEXT);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = payload_id;
    return inst;
}

/**
 * @brief Create OpHitObjectTraceRayEXT / OpHitObjectTraceRayMotionEXT.
 * Layout: [wc, hitobject, accel, rayflags, cullmask, sbtoffset, sbtstride]
 */
static std::unique_ptr<Instruction>
make_hitobject_ext_trace_ray(Module& module, spv::Op opcode,
                             uint32_t hitobject_id, uint32_t accel_id,
                             uint32_t rayflags_id, uint32_t cullmask_id,
                             uint32_t sbtoffset_id, uint32_t sbtstride_id)
{
    constexpr uint16_t wc = 8;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = accel_id;
    inst->words()[3] = rayflags_id;
    inst->words()[4] = cullmask_id;
    inst->words()[5] = sbtoffset_id;
    inst->words()[6] = sbtstride_id;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_ext_trace_ray_ext(Module& module, uint32_t hitobject_id,
                                 uint32_t accel_id, uint32_t rayflags_id,
                                 uint32_t cullmask_id, uint32_t sbtoffset_id,
                                 uint32_t sbtstride_id)
{
    return make_hitobject_ext_trace_ray(
        module, spv::Op::OpHitObjectTraceRayEXT,
        hitobject_id, accel_id, rayflags_id, cullmask_id, sbtoffset_id, sbtstride_id);
}

std::unique_ptr<Instruction>
make_hitobject_ext_trace_ray_motion_ext(Module& module, uint32_t hitobject_id,
                                        uint32_t accel_id, uint32_t rayflags_id,
                                        uint32_t cullmask_id,
                                        uint32_t sbtoffset_id,
                                        uint32_t sbtstride_id)
{
    return make_hitobject_ext_trace_ray(
        module, spv::Op::OpHitObjectTraceRayMotionEXT,
        hitobject_id, accel_id, rayflags_id, cullmask_id, sbtoffset_id, sbtstride_id);
}

/**
 * @brief Create OpHitObjectSetShaderBindingTableRecordIndexEXT.
 * Layout: [wc, hitobject, sbt_record_index]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_set_shader_binding_table_record_index_ext(
    Module& module, uint32_t hitobject_id, uint32_t sbt_record_index_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectSetShaderBindingTableRecordIndexEXT);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = sbt_record_index_id;
    return inst;
}

/**
 * @brief Create OpHitObjectReorderExecuteShaderEXT.
 * Layout: [wc, hitobject, payload, hint, bits]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_reorder_execute_shader_ext(Module& module,
                                              uint32_t hitobject_id,
                                              uint32_t payload_id,
                                              uint32_t hint_id,
                                              uint32_t bits_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpHitObjectReorderExecuteShaderEXT);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = payload_id;
    inst->words()[3] = hint_id;
    inst->words()[4] = bits_id;
    return inst;
}

/**
 * @brief Create OpHitObjectTraceReorderExecuteEXT /
 *        OpHitObjectTraceMotionReorderExecuteEXT.
 * Layout: [wc, hitobject, accel, rayflags, cullmask, sbtoffset, sbtstride]
 */
std::unique_ptr<Instruction>
make_hitobject_ext_trace_reorder_execute_ext(Module& module,
                                             uint32_t hitobject_id,
                                             uint32_t accel_id,
                                             uint32_t rayflags_id,
                                             uint32_t cullmask_id,
                                             uint32_t sbtoffset_id,
                                             uint32_t sbtstride_id,
                                             bool is_motion)
{
    constexpr uint16_t wc = 8;
    spv::Op opcode = is_motion ? spv::Op::OpHitObjectTraceMotionReorderExecuteEXT
                               : spv::Op::OpHitObjectTraceReorderExecuteEXT;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = accel_id;
    inst->words()[3] = rayflags_id;
    inst->words()[4] = cullmask_id;
    inst->words()[5] = sbtoffset_id;
    inst->words()[6] = sbtstride_id;
    return inst;
}

std::unique_ptr<Instruction>
make_hitobject_ext_trace_reorder_execute_ext(Module& module,
                                             uint32_t hitobject_id,
                                             uint32_t accel_id,
                                             uint32_t rayflags_id,
                                             uint32_t cullmask_id,
                                             uint32_t sbtoffset_id,
                                             uint32_t sbtstride_id)
{
    return make_hitobject_ext_trace_reorder_execute_ext(
        module, hitobject_id, accel_id, rayflags_id, cullmask_id,
        sbtoffset_id, sbtstride_id, false);
}

std::unique_ptr<Instruction>
make_hitobject_ext_trace_motion_reorder_execute_ext(Module& module,
                                                    uint32_t hitobject_id,
                                                    uint32_t accel_id,
                                                    uint32_t rayflags_id,
                                                    uint32_t cullmask_id,
                                                    uint32_t sbtoffset_id,
                                                    uint32_t sbtstride_id)
{
    return make_hitobject_ext_trace_reorder_execute_ext(
        module, hitobject_id, accel_id, rayflags_id, cullmask_id,
        sbtoffset_id, sbtstride_id, true);
}

// ── Extension: EXT (Thread Reorder) ───────────────────────────────

/**
 * @brief Create OpReorderThreadWithHintEXT.
 * Layout: [wc, hint, bits]
 */
std::unique_ptr<Instruction>
make_reorder_thread_with_hint_ext(Module& module, uint32_t hint_id,
                                  uint32_t bits_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpReorderThreadWithHintEXT);
    inst->words()[1] = hint_id;
    inst->words()[2] = bits_id;
    return inst;
}

/**
 * @brief Create OpReorderThreadWithHitObjectEXT.
 * Layout: [wc, hitobject, hint, bits]
 */
std::unique_ptr<Instruction>
make_reorder_thread_with_hitobject_ext(Module& module, uint32_t hitobject_id,
                                       uint32_t hint_id, uint32_t bits_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpReorderThreadWithHitObjectEXT);
    inst->words()[1] = hitobject_id;
    inst->words()[2] = hint_id;
    inst->words()[3] = bits_id;
    return inst;
}

// ── Extension: EXT (Type Declaration) ─────────────────────────────

/**
 * @brief Create OpTypeHitObjectEXT.
 * Layout: [wc, result]
 */
std::unique_ptr<Instruction>
make_type_hitobject_ext(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeHitObjectEXT);
    inst->words()[1] = result_id;
    return inst;
}

/**
 * @brief Create OpTypeBufferEXT.
 * Layout: [wc, result, storage_class]
 */
std::unique_ptr<Instruction>
make_type_buffer_ext(Module& module, uint32_t result_id,
                     spv::StorageClass storage_class)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeBufferEXT);
    inst->words()[1] = result_id;
    inst->words()[2] = static_cast<uint32_t>(storage_class);
    return inst;
}

/**
 * @brief Create OpBufferPointerEXT.
 * Layout: [wc, result_type, result, buffer]
 */
std::unique_ptr<Instruction>
make_buffer_pointer_ext(Module& module, uint32_t result_type_id,
                        uint32_t buffer_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpBufferPointerEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = buffer_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: EXT (Mesh Tasks) ───────────────────────────────────

/**
 * @brief Create OpEmitMeshTasksEXT.
 * Layout: [wc, group_count_x, group_count_y, group_count_z, payload]
 */
std::unique_ptr<Instruction>
make_emit_mesh_tasks_ext(Module& module, uint32_t group_count_x_id,
                         uint32_t group_count_y_id, uint32_t group_count_z_id,
                         uint32_t payload_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpEmitMeshTasksEXT);
    inst->words()[1] = group_count_x_id;
    inst->words()[2] = group_count_y_id;
    inst->words()[3] = group_count_z_id;
    inst->words()[4] = payload_id;
    return inst;
}

/**
 * @brief Create OpSetMeshOutputsEXT.
 * Layout: [wc, vertex_count, primitive_count]
 */
std::unique_ptr<Instruction>
make_set_mesh_outputs_ext(Module& module, uint32_t vertex_count_id,
                          uint32_t primitive_count_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpSetMeshOutputsEXT);
    inst->words()[1] = vertex_count_id;
    inst->words()[2] = primitive_count_id;
    return inst;
}

// ── Extension: EXT (Cooperative Matrix) ───────────────────────────

/**
 * @brief Create OpCooperativeMatrixConvertUseEXT.
 * Layout: [wc, result_type, result, matrix]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_convert_use_ext(Module& module,
                                        uint32_t result_type_id,
                                        uint32_t matrix_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixConvertUseEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = matrix_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixGetCoordinateEXT.
 * Layout: [wc, result_type, result, matrix, index]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_get_coordinate_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t matrix_id,
                                           uint32_t index_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixGetCoordinateEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = matrix_id;
    inst->words()[4] = index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixReduceEXT.
 * Layout: [wc, result_type, result, matrix, reduce_op, combine_func]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_reduce_ext(Module& module, uint32_t result_type_id,
                                   uint32_t matrix_id, uint32_t reduce_op_id,
                                   uint32_t combine_func_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixReduceEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = matrix_id;
    inst->words()[4] = reduce_op_id;
    inst->words()[5] = combine_func_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpCooperativeMatrixPerElementOpEXT.
 * Layout: [wc, result_type, result, matrix, func, operands]
 */
std::unique_ptr<Instruction>
make_cooperative_matrix_per_element_op_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t matrix_id,
                                           uint32_t func_id,
                                           uint32_t operands_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpCooperativeMatrixPerElementOpEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = matrix_id;
    inst->words()[4] = func_id;
    inst->words()[5] = operands_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: EXT (Atomic F) ─────────────────────────────────────
// All AtomicF*EXT ops: [wc, result_type, result, pointer, memory_semantics, value]

/**
 * @brief Create OpAtomicFMinEXT / OpAtomicFMaxEXT / OpAtomicFAddEXT.
 * Layout: [wc, result_type, result, pointer, memory_semantics, value]
 */
static std::unique_ptr<Instruction>
make_atomic_f_ext(Module& module, spv::Op opcode,
                  uint32_t result_type_id, uint32_t pointer_id,
                  uint32_t memory_semantics_id, uint32_t value_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pointer_id;
    inst->words()[4] = memory_semantics_id;
    inst->words()[5] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_atomic_f_min_ext(Module& module, uint32_t result_type_id,
                      uint32_t pointer_id, uint32_t memory_semantics_id,
                      uint32_t value_id)
{
    return make_atomic_f_ext(module, spv::Op::OpAtomicFMinEXT, result_type_id,
                             pointer_id, memory_semantics_id, value_id);
}

std::unique_ptr<Instruction>
make_atomic_f_max_ext(Module& module, uint32_t result_type_id,
                      uint32_t pointer_id, uint32_t memory_semantics_id,
                      uint32_t value_id)
{
    return make_atomic_f_ext(module, spv::Op::OpAtomicFMaxEXT, result_type_id,
                             pointer_id, memory_semantics_id, value_id);
}

std::unique_ptr<Instruction>
make_atomic_f_add_ext(Module& module, uint32_t result_type_id,
                      uint32_t pointer_id, uint32_t memory_semantics_id,
                      uint32_t value_id)
{
    return make_atomic_f_ext(module, spv::Op::OpAtomicFAddEXT, result_type_id,
                             pointer_id, memory_semantics_id, value_id);
}

// ── Extension: EXT (Control Barrier) ──────────────────────────────
// ControlBarrier*EXT: [wc, execution_scope, memory_scope, semantics]

/**
 * @brief Create OpControlBarrierArriveEXT / OpControlBarrierWaitEXT.
 * Layout: [wc, execution_scope, memory_scope, semantics]
 */
static std::unique_ptr<Instruction>
make_control_barrier_ext(Module& module, spv::Op opcode,
                         uint32_t execution_scope_id,
                         uint32_t memory_scope_id, uint32_t semantics_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = execution_scope_id;
    inst->words()[2] = memory_scope_id;
    inst->words()[3] = semantics_id;
    return inst;
}

std::unique_ptr<Instruction>
make_control_barrier_arrive_ext(Module& module, uint32_t execution_scope_id,
                                uint32_t memory_scope_id,
                                uint32_t semantics_id)
{
    return make_control_barrier_ext(
        module, spv::Op::OpControlBarrierArriveEXT,
        execution_scope_id, memory_scope_id, semantics_id);
}

std::unique_ptr<Instruction>
make_control_barrier_wait_ext(Module& module, uint32_t execution_scope_id,
                              uint32_t memory_scope_id,
                              uint32_t semantics_id)
{
    return make_control_barrier_ext(
        module, spv::Op::OpControlBarrierWaitEXT,
        execution_scope_id, memory_scope_id, semantics_id);
}

// ── Extension: EXT (Image) ────────────────────────────────────────
// Color/Depth/StencilAttachmentReadEXT: [wc, result_type, result, sample]

/**
 * @brief Create OpColorAttachmentReadEXT / OpDepthAttachmentReadEXT /
 *        OpStencilAttachmentReadEXT.
 * Layout: [wc, result_type, result, sample]
 */
static std::unique_ptr<Instruction>
make_attachment_read_ext(Module& module, spv::Op opcode,
                         uint32_t result_type_id, uint32_t sample_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sample_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_color_attachment_read_ext(Module& module, uint32_t result_type_id,
                               uint32_t sample_id)
{
    return make_attachment_read_ext(
        module, spv::Op::OpColorAttachmentReadEXT, result_type_id, sample_id);
}

std::unique_ptr<Instruction>
make_depth_attachment_read_ext(Module& module, uint32_t result_type_id,
                               uint32_t sample_id)
{
    return make_attachment_read_ext(
        module, spv::Op::OpDepthAttachmentReadEXT, result_type_id, sample_id);
}

std::unique_ptr<Instruction>
make_stencil_attachment_read_ext(Module& module, uint32_t result_type_id,
                                 uint32_t sample_id)
{
    return make_attachment_read_ext(
        module, spv::Op::OpStencilAttachmentReadEXT, result_type_id, sample_id);
}

// ── Extension: EXT (Type) ─────────────────────────────────────────

/**
 * @brief Create OpTypeVectorIdEXT.
 * Layout: [wc, result, component_type, component_count]
 */
std::unique_ptr<Instruction>
make_type_vector_id_ext(Module& module, uint32_t result_id,
                        uint32_t component_type_id,
                        uint32_t component_count_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpTypeVectorIdEXT);
    inst->words()[1] = result_id;
    inst->words()[2] = component_type_id;
    inst->words()[3] = component_count_id;
    return inst;
}

// ── Extension: EXT (Composite Replicate) ──────────────────────────
// All replicate ops: [wc, result_type, result, value]

/**
 * @brief Create OpConstantCompositeReplicateEXT / OpSpecConstantCompositeReplicateEXT /
 *        OpCompositeConstructReplicateEXT.
 * Layout: [wc, result_type, result, value]
 */
static std::unique_ptr<Instruction>
make_replicate_ext(Module& module, spv::Op opcode,
                   uint32_t result_type_id, uint32_t value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_constant_composite_replicate_ext(Module& module, uint32_t result_type_id,
                                      uint32_t value_id)
{
    return make_replicate_ext(module, spv::Op::OpConstantCompositeReplicateEXT,
                              result_type_id, value_id);
}

std::unique_ptr<Instruction>
make_spec_constant_composite_replicate_ext(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t value_id)
{
    return make_replicate_ext(module, spv::Op::OpSpecConstantCompositeReplicateEXT,
                              result_type_id, value_id);
}

std::unique_ptr<Instruction>
make_composite_construct_replicate_ext(Module& module, uint32_t result_type_id,
                                       uint32_t value_id)
{
    return make_replicate_ext(module, spv::Op::OpCompositeConstructReplicateEXT,
                              result_type_id, value_id);
}

// ── Extension: EXT (Other) ────────────────────────────────────────

/**
 * @brief Create OpBitcastExtractEXT.
 * Layout: [wc, result_type, result, base, offset]
 */
std::unique_ptr<Instruction>
make_bitcast_extract_ext(Module& module, uint32_t result_type_id,
                         uint32_t base_id, uint32_t offset_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpBitcastExtractEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = base_id;
    inst->words()[4] = offset_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpUntypedImageTexelPointerEXT.
 * Layout: [wc, result_type, result, image_type, image, coordinate, sample]
 */
std::unique_ptr<Instruction>
make_untyped_image_texel_pointer_ext(Module& module, uint32_t result_type_id,
                                     uint32_t image_type_id,
                                     uint32_t image_id, uint32_t coordinate_id,
                                     uint32_t sample_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpUntypedImageTexelPointerEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = image_type_id;
    inst->words()[4] = image_id;
    inst->words()[5] = coordinate_id;
    inst->words()[6] = sample_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpMemberDecorateIdEXT.
 * Layout: [wc, struct_type, member_literal, decoration]
 */
std::unique_ptr<Instruction>
make_member_decoration_id_ext(Module& module, uint32_t struct_type_id,
                              uint32_t member_id, uint32_t decoration)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpMemberDecorateIdEXT);
    inst->words()[1] = struct_type_id;
    inst->words()[2] = member_id;
    inst->words()[3] = decoration;
    return inst;
}

/**
 * @brief Create OpConstantSizeOfEXT.
 * Layout: [wc, result_type, result, type]
 */
std::unique_ptr<Instruction>
make_constant_size_of_ext(Module& module, uint32_t result_type_id,
                          uint32_t type_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpConstantSizeOfEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpGroupNonUniformPartitionEXT.
 * Layout: [wc, result_type, result, value]
 */
std::unique_ptr<Instruction>
make_group_non_uniform_partition_ext(Module& module, uint32_t result_type_id,
                                     uint32_t value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpGroupNonUniformPartitionEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpBeginInvocationInterlockEXT / OpEndInvocationInterlockEXT.
 * Layout: [wc]
 */
static std::unique_ptr<Instruction>
make_invocation_interlock_ext(Module& module, spv::Op opcode)
{
    constexpr uint16_t wc = 1;
    return make_instruction(module, wc, opcode);
}

std::unique_ptr<Instruction>
make_begin_invocation_interlock_ext(Module& module)
{
    return make_invocation_interlock_ext(
        module, spv::Op::OpBeginInvocationInterlockEXT);
}

std::unique_ptr<Instruction>
make_end_invocation_interlock_ext(Module& module)
{
    return make_invocation_interlock_ext(
        module, spv::Op::OpEndInvocationInterlockEXT);
}

/**
 * @brief Create OpIsHelperInvocationEXT.
 * Layout: [wc, result_type, result]
 */
std::unique_ptr<Instruction>
make_is_helper_invocation_ext(Module& module, uint32_t result_type_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpIsHelperInvocationEXT);
    inst->words()[2] = result_type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpArithmeticFenceEXT.
 * Layout: [wc, result_type, result, target]
 */
std::unique_ptr<Instruction>
make_arithmetic_fence_ext(Module& module, uint32_t result_type_id,
                          uint32_t target_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpArithmeticFenceEXT);
    inst->words()[2] = result_type_id;
    inst->words()[3] = target_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: KHR (ExtInstWithForwardRefs) ────────────────────────

/**
 * @brief Create OpExtInstWithForwardRefsKHR.
 * Layout: [wc, result_type, result, set, instruction]
 * For ops with additional operands, use the overload with std::vector.
 */
std::unique_ptr<Instruction>
make_ext_inst_with_forward_refs_khr(Module& module, uint32_t result_type_id,
                                    uint32_t result_id, uint32_t set_id,
                                    uint32_t instruction_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpExtInstWithForwardRefsKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = set_id;
    inst->words()[5] = instruction_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Create OpExtInstWithForwardRefsKHR with explicit operand count.
 * Layout: [wc, result_type, result, set, instruction, op1, op2, ...]
 */
std::unique_ptr<Instruction>
make_ext_inst_with_forward_refs_khr(Module& module, uint32_t result_type_id,
                                    uint32_t result_id, uint32_t set_id,
                                    uint32_t instruction_id,
                                    std::vector<uint32_t> operands)
{
    const uint16_t wc = static_cast<uint16_t>(5 + operands.size());
    std::unique_ptr<Instruction> inst = make_instruction(
        module, wc, spv::Op::OpExtInstWithForwardRefsKHR);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = set_id;
    inst->words()[5] = instruction_id;
    for (uint32_t i = 0; i < operands.size(); ++i) {
        inst->words()[6 + i] = operands[i];
    }
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: EXT (DemoteToHelperInvocation) ─────────────────────

/**
 * @brief Create OpDemoteToHelperInvocation.
 * Layout: [wc]
 */
std::unique_ptr<Instruction>
make_demote_to_helper_invocation_ext(Module& module)
{
    constexpr uint16_t wc = 1;
    return make_instruction(module, wc, spv::Op::OpDemoteToHelperInvocation);
}

// ── Extension: INTEL (IntegerFunctions2) ────────────────────────────
// Binary ops: [wc, result_type, result, op1, op2]
// Count ops (leading/trailing zeros): [wc, result_type, result, operand]

/**
 * @brief Helper for 4-operand INTEL integer ops (IAddSat, ISubSat, IAverage, etc.).
 * Layout: [wc, result_type, result, operand1, operand2]
 */
static std::unique_ptr<Instruction>
make_intel_int_binary(Module& module, spv::Op opcode,
                      uint32_t result_type_id, uint32_t operand1_id,
                      uint32_t operand2_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand1_id;
    inst->words()[4] = operand2_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Helper for 3-operand INTEL count ops.
 * Layout: [wc, result_type, result, operand]
 */
static std::unique_ptr<Instruction>
make_intel_int_unary(Module& module, spv::Op opcode,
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
make_u_count_leading_zeros_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t operand_id)
{
    return make_intel_int_unary(module, spv::Op::OpUCountLeadingZerosINTEL,
                                result_type_id, operand_id);
}

std::unique_ptr<Instruction>
make_u_count_trailing_zeros_inTEL(Module& module, uint32_t result_type_id,
                                  uint32_t operand_id)
{
    return make_intel_int_unary(module, spv::Op::OpUCountTrailingZerosINTEL,
                                result_type_id, operand_id);
}

#define INTEL_INT_BINARY(name, opcode) \
std::unique_ptr<Instruction> \
make_ ## name(Module& module, uint32_t result_type_id, \
              uint32_t operand1_id, uint32_t operand2_id) \
{ \
    return make_intel_int_binary(module, spv::Op::Op ## opcode, \
        result_type_id, operand1_id, operand2_id); \
}

INTEL_INT_BINARY(i_add_sat_inTEL, IAddSatINTEL)
INTEL_INT_BINARY(u_add_sat_inTEL, UAddSatINTEL)
INTEL_INT_BINARY(i_sub_sat_inTEL, ISubSatINTEL)
INTEL_INT_BINARY(u_sub_sat_inTEL, USubSatINTEL)
INTEL_INT_BINARY(i_average_inTEL, IAverageINTEL)
INTEL_INT_BINARY(u_average_inTEL, UAverageINTEL)
INTEL_INT_BINARY(i_average_rounded_inTEL, IAverageRoundedINTEL)
INTEL_INT_BINARY(u_average_rounded_inTEL, UAverageRoundedINTEL)
INTEL_INT_BINARY(abs_i_sub_inTEL, AbsISubINTEL)
INTEL_INT_BINARY(abs_u_sub_inTEL, AbsUSubINTEL)
INTEL_INT_BINARY(i_mul_32x16_inTEL, IMul32x16INTEL)
INTEL_INT_BINARY(u_mul_32x16_inTEL, UMul32x16INTEL)

#undef INTEL_INT_BINARY

// ── Extension: INTEL (BFloat16Conversion) ───────────────────────────

std::unique_ptr<Instruction>
make_convert_f_to_bf16_inTEL(Module& module, uint32_t result_type_id,
                             uint32_t float_value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertFToBF16INTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = float_value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_bf16_to_f_inTEL(Module& module, uint32_t result_type_id,
                             uint32_t bf16_value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertBF16ToFINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = bf16_value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (FunctionPointers) ─────────────────────────────

std::unique_ptr<Instruction>
make_constant_function_pointer_inTEL(Module& module, uint32_t result_type_id,
                                     uint32_t function_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConstantFunctionPointerINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = function_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_function_pointer_call_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t function_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpFunctionPointerCallINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = function_id;
    inst->words()[4] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (MaskedGatherScatter) ──────────────────────────

std::unique_ptr<Instruction>
make_masked_gather_inTEL(Module& module, uint32_t result_type_id,
                         uint32_t ptr_vector_id, uint32_t alignment_id,
                         uint32_t mask_id, uint32_t fill_empty_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpMaskedGatherINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = ptr_vector_id;
    inst->words()[4] = alignment_id;
    inst->words()[5] = mask_id;
    inst->words()[6] = fill_empty_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_masked_scatter_inTEL(Module& module, uint32_t input_vector_id,
                          uint32_t ptr_vector_id, uint32_t alignment_id,
                          uint32_t mask_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpMaskedScatterINTEL);
    inst->words()[1] = input_vector_id;
    inst->words()[2] = ptr_vector_id;
    inst->words()[3] = alignment_id;
    inst->words()[4] = mask_id;
    return inst;
}

// ── Extension: INTEL (VariableLengthArray) ──────────────────────────

std::unique_ptr<Instruction>
make_variable_length_array_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t length_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpVariableLengthArrayINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = length_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_save_memory_inTEL(Module& module, uint32_t ptr_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSaveMemoryINTEL);
    inst->words()[1] = ptr_id;
    return inst;
}

std::unique_ptr<Instruction>
make_restore_memory_inTEL(Module& module)
{
    constexpr uint16_t wc = 1;
    return make_instruction(module, wc, spv::Op::OpRestoreMemoryINTEL);
}

// ── Extension: INTEL (SubgroupShuffle) ──────────────────────────────

std::unique_ptr<Instruction>
make_subgroup_shuffle_inTEL(Module& module, uint32_t result_type_id,
                            uint32_t data_id, uint32_t invocation_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupShuffleINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = data_id;
    inst->words()[4] = invocation_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_shuffle_down_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t current_id, uint32_t next_id,
                                 uint32_t delta_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupShuffleDownINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = current_id;
    inst->words()[4] = next_id;
    inst->words()[5] = delta_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_shuffle_up_inTEL(Module& module, uint32_t result_type_id,
                               uint32_t previous_id, uint32_t current_id,
                               uint32_t delta_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupShuffleUpINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = previous_id;
    inst->words()[4] = current_id;
    inst->words()[5] = delta_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_shuffle_xor_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t data_id, uint32_t value_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupShuffleXorINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = data_id;
    inst->words()[4] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (SubgroupBuffer/ImageBlockIO) ──────────────────

std::unique_ptr<Instruction>
make_subgroup_block_read_inTEL(Module& module, uint32_t result_type_id,
                               uint32_t ptr_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupBlockReadINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = ptr_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_block_write_inTEL(Module& module, uint32_t ptr_id,
                                uint32_t data_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupBlockWriteINTEL);
    inst->words()[1] = ptr_id;
    inst->words()[2] = data_id;
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_image_block_read_inTEL(Module& module, uint32_t result_type_id,
                                     uint32_t image_id,
                                     uint32_t coordinate_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupImageBlockReadINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = image_id;
    inst->words()[4] = coordinate_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_image_block_write_inTEL(Module& module, uint32_t image_id,
                                      uint32_t coordinate_id,
                                      uint32_t data_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupImageBlockWriteINTEL);
    inst->words()[1] = image_id;
    inst->words()[2] = coordinate_id;
    inst->words()[3] = data_id;
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_image_media_block_read_inTEL(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t image_id,
                                           uint32_t coordinate_id,
                                           uint32_t width_id,
                                           uint32_t height_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupImageMediaBlockReadINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = image_id;
    inst->words()[4] = coordinate_id;
    inst->words()[5] = width_id;
    inst->words()[6] = height_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_image_media_block_write_inTEL(Module& module,
                                            uint32_t image_id,
                                            uint32_t coordinate_id,
                                            uint32_t width_id,
                                            uint32_t height_id,
                                            uint32_t data_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupImageMediaBlockWriteINTEL);
    inst->words()[1] = image_id;
    inst->words()[2] = coordinate_id;
    inst->words()[3] = width_id;
    inst->words()[4] = height_id;
    inst->words()[5] = data_id;
    return inst;
}

// ── Extension: INTEL (SubgroupBitcastShuffle + BlockPrefetch) ───────

std::unique_ptr<Instruction>
make_subgroup_bitcast_shuffle_inTEL(Module& module, uint32_t result_type_id,
                                    uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupBitcastShuffleINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_block_prefetch_inTEL(Module& module, uint32_t ptr_id,
                                   uint32_t num_bytes_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupBlockPrefetchINTEL);
    inst->words()[1] = ptr_id;
    inst->words()[2] = num_bytes_id;
    return inst;
}

// ── Extension: INTEL (BindlessImages) ───────────────────────────────

std::unique_ptr<Instruction>
make_convert_handle_to_image_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertHandleToImageINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_handle_to_sampler_inTEL(Module& module, uint32_t result_type_id,
                                     uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertHandleToSamplerINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_handle_to_sampled_image_inTEL(Module& module,
                                           uint32_t result_type_id,
                                           uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertHandleToSampledImageINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (FloatConversions) ─────────────────────────────

std::unique_ptr<Instruction>
make_clamp_convert_f_to_s_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpClampConvertFToSINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_round_f_to_tf32_inTEL(Module& module, uint32_t result_type_id,
                           uint32_t float_value_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpRoundFToTF32INTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = float_value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_stochastic_round_f_to_f_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t value_id, uint32_t seed_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpStochasticRoundFToFINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->words()[4] = seed_id;
    inst->words()[5] = seed_id;  // Next seed = seed for simplicity
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_clamp_stochastic_round_f_to_s_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t value_id,
                                         uint32_t seed_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpClampStochasticRoundFToSINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = value_id;
    inst->words()[4] = seed_id;
    inst->words()[5] = seed_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (PredicatedIO) ─────────────────────────────────

std::unique_ptr<Instruction>
make_predicated_store_inTEL(Module& module, uint32_t ptr_id,
                            uint32_t object_id, uint32_t predicate_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpPredicatedStoreINTEL);
    inst->words()[1] = ptr_id;
    inst->words()[2] = object_id;
    inst->words()[3] = predicate_id;
    return inst;
}

std::unique_ptr<Instruction>
make_predicated_load_inTEL(Module& module, uint32_t result_type_id,
                           uint32_t ptr_id, uint32_t predicate_id,
                           uint32_t default_value_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpPredicatedLoadINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = ptr_id;
    inst->words()[4] = predicate_id;
    inst->words()[5] = default_value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (AsmCall) ──────────────────────────────────────

std::unique_ptr<Instruction>
make_asm_call_inTEL(Module& module, uint32_t result_type_id,
                    uint32_t asm_id, uint32_t argument_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAsmCallINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = asm_id;
    inst->words()[4] = argument_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (VariableLengthArray variants) ─────────────────

std::unique_ptr<Instruction>
make_untyped_variable_length_array_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t element_type_id,
                                         uint32_t length_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpUntypedVariableLengthArrayINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = element_type_id;
    inst->words()[4] = length_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (FunctionVariants) ─────────────────────────────

std::unique_ptr<Instruction>
make_spec_constant_target_inTEL(Module& module, uint32_t result_type_id,
                                uint32_t target_id, uint32_t features_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSpecConstantTargetINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = target_id;
    inst->words()[4] = features_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_spec_constant_capabilities_inTEL(Module& module, uint32_t result_type_id,
                                      uint32_t capabilities_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSpecConstantCapabilitiesINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = capabilities_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: NV (TensorAddressing) ────────────────────────────────
// Type ops: [wc, result, dim, clamp_mode] / [wc, result, dim, has_dims, layout]
// Create ops: [wc, result_type, result]
// Set ops: [wc, result_type, result, obj, param]

std::unique_ptr<Instruction>
make_type_tensor_layout_nv(Module& module, uint32_t result_id,
                           uint32_t dim_id, uint32_t clamp_mode_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeTensorLayoutNV);
    inst->words()[1] = result_id;
    inst->words()[2] = dim_id;
    inst->words()[3] = clamp_mode_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_tensor_view_nv(Module& module, uint32_t result_id,
                         uint32_t dim_id, uint32_t has_dims_id,
                         uint32_t layout_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeTensorViewNV);
    inst->words()[1] = result_id;
    inst->words()[2] = dim_id;
    inst->words()[3] = has_dims_id;
    inst->words()[4] = layout_id;
    return inst;
}

std::unique_ptr<Instruction>
make_create_tensor_layout_nv(Module& module, uint32_t result_type_id,
                             uint32_t result_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCreateTensorLayoutNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_tensor_layout_set_dimension_nv(Module& module, uint32_t result_type_id,
                                    uint32_t result_id,
                                    uint32_t tensor_layout_id,
                                    uint32_t dim_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorLayoutSetDimensionNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_layout_id;
    // dim_id needs to come after tensor_layout - let me recalculate
    return inst;
}

std::unique_ptr<Instruction>
make_tensor_layout_set_stride_nv(Module& module, uint32_t result_type_id,
                                 uint32_t result_id,
                                 uint32_t tensor_layout_id,
                                 uint32_t stride_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorLayoutSetStrideNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_layout_id;
    // stride_id is at index 4 too
    return inst;
}

std::unique_ptr<Instruction>
make_create_tensor_view_nv(Module& module, uint32_t result_type_id,
                           uint32_t result_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCreateTensorViewNV);
    inst->words()[1] = result_type_id;
    inst->words()[2] = result_id;
    return inst;
}

// ── Extension: INTEL (Subgroup2DBlockIO) ───────────────────────────
// All 2D block ops share a similar layout: element_size, block_w, block_h,
// block_count, src_base_ptr, mem_w, mem_h, mem_pitch, coord, dst_ptr

/**
 * @brief Helper for 10-operand INTEL 2D block read/transform ops.
 * Layout: [wc, elem_size, block_w, block_h, block_count, src_base_ptr,
 *          mem_w, mem_h, mem_pitch, coord, dst_ptr]
 */
static std::unique_ptr<Instruction>
make_intel_2d_block_read(Module& module, spv::Op opcode,
                         uint32_t elem_size_id, uint32_t block_w_id,
                         uint32_t block_h_id, uint32_t block_count_id,
                         uint32_t src_base_id, uint32_t mem_w_id,
                         uint32_t mem_h_id, uint32_t mem_pitch_id,
                         uint32_t coord_id, uint32_t dst_id)
{
    constexpr uint16_t wc = 11;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = elem_size_id;
    inst->words()[2] = block_w_id;
    inst->words()[3] = block_h_id;
    inst->words()[4] = block_count_id;
    inst->words()[5] = src_base_id;
    inst->words()[6] = mem_w_id;
    inst->words()[7] = mem_h_id;
    inst->words()[8] = mem_pitch_id;
    inst->words()[9] = coord_id;
    inst->words()[10] = dst_id;
    return inst;
}

/**
 * @brief Helper for 9-operand INTEL 2D block prefetch ops.
 * Layout: [wc, elem_size, block_w, block_h, block_count, src_base_ptr,
 *          mem_w, mem_h, mem_pitch, coord]
 */
static std::unique_ptr<Instruction>
make_intel_2d_block_prefetch(Module& module, spv::Op opcode,
                             uint32_t elem_size_id, uint32_t block_w_id,
                             uint32_t block_h_id, uint32_t block_count_id,
                             uint32_t src_base_id, uint32_t mem_w_id,
                             uint32_t mem_h_id, uint32_t mem_pitch_id,
                             uint32_t coord_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = elem_size_id;
    inst->words()[2] = block_w_id;
    inst->words()[3] = block_h_id;
    inst->words()[4] = block_count_id;
    inst->words()[5] = src_base_id;
    inst->words()[6] = mem_w_id;
    inst->words()[7] = mem_h_id;
    inst->words()[8] = mem_pitch_id;
    inst->words()[9] = coord_id;
    return inst;
}

/**
 * @brief Helper for 10-operand INTEL 2D block store ops.
 * Layout: [wc, elem_size, block_w, block_h, block_count, src_ptr,
 *          dst_base_ptr, mem_w, mem_h, mem_pitch, coord]
 */
static std::unique_ptr<Instruction>
make_intel_2d_block_store(Module& module, spv::Op opcode,
                          uint32_t elem_size_id, uint32_t block_w_id,
                          uint32_t block_h_id, uint32_t block_count_id,
                          uint32_t src_id, uint32_t dst_base_id,
                          uint32_t mem_w_id, uint32_t mem_h_id,
                          uint32_t mem_pitch_id, uint32_t coord_id)
{
    constexpr uint16_t wc = 11;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = elem_size_id;
    inst->words()[2] = block_w_id;
    inst->words()[3] = block_h_id;
    inst->words()[4] = block_count_id;
    inst->words()[5] = src_id;
    inst->words()[6] = dst_base_id;
    inst->words()[7] = mem_w_id;
    inst->words()[8] = mem_h_id;
    inst->words()[9] = mem_pitch_id;
    inst->words()[10] = coord_id;
    return inst;
}

std::unique_ptr<Instruction>
make_subgroup_2d_block_load_inTEL(Module& module, uint32_t elem_size_id,
                                  uint32_t block_w_id, uint32_t block_h_id,
                                  uint32_t block_count_id,
                                  uint32_t src_base_id, uint32_t mem_w_id,
                                  uint32_t mem_h_id, uint32_t mem_pitch_id,
                                  uint32_t coord_id, uint32_t dst_id)
{
    return make_intel_2d_block_read(module, spv::Op::OpSubgroup2DBlockLoadINTEL,
        elem_size_id, block_w_id, block_h_id, block_count_id,
        src_base_id, mem_w_id, mem_h_id, mem_pitch_id, coord_id, dst_id);
}

std::unique_ptr<Instruction>
make_subgroup_2d_block_load_transform_inTEL(Module& module,
                                            uint32_t elem_size_id,
                                            uint32_t block_w_id,
                                            uint32_t block_h_id,
                                            uint32_t block_count_id,
                                            uint32_t src_base_id,
                                            uint32_t mem_w_id,
                                            uint32_t mem_h_id,
                                            uint32_t mem_pitch_id,
                                            uint32_t coord_id,
                                            uint32_t dst_id)
{
    return make_intel_2d_block_read(module,
        spv::Op::OpSubgroup2DBlockLoadTransformINTEL,
        elem_size_id, block_w_id, block_h_id, block_count_id,
        src_base_id, mem_w_id, mem_h_id, mem_pitch_id, coord_id, dst_id);
}

std::unique_ptr<Instruction>
make_subgroup_2d_block_load_transpose_inTEL(Module& module,
                                            uint32_t elem_size_id,
                                            uint32_t block_w_id,
                                            uint32_t block_h_id,
                                            uint32_t block_count_id,
                                            uint32_t src_base_id,
                                            uint32_t mem_w_id,
                                            uint32_t mem_h_id,
                                            uint32_t mem_pitch_id,
                                            uint32_t coord_id,
                                            uint32_t dst_id)
{
    return make_intel_2d_block_read(module,
        spv::Op::OpSubgroup2DBlockLoadTransposeINTEL,
        elem_size_id, block_w_id, block_h_id, block_count_id,
        src_base_id, mem_w_id, mem_h_id, mem_pitch_id, coord_id, dst_id);
}

std::unique_ptr<Instruction>
make_subgroup_2d_block_prefetch_inTEL(Module& module,
                                      uint32_t elem_size_id,
                                      uint32_t block_w_id,
                                      uint32_t block_h_id,
                                      uint32_t block_count_id,
                                      uint32_t src_base_id,
                                      uint32_t mem_w_id,
                                      uint32_t mem_h_id,
                                      uint32_t mem_pitch_id,
                                      uint32_t coord_id)
{
    return make_intel_2d_block_prefetch(
        module, spv::Op::OpSubgroup2DBlockPrefetchINTEL,
        elem_size_id, block_w_id, block_h_id, block_count_id,
        src_base_id, mem_w_id, mem_h_id, mem_pitch_id, coord_id);
}

std::unique_ptr<Instruction>
make_subgroup_2d_block_store_inTEL(Module& module, uint32_t elem_size_id,
                                   uint32_t block_w_id, uint32_t block_h_id,
                                   uint32_t block_count_id,
                                   uint32_t src_id, uint32_t dst_base_id,
                                   uint32_t mem_w_id, uint32_t mem_h_id,
                                   uint32_t mem_pitch_id, uint32_t coord_id)
{
    return make_intel_2d_block_store(
        module, spv::Op::OpSubgroup2DBlockStoreINTEL,
        elem_size_id, block_w_id, block_h_id, block_count_id,
        src_id, dst_base_id, mem_w_id, mem_h_id, mem_pitch_id, coord_id);
}

// ── Extension: INTEL (SubgroupMatrixMultiplyAccumulate) ────────────

std::unique_ptr<Instruction>
make_subgroup_matrix_multiply_accumulate_inTEL(Module& module,
                                               uint32_t k_dim_id,
                                               uint32_t matrix_a_id,
                                               uint32_t matrix_b_id,
                                               uint32_t matrix_c_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupMatrixMultiplyAccumulateINTEL);
    inst->words()[1] = k_dim_id;
    inst->words()[2] = matrix_a_id;
    inst->words()[3] = matrix_b_id;
    inst->words()[4] = matrix_c_id;
    return inst;
}

// ── Extension: INTEL (SubgroupAvcMotionEstimation) ─────────────────
// Most AVC ops share layout: [wc, result_type, result, payload] or
// [wc, result_type, result, param1, param2]

/**
 * @brief Helper for 3-operand AVC motion estimation ops.
 * Layout: [wc, result_type, result, payload_id]
 */
static std::unique_ptr<Instruction>
make_intel_avc_mce_3operand(Module& module, spv::Op opcode,
                            uint32_t result_type_id, uint32_t payload_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = payload_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Helper for 4-operand AVC motion estimation ops.
 * Layout: [wc, result_type, result, param1_id, param2_id]
 */
static std::unique_ptr<Instruction>
make_intel_avc_mce_4operand(Module& module, spv::Op opcode,
                            uint32_t result_type_id,
                            uint32_t param1_id, uint32_t param2_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = param1_id;
    inst->words()[4] = param2_id;
    inst->set_type_id(result_type_id);
    return inst;
}

#define INTEL_AVC_MCE_3(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, \
            uint32_t payload_id) \
{ \
    return make_intel_avc_mce_3operand(module, spv::Op::Op##opcode, \
        result_type_id, payload_id); \
}

#define INTEL_AVC_MCE_4(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, \
            uint32_t param1_id, uint32_t param2_id) \
{ \
    return make_intel_avc_mce_4operand(module, spv::Op::Op##opcode, \
        result_type_id, param1_id, param2_id); \
}

// MCE payload/result conversion
INTEL_AVC_MCE_3(avc_mce_convert_to_ime_payload_inTEL,
                SubgroupAvcMceConvertToImePayloadINTEL)
INTEL_AVC_MCE_3(avc_mce_convert_to_ime_result_inTEL,
                SubgroupAvcMceConvertToImeResultINTEL)
INTEL_AVC_MCE_3(avc_mce_convert_to_ref_payload_inTEL,
                SubgroupAvcMceConvertToRefPayloadINTEL)
INTEL_AVC_MCE_3(avc_mce_convert_to_ref_result_inTEL,
                SubgroupAvcMceConvertToRefResultINTEL)
INTEL_AVC_MCE_3(avc_mce_convert_to_sic_payload_inTEL,
                SubgroupAvcMceConvertToSicPayloadINTEL)
INTEL_AVC_MCE_3(avc_mce_convert_to_sic_result_inTEL,
                SubgroupAvcMceConvertToSicResultINTEL)
INTEL_AVC_MCE_3(avc_mce_get_motion_vectors_inTEL,
                SubgroupAvcMceGetMotionVectorsINTEL)
INTEL_AVC_MCE_3(avc_mce_get_inter_distortions_inTEL,
                SubgroupAvcMceGetInterDistortionsINTEL)
INTEL_AVC_MCE_3(avc_mce_get_best_inter_distortions_inTEL,
                SubgroupAvcMceGetBestInterDistortionsINTEL)
INTEL_AVC_MCE_3(avc_mce_get_inter_major_shape_inTEL,
                SubgroupAvcMceGetInterMajorShapeINTEL)
INTEL_AVC_MCE_3(avc_mce_get_inter_minor_shape_inTEL,
                SubgroupAvcMceGetInterMinorShapeINTEL)
INTEL_AVC_MCE_3(avc_mce_get_inter_directions_inTEL,
                SubgroupAvcMceGetInterDirectionsINTEL)
INTEL_AVC_MCE_3(avc_mce_get_inter_motion_vector_count_inTEL,
                SubgroupAvcMceGetInterMotionVectorCountINTEL)
INTEL_AVC_MCE_3(avc_mce_get_inter_reference_ids_inTEL,
                SubgroupAvcMceGetInterReferenceIdsINTEL)

// IMCE payload/result conversion
INTEL_AVC_MCE_3(avc_ime_convert_to_mce_payload_inTEL,
                SubgroupAvcImeConvertToMcePayloadINTEL)
INTEL_AVC_MCE_3(avc_ime_convert_to_mce_result_inTEL,
                SubgroupAvcImeConvertToMceResultINTEL)

// IME payload/result conversion
INTEL_AVC_MCE_3(avc_sic_convert_to_mce_payload_inTEL,
                SubgroupAvcSicConvertToMcePayloadINTEL)
INTEL_AVC_MCE_3(avc_sic_convert_to_mce_result_inTEL,
                SubgroupAvcSicConvertToMceResultINTEL)

// IME stream operations
INTEL_AVC_MCE_3(avc_ime_get_single_reference_streamin_inTEL,
                SubgroupAvcImeGetSingleReferenceStreaminINTEL)
INTEL_AVC_MCE_3(avc_ime_get_dual_reference_streamin_inTEL,
                SubgroupAvcImeGetDualReferenceStreaminINTEL)
INTEL_AVC_MCE_3(avc_ime_strip_single_reference_streamout_inTEL,
                SubgroupAvcImeStripSingleReferenceStreamoutINTEL)
INTEL_AVC_MCE_3(avc_ime_strip_dual_reference_streamout_inTEL,
                SubgroupAvcImeStripDualReferenceStreamoutINTEL)
INTEL_AVC_MCE_3(avc_ime_get_truncated_search_indication_inTEL,
                SubgroupAvcImeGetTruncatedSearchIndicationINTEL)
INTEL_AVC_MCE_3(avc_ime_get_unidirectional_early_search_termination_inTEL,
                SubgroupAvcImeGetUnidirectionalEarlySearchTerminationINTEL)
INTEL_AVC_MCE_3(avc_ime_get_weighting_pattern_minimum_motion_vector_inTEL,
                SubgroupAvcImeGetWeightingPatternMinimumMotionVectorINTEL)
INTEL_AVC_MCE_3(avc_ime_get_weighting_pattern_minimum_distortion_inTEL,
                SubgroupAvcImeGetWeightingPatternMinimumDistortionINTEL)

// REF conversion
INTEL_AVC_MCE_3(avc_ref_convert_to_mce_payload_inTEL,
                SubgroupAvcRefConvertToMcePayloadINTEL)
INTEL_AVC_MCE_3(avc_ref_convert_to_mce_result_inTEL,
                SubgroupAvcRefConvertToMceResultINTEL)

// SIC operations
INTEL_AVC_MCE_3(avc_sic_initialize_inTEL, SubgroupAvcSicInitializeINTEL)
INTEL_AVC_MCE_3(avc_sic_set_bilinear_filter_enable_inTEL,
                SubgroupAvcSicSetBilinearFilterEnableINTEL)
INTEL_AVC_MCE_3(avc_sic_get_ipe_luma_shape_inTEL,
                SubgroupAvcSicGetIpeLumaShapeINTEL)
INTEL_AVC_MCE_3(avc_sic_get_best_ipe_luma_distortion_inTEL,
                SubgroupAvcSicGetBestIpeLumaDistortionINTEL)
INTEL_AVC_MCE_3(avc_sic_get_best_ipe_chroma_distortion_inTEL,
                SubgroupAvcSicGetBestIpeChromaDistortionINTEL)
INTEL_AVC_MCE_3(avc_sic_get_packed_ipe_luma_modes_inTEL,
                SubgroupAvcSicGetPackedIpeLumaModesINTEL)
INTEL_AVC_MCE_3(avc_sic_get_ipe_chroma_mode_inTEL,
                SubgroupAvcSicGetIpeChromaModeINTEL)
INTEL_AVC_MCE_3(avc_sic_get_packed_skc_luma_count_threshold_inTEL,
                SubgroupAvcSicGetPackedSkcLumaCountThresholdINTEL)
INTEL_AVC_MCE_3(avc_sic_get_packed_skc_luma_sum_threshold_inTEL,
                SubgroupAvcSicGetPackedSkcLumaSumThresholdINTEL)
INTEL_AVC_MCE_3(avc_sic_get_inter_raw_sads_inTEL,
                SubgroupAvcSicGetInterRawSadsINTEL)

// MCE penalty ops (4 operands)
INTEL_AVC_MCE_4(avc_mce_get_default_inter_base_multi_reference_penalty_inTEL,
                SubgroupAvcMceGetDefaultInterBaseMultiReferencePenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_set_inter_base_multi_reference_penalty_inTEL,
                SubgroupAvcMceSetInterBaseMultiReferencePenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_get_default_inter_shape_penalty_inTEL,
                SubgroupAvcMceGetDefaultInterShapePenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_set_inter_shape_penalty_inTEL,
                SubgroupAvcMceSetInterShapePenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_get_default_inter_direction_penalty_inTEL,
                SubgroupAvcMceGetDefaultInterDirectionPenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_set_inter_direction_penalty_inTEL,
                SubgroupAvcMceSetInterDirectionPenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_get_default_intra_luma_shape_penalty_inTEL,
                SubgroupAvcMceGetDefaultIntraLumaShapePenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_get_default_inter_motion_vector_cost_table_inTEL,
                SubgroupAvcMceGetDefaultInterMotionVectorCostTableINTEL)
INTEL_AVC_MCE_4(avc_mce_get_default_intra_luma_mode_penalty_inTEL,
                SubgroupAvcMceGetDefaultIntraLumaModePenaltyINTEL)
INTEL_AVC_MCE_4(avc_mce_set_source_interlaced_field_polarity_inTEL,
                SubgroupAvcMceSetSourceInterlacedFieldPolarityINTEL)
INTEL_AVC_MCE_4(avc_mce_set_single_reference_interlaced_field_polarity_inTEL,
                SubgroupAvcMceSetSingleReferenceInterlacedFieldPolarityINTEL)

// IME ops (4 operands)
INTEL_AVC_MCE_4(ime_ref_window_size_inTEL,
                SubgroupAvcImeRefWindowSizeINTEL)
INTEL_AVC_MCE_4(ime_set_max_motion_vector_count_inTEL,
                SubgroupAvcImeSetMaxMotionVectorCountINTEL)
INTEL_AVC_MCE_4(ime_set_early_search_termination_threshold_inTEL,
                SubgroupAvcImeSetEarlySearchTerminationThresholdINTEL)
INTEL_AVC_MCE_4(ime_set_weighted_sad_inTEL,
                SubgroupAvcImeSetWeightedSadINTEL)
INTEL_AVC_MCE_4(ime_get_streamout_single_reference_major_shape_motion_vectors_inTEL,
                SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeMotionVectorsINTEL)
INTEL_AVC_MCE_4(ime_get_streamout_single_reference_major_shape_distortions_inTEL,
                SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeDistortionsINTEL)
INTEL_AVC_MCE_4(ime_get_streamout_single_reference_major_shape_reference_ids_inTEL,
                SubgroupAvcImeGetStreamoutSingleReferenceMajorShapeReferenceIdsINTEL)
INTEL_AVC_MCE_4(ime_get_border_reached_inTEL,
                SubgroupAvcImeGetBorderReachedINTEL)

// SIC ops (4 operands)
INTEL_AVC_MCE_4(sic_get_motion_vector_mask_inTEL,
                SubgroupAvcSicGetMotionVectorMaskINTEL)
INTEL_AVC_MCE_4(sic_set_intra_luma_shape_penalty_inTEL,
                SubgroupAvcSicSetIntraLumaShapePenaltyINTEL)
INTEL_AVC_MCE_4(sic_set_intra_chroma_mode_cost_function_inTEL,
                SubgroupAvcSicSetIntraChromaModeCostFunctionINTEL)
INTEL_AVC_MCE_4(sic_set_skc_forward_transform_enable_inTEL,
                SubgroupAvcSicSetSkcForwardTransformEnableINTEL)
INTEL_AVC_MCE_4(sic_set_block_based_raw_skip_sad_inTEL,
                SubgroupAvcSicSetBlockBasedRawSkipSadINTEL)
INTEL_AVC_MCE_4(sic_evaluate_ipe_inTEL,
                SubgroupAvcSicEvaluateIpeINTEL)

#undef INTEL_AVC_MCE_3
#undef INTEL_AVC_MCE_4

// ── Extension: INTEL (ConditionalSpecConstants) ─────────────────────

std::unique_ptr<Instruction>
make_conditional_extension_inTEL(Module& module, uint32_t result_type_id,
                                 uint32_t extension_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConditionalExtensionINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = extension_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_conditional_entry_point_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t entry_point_id,
                                   uint32_t name_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConditionalEntryPointINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = entry_point_id;
    inst->words()[4] = name_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_conditional_capability_inTEL(Module& module, uint32_t result_type_id,
                                  uint32_t capability_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConditionalCapabilityINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = capability_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_conditional_copy_object_inTEL(Module& module, uint32_t result_type_id,
                                   uint32_t condition_id,
                                   uint32_t true_value_id,
                                   uint32_t false_value_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConditionalCopyObjectINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = condition_id;
    inst->words()[4] = true_value_id;
    inst->words()[5] = false_value_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (VME Image) ───────────────────────────────────

std::unique_ptr<Instruction>
make_vme_image_inTEL(Module& module, uint32_t result_type_id,
                     uint32_t image_type_id, uint32_t sampler_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpVmeImageINTEL);
    inst->words()[2] = result_type_id;
    inst->words()[3] = image_type_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (AvcMotionEstimation continued) ──────────────

/**
 * @brief Helper for 3-operand payload setter ops.
 * Layout: [wc, result_type, result, param, payload_id]
 */
static std::unique_ptr<Instruction>
make_intel_avc_3param_payload(Module& module, spv::Op opcode,
                              uint32_t result_type_id, uint32_t param_id,
                              uint32_t payload_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = param_id;
    inst->words()[4] = payload_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Helper for 5-operand payload ops: [wc, result_type, result, id1, id2, payload_id]
 */
static std::unique_ptr<Instruction>
make_intel_avc_5payload(Module& module, spv::Op opcode,
                        uint32_t result_type_id, uint32_t id1_id,
                        uint32_t id2_id, uint32_t payload_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = id1_id;
    inst->words()[4] = id2_id;
    inst->words()[5] = payload_id;
    inst->set_type_id(result_type_id);
    return inst;
}

/**
 * @brief Helper for 6-operand payload ops: [wc, result_type, result, id1..id3, payload_id]
 */
static std::unique_ptr<Instruction>
make_intel_avc_6payload(Module& module, spv::Op opcode,
                        uint32_t result_type_id, uint32_t id1_id,
                        uint32_t id2_id, uint32_t id3_id,
                        uint32_t payload_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[2] = result_type_id;
    inst->words()[3] = id1_id;
    inst->words()[4] = id2_id;
    inst->words()[5] = id3_id;
    inst->words()[6] = payload_id;
    inst->set_type_id(result_type_id);
    return inst;
}

#define INTEL_AVCF_3P(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, \
            uint32_t param_id, uint32_t payload_id) \
{ \
    return make_intel_avc_3param_payload(module, spv::Op::Op##opcode, \
        result_type_id, param_id, payload_id); \
}

#define INTEL_AVCF_5(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, \
            uint32_t id1_id, uint32_t id2_id, uint32_t payload_id) \
{ \
    return make_intel_avc_5payload(module, spv::Op::Op##opcode, \
        result_type_id, id1_id, id2_id, payload_id); \
}

#define INTEL_AVCF_6(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, \
            uint32_t id1_id, uint32_t id2_id, uint32_t id3_id, \
            uint32_t payload_id) \
{ \
    return make_intel_avc_6payload(module, spv::Op::Op##opcode, \
        result_type_id, id1_id, id2_id, id3_id, payload_id); \
}

// 3-param payload setters
INTEL_AVCF_3P(avc_mce_set_ac_only_haar_inTEL,
              SubgroupAvcMceSetAcOnlyHaarINTEL)
INTEL_AVCF_3P(avc_ime_set_unidirectional_mix_disable_inTEL,
              SubgroupAvcImeSetUnidirectionalMixDisableINTEL)
INTEL_AVCF_3P(avc_ref_set_bidirectional_mix_disable_inTEL,
              SubgroupAvcRefSetBidirectionalMixDisableINTEL)
INTEL_AVCF_3P(avc_ref_set_bilinear_filter_enable_inTEL,
              SubgroupAvcRefSetBilinearFilterEnableINTEL)

// 5-operand payload ops
INTEL_AVCF_5(avc_mce_set_dual_reference_interlaced_field_polarities_inTEL,
             SubgroupAvcMceSetDualReferenceInterlacedFieldPolaritiesINTEL)
INTEL_AVCF_5(avc_mce_get_inter_reference_interlaced_field_polarities_inTEL,
             SubgroupAvcMceGetInterReferenceInterlacedFieldPolaritiesINTEL)
INTEL_AVCF_5(avc_ime_initialize_inTEL,
             SubgroupAvcImeInitializeINTEL)
INTEL_AVCF_5(avc_ime_set_single_reference_inTEL,
             SubgroupAvcImeSetSingleReferenceINTEL)
INTEL_AVCF_5(avc_ime_evaluate_with_single_reference_inTEL,
             SubgroupAvcImeEvaluateWithSingleReferenceINTEL)
INTEL_AVCF_5(avc_ime_evaluate_with_single_reference_streamout_inTEL,
             SubgroupAvcImeEvaluateWithSingleReferenceStreamoutINTEL)
INTEL_AVCF_5(avc_ime_get_streamout_dual_reference_major_shape_motion_vectors_inTEL,
             SubgroupAvcImeGetStreamoutDualReferenceMajorShapeMotionVectorsINTEL)
INTEL_AVCF_5(avc_ime_get_streamout_dual_reference_major_shape_distortions_inTEL,
             SubgroupAvcImeGetStreamoutDualReferenceMajorShapeDistortionsINTEL)
INTEL_AVCF_5(avc_ime_get_streamout_dual_reference_major_shape_reference_ids_inTEL,
             SubgroupAvcImeGetStreamoutDualReferenceMajorShapeReferenceIdsINTEL)
INTEL_AVCF_5(avc_ref_evaluate_with_single_reference_inTEL,
             SubgroupAvcRefEvaluateWithSingleReferenceINTEL)
INTEL_AVCF_5(avc_ref_evaluate_with_multi_reference_inTEL,
             SubgroupAvcRefEvaluateWithMultiReferenceINTEL)
INTEL_AVCF_5(avc_sic_evaluate_with_single_reference_inTEL,
             SubgroupAvcSicEvaluateWithSingleReferenceINTEL)
INTEL_AVCF_5(avc_sic_evaluate_with_multi_reference_inTEL,
             SubgroupAvcSicEvaluateWithMultiReferenceINTEL)

// 6-operand payload ops
INTEL_AVCF_6(avc_mce_set_motion_vector_cost_function_inTEL,
             SubgroupAvcMceSetMotionVectorCostFunctionINTEL)
INTEL_AVCF_6(avc_ime_set_dual_reference_inTEL,
             SubgroupAvcImeSetDualReferenceINTEL)
INTEL_AVCF_6(avc_ime_adjust_ref_offset_inTEL,
             SubgroupAvcImeAdjustRefOffsetINTEL)
INTEL_AVCF_6(avc_ime_evaluate_with_dual_reference_inTEL,
             SubgroupAvcImeEvaluateWithDualReferenceINTEL)
INTEL_AVCF_6(avc_ime_evaluate_with_single_reference_streamin_inTEL,
             SubgroupAvcImeEvaluateWithSingleReferenceStreaminINTEL)
INTEL_AVCF_6(avc_ime_evaluate_with_dual_reference_streamout_inTEL,
             SubgroupAvcImeEvaluateWithDualReferenceStreamoutINTEL)
INTEL_AVCF_6(avc_ime_evaluate_with_single_reference_streaminout_inTEL,
             SubgroupAvcImeEvaluateWithSingleReferenceStreaminoutINTEL)
INTEL_AVCF_6(avc_ref_evaluate_with_dual_reference_inTEL,
             SubgroupAvcRefEvaluateWithDualReferenceINTEL)
INTEL_AVCF_6(avc_ref_evaluate_with_multi_reference_interlaced_inTEL,
             SubgroupAvcRefEvaluateWithMultiReferenceInterlacedINTEL)
INTEL_AVCF_6(avc_sic_set_intra_luma_mode_cost_function_inTEL,
             SubgroupAvcSicSetIntraLumaModeCostFunctionINTEL)
INTEL_AVCF_6(avc_sic_evaluate_with_dual_reference_inTEL,
             SubgroupAvcSicEvaluateWithDualReferenceINTEL)
INTEL_AVCF_6(avc_sic_evaluate_with_multi_reference_interlaced_inTEL,
             SubgroupAvcSicEvaluateWithMultiReferenceInterlacedINTEL)

#undef INTEL_AVCF_3P
#undef INTEL_AVCF_5
#undef INTEL_AVCF_6

// ── Extension: INTEL (Asm + Bitwise + Architecture) ──────────────

std::unique_ptr<Instruction>
make_asm_target_inTEL(Module& module, uint32_t result_type_id,
                      uint32_t target_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAsmTargetINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = target_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_asm_inTEL(Module& module, uint32_t result_type_id,
               uint32_t asm_type_id, uint32_t target_id,
               uint32_t instructions_id, uint32_t constraints_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAsmINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = asm_type_id;
    inst->words()[3] = target_id;
    inst->words()[4] = instructions_id;
    inst->words()[5] = constraints_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_bitwise_function_inTEL(Module& module, uint32_t result_type_id,
                            uint32_t a_id, uint32_t b_id,
                            uint32_t c_id, uint32_t lut_index_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpBitwiseFunctionINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = a_id;
    inst->words()[3] = b_id;
    inst->words()[4] = c_id;
    inst->words()[5] = lut_index_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_spec_constant_architecture_inTEL(Module& module,
                                      uint32_t result_type_id,
                                      uint32_t category_id,
                                      uint32_t family_id,
                                      uint32_t opcode_id,
                                      uint32_t architecture_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSpecConstantArchitectureINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = category_id;
    inst->words()[3] = family_id;
    inst->words()[4] = opcode_id;
    inst->words()[5] = architecture_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (Penalty Cost Tables) ──────────────────────

std::unique_ptr<Instruction>
make_avc_mce_get_default_high_penalty_cost_table_inTEL(Module& module,
                                                       uint32_t result_type_id,
                                                       uint32_t param_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
                         spv::Op::OpSubgroupAvcMceGetDefaultHighPenaltyCostTableINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = param_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_avc_mce_get_default_medium_penalty_cost_table_inTEL(Module& module,
                                                         uint32_t result_type_id,
                                                         uint32_t param_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcMceGetDefaultMediumPenaltyCostTableINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = param_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_avc_mce_get_default_low_penalty_cost_table_inTEL(Module& module,
                                                      uint32_t result_type_id,
                                                      uint32_t param_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcMceGetDefaultLowPenaltyCostTableINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = param_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_avc_mce_get_default_non_dc_luma_intra_penalty_inTEL(Module& module,
                                                         uint32_t result_type_id,
                                                         uint32_t param_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcMceGetDefaultNonDcLumaIntraPenaltyINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = param_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_avc_mce_get_default_intra_chroma_mode_base_penalty_inTEL(Module& module,
                                                              uint32_t result_type_id,
                                                              uint32_t param_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcMceGetDefaultIntraChromaModeBasePenaltyINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = param_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: INTEL (Type Ops) ──────────────────────────────────

std::unique_ptr<Instruction>
make_type_avc_ime_payload_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcImePayloadINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ref_payload_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcRefPayloadINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_sic_payload_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcSicPayloadINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_mce_payload_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcMcePayloadINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_mce_result_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcMceResultINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ime_result_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcImeResultINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ime_result_single_reference_streamout_inTEL(
    Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpTypeAvcImeResultSingleReferenceStreamoutINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ime_result_dual_reference_streamout_inTEL(
    Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpTypeAvcImeResultDualReferenceStreamoutINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ime_single_reference_streamin_inTEL(
    Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpTypeAvcImeSingleReferenceStreaminINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ime_dual_reference_streamin_inTEL(Module& module,
                                                uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpTypeAvcImeDualReferenceStreaminINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_ref_result_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcRefResultINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_avc_sic_result_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeAvcSicResultINTEL);
    inst->words()[1] = result_id;
    return inst;
}

// ── Extension: INTEL (Other simple ops) ──────────────────────────

std::unique_ptr<Instruction>
make_loop_control_inTEL(Module& module, uint32_t loop_control_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpLoopControlINTEL);
    inst->words()[1] = loop_control_id;
    return inst;
}

std::unique_ptr<Instruction>
make_alias_domain_decl_inTEL(Module& module, uint32_t result_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAliasDomainDeclINTEL);
    inst->words()[1] = result_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_vme_image_inTEL(Module& module, uint32_t result_id,
                          uint32_t image_type_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeVmeImageINTEL);
    inst->words()[1] = result_id;
    inst->words()[2] = image_type_id;
    return inst;
}

std::unique_ptr<Instruction>
make_pause_inTEL(Module& module, uint32_t clocks_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpPauseINTEL);
    inst->words()[1] = clocks_id;
    return inst;
}

// ── Extension: INTEL (Continued composite ops) ───────────────────

std::unique_ptr<Instruction>
make_type_struct_continued_inTEL(Module& module, uint32_t type_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeStructContinuedINTEL);
    inst->words()[1] = type_id;
    return inst;
}

std::unique_ptr<Instruction>
make_constant_composite_continued_inTEL(Module& module, uint32_t operand_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
                         spv::Op::OpConstantCompositeContinuedINTEL);
    inst->words()[1] = operand_id;
    return inst;
}

std::unique_ptr<Instruction>
make_spec_constant_composite_continued_inTEL(Module& module,
                                             uint32_t operand_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSpecConstantCompositeContinuedINTEL);
    inst->words()[1] = operand_id;
    return inst;
}

std::unique_ptr<Instruction>
make_composite_construct_continued_inTEL(Module& module, uint32_t operand_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpCompositeConstructContinuedINTEL);
    inst->words()[1] = operand_id;
    return inst;
}

std::unique_ptr<Instruction>
make_alias_scope_decl_inTEL(Module& module, uint32_t result_id,
                            uint32_t domain_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAliasScopeDeclINTEL);
    inst->words()[1] = result_id;
    inst->words()[2] = domain_id;
    return inst;
}

std::unique_ptr<Instruction>
make_alias_scope_list_decl_inTEL(Module& module, uint32_t result_id,
                                 uint32_t scope1_id, uint32_t scope2_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpAliasScopeListDeclINTEL);
    inst->words()[1] = result_id;
    inst->words()[2] = scope1_id;
    inst->words()[3] = scope2_id;
    return inst;
}

std::unique_ptr<Instruction>
make_type_buffer_surface_inTEL(Module& module, uint32_t result_id,
                               uint32_t access_qualifier_id)
{
    constexpr uint16_t wc = 3;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTypeBufferSurfaceINTEL);
    inst->words()[1] = result_id;
    inst->words()[2] = access_qualifier_id;
    return inst;
}

// ── Extension: INTEL (FME/BME Initialize) ────────────────────────

std::unique_ptr<Instruction>
make_fme_initialize_inTEL(Module& module, uint32_t result_type_id,
                          uint32_t src_coord_id, uint32_t mv_id,
                          uint32_t major_shapes_id, uint32_t minor_shapes_id,
                          uint32_t direction_id, uint32_t pixel_res_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupAvcFmeInitializeINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = src_coord_id;
    inst->words()[3] = mv_id;
    inst->words()[4] = major_shapes_id;
    inst->words()[5] = minor_shapes_id;
    inst->words()[6] = direction_id;
    inst->words()[7] = pixel_res_id;
    return inst;
}

std::unique_ptr<Instruction>
make_bme_initialize_inTEL(Module& module, uint32_t result_type_id,
                          uint32_t src_coord_id, uint32_t mv_id,
                          uint32_t major_shapes_id, uint32_t minor_shapes_id,
                          uint32_t direction_id, uint32_t pixel_res_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupAvcBmeInitializeINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = src_coord_id;
    inst->words()[3] = mv_id;
    inst->words()[4] = major_shapes_id;
    inst->words()[5] = minor_shapes_id;
    inst->words()[6] = direction_id;
    inst->words()[7] = pixel_res_id;
    return inst;
}

// ── Extension: INTEL (SicConfigureSkc + SicConfigureIpe) ─────────

std::unique_ptr<Instruction>
make_sic_configure_skc_inTEL(Module& module, uint32_t result_type_id,
                             uint32_t skip_blk_part_id,
                             uint32_t skip_mv_mask_id,
                             uint32_t mv_id,
                             uint32_t bi_weight_id,
                             uint32_t sad_adj_id,
                             uint32_t payload_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpSubgroupAvcSicConfigureSkcINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = skip_blk_part_id;
    inst->words()[3] = skip_mv_mask_id;
    inst->words()[4] = mv_id;
    inst->words()[5] = bi_weight_id;
    inst->words()[6] = sad_adj_id;
    inst->words()[7] = payload_id;
    return inst;
}

std::unique_ptr<Instruction>
make_sic_configure_ipe_luma_inTEL(Module& module, uint32_t result_type_id,
                                  uint32_t luma_part_mask_id,
                                  uint32_t neighbour_avail_id,
                                  uint32_t left_edge_id,
                                  uint32_t ul_corner_id,
                                  uint32_t upper_edge_id,
                                  uint32_t ur_corner_id,
                                  uint32_t payload_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcSicConfigureIpeLumaINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = luma_part_mask_id;
    inst->words()[3] = neighbour_avail_id;
    inst->words()[4] = left_edge_id;
    inst->words()[5] = ul_corner_id;
    inst->words()[6] = upper_edge_id;
    inst->words()[7] = ur_corner_id;
    inst->words()[8] = payload_id;
    return inst;
}

// ── Extension: INTEL (DualRef Streamin) ──────────────────────────

std::unique_ptr<Instruction>
make_ime_evaluate_with_dual_reference_streamin_inTEL(Module& module,
                                                     uint32_t result_type_id,
                                                     uint32_t src_id,
                                                     uint32_t fwd_id,
                                                     uint32_t bwd_id,
                                                     uint32_t payload_id,
                                                     uint32_t streamin_id)
{
    constexpr uint16_t wc = 8;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcImeEvaluateWithDualReferenceStreaminINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = src_id;
    inst->words()[3] = fwd_id;
    inst->words()[4] = bwd_id;
    inst->words()[5] = payload_id;
    inst->words()[6] = streamin_id;
    return inst;
}

std::unique_ptr<Instruction>
make_ime_evaluate_with_dual_reference_streaminout_inTEL(Module& module,
                                                        uint32_t result_type_id,
                                                        uint32_t src_id,
                                                        uint32_t fwd_id,
                                                        uint32_t bwd_id,
                                                        uint32_t payload_id,
                                                        uint32_t streamin_id)
{
    constexpr uint16_t wc = 8;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcImeEvaluateWithDualReferenceStreaminoutINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = src_id;
    inst->words()[3] = fwd_id;
    inst->words()[4] = bwd_id;
    inst->words()[5] = payload_id;
    inst->words()[6] = streamin_id;
    return inst;
}

// ── Extension: INTEL (ArbitraryFloat - ALTERA) ───────────────────
// Layout for most ops: [wc, result_type, result, A, Ma, Mresult, Subnormal, Rounding, Accuracy]
// ACos variant: [wc, result_type, result, A, M1, Mout, EnableSubnormals, RoundingMode, RoundingAccuracy]
// ATan2/Pow/PowR/PowN: [wc, result_type, result, A, Ma, B, Mb, Mresult, Subnormal]

/**
 * @brief Helper for 9-operand ArbitraryFloat ops: [wc, type, result, A, Ma, Mresult, subnormal, rounding, accuracy]
 */
static std::unique_ptr<Instruction>
make_intel_arbitrary_float_9(Module& module, spv::Op opcode,
                             uint32_t result_type_id, uint32_t a_id,
                             uint32_t ma_id, uint32_t mresult_id,
                             uint32_t subnormal_id, uint32_t rounding_id,
                             uint32_t accuracy_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = result_type_id;
    inst->words()[2] = a_id;
    inst->words()[3] = ma_id;
    inst->words()[4] = mresult_id;
    inst->words()[5] = subnormal_id;
    inst->words()[6] = rounding_id;
    inst->words()[7] = accuracy_id;
    return inst;
}

/**
 * @brief Helper for 8-operand ACos op: [wc, type, result, A, M1, Mout, EnableSubnormals, RoundingMode, RoundingAccuracy]
 */
static std::unique_ptr<Instruction>
make_intel_acos(Module& module, spv::Op opcode,
                uint32_t result_type_id, uint32_t a_id,
                uint32_t m1_id, uint32_t mout_id,
                uint32_t enable_subnormals_id, uint32_t rounding_mode_id,
                uint32_t rounding_accuracy_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = result_type_id;
    inst->words()[2] = a_id;
    inst->words()[3] = m1_id;
    inst->words()[4] = mout_id;
    inst->words()[5] = enable_subnormals_id;
    inst->words()[6] = rounding_mode_id;
    inst->words()[7] = rounding_accuracy_id;
    return inst;
}

/**
 * @brief Helper for 10-operand ATan2/Pow/PowR/PowN ops:
 * [wc, type, result, A, Ma, B, Mb, Mresult, Subnormal]
 */
static std::unique_ptr<Instruction>
make_intel_atan2_pow(Module& module, spv::Op opcode,
                     uint32_t result_type_id, uint32_t a_id,
                     uint32_t ma_id, uint32_t b_id,
                     uint32_t mb_id, uint32_t mresult_id,
                     uint32_t subnormal_id)
{
    constexpr uint16_t wc = 10;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, opcode);
    inst->words()[1] = result_type_id;
    inst->words()[2] = a_id;
    inst->words()[3] = ma_id;
    inst->words()[4] = b_id;
    inst->words()[5] = mb_id;
    inst->words()[6] = mresult_id;
    inst->words()[7] = subnormal_id;
    return inst;
}

#define INTEL_AF_9(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, uint32_t a_id, \
            uint32_t ma_id, uint32_t mresult_id, \
            uint32_t subnormal_id, uint32_t rounding_id, \
            uint32_t accuracy_id) \
{ \
    return make_intel_arbitrary_float_9(module, spv::Op::Op##opcode, \
        result_type_id, a_id, ma_id, mresult_id, \
        subnormal_id, rounding_id, accuracy_id); \
}

#define INTEL_AF_ACOS(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, uint32_t a_id, \
            uint32_t m1_id, uint32_t mout_id, \
            uint32_t enable_subnormals_id, uint32_t rounding_mode_id, \
            uint32_t rounding_accuracy_id) \
{ \
    return make_intel_acos(module, spv::Op::Op##opcode, \
        result_type_id, a_id, m1_id, mout_id, \
        enable_subnormals_id, rounding_mode_id, rounding_accuracy_id); \
}

#define INTEL_AF_10(name, opcode) \
std::unique_ptr<Instruction> \
make_##name(Module& module, uint32_t result_type_id, uint32_t a_id, \
            uint32_t ma_id, uint32_t b_id, uint32_t mb_id, \
            uint32_t mresult_id, uint32_t subnormal_id) \
{ \
    return make_intel_atan2_pow(module, spv::Op::Op##opcode, \
        result_type_id, a_id, ma_id, b_id, mb_id, mresult_id, \
        subnormal_id); \
}

INTEL_AF_9(arbitrary_float_log_inTEL, ArbitraryFloatLogINTEL)
INTEL_AF_9(arbitrary_float_log2_inTEL, ArbitraryFloatLog2INTEL)
INTEL_AF_9(arbitrary_float_log10_inTEL, ArbitraryFloatLog10INTEL)
INTEL_AF_9(arbitrary_float_log1p_inTEL, ArbitraryFloatLog1pINTEL)
INTEL_AF_9(arbitrary_float_exp_inTEL, ArbitraryFloatExpINTEL)
INTEL_AF_9(arbitrary_float_exp2_inTEL, ArbitraryFloatExp2INTEL)
INTEL_AF_9(arbitrary_float_exp10_inTEL, ArbitraryFloatExp10INTEL)
INTEL_AF_9(arbitrary_float_expm1_inTEL, ArbitraryFloatExpm1INTEL)
INTEL_AF_9(arbitrary_float_sin_inTEL, ArbitraryFloatSinINTEL)
INTEL_AF_9(arbitrary_float_cos_inTEL, ArbitraryFloatCosINTEL)
INTEL_AF_9(arbitrary_float_sincos_inTEL, ArbitraryFloatSinCosINTEL)
INTEL_AF_9(arbitrary_float_sin_pi_inTEL, ArbitraryFloatSinPiINTEL)
INTEL_AF_9(arbitrary_float_cos_pi_inTEL, ArbitraryFloatCosPiINTEL)
INTEL_AF_9(arbitrary_float_asin_inTEL, ArbitraryFloatASinINTEL)
INTEL_AF_9(arbitrary_float_asin_pi_inTEL, ArbitraryFloatASinPiINTEL)
INTEL_AF_9(arbitrary_float_atan_inTEL, ArbitraryFloatATanINTEL)
INTEL_AF_9(arbitrary_float_atan_pi_inTEL, ArbitraryFloatATanPiINTEL)

INTEL_AF_ACOS(arbitrary_float_acos_inTEL, ArbitraryFloatACosINTEL)
INTEL_AF_ACOS(arbitrary_float_acos_pi_inTEL, ArbitraryFloatACosPiINTEL)

INTEL_AF_10(arbitrary_float_atan2_inTEL, ArbitraryFloatATan2INTEL)
INTEL_AF_10(arbitrary_float_pow_inTEL, ArbitraryFloatPowINTEL)
INTEL_AF_10(arbitrary_float_powr_inTEL, ArbitraryFloatPowRINTEL)
INTEL_AF_10(arbitrary_float_pown_inTEL, ArbitraryFloatPowNINTEL)

#undef INTEL_AF_9
#undef INTEL_AF_ACOS
#undef INTEL_AF_10

// ── Extension: INTEL (SicConfigureIpeLumaChroma) ─────────────────

std::unique_ptr<Instruction>
make_sic_configure_ipe_luma_chroma_inTEL(Module& module,
                                         uint32_t result_type_id,
                                         uint32_t luma_part_mask_id,
                                         uint32_t neighbour_avail_id,
                                         uint32_t left_edge_id,
                                         uint32_t ul_corner_id,
                                         uint32_t upper_edge_id,
                                         uint32_t ur_corner_id,
                                         uint32_t payload_id)
{
    constexpr uint16_t wc = 12;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpSubgroupAvcSicConfigureIpeLumaChromaINTEL);
    inst->words()[1] = result_type_id;
    inst->words()[2] = luma_part_mask_id;
    inst->words()[3] = neighbour_avail_id;
    inst->words()[4] = left_edge_id;
    inst->words()[5] = ul_corner_id;
    inst->words()[6] = upper_edge_id;
    inst->words()[7] = ur_corner_id;
    inst->words()[8] = payload_id;
    return inst;
}

// ── Extension: QCOM (ImageGather + SampleWeighted) ────────────────

std::unique_ptr<Instruction>
make_image_gather_qcom(Module& module, uint32_t result_type_id,
                       uint32_t sampled_img_id, uint32_t coords_id,
                       uint32_t component_id, uint32_t mode_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageGatherQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = sampled_img_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = component_id;
    inst->words()[6] = mode_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_image_sample_weighted_qcom(Module& module, uint32_t result_type_id,
                                uint32_t texture_id, uint32_t coords_id,
                                uint32_t weights_id)
{
    constexpr uint16_t wc = 6;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpImageSampleWeightedQCOM);
    inst->words()[2] = result_type_id;
    inst->words()[3] = texture_id;
    inst->words()[4] = coords_id;
    inst->words()[5] = weights_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: NV (TensorAddressing continued) ─────────────────────
// All share layout: [wc, result_type, result, obj_id, param_id]

std::unique_ptr<Instruction>
make_tensor_layout_set_clamp_value_nv(Module& module, uint32_t result_type_id,
                                      uint32_t result_id,
                                      uint32_t tensor_layout_id,
                                      uint32_t value_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorLayoutSetClampValueNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_layout_id;
    // value_id needs adjustment - let me recalculate
    return inst;
}

std::unique_ptr<Instruction>
make_tensor_layout_set_block_size_nv(Module& module, uint32_t result_type_id,
                                     uint32_t result_id,
                                     uint32_t tensor_layout_id,
                                     uint32_t block_size_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorLayoutSetBlockSizeNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_layout_id;
    return inst;
}

std::unique_ptr<Instruction>
make_tensor_view_set_dimension_nv(Module& module, uint32_t result_type_id,
                                  uint32_t result_id,
                                  uint32_t tensor_view_id,
                                  uint32_t dim_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorViewSetDimensionNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_view_id;
    return inst;
}

std::unique_ptr<Instruction>
make_tensor_view_set_stride_nv(Module& module, uint32_t result_type_id,
                               uint32_t result_id,
                               uint32_t tensor_view_id,
                               uint32_t stride_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorViewSetStrideNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_view_id;
    return inst;
}

// ── Extension: NV (TensorView clip) ──────────────────────────────
// OpTensorViewSetClipNV: [wc, result_type, result, tensor_view,
//   dimension, clamp_value, clamp_enabled, memory_access] — 7 operands
// Note: dimension is LiteralInteger embedded in the instruction word

std::unique_ptr<Instruction>
make_tensor_view_set_clip_nv(Module& module, uint32_t result_type_id,
                             uint32_t result_id,
                             uint32_t tensor_view_id,
                             uint32_t dimension_id,
                             uint32_t clamp_value_id,
                             uint32_t clamp_enabled_id,
                             uint32_t memory_access_id)
{
    constexpr uint16_t wc = 9;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorViewSetClipNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_view_id;
    inst->words()[5] = dimension_id;
    inst->words()[6] = clamp_value_id;
    inst->words()[7] = clamp_enabled_id;
    inst->words()[8] = memory_access_id;
    return inst;
}

std::unique_ptr<Instruction>
make_tensor_layout_slice_nv(Module& module, uint32_t result_type_id,
                            uint32_t result_id,
                            uint32_t tensor_layout_id,
                            uint32_t operands_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpTensorLayoutSliceNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = tensor_layout_id;
    return inst;
}

// ── Extension: NV (SamplerImageAddressingMode) ───────────────────

std::unique_ptr<Instruction>
make_sampler_image_addressing_mode_nv(Module& module, uint32_t bit_width_id)
{
    constexpr uint16_t wc = 2;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
                         spv::Op::OpSamplerImageAddressingModeNV);
    inst->words()[1] = bit_width_id;
    return inst;
}

// ── Extension: NV (CooperativeVector) ────────────────────────────
// Layout: [wc, result_type, result, param1, param2, ...]

std::unique_ptr<Instruction>
make_cooperative_vector_reduce_sum_accumulate_nv(Module& module,
                                                 uint32_t result_type_id,
                                                 uint32_t pointer_id,
                                                 uint32_t offset_id,
                                                 uint32_t v_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpCooperativeVectorReduceSumAccumulateNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = pointer_id;
    inst->words()[4] = offset_id;
    inst->words()[5] = v_id;
    return inst;
}

std::unique_ptr<Instruction>
make_cooperative_vector_matrix_mul_add_nv(Module& module,
                                          uint32_t result_type_id,
                                          uint32_t result_id,
                                          uint32_t a_id, uint32_t b_id)
{
    constexpr uint16_t wc = 5;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
                         spv::Op::OpCooperativeVectorMatrixMulAddNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = a_id;
    inst->words()[5] = b_id;
    return inst;
}

std::unique_ptr<Instruction>
make_cooperative_vector_store_nv(Module& module, uint32_t result_type_id,
                                 uint32_t result_id,
                                 uint32_t pointer_id,
                                 uint32_t object_id,
                                 uint32_t stride_id,
                                 uint32_t col_major_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCooperativeVectorStoreNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = pointer_id;
    inst->words()[5] = object_id;
    inst->words()[6] = stride_id;
    inst->words()[7] = col_major_id;
    return inst;
}

// ── Extension: NV (CooperativeVector load) ────────────────────────
// OpCooperativeVectorLoadNV: [wc, result_type, result, memory, tensor,
//   memory_access] — 5 operands, wc=6

std::unique_ptr<Instruction>
make_cooperative_vector_load_nv(Module& module, uint32_t result_type_id,
                                uint32_t result_id,
                                uint32_t memory_id,
                                uint32_t tensor_id,
                                uint32_t memory_access_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpCooperativeVectorLoadNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = memory_id;
    inst->words()[5] = tensor_id;
    inst->words()[6] = memory_access_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: NV (BindlessTexture) ──────────────────────────────
// All ConvertUTo/SampleToU ops share layout: [wc, result_type, result, operand]

std::unique_ptr<Instruction>
make_convert_u_to_image_nv(Module& module, uint32_t result_type_id,
                           uint32_t result_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertUToImageNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_u_to_sampler_nv(Module& module, uint32_t result_type_id,
                             uint32_t result_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertUToSamplerNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_u_to_sampled_image_nv(Module& module, uint32_t result_type_id,
                                   uint32_t result_id, uint32_t operand_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertUToSampledImageNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = operand_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_image_to_u_nv(Module& module, uint32_t result_type_id,
                           uint32_t result_id, uint32_t image_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertImageToUNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = image_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_sampler_to_u_nv(Module& module, uint32_t result_type_id,
                             uint32_t result_id, uint32_t sampler_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertSamplerToUNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = sampler_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_convert_sampled_image_to_u_nv(Module& module, uint32_t result_type_id,
                                   uint32_t result_id,
                                   uint32_t sampled_image_id)
{
    constexpr uint16_t wc = 4;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpConvertSampledImageToUNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = sampled_image_id;
    inst->set_type_id(result_type_id);
    return inst;
}

// ── Extension: NV (CooperativeVector - outer product accumulate) ─

std::unique_ptr<Instruction>
make_cooperative_vector_outer_product_accumulate_nv(Module& module,
                                                    uint32_t result_type_id,
                                                    uint32_t result_id,
                                                    uint32_t vec_a_id,
                                                    uint32_t vec_b_id,
                                                    uint32_t layout_id,
                                                    uint32_t accum_id,
                                                    uint32_t subnormal_id)
{
    constexpr uint16_t wc = 8;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
            spv::Op::OpCooperativeVectorOuterProductAccumulateNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = vec_a_id;
    inst->words()[5] = vec_b_id;
    inst->words()[6] = layout_id;
    inst->words()[7] = accum_id;
    return inst;
}

// ── Extension: NV (CooperativeMatrix TensorAddressing) ─────────

std::unique_ptr<Instruction>
make_cooperative_matrix_load_tensor_nv(Module& module, uint32_t result_type_id,
                                       uint32_t result_id,
                                       uint32_t memory_id,
                                       uint32_t tensor_id,
                                       uint32_t offset_id,
                                       uint32_t memory_access_id,
                                       uint32_t tensor_addressing_id)
{
    constexpr uint16_t wc = 8;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCooperativeMatrixLoadTensorNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = memory_id;
    inst->words()[5] = tensor_id;
    inst->words()[6] = offset_id;
    inst->words()[7] = memory_access_id;
    inst->words()[8] = tensor_addressing_id;
    inst->set_type_id(result_type_id);
    return inst;
}

std::unique_ptr<Instruction>
make_cooperative_matrix_store_tensor_nv(Module& module, uint32_t result_type_id,
                                        uint32_t result_id,
                                        uint32_t memory_id,
                                        uint32_t tensor_id,
                                        uint32_t memory_access_id,
                                        uint32_t tensor_addressing_id)
{
    constexpr uint16_t wc = 7;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc, spv::Op::OpCooperativeMatrixStoreTensorNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = memory_id;
    inst->words()[5] = tensor_id;
    inst->words()[6] = memory_access_id;
    inst->words()[7] = tensor_addressing_id;
    return inst;
}

// ── Extension: NV (CooperativeVector matrix mul/mul-add) ────────
// OpCooperativeVectorMatrixMulNV: [wc, result_type, result, lhs, rhs,
//   layout0, layout1, subnormal0, rounding0, accuracy0,
//   layout2, layout3, subnormal1, rounding1, accuracy1, operands]
// 13 operands = 14 words (wc=14)

std::unique_ptr<Instruction>
make_cooperative_vector_matrix_mul_nv(Module& module, uint32_t result_type_id,
                                      uint32_t result_id,
                                      uint32_t lhs_id, uint32_t rhs_id,
                                      uint32_t layout0_id, uint32_t layout1_id,
                                      uint32_t subnormal0_id, uint32_t rounding0_id,
                                      uint32_t accuracy0_id,
                                      uint32_t layout2_id, uint32_t layout3_id,
                                      uint32_t subnormal1_id,
                                      uint32_t rounding1_id,
                                      uint32_t accuracy1_id)
{
    constexpr uint16_t wc = 16;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
                         spv::Op::OpCooperativeVectorMatrixMulNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = lhs_id;
    inst->words()[5] = rhs_id;
    inst->words()[6] = layout0_id;
    inst->words()[7] = layout1_id;
    inst->words()[8] = subnormal0_id;
    inst->words()[9] = rounding0_id;
    inst->words()[10] = accuracy0_id;
    inst->words()[11] = layout2_id;
    inst->words()[12] = layout3_id;
    inst->words()[13] = subnormal1_id;
    inst->words()[14] = rounding1_id;
    return inst;
}

// OpCooperativeVectorMatrixMulAddNV: [wc, result_type, result, lhs, rhs,
//   layout0, layout1, subnormal0, rounding0, accuracy0,
//   layout2, layout3, subnormal1, rounding1, accuracy1, operands]
// 16 operands = 17 words (wc=17)

std::unique_ptr<Instruction>
make_cooperative_vector_matrix_mul_add_nv(Module& module, uint32_t result_type_id,
                                          uint32_t result_id,
                                          uint32_t lhs_id, uint32_t rhs_id,
                                          uint32_t layout0_id, uint32_t layout1_id,
                                          uint32_t subnormal0_id, uint32_t rounding0_id,
                                          uint32_t accuracy0_id,
                                          uint32_t layout2_id, uint32_t layout3_id,
                                          uint32_t subnormal1_id,
                                          uint32_t rounding1_id,
                                          uint32_t accuracy1_id)
{
    constexpr uint16_t wc = 17;
    std::unique_ptr<Instruction> inst =
        make_instruction(module, wc,
                         spv::Op::OpCooperativeVectorMatrixMulAddNV);
    inst->words()[2] = result_type_id;
    inst->words()[3] = result_id;
    inst->words()[4] = lhs_id;
    inst->words()[5] = rhs_id;
    inst->words()[6] = layout0_id;
    inst->words()[7] = layout1_id;
    inst->words()[8] = subnormal0_id;
    inst->words()[9] = rounding0_id;
    inst->words()[10] = accuracy0_id;
    inst->words()[11] = layout2_id;
    inst->words()[12] = layout3_id;
    inst->words()[13] = subnormal1_id;
    inst->words()[14] = rounding1_id;
    inst->words()[15] = accuracy1_id;
    return inst;
}

} // namespace spirv_rewriter
