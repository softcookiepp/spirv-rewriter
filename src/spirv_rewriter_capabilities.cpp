// MIT License
//
// Copyright (c) 2024 SPIRV-Rewriter contributors
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software is furnished to do so, subject to the following
// conditions:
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

#include "spirv_rewriter/spirv_rewriter_capabilities.hpp"

#include <algorithm>
#include <cstdint>
#include <utility>

#include "spirv_rewriter/spirv_rewriter_instruction_subclasses.hpp"
#include "source/table2.h"

namespace spirv_rewriter {

// ── Implementation details ──────────────────────────────────────────

namespace {

// ── Opcode → capability mapping ─────────────────────────────────────
// Data-driven table: sorted array of (opcode, capability_set) pairs.
// Binary search replaces the 277-case switch.
// Default (not found) is kCapabilityShader, matching the old switch's
// fall-through behaviour.

using Entry = std::pair<spv::Op, CapabilitySet>;

// Group: Shader + AtomicStorage
inline constexpr std::array<Entry, 18> kAtomicStorageOps = {{
    {spv::Op::OpAtomicAnd, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicCompareExchange, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicCompareExchangeWeak, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicExchange, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicIDecrement, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicIIncrement, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicIAdd, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicISub, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicLoad, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicOr, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicSMax, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicSMin, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicStore, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicUMax, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicUMin, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpAtomicXor, kCapabilityShader | kCapabilityAtomicStorage},
    {spv::Op::OpControlBarrier, kCapabilityShader},
    {spv::Op::OpMemoryBarrier, kCapabilityShader | kCapabilityAtomicStorage},
}};

// Helper to binary-search an opcode in a sorted array.
// Returns the capability set, or 0 if not found.
template <size_t N>
constexpr CapabilitySet lookup_in(const std::array<Entry, N>& table,
                                   spv::Op opcode) noexcept
{
    const auto it = std::lower_bound(
        table.begin(), table.end(), opcode,
        [](const Entry& e, spv::Op op) { return static_cast<unsigned>(e.first) < static_cast<unsigned>(op); });
    if (it != table.end() && it->first == opcode) {
        return it->second;
    }
    return 0u;
}

// ── Group: Shader (base) ───────────────────────────────────────────
inline constexpr std::array<Entry, 108> kShaderOps = {{
    // ── Branch ───────────────────────────────────────────────────
    {spv::Op::OpBranch, kCapabilityShader},
    {spv::Op::OpBranchConditional, kCapabilityShader},
    {spv::Op::OpSwitch, kCapabilityShader},
    {spv::Op::OpPhi, kCapabilityShader},
    // ── Loop ─────────────────────────────────────────────────────
    {spv::Op::OpLoopMerge, kCapabilityShader},
    {spv::Op::OpSelectionMerge, kCapabilityShader},
    // ── Termination ──────────────────────────────────────────────
    {spv::Op::OpReturn, kCapabilityShader},
    {spv::Op::OpReturnValue, kCapabilityShader},
    {spv::Op::OpUnreachable, kCapabilityShader},
    {spv::Op::OpKill, kCapabilityShader},
    {spv::Op::OpTerminateInvocation, kCapabilityShader},
    // ── Labels ───────────────────────────────────────────────────
    {spv::Op::OpLabel, kCapabilityShader},
    // ── Functions ────────────────────────────────────────────────
    {spv::Op::OpFunction, kCapabilityShader},
    {spv::Op::OpFunctionParameter, kCapabilityShader},
    {spv::Op::OpFunctionEnd, kCapabilityShader},
    {spv::Op::OpFunctionCall, kCapabilityShader},
    // ── Variable ─────────────────────────────────────────────────
    {spv::Op::OpVariable, kCapabilityShader},
    // ── Load / Store ─────────────────────────────────────────────
    {spv::Op::OpLoad, kCapabilityShader},
    {spv::Op::OpStore, kCapabilityShader},
    // ── Access chain ─────────────────────────────────────────────
    {spv::Op::OpAccessChain, kCapabilityShader},
    {spv::Op::OpInBoundsAccessChain, kCapabilityShader},
    // ── Composite ────────────────────────────────────────────────
    {spv::Op::OpCompositeConstruct, kCapabilityShader},
    {spv::Op::OpCompositeExtract, kCapabilityShader},
    {spv::Op::OpCompositeInsert, kCapabilityShader},
    // ── Type conversion ──────────────────────────────────────────
    {spv::Op::OpConvertFToU, kCapabilityShader},
    {spv::Op::OpConvertFToS, kCapabilityShader},
    {spv::Op::OpConvertSToF, kCapabilityShader},
    {spv::Op::OpConvertUToF, kCapabilityShader},
    {spv::Op::OpUConvert, kCapabilityShader},
    {spv::Op::OpSConvert, kCapabilityShader},
    {spv::Op::OpFConvert, kCapabilityShader},
    // ── Bitcast ──────────────────────────────────────────────────
    {spv::Op::OpBitcast, kCapabilityShader},
    // ── Sign / negate ────────────────────────────────────────────
    {spv::Op::OpSNegate, kCapabilityShader},
    {spv::Op::OpFNegate, kCapabilityShader},
    // ── Arithmetic ───────────────────────────────────────────────
    {spv::Op::OpIAdd, kCapabilityShader},
    {spv::Op::OpFAdd, kCapabilityShader},
    {spv::Op::OpISub, kCapabilityShader},
    {spv::Op::OpFSub, kCapabilityShader},
    {spv::Op::OpIMul, kCapabilityShader},
    {spv::Op::OpFMul, kCapabilityShader},
    {spv::Op::OpUDiv, kCapabilityShader},
    {spv::Op::OpSDiv, kCapabilityShader},
    {spv::Op::OpFDiv, kCapabilityShader},
    {spv::Op::OpUMod, kCapabilityShader},
    {spv::Op::OpSRem, kCapabilityShader},
    {spv::Op::OpSMod, kCapabilityShader},
    {spv::Op::OpShiftRightLogical, kCapabilityShader},
    {spv::Op::OpShiftRightArithmetic, kCapabilityShader},
    {spv::Op::OpShiftLeftLogical, kCapabilityShader},
    {spv::Op::OpBitwiseOr, kCapabilityShader},
    {spv::Op::OpBitwiseXor, kCapabilityShader},
    {spv::Op::OpBitwiseAnd, kCapabilityShader},
    {spv::Op::OpNot, kCapabilityShader},
    {spv::Op::OpBitFieldInsert, kCapabilityShader},
    {spv::Op::OpBitFieldSExtract, kCapabilityShader},
    {spv::Op::OpBitFieldUExtract, kCapabilityShader},
    {spv::Op::OpBitReverse, kCapabilityShader},
    {spv::Op::OpBitCount, kCapabilityShader},
    // ── Derivatives ──────────────────────────────────────────────
    {spv::Op::OpDPdx, kCapabilityShader},
    {spv::Op::OpDPdy, kCapabilityShader},
    {spv::Op::OpFwidth, kCapabilityShader},
    {spv::Op::OpDPdxFine, kCapabilityShader},
    {spv::Op::OpDPdyFine, kCapabilityShader},
    {spv::Op::OpFwidthFine, kCapabilityShader},
    {spv::Op::OpDPdxCoarse, kCapabilityShader},
    {spv::Op::OpDPdyCoarse, kCapabilityShader},
    {spv::Op::OpFwidthCoarse, kCapabilityShader},
    // ── Extended arithmetic ──────────────────────────────────────
    {spv::Op::OpIAddCarry, kCapabilityShader},
    {spv::Op::OpISubBorrow, kCapabilityShader},
    {spv::Op::OpUMulExtended, kCapabilityShader},
    {spv::Op::OpSMulExtended, kCapabilityShader},
    // ── Comparison ───────────────────────────────────────────────
    {spv::Op::OpIEqual, kCapabilityShader},
    {spv::Op::OpINotEqual, kCapabilityShader},
    {spv::Op::OpUGreaterThan, kCapabilityShader},
    {spv::Op::OpSGreaterThan, kCapabilityShader},
    {spv::Op::OpUGreaterThanEqual, kCapabilityShader},
    {spv::Op::OpSGreaterThanEqual, kCapabilityShader},
    {spv::Op::OpULessThan, kCapabilityShader},
    {spv::Op::OpSLessThan, kCapabilityShader},
    {spv::Op::OpULessThanEqual, kCapabilityShader},
    {spv::Op::OpSLessThanEqual, kCapabilityShader},
    {spv::Op::OpFOrdEqual, kCapabilityShader},
    {spv::Op::OpFOrdNotEqual, kCapabilityShader},
    {spv::Op::OpFOrdLessThan, kCapabilityShader},
    {spv::Op::OpFOrdGreaterThan, kCapabilityShader},
    {spv::Op::OpFOrdLessThanEqual, kCapabilityShader},
    {spv::Op::OpFOrdGreaterThanEqual, kCapabilityShader},
    {spv::Op::OpFUnordEqual, kCapabilityShader},
    {spv::Op::OpFUnordNotEqual, kCapabilityShader},
    {spv::Op::OpFUnordLessThan, kCapabilityShader},
    {spv::Op::OpFUnordGreaterThan, kCapabilityShader},
    {spv::Op::OpFUnordLessThanEqual, kCapabilityShader},
    {spv::Op::OpFUnordGreaterThanEqual, kCapabilityShader},
    // ── Bit manipulation ─────────────────────────────────────────
    {spv::Op::OpSignBitSet, kCapabilityShader},
    // ── FP special functions ─────────────────────────────────────
    {spv::Op::OpIsNan, kCapabilityShader},
    {spv::Op::OpIsInf, kCapabilityShader},
    {spv::Op::OpIsFinite, kCapabilityShader},
    {spv::Op::OpIsNormal, kCapabilityShader},
    // ── Logical ──────────────────────────────────────────────────
    {spv::Op::OpLogicalEqual, kCapabilityShader},
    {spv::Op::OpLogicalNotEqual, kCapabilityShader},
    {spv::Op::OpLogicalOr, kCapabilityShader},
    {spv::Op::OpLogicalAnd, kCapabilityShader},
    {spv::Op::OpLogicalNot, kCapabilityShader},
    {spv::Op::OpSelect, kCapabilityShader},
    // ── All / any ────────────────────────────────────────────────
    {spv::Op::OpAny, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpAll, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpLifetimeStart, kCapabilityShader},
    {spv::Op::OpLifetimeStop, kCapabilityShader},
}};

// Group: Shader + GenericPointer
inline constexpr std::array<Entry, 5> kGenericPointerOps = {{
    {spv::Op::OpConvertPtrToU, kCapabilityShader | kCapabilityGenericPointer},
    {spv::Op::OpConvertUToPtr, kCapabilityShader | kCapabilityGenericPointer},
    {spv::Op::OpPtrCastToGeneric, kCapabilityShader | kCapabilityGenericPointer},
    {spv::Op::OpGenericCastToPtr, kCapabilityShader | kCapabilityGenericPointer},
    {spv::Op::OpGenericCastToPtrExplicit, kCapabilityShader | kCapabilityGenericPointer},
}};

// Group: Shader + ImageBasic
inline constexpr std::array<Entry, 16> kImageBasicOps = {{
    {spv::Op::OpImageTexelPointer, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpSampledImage, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImageSampleImplicitLod, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImageSampleExplicitLod, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImageSampleDrefImplicitLod, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImageSampleDrefExplicitLod, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImageSampleProjImplicitLod, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImageSampleProjExplicitLod, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImageSampleProjDrefImplicitLod, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImageSampleProjDrefExplicitLod, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImageFetch, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImageGather, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImageDrefGather, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImageRead, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImageWrite, kCapabilityShader | kCapabilityImageBasic},
    {spv::Op::OpImage, kCapabilityShader | kCapabilityImageBasic},
}};

// Group: Shader + ImageBasic + ImageQuery
inline constexpr std::array<Entry, 7> kImageQueryOps = {{
    {spv::Op::OpImageQueryFormat, kCapabilityShader | kCapabilityImageBasic | kCapabilityImageQuery},
    {spv::Op::OpImageQueryOrder, kCapabilityShader | kCapabilityImageBasic | kCapabilityImageQuery},
    {spv::Op::OpImageQuerySizeLod, kCapabilityShader | kCapabilityImageBasic | kCapabilityImageQuery},
    {spv::Op::OpImageQuerySize, kCapabilityShader | kCapabilityImageBasic | kCapabilityImageQuery},
    {spv::Op::OpImageQueryLod, kCapabilityShader | kCapabilityImageBasic | kCapabilityImageQuery},
    {spv::Op::OpImageQueryLevels, kCapabilityShader | kCapabilityImageBasic | kCapabilityImageQuery},
    {spv::Op::OpImageQuerySamples, kCapabilityShader | kCapabilityImageBasic | kCapabilityImageQuery},
}};

// Group: Shader + Addresses
inline constexpr std::array<Entry, 3> kAddressOps = {{
    {spv::Op::OpPtrAccessChain, kCapabilityShader | kCapabilityAddresses},
    {spv::Op::OpArrayLength, kCapabilityShader | kCapabilityAddresses},
    {spv::Op::OpGenericPtrMemSemantics, kCapabilityShader | kCapabilityAddresses},
}};

// Group: Shader + Pipes
inline constexpr std::array<Entry, 7> kPipeOps = {{
    {spv::Op::OpReadPipe, kCapabilityShader | kCapabilityPipes},
    {spv::Op::OpWritePipe, kCapabilityShader | kCapabilityPipes},
    {spv::Op::OpReservedReadPipe, kCapabilityShader | kCapabilityPipes},
    {spv::Op::OpReservedWritePipe, kCapabilityShader | kCapabilityPipes},
    {spv::Op::OpCommitReadPipe, kCapabilityShader | kCapabilityPipes},
    {spv::Op::OpCommitWritePipe, kCapabilityShader | kCapabilityPipes},
    {spv::Op::OpIsValidReserveId, kCapabilityShader | kCapabilityPipes},
}};

// Group: Shader + Groups
inline constexpr std::array<Entry, 4> kGroupOps = {{
    {spv::Op::OpGroupAsyncCopy, kCapabilityShader | kCapabilityGroups},
    {spv::Op::OpGroupAll, kCapabilityShader | kCapabilityGroups},
    {spv::Op::OpGroupAny, kCapabilityShader | kCapabilityGroups},
    {spv::Op::OpGroupBroadcast, kCapabilityShader | kCapabilityGroups},
}};

// Group: Shader + GroupNonUniformArithmetic
inline constexpr std::array<Entry, 16> kGroupNonUniformArithOps = {{
    {spv::Op::OpGroupNonUniformIAdd, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformFAdd, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformIMul, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformFMul, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformSMin, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformUMin, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformFMin, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformSMax, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformUMax, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformFMax, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformBitwiseAnd, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformBitwiseOr, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformBitwiseXor, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformLogicalAnd, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformLogicalOr, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
    {spv::Op::OpGroupNonUniformLogicalXor, kCapabilityShader | kCapabilityGroupNonUniform | kCapabilityGroupNonUniformArithmetic},
}};

// Group: Shader + GroupNonUniform (vote + shuffle)
inline constexpr std::array<Entry, 18> kGroupNonUniformOps = {{
    {spv::Op::OpGroupNonUniformElect, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupNonUniformAllEqual, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupNonUniformBroadcast, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupNonUniformBroadcastFirst, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupNonUniformBallot, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupNonUniformInverseBallot, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupNonUniformBallotBitExtract, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupNonUniformBallotBitCount, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupNonUniformShuffle, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupNonUniformShuffleXor, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupNonUniformShuffleUp, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupNonUniformShuffleDown, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupNonUniformAll, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupNonUniformAny, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpSubgroupShuffleINTEL, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpSubgroupShuffleDownINTEL, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupIAdd, kCapabilityShader | kCapabilityGroupNonUniform},
    {spv::Op::OpGroupFAdd, kCapabilityShader | kCapabilityGroupNonUniform},
}};

// Group: Shader + ImageBasic (remaining: GroupIAdd/FMin/FMax/UMin/SMin/UMax/SMax)
// Already covered above in kGroupNonUniformOps

// Group: Shader + Addresses (remaining)

// Group: Shader (remaining: module setup, types, constants, source, etc.)
inline constexpr std::array<Entry, 69> kShaderModuleOps = {{
    {spv::Op::OpMemoryModel, kCapabilityShader},
    {spv::Op::OpEntryPoint, kCapabilityShader},
    {spv::Op::OpExecutionMode, kCapabilityShader},
    {spv::Op::OpExecutionModeId, kCapabilityShader},
    // Types (no capability)
    {spv::Op::OpTypeVoid, 0},
    {spv::Op::OpTypeInt, 0},
    {spv::Op::OpTypeFloat, 0},
    {spv::Op::OpTypeBool, 0},
    {spv::Op::OpTypeVector, 0},
    {spv::Op::OpTypeMatrix, 0},
    {spv::Op::OpTypeImage, 0},
    {spv::Op::OpTypeSampler, 0},
    {spv::Op::OpTypeSampledImage, 0},
    {spv::Op::OpTypeArray, 0},
    {spv::Op::OpTypeRuntimeArray, 0},
    {spv::Op::OpTypeStruct, 0},
    {spv::Op::OpTypeOpaque, 0},
    {spv::Op::OpTypePointer, 0},
    {spv::Op::OpTypeForwardPointer, 0},
    {spv::Op::OpTypeFunction, 0},
    {spv::Op::OpTypeEvent, 0},
    {spv::Op::OpTypeDeviceEvent, 0},
    {spv::Op::OpTypeReserveId, 0},
    {spv::Op::OpTypeQueue, 0},
    {spv::Op::OpTypePipe, 0},
    {spv::Op::OpTypePipeStorage, 0},
    {spv::Op::OpTypeNamedBarrier, 0},
    // Constants (no capability)
    {spv::Op::OpConstantTrue, 0},
    {spv::Op::OpConstantFalse, 0},
    {spv::Op::OpConstant, 0},
    {spv::Op::OpConstantComposite, 0},
    {spv::Op::OpConstantSampler, 0},
    {spv::Op::OpConstantNull, 0},
    {spv::Op::OpSpecConstantTrue, 0},
    {spv::Op::OpSpecConstantFalse, 0},
    {spv::Op::OpSpecConstant, 0},
    {spv::Op::OpSpecConstantComposite, 0},
    {spv::Op::OpSpecConstantOp, 0},
    // Source / debugging (no capability)
    {spv::Op::OpSourceContinued, 0},
    {spv::Op::OpSource, 0},
    {spv::Op::OpSourceExtension, 0},
    {spv::Op::OpName, 0},
    {spv::Op::OpMemberName, 0},
    {spv::Op::OpString, 0},
    {spv::Op::OpLine, 0},
    // Decorations (no capability)
    {spv::Op::OpDecorate, 0},
    {spv::Op::OpMemberDecorate, 0},
    {spv::Op::OpDecorationGroup, 0},
    {spv::Op::OpGroupDecorate, 0},
    {spv::Op::OpGroupMemberDecorate, 0},
    {spv::Op::OpNop, 0},
    {spv::Op::OpUndef, 0},
    // ── Module setup (no capability)
    {spv::Op::OpCapability, 0},
    {spv::Op::OpExtension, 0},
    {spv::Op::OpExtInstImport, 0},
    {spv::Op::OpExtInst, 0},
    // Device enqueue
    {spv::Op::OpEnqueueKernel, kCapabilityShader},
    {spv::Op::OpGetKernelNDrangeSubGroupCount, kCapabilityShader},
    {spv::Op::OpGetKernelNDrangeMaxSubGroupSize, kCapabilityShader},
    {spv::Op::OpGetKernelWorkGroupSize, kCapabilityShader},
    {spv::Op::OpGetKernelPreferredWorkGroupSizeMultiple, kCapabilityShader},
    {spv::Op::OpRetainEvent, kCapabilityShader},
    {spv::Op::OpReleaseEvent, kCapabilityShader},
    {spv::Op::OpCreateUserEvent, kCapabilityShader},
    {spv::Op::OpSetUserEventStatus, kCapabilityShader},
    {spv::Op::OpCaptureEventProfilingInfo, kCapabilityShader},
    {spv::Op::OpGetDefaultQueue, kCapabilityShader},
    {spv::Op::OpBuildNDRange, kCapabilityShader},
    {spv::Op::OpGroupNonUniformRotateKHR, kCapabilityShader},
}};

// ── Combined lookup table ─────────────────────────────────────────
constexpr size_t kTotalEntries = kShaderModuleOps.size()
                               + kShaderOps.size()
                               + kGenericPointerOps.size()
                               + kImageBasicOps.size()
                               + kImageQueryOps.size()
                               + kAddressOps.size()
                               + kPipeOps.size()
                               + kGroupOps.size()
                               + kGroupNonUniformArithOps.size()
                               + kGroupNonUniformOps.size()
                               + kAtomicStorageOps.size();

inline constexpr std::array<Entry, kTotalEntries> kAllOps = [] {
    std::array<Entry, kTotalEntries> result{};
    size_t idx = 0;

    for (const auto& e : kShaderModuleOps) {
        result[idx++] = e;
    }
    for (const auto& e : kShaderOps) {
        result[idx++] = e;
    }
    for (const auto& e : kGenericPointerOps) {
        result[idx++] = e;
    }
    for (const auto& e : kImageBasicOps) {
        result[idx++] = e;
    }
    for (const auto& e : kImageQueryOps) {
        result[idx++] = e;
    }
    for (const auto& e : kAddressOps) {
        result[idx++] = e;
    }
    for (const auto& e : kPipeOps) {
        result[idx++] = e;
    }
    for (const auto& e : kGroupOps) {
        result[idx++] = e;
    }
    for (const auto& e : kGroupNonUniformArithOps) {
        result[idx++] = e;
    }
    for (const auto& e : kGroupNonUniformOps) {
        result[idx++] = e;
    }
    for (const auto& e : kAtomicStorageOps) {
        result[idx++] = e;
    }

    std::sort(result.begin(), result.end(),
              [](const Entry& a, const Entry& b) {
                  return static_cast<unsigned>(a.first) < static_cast<unsigned>(b.first);
              });

    return result;
}();

// Binary search across the combined sorted table.
// Returns the capability set for the opcode, or kCapabilityShader if not found
// (matching the old switch's default fall-through).
CapabilitySet OpCapabilities(spv::Op opcode) noexcept
{
    const auto it = std::lower_bound(
        kAllOps.begin(), kAllOps.end(), opcode,
        [](const Entry& e, spv::Op op) {
            return static_cast<unsigned>(e.first) < static_cast<unsigned>(op);
        });
    if (it != kAllOps.end() && it->first == opcode) {
        return it->second;
    }
    return kCapabilityShader;
}

} // namespace

// ── Public API ──────────────────────────────────────────────────────

CapabilitySet GetRequiredCapabilities(spv::Op opcode) noexcept
{
    return OpCapabilities(opcode);
}

bool CapabilityAnalysis::is_optimal() const
{
    return missing.empty() && unused.empty();
}

CapabilityAnalysis AnalyzeCapabilities(const Module& module)
{
    CapabilityAnalysis result;

    // Collect declared capabilities
    CapabilitySet declared_mask = 0u;
    for (const auto& inst : module.instructions()) {
        if (inst->opcode() == spv::Op::OpCapability) {
            auto cap = static_cast<spv::Capability>(inst->words()[2]);
            result.declared.insert(cap);
            declared_mask |= (1ULL << static_cast<uint32_t>(cap));
        }
    }

    // Collect required capabilities from all instructions
    CapabilitySet required_mask = 0u;
    for (const auto& inst : module.instructions()) {
        if (inst->opcode() == spv::Op::OpCapability) continue;
        required_mask |= GetRequiredCapabilities(
            static_cast<spv::Op>(inst->opcode()));
    }

    // Find missing capabilities (required but not declared)
    CapabilitySet missing_mask = required_mask & ~declared_mask;
    CapabilitySet unused_mask = declared_mask & ~required_mask;

    for (uint32_t bit = 0; bit < 64; ++bit) {
        if (missing_mask & (1ULL << bit)) {
            result.missing.insert(static_cast<spv::Capability>(bit));
        }
        if (unused_mask & (1ULL << bit)) {
            result.unused.insert(static_cast<spv::Capability>(bit));
        }
    }

    return result;
}

size_t RemoveUnusedCapabilities(Module& module,
                                const CapabilityAnalysis& analysis)
{
    if (analysis.unused.empty()) return 0;

    std::set<spv::Capability> to_remove = analysis.unused;

    module.remove_if([&to_remove](Instruction& inst) {
        if (auto cap = spirv_rewriter::as<spirv_rewriter::CapabilityInstruction>(
                const_cast<Instruction*>(&inst))) {
            return to_remove.find(cap->capability()) != to_remove.end();
        }
        return false;
    });

    return analysis.unused.size();
}

size_t AddMissingCapabilities(Module& module,
                              const CapabilityAnalysis& analysis)
{
    if (analysis.missing.empty()) return 0;

    std::set<spv::Capability> to_add = analysis.missing;
    size_t count = 0;

    for (auto cap : to_add) {
        auto cap_inst = make_capability(module, cap);
        if (cap_inst) {
            module.insert(module.begin(), std::move(cap_inst));
            ++count;
        }
    }

    return count;
}

std::string_view CapabilityName(spv::Capability capability) noexcept
{
    const spvtools::OperandDesc* desc = nullptr;
    if (SPV_SUCCESS == spvtools::LookupOperand(SPV_OPERAND_TYPE_CAPABILITY,
                                                uint32_t(capability), &desc)) {
        return std::string_view(desc->name().data());
    }
    return "Unknown";
}

} // namespace spirv_rewriter
