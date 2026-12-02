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

#include "spirv_rewriter/spirv_rewriter_capabilities.hpp"

#include <algorithm>
#include <cstdint>

namespace spirv_rewriter {

// ── Implementation details ──────────────────────────────────────────

namespace {

/**
 * @brief Helper to compute OR of multiple capability bitmasks.
 */
template <typename... T>
constexpr CapabilitySet or_caps(T... caps)
{
    return (caps | ...);
}

// ── Opcode → capability mapping ─────────────────────────────────────
// Based on SPIR-V 1.5 spec grammar table.
// Each instruction appears exactly once in this switch.
// Returns empty set (0) for instructions with no specific requirement.

CapabilitySet OpCapabilities(spv::Op opcode) noexcept
{
    switch (opcode) {
        // ── Core instructions (no capability required) ──────────────
        case spv::Op::OpNop:
        case spv::Op::OpUndef:
            return 0u;

        // ── Source / debugging ──────────────────────────────────────
        case spv::Op::OpSourceContinued:
        case spv::Op::OpSource:
        case spv::Op::OpSourceExtension:
        case spv::Op::OpName:
        case spv::Op::OpMemberName:
        case spv::Op::OpString:
        case spv::Op::OpLine:
            return 0u;

        // ── Annotations / decorations ───────────────────────────────
        case spv::Op::OpDecorate:
        case spv::Op::OpMemberDecorate:
        case spv::Op::OpDecorationGroup:
        case spv::Op::OpGroupDecorate:
        case spv::Op::OpGroupMemberDecorate:
            return 0u;

        // ── Module setup ────────────────────────────────────────────
        case spv::Op::OpCapability:
        case spv::Op::OpExtension:
        case spv::Op::OpExtInstImport:
        case spv::Op::OpExtInst:
            return 0u;

        // ── Memory model / entry point ──────────────────────────────
        case spv::Op::OpMemoryModel:
        case spv::Op::OpEntryPoint:
        case spv::Op::OpExecutionMode:
        case spv::Op::OpExecutionModeId:
            return kCapabilityShader;

        // ── Type declarations (no capability required) ──────────────
        case spv::Op::OpTypeVoid:
        case spv::Op::OpTypeInt:
        case spv::Op::OpTypeFloat:
        case spv::Op::OpTypeBool:
        case spv::Op::OpTypeVector:
        case spv::Op::OpTypeMatrix:
        case spv::Op::OpTypeImage:
        case spv::Op::OpTypeSampler:
        case spv::Op::OpTypeSampledImage:
        case spv::Op::OpTypeArray:
        case spv::Op::OpTypeRuntimeArray:
        case spv::Op::OpTypeStruct:
        case spv::Op::OpTypeOpaque:
        case spv::Op::OpTypePointer:
        case spv::Op::OpTypeForwardPointer:
        case spv::Op::OpTypeFunction:
        case spv::Op::OpTypeEvent:
        case spv::Op::OpTypeDeviceEvent:
        case spv::Op::OpTypeReserveId:
        case spv::Op::OpTypeQueue:
        case spv::Op::OpTypePipe:
        case spv::Op::OpTypePipeStorage:
        case spv::Op::OpTypeNamedBarrier:
            return 0u;

        // ── Constants ───────────────────────────────────────────────
        case spv::Op::OpConstantTrue:
        case spv::Op::OpConstantFalse:
        case spv::Op::OpConstant:
        case spv::Op::OpConstantComposite:
        case spv::Op::OpConstantSampler:
        case spv::Op::OpConstantNull:
        case spv::Op::OpSpecConstantTrue:
        case spv::Op::OpSpecConstantFalse:
        case spv::Op::OpSpecConstant:
        case spv::Op::OpSpecConstantComposite:
        case spv::Op::OpSpecConstantOp:
            return 0u;

        // ── Function ────────────────────────────────────────────────
        case spv::Op::OpFunction:
        case spv::Op::OpFunctionParameter:
        case spv::Op::OpFunctionEnd:
        case spv::Op::OpFunctionCall:
            return kCapabilityShader;

        // ── Variable ────────────────────────────────────────────────
        case spv::Op::OpVariable:
            return kCapabilityShader;

        // ── Image ───────────────────────────────────────────────────
        case spv::Op::OpImageTexelPointer:
        case spv::Op::OpSampledImage:
        case spv::Op::OpImageSampleImplicitLod:
        case spv::Op::OpImageSampleExplicitLod:
        case spv::Op::OpImageSampleDrefImplicitLod:
        case spv::Op::OpImageSampleDrefExplicitLod:
        case spv::Op::OpImageSampleProjImplicitLod:
        case spv::Op::OpImageSampleProjExplicitLod:
        case spv::Op::OpImageSampleProjDrefImplicitLod:
        case spv::Op::OpImageSampleProjDrefExplicitLod:
        case spv::Op::OpImageFetch:
        case spv::Op::OpImageGather:
        case spv::Op::OpImageDrefGather:
        case spv::Op::OpImageRead:
        case spv::Op::OpImageWrite:
        case spv::Op::OpImage:
            return or_caps(kCapabilityShader, kCapabilityImageBasic);

        // ── Image queries ───────────────────────────────────────────
        case spv::Op::OpImageQueryFormat:
        case spv::Op::OpImageQueryOrder:
        case spv::Op::OpImageQuerySizeLod:
        case spv::Op::OpImageQuerySize:
        case spv::Op::OpImageQueryLod:
        case spv::Op::OpImageQueryLevels:
        case spv::Op::OpImageQuerySamples:
            return or_caps(kCapabilityShader, kCapabilityImageBasic, kCapabilityImageQuery);

        // ── Load / Store ────────────────────────────────────────────
        case spv::Op::OpLoad:
        case spv::Op::OpStore:
            return kCapabilityShader;

        // ── Access chain ────────────────────────────────────────────
        case spv::Op::OpAccessChain:
        case spv::Op::OpInBoundsAccessChain:
            return kCapabilityShader;

        // ── Composite ───────────────────────────────────────────────
        case spv::Op::OpCompositeConstruct:
        case spv::Op::OpCompositeExtract:
        case spv::Op::OpCompositeInsert:
            return kCapabilityShader;

        // ── Type conversion ─────────────────────────────────────────
        case spv::Op::OpConvertFToU:
        case spv::Op::OpConvertFToS:
        case spv::Op::OpConvertSToF:
        case spv::Op::OpConvertUToF:
        case spv::Op::OpUConvert:
        case spv::Op::OpSConvert:
        case spv::Op::OpFConvert:
            return kCapabilityShader;

        // ── Pointer conversion ──────────────────────────────────────
        case spv::Op::OpConvertPtrToU:
        case spv::Op::OpConvertUToPtr:
        case spv::Op::OpPtrCastToGeneric:
        case spv::Op::OpGenericCastToPtr:
        case spv::Op::OpGenericCastToPtrExplicit:
            return or_caps(kCapabilityShader, kCapabilityGenericPointer);

        // ── Bitcast ─────────────────────────────────────────────────
        case spv::Op::OpBitcast:
            return kCapabilityShader;

        // ── Sign / negate ───────────────────────────────────────────
        case spv::Op::OpSNegate:
        case spv::Op::OpFNegate:
            return kCapabilityShader;

        // ── Arithmetic ──────────────────────────────────────────────
        case spv::Op::OpIAdd:
        case spv::Op::OpFAdd:
        case spv::Op::OpISub:
        case spv::Op::OpFSub:
        case spv::Op::OpIMul:
        case spv::Op::OpFMul:
        case spv::Op::OpUDiv:
        case spv::Op::OpSDiv:
        case spv::Op::OpFDiv:
        case spv::Op::OpUMod:
        case spv::Op::OpSRem:
        case spv::Op::OpSMod:
        case spv::Op::OpShiftRightLogical:
        case spv::Op::OpShiftRightArithmetic:
        case spv::Op::OpShiftLeftLogical:
        case spv::Op::OpBitwiseOr:
        case spv::Op::OpBitwiseXor:
        case spv::Op::OpBitwiseAnd:
        case spv::Op::OpNot:
        case spv::Op::OpBitFieldInsert:
        case spv::Op::OpBitFieldSExtract:
        case spv::Op::OpBitFieldUExtract:
        case spv::Op::OpBitReverse:
        case spv::Op::OpBitCount:
        case spv::Op::OpDPdx:
        case spv::Op::OpDPdy:
        case spv::Op::OpFwidth:
        case spv::Op::OpDPdxFine:
        case spv::Op::OpDPdyFine:
        case spv::Op::OpFwidthFine:
        case spv::Op::OpDPdxCoarse:
        case spv::Op::OpDPdyCoarse:
        case spv::Op::OpFwidthCoarse:
            return kCapabilityShader;

        // ── Extended arithmetic ─────────────────────────────────────
        case spv::Op::OpIAddCarry:
        case spv::Op::OpISubBorrow:
        case spv::Op::OpUMulExtended:
        case spv::Op::OpSMulExtended:
            return kCapabilityShader;

        // ── Comparison ──────────────────────────────────────────────
        case spv::Op::OpIEqual:
        case spv::Op::OpINotEqual:
        case spv::Op::OpUGreaterThan:
        case spv::Op::OpSGreaterThan:
        case spv::Op::OpUGreaterThanEqual:
        case spv::Op::OpSGreaterThanEqual:
        case spv::Op::OpULessThan:
        case spv::Op::OpSLessThan:
        case spv::Op::OpULessThanEqual:
        case spv::Op::OpSLessThanEqual:
        case spv::Op::OpFOrdEqual:
        case spv::Op::OpFOrdNotEqual:
        case spv::Op::OpFOrdLessThan:
        case spv::Op::OpFOrdGreaterThan:
        case spv::Op::OpFOrdLessThanEqual:
        case spv::Op::OpFOrdGreaterThanEqual:
        case spv::Op::OpFUnordEqual:
        case spv::Op::OpFUnordNotEqual:
        case spv::Op::OpFUnordLessThan:
        case spv::Op::OpFUnordGreaterThan:
        case spv::Op::OpFUnordLessThanEqual:
        case spv::Op::OpFUnordGreaterThanEqual:
            return kCapabilityShader;

        // ── Bit manipulation ────────────────────────────────────────
        case spv::Op::OpSignBitSet:
            return kCapabilityShader;

        // ── Floating-point special functions ────────────────────────
        case spv::Op::OpIsNan:
        case spv::Op::OpIsInf:
        case spv::Op::OpIsFinite:
        case spv::Op::OpIsNormal:
            return kCapabilityShader;

        // ── Logical ─────────────────────────────────────────────────
        case spv::Op::OpLogicalEqual:
        case spv::Op::OpLogicalNotEqual:
        case spv::Op::OpLogicalOr:
        case spv::Op::OpLogicalAnd:
        case spv::Op::OpLogicalNot:
        case spv::Op::OpSelect:
            return kCapabilityShader;

        // ── All / any (GroupNonUniform) ─────────────────────────────
        case spv::Op::OpAny:
        case spv::Op::OpAll:
        case spv::Op::OpGroupNonUniformAll:
        case spv::Op::OpGroupNonUniformAny:
            return or_caps(kCapabilityShader, kCapabilityGroupNonUniform);

        // ── Branch ──────────────────────────────────────────────────
        case spv::Op::OpBranch:
        case spv::Op::OpBranchConditional:
        case spv::Op::OpSwitch:
        case spv::Op::OpLabel:
        case spv::Op::OpPhi:
            return kCapabilityShader;

        // ── Loop ────────────────────────────────────────────────────
        case spv::Op::OpLoopMerge:
        case spv::Op::OpSelectionMerge:
        case spv::Op::OpLifetimeStart:
        case spv::Op::OpLifetimeStop:
            return kCapabilityShader;

        // ── Termination ─────────────────────────────────────────────
        case spv::Op::OpReturn:
        case spv::Op::OpReturnValue:
        case spv::Op::OpUnreachable:
        case spv::Op::OpKill:
        case spv::Op::OpTerminateInvocation:
            return kCapabilityShader;

        // ── Control barrier ─────────────────────────────────────────
        case spv::Op::OpControlBarrier:
            return kCapabilityShader;

        // ── Atomic storage ──────────────────────────────────────────
        case spv::Op::OpAtomicLoad:
        case spv::Op::OpAtomicStore:
        case spv::Op::OpAtomicExchange:
        case spv::Op::OpAtomicCompareExchange:
        case spv::Op::OpAtomicCompareExchangeWeak:
        case spv::Op::OpAtomicIIncrement:
        case spv::Op::OpAtomicIDecrement:
        case spv::Op::OpAtomicIAdd:
        case spv::Op::OpAtomicISub:
        case spv::Op::OpAtomicSMin:
        case spv::Op::OpAtomicUMin:
        case spv::Op::OpAtomicSMax:
        case spv::Op::OpAtomicUMax:
        case spv::Op::OpAtomicAnd:
        case spv::Op::OpAtomicOr:
        case spv::Op::OpAtomicXor:
        case spv::Op::OpMemoryBarrier:
            return or_caps(kCapabilityShader, kCapabilityAtomicStorage);

        // ── Group operations ────────────────────────────────────────
        case spv::Op::OpGroupAsyncCopy:
        case spv::Op::OpGroupAll:
        case spv::Op::OpGroupAny:
        case spv::Op::OpGroupBroadcast:
            return or_caps(kCapabilityShader, kCapabilityGroups);

        // ── GroupNonUniform vote ────────────────────────────────────
        case spv::Op::OpGroupNonUniformElect:
        case spv::Op::OpGroupNonUniformAllEqual:
        case spv::Op::OpGroupNonUniformBroadcast:
        case spv::Op::OpGroupNonUniformBroadcastFirst:
        case spv::Op::OpGroupNonUniformBallot:
        case spv::Op::OpGroupNonUniformInverseBallot:
        case spv::Op::OpGroupNonUniformBallotBitExtract:
        case spv::Op::OpGroupNonUniformBallotBitCount:
            return or_caps(kCapabilityShader, kCapabilityGroupNonUniform);

        // ── GroupNonUniform arithmetic ──────────────────────────────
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
        case spv::Op::OpGroupNonUniformLogicalXor:
            return or_caps(kCapabilityShader,
                           kCapabilityGroupNonUniform,
                           kCapabilityGroupNonUniformArithmetic);

        // ── GroupNonUniform shuffle ─────────────────────────────────
        case spv::Op::OpGroupNonUniformShuffle:
        case spv::Op::OpGroupNonUniformShuffleXor:
        case spv::Op::OpGroupNonUniformShuffleUp:
        case spv::Op::OpGroupNonUniformShuffleDown:
            return or_caps(kCapabilityShader, kCapabilityGroupNonUniform);

        // ── Subgroup shuffle INTEL ──────────────────────────────────
        case spv::Op::OpSubgroupShuffleINTEL:
        case spv::Op::OpSubgroupShuffleDownINTEL:
        case spv::Op::OpGroupIAdd:
        case spv::Op::OpGroupFAdd:
        case spv::Op::OpGroupFMin:
        case spv::Op::OpGroupUMin:
        case spv::Op::OpGroupSMin:
        case spv::Op::OpGroupFMax:
        case spv::Op::OpGroupUMax:
        case spv::Op::OpGroupSMax:
            return or_caps(kCapabilityShader, kCapabilityGroupNonUniform);

        // ── Addressing (Kernel) ─────────────────────────────────────
        case spv::Op::OpPtrAccessChain:
        case spv::Op::OpArrayLength:
        case spv::Op::OpGenericPtrMemSemantics:
            return or_caps(kCapabilityShader, kCapabilityAddresses);

        // ── Pipes ───────────────────────────────────────────────────
        case spv::Op::OpReadPipe:
        case spv::Op::OpWritePipe:
        case spv::Op::OpReservedReadPipe:
        case spv::Op::OpReservedWritePipe:
        case spv::Op::OpCommitReadPipe:
        case spv::Op::OpCommitWritePipe:
        case spv::Op::OpIsValidReserveId:
            return or_caps(kCapabilityShader, kCapabilityPipes);

        // ── Device enqueue ──────────────────────────────────────────
        case spv::Op::OpEnqueueKernel:
        case spv::Op::OpGetKernelNDrangeSubGroupCount:
        case spv::Op::OpGetKernelNDrangeMaxSubGroupSize:
        case spv::Op::OpGetKernelWorkGroupSize:
        case spv::Op::OpGetKernelPreferredWorkGroupSizeMultiple:
        case spv::Op::OpRetainEvent:
        case spv::Op::OpReleaseEvent:
        case spv::Op::OpCreateUserEvent:
        case spv::Op::OpSetUserEventStatus:
        case spv::Op::OpCaptureEventProfilingInfo:
        case spv::Op::OpGetDefaultQueue:
        case spv::Op::OpBuildNDRange:
        case spv::Op::OpGroupNonUniformRotateKHR:
            return kCapabilityShader;

        // ── Default: Shader ─────────────────────────────────────────
        default:
            return kCapabilityShader;
    }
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
    for (uint32_t bit = 0; bit < 64; ++bit) {
        if (missing_mask & (1ULL << bit)) {
            result.missing.insert(static_cast<spv::Capability>(bit));
        }
    }

    // Find unused capabilities (declared but not required)
    CapabilitySet unused_mask = declared_mask & ~required_mask;
    for (uint32_t bit = 0; bit < 64; ++bit) {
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
        if (inst.opcode() == spv::Op::OpCapability) {
            spv::Capability cap =
                static_cast<spv::Capability>(inst.words()[2]);
            return to_remove.find(cap) != to_remove.end();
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
    switch (capability) {
        case spv::Capability::CapabilityMatrix:
            return "Matrix";
        case spv::Capability::CapabilityShader:
            return "Shader";
        case spv::Capability::CapabilityGeometry:
            return "Geometry";
        case spv::Capability::CapabilityTessellation:
            return "Tessellation";
        case spv::Capability::CapabilityAddresses:
            return "Addresses";
        case spv::Capability::CapabilityLinkage:
            return "Linkage";
        case spv::Capability::CapabilityKernel:
            return "Kernel";
        case spv::Capability::CapabilityVector16:
            return "Vector16";
        case spv::Capability::CapabilityFloat16Buffer:
            return "Float16Buffer";
        case spv::Capability::CapabilityFloat16:
            return "Float16";
        case spv::Capability::CapabilityFloat64:
            return "Float64";
        case spv::Capability::CapabilityInt64:
            return "Int64";
        case spv::Capability::CapabilityInt64Atomics:
            return "Int64Atomics";
        case spv::Capability::CapabilityImageBasic:
            return "ImageBasic";
        case spv::Capability::CapabilityImageReadWrite:
            return "ImageReadWrite";
        case spv::Capability::CapabilityImageMipmap:
            return "ImageMipmap";
        case spv::Capability::CapabilityPipes:
            return "Pipes";
        case spv::Capability::CapabilityGroups:
            return "Groups";
        case spv::Capability::CapabilityDeviceEnqueue:
            return "DeviceEnqueue";
        case spv::Capability::CapabilityLiteralSampler:
            return "LiteralSampler";
        case spv::Capability::CapabilityAtomicStorage:
            return "AtomicStorage";
        case spv::Capability::CapabilityInt16:
            return "Int16";
        case spv::Capability::CapabilityTessellationPointSize:
            return "TessellationPointSize";
        case spv::Capability::CapabilityGeometryPointSize:
            return "GeometryPointSize";
        case spv::Capability::CapabilityImageGatherExtended:
            return "ImageGatherExtended";
        case spv::Capability::CapabilityStorageImageMultisample:
            return "StorageImageMultisample";
        case spv::Capability::CapabilityUniformBufferArrayDynamicIndexing:
            return "UniformBufferArrayDynamicIndexing";
        case spv::Capability::CapabilitySampledImageArrayDynamicIndexing:
            return "SampledImageArrayDynamicIndexing";
        case spv::Capability::CapabilityStorageBufferArrayDynamicIndexing:
            return "StorageBufferArrayDynamicIndexing";
        case spv::Capability::CapabilityStorageImageArrayDynamicIndexing:
            return "StorageImageArrayDynamicIndexing";
        case spv::Capability::CapabilityClipDistance:
            return "ClipDistance";
        case spv::Capability::CapabilityCullDistance:
            return "CullDistance";
        case spv::Capability::CapabilityImageCubeArray:
            return "ImageCubeArray";
        case spv::Capability::CapabilitySampleRateShading:
            return "SampleRateShading";
        case spv::Capability::CapabilityImageRect:
            return "ImageRect";
        case spv::Capability::CapabilitySampledRect:
            return "SampledRect";
        case spv::Capability::CapabilityGenericPointer:
            return "GenericPointer";
        case spv::Capability::CapabilityInt8:
            return "Int8";
        case spv::Capability::CapabilityInputAttachment:
            return "InputAttachment";
        case spv::Capability::CapabilitySparseResidency:
            return "SparseResidency";
        case spv::Capability::CapabilityMinLod:
            return "MinLod";
        case spv::Capability::CapabilitySampled1D:
            return "Sampled1D";
        case spv::Capability::CapabilityImage1D:
            return "Image1D";
        case spv::Capability::CapabilitySampledCubeArray:
            return "SampledCubeArray";
        case spv::Capability::CapabilitySampledBuffer:
            return "SampledBuffer";
        case spv::Capability::CapabilityImageBuffer:
            return "ImageBuffer";
        case spv::Capability::CapabilityImageMSArray:
            return "ImageMSArray";
        case spv::Capability::CapabilityStorageImageExtendedFormats:
            return "StorageImageExtendedFormats";
        case spv::Capability::CapabilityImageQuery:
            return "ImageQuery";
        case spv::Capability::CapabilityDerivativeControl:
            return "DerivativeControl";
        case spv::Capability::CapabilityInterpolationFunction:
            return "InterpolationFunction";
        case spv::Capability::CapabilityTransformFeedback:
            return "TransformFeedback";
        case spv::Capability::CapabilityGeometryStreams:
            return "GeometryStreams";
        case spv::Capability::CapabilityStorageImageReadWithoutFormat:
            return "StorageImageReadWithoutFormat";
        case spv::Capability::CapabilityStorageImageWriteWithoutFormat:
            return "StorageImageWriteWithoutFormat";
        case spv::Capability::CapabilityMultiViewport:
            return "MultiViewport";
        case spv::Capability::CapabilitySubgroupDispatch:
            return "SubgroupDispatch";
        case spv::Capability::CapabilityNamedBarrier:
            return "NamedBarrier";
        case spv::Capability::CapabilityPipeStorage:
            return "PipeStorage";
        case spv::Capability::CapabilityGroupNonUniform:
            return "GroupNonUniform";
        case spv::Capability::CapabilityGroupNonUniformVote:
            return "GroupNonUniformVote";
        case spv::Capability::CapabilityGroupNonUniformArithmetic:
            return "GroupNonUniformArithmetic";
        case spv::Capability::CapabilitySubgroupShuffleINTEL:
            return "SubgroupShuffleINTEL";
        default:
            return "Unknown";
    }
}

} // namespace spirv_rewriter
