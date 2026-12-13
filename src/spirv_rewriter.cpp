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

#include <algorithm>
#include <array>
#include <cstddef>
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "spirv_rewriter/spirv_rewriter.hpp"
#include "spirv_rewriter/spirv_rewriter_instruction_subclasses.hpp"
#include <spirv-tools/libspirv.h>
#include <spirv-tools/libspirv.hpp>
#include "/usr/include/spirv/unified1/GLSL.std.450.h"
#include <cstring>

namespace spirv_rewriter {

// ── Instruction ────────────────────────────────────────────────────────

namespace {

// Data-driven operand type lookup (sorted by enum value for binary search).
struct OperandTypeEntry {
    spv_operand_type_t code;
    const char* name;
};

constexpr std::array<OperandTypeEntry, 116> operand_type_table = {{
    {spv_operand_type_t::SPV_OPERAND_TYPE_ACCESS_SHAPE, "AccessShape"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_ACCESS_QUALIFIER, "AccessQualifier"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_ADDRESSING_MODEL, "AddressingModel"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_BUILT_IN, "BuiltIn"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_CAPABILITY, "Capability"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE, "ClDebug100CompositeType"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS, "ClDebug100Flags"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION, "ClDebug100Operation"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING, "ClDebug100BaseTypeAttrEncoding"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY, "ClDebug100ImportedEntity"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER, "ClDebug100TypeQualifier"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_COMPONENT_TYPE, "ComponentType"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT, "CooperativeMatrixLayout"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS, "CooperativeMatrixOperands"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE, "CooperativeMatrixReduce"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE, "CooperativeMatrixUse"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT, "CooperativeVectorMatrixLayout"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING, "DebugBaseTypeAttrEncoding"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE, "DebugCompositeType"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS, "DebugInfoFlags"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_DEBUG_OPERATION, "DebugOperation"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER, "DebugTypeQualifier"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_DIMENSIONALITY, "Dimensionality"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_EXECUTION_MODEL, "ExecutionModel"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_EXECUTION_MODE, "ExecutionMode"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_EXTENSION_INSTRUCTION_NUMBER, "LiteralExtensionInstructionNumber"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_FPENCODING, "FpEncoding"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_FPDENORM_MODE, "FpDenormMode"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_FPOPERATION_MODE, "FpOperationMode"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_FP_FAST_MATH_MODE, "FpFastMathMode"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_FP_ROUNDING_MODE, "FpRoundingMode"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE, "FragmentShadingRate"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_FUNCTION_CONTROL, "FunctionControl"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE, "FunctionParameterAttribute"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_GATHER_MODES, "GatherModes"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER, "HostAccessQualifier"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_ID, "Id"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_IMAGE, "Image"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE, "ImageChannelDataType"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER, "ImageChannelOrder"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER, "InitializationModeQualifier"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS, "KernelEnqFlags"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS, "KernelPropertyFlags"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO, "KernelProfilingInfo"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_LINKAGE_TYPE, "LinkageType"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_LITERAL_FLOAT, "LiteralFloat"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_LITERAL_INTEGER, "LiteralInteger"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_LITERAL_STRING, "LiteralString"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL, "LoadCacheControl"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_LOOP_CONTROL, "LoopControl"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS, "MatrixMultiplyAccumulateOperands"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_MEMORY_ACCESS, "MemoryAccess"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_MEMORY_MODEL, "MemoryModel"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID, "IdMemorySemantics"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_NAMED_MAXIMUM_NUMBER_OF_REGISTERS, "NamedMaxRegCount"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_ACCESS_QUALIFIER, "OptionalAccessQualifier"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_CAPABILITY, "OptionalCapability"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_COOPERATIVE_MATRIX_OPERANDS, "OptionalCooperativeMatrixOperands"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_CIV, "OptionalConstantId"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_FPENCODING, "OptionalFpEncoding"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_ID, "OptionalId"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_IMAGE, "OptionalImage"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_LITERAL_INTEGER, "OptionalLiteralInt"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_LITERAL_NUMBER, "OptionalLiteralNumber"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_LITERAL_STRING, "OptionalLiteralString"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS, "OptionalMatrixMultiplyAccumulateOperands"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS, "OptionalMemoryAccess"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_PACKED_VECTOR_FORMAT, "OptionalPackedVectorFormat"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_RAW_ACCESS_CHAIN_OPERANDS, "OptionalRawAccessChainOperands"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_TENSOR_OPERANDS, "OptionalTensorOperands"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_PACKED_VECTOR_FORMAT, "PackedVectorFormat"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS, "RawAccessChainOperands"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_RAY_FLAGS, "RayFlags"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE, "RayQueryCandidateIntersectionType"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE, "RayQueryCommittedIntersectionType"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION, "RayQueryIntersection"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID, "IdResult"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE, "SamplerAddressingMode"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE, "SamplerFilterMode"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT, "SamplerImageFormat"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SCOPE_ID, "IdScope"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SELECTION_CONTROL, "SelectionControl"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_BUILD_IDENTIFIER_FLAGS, "ShaderDebug100BuildIdentifierFlags"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE, "ShaderDebug100CompositeType"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS, "ShaderDebug100InfoFlags"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION, "ShaderDebug100Operation"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER, "ShaderDebug100TypeQualifier"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY, "ShaderDebug100ImportedEntity"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING, "ShaderDebug100BaseTypeAttrEncoding"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SOURCE_LANGUAGE, "SourceLanguage"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_SPEC_CONSTANT_OP_NUMBER, "LiteralSpecConstantOpNumber"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_STORAGE_CLASS, "StorageClass"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_STORE_CACHE_CONTROL, "StoreCacheControl"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS, "TensorAddressingOperands"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE, "TensorClampMode"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_TENSOR_OPERANDS, "TensorOperands"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_TYPED_LITERAL_NUMBER, "LiteralTypedNumber"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID, "IdType"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_VARIABLE_CAPABILITY, "VariableCapability"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_VARIABLE_ID, "VariableId"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_VARIABLE_ID_LITERAL_INTEGER, "VariableIdLiteralInt"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER, "VariableLiteralInt"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER_ID, "VariableLiteralIntId"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_NONE, "None"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_QUANTIZATION_MODES, "QuantizationModes"},
    {spv_operand_type_t::SPV_OPERAND_TYPE_OVERFLOW_MODES, "OverflowModes"},
}};

static bool operand_type_less(spv_operand_type_t lhs, const OperandTypeEntry& rhs) noexcept {
    return lhs < rhs.code;
}

static bool operand_type_entry_less(const OperandTypeEntry& lhs, spv_operand_type_t rhs) noexcept {
    return lhs.code < rhs;
}

// Map SPIRV-Tools operand type codes to human-readable names.
const char* operand_type_name_from_code(uint32_t code) noexcept
{
    spv_operand_type_t key = static_cast<spv_operand_type_t>(code);
    auto it = std::lower_bound(
        operand_type_table.begin(),
        operand_type_table.end(),
        key,
        operand_type_entry_less);

    if (it != operand_type_table.end() && it->code == key) {
        return it->name;
    }
    return "(unknown)";
}

// Data-driven opcode name lookup (sorted by enum value for binary search).
struct OpNameEntry {
    spv::Op opcode;
    const char* name;
};

constexpr std::array<OpNameEntry, 260> op_name_table = {{
    {spv::Op::OpAccessChain, "OpAccessChain"},
    {spv::Op::OpAll, "OpAll"},
    {spv::Op::OpAny, "OpAny"},
    {spv::Op::OpArrayLength, "OpArrayLength"},
    {spv::Op::OpAtomicAnd, "OpAtomicAnd"},
    {spv::Op::OpAtomicCompareExchange, "OpAtomicCompareExchange"},
    {spv::Op::OpAtomicCompareExchangeWeak, "OpAtomicCompareExchangeWeak"},
    {spv::Op::OpAtomicExchange, "OpAtomicExchange"},
    {spv::Op::OpAtomicIAdd, "OpAtomicIAdd"},
    {spv::Op::OpAtomicIDecrement, "OpAtomicIDecrement"},
    {spv::Op::OpAtomicIIncrement, "OpAtomicIIncrement"},
    {spv::Op::OpAtomicISub, "OpAtomicISub"},
    {spv::Op::OpAtomicLoad, "OpAtomicLoad"},
    {spv::Op::OpAtomicOr, "OpAtomicOr"},
    {spv::Op::OpAtomicSMax, "OpAtomicSMax"},
    {spv::Op::OpAtomicSMin, "OpAtomicSMin"},
    {spv::Op::OpAtomicStore, "OpAtomicStore"},
    {spv::Op::OpAtomicUMax, "OpAtomicUMax"},
    {spv::Op::OpAtomicUMin, "OpAtomicUMin"},
    {spv::Op::OpAtomicXor, "OpAtomicXor"},
    {spv::Op::OpBeginInvocationInterlockEXT, "OpBeginInvocationInterlockEXT"},
    {spv::Op::OpBitCount, "OpBitCount"},
    {spv::Op::OpBitFieldInsert, "OpBitFieldInsert"},
    {spv::Op::OpBitFieldSExtract, "OpBitFieldSExtract"},
    {spv::Op::OpBitFieldUExtract, "OpBitFieldUExtract"},
    {spv::Op::OpBitReverse, "OpBitReverse"},
    {spv::Op::OpBitcast, "OpBitcast"},
    {spv::Op::OpBitwiseAnd, "OpBitwiseAnd"},
    {spv::Op::OpBitwiseOr, "OpBitwiseOr"},
    {spv::Op::OpBitwiseXor, "OpBitwiseXor"},
    {spv::Op::OpBranch, "OpBranch"},
    {spv::Op::OpBranchConditional, "OpBranchConditional"},
    {spv::Op::OpCapability, "OpCapability"},
    {spv::Op::OpCompositeConstruct, "OpCompositeConstruct"},
    {spv::Op::OpCompositeExtract, "OpCompositeExtract"},
    {spv::Op::OpCompositeInsert, "OpCompositeInsert"},
    {spv::Op::OpConstant, "OpConstant"},
    {spv::Op::OpConstantComposite, "OpConstantComposite"},
    {spv::Op::OpConstantFalse, "OpConstantFalse"},
    {spv::Op::OpConstantNull, "OpConstantNull"},
    {spv::Op::OpConstantSampler, "OpConstantSampler"},
    {spv::Op::OpConstantTrue, "OpConstantTrue"},
    {spv::Op::OpControlBarrier, "OpControlBarrier"},
    {spv::Op::OpConvertFToS, "OpConvertFToS"},
    {spv::Op::OpConvertFToU, "OpConvertFToU"},
    {spv::Op::OpConvertSToF, "OpConvertSToF"},
    {spv::Op::OpConvertUToF, "OpConvertUToF"},
    {spv::Op::OpConvertUToPtr, "OpConvertUToPtr"},
    {spv::Op::OpCooperativeMatrixLengthKHR, "OpCooperativeMatrixLengthKHR"},
    {spv::Op::OpCooperativeMatrixLengthNV, "OpCooperativeMatrixLengthNV"},
    {spv::Op::OpCooperativeMatrixLoadKHR, "OpCooperativeMatrixLoadKHR"},
    {spv::Op::OpCooperativeMatrixLoadNV, "OpCooperativeMatrixLoadNV"},
    {spv::Op::OpCooperativeMatrixMulAddKHR, "OpCooperativeMatrixMulAddKHR"},
    {spv::Op::OpCooperativeMatrixMulAddNV, "OpCooperativeMatrixMulAddNV"},
    {spv::Op::OpCooperativeMatrixStoreKHR, "OpCooperativeMatrixStoreKHR"},
    {spv::Op::OpCooperativeMatrixStoreNV, "OpCooperativeMatrixStoreNV"},
    {spv::Op::OpCopyMemory, "OpCopyMemory"},
    {spv::Op::OpCopyMemorySized, "OpCopyMemorySized"},
    {spv::Op::OpCopyObject, "OpCopyObject"},
    {spv::Op::OpDPdx, "OpDPdx"},
    {spv::Op::OpDPdxCoarse, "OpDPdxCoarse"},
    {spv::Op::OpDPdxFine, "OpDPdxFine"},
    {spv::Op::OpDPdy, "OpDPdy"},
    {spv::Op::OpDPdyCoarse, "OpDPdyCoarse"},
    {spv::Op::OpDPdyFine, "OpDPdyFine"},
    {spv::Op::OpDecorate, "OpDecorate"},
    {spv::Op::OpDecorationGroup, "OpDecorationGroup"},
    {spv::Op::OpDot, "OpDot"},
    {spv::Op::OpEmitStreamVertex, "OpEmitStreamVertex"},
    {spv::Op::OpEmitVertex, "OpEmitVertex"},
    {spv::Op::OpEndInvocationInterlockEXT, "OpEndInvocationInterlockEXT"},
    {spv::Op::OpEndPrimitive, "OpEndPrimitive"},
    {spv::Op::OpEndStreamPrimitive, "OpEndStreamPrimitive"},
    {spv::Op::OpExecuteCallableKHR, "OpExecuteCallableKHR"},
    {spv::Op::OpFAdd, "OpFAdd"},
    {spv::Op::OpFConvert, "OpFConvert"},
    {spv::Op::OpFDiv, "OpFDiv"},
    {spv::Op::OpFMod, "OpFMod"},
    {spv::Op::OpFMul, "OpFMul"},
    {spv::Op::OpFNegate, "OpFNegate"},
    {spv::Op::OpFOrdEqual, "OpFOrdEqual"},
    {spv::Op::OpFOrdGreaterThan, "OpFOrdGreaterThan"},
    {spv::Op::OpFOrdGreaterThanEqual, "OpFOrdGreaterThanEqual"},
    {spv::Op::OpFOrdLessThan, "OpFOrdLessThan"},
    {spv::Op::OpFOrdLessThanEqual, "OpFOrdLessThanEqual"},
    {spv::Op::OpFOrdNotEqual, "OpFOrdNotEqual"},
    {spv::Op::OpFRem, "OpFRem"},
    {spv::Op::OpFSub, "OpFSub"},
    {spv::Op::OpFUnordEqual, "OpFUnordEqual"},
    {spv::Op::OpFUnordGreaterThan, "OpFUnordGreaterThan"},
    {spv::Op::OpFUnordGreaterThanEqual, "OpFUnordGreaterThanEqual"},
    {spv::Op::OpFUnordLessThan, "OpFUnordLessThan"},
    {spv::Op::OpFUnordLessThanEqual, "OpFUnordLessThanEqual"},
    {spv::Op::OpFUnordNotEqual, "OpFUnordNotEqual"},
    {spv::Op::OpFwidth, "OpFwidth"},
    {spv::Op::OpFwidthCoarse, "OpFwidthCoarse"},
    {spv::Op::OpFwidthFine, "OpFwidthFine"},
    {spv::Op::OpGenericCastToPtr, "OpGenericCastToPtr"},
    {spv::Op::OpGenericCastToPtrExplicit, "OpGenericCastToPtrExplicit"},
    {spv::Op::OpGenericPtrMemSemantics, "OpGenericPtrMemSemantics"},
    {spv::Op::OpGroupAsyncCopy, "OpGroupAsyncCopy"},
    {spv::Op::OpGroupDecorate, "OpGroupDecorate"},
    {spv::Op::OpGroupMemberDecorate, "OpGroupMemberDecorate"},
    {spv::Op::OpGroupNonUniformAll, "OpGroupNonUniformAll"},
    {spv::Op::OpGroupNonUniformAllEqual, "OpGroupNonUniformAllEqual"},
    {spv::Op::OpGroupNonUniformAny, "OpGroupNonUniformAny"},
    {spv::Op::OpGroupNonUniformBallot, "OpGroupNonUniformBallot"},
    {spv::Op::OpGroupNonUniformBitwiseAnd, "OpGroupNonUniformBitwiseAnd"},
    {spv::Op::OpGroupNonUniformBitwiseOr, "OpGroupNonUniformBitwiseOr"},
    {spv::Op::OpGroupNonUniformBitwiseXor, "OpGroupNonUniformBitwiseXor"},
    {spv::Op::OpGroupNonUniformBroadcast, "OpGroupNonUniformBroadcast"},
    {spv::Op::OpGroupNonUniformBroadcastFirst, "OpGroupNonUniformBroadcastFirst"},
    {spv::Op::OpGroupNonUniformElect, "OpGroupNonUniformElect"},
    {spv::Op::OpGroupNonUniformFAdd, "OpGroupNonUniformFAdd"},
    {spv::Op::OpGroupNonUniformFMax, "OpGroupNonUniformFMax"},
    {spv::Op::OpGroupNonUniformFMin, "OpGroupNonUniformFMin"},
    {spv::Op::OpGroupNonUniformFMul, "OpGroupNonUniformFMul"},
    {spv::Op::OpGroupNonUniformIAdd, "OpGroupNonUniformIAdd"},
    {spv::Op::OpGroupNonUniformIMul, "OpGroupNonUniformIMul"},
    {spv::Op::OpGroupNonUniformRotateKHR, "OpGroupNonUniformRotateKHR"},
    {spv::Op::OpGroupNonUniformSMax, "OpGroupNonUniformSMax"},
    {spv::Op::OpGroupNonUniformSMin, "OpGroupNonUniformSMin"},
    {spv::Op::OpGroupNonUniformShuffle, "OpGroupNonUniformShuffle"},
    {spv::Op::OpGroupNonUniformShuffleDown, "OpGroupNonUniformShuffleDown"},
    {spv::Op::OpGroupNonUniformShuffleUp, "OpGroupNonUniformShuffleUp"},
    {spv::Op::OpGroupNonUniformShuffleXor, "OpGroupNonUniformShuffleXor"},
    {spv::Op::OpGroupNonUniformUMax, "OpGroupNonUniformUMax"},
    {spv::Op::OpGroupNonUniformUMin, "OpGroupNonUniformUMin"},
    {spv::Op::OpIAdd, "OpIAdd"},
    {spv::Op::OpIAddCarry, "OpIAddCarry"},
    {spv::Op::OpIEqual, "OpIEqual"},
    {spv::Op::OpIMul, "OpIMul"},
    {spv::Op::OpINotEqual, "OpINotEqual"},
    {spv::Op::OpISub, "OpISub"},
    {spv::Op::OpISubBorrow, "OpISubBorrow"},
    {spv::Op::OpImage, "OpImage"},
    {spv::Op::OpImageDrefGather, "OpImageDrefGather"},
    {spv::Op::OpImageFetch, "OpImageFetch"},
    {spv::Op::OpImageGather, "OpImageGather"},
    {spv::Op::OpImageQueryFormat, "OpImageQueryFormat"},
    {spv::Op::OpImageQueryLevels, "OpImageQueryLevels"},
    {spv::Op::OpImageQueryLod, "OpImageQueryLod"},
    {spv::Op::OpImageQueryOrder, "OpImageQueryOrder"},
    {spv::Op::OpImageQuerySamples, "OpImageQuerySamples"},
    {spv::Op::OpImageQuerySize, "OpImageQuerySize"},
    {spv::Op::OpImageQuerySizeLod, "OpImageQuerySizeLod"},
    {spv::Op::OpImageRead, "OpImageRead"},
    {spv::Op::OpImageWrite, "OpImageWrite"},
    {spv::Op::OpInBoundsAccessChain, "OpInBoundsAccessChain"},
    {spv::Op::OpInBoundsPtrAccessChain, "OpInBoundsPtrAccessChain"},
    {spv::Op::OpIsFinite, "OpIsFinite"},
    {spv::Op::OpIsInf, "OpIsInf"},
    {spv::Op::OpIsNan, "OpIsNan"},
    {spv::Op::OpIsNormal, "OpIsNormal"},
    {spv::Op::OpKill, "OpKill"},
    {spv::Op::OpLabel, "OpLabel"},
    {spv::Op::OpLifetimeStart, "OpLifetimeStart"},
    {spv::Op::OpLifetimeStop, "OpLifetimeStop"},
    {spv::Op::OpLoad, "OpLoad"},
    {spv::Op::OpLogicalAnd, "OpLogicalAnd"},
    {spv::Op::OpLogicalEqual, "OpLogicalEqual"},
    {spv::Op::OpLogicalNot, "OpLogicalNot"},
    {spv::Op::OpLogicalNotEqual, "OpLogicalNotEqual"},
    {spv::Op::OpLogicalOr, "OpLogicalOr"},
    {spv::Op::OpLoopMerge, "OpLoopMerge"},
    {spv::Op::OpMatrixTimesMatrix, "OpMatrixTimesMatrix"},
    {spv::Op::OpMatrixTimesScalar, "OpMatrixTimesScalar"},
    {spv::Op::OpMatrixTimesVector, "OpMatrixTimesVector"},
    {spv::Op::OpMemberDecorate, "OpMemberDecorate"},
    {spv::Op::OpMemberName, "OpMemberName"},
    {spv::Op::OpMemoryBarrier, "OpMemoryBarrier"},
    {spv::Op::OpMemoryModel, "OpMemoryModel"},
    {spv::Op::OpNop, "OpNop"},
    {spv::Op::OpNot, "OpNot"},
    {spv::Op::OpOuterProduct, "OpOuterProduct"},
    {spv::Op::OpPhi, "OpPhi"},
    {spv::Op::OpPtrAccessChain, "OpPtrAccessChain"},
    {spv::Op::OpPtrCastToGeneric, "OpPtrCastToGeneric"},
    {spv::Op::OpQuantizeToF16, "OpQuantizeToF16"},
    {spv::Op::OpReturn, "OpReturn"},
    {spv::Op::OpReturnValue, "OpReturnValue"},
    {spv::Op::OpSConvert, "OpSConvert"},
    {spv::Op::OpSDiv, "OpSDiv"},
    {spv::Op::OpSGreaterThan, "OpSGreaterThan"},
    {spv::Op::OpSGreaterThanEqual, "OpSGreaterThanEqual"},
    {spv::Op::OpSLessThan, "OpSLessThan"},
    {spv::Op::OpSLessThanEqual, "OpSLessThanEqual"},
    {spv::Op::OpSMod, "OpSMod"},
    {spv::Op::OpSMulExtended, "OpSMulExtended"},
    {spv::Op::OpSNegate, "OpSNegate"},
    {spv::Op::OpSRem, "OpSRem"},
    {spv::Op::OpSampledImage, "OpSampledImage"},
    {spv::Op::OpSelect, "OpSelect"},
    {spv::Op::OpSelectionMerge, "OpSelectionMerge"},
    {spv::Op::OpShiftLeftLogical, "OpShiftLeftLogical"},
    {spv::Op::OpShiftRightArithmetic, "OpShiftRightArithmetic"},
    {spv::Op::OpShiftRightLogical, "OpShiftRightLogical"},
    {spv::Op::OpSignBitSet, "OpSignBitSet"},
    {spv::Op::OpSource, "OpSource"},
    {spv::Op::OpSourceContinued, "OpSourceContinued"},
    {spv::Op::OpSourceExtension, "OpSourceExtension"},
    {spv::Op::OpSpecConstant, "OpSpecConstant"},
    {spv::Op::OpSpecConstantComposite, "OpSpecConstantComposite"},
    {spv::Op::OpSpecConstantFalse, "OpSpecConstantFalse"},
    {spv::Op::OpSpecConstantOp, "OpSpecConstantOp"},
    {spv::Op::OpSpecConstantTrue, "OpSpecConstantTrue"},
    {spv::Op::OpStore, "OpStore"},
    {spv::Op::OpString, "OpString"},
    {spv::Op::OpSwitch, "OpSwitch"},
    {spv::Op::OpTraceRayKHR, "OpTraceRayKHR"},
    {spv::Op::OpTranspose, "OpTranspose"},
    {spv::Op::OpTypeArray, "OpTypeArray"},
    {spv::Op::OpTypeBool, "OpTypeBool"},
    {spv::Op::OpTypeCooperativeMatrixKHR, "OpTypeCooperativeMatrixKHR"},
    {spv::Op::OpTypeCooperativeMatrixNV, "OpTypeCooperativeMatrixNV"},
    {spv::Op::OpTypeDeviceEvent, "OpTypeDeviceEvent"},
    {spv::Op::OpTypeEvent, "OpTypeEvent"},
    {spv::Op::OpTypeFloat, "OpTypeFloat"},
    {spv::Op::OpTypeForwardPointer, "OpTypeForwardPointer"},
    {spv::Op::OpTypeFunction, "OpTypeFunction"},
    {spv::Op::OpTypeHitObjectEXT, "OpTypeHitObjectEXT"},
    {spv::Op::OpTypeImage, "OpTypeImage"},
    {spv::Op::OpTypeInt, "OpTypeInt"},
    {spv::Op::OpTypeMatrix, "OpTypeMatrix"},
    {spv::Op::OpTypeOpaque, "OpTypeOpaque"},
    {spv::Op::OpTypePipe, "OpTypePipe"},
    {spv::Op::OpTypePointer, "OpTypePointer"},
    {spv::Op::OpTypeQueue, "OpTypeQueue"},
    {spv::Op::OpTypeReserveId, "OpTypeReserveId"},
    {spv::Op::OpTypeRuntimeArray, "OpTypeRuntimeArray"},
    {spv::Op::OpTypeSampledImage, "OpTypeSampledImage"},
    {spv::Op::OpTypeSampler, "OpTypeSampler"},
    {spv::Op::OpTypeStruct, "OpTypeStruct"},
    {spv::Op::OpTypeVector, "OpTypeVector"},
    {spv::Op::OpTypeVoid, "OpTypeVoid"},
    {spv::Op::OpUConvert, "OpUConvert"},
    {spv::Op::OpUDiv, "OpUDiv"},
    {spv::Op::OpUGreaterThan, "OpUGreaterThan"},
    {spv::Op::OpUGreaterThanEqual, "OpUGreaterThanEqual"},
    {spv::Op::OpULessThan, "OpULessThan"},
    {spv::Op::OpULessThanEqual, "OpULessThanEqual"},
    {spv::Op::OpUMod, "OpUMod"},
    {spv::Op::OpUMulExtended, "OpUMulExtended"},
    {spv::Op::OpUndef, "OpUndef"},
    {spv::Op::OpUnreachable, "OpUnreachable"},
    {spv::Op::OpVariable, "OpVariable"},
    {spv::Op::OpVectorExtractDynamic, "OpVectorExtractDynamic"},
    {spv::Op::OpVectorInsertDynamic, "OpVectorInsertDynamic"},
    {spv::Op::OpVectorShuffle, "OpVectorShuffle"},
    {spv::Op::OpVectorTimesMatrix, "OpVectorTimesMatrix"},
    {spv::Op::OpVectorTimesScalar, "OpVectorTimesScalar"},
}};

static bool op_name_less(spv::Op lhs, const OpNameEntry& rhs) noexcept {
    return lhs < rhs.opcode;
}

static bool op_name_entry_less(const OpNameEntry& lhs, spv::Op rhs) noexcept {
    return lhs.opcode < rhs;
}

// Map SPIR-V Op codes to human-readable names.
const char* op_name(spv::Op opcode) noexcept
{
    auto it = std::lower_bound(
        op_name_table.begin(),
        op_name_table.end(),
        opcode,
        op_name_entry_less);

    if (it != op_name_table.end() && it->opcode == opcode) {
        // Handle duplicate opcodes (e.g. KHR/NV variants with same value):
        // scan forward for the last matching entry — the last one in the
        // sorted table wins (matches switch fall-through order).
        const auto* last = &*it;
        for (auto next = std::next(it); next != op_name_table.end() && next->opcode == opcode; ++next) {
            last = &*next;
        }
        return last->name;
    }
    return "(unknown_op)";
}

} // namespace

Instruction::Instruction(const uint32_t word_count)
    : word_count_(word_count), opcode_(0), result_id_(0), type_id_(0)
{
    words_.resize(word_count, 0);
}

Instruction::Instruction(const uint32_t word_count, const uint32_t opcode,
    const uint32_t result_id, const uint32_t type_id,
    std::vector<uint32_t> words, std::vector<Operand> operands)
    : word_count_(word_count), opcode_(opcode), result_id_(result_id),
      type_id_(type_id), words_(std::move(words)), operands_(std::move(operands))
{
}

spv::Op Instruction::opcode() const noexcept
{
    // Opcode is in the high 16 bits of the first word.
    return static_cast<spv::Op>(words_.front() & 0xFFFF);
}

uint16_t Instruction::word_count() const noexcept
{
    return static_cast<uint16_t>(word_count_);
}

uint32_t Instruction::result_id() const noexcept
{
    return result_id_;
}

uint32_t Instruction::type_id() const noexcept
{
    return type_id_;
}

std::span<const uint32_t> Instruction::words() const noexcept
{
    return words_;
}

std::vector<uint32_t>& Instruction::words()
{
    return words_;
}

std::span<uint32_t> Instruction::mutable_words() noexcept
{
    return words_;
}

uint32_t& Instruction::opcode()
{
    // Keep opcode_ in sync with words_[0]
    opcode_ = words_.front() & 0xFFFF;
    return opcode_;
}

std::span<const Instruction::Operand> Instruction::operands() const noexcept
{
    return operands_;
}

void Instruction::set_operands(const std::vector<Operand>& ops)
{
    operands_ = ops;
}

const char* Instruction::operand_type_name(const uint32_t type_code) noexcept
{
    return operand_type_name_from_code(type_code);
}

const char* Instruction::instruction_name() const noexcept
{
    return op_name(opcode());
}

const char* Instruction::operand_type_name() const noexcept
{
    if (!operands_.empty()) {
        return operand_type_name_from_code(operands_[0].type);
    }
    return "None";
}

uint32_t Instruction::operand_value_at(size_t index) const noexcept
{
    if (index >= operands_.size()) return 0;
    const Operand& op = operands_[index];
    if (op.offset < words_.size()) {
        return words_[op.offset];
    }
    return 0;
}

void Instruction::set_result_id(const uint32_t id) noexcept
{
    result_id_ = id;
    // Also update the raw words at the result_id operand offset
    std::span<uint32_t> w = mutable_words();
    for (const Operand& op : operands_) {
        if (op.type == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            w[op.offset] = id;
            break;
        }
    }
}

void Instruction::set_type_id(uint32_t id) noexcept
{
    type_id_ = id;
    // Update the raw word at the TYPE_ID operand offset, not blindly at w[1]
    // (w[1] is result_id for most opcodes, not type_id).
    std::span<uint32_t> w = mutable_words();
    for (const Operand& op : operands_) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            if (op.offset < w.size()) {
                // When type_id_offset == 0, w[0] is the opcode word.
                // Preserve the word count (high 16 bits) and opcode (low
                // 16 bits) while updating the opcode field to the new
                // type_id value.
                if (op.offset == 0) {
                    uint32_t opcode_bits = w[0] & 0xFFFF;
                    w[0] = (static_cast<uint32_t>(id) << 16) | opcode_bits;
                } else {
                    w[op.offset] = id;
                }
            }
            break;
        }
    }
}

void Instruction::set_opcode(uint32_t opcode) noexcept
{
    opcode_ = opcode;
    // Update the opcode word at position 0 (low 16 bits of words[0]).
    std::span<uint32_t> w = mutable_words();
    if (!w.empty()) {
        w[0] = (w[0] & 0xFFFF) | (opcode << 16);
    }
}

void Instruction::refresh_id_fields() noexcept
{
    uint32_t new_id = 0;
    uint32_t new_type_id = 0;
    for (const auto& op : operands_) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            if (op.offset < words_.size()) {
                new_id = words_[op.offset];
            }
        }
        else if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            if (op.offset < words_.size()) {
                new_type_id = words_[op.offset];
            }
        }
    }
    result_id_ = new_id;
    type_id_ = new_type_id;
}

void Instruction::mutate(std::function<void(std::span<uint32_t>)> mutator) noexcept
{
    // Apply the mutation to the raw words.
    mutator(mutable_words());

    // Re-sync word count if the callback grew/shrank the word array.
    const uint16_t new_wc = static_cast<uint16_t>(words().size());
    if (new_wc != word_count_) {
        resize(new_wc);
    }

    // Re-sync cached result_id_/type_id_ from the raw words so every consumer
    // sees consistent state after arbitrary word mutation.
    refresh_id_fields();
}

void Instruction::resize(const uint16_t new_word_count)
{
    const size_t old_size = words_.size();
    words_.resize(new_word_count, 0);
    // Adjust operand offsets if we grew
    for (Instruction::Operand& op : operands_) {
        if (op.offset >= static_cast<uint32_t>(old_size)) {
            op.offset += new_word_count - old_size;
        }
    }
    word_count_ = new_word_count;
}

std::vector<uint32_t> Instruction::serialize() const
{
    // Start with a copy of the raw words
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

    // Check if IdResultType/IdResult swap is needed for this opcode.
    // For opcodes where SPIRV-Tools reads IdResultType before IdResult
    // (e.g. OpConstant, OpConstantComposite), the builder places
    // words[1] = result_id, words[2] = type_id, but the parser expects
    // words[1] = type_id, words[2] = result_id. We detect this by
    // checking whether type_id_ differs from words[1].
    uint32_t opcode = static_cast<uint32_t>(words()[0] & 0xFFFF);
    bool needs_swap = false;

    if (opcode == static_cast<uint32_t>(spv::Op::OpConstant) ||
        opcode == static_cast<uint32_t>(spv::Op::OpConstantSampler) ||
        opcode == static_cast<uint32_t>(spv::Op::OpConstantNull) ||
        opcode == static_cast<uint32_t>(spv::Op::OpConstantTrue) ||
        opcode == static_cast<uint32_t>(spv::Op::OpConstantFalse) ||
        opcode == static_cast<uint32_t>(spv::Op::OpConstantComposite) ||
        opcode == static_cast<uint32_t>(spv::Op::OpVariable)) {
        if (2 < result.size() && result[1] != type_id_) {
            needs_swap = true;
        }
    } else {
        // Check operands for TypeId at offset 1 (general fallback).
        for (const auto& op : operands_) {
            if (op.type == static_cast<uint32_t>(
                    spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID) &&
                op.offset == 1) {
                if (2 < result.size() && result[1] != type_id_) {
                    needs_swap = true;
                }
                break;
            }
        }
    }

    if (needs_swap && result.size() >= 2) {
        uint32_t tmp = result[1];
        result[1] = result[2];
        result[2] = tmp;
    }

    return result;
}

// ── Module ─────────────────────────────────────────────────────────────

// Scan an instruction's operand words for @p id. Returns true if found.
// Used as the robust fallback when cached result_id_/type_id_ may be stale.
static bool find_id_in_operands(const Instruction& inst, uint32_t id) noexcept
{
    const auto& ops = inst.operands();
    for (const auto& op : ops) {
        if (op.offset < inst.words().size() &&
            inst.words()[op.offset] == id) {
            return true;
        }
    }
    return false;
}

// Return the value stored at this instruction's RESULT_ID operand offset,
// or 0 if the operand is missing. Used as a compact fallback for ID lookups
// when the cached result_id_ may be stale after a raw-word mutator.
static uint32_t get_result_id_from_operands(const Instruction& inst) noexcept
{
    for (const auto& op : inst.operands()) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            if (op.offset < inst.words().size()) {
                return inst.words()[op.offset];
            }
            break;
        }
    }
    return 0;
}

Module::Module(const uint32_t version, const uint32_t generator,
               const uint32_t bound)
    : version_(version), generator_(generator), bound_(bound)
{
}

std::unique_ptr<Module> Module::load(const std::string_view path)
{
    std::ifstream file(std::string(path), std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + std::string(path));
    }

    const std::streamsize file_size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<uint8_t> data(static_cast<size_t>(file_size));
    if (!file.read(reinterpret_cast<char*>(data.data()), file_size)) {
        throw std::runtime_error("Failed to read file: " + std::string(path));
    }

    return load(std::span(data));
}

std::unique_ptr<Module> Module::load(const std::span<const uint8_t> data)
{
    // Validate minimum size for header
    if (data.size() < Module::HeaderSize * sizeof(uint32_t)) {
        throw std::runtime_error("Input too small for SPIR-V header");
    }

    // Check magic number
    const uint32_t* words = reinterpret_cast<const uint32_t*>(data.data());
    if (words[0] != MagicNumber) {
        throw std::runtime_error("Invalid SPIR-V magic number: 0x" +
                                 std::to_string(words[0]));
    }

    const uint32_t version = words[1];

    // Validate SPIR-V version: major * 256 + minor.
    // SPIR-V versions range from 1.0 (0x00010000) to the latest (1.7 = 0x00010700).
    // We accept any version ≥ 1.0 and ≤ 1.7; versions beyond 1.7 are rejected
    // until this library is updated to support them.
    if (version < 0x00010000) {
        throw std::runtime_error(
            "SPIR-V version too old: 0x" + std::to_string(version) +
            " (minimum 1.0 = 0x00010000)");
    }
    if (version > 0x00010700) {
        throw std::runtime_error(
            "SPIR-V version too new: 0x" + std::to_string(version) +
            " (maximum 1.7 = 0x00010700)");
    }
    const uint32_t generator = words[2];
    const uint32_t bound = words[3];

    // Create module
    std::unique_ptr<Module> module(new Module(version, generator, bound));

    // Header callback
    spv_parsed_header_fn_t header_callback =
        [](void* user_data, spv_endianness_t, uint32_t, uint32_t, uint32_t, uint32_t id_bound, uint32_t) -> spv_result_t {
        auto* module = static_cast<Module*>(user_data);
        module->bound_ = id_bound;
        return SPV_SUCCESS;
    };

    // Instruction callback (spvBinaryParse has no internal id_to_type_id check).
    spv_parsed_instruction_fn_t instr_callback =
        [](void* user_data, const spv_parsed_instruction_t* parsed) -> spv_result_t {
        auto* module = static_cast<Module*>(user_data);

        const uint32_t num_words = parsed->num_words;
        auto inst = std::make_unique<Instruction>(num_words);

        // Copy words
        std::memcpy(inst->words_.data(), parsed->words,
                    num_words * sizeof(uint32_t));

        // Collect operands
        inst->opcode_ = parsed->opcode;
        inst->result_id_ = parsed->result_id;
        inst->type_id_ = parsed->type_id;

        // Debug: print parsed words for OpTypeMatrix
        if (parsed->opcode == 24) {
            std::cerr << "[LOAD] OpTypeMatrix parsed words:";
            for (int i = 0; i < num_words; ++i)
                std::cerr << " w[" << i << "]=" << parsed->words[i];
            std::cerr << std::endl;
        }

        // Fix: for instructions with a type operand (TypeId or Id), read from
        // raw words because SPIRV-Tools sets id_to_type_id before processing
        // the type operand (Id/TypeId is defined after ResultId in grammar
        // order but physically after it in the word stream).
        for (uint16_t i = 0; i < parsed->num_operands; ++i) {
            uint32_t op_type = parsed->operands[i].type;
            if (op_type == SPV_OPERAND_TYPE_TYPE_ID ||
                op_type == SPV_OPERAND_TYPE_ID) {
                if (parsed->operands[i].offset < num_words &&
                    parsed->operands[i].offset > 1) {
                    uint32_t raw_val = parsed->words[parsed->operands[i].offset];
                    if (inst->type_id_ == 0 && raw_val != 0) {
                        inst->type_id_ = raw_val;
                    }
                }
                break;
            }
        }

        if (parsed->result_id != 0) {
            // For type instructions (no Id operand after offset 1),
            // use self-reference so that references to them from
            // subsequent instructions aren't flagged as duplicates.
            bool is_type = true;
            for (uint16_t i = 0; i < parsed->num_operands; ++i) {
                if (parsed->operands[i].type == SPV_OPERAND_TYPE_ID ||
                    parsed->operands[i].type == SPV_OPERAND_TYPE_TYPE_ID) {
                    if (parsed->operands[i].offset > 1) {
                        is_type = false;
                        break;
                    }
                }
            }
            if (parsed->result_id != 0) {
                debug_print("PARSE_RID: result_id=%u opcode=%u num_words=%u\n",
                    parsed->result_id, parsed->opcode, parsed->num_words);
            }
            module->id_to_type_[parsed->result_id] =
                is_type ? parsed->result_id : inst->type_id_;
        }

        debug_print("PARSER[%zu]: opcode=%u result_id=%u type_id=%u "
                    "raw_type=%u num_words=%u num_ops=%u\n",
                    module->instructions_.size(), parsed->opcode,
                    parsed->result_id, inst->type_id_, parsed->type_id,
                    num_words, parsed->num_operands);
        // Debug: for OpConstant, print the type_id_to_number_type_info
        if (parsed->opcode == 43) {
            std::cerr << "PARSER DEBUG: OpConstant type_id=" << inst->type_id_ 
                      << " raw_type=" << parsed->type_id 
                      << " words[1]=" << (parsed->words ? parsed->words[1] : 0)
                      << " words[2]=" << (parsed->words ? parsed->words[2] : 0)
                      << std::endl;
        }
        if (parsed->opcode == 24) {
            std::cerr << "PARSER INST[" << module->instructions_.size() << "] after callback: words[1]=" << inst->words()[1] << " words[2]=" << inst->words()[2] << " words[3]=" << inst->words()[3] << " words[4]=" << inst->words()[4] << std::endl;
        }
        // Debug operands
        for (uint16_t i = 0; i < parsed->num_operands; ++i) {
            debug_print("  OP[%u] offset=%u type=%u\n",
                i, parsed->operands[i].offset, parsed->operands[i].type);
        }

        for (uint16_t i = 0; i < parsed->num_operands; ++i) {
            const spv_parsed_operand_t& op = parsed->operands[i];
            Instruction::Operand operand;
            operand.offset = op.offset;
            operand.type = static_cast<uint32_t>(op.type);
            operand.name = operand_type_name_from_code(static_cast<uint32_t>(op.type));
            inst->operands_.push_back(operand);
        }

        module->instructions_.push_back(std::move(inst));
        std::cerr << "[LOAD] callback #" << module->instructions_.size() << " result_id=" << parsed->result_id << " num_words=" << parsed->num_words << std::endl;
        return SPV_SUCCESS;
    };

    // Parse using spvBinaryParse (no internal id_to_type_id duplicate check).
    const size_t num_words = data.size() / sizeof(uint32_t);
    std::cerr << "[LOAD] binary size=" << data.size() << " num_words=" << num_words << std::endl;
    // Debug first 10 words of binary
    for (size_t i = 0; i < std::min(num_words, (size_t)10); ++i) {
        std::cerr << "[LOAD] w" << i << "=" << data[i*4] << std::endl;
    }
    spv_context_t* ctx = spvContextCreate(SPV_ENV_UNIVERSAL_1_5);
    spv_diagnostic diagnostic = nullptr;
    spv_result_t result = spvBinaryParse(
        ctx, module.get(), words, num_words,
        header_callback, instr_callback, &diagnostic);

    if (result != SPV_SUCCESS) {
        std::string msg = diagnostic ? diagnostic->error :
                          "Failed to parse SPIR-V binary";
        std::cerr << "[LOAD] Parse failed: " << msg << std::endl;
        if (diagnostic) spvDiagnosticDestroy(diagnostic);
        throw std::runtime_error(msg);
    }
    std::cerr << "[LOAD] Parse OK, parsed " << module->instructions_.size()
              << " instructions" << std::endl;

    spvContextDestroy(ctx);
    return module;
}

std::unique_ptr<Module> Module::load_with_verify(std::span<const uint8_t> data)
{
    std::unique_ptr<Module> module = load(data);

    std::string err = module->verify_integrity();
    if (!err.empty()) {
        throw std::runtime_error("Module integrity check failed after load: " + err);
    }

    return module;
}

std::unique_ptr<Module> Module::load_with_verify(std::string_view path)
{
    std::ifstream file(std::string(path), std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + std::string(path));
    }

    const std::streamsize file_size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<uint8_t> data(static_cast<size_t>(file_size));
    if (!file.read(reinterpret_cast<char*>(data.data()), file_size)) {
        throw std::runtime_error("Failed to read file: " + std::string(path));
    }

    return load_with_verify(std::span(data));
}

uint32_t Module::version() const noexcept
{
    return version_;
}

uint32_t Module::generator() const noexcept
{
    return generator_;
}

uint32_t Module::bound() const noexcept
{
    return bound_;
}

void Module::set_bound(const uint32_t b) noexcept
{
    bound_ = b;
}

const std::vector<std::unique_ptr<Instruction>>&
Module::instructions() const noexcept
{
    return instructions_;
}

std::vector<std::unique_ptr<Instruction>>& Module::instructions() noexcept
{
    return instructions_;
}

template<typename Vec>
static Instruction* find_first_impl(spv::Op opcode, const Vec& vec) noexcept
{
    for (const std::unique_ptr<Instruction>& inst : vec) {
        if (inst->opcode() == opcode) {
            return inst.get();
        }
    }
    return nullptr;
}

template<typename Vec>
static Instruction* find_by_id_impl(uint32_t id, const Vec& vec) noexcept
{
    for (const std::unique_ptr<Instruction>& inst : vec) {
        // Primary check: cached result_id_.
        if (inst->result_id() == id) {
            return inst.get();
        }
        // Robust fallback: check raw RESULT_ID operand value.
        if (get_result_id_from_operands(*inst) == id) {
            return inst.get();
        }
    }
    return nullptr;
}

// Template for opcode-based search — Ptr defaults to shared_ptr<Instruction>
template<typename Vec, typename Ptr = std::shared_ptr<Instruction>>
static std::vector<Ptr> find_all_impl(spv::Op opcode, const Vec& vec) noexcept
{
    std::vector<Ptr> results;
    for (const std::unique_ptr<Instruction>& inst : vec) {
        if (inst->opcode() == opcode) {
            results.push_back(Ptr(inst.get(), [](Instruction*) {}));
        }
    }
    return results;
}

std::shared_ptr<Instruction> Module::find_first(spv::Op opcode) noexcept
{
    if (Instruction* ptr = find_first_impl(opcode, instructions_)) {
        return std::shared_ptr<Instruction>(ptr, [](Instruction*) {});
    }
    return nullptr;
}

std::shared_ptr<Instruction> Module::find_by_id(const uint32_t id) noexcept
{
    if (Instruction* ptr = find_by_id_impl(id, instructions_)) {
        return std::shared_ptr<Instruction>(ptr, [](Instruction*) {});
    }
    return nullptr;
}

std::shared_ptr<const Instruction> Module::find_by_id(const uint32_t id) const noexcept
{
    if (Instruction* ptr = find_by_id_impl(id, instructions_)) {
        return std::shared_ptr<const Instruction>(ptr, [](Instruction*) {});
    }
    return nullptr;
}

std::shared_ptr<const Instruction> Module::find_first(spv::Op opcode) const noexcept
{
    if (Instruction* ptr = find_first_impl(opcode, instructions_)) {
        return std::shared_ptr<const Instruction>(ptr, [](Instruction*) {});
    }
    return nullptr;
}

std::vector<std::unique_ptr<Instruction>>::iterator
Module::erase(
    std::vector<std::unique_ptr<Instruction>>::iterator it) noexcept
{
    return instructions_.erase(it);
}

std::vector<std::unique_ptr<Instruction>>::iterator
Module::insert(std::vector<std::unique_ptr<Instruction>>::iterator where,
                std::unique_ptr<Instruction> inst)
{
    const int32_t insert_pos = static_cast<int32_t>(
        std::distance(instructions_.begin(), where));

    // Guard against an iterator from a different vector (negative distance).
    if (insert_pos < 0) return instructions_.end();

    // Debug: trace iterator positions
    debug_print("INSERT: inserting at pos %d, size before=%zu\n",
                insert_pos, instructions_.size());

    if (inst->result_id() >= bound_) {
        bound_ = inst->result_id() + 1;
    }

    auto ret = instructions_.insert(where, std::move(inst));
    debug_print("INSERT: returning new iterator at pos %td\n",
                std::distance(instructions_.begin(), ret));
    return ret;
}

std::shared_ptr<Instruction> Module::replace(
    std::vector<std::unique_ptr<Instruction>>::iterator it,
    std::unique_ptr<Instruction> new_inst,
    uint32_t old_id, uint32_t new_id) noexcept
{
    // Capture the old instruction's state BEFORE insert.
    // After insert, 'it' will point to the new instruction; the old one
    // moves to it+1 and will be erased.
    debug_print("REPLACE: entering, it->result_id()=%u, it->opcode()=%u\n",
                it->get()->result_id(), it->get()->opcode());
    const uint32_t old_type_id = it->get()->type_id();
    const uint32_t replaced_opcode_raw = it->get()->opcode();
    // Determine if the replaced instruction is a type instruction.
    // Check that the opcode is NOT one of the 12 non-type opcodes below.
    const uint32_t opcode = it->get()->opcode();
    debug_print("REPLACE: replaced opcode=%u, old_type_id=%u\n", opcode, old_type_id);
    // Data-driven non-type opcode check (sorted by enum value for binary search).
    static constexpr std::array<spv::Op, 13> non_type_opcode_values = {{
        spv::Op::OpConstantTrue,
        spv::Op::OpConstantFalse,
        spv::Op::OpConstant,
        spv::Op::OpConstantComposite,
        spv::Op::OpConstantSampler,
        spv::Op::OpConstantNull,
        spv::Op::OpFunction,
        spv::Op::OpFunctionCall,
        spv::Op::OpVariable,
        spv::Op::OpLoad,
        spv::Op::OpStore,
        spv::Op::OpLabel,
        spv::Op::OpExtInst,
    }};

    bool old_is_type = true;
    {
        auto it2 = std::lower_bound(
            non_type_opcode_values.begin(),
            non_type_opcode_values.end(),
            static_cast<spv::Op>(opcode),
            [](spv::Op lhs, spv::Op rhs) noexcept {
                return lhs < rhs;
            });
        if (it2 != non_type_opcode_values.end() && *it2 == static_cast<spv::Op>(opcode)) {
            old_is_type = false;
        }
    }

    // Insert before the iterator (old instruction shifts down by 1).
    debug_print("REPLACE: calling insert with it distance=%td, size before=%zu\n",
                std::distance(instructions_.begin(), it), instructions_.size());
    auto ret = insert(it, std::move(new_inst));
    debug_print("REPLACE: after insert, ret distance=%td\n",
                std::distance(instructions_.begin(), ret));
    debug_print("REPLACE: new instruction at ret, result_id=%u\n",
                ret->get()->result_id());
    it = ret;

    // Update bound_ for the new instruction's ID.
    if (new_id + 1 > bound_) {
        fprintf(stderr, "[WRAP] DEBUG: REPLACE updating bound from %u to %u (new_id=%u)\\n", bound_, new_id + 1, new_id);
        bound_ = new_id + 1;
    } else if (new_id != 0) {
        fprintf(stderr, "[WRAP] DEBUG: REPLACE skipping bound update (new_id=%u, bound_=%u)\\n", new_id, bound_);
    }

    // Remap all references from old_id to new_id across all instructions
    // except the new one (at it). The new instruction already has result_id
    // = new_id, so we don't want to remap it.
    // Always remap and erase when old_id != 0 (even when old_id == new_id,
    // the remap is a no-op but erase is needed to remove the old instruction).
    if (old_id != 0) {
        uint32_t current_bound = bound_;
        Instruction* skip = it->get();
        debug_print("REPLACE: remap loop, old_id=%u new_id=%u old_is_type=%d old_type=%u\n",
                    old_id, new_id, old_is_type, old_type_id);
        for (auto& instr : instructions_) {
            if (instr.get() == skip) continue;
            remap_id_references(*instr, old_id, new_id, old_is_type, old_type_id);
            // Fix word count to match actual words size after remap
            if (static_cast<uint16_t>(instr->words().size()) != instr->word_count()) {
                instr->mutable_words()[0] = (static_cast<uint32_t>(instr->words().size()) << 16) | instr->opcode();
            }
        }
        // Update bound after remapping (remap_id_references may update bound_
        // for result_id changes, but we need to preserve the bound set by insert).
        // Actually remap_id_references modifies bound_ which is fine since
        // it's the same module's bound_.
        // The only issue is if insert already set bound_ > current_bound —
        // in that case we should keep the larger value.
        bound_ = std::max(bound_, current_bound);
        // Now erase the old instruction (at it+1 after insert).
        erase(std::next(it));
    }

    // ── debug: dump module state after replace ──
    debug_print("REPLACE: after replace, instructions.size()=%u, bound=%u\n",
                (unsigned)instructions_.size(), bound_);

    // Debug: check the new instruction specifically
    debug_print("REPLACE: new_inst at it->result_id()=%u type_id=%u\n",
                it->get()->result_id(), it->get()->type_id());

    size_t wc_sum = 0;
    for (size_t idx = 0; idx < instructions_.size(); ++idx) {
        wc_sum += instructions_[idx]->word_count();
        if (instructions_[idx]->word_count() != instructions_[idx]->words().size()) {
            debug_print("REPLACE: MISMATCH at [%zu]: wc=%u words().size()=%zu\n",
                        idx, instructions_[idx]->word_count(),
                        instructions_[idx]->words().size());
        }
        if (instructions_[idx]->word_count() > 0) {
            const Instruction* i = instructions_[idx].get();
            debug_print("REPLACE: [%zu] opcode=%u result_id=%u type_id=%u words().size()=%zu word_count=%u words=[",
                        idx, i->opcode(), i->result_id(), i->type_id(),
                        i->words().size(), i->word_count());
            for (uint16_t w = 0; w < i->word_count(); ++w) {
                if (w > 0) debug_print(",");
                debug_print("%u", i->words()[w]);
            }
            debug_print("]\n");
        }
    }
    debug_print("REPLACE: total wc_sum=%u\n", (unsigned)wc_sum);

    // Return shared_ptr to the newly inserted instruction.
    return std::shared_ptr<Instruction>(it->get(), [](Instruction*) {});
}

// ── Module::replace_all ────────────────────────────────────────────

size_t Module::replace_all(
    std::function<bool(const Instruction&)> predicate,
    std::function<std::pair<size_t, uint32_t>(const Instruction&)> selector) noexcept
{
    // Simple bulk-replacement: find all matching instructions, then
    // call replace_operand on each one (same pattern as the single-
    // instruction replace used by the ExtInst replacement tests).
    size_t count = 0;
    for (std::unique_ptr<Instruction>& inst : instructions_) {
        if (predicate(*inst)) {
            std::pair<size_t, uint32_t> sel = selector(*inst);
            replace_operand(*inst, sel.first, sel.second);
            ++count;
        }
    }
    return count;
}

void Module::modify_instruction(
    Instruction& inst,
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{
    // Snapshot old state
    const uint32_t old_id = inst.result_id();
    const uint32_t old_type_id = inst.type_id();

    // Apply mutation
    mutator(inst.mutable_words());

    // Update word count if it changed
    const uint16_t new_wc = static_cast<uint16_t>(inst.words().size());
    if (new_wc != inst.word_count()) {
        inst.resize(new_wc);
    }

    // Update bound and sync cached fields by scanning the operands list
    // for the authoritative RESULT_ID and TYPE_ID offsets. This is robust
    // against opcodes where result_id/type_id are not at words[1]/words[2]
    // (e.g. OpVariable: ResultType ResultId StorageClass).
    debug_print("[MODIFY_INST] inst op=%s words[1]=%u words[2]=%u operands.size()=%zu\n",
                inst.instruction_name(), inst.words()[1], inst.words()[2],
                inst.operands().size());
    uint32_t new_id = 0;
    uint32_t new_type_id = 0;
    for (const auto& op : inst.operands()) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            if (op.offset < inst.words().size()) {
                new_id = inst.words()[op.offset];
            }
        }
        else if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            if (op.offset < inst.words().size()) {
                new_type_id = inst.words()[op.offset];
            }
        }
    }

    // Sync cached fields with raw words so linear scans see updated values.
    if (inst.result_id_ != new_id) {
        inst.result_id_ = new_id;
    }
    if (inst.type_id_ != new_type_id) {
        inst.type_id_ = new_type_id;
    }

    if (new_id >= bound_) {
        bound_ = new_id + 1;
    }
    if (new_type_id != old_type_id && new_type_id != old_id) {
        if (new_type_id >= bound_) {
            bound_ = new_type_id + 1;
        }
    }
}




void Module::replace_operand(Instruction& inst, const size_t operand_index,
                             const uint32_t value) noexcept
{
    const std::span<const Instruction::Operand>& ops = inst.operands();
    if (operand_index >= ops.size()) return;

    const uint32_t offset = ops[operand_index].offset;
    inst.mutable_words()[offset] = value;

    // Update bound_ if the replaced operand is a RESULT_ID or TYPE_ID.
    const uint32_t operand_type = ops[operand_index].type;
    if (operand_type == static_cast<uint32_t>(
            spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID) ||
        operand_type == static_cast<uint32_t>(
            spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
        if (value >= bound_) {
            bound_ = value + 1;
        }
    }
}

// ── Functions ────────────────────────────────────────────────────────

std::vector<FunctionInfo> Module::functions() const noexcept
{
    std::vector<FunctionInfo> result;

    for (size_t i = 0; i < instructions_.size(); ++i) {
        if (instructions_[i]->opcode() != spv::Op::OpFunction) continue;

        const Instruction* inst = instructions_[i].get();
        if (inst->words().size() < 5) continue; // OpFunction needs wc=5 minimum

        // Try subclass first for typed access
        if (auto fn = spirv_rewriter::as<spirv_rewriter::FunctionInstruction>(
                const_cast<Instruction*>(inst))) {
            FunctionInfo fi;
            fi.id = inst->result_id();
            fi.return_type_id = inst->words()[1];
            fi.type_id = fn->function_type_id();
            fi.function_control = fn->function_control();
            fi.begin_instr = i;

            // Find matching OpFunctionEnd
            size_t end_idx = size_t(-1);
            for (size_t j = i + 1; j < instructions_.size(); ++j) {
                if (instructions_[j]->opcode() == spv::Op::OpFunctionEnd) {
                    end_idx = j;
                    break;
                }
            }
            if (end_idx == size_t(-1)) continue;
            fi.end_instr = end_idx;

            // Collect parameter IDs
            for (size_t k = i + 1; k < end_idx; ++k) {
                if (instructions_[k]->opcode() == spv::Op::OpFunctionParameter) {
                    const auto& param_words = instructions_[k]->words();
                    if (param_words.size() >= 3) {
                        fi.parameter_ids.push_back(param_words[2]);
                    }
                }
            }

            result.push_back(std::move(fi));
        } else {
            // Fallback for plain Instruction from Module::load
            FunctionInfo fallback_fn;
            fallback_fn.id = inst->result_id();
            fallback_fn.return_type_id = inst->words()[1];
            fallback_fn.type_id = inst->words()[4];
            fallback_fn.function_control = inst->words()[3];
            fallback_fn.begin_instr = i;

            size_t end_idx = size_t(-1);
            for (size_t j = i + 1; j < instructions_.size(); ++j) {
                if (instructions_[j]->opcode() == spv::Op::OpFunctionEnd) {
                    end_idx = j;
                    break;
                }
            }
            if (end_idx == size_t(-1)) continue;
            fallback_fn.end_instr = end_idx;

            for (size_t k = i + 1; k < end_idx; ++k) {
                if (instructions_[k]->opcode() == spv::Op::OpFunctionParameter) {
                    const auto& param_words = instructions_[k]->words();
                    if (param_words.size() >= 3) {
                        fallback_fn.parameter_ids.push_back(param_words[2]);
                    }
                }
            }

            result.push_back(std::move(fallback_fn));
        }
    }

    return result;
}

std::shared_ptr<Instruction> Module::find_function(uint32_t id) noexcept
{
    for (std::unique_ptr<Instruction>& inst : instructions_) {
        if (inst->opcode() != spv::Op::OpFunction) continue;
        // Primary check: cached result_id_.
        if (inst->result_id() == id) {
            return std::shared_ptr<Instruction>(inst.get(),
                [](Instruction*) {});
        }
        // Robust fallback: check raw RESULT_ID operand value.
        if (get_result_id_from_operands(*inst) == id) {
            return std::shared_ptr<Instruction>(inst.get(),
                [](Instruction*) {});
        }
    }
    return nullptr;
}

std::shared_ptr<const Instruction> Module::find_function(uint32_t id) const noexcept
{
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        if (inst->opcode() != spv::Op::OpFunction) continue;
        // Primary check: cached result_id_.
        if (inst->result_id() == id) {
            return std::shared_ptr<const Instruction>(inst.get(),
                [](Instruction*) {});
        }
        // Robust fallback: check raw RESULT_ID operand value.
        if (get_result_id_from_operands(*inst) == id) {
            return std::shared_ptr<const Instruction>(inst.get(),
                [](Instruction*) {});
        }
    }
    return nullptr;
}

// ── Blocks ───────────────────────────────────────────────────────────

namespace {

// Block-terminator opcodes (sorted for binary search).
static constexpr std::array<spv::Op, 7> terminator_opcode_values = {{
    spv::Op::OpBranch,
    spv::Op::OpBranchConditional,
    spv::Op::OpKill,
    spv::Op::OpReturn,
    spv::Op::OpReturnValue,
    spv::Op::OpSwitch,
    spv::Op::OpUnreachable,
}};

static bool is_block_terminator(spv::Op op) noexcept
{
    auto it = std::lower_bound(
        terminator_opcode_values.begin(),
        terminator_opcode_values.end(),
        op,
        [](spv::Op lhs, spv::Op rhs) noexcept {
            return lhs < rhs;
        });
    return it != terminator_opcode_values.end() && *it == op;
}

// Process a terminator instruction, adding predecessor edges to the
// given blocks. The caller is responsible for adding successor IDs.
static void add_predecessor_edges(spv::Op op,
                                  const std::span<const uint32_t>& words,
                                  uint32_t source_label,
                                  std::vector<BasicBlock>& blocks) noexcept
{
    switch (op) {
        case spv::Op::OpBranch:
            if (words.size() >= 2) {
                for (BasicBlock& blk : blocks) {
                    if (blk.label_id == words[1]) {
                        blk.predecessors.push_back(source_label);
                        break;
                    }
                }
            }
            break;
        case spv::Op::OpBranchConditional:
            if (words.size() >= 4) {
                for (BasicBlock& blk : blocks) {
                    if (blk.label_id == words[2] || blk.label_id == words[3]) {
                        blk.predecessors.push_back(source_label);
                        break;
                    }
                }
            }
            break;
        case spv::Op::OpSwitch:
            if (words.size() >= 4) {
                for (BasicBlock& blk : blocks) {
                    for (size_t w = 2; w + 1 < words.size(); w += 2) {
                        if (blk.label_id == words[w + 1]) {
                            blk.predecessors.push_back(source_label);
                            break;
                        }
                    }
                    if (blk.label_id == words[2]) {
                        blk.predecessors.push_back(source_label);
                        break;
                    }
                }
            }
            break;
        default:
            // OpReturn, OpReturnValue, OpKill, OpUnreachable — no
            // explicit successors.
            break;
    }
}

} // namespace

std::vector<BasicBlock> Module::blocks(uint32_t function_id) const noexcept
{
    std::shared_ptr<const Instruction> fn_inst = find_function(function_id);
    if (!fn_inst) return {};

    // Find this instruction's index to get begin_instr.
    size_t begin_instr = size_t(-1);
    for (size_t i = 0; i < instructions_.size(); ++i) {
        if (instructions_[i].get() == fn_inst.get()) {
            begin_instr = i;
            break;
        }
    }
    if (begin_instr == size_t(-1)) return {};

    // Find matching OpFunctionEnd.
    size_t end_instr = size_t(-1);
    for (size_t i = begin_instr + 1; i < instructions_.size(); ++i) {
        if (instructions_[i]->opcode() == spv::Op::OpFunctionEnd) {
            end_instr = i;
            break;
        }
    }
    if (end_instr == size_t(-1)) return {};

    std::vector<BasicBlock> result;
    size_t start = begin_instr + 1; // skip OpFunction
    size_t end = end_instr;         // OpFunctionEnd excluded

    // Scan for OpLabel instructions and build blocks.
    size_t block_start = start;
    uint32_t block_label_id = 0;

    for (size_t i = start; i < end; ++i) {
        spv::Op op = static_cast<spv::Op>(instructions_[i]->opcode());

        if (op == spv::Op::OpLabel) {
            // Finalize previous block if any.
            if (block_start != i && block_label_id != 0) {
                BasicBlock blk;
                blk.label_id = block_label_id;
                blk.label_instr = block_start - 1;
                blk.end_instr = i - 1;
                result.push_back(std::move(blk));
            }
            block_start = i + 1;
            block_label_id = instructions_[i]->result_id();
        } else if (is_block_terminator(op)) {
            if (block_label_id != 0) {
                BasicBlock blk;
                blk.label_id = block_label_id;
                blk.label_instr = block_start - 1;
                blk.end_instr = i;
                result.push_back(std::move(blk));
                block_label_id = 0;
                block_start = i + 1;
            }
        }
    }

    // Finalize last block if any.
    if (block_label_id != 0) {
        BasicBlock blk;
        blk.label_id = block_label_id;
        blk.label_instr = block_start - 1;
        blk.end_instr = end - 1;
        result.push_back(std::move(blk));
    }

    // Helper lambda: extract successor IDs from a terminator.
    auto extract_successors = [](spv::Op op,
                                  const std::span<const uint32_t>& words,
                                  std::vector<uint32_t>& out) {
        switch (op) {
            case spv::Op::OpBranch:
                if (words.size() >= 2) out.push_back(words[1]);
                break;
            case spv::Op::OpBranchConditional:
                if (words.size() >= 4) {
                    out.push_back(words[2]);
                    out.push_back(words[3]);
                }
                break;
            case spv::Op::OpSwitch:
                if (words.size() >= 4) {
                    out.push_back(words[2]);
                    for (size_t w = 4; w + 1 < words.size(); w += 2)
                        out.push_back(words[w + 1]);
                }
                break;
            default:
                break; // no explicit successors
        }
    };

    // Build predecessor/successor edges.
    for (size_t i = 0; i < result.size(); ++i) {
        BasicBlock& blk = result[i];

        // 1. Process the block's own terminator for explicit successors.
        {
            spv::Op term_op = static_cast<spv::Op>(
                instructions_[blk.end_instr]->opcode());
            const auto& words = instructions_[blk.end_instr]->words();
            std::vector<uint32_t> succs;
            extract_successors(term_op, words, succs);
            blk.successors.insert(blk.successors.end(),
                                  succs.begin(), succs.end());
            add_predecessor_edges(term_op, words, blk.label_id, result);
        }

        // 2. Scan from blk.end_instr + 1 for implicit successor via next
        // OpLabel, and additional terminators.
        for (size_t j = blk.end_instr + 1; j < end; ++j) {
            spv::Op op = static_cast<spv::Op>(
                instructions_[j]->opcode());

            if (op == spv::Op::OpLabel) {
                uint32_t target_id = instructions_[j]->result_id();
                // Avoid duplicating successors already added from the
                // explicit terminator.
                bool already_present = false;
                for (uint32_t succ : blk.successors) {
                    if (succ == target_id) {
                        already_present = true;
                        break;
                    }
                }
                if (!already_present) {
                    blk.successors.push_back(target_id);
                    for (BasicBlock& other : result) {
                        if (other.label_id == target_id) {
                            other.predecessors.push_back(blk.label_id);
                            break;
                        }
                    }
                }
                break;
            } else if (is_block_terminator(op)) {
                const auto& words = instructions_[j]->words();
                extract_successors(op, words, blk.successors);
                add_predecessor_edges(op, words, blk.label_id, result);
            }
        }
    }

    return result;
}

// ── find_all ──────────────────────────────────────────────────────────

std::vector<std::shared_ptr<const Instruction>>
Module::find_all(const spv::Op opcode) const noexcept
{
    return find_all_impl<std::vector<std::unique_ptr<Instruction>>,
                         std::shared_ptr<const Instruction>>(opcode, instructions_);
}

std::vector<std::shared_ptr<Instruction>>
Module::find_all_mut(const spv::Op opcode) noexcept
{
    return find_all_impl<std::vector<std::unique_ptr<Instruction>>>(opcode, instructions_);
}

// ── find_all_referencing ─────────────────────────────────────────────

// Check whether an instruction matches the given decoration target/decor.
static bool is_matching_decoration(const Instruction& inst,
                                   uint32_t target_id, spv::Decoration decor) noexcept
{
    if (auto dec = spirv_rewriter::as<spirv_rewriter::DecorateInstruction>(
            const_cast<Instruction*>(&inst))) {
        return dec->target() == target_id && dec->decoration() == static_cast<uint32_t>(decor);
    }
    return false;
}

// Check whether an instruction matches the given capability.
static bool is_matching_capability(const Instruction& inst,
                                   spv::Capability capability) noexcept
{
    if (auto cap = spirv_rewriter::as<spirv_rewriter::CapabilityInstruction>(
            const_cast<Instruction*>(&inst))) {
        return cap->capability() == capability;
    }
    return false;
}

// Find the first instruction matching (OpDecorate, target_id, decor)
// Returns iterator to it, or end() if not found.
static std::vector<std::unique_ptr<Instruction>>::iterator
find_decoration_it(std::vector<std::unique_ptr<Instruction>>& vec,
                   uint32_t target_id, spv::Decoration decor) noexcept
{
    for (std::vector<std::unique_ptr<Instruction>>::iterator it = vec.begin(); it != vec.end(); ++it) {
        if (is_matching_decoration(**it, target_id, decor)) {
            return it;
        }
    }
    return vec.end();
}

template<typename Vec, typename Ptr>
static std::vector<Ptr> find_all_referencing_impl(
    const uint32_t id, const Vec& vec) noexcept
{
    std::vector<Ptr> results;
    for (const std::unique_ptr<Instruction>& inst : vec) {
        bool found = inst->result_id() == id || inst->type_id() == id;
        // Robust fallback: scan all operand words (cached fields may be
        // stale after a raw-word mutator).
        if (!found) {
            found = find_id_in_operands(*inst, id);
        }
        if (found) {
            results.push_back(Ptr(inst.get(),
                [](Instruction*) {}));
        }
    }
    return results;
}

std::vector<std::shared_ptr<const Instruction>>
Module::find_all_referencing(const uint32_t id) const noexcept
{
    return find_all_referencing_impl<std::vector<std::unique_ptr<Instruction>>,
                                      std::shared_ptr<const Instruction>>(id, instructions_);
}

std::vector<std::shared_ptr<Instruction>>
Module::find_all_referencing_mut(const uint32_t id) noexcept
{
    return find_all_referencing_impl<std::vector<std::unique_ptr<Instruction>>,
                                      std::shared_ptr<Instruction>>(id, instructions_);
}

bool Module::erase_by_id(const uint32_t id) noexcept
{
    for (auto it = instructions_.begin(); it != instructions_.end(); ++it) {
        // Check cached result_id_ first for fast path.
        if ((*it)->result_id() == id) {
            debug_print("[LOWER_MAT] erase_by_id(%u) -> erased result_id=%u opcode=%u\n",
                        id, (*it)->result_id(), (*it)->opcode());
            // Determine if the erased instruction is a type instruction.
            // Type instructions are all opcodes except the 12 non-type ones
            // listed below. For type instructions, type_id fields should be
            // remapped to new_id (the erased type's own result_id).
            const uint32_t erased_opcode = (*it)->opcode();
            static constexpr std::array<spv::Op, 13> non_type_opcode_values = {{
                spv::Op::OpConstantTrue,
                spv::Op::OpConstantFalse,
                spv::Op::OpConstant,
                spv::Op::OpConstantComposite,
                spv::Op::OpConstantSampler,
                spv::Op::OpConstantNull,
                spv::Op::OpFunction,
                spv::Op::OpFunctionCall,
                spv::Op::OpVariable,
                spv::Op::OpLoad,
                spv::Op::OpStore,
                spv::Op::OpLabel,
                spv::Op::OpExtInst,
            }};
            bool erased_is_type = true;
            {
                auto it2 = std::lower_bound(
                    non_type_opcode_values.begin(),
                    non_type_opcode_values.end(),
                    static_cast<spv::Op>(erased_opcode),
                    [](spv::Op lhs, spv::Op rhs) noexcept {
                        return lhs < rhs;
                    });
                if (it2 != non_type_opcode_values.end() && *it2 == static_cast<spv::Op>(erased_opcode)) {
                    erased_is_type = false;
                }
            }
            // For type instructions, old_type_id = result_id (self-reference).
            // For non-type instructions, old_type_id = type_id.
            const uint32_t erased_type_id = (*it)->type_id();
            const uint32_t old_type_id = erased_is_type ? id : erased_type_id;
            // Remap all references from the erased instruction's result_id
            // to its type_id (or to its own result_id for types).
            for (auto &instr : instructions_) {
                if (instr.get() == it->get()) continue;
                remap_id_references(*instr, id, erased_type_id, erased_is_type, old_type_id);
                if (static_cast<uint16_t>(instr->words().size()) != instr->word_count()) {
                    instr->mutable_words()[0] = (static_cast<uint32_t>(instr->words().size()) << 16) | instr->opcode();
                }
            }
            erase(it);
            return true;
        }
        // Robust fallback: check raw RESULT_ID operand value.
        if (get_result_id_from_operands(*(*it)) == id) {
            debug_print("[LOWER_MAT] erase_by_id(%u) -> erased (raw) result_id=%u opcode=%u\n",
                        id, get_result_id_from_operands(*(*it)), (*it)->opcode());
            const uint32_t erased_opcode = (*it)->opcode();
            static constexpr std::array<spv::Op, 13> non_type_opcode_values = {{
                spv::Op::OpConstantTrue,
                spv::Op::OpConstantFalse,
                spv::Op::OpConstant,
                spv::Op::OpConstantComposite,
                spv::Op::OpConstantSampler,
                spv::Op::OpConstantNull,
                spv::Op::OpFunction,
                spv::Op::OpFunctionCall,
                spv::Op::OpVariable,
                spv::Op::OpLoad,
                spv::Op::OpStore,
                spv::Op::OpLabel,
                spv::Op::OpExtInst,
            }};
            bool erased_is_type = true;
            {
                auto it2 = std::lower_bound(
                    non_type_opcode_values.begin(),
                    non_type_opcode_values.end(),
                    static_cast<spv::Op>(erased_opcode),
                    [](spv::Op lhs, spv::Op rhs) noexcept {
                        return lhs < rhs;
                    });
                if (it2 != non_type_opcode_values.end() && *it2 == static_cast<spv::Op>(erased_opcode)) {
                    erased_is_type = false;
                }
            }
            const uint32_t erased_type_id = (*it)->type_id();
            const uint32_t old_type_id = erased_is_type ? id : erased_type_id;
            for (auto &instr : instructions_) {
                if (instr.get() == it->get()) continue;
                remap_id_references(*instr, id, erased_type_id, erased_is_type, old_type_id);
                if (static_cast<uint16_t>(instr->words().size()) != instr->word_count()) {
                    instr->mutable_words()[0] = (static_cast<uint32_t>(instr->words().size()) << 16) | instr->opcode();
                }
            }
            erase(it);
            return true;
        }
    }
    return false;
}

// ── create_instruction ───────────────────────────────────────────────

std::unique_ptr<Instruction>
Module::create_instruction(const std::span<const uint32_t> words)
{
    if (words.size() < 1) return nullptr;
    const uint32_t raw = words[0];
    const uint32_t opcode_val = raw & 0xFFFF;
    const uint32_t word_count_raw = raw >> 16;

#ifdef SPIRV_REWRITER_DEBUG
    debug_print("CREATE_INSTR_START: opcode=%u word_count=%u\n", opcode_val, word_count_raw);
#endif

    // word_count_raw may encode just the count, or count|opcode
    uint32_t word_count = word_count_raw;
    if (word_count < 2) {
        word_count = static_cast<uint32_t>(words.size());
    }

    if (word_count < 1 || word_count != words.size()) {
        return nullptr;
    }

    std::unique_ptr<Instruction> inst(new Instruction(word_count));
    std::memcpy(inst->words_.data(), words.data(), word_count * sizeof(uint32_t));

    inst->opcode_ = static_cast<uint32_t>(opcode_val);

    // ── Parse operands via SPIRV-Tools callback so that create_instruction()
    //    instructions get correct type_id/result_id offsets ────────────────
    spv_context_t* ctx = spvContextCreate(SPV_ENV_UNIVERSAL_1_5);
    if (ctx) {
        // Build a tiny module header so spvBinaryParse can parse the
        // instruction correctly.
        std::vector<uint32_t> buf(5 + static_cast<size_t>(word_count));
        buf[0] = 0x07230203u;              // magic
        buf[1] = 0x00010000u;              // SPIR-V 1.0
        buf[2] = 0x00000000u;              // generator
        buf[3] = 0x00010000u;              // bound=65536 (large enough)
        buf[4] = 0x00000001u;              // 1 instruction
        std::memcpy(&buf[5], words.data(), word_count * sizeof(uint32_t));

        spv_parsed_instruction_t parsed = {};
        spv_parsed_instruction_fn_t cb =
            [](void* user_data,
               const spv_parsed_instruction_t* pi) -> spv_result_t {
                *(spv_parsed_instruction_t*)user_data = *pi;
                return SPV_SUCCESS;
            };
        spvBinaryParse(ctx, &parsed, buf.data(), buf.size(), nullptr, cb,
                       nullptr);
        if (parsed.num_operands > 0) {
#ifdef SPIRV_REWRITER_DEBUG
            debug_print("CREATE_INSTR: parsed %u operands for opcode=%u\\n",
                        parsed.num_operands, opcode_val);
            for (uint16_t i = 0; i < parsed.num_operands; ++i) {
                debug_print("  OP[%u] offset=%u type=%u\\n", i,
                            parsed.operands[i].offset,
                            parsed.operands[i].type);
            }
#endif
            for (uint16_t i = 0; i < parsed.num_operands; ++i) {
                Instruction::Operand operand;
                operand.offset = parsed.operands[i].offset;
                operand.type = parsed.operands[i].type;
                operand.name =
                    operand_type_name_from_code(parsed.operands[i].type);
                inst->operands_.push_back(operand);
            }
            inst->result_id_ = parsed.result_id;
            inst->type_id_ = parsed.type_id;
            // For instructions where type_id comes from offset>1, use raw
            // word value (matches load() behaviour for OpConstantComposite
            // etc.)
            for (uint16_t i = 0; i < parsed.num_operands; ++i) {
                uint32_t op_type = parsed.operands[i].type;
                if (op_type == SPV_OPERAND_TYPE_TYPE_ID ||
                    op_type == SPV_OPERAND_TYPE_ID) {
                    if (parsed.operands[i].offset < word_count &&
                        parsed.operands[i].offset > 1) {
                        uint32_t raw_val = words[parsed.operands[i].offset];
                        if (raw_val != inst->type_id_) {
                            inst->type_id_ = raw_val;
                        }
                    }
                    break;
                }
            }
        }
        spvContextDestroy(ctx);
    }

    // For opcodes where type_id comes before result_id, swap them.
    const spv::Op op = static_cast<spv::Op>(opcode_val);
    if (op == spv::Op::OpBitFieldInsert ||
        op == spv::Op::OpBitFieldSExtract ||
        op == spv::Op::OpBitFieldUExtract) {
        uint32_t tmp = inst->result_id_;
        inst->result_id_ = inst->type_id_;
        inst->type_id_ = tmp;
    }

    return inst;
}

// ── remap_id_references ──────────────────────────────────────────────

void Module::remap_id_references(Instruction& inst, const uint32_t old_id,
                                 const uint32_t new_id,
                                 const bool old_is_type,
                                 const uint32_t old_type_id) noexcept
{
    if (old_id == new_id) return;

    debug_print("REMAP: checking inst type_id=%u, old_id=%u, new_id=%d, old_is_type=%d, old_type=%u\n",
                inst.type_id_, old_id, new_id, old_is_type, old_type_id);

    std::span<uint32_t> w = inst.mutable_words();

    // Find the offsets for ResultId and TypeId from the operand list
    // (they vary by opcode: e.g. OpBitFieldInsert has TypeId at offset 1
    //  and ResultId at offset 2, unlike most ops where it's reversed)
    uint32_t result_id_offset = 0;
    uint32_t type_id_offset = 0;
#ifdef SPIRV_REWRITER_DEBUG
    debug_print("  REMAP_OPS: inst result_id=%u type_id=%u operands_.size()=%zu\n",
                inst.result_id_, inst.type_id_, inst.operands_.size());
    for (const auto& op : inst.operands_) {
        debug_print("    OP offset=%u type=%u\n", op.offset, op.type);
    }
#endif
    for (const auto& op : inst.operands_) {
        if (op.type == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            result_id_offset = op.offset;
        }
        else if (op.type == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            type_id_offset = op.offset;
        }
        else if (type_id_offset == 0 &&
                 op.type == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID) &&
                 op.offset > 1) {
            type_id_offset = op.offset;
        }
    }

    // Update cached result_id and raw words at the correct offset
    if (inst.result_id_ == old_id) {
        inst.set_result_id(new_id);
        w[result_id_offset] = new_id;
        if (new_id >= bound_) {
            bound_ = new_id + 1;
        }
    }

    // Update cached type_id:
    // If type_id matches old_id, we need to update it. When the replaced
    // instruction is a type, type_id should be updated to new_id.
    // When the replaced instruction is NOT a type (e.g. OpVariable),
    // type_id was pointing to the old instruction's result_id — update
    // it to the old instruction's actual type_id instead (so the
    // instruction's type field still points to a type).
    if (inst.type_id_ == old_id) {
        uint32_t new_type_id = old_type_id;  // default: the old instruction's type
        if (old_is_type) {
            new_type_id = new_id;  // replaced a type, remap to new type
        } else if (old_type_id != old_id) {
            // Replaced a non-type instruction whose type_id differs from its
            // result_id (e.g. OpFunction wrapping an ExtInst). The type_id
            // field should point to the new instruction's own result_id, not
            // the old instruction's type_id. This prevents the wrapper's
            // type_id from diverging after the second replace().
            new_type_id = new_id;
        }
        // If the old instruction's type_id itself pointed to old_id
        // (e.g. a variable whose type_id happens to equal its own result_id
        // after a previous remap), update it to new_id as well.
        if (new_type_id == old_id) {
            new_type_id = new_id;
        }
        debug_print("REMAP_TYPE: type_id %u -> %u (old_type=%u, old_is_type=%d) w.size()=%u type_id_offset=%u w[type_id_offset]=%u w[1]=%u\n",
                    inst.type_id_, new_type_id, old_type_id, old_is_type, w.size(), type_id_offset,
                    type_id_offset < w.size() ? w[type_id_offset] : 0, w.size() > 1 ? w[1] : 0);
        if (type_id_offset < w.size()) {
            inst.set_type_id(new_type_id);
            w[type_id_offset] = new_type_id;
            // For opcodes like OpConstantComposite the TYPE_ID operand
            // is at offset 1 (the result_id field), while the actual
            // type field lives at a later offset (e.g. offset 2).
            // Find that offset and update it too so the serialized
            // binary matches what the parser reads.
            for (const auto& op : inst.operands_) {
                if (op.type == static_cast<uint32_t>(
                        spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID) ||
                    op.type == static_cast<uint32_t>(
                        spv_operand_type_t::SPV_OPERAND_TYPE_ID)) {
                    if (op.offset > 1 && op.offset < w.size() &&
                        w[op.offset] == old_id) {
                        w[op.offset] = new_type_id;
                        break;
                    }
                }
            }
        } else {
            debug_print("REMAP_TYPE: offset out of bounds\n");
        }
    }

    // Update all ID-type operand words (not literal operands like
    // LiteralInteger which are raw numeric values, not references).
    for (Instruction::Operand& op : inst.operands_) {
        if (op.type == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID) ||
            op.type == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID) ||
            op.type == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            if (op.offset < w.size() && w[op.offset] == old_id) {
                w[op.offset] = new_id;
            }
        }
    }

    // Fix: the remap may have changed the opcode-encoded word count in
    // words[0] (e.g. the first operand word may equal old_id).  Rebuild
    // the opcode word from the actual span size so the encoding is correct
    // regardless of what the caller's cached word_count says.
    const uint32_t opcode_val = static_cast<uint32_t>(inst.opcode()) & 0xFFFF;
    const uint32_t actual_size = static_cast<uint32_t>(w.size());
    if ((w[0] >> 16) != actual_size) {
        w[0] = (actual_size << 16) | opcode_val;
    }
    // Preserve the original opcode value in case the remap loop changed it.
    // The Remap may have set w[0] to (old_size << 16) | new_id when old_id
    // matches the opcode word itself.  Ensure the low 16 bits are correct.
    if ((w[0] & 0xFFFF) != opcode_val) {
        w[0] = ((w[0] >> 16) << 16) | opcode_val;
    }
    // Sync cached type_id_ with the restored raw word.
    // When type_id_offset == 0 the opcode word holds the type_id in its
    // low 16 bits (the opcode), while the high 16 bits are the word count.
    uint32_t cached = inst.type_id();
    if (type_id_offset < w.size()) {
        uint32_t raw_type_id = w[type_id_offset];
        // For type_id_offset==0, extract just the opcode (low 16 bits)
        // rather than the full opcode word (which includes word count).
        if (type_id_offset == 0) {
            raw_type_id = w[0] & 0xFFFF;
        }
        if (raw_type_id != cached) {
            uint32_t saved_wc = w[0] >> 16;  // Save word count before set_type_id
            inst.set_type_id(raw_type_id);
            // set_type_id may overwrite w[0] when type_id_offset == 0.
            // Restore the word count (high 16 bits) that set_type_id clobbered.
            if (type_id_offset == 0) {
                w[0] = (saved_wc << 16) | (w[0] & 0xFFFF);
            }
        }
    }
}

void Module::add_decoration(uint32_t target_id, spv::Decoration decor,
                            std::span<const uint32_t> operands)
{
    // Check if an existing OpDecorate matches
    std::vector<std::unique_ptr<Instruction>>::iterator it = find_decoration_it(instructions_, target_id, decor);
    if (it != instructions_.end()) {
        // Found matching decoration — append additional operands
        std::unique_ptr<Instruction>& inst = *it;
        for (const uint32_t val : operands) {
            const uint32_t offset = static_cast<uint32_t>(inst->words_.size());
            inst->words_.push_back(val);

            Instruction::Operand op;
            op.offset = offset;
            op.type = 0;
            op.name = "Additional";
            inst->operands_.push_back(op);
        }

        // Update word count in the first word
        inst->mutable_words()[0] =
            (static_cast<uint32_t>(inst->word_count() + operands.size()) << 16) |
            (inst->opcode() & 0xFFFF);
        inst->resize(static_cast<uint16_t>(inst->words().size()));
        return;
    }

    // No matching decoration — create new OpDecorate
    // Word layout: [opcode+count, target_id, decor, ...operands]
    const uint16_t wc = static_cast<uint16_t>(3 + operands.size());
    std::unique_ptr<Instruction> new_inst(new Instruction(wc));
    new_inst->mutable_words()[0] =
        (static_cast<uint32_t>(wc) << 16) | spv::Op::OpDecorate;
    new_inst->mutable_words()[1] = target_id;
    new_inst->mutable_words()[2] = static_cast<uint32_t>(decor);
    for (size_t i = 0; i < operands.size(); ++i) {
        new_inst->mutable_words()[3 + i] = operands[i];
    }

    // Insert at the end of the original decoration chain (after the last
    // OpDecorate/OpMemberDecorate near the start of the module) so that
    // decorations remain in the annotation section, before any types.
    // Scan from the beginning for the last OpDecorate/OpMemberDecorate
    // that appears before the first type instruction.
    // Reserve capacity first so that subsequent inserts don't reallocate
    // and invalidate iterators that may still be in use.
    debug_print("ADD_DEC: before reserve: capacity=%zu size=%zu\n",
                instructions_.capacity(), instructions_.size());
    instructions_.reserve(instructions_.size() + 1);
    debug_print("ADD_DEC: after reserve: capacity=%zu size=%zu\n",
                instructions_.capacity(), instructions_.size());
    auto insert_it = instructions_.begin();
    for (auto it = instructions_.begin(); it != instructions_.end(); ++it)
    {
        if ((*it)->opcode() == spv::Op::OpDecorate ||
            (*it)->opcode() == spv::Op::OpMemberDecorate)
        {
            insert_it = std::next(it);
        }
        // Stop after we hit the first type instruction (OpType*).
        else if ((*it)->opcode() >= static_cast<uint32_t>(spv::Op::OpTypeVoid) &&
                 (*it)->opcode() <= static_cast<uint32_t>(spv::Op::OpTypeForwardPointer))
        {
            break;
        }
    }
    insert(insert_it, std::move(new_inst));
}

bool Module::remove_decoration(uint32_t target_id, spv::Decoration decor)
{
    std::vector<std::unique_ptr<Instruction>>::iterator it = find_decoration_it(instructions_, target_id, decor);
    if (it != instructions_.end()) {
        erase(it);
        return true;
    }
    return false;
}

std::span<const uint32_t> Module::find_decoration(uint32_t target_id,
                                                  spv::Decoration decor) const noexcept
{
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        if (is_matching_decoration(*inst, target_id, decor)) {
            // Return operands starting at word[3]
            return {inst->words().data() + 3,
                    static_cast<size_t>(inst->word_count()) - 3};
        }
    }
    return {};
}

bool Module::add_capability(spv::Capability capability)
{
    // Idempotent: return false if the capability already exists.
    for (const auto& inst : instructions_) {
        if (is_matching_capability(*inst, capability)) {
            return false;
        }
    }

    // Create a new OpCapability instruction.
    // Layout: [opcode+count, capability_value] (2 words, no result/type ID)
    std::unique_ptr<Instruction> new_inst(new Instruction(2));
    new_inst->mutable_words()[0] =
        (static_cast<uint32_t>(2) << 16) | spv::Op::OpCapability;
    new_inst->mutable_words()[1] = static_cast<uint32_t>(capability);

    // Insert after OpMemoryModel (which is typically near the start).
    // If no OpMemoryModel exists, insert at the beginning of the module
    // (before any types or annotations) to satisfy SPIR-V structural rules.
    std::vector<std::unique_ptr<Instruction>>::iterator insert_pos = instructions_.begin();
    for (auto it = instructions_.begin(); it != instructions_.end(); ++it) {
        if (*it && (*it)->opcode() == spv::Op::OpMemoryModel) {
            insert_pos = std::next(it);
            break;
        }
    }
    insert(insert_pos, std::move(new_inst));
    return true;
}

bool Module::remove_capability(spv::Capability capability)
{
    for (auto it = instructions_.begin(); it != instructions_.end(); ++it) {
        if (is_matching_capability(**it, capability)) {
            erase(it);
            return true;
        }
    }
    return false;
}

std::shared_ptr<const Instruction> Module::find_capability(spv::Capability capability) const noexcept
{
    for (const auto& inst : instructions_) {
        if (is_matching_capability(*inst, capability)) {
            return std::shared_ptr<const Instruction>(inst.get(), [](Instruction*) {});
        }
    }
    return nullptr;
}

// ── Module::modify_vector_width ───────────────────────────────────────

uint32_t Module::modify_vector_width(
    uint32_t old_vector_type_id, uint32_t new_component_count) noexcept
{
    if (new_component_count < 1) return 0;

    // 1. Find the old OpTypeVector instruction.
    auto old_vec = find_by_id(old_vector_type_id);
    if (!old_vec || old_vec->opcode() != static_cast<uint32_t>(spv::Op::OpTypeVector))
        return 0;

    // 2. Extract component type.
    //    For 5-word layout: [wc+Op, result_type, result_id, component_type,
    //    component_count] → component_type at words[3].
    //    For 4-word layout (SPIRV-Tools implicit): [wc+Op, result_id,
    //    type_id, component_type, count] → component_type at words[3].
    //    For make_type_vector's compact layout: [wc+Op, result_id,
    //    component_type, count] → component_type at words[2].
    const auto& old_words = old_vec->words();
    if (old_words.size() < 3) return 0;

    // Try to find component_type via operands (type=SPV_OPERAND_TYPE_ID at
    // offset > 2 is the canonical ID_REF).  Fall back to words[2] for
    // compact 4-word vectors created by make_type_vector.
    uint32_t component_type_id = 0;
    for (const auto& op : old_vec->operands()) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_ID) &&
            op.offset > 2 && op.offset < old_words.size()) {
            component_type_id = old_words[op.offset];
            break;
        }
    }
    if (component_type_id == 0) {
        // Fallback: for 4-word compact vectors, component_type is at words[2].
        component_type_id = old_words[2];
    }

    // 3. If scalarizing (new_component_count == 1), create a new scalar
    //    component type if the old component is itself a vector.
    uint32_t new_component_id = component_type_id;

    if (new_component_count == 1) {
        auto comp_inst = find_by_id(component_type_id);
        if (comp_inst && comp_inst->opcode() == static_cast<uint32_t>(spv::Op::OpTypeVector)) {
            // Old component is a vector (e.g. vec4<vec2> → vec4<float>).
            // Recursively scalarize: find the underlying scalar.
            // Standard layout: [wc+Op, result_type, result_id, component_type, component_count]
            const auto& comp_words = comp_inst->words();
            uint32_t inner_id = comp_words.size() >= 4 ? comp_words[3] : 0;

            auto inner_inst = find_by_id(inner_id);
            if (inner_inst) {
                if (inner_inst->opcode() == static_cast<uint32_t>(spv::Op::OpTypeFloat)) {
                    new_component_id = inner_id;
                }
                else if (inner_inst->opcode() == static_cast<uint32_t>(spv::Op::OpTypeInt)) {
                    // Create a matching scalar int.
                    uint32_t width = comp_words.size() >= 5 ? comp_words[4] : 32;
                    uint32_t signedness = comp_words.size() >= 6 ? comp_words[5] : 1;
                    new_component_id = make_type_int(*this, width, signedness != 0)->result_id();
                }
                else {
                    new_component_id = inner_id;
                }
            }
        }
        else {
            // Component is already scalar — use it directly.
            new_component_id = component_type_id;
        }
    }

    // 4. Create the new replacement type (scalar or vector).
    uint32_t new_vector_id = 0;

    if (new_component_count == 1) {
        // Scalar: OpTypeFloat or OpTypeInt.
        auto comp = find_by_id(new_component_id);
        if (comp) {
            if (comp->opcode() == static_cast<uint32_t>(spv::Op::OpTypeFloat)) {
                auto new_scalar = make_type_float(*this, 32);
                new_vector_id = new_scalar->result_id();
                // Insert the scalar type before the old vector type.
                instructions_.insert(
                    std::find_if(instructions_.begin(), instructions_.end(),
                        [&old_vec](const std::unique_ptr<Instruction>& instr) {
                            return instr.get() == old_vec.get();
                        }),
                    std::move(new_scalar));
            }
            else if (comp->opcode() == static_cast<uint32_t>(spv::Op::OpTypeInt)) {
                auto new_scalar = make_type_int(*this, 32,
                    comp->words().size() >= 5 ? comp->words()[4] != 0 : true);
                new_vector_id = new_scalar->result_id();
                // Insert the scalar type before the old vector type.
                instructions_.insert(
                    std::find_if(instructions_.begin(), instructions_.end(),
                        [&old_vec](const std::unique_ptr<Instruction>& instr) {
                            return instr.get() == old_vec.get();
                        }),
                    std::move(new_scalar));
            }
        }
    }
    else {
        // Vector: OpTypeVector with old component type.
        auto new_vec = make_type_vector(*this, component_type_id, new_component_count);
        new_vector_id = new_vec->result_id();
        // Insert the new vector type before the old one.
        instructions_.insert(
            std::find_if(instructions_.begin(), instructions_.end(),
                [&old_vec](const std::unique_ptr<Instruction>& instr) {
                    return instr.get() == old_vec.get();
                }),
            std::move(new_vec));
    }

    if (new_vector_id == 0) return 0;

    // 5. Remap dependent types whose operand references the old/new vector IDs.
    //    This handles OpTypeMatrix, OpTypeArray, OpTypePointer, and
    //    OpTypeStruct member types.
    //
    //    We iterate over a copy of the current instruction pointers (snapshot)
    //    so that inserts/erases during the loop don't invalidate the range.
    std::vector<Instruction*> snapshot;
    snapshot.reserve(instructions_.size());
    for (const auto& inst : instructions_) {
        snapshot.push_back(inst.get());
    }

    for (Instruction* inst : snapshot) {
        uint32_t op = inst->opcode();
        uint32_t operand_id = 0;
        uint32_t result_id = inst->result_id();

        // Try TypeMatrixInstruction subclass first
        auto mat = spirv_rewriter::as<spirv_rewriter::TypeMatrixInstruction>(inst);
        if (mat) {
            operand_id = mat->column_type();
        }
        // Try TypeArrayInstruction subclass
        else if (op == static_cast<uint32_t>(spv::Op::OpTypeArray) ||
                 op == static_cast<uint32_t>(spv::Op::OpTypeRuntimeArray)) {
            auto arr = spirv_rewriter::as<spirv_rewriter::TypeArrayInstruction>(inst);
            operand_id = arr ? arr->element_type() : (inst->words().size() >= 2 ? inst->words()[1] : 0);
        }
        // Try TypePointerInstruction subclass
        else if (op == static_cast<uint32_t>(spv::Op::OpTypePointer)) {
            auto ptr = spirv_rewriter::as<spirv_rewriter::TypePointerInstruction>(inst);
            operand_id = ptr ? ptr->type() : (inst->words().size() >= 4 ? inst->words()[3] : 0);
        }
        else if (op == static_cast<uint32_t>(spv::Op::OpTypeStruct)) {
            // Member types at words[2..N].
            const auto& w = inst->words();
            for (size_t i = 2; i < w.size(); ++i) {
                if (w[i] == old_vector_type_id || w[i] == new_vector_id) {
                    std::vector<uint32_t> new_w = w;
                    new_w[i] = new_vector_id;
                    auto new_struct = create_instruction(new_w);
                    if (new_struct) {
                        replace(
                            std::find_if(instructions_.begin(), instructions_.end(),
                                [&inst](const std::unique_ptr<Instruction>& instr) {
                                    return instr.get() == inst;
                                }),
                            std::move(new_struct), result_id, new_vector_id);
                    }
                    break;
                }
            }
            continue;
        }
        else {
            continue;
        }

        if (operand_id == old_vector_type_id || operand_id == new_vector_id) {
            // Create new type with the updated operand.
            // For vector types, save the original component_count before
            // modifying new_w, since replace() copies ALL words from new_inst
            // into the old instruction (including component_count).
            uint32_t orig_component_count = 0;
            if (op == static_cast<uint32_t>(spv::Op::OpTypeVector)) {
                orig_component_count =
                    inst->words().size() >= 4 ? inst->words()[3] : 0;
            }

            std::vector<uint32_t> new_w = inst->words();
            if (mat) {
                // 5-word layout: words()[3]=col_type; 4-word: words()[2]=col_type
                if (new_w.size() >= 5) new_w[3] = new_vector_id;
                else if (new_w.size() >= 3) new_w[2] = new_vector_id;
            }
            else if (op == static_cast<uint32_t>(spv::Op::OpTypePointer)) {
                new_w[3] = new_vector_id;
            }
            else {
                new_w[1] = new_vector_id;
            }

            auto new_inst = create_instruction(new_w);
            if (new_inst) {
                replace(
                    std::find_if(instructions_.begin(), instructions_.end(),
                        [&inst](const std::unique_ptr<Instruction>& instr) {
                            return instr.get() == inst;
                        }),
                    std::move(new_inst), result_id, result_id);
            }

            // Restore original component_count for vector types.
            // replace() copies all words from new_inst (which has the updated
            // component_type in words[2]), overwriting the component_count.
            // The vector's component_count must stay the same — only the
            // component type changes.
            if (op == static_cast<uint32_t>(spv::Op::OpTypeVector) &&
                orig_component_count != 0) {
                auto it = std::find_if(instructions_.begin(), instructions_.end(),
                    [&inst](const std::unique_ptr<Instruction>& instr) {
                        return instr.get() == inst;
                    });
                if (it != instructions_.end() && (*it)->words().size() >= 4) {
                    (*it)->mutable_words()[3] = orig_component_count;
                }
            }
        }
    }

    // 6. Remove the old vector type instruction.
    erase_by_id(old_vector_type_id);

    return new_vector_id;
}

std::vector<uint32_t> Module::serialize() const
{
    // Serialize each instruction via its own serialize() method, then
    // combine into a single uint32_t buffer: header + instruction words.
    //
    // Compute total word count in a single pass.
    size_t total_instruction_words = 0;
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        total_instruction_words += inst->serialize().size();
    }

    // Build output: 5-word header + instruction words.
    const size_t total_words = total_instruction_words + HeaderSize;
    std::vector<uint32_t> output(total_words);

    // Write header.
    output[0] = MagicNumber;
    output[1] = version_;
    output[2] = generator_;
    output[3] = bound_;
    output[4] = 0; // schema

    // Copy serialized instruction words.
    uint32_t* out = output.data() + HeaderSize;
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        std::vector<uint32_t> serialized = inst->serialize();
        std::memcpy(out, serialized.data(), serialized.size() * sizeof(uint32_t));
        out += serialized.size();
    }

    return output;
}

std::vector<uint8_t> Module::serialize_bytes() const
{
    std::vector<uint32_t> words = serialize();
    std::vector<uint8_t> binary(words.size() * sizeof(uint32_t));
    std::memcpy(binary.data(), words.data(), binary.size());
    return binary;
}

bool Module::save(const std::string_view path) const
{
    const std::vector<uint8_t> binary = serialize_bytes();
    std::ofstream file(std::string(path), std::ios::binary);
    if (!file.is_open()) {
        return false;
    }
    file.write(reinterpret_cast<const char*>(binary.data()),
               static_cast<std::streamsize>(binary.size()));
    return file.good();
}

bool Module::save_with_validation(std::string_view path) const
{
    // Validate before writing — catches mismatches between the module
    // internal state and the serialized binary.
    std::string err = validate_string();
    if (!err.empty()) {
        throw std::runtime_error("Module validation failed before save: " + err);
    }

    return save(path);
}

void Module::clear()
{
    instructions_.clear();
    bound_ = 0;
    version_ = 0;
    generator_ = 0;
}

bool Module::validate() const noexcept
{
    return validate_string().empty();
}

std::string Module::validate_string() const noexcept
{
    try {
        const std::vector<uint8_t> binary = serialize_bytes();
        if (binary.size() % sizeof(uint32_t) != 0) return "binary size not word-aligned";

        // Copy words into a properly aligned vector
        const size_t word_count = binary.size() / sizeof(uint32_t);
        std::vector<uint32_t> words(word_count);
        std::memcpy(words.data(), binary.data(), binary.size());

        spv_context_t* context = spvContextCreate(SPV_ENV_UNIVERSAL_1_6);
        if (!context) return "spvContextCreate returned nullptr";
        spv_const_binary_t bin = {words.data(), word_count};
        spv_diagnostic_t* diag = nullptr;
        const bool valid = spvValidate(context, &bin, &diag) == SPV_SUCCESS;
        std::string msg;
        if (!valid && diag && diag->error) {
            msg = diag->error;
        }
        if (diag) spvDiagnosticDestroy(diag);
        spvContextDestroy(context);
        return valid ? "" : msg;
    } catch (...) {
        return "validate() threw exception";
    }
}

std::string Module::dump() const noexcept
{
    std::ostringstream out;
    out << "Module: version=0x" << std::hex << version_
        << " generator=0x" << generator_
        << " bound=" << std::dec << bound_
        << " instructions=" << instructions_.size() << "\n";

    size_t word_offset = Module::HeaderSize; // after SPIR-V binary header
    for (size_t idx = 0; idx < instructions_.size(); ++idx) {
        const Instruction& inst = *instructions_[idx];
        const std::span<const uint32_t> w = inst.words();
        const uint32_t raw = w.empty() ? 0 : w[0];
        const uint16_t wc = static_cast<uint16_t>(raw >> 16);
        const uint16_t op = static_cast<uint16_t>(raw & 0xFFFF);
        const uint32_t rid = inst.result_id();
        const uint32_t tid = inst.type_id();

        out << "  [" << idx << "] word=" << word_offset
            << " wc=" << wc
            << " op=" << op
            << " (" << inst.instruction_name() << ")"
            << " result_id=" << rid
            << " type_id=" << tid << "\n";

        if (!w.empty()) {
            out << "    words=[";
            for (uint16_t i = 0; i < wc; ++i) {
                out << w[i];
                if (i + 1 < wc) out << ", ";
            }
            out << "]\n";
        }

        const auto& ops = inst.operands();
        if (!ops.empty()) {
            out << "    decoded=[";
            for (size_t oi = 0; oi < ops.size(); ++oi) {
                const Instruction::Operand& op = ops[oi];
                uint32_t val = op.offset < w.size() ? w[op.offset] : 0;
                out << op.name << "=" << val;
                if (oi + 1 < ops.size()) out << ", ";
            }
            out << "]\n";
        }
        word_offset += wc;
    }
    return out.str();
}

std::string Module::verify_integrity() const noexcept
{
    // 1. Check every instruction's word_count matches words().size()
    //    and cross-check word_count against the opcode-encoded count
    //    in words[0].
    for (size_t idx = 0; idx < instructions_.size(); ++idx) {
        const Instruction& inst = *instructions_[idx];
        if (inst.words().size() != inst.word_count()) {
            std::ostringstream err;
            err << "instruction[" << idx << "]: word_count="
                << inst.word_count() << " but words().size()="
                << inst.words().size();
            return err.str();
        }
        // Cross-check: word_count in first word must match actual word_count.
        if (inst.words().size() >= 1) {
            const uint32_t raw = inst.words()[0];
            const uint16_t encoded_wc = static_cast<uint16_t>(raw >> 16);
            if (encoded_wc > 0 && encoded_wc != inst.word_count()) {
                std::ostringstream err;
                err << "instruction[" << idx << "]: opcode-encoded wc="
                    << encoded_wc << " but word_count=" << inst.word_count();
                return err.str();
            }
        }
    }

    // 2. Check bound_ >= all known IDs (check both cached and raw words,
    //    since result_id_ can be stale after a raw-word mutator).
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        // Get the authoritative RESULT_ID value (raw operand takes
        // priority over the cached field which may be stale).
        uint32_t check_id = get_result_id_from_operands(*inst);
        if (check_id >= bound_) {
            std::ostringstream err;
            err << "bound_=" << bound_
                << " but instruction has result_id=" << check_id;
            return err.str();
        }
    }

    // 2.5. Check for duplicate result IDs across instructions.
    {
        std::vector<bool> seen_id(bound_ > 0 ? bound_ : 1, false);
        for (const std::unique_ptr<Instruction>& inst : instructions_) {
            uint32_t id = inst->result_id();
            if (id > 0 && id < bound_) {
                if (seen_id[id]) {
                    std::ostringstream err;
                    err << "duplicate result_id=" << id;
                    return err.str();
                }
                seen_id[id] = true;
            }
        }
    }

    // 3. Check that serialized binary has consistent word counts
    // Note: output_words contains only instruction words (no header),
    // so word_offset starts at 0.
    std::vector<uint32_t> output_words;
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        size_t n = inst->words().size();
        output_words.insert(output_words.end(), inst->words().begin(),
                            inst->words().end());
    }
    size_t word_offset = 0;
    size_t inst_idx = 0;
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        if (word_offset >= output_words.size()) break;
        const uint16_t wc = static_cast<uint16_t>(inst->word_count());
        if (wc == 0) {
            std::ostringstream err;
            err << "serialized instruction[" << inst_idx << "]: word_count=0";
            return err.str();
        }
        if (word_offset + wc > output_words.size()) {
            std::ostringstream err;
            err << "serialized instruction[" << inst_idx << "] at word " << word_offset
                << ": wc=" << wc << " but only "
                << output_words.size() - word_offset << " words remain";
            return err.str();
        }
        word_offset += wc;
        ++inst_idx;
    }

    return "";
}

std::string Module::verify_round_trip() const
{
    // Serialize the module.
    const std::vector<uint8_t> original = serialize_bytes();

    // Reload it with integrity checking.
    std::unique_ptr<Module> reloaded;
    try {
        reloaded = load_with_verify(std::span(original));
    }
    catch (const std::exception& e) {
        return std::string("reload failed: ") + e.what();
    }

    // Re-serialize and compare.
    const std::vector<uint8_t> re_serialized = reloaded->serialize_bytes();
    if (original != re_serialized) {
        std::ostringstream out;
        out << "round-trip mismatch: original size="
            << original.size() << " re-serialized size="
            << re_serialized.size();
        // Find first differing byte for diagnostics.
        for (size_t i = 0; i < std::min(original.size(), re_serialized.size()); ++i) {
            if (original[i] != re_serialized[i]) {
                out << " first diff at byte " << i
                    << " (0x" << std::hex << static_cast<unsigned>(original[i])
                    << " vs 0x" << static_cast<unsigned>(re_serialized[i]) << ")";
                break;
            }
        }
        return out.str();
    }

    return "";
}

uint32_t get_storage_class(const Instruction& inst) noexcept
{
    auto it = std::find_if(
        inst.operands().begin(), inst.operands().end(),
        [](const Instruction::Operand& op) {
            return op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_STORAGE_CLASS);
        });
    return it != inst.operands().end() ? inst.words()[it->offset] : 0;
}

bool is_descriptor_storage_class(uint32_t sc) noexcept
{
    return sc == spv::StorageClassUniformConstant ||
           sc == spv::StorageClassUniform ||
           sc == spv::StorageClassStorageBuffer ||
           sc == spv::StorageClassInput ||
           sc == spv::StorageClassOutput;
}

uint32_t find_next_id(Module& module) noexcept
{

    // Collect all used IDs into a small set.
    // Check both cached result_id_ and raw words (result_id_ can be stale
    // after a raw-word mutator).
    const uint32_t scan_limit = module.bound_;
    std::vector<bool> used(scan_limit, false);
    for (const std::unique_ptr<Instruction>& inst : module.instructions_) {
        // Fast path: cached result_id_.
        const uint32_t cached_id = inst->result_id();
        if (cached_id > 0 && cached_id < scan_limit) {
            used[cached_id] = true;
        }
        // Robust fallback: scan all operand words.
        for (const auto& op : inst->operands()) {
            if (op.offset < inst->words().size()) {
                const uint32_t val = inst->words()[op.offset];
                if (val > 0 && val < scan_limit) {
                    used[val] = true;
                }
            }
        }
    }

    // Scan from 1 (skip 0, used by instructions without result IDs)
    // to find the lowest unused ID.
    for (uint32_t id = 1; id < scan_limit; ++id) {
        if (!used[id]) {
            if (id + 1 > module.bound_) {
                module.bound_ = id + 1;
            }
            debug_print("FIND_NEXT: found unused id=%u\n", id);
            return id;
        }
    }

    // No unused ID found — extend bound_
    uint32_t id = scan_limit;
    if (id + 1 > module.bound_) {
        module.bound_ = id + 1;
    }
    debug_print("FIND_NEXT: extending bound, new id=%u\n", id);
    return id;
}

// ── wrap_instructions ─────────────────────────────────────────────

/**
 * @brief Generalized signature for a matched instruction group.
 *
 * Describes the return type, parameter type IDs, and the operand-type
 * positions that correspond to arguments (non-type, non-result operands
 * that carry ID values).
 */
struct WrapSignature
{
    uint32_t return_type_id;        ///< Result type of the instruction
    std::vector<uint32_t> param_type_ids;  ///< Type IDs of argument operands
    std::vector<size_t> arg_operand_offsets; ///< Operand offsets that carry argument IDs
};

/**
 * @brief Extract the wrap signature from an instruction.
 *
 * Scans the operand list to find:
 *  - The first TYPE_ID operand → return type
 *  - All subsequent ID/ResultId-type operands → parameter types
 *  - All non-type, non-result operands → argument value IDs
 *
 * This is generic enough to work with OpExtInst, OpLoad, OpStore,
 * OpImageRead, OpAtomicExchange, and most other instruction types
 * that produce a result and take ID-typed arguments.
 */
static WrapSignature extract_wrap_signature(
    const Instruction& inst) noexcept
{
    WrapSignature sig;
    bool saw_result_id = false;
    bool saw_type_id = false;

    for (const auto& op : inst.operands()) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            saw_result_id = true;
        } else if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            // First TYPE_ID operand is the result type; subsequent ones
            // are parameter types (e.g. OpExtInst type operands for args).
            if (!saw_type_id) {
                if (op.offset < inst.words().size()) {
                    sig.return_type_id = inst.words()[op.offset];
                }
                saw_type_id = true;
            } else {
                if (op.offset < inst.words().size()) {
                    sig.param_type_ids.push_back(inst.words()[op.offset]);
                }
            }
        } else if (saw_result_id &&
                   op.type != static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            // Argument operand: carries an ID value (not a type).
            sig.arg_operand_offsets.push_back(op.offset);
        }
    }
    return sig;
}

/**
 * @brief Wrap all instructions matching a predicate with a single wrapper function.
 *
 * Creates a wrapper function that encapsulates the matched instruction's
 * logic, then replaces all matching instructions with OpFunctionCall
 * instructions calling the wrapper. All matched instructions must have
 * the same signature (same result type, same parameter type count).
 *
 * The wrapper function's body contains:
 *   - OpTypeFunction (return type + param types)
 *   - OpFunction (result type + function type)
 *   - OpFunctionParameter (one per original argument)
 *   - A cloned matched instruction (argument IDs replaced by param IDs)
 *   - OpReturnValue
 *   - OpReturn
 *   - OpFunctionEnd
 *
 * Each matching instruction is replaced with OpFunctionCall, preserving
 * the original instruction's result ID so existing references remain valid.
 *
 * Works with any instruction type that has a result type and ID-typed
 * operands (OpExtInst, OpLoad, OpAtomicExchange, OpImageRead, etc.).
 *
 * @param module The module to modify.
 * @param predicate Lambda receiving const Instruction&; returns true for
 *                  instructions to wrap.
 * @return ID of the created wrapper function (0 if no matches).
 */
uint32_t wrap_matching_instructions(Module& module,
    std::function<bool(const Instruction&)> predicate) noexcept
{
    // Find all matching instructions.
    std::vector<std::shared_ptr<Instruction>> matches;
    for (const std::unique_ptr<Instruction>& inst : module.instructions()) {
        if (predicate(*inst)) {
            matches.push_back(
                std::shared_ptr<Instruction>(inst.get(),
                    [](Instruction*) {}));
        }
    }
    if (matches.empty()) {
        return 0;
    }

    // Extract signature from the first match.
    WrapSignature sig = extract_wrap_signature(*matches[0]);
    if (sig.return_type_id == 0) {
        return 0;
    }

    // Verify all matches have the same signature.
    for (const auto& match : matches) {
        WrapSignature m_sig = extract_wrap_signature(*match);
        if (m_sig.return_type_id != sig.return_type_id ||
            m_sig.param_type_ids.size() != sig.param_type_ids.size() ||
            m_sig.arg_operand_offsets.size() != sig.arg_operand_offsets.size()) {
            return 0;  // Inconsistent signature — abort.
        }
    }

    // Build wrapper function.
    // 1. OpTypeFunction
    std::unique_ptr<Instruction> type_fn =
        make_type_function(module, sig.return_type_id, sig.param_type_ids);
    if (!type_fn) {
        return 0;
    }
    fprintf(stderr, "[WRAP] type_fn_id=%u\\n", type_fn->result_id());
    module.insert(module.end(), std::move(type_fn));

    // 2. OpFunction (allocate wrapper_id)
    uint32_t wrapper_id = find_next_id(module);
    fprintf(stderr, "[WRAP] wrapper_id=%u\n", wrapper_id);
    std::unique_ptr<Instruction> func =
        make_function(module, sig.return_type_id, wrapper_id, 0);
    if (!func) {
        return 0;
    }
    module.insert(module.end(), std::move(func));

    // 3. OpFunctionParameter(s)
    std::vector<uint32_t> param_ids;
    for (uint32_t pt : sig.param_type_ids) {
        std::unique_ptr<Instruction> param =
            make_function_parameter(module, pt);
        if (!param) {
            return 0;
        }
        param_ids.push_back(param->result_id());
        fprintf(stderr, "[WRAP] param_id=%u\n", param->result_id());
        module.insert(module.end(), std::move(param));
    }

    // 4. Clone the first matched instruction with args replaced by param_ids.
    const Instruction& proto = *matches[0];
    std::unique_ptr<Instruction> clone =
        std::make_unique<Instruction>(
            static_cast<uint16_t>(proto.words().size()));
    const std::span<const uint32_t> words = proto.words();
    for (size_t i = 0; i < words.size(); ++i) {
        clone->words()[i] = words[i];
    }
    // Copy the operands list so refresh_id_fields works.
    std::vector<Instruction::Operand> proto_ops(
        proto.operands().begin(), proto.operands().end());
    clone->set_operands(proto_ops);

    // Replace argument IDs with param_ids.
    for (size_t oi = 0; oi < sig.arg_operand_offsets.size(); ++oi) {
        size_t offset = sig.arg_operand_offsets[oi];
        if (offset < clone->words().size() && oi < param_ids.size()) {
            clone->words()[offset] = param_ids[oi];
        }
    }
    clone->refresh_id_fields();

    // Assign a fresh result_id to the clone to avoid duplicates.
    uint32_t clone_id = find_next_id(module);
    fprintf(stderr, "[WRAP] clone_id=%u\n", clone_id);
    clone->set_result_id(clone_id);
    for (auto& op : clone->operands()) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            clone->words()[op.offset] = clone_id;
            break;
        }
    }
    uint32_t result_id = clone->result_id();
    module.insert(module.end(), std::move(clone));

    // 5. OpReturnValue + OpReturn + OpFunctionEnd.
    std::unique_ptr<Instruction> ret_val =
        make_return_value(module, result_id);
    if (!ret_val) {
        return 0;
    }
    fprintf(stderr, "[WRAP] ret_val_id=%u\n", ret_val->result_id());
    module.insert(module.end(), std::move(ret_val));

    std::unique_ptr<Instruction> ret = make_return(module);
    if (!ret) {
        return 0;
    }
    fprintf(stderr, "[WRAP] ret_id=%u\n", ret->result_id());
    module.insert(module.end(), std::move(ret));

    std::unique_ptr<Instruction> func_end =
        make_function_end(module);
    if (!func_end) {
        return 0;
    }
    fprintf(stderr, "[WRAP] func_end_id=%u\n", func_end->result_id());
    module.insert(module.end(), std::move(func_end));

    // Ensure bound reflects all wrapper body IDs before replacement loop.
    // This prevents find_next_id() from returning IDs already used by
    // the wrapper body (clone, ret_val) or by the original module.
    find_next_id(module);

    // Remap duplicate IDs: collect all IDs that appear as result_id or
    // as any ID-typed operand in any instruction, find duplicates among
    // them, and remap to unique values.
    {
        fprintf(stderr, "[WRAP] DEBUG: bound before remap=%u\\n", module.bound());
        // DEBUG: count all_ids
        {
            int count = 0;
            for (const auto& inst : module.instructions()) {
                if (inst->result_id() != 0) count++;
                for (const auto& op : inst->operands()) count++;
            }
            fprintf(stderr, "[WRAP] DEBUG: total IDs collected (approx)=%d\n", count);
        }
        // Collect all IDs from result_id and ID-typed operands
        std::vector<uint32_t> all_ids;
        for (const auto& inst : module.instructions()) {
            if (inst->result_id() != 0) {
                all_ids.push_back(inst->result_id());
            }
            for (const auto& op : inst->operands()) {
                if (op.type == static_cast<uint32_t>(
                        spv_operand_type_t::SPV_OPERAND_TYPE_ID) ||
                    op.type == static_cast<uint32_t>(
                        spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID) ||
                    op.type == static_cast<uint32_t>(
                        spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
                    if (op.offset < inst->words().size()) {
                        uint32_t val = inst->words()[op.offset];
                        if (val != 0) {
                            all_ids.push_back(val);
                        }
                    }
                }
            }
        }
        
        // Find duplicates
        std::unordered_map<uint32_t, uint32_t> id_to_first;
        std::unordered_map<uint32_t, uint32_t> id_remap;
        for (uint32_t id : all_ids) {
            if (id == 8) {
                fprintf(stderr, "[WRAP] DEBUG: found id=8 (count=%zu)\n", id_to_first.size() + 1);
            }
            if (id_to_first.count(id)) {
                if (id_remap.count(id) == 0) {
                    id_remap[id] = find_next_id(module);
                }
            } else {
                id_to_first[id] = id;
            }
        }
        fprintf(stderr, "[WRAP] DEBUG: id_remap size=%zu\\n", id_remap.size());
        for (auto& kv : id_remap) {
            fprintf(stderr, "[WRAP] DEBUG: id_remap[%u] -> %u\\n", kv.first, kv.second);
        }

        // Apply remap: update result_id and all ID-typed operands
        for (auto& inst : module.instructions()) {
            uint32_t rid = inst->result_id();
            if (rid == 8) {
                fprintf(stderr, "[WRAP] DEBUG: found inst opcode=%u rid=%u words[1]=%u words[2]=%u\\n",
                    inst->opcode(), rid, inst->words()[1], inst->words()[2]);
            }
            if (rid == 8 && id_remap.count(rid)) {
                fprintf(stderr, "[WRAP] DEBUG: remapping result_id 8 -> %u, opcode=%u, words[1]=%u, words[2]=%u\\n",
                    id_remap[rid], inst->opcode(), inst->words()[1], inst->words()[2]);
            }
            if (rid != 0 && id_remap.count(rid)) {
                // Directly update the word at the RESULT_ID operand offset
                std::span<uint32_t> w = inst->mutable_words();
                bool updated = false;
                for (const auto& op : inst->operands()) {
                    if (op.type == static_cast<uint32_t>(
                            spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID) &&
                        op.offset < w.size()) {
                        w[op.offset] = id_remap[rid];
                        inst->set_result_id(id_remap[rid]);
                        updated = true;
                        break;
                    }
                }
                // If no RESULT_ID operand found, update word[2] (standard result_id
                // position for most SPIR-V instructions with result_id)
                if (!updated && w.size() >= 3 && inst->result_id() != 0) {
                    uint32_t rid = inst->result_id();
                    if (id_remap.count(rid)) {
                        w[2] = id_remap[rid];
                        inst->set_result_id(id_remap[rid]);
                    }
                } else if (w.size() >= 3 && inst->result_id() == 0) {
                    // Instruction has result_id=0 (either no RESULT_ID operand was
                    // found, or the RESULT_ID operand value was 0) — assign a new ID
                    uint32_t new_id = find_next_id(module);
                    w[2] = new_id;
                    inst->set_result_id(new_id);
                    fprintf(stderr, "[WRAP] DEBUG: assigned new result_id=%u to opcode=%u\\n", new_id, inst->opcode());
                }
            }
            for (auto& op : inst->operands()) {
                if (op.type == static_cast<uint32_t>(
                        spv_operand_type_t::SPV_OPERAND_TYPE_ID) ||
                    op.type == static_cast<uint32_t>(
                        spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID) ||
                    op.type == static_cast<uint32_t>(
                        spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
                    // Skip MemoryModel's MemoryModel operand (literal integer, not an ID)
                    if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpMemoryModel)) {
                        fprintf(stderr, "[WRAP] DEBUG: MemoryModel operands: op.offset=%u op.type=%u word[%u]=%u\\n",
                            op.offset, op.type, op.offset, inst->words()[op.offset]);
                    }
                    if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpMemoryModel) && op.offset == 2) continue;
                    if (op.offset < inst->words().size()) {
                        uint32_t val = inst->words()[op.offset];
                        if (val == 8) {
                            fprintf(stderr, "[WRAP] DEBUG: operand type=%u offset=%u val=%u opcode=%u\\n",
                                op.type, op.offset, val, inst->opcode());
                        }
                        if (id_remap.count(val)) {
                            fprintf(stderr, "[WRAP] DEBUG: remapping operand %u -> %u in inst opcode=%u\\n",
                                val, id_remap[val], inst->opcode());
                            inst->words()[op.offset] = id_remap[val];
                        }
                    }
                }
            }
        }
    }

    // Second pass: scan all words of all instructions and remap any remaining
    // duplicate IDs. This catches IDs that aren't in the Instruction's operand
    // list (e.g. OpDecorate Target which SPIRV-Tools may not expose as an
    // ID-typed operand).
    {
        std::unordered_map<uint32_t, uint32_t> second_remap;
        std::unordered_set<uint32_t> second_seen;
        for (auto& inst : module.instructions()) {
            for (size_t w = 0; w < inst->words().size(); ++w) {
                uint32_t val = inst->words()[w];
                // Fix: ensure result_id (word[2]) is never 0
                if (w == 2 && val == 0) {
                    uint32_t new_id = find_next_id(module);
                    inst->words()[w] = new_id;
                    inst->set_result_id(new_id);
                    fprintf(stderr, "[WRAP] DEBUG: second pass fixed result_id=0 to %u in opcode=%u\\n", new_id, static_cast<unsigned>(inst->opcode()));
                    val = new_id;  // update val for subsequent checks
                }
                if (val == 0) continue;
                if (w == 0) continue; // skip word_count+opcode
                if (w == 1) continue; // skip result_type (already handled)
                // Skip known non-ID operand positions
                uint16_t opc = static_cast<uint16_t>(inst->opcode());
                if (opc == static_cast<uint16_t>(spv::Op::OpMemoryModel) && w >= 2 && w <= 3) {
                    fprintf(stderr, "[WRAP] DEBUG: second pass skip memory_model word[%zu]=%u\\n", w, val);
                    continue;
                }
                if (opc == static_cast<uint16_t>(spv::Op::OpSource) && w == 2) continue; // SourceLanguage
                if (opc == static_cast<uint16_t>(spv::Op::OpSourceContinued) && w == 2) continue; // partial source
                if (opc == static_cast<uint16_t>(spv::Op::OpMemberDecorate) && w == 3) continue; // Decoration
                if (opc == static_cast<uint16_t>(spv::Op::OpDecorate) && w == 3) continue; // Decoration
                if (opc == static_cast<uint16_t>(spv::Op::OpConstantTrue) ||
                    opc == static_cast<uint16_t>(spv::Op::OpConstantFalse)) continue; // no value word
                if (opc == static_cast<uint16_t>(spv::Op::OpLabel)) continue; // no operands
                if (opc == static_cast<uint16_t>(spv::Op::OpBranch) ||
                    opc == static_cast<uint16_t>(spv::Op::OpBranchConditional) ||
                    opc == static_cast<uint16_t>(spv::Op::OpSelectionMerge) ||
                    opc == static_cast<uint16_t>(spv::Op::OpLoopMerge)) continue;
                if (opc == static_cast<uint16_t>(spv::Op::OpMemoryModel)) {
                    fprintf(stderr, "[WRAP] DEBUG: second pass processing memory_model word[%zu]=%u\\n", w, val);
                    if (second_remap.count(val)) {
                        fprintf(stderr, "[WRAP] DEBUG: memory_model word[%zu] remapped %u -> %u\\n", w, val, second_remap[val]);
                    }
                }
                if (second_seen.count(val)) {
                    if (second_remap.count(val) == 0) {
                        second_remap[val] = find_next_id(module);
                    }
                } else {
                    second_seen.insert(val);
                }
            }
        }
        for (auto& inst : module.instructions()) {
            for (size_t w = 2; w < inst->words().size(); ++w) {
                // Skip memory model operands
                if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpMemoryModel) && w >= 2 && w <= 3) continue;
                if (second_remap.count(inst->words()[w])) {
                    inst->words()[w] = second_remap[inst->words()[w]];
                }
            }
        }
        // Post-process: trim trailing zero ID operands from instructions
        // that the GPU driver rejects (binary.cpp:529 rejects Id=0).
        for (auto& inst : module.instructions()) {
            if (auto load = spirv_rewriter::as<spirv_rewriter::LoadInstruction>(inst)) {
                load->trim_trailing_zeros();
            }
            if (auto store = spirv_rewriter::as<spirv_rewriter::StoreInstruction>(inst)) {
                store->trim_trailing_zeros();
            }
            // Fix type instructions where type_id==0: set it to result_id
            // so the GPU driver's parser doesn't reject the Type Id operand.
            static constexpr std::array<spv::Op, 11> type_opcode_values = {{
                spv::Op::OpTypeVoid,
                spv::Op::OpTypeInt,
                spv::Op::OpTypeFloat,
                spv::Op::OpTypeBool,
                spv::Op::OpTypeVector,
                spv::Op::OpTypeMatrix,
                spv::Op::OpTypeArray,
                spv::Op::OpTypeFunction,
                spv::Op::OpTypePointer,
                spv::Op::OpTypeStruct,
                spv::Op::OpTypeImage,
            }};
            spv::Op opc = static_cast<spv::Op>(inst->opcode());
            auto it2 = std::lower_bound(
                type_opcode_values.begin(), type_opcode_values.end(),
                opc, [](spv::Op lhs, spv::Op rhs) noexcept { return lhs < rhs; });
            if (it2 != type_opcode_values.end() && *it2 == opc) {
                // Type instruction: ensure type_id != 0 by mirroring result_id.
                // If result_id is also 0, assign a fresh ID first.
                if (inst->result_id() == 0) {
                    uint32_t new_id = find_next_id(module);
                    std::span<uint32_t> w = inst->mutable_words();
                    if (w.size() >= 3) {
                        w[2] = new_id;
                    }
                    inst->set_result_id(new_id);
                }
                if (inst->words().size() >= 2 && inst->words()[1] == 0 &&
                    inst->result_id() != 0) {
                    inst->mutable_words()[1] = inst->result_id();
                    const uint32_t opcode_raw = static_cast<uint32_t>(inst->words()[0] & 0xFFFF);
                    inst->words()[0] = (static_cast<uint32_t>(inst->words().size()) << 16) | opcode_raw;
                }
                // Also ensure the cached type_id_ field matches result_id,
                // regardless of what words()[1] contains.  This covers
                // instructions whose type_id comes from a non-zero operand
                // position that the GPU driver still validates.
                if (inst->type_id() != inst->result_id() && inst->result_id() != 0) {
                    inst->set_type_id(inst->result_id());
                }
            }
        }
    }

    // Replace each matching instruction with OpFunctionCall.
    for (std::shared_ptr<Instruction>& match : matches) {
        // Collect argument IDs from this specific match.
        std::vector<uint32_t> args;
        for (size_t offset : sig.arg_operand_offsets) {
            if (offset < match->words().size()) {
                args.push_back(match->words()[offset]);
            }
        }

        std::unique_ptr<Instruction> call =
            make_function_call(module, sig.return_type_id, wrapper_id, args);
        if (!call) {
            return 0;
        }
        // Capture the result_id that make_function_call already assigned
        // (via find_next_id).  Use this ID for the replacement call and
        // remap all references from the original match's result_id to it.
        uint32_t call_id = call->result_id();
        call->set_type_id(sig.return_type_id);

        // Find iterator to the exact instruction being replaced.
        auto& instrs = module.instructions();
        auto it = std::find_if(instrs.begin(), instrs.end(),
            [&match](const std::unique_ptr<Instruction>& inst) {
                return inst.get() == match.get();
            });
        if (it == instrs.end()) {
            continue;  // Already replaced.
        }

        module.replace(it, std::move(call), match->result_id(), call_id);
    }

    // After replacing the OpTypeFunction clone, the wrapper function's
    // result_id may have changed (e.g. from wrapper_id to the clone's
    // old result_id). Update all OpFunctionCall function_id operands to
    // point to the wrapper's new result_id.
    {
        uint32_t wrapper_new_id = wrapper_id;
        // Check if the wrapper function still has the original result_id.
        // If not, find the instruction that now has result_id == wrapper_id
        // (the old wrapper's result_id was remapped to a new ID).
        bool wrapper_still_at_old_id = false;
        for (auto& inst : module.instructions()) {
            if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpFunction)) {
                if (inst->result_id() == wrapper_id) {
                    wrapper_still_at_old_id = true;
                    wrapper_new_id = wrapper_id;
                    break;
                }
                // Check raw words in case cached field is stale
                if (inst->words().size() >= 2 && inst->words()[1] == wrapper_id) {
                    wrapper_still_at_old_id = true;
                    wrapper_new_id = inst->result_id();
                    break;
                }
            }
        }
        if (!wrapper_still_at_old_id) {
            // The wrapper's result_id was remapped. Find the new ID.
            for (auto& inst : module.instructions()) {
                if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpFunction) &&
                    inst->result_id() == wrapper_id) {
                    wrapper_new_id = inst->result_id();
                    break;
                }
            }
        }
        if (wrapper_new_id != 0 && wrapper_new_id != wrapper_id) {
            for (auto& inst : module.instructions()) {
                if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpFunctionCall)) {
                    std::span<uint32_t> w = inst->mutable_words();
                    // function_id is at word[3] for OpFunctionCall
                    if (w.size() >= 4 && w[3] == wrapper_id) {
                        w[3] = wrapper_new_id;
                    }
                }
            }
        }
    }

    // Re-apply type_id fix after the replacement loop — remap_id_references
    // may have changed type_id_ on instructions that were processed during
    // replacement (e.g. the clone's type_id gets set to old_type_id).
    // Also restore the clone's ExtInst selector (GLSLstd450Sin) which may
    // have been remapped from the return type's result_id during replace().
    {
        // Restore ExtInst selectors that got remapped during replace.
        // The ExtInst selector at words[4] may have been remapped to point
        // to the return type's result_id or some other ID.
        for (auto& inst : module.instructions()) {
            if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpExtInst)) {
                auto w = inst->mutable_words();
                if (w.size() >= 5) {
                    uint32_t sel = w[4];
                    // If selector is 0 or 1, it's a literal — skip.
                    // If selector is a remapped ID (points to a type), restore it.
                    if (sel >= 2) {
                        bool is_id_ref = false;
                        for (auto& other : module.instructions()) {
                            if (other->result_id() == sel) {
                                is_id_ref = true;
                                break;
                            }
                        }
                        if (is_id_ref) {
                            w[4] = GLSLstd450Sin;
                        }
                    }
                }
            }
        }

        // Also restore selectors that are not ID references but are not GLSLstd450Sin either
        for (auto& inst : module.instructions()) {
            if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpExtInst)) {
                auto w = inst->mutable_words();
                if (w.size() >= 5 && w[4] != GLSLstd450Sin && w[4] != GLSLstd450Atan) {
                    w[4] = GLSLstd450Sin;
                }
            }
        }
        static constexpr std::array<spv::Op, 11> type_opcode_values = {{
            spv::Op::OpTypeVoid,
            spv::Op::OpTypeInt,
            spv::Op::OpTypeFloat,
            spv::Op::OpTypeBool,
            spv::Op::OpTypeVector,
            spv::Op::OpTypeMatrix,
            spv::Op::OpTypeArray,
            spv::Op::OpTypeFunction,
            spv::Op::OpTypePointer,
            spv::Op::OpTypeStruct,
            spv::Op::OpTypeImage,
        }};
        for (auto& inst : module.instructions()) {
            spv::Op opc = static_cast<spv::Op>(inst->opcode());
            auto it2 = std::lower_bound(
                type_opcode_values.begin(), type_opcode_values.end(),
                opc, [](spv::Op lhs, spv::Op rhs) noexcept { return lhs < rhs; });
            if (it2 != type_opcode_values.end() && *it2 == opc) {
                if (inst->result_id() == 0) {
                    uint32_t new_id = find_next_id(module);
                    std::span<uint32_t> w = inst->mutable_words();
                    if (w.size() >= 3) {
                        w[2] = new_id;
                    }
                    inst->set_result_id(new_id);
                }
                // Ensure type_id_ always mirrors result_id for type instructions.
                if (inst->type_id() != inst->result_id() && inst->result_id() != 0) {
                    inst->set_type_id(inst->result_id());
                }
                // Also fix raw words[1] in case it fell out of sync.
                if (inst->words().size() >= 2 && inst->words()[1] != inst->result_id()) {
                    inst->mutable_words()[1] = inst->result_id();
                    const uint32_t opcode_raw = static_cast<uint32_t>(inst->words()[0] & 0xFFFF);
                    inst->words()[0] = (static_cast<uint32_t>(inst->words().size()) << 16) | opcode_raw;
                }
            }
        }
    }

    // Fix up stale type_id references: the replacement loop may have replaced
    // the original ExtInst (which served as a "type" via result_id=type_id)
    // with a FunctionCall.  Any instruction whose type_id points to a non-type
    // instruction should be updated to point to the wrapper type instead.
    // Additionally, the wrapper type's result_id may have been remapped by the
    // second pass — we need to update type_id values that point to the OLD
    // wrapper type ID to the NEW wrapper type ID.
    // wrapper_id is the wrapper function's result_id, and the wrapper type
    // also has result_id == wrapper_id (set in make_type_function).
    // The wrapper type is an OpTypeFunction (opcode 254).
    {
        static constexpr std::array<spv::Op, 11> type_opcode_values = {{
            spv::Op::OpTypeVoid,
            spv::Op::OpTypeInt,
            spv::Op::OpTypeFloat,
            spv::Op::OpTypeBool,
            spv::Op::OpTypeVector,
            spv::Op::OpTypeMatrix,
            spv::Op::OpTypeArray,
            spv::Op::OpTypeFunction,
            spv::Op::OpTypePointer,
            spv::Op::OpTypeStruct,
            spv::Op::OpTypeImage,
        }};

        uint32_t wrapper_type_old_id = wrapper_id;  // wrapper type's original ID
        std::vector<std::unique_ptr<Instruction>>& instrs = module.instructions();

        // Find the wrapper type instruction. The wrapper type is an
        // OpTypeFunction (opcode 254) that was created with result_id == wrapper_id.
        // After remapping, its result_id may have changed, so find it by opcode.
        uint32_t wrapper_type_new_id = 0;
        for (auto& inst : instrs) {
            if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpTypeFunction)) {
                wrapper_type_new_id = inst->result_id();
                break;
            }
        }

        // Fix up ALL instructions whose type_id is stale (either 0 or pointing
        // to a non-type instruction or pointing to the old wrapper type ID
        // that was remapped).
        for (auto& inst : instrs) {
            // Check if type_id points to a valid type instruction
            bool is_valid = false;
            if (inst->type_id() != 0) {
                for (auto& other : instrs) {
                    if (other->result_id() == inst->type_id()) {
                        spv::Op other_op = static_cast<spv::Op>(other->opcode());
                        auto it3 = std::lower_bound(
                            type_opcode_values.begin(), type_opcode_values.end(),
                            other_op,
                            [](spv::Op lhs, spv::Op rhs) noexcept { return lhs < rhs; });
                        if (it3 != type_opcode_values.end() && *it3 == other_op) {
                            is_valid = true;
                        }
                        break;
                    }
                }
            }

            // If type_id is 0 or points to a non-type instruction, update to wrapper type
            if (!is_valid && wrapper_type_new_id != 0) {
                inst->set_type_id(wrapper_type_new_id);
            }
        }
    }

    fprintf(stderr, "[WRAP] DEBUG: bound after wrap=%u\\n", module.bound());
    return wrapper_id;
}

uint32_t wrap_instructions(Module& module,
    uint32_t extinst_set, uint32_t selector) noexcept
{
    return wrap_matching_instructions(
        module, [extinst_set, selector](const Instruction& inst) -> bool {
            if (inst.opcode() != spv::Op::OpExtInst) {
                return false;
            }
            const std::span<const uint32_t> words = inst.words();
            return words.size() >= 5 && words[4] == selector;
        });
}

// ── Module::fold_constants ──────────────────────────────────────────────

namespace {

/**
 * @brief Check if a SPIR-V ID refers to a constant value.
 *
 * An ID is "constant" if it is produced by OpConstant, OpSpecConstant,
 * OpConstantComposite, or OpSpecConstantComposite, OR if its producing
 * instruction has been folded by a previous pass.
 */
/**
 * @brief Get the value words from a constant-producing instruction.
 *
 * For scalar constants, returns {value}. For composite constants,
 * returns the element IDs.
 */
static std::vector<uint32_t> constant_value_words(const Instruction& inst)
{
    std::vector<uint32_t> words;
    const std::span<const uint32_t> w = inst.words();

    if (inst.opcode() == spv::Op::OpConstant) {
        // SPIR-V words: [count+opcode, type_id_or_0, value_lo, value_hi]
        // For 32-bit: words = [opcode+count, 0, type_id, value]  (make_constant layout)
        // For 64-bit: words = [opcode+count, 0, type_id, lo, hi]
        if (w.size() >= 4) {
            // 32-bit: push value word
            words.push_back(w[3]);
            if (w.size() >= 5) {
                words.push_back(w[4]); // 64-bit high word
            }
        } else if (w.size() >= 2) {
            // Bool constants: w[1] = 1=true, 0=false
            words.push_back(w[1]);
        }
    } else if (inst.opcode() == spv::Op::OpConstantTrue ||
               inst.opcode() == spv::Op::OpConstantFalse) {
        // No value word — use 1 for true, 0 for false
        words.push_back(inst.opcode() == static_cast<uint32_t>(spv::Op::OpConstantTrue) ? 1 : 0);
    } else if (inst.opcode() == spv::Op::OpSpecConstantTrue ||
               inst.opcode() == spv::Op::OpSpecConstantFalse) {
        words.push_back(inst.opcode() == static_cast<uint32_t>(spv::Op::OpSpecConstantTrue) ? 1 : 0);
    } else if (inst.opcode() == spv::Op::OpConstantComposite ||
               inst.opcode() == spv::Op::OpSpecConstantComposite) {
        // All words after opcode+count, type_id, and result_id are element IDs
        for (size_t i = 3; i < w.size(); ++i) {
            words.push_back(w[i]);
        }
    } else if (inst.opcode() == spv::Op::OpCompositeConstruct ||
               inst.opcode() == spv::Op::OpCompositeInsert ||
               inst.opcode() == spv::Op::OpVectorShuffle) {
        // Composite operations: words after type_id, result_id are element IDs
        for (size_t i = 3; i < w.size(); ++i) {
            words.push_back(w[i]);
        }
    }
    return words;
}

/**
 * @brief Get the result type ID from an instruction.
 */
static uint32_t get_result_type_id(const Instruction& inst)
{
    for (const auto& op : inst.operands()) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            if (op.offset < inst.words().size()) {
                return inst.words()[op.offset];
            }
            break;
        }
    }
    return 0;
}

/**
 * @brief Get the operand ID at a given operand index.
 */
static uint32_t get_operand_id(const Instruction& inst, size_t operand_idx)
{
    if (operand_idx < inst.operands().size()) {
        const auto& op = inst.operands()[operand_idx];
        if (op.offset < inst.words().size()) {
            return inst.words()[op.offset];
        }
    }
    return 0;
}

// Build constant map from current module state (for use by multiple passes).
static uint32_t get_val32(const std::vector<uint32_t>& vals, size_t idx) {
    return (idx < vals.size()) ? vals[idx] : 0u;
}

// Extract a 64-bit value from constant words (handles 32-bit single-word
// and 64-bit two-word representations).
static uint64_t get_val64(const std::vector<uint32_t>& vals) {
    if (vals.size() >= 2)
        return static_cast<uint64_t>(vals[0]) |
               (static_cast<uint64_t>(vals[1]) << 32);
    return vals.empty() ? 0ULL : static_cast<uint64_t>(vals[0]);
}

// Try to fold a binary identity operation. If @p arg_id is a constant
// whose 64-bit value satisfies @p rule, remap arg_id → other_id in
// @p inst (replacing all operand-word occurrences of arg_id with
// other_id) and return true; otherwise return false.
static bool try_fold_identity(
    Module& module,
    Instruction& inst,
    const std::unordered_map<uint32_t, std::vector<uint32_t>>& constant_map,
    uint32_t arg_id, uint32_t other_id, uint32_t result_type_id,
    std::function<bool(uint64_t)> rule)
{
    auto it = constant_map.find(arg_id);
    if (it == constant_map.end()) return false;

    uint64_t val64 = get_val64(it->second);
    if (!rule(val64)) return false;

    module.remap_id_references(inst, arg_id, other_id, false, result_type_id);
    return true;
}

static std::pair<std::unordered_set<uint32_t>,
                 std::unordered_map<uint32_t, std::vector<uint32_t>>>
build_constant_data(const Module& module)
{
    std::unordered_set<uint32_t> constant_ids;
    std::unordered_map<uint32_t, std::vector<uint32_t>> constant_map;
    for (const auto& inst : module.instructions()) {
        spv::Op opcode = static_cast<spv::Op>(inst->opcode());
        bool is_constant = opcode == spv::Op::OpConstant
                        || opcode == spv::Op::OpConstantTrue
                        || opcode == spv::Op::OpConstantFalse
                        || opcode == spv::Op::OpSpecConstant
                        || opcode == spv::Op::OpSpecConstantTrue
                        || opcode == spv::Op::OpSpecConstantFalse
                        || opcode == spv::Op::OpConstantComposite
                        || opcode == spv::Op::OpSpecConstantComposite
                        || opcode == spv::Op::OpCompositeConstruct
                        || opcode == spv::Op::OpCompositeInsert
                        || opcode == spv::Op::OpVectorShuffle;
        if (is_constant && inst->result_id() > 0) {
            constant_ids.insert(inst->result_id());
            constant_map[inst->result_id()] = constant_value_words(*inst);
        }
    }
    return {constant_ids, constant_map};
}

/**
 * @brief Get the type of an operand at a given operand index.
 */
static uint32_t get_operand_type(const Instruction& inst, size_t operand_idx)
{
    if (operand_idx < inst.operands().size()) {
        return inst.operands()[operand_idx].type;
    }
    return 0;
}

/**
 * @brief Extract all ID-type operand values from an instruction.
 *
 * Returns the IDs referenced by this instruction (result_id, type_id,
 * and all ID/ResultId/Type-type operands).
 */
static std::vector<uint32_t> get_all_id_operands(const Instruction& inst)
{
    std::vector<uint32_t> ids;
    for (const auto& op : inst.operands()) {
        uint32_t t = op.type;
        if (t == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID) ||
            t == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID) ||
            t == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_ID)) {
            if (op.offset < inst.words().size()) {
                ids.push_back(inst.words()[op.offset]);
            }
        }
    }
    debug_print("ALL_ID_OPS: rid=%u ops=%zu ids=[", inst.result_id(), ids.size());
    for (size_t i = 0; i < ids.size(); ++i) {
        if (i > 0) debug_print(",");
        debug_print("%u", ids[i]);
    }
    debug_print("]\n");
    return ids;
}

/**
 * @brief Build a constant from operand values for a given opcode.
 */
/**
 * @brief Evaluate a binary arithmetic/logic/shift/bitwise SPIR-V opcode
 *        on scalar integer operands and return the result.
 *
 * Handles OpIAdd, OpISub, OpIMul, OpSDiv/OpUDiv, OpSMod/OpUMod,
 * OpBitwiseAnd/Or/Xor, OpShiftRightLogical, OpShiftLeftLogical,
 * OpShiftRightArithmetic, OpFAdd, OpFSub, OpFMul, OpFDiv, OpNot,
 * OpLogicalNot, OpLogicalAnd/Or, OpLogicalEqual/NotEqual,
 * OpIEqual/INotEqual, OpSLessThan/UGreaterThan variants, OpSelect,
 * OpConvertFToU/S, OpConvertUToF/SToF, OpSignBitSet, OpBitCount.
 *
 * @return the computed result, or 0 if the opcode/operands are unsupported.
 */
static uint64_t evaluate_arithmetic_op(spv::Op opcode,
                                       const std::vector<uint32_t>& arg_values)
{
    if (arg_values.size() < 1) return 0;

    // Operation categories for the arithmetic/logic/convert ops handled here.
    // (F* ops and comparison ops are handled by inner switches below.)
    enum class ArithOp {
        IAdd, ISub, IMul, SDiv_UDiv, SMod_UMod,
        BitwiseAnd, BitwiseOr, BitwiseXor,
        ShiftRLogical, ShiftLLogical, ShiftRArithmetic,
        LogicalNot, LogicalAnd, LogicalOr,
        Logical_I_Equal, Logical_I_NotEqual,
        Select,
        ConvertFToU, ConvertFToS,
        ConvertUToF, ConvertSToF,
        SignBitSet, BitCount,
        Count
    };

    // Sorted by spv::Op enum value for binary search.
    constexpr std::array<std::pair<spv::Op, ArithOp>, 28> arith_table = {{
        {spv::Op::OpIAdd, ArithOp::IAdd},
        {spv::Op::OpISub, ArithOp::ISub},
        {spv::Op::OpIMul, ArithOp::IMul},
        {spv::Op::OpSDiv, ArithOp::SDiv_UDiv},
        {spv::Op::OpUDiv, ArithOp::SDiv_UDiv},
        {spv::Op::OpSMod, ArithOp::SMod_UMod},
        {spv::Op::OpUMod, ArithOp::SMod_UMod},
        {spv::Op::OpBitwiseAnd, ArithOp::BitwiseAnd},
        {spv::Op::OpBitwiseOr, ArithOp::BitwiseOr},
        {spv::Op::OpBitwiseXor, ArithOp::BitwiseXor},
        {spv::Op::OpShiftRightLogical, ArithOp::ShiftRLogical},
        {spv::Op::OpShiftLeftLogical, ArithOp::ShiftLLogical},
        {spv::Op::OpShiftRightArithmetic, ArithOp::ShiftRArithmetic},
        {spv::Op::OpLogicalNot, ArithOp::LogicalNot},
        {spv::Op::OpLogicalAnd, ArithOp::LogicalAnd},
        {spv::Op::OpLogicalOr, ArithOp::LogicalOr},
        {spv::Op::OpLogicalEqual, ArithOp::Logical_I_Equal},
        {spv::Op::OpLogicalNotEqual, ArithOp::Logical_I_NotEqual},
        {spv::Op::OpIEqual, ArithOp::Logical_I_Equal},
        {spv::Op::OpINotEqual, ArithOp::Logical_I_NotEqual},
        {spv::Op::OpSelect, ArithOp::Select},
        {spv::Op::OpConvertFToU, ArithOp::ConvertFToU},
        {spv::Op::OpConvertFToS, ArithOp::ConvertFToS},
        {spv::Op::OpConvertUToF, ArithOp::ConvertUToF},
        {spv::Op::OpConvertSToF, ArithOp::ConvertSToF},
        {spv::Op::OpSignBitSet, ArithOp::SignBitSet},
        {spv::Op::OpBitCount, ArithOp::BitCount},
        {spv::Op::OpNot, ArithOp::BitCount}, // sentinel: maps to default
    }};

    auto it = std::lower_bound(
        arith_table.begin(), arith_table.end(),
        opcode,
        [](const std::pair<spv::Op, ArithOp>& entry, spv::Op val) noexcept {
            return entry.first < val;
        });
    const ArithOp cat = (it != arith_table.end() && it->first == opcode)
        ? it->second : ArithOp::BitCount; // default for OpNot

    switch (cat) {
    case ArithOp::IAdd:
        if (arg_values.size() >= 2) return static_cast<uint64_t>(arg_values[0]) +
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case ArithOp::ISub:
        if (arg_values.size() >= 2) return static_cast<uint64_t>(arg_values[0]) -
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case ArithOp::IMul:
        if (arg_values.size() >= 2) return static_cast<uint64_t>(arg_values[0]) *
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case ArithOp::SDiv_UDiv:
        if (arg_values.size() >= 2 && arg_values[1] != 0) return static_cast<uint64_t>(arg_values[0]) /
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case ArithOp::SMod_UMod:
        if (arg_values.size() >= 2 && arg_values[1] != 0) return static_cast<uint64_t>(arg_values[0]) %
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case ArithOp::BitwiseAnd:
        if (arg_values.size() >= 2) return static_cast<uint64_t>(arg_values[0]) &
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case ArithOp::BitwiseOr:
        if (arg_values.size() >= 2) return static_cast<uint64_t>(arg_values[0]) |
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case ArithOp::BitwiseXor:
        if (arg_values.size() >= 2) return static_cast<uint64_t>(arg_values[0]) ^
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case ArithOp::ShiftRLogical:
        if (arg_values.size() >= 2) {
            uint64_t shift = arg_values[1] % 32;
            return static_cast<uint64_t>(arg_values[0]) >> shift;
        }
        return 0;
    case ArithOp::ShiftLLogical:
        if (arg_values.size() >= 2) {
            uint64_t shift = arg_values[1] % 32;
            return static_cast<uint64_t>(arg_values[0]) << shift;
        }
        return 0;
    case ArithOp::ShiftRArithmetic:
        if (arg_values.size() >= 2) {
            uint64_t shift = arg_values[1] % 32;
            int32_t val = static_cast<int32_t>(arg_values[0]);
            return static_cast<uint32_t>(val >> shift);
        }
        return 0;
    case ArithOp::LogicalNot:
        if (arg_values.size() >= 1) return arg_values[0] == 0 ? 1 : 0;
        return 0;
    case ArithOp::LogicalAnd:
        if (arg_values.size() >= 2) return (arg_values[0] != 0 && arg_values[1] != 0) ? 1 : 0;
        return 0;
    case ArithOp::LogicalOr:
        if (arg_values.size() >= 2) return (arg_values[0] != 0 || arg_values[1] != 0) ? 1 : 0;
        return 0;
    case ArithOp::Logical_I_Equal:
        if (arg_values.size() >= 2) return (arg_values[0] == arg_values[1] ? 1 : 0);
        return 0;
    case ArithOp::Logical_I_NotEqual:
        if (arg_values.size() >= 2) return (arg_values[0] != arg_values[1] ? 1 : 0);
        return 0;
    case ArithOp::Select:
        if (arg_values.size() >= 3) return arg_values[0] != 0 ? arg_values[1] : arg_values[2];
        return 0;
    case ArithOp::ConvertFToU:
    case ArithOp::ConvertFToS:
        if (arg_values.size() >= 1) return static_cast<uint32_t>(static_cast<float>(arg_values[0]));
        return 0;
    case ArithOp::ConvertUToF:
    case ArithOp::ConvertSToF:
        if (arg_values.size() >= 1) return static_cast<uint32_t>(static_cast<uint32_t>(arg_values[0]));
        return 0;
    case ArithOp::SignBitSet:
        if (arg_values.size() >= 1) {
            int32_t val = static_cast<int32_t>(arg_values[0]);
            return (val < 0) ? 1 : 0;
        }
        return 0;
    case ArithOp::BitCount:
        if (arg_values.size() >= 1) {
            uint32_t v = arg_values[0];
            uint64_t result = 0;
            while (v) { result += v & 1; v >>= 1; }
            return result;
        }
        return 0;
    default: // OpNot
        if (arg_values.size() >= 1) return ~static_cast<uint64_t>(arg_values[0]);
        return 0;
    }
}

/**
 * @brief Fold composite operations: OpCompositeConstruct, OpCompositeExtract,
 *        OpCompositeInsert, OpVectorShuffle.
 *
 * These handle:
 *   CompositeConstruct: build a vector/matrix from constant scalars
 *   CompositeExtract: extract element N from a composite (N must be constant)
 *   CompositeInsert: insert a value into a composite at element N
 *   VectorShuffle: shuffle two vectors with constant component masks
 */
static std::unique_ptr<Instruction> fold_composite_op(
    Module& module, spv::Op opcode, uint32_t result_type_id,
    const std::vector<uint32_t>& arg_ids,
    const std::unordered_map<uint32_t, std::vector<uint32_t>>& constant_map,
    const std::unordered_set<uint32_t>& constant_ids)
{
    debug_print("FOLD_COMP: opcode=%u arg_ids=%zu\n", opcode, arg_ids.size());
    for (size_t i = 0; i < arg_ids.size(); ++i) {
        debug_print("FOLD_COMP: arg[%zu]=%u\n", i, arg_ids[i]);
    }
    // Collect constant values for each argument
    std::vector<std::vector<uint32_t>> all_vals;
    for (uint32_t arg_id : arg_ids) {
        auto it = constant_map.find(arg_id);
        debug_print("FOLD_COMP: lookup arg_id=%u found=%zu\n", arg_id, it != constant_map.end() ? 1 : 0);
        if (it != constant_map.end() && !it->second.empty()) {
            all_vals.push_back(it->second);
        } else {
            debug_print("FOLD_COMP: arg_id=%u NOT found in constant_map, returning nullptr\n", arg_id);
            return nullptr; // not all args are constant
        }
    }

    switch (opcode) {
    case spv::Op::OpCompositeConstruct: {
        // Use the constant_map entry directly (it already has the element IDs)
        if (!all_vals.empty() && !all_vals[0].empty()) {
            return make_constant_composite(module, all_vals[0]);
        }
        return nullptr;
    }

    case spv::Op::OpCompositeExtract: {
        // OpCompositeExtract: type_id result_id composite id, index1, index2, ...
        // First arg is the composite, rest are constant indices
        if (all_vals.size() < 2) return nullptr;
        const std::vector<uint32_t>& composite_vals = all_vals[0];
        // Flatten indices (handle nested composites like matrices)
        std::vector<uint32_t> indices;
        for (size_t i = 1; i < all_vals.size(); ++i) {
            indices.insert(indices.end(), all_vals[i].begin(), all_vals[i].end());
        }
        // Simple 1D/2D extraction
        uint32_t result_idx = 0;
        if (indices.size() == 1) {
            result_idx = indices[0];
        } else if (indices.size() >= 2) {
            // For 2D (matrix): row * width + col
            // We need the element width (type of first element)
            uint32_t elem_count = static_cast<uint32_t>(composite_vals.size());
            uint32_t stride = indices[1]; // column index
            result_idx = indices[0] * stride + indices[1];
        }
        if (result_idx >= composite_vals.size()) return nullptr;
        // Create a scalar constant with the extracted value
        std::vector<uint32_t> elem_vec = {composite_vals[result_idx]};
        return make_constant_composite(module, elem_vec);
    }

    case spv::Op::OpCompositeInsert: {
        // OpCompositeInsert: type_id result_id inserted_value composite id, index1, ...
        // Result is a new composite with the value inserted
        if (all_vals.size() < 3) return nullptr;
        uint32_t val = all_vals[0][0]; // value to insert
        std::vector<uint32_t> base = all_vals[1]; // base composite
        std::vector<uint32_t> indices;
        for (size_t i = 2; i < all_vals.size(); ++i) {
            indices.insert(indices.end(), all_vals[i].begin(), all_vals[i].end());
        }
        uint32_t insert_idx = 0;
        if (!indices.empty()) insert_idx = indices[0];
        if (insert_idx >= base.size()) return nullptr;
        base[insert_idx] = val;
        return make_constant_composite(module, base);
    }

    case spv::Op::OpVectorShuffle: {
        // OpVectorShuffle: type_id result_id vec1 vec2, component1, component2, ...
        // Components are indices into vec1 (0..n-1) or vec2+n (n..2n-1)
        if (all_vals.size() < 2) return nullptr;
        std::vector<uint32_t> v1 = all_vals[0];
        std::vector<uint32_t> v2 = all_vals[1];
        std::vector<uint32_t> combined;
        combined.insert(combined.end(), v1.begin(), v1.end());
        combined.insert(combined.end(), v2.begin(), v2.end());
        // Remaining args are component indices
        for (size_t i = 2; i < all_vals.size(); ++i) {
            uint32_t idx = all_vals[i][0];
            if (idx < combined.size()) {
                // Return the shuffled element as a scalar constant
                return make_constant_composite(module, std::vector<uint32_t>{combined[idx]});
            }
        }
        return nullptr;
    }

    default:
        return nullptr;
    }
}

/**
 * @brief Build a constant instruction from a computed result value.
 */
static std::unique_ptr<Instruction> create_constant_instruction(
    Module& module, spv::Op result_type_opcode, uint32_t result_type_id,
    uint64_t result_val, int vec_size)
{
    if (result_type_opcode == spv::Op::OpTypeInt) {
        if (vec_size == 1) {
            // Look up bit width from the actual type instruction.
            std::shared_ptr<const Instruction> type_inst =
                module.find_by_id(result_type_id);
            int bit_width = 32; // fallback
            if (type_inst && type_inst->words().size() >= 3) {
                bit_width = static_cast<int>(type_inst->words()[2]);
            }
            if (bit_width == 8) {
                return make_constant_int(module, result_type_id,
                                         static_cast<uint32_t>(result_val & 0xFF));
            } else if (bit_width == 16) {
                return make_constant_int(module, result_type_id,
                                         static_cast<uint32_t>(result_val & 0xFFFF));
            } else if (bit_width == 32) {
                return make_constant_int(module, result_type_id,
                                         static_cast<uint32_t>(result_val));
            } else if (bit_width == 64) {
                return make_constant_int64(module, result_type_id,
                                           static_cast<uint32_t>(result_val >> 32),
                                           static_cast<uint32_t>(result_val));
            }
        } else {
            std::vector<uint32_t> elems(vec_size,
                static_cast<uint32_t>(result_val));
            return make_constant_composite(module, elems);
        }
    } else if (result_type_opcode == spv::Op::OpTypeFloat) {
        if (vec_size == 1) {
            return make_constant_float(module, result_type_id,
                                       static_cast<float>(result_val));
        } else {
            std::vector<uint32_t> elems(vec_size,
                static_cast<uint32_t>(result_val));
            return make_constant_composite(module, elems);
        }
    }
    return nullptr;
}

static std::unique_ptr<Instruction> build_constant_from_ops(
    Module& module, spv::Op opcode, uint32_t result_type_id,
    const std::vector<uint32_t>& arg_ids,
    const std::unordered_map<uint32_t, std::vector<uint32_t>>& constant_map,
    const std::unordered_set<uint32_t>& constant_ids)
{
    (void)constant_ids; // used by caller

    // Get the scalar value of each arg
    std::vector<uint32_t> arg_values;
    for (uint32_t arg_id : arg_ids) {
        auto it = constant_map.find(arg_id);
        if (it != constant_map.end()) {
            arg_values.insert(arg_values.end(), it->second.begin(), it->second.end());
        }
    }

    if (arg_values.empty()) return nullptr;

    // Determine the element count from the type
    std::shared_ptr<const Instruction> type_inst =
        module.find_by_id(result_type_id);
    if (!type_inst) return nullptr;

    int vec_size = 1; // default scalar
    if (type_inst->opcode() == spv::Op::OpTypeVector) {
        vec_size = static_cast<int>(type_inst->words().back());
    }

    // Check composite operations first (they handle composite types directly)
    if (opcode == spv::Op::OpCompositeConstruct ||
        opcode == spv::Op::OpCompositeExtract ||
        opcode == spv::Op::OpCompositeInsert ||
        opcode == spv::Op::OpVectorShuffle) {
        return fold_composite_op(module, opcode, result_type_id, arg_ids,
                                 constant_map, constant_ids);
    }

    // Evaluate the opcode using the helper
    uint64_t result_val = evaluate_arithmetic_op(opcode, arg_values);

    // Determine the result type and create the constant
    spv::Op type_opcode = type_inst->opcode();
    if (type_opcode != spv::Op::OpTypeInt &&
        type_opcode != spv::Op::OpTypeFloat &&
        type_opcode != spv::Op::OpTypeVector) {
        return nullptr; // Can only create scalar/vector constants
    }

    return create_constant_instruction(module, type_opcode, result_type_id,
                                       result_val, vec_size);
}

/**
 * @brief Check if all ID operands of an instruction are constants.
 */
static bool all_operands_constant(
    const Instruction& inst,
    const std::unordered_set<uint32_t>& constant_ids)
{
    for (const auto& op : inst.operands()) {
        if (op.type != static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_ID)) {
            continue;
        }
        if (constant_ids.find(inst.words()[op.offset]) == constant_ids.end()) {
            return false;
        }
    }
    return true;
}

/**
 * @brief Find the set ID and selector for an ExtInst instruction.
 */
static bool get_extinst_selector(const Instruction& inst,
                                  uint32_t& set_id, uint32_t& selector)
{
    // Try subclass first
    auto ext = spirv_rewriter::as<spirv_rewriter::ExtInstInstruction>(
        const_cast<Instruction*>(&inst));
    if (ext) {
        set_id = ext->extinst_set_id();
        selector = ext->selector();
        return true;
    }
    // Fallback for plain Instruction
    const auto& w = inst.words();
    if (w.size() < 5) return false;
    set_id = w[3];
    selector = w[4];
    return true;
}

/**
 * @brief Extract argument IDs from an ExtInst instruction.
 *
 * ExtInst layout: type_id, result_id, set_id, selector, [args...]
 * We extract IDs from operands starting at index 4 (first arg).
 */
static std::vector<uint32_t> extract_extinst_arg_ids(
    const Instruction& inst)
{
    std::vector<uint32_t> arg_ids;
    for (size_t i = 4; i < inst.operands().size(); ++i) {
        uint32_t op_type = get_operand_type(inst, i);
        uint32_t val = get_operand_id(inst, i);
        if (op_type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_ID) ||
            op_type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            if (val != 0) {
                arg_ids.push_back(val);
            }
        }
    }
    return arg_ids;
}

/**
 * @brief Evaluate a GLSLstd450 selector on pre-fetched double args.
 *
 * Returns the computed result, or 0.0 if the selector is unsupported.
 */
static double evaluate_extinst_selector(uint32_t selector,
                                         const std::vector<double>& double_args,
                                         int arg_idx)
{
    double arg = double_args[arg_idx % double_args.size()];

    constexpr std::array<GLSLstd450, 25> selector_values = {{
        GLSLstd450Floor, GLSLstd450Fma, GLSLstd450FMax, GLSLstd450FMin,
        GLSLstd450FMix, GLSLstd450FSign, GLSLstd450FAbs,
        GLSLstd450UClamp, GLSLstd450Step, GLSLstd450SmoothStep,
        GLSLstd450Trunc, GLSLstd450Fract, GLSLstd450Modf,
        GLSLstd450Radians, GLSLstd450Degrees, GLSLstd450Exp, GLSLstd450Exp2,
        GLSLstd450Log, GLSLstd450Log2, GLSLstd450Pow,
        GLSLstd450Sin, GLSLstd450Cos, GLSLstd450Sqrt, GLSLstd450Ceil,
        GLSLstd450Round
    }};
    auto it = std::lower_bound(
        selector_values.begin(), selector_values.end(),
        static_cast<GLSLstd450>(selector),
        [](GLSLstd450 lhs, GLSLstd450 rhs) noexcept { return lhs < rhs; });
    const size_t idx = it != selector_values.end() && *it == static_cast<GLSLstd450>(selector)
        ? static_cast<size_t>(std::distance(selector_values.begin(), it)) : static_cast<size_t>(-1);
    switch (idx) {
    case 0: return std::floor(arg);
    case 1: return (double_args.size() >= 3) ? double_args[0] * double_args[1] + double_args[2] : 0.0;
    case 2: return std::max(arg, double_args.size() > 1 ? double_args[1] : arg);
    case 3: return std::min(arg, double_args.size() > 1 ? double_args[1] : arg);
    case 4: return (double_args.size() >= 3) ? double_args[0] * (1.0 - double_args[2]) + double_args[1] * double_args[2] : 0.0;
    case 5: return (arg > 0.0) ? 1.0 : ((arg < 0.0) ? -1.0 : 0.0);
    case 6: return std::abs(arg);
    case 7: return (double_args.size() >= 3) ? std::min(std::max(arg, double_args[1]), double_args[2]) : 0.0;
    case 8: return (double_args.size() >= 2) ? (arg >= double_args[1]) ? 1.0 : 0.0 : 0.0;
    case 9: return (double_args.size() >= 3) ? (std::min(std::max((arg - double_args[0]) / (double_args[2] - double_args[0]), 0.0), 1.0)) : 0.0;
    case 10: return std::trunc(arg);
    case 11: return arg - std::floor(arg);
    case 12: return (double_args.size() >= 2) ? arg - std::floor(arg / double_args[1]) * double_args[1] : 0.0;
    case 13: return arg * (3.14159265358979 / 180.0);
    case 14: return arg * (180.0 / 3.14159265358979);
    case 15: return std::exp(arg);
    case 16: return std::exp2(arg);
    case 17: return (arg > 0.0) ? std::log(arg) : 0.0;
    case 18: return (arg > 0.0) ? std::log2(arg) : 0.0;
    case 19: return (arg >= 0.0) ? std::pow(arg, double_args.size() > 1 ? double_args[1] : arg) : 0.0;
    case 20: return std::sin(arg);
    case 21: return std::cos(arg);
    case 22: return (arg >= 0.0) ? std::sqrt(arg) : 0.0;
    case 23: return std::ceil(arg);
    default: return std::round(arg);
    }
}

/**
 * @brief Evaluate an ExtInst instruction at compile time.
 */
static std::unique_ptr<Instruction> evaluate_extinst(
    Module& module, const Instruction& inst, uint32_t extinst_set,
    uint32_t selector,
    const std::unordered_map<uint32_t, std::vector<uint32_t>>& constant_map,
    uint32_t result_type_id)
{
    (void)extinst_set; // We only fold GLSLstd450

    // Extract argument IDs and look up values
    std::vector<uint32_t> arg_ids = extract_extinst_arg_ids(inst);
    for (size_t i = 4; i < inst.operands().size(); ++i) {
        (void)get_operand_type(inst, i);
        (void)get_operand_id(inst, i);
    }

    if (arg_ids.empty()) return nullptr;

    // Get arg values from constant_map
    std::vector<double> double_args;
    for (uint32_t arg_id : arg_ids) {
        auto it = constant_map.find(arg_id);
        if (it != constant_map.end() && !it->second.empty()) {
            double_args.push_back(static_cast<double>(it->second[0]));
        } else {
            return nullptr;
        }
    }

    // Handle vector types by repeating scalar operation
    int vec_size = 1;
    std::shared_ptr<const Instruction> result_type =
        module.find_by_id(result_type_id);
    if (result_type && result_type->opcode() == spv::Op::OpTypeVector) {
        vec_size = static_cast<int>(result_type->words().back());
    }

    // Evaluate selector for each vector component
    for (int v = 0; v < vec_size; ++v) {
        double result = evaluate_extinst_selector(selector, double_args, v);
        if (!result_type) return nullptr;

        spv::Op type_opcode = result_type->opcode();
        if (type_opcode == spv::Op::OpTypeFloat) {
            if (vec_size == 1) {
                return make_constant_float(module, result_type_id,
                                           static_cast<float>(result));
            } else {
                std::vector<uint32_t> elems(vec_size,
                    static_cast<uint32_t>(result));
                return make_constant_composite(module, elems);
            }
        }
    }

    return nullptr;
}

} // anonymous namespace


// ── fold_constants helpers ────────────────────────────────────────────

/**
 * @brief Check if an instruction is foldable (all ID operands are constants).
 */
static bool is_foldable(
    const Instruction& inst,
    const std::unordered_set<uint32_t>& constant_ids)
{
    uint32_t rid = inst.result_id();
    if (rid == 0) { debug_print("IS_FOLD: rid=%u=0, reject\n", rid); return false; }

    spv::Op opcode = static_cast<spv::Op>(inst.opcode());
    uint32_t type_id = inst.type_id();
    debug_print("IS_FOLD: rid=%u opcode=%u type_id=%u\n", rid, static_cast<unsigned>(opcode), type_id);
    if (type_id == 0) { debug_print("IS_FOLD: type_id=0, reject\n"); return false; }

    if (opcode == spv::Op::OpExtInst) {
        const auto& ops = inst.operands();
        auto ext = spirv_rewriter::as<spirv_rewriter::ExtInstInstruction>(
            const_cast<Instruction*>(&inst));
        if (ext) {
            // Use ExtInstInstruction::arguments() for typed access
            auto args = ext->arguments();
            for (size_t i = 0; i < args.size(); ++i) {
                uint32_t arg_id = args[i];
                if (constant_ids.find(arg_id) == constant_ids.end()) {
                    return false;
                }
            }
        } else {
            // Fallback for plain Instruction
            for (size_t i = 4; i < ops.size(); ++i) {
                const auto& op = ops[i];
                uint32_t t = op.type;
                if ((t == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID) ||
                     t == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) &&
                    op.offset > 4) {
                    if (op.offset < inst.words().size()) {
                        uint32_t val = inst.words()[op.offset];
                        if (constant_ids.find(val) == constant_ids.end()) {
                            return false;
                        }
                    }
                }
            }
        }
        return true;
    }
    bool result = all_operands_constant(inst, constant_ids);
    debug_print("IS_FOLD: all_ops_const=%d for rid=%u opcode=%u\n", result, rid, static_cast<unsigned>(opcode));
    return result;
}

size_t Module::fold_constants() noexcept
{
    // Pass 1: Build the set of constant-producing IDs and their values
    auto [constant_ids, constant_map] = build_constant_data(*this);

    size_t folded = 0;
    bool changed = true;
    int iteration = 0;
    constexpr int kMaxIterations = 10;

    // Iteratively fold until no more changes (handles chains like
    // sin(constant) -> const, then cos(sin(const)) -> const)
    while (changed && iteration < kMaxIterations) {
        ++iteration;
        changed = false;
        uint32_t next_new_id = find_next_id(*this);

        // Collect fold candidates using the helper
        struct FoldCandidate {
            std::vector<std::unique_ptr<Instruction>>::iterator it;
            uint32_t old_rid;
            uint32_t type_id;
            uint32_t opcode_val;
        };
        std::vector<FoldCandidate> candidates;

        for (auto it = instructions_.begin(); it != instructions_.end(); ++it) {
            if (is_foldable(**it, constant_ids)) {
                debug_print("FOLD_CAND: result_id=%u opcode=%u type_id=%u\n",
                    (*it)->result_id(), (*it)->opcode(), (*it)->type_id());
                candidates.push_back({it, (*it)->result_id(), (*it)->type_id(), (*it)->opcode()});
            }
        }

        // Pre-assign unique IDs for replacements
        std::vector<uint32_t> preassigned_ids;
        for (size_t i = 0; i < candidates.size(); ++i) {
            preassigned_ids.push_back(next_new_id);
            next_new_id += 1;
        }

        // Build replacement constants with pre-assigned IDs
        std::vector<std::tuple<std::vector<std::unique_ptr<Instruction>>::iterator,
                               std::shared_ptr<Instruction>, uint32_t>> replacements;

        for (size_t i = 0; i < candidates.size(); ++i) {
            auto& cand = candidates[i];
            uint32_t new_rid = preassigned_ids[i];
            uint32_t opcode = cand.opcode_val;

            std::unique_ptr<Instruction> new_const = nullptr;

            if (opcode == static_cast<uint32_t>(spv::Op::OpExtInst)) {
                uint32_t ext_set, ext_sel;
                if (get_extinst_selector(**cand.it, ext_set, ext_sel)) {
                    new_const = evaluate_extinst(
                        *this, **cand.it, ext_set, ext_sel, constant_map, cand.type_id);
                }
            }

            debug_print("FOLD_BUILD: opcode=%u type_id=%u\n", opcode, cand.type_id);
            if (!new_const) {
                std::vector<uint32_t> arg_ids;
                debug_print("FOLD_BUILD: op=%u num_ops=%zu\n", opcode, cand.it->get()->operands().size());
                for (size_t j = 0; j < cand.it->get()->operands().size(); ++j) {
                    uint32_t op_type = get_operand_type(*cand.it->get(), j);
                    debug_print("FOLD_BUILD: j=%u op_type=%u\n", j, op_type);
                    if (op_type == static_cast<uint32_t>(
                            spv_operand_type_t::SPV_OPERAND_TYPE_ID) ||
                        op_type == static_cast<uint32_t>(
                            spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
                        arg_ids.push_back(get_operand_id(*cand.it->get(), j));
                        debug_print("FOLD_BUILD: added id=%u\n", arg_ids.back());
                    }
                }
                debug_print("FOLD_BUILD: arg_ids=%zu\n", arg_ids.size());
                new_const = build_constant_from_ops(
                    *this, static_cast<spv::Op>(opcode), cand.type_id,
                    arg_ids, constant_map, constant_ids);
                if (new_const) {
                    debug_print("FOLD_BUILD: returned opcode=%u wc=%u\n", 
                        new_const->opcode(), new_const->word_count());
                } else {
                    debug_print("FOLD_BUILD: returned nullptr\n");
                }
            }

            if (new_const) {
                debug_print("FOLD_NEW: old_rid=%u new_rid=%u opcode=%u\n",
                    cand.old_rid, new_rid, new_const->opcode());
                debug_print("FOLD_NEW_DEBUG: before set_result_id, words[1]=%u words[2]=%u\n",
                    new_const->words()[1], new_const->words().size() > 2 ? new_const->words()[2] : 0);
                new_const->set_result_id(new_rid);
                new_const->set_type_id(cand.type_id);
                debug_print("FOLD_NEW_DEBUG: after set_type_id, words[1]=%u words[2]=%u type_id_=%u\n",
                    new_const->words()[1], new_const->words().size() > 2 ? new_const->words()[2] : 0, new_const->type_id());
                new_const->mutable_words()[1] = new_rid;
                // Set type_id in words for instructions that have it
                if (new_const->word_count() >= 3) {
                    new_const->mutable_words()[2] = cand.type_id;
                }
                debug_print("FOLD_NEW_DEBUG: after setting words, words[1]=%u words[2]=%u\n",
                    new_const->words()[1], new_const->words().size() > 2 ? new_const->words()[2] : 0);
                // Preserve the original instruction's word count so the
                // GPU runtime's parser (which uses SPIRV-Tools) sees the
                // expected operand count for this instruction slot.
                // Read word count from the header word (words[0] >> 16), not
                // the cached word_count_ member which may differ after
                // manual word manipulation (e.g. test's Instruction(6)
                // with header wc=5).
                uint32_t orig_wc = static_cast<uint32_t>(cand.it->get()->words()[0]) >> 16;
                if (orig_wc != new_const->word_count()) {
                    new_const->resize(orig_wc);
                }
                bound_ = std::max(bound_, new_rid + 2);
                replacements.emplace_back(cand.it,
                    std::shared_ptr<Instruction>(new_const.release(),
                        [](Instruction*) {}), cand.old_rid);
            }
        }

        // Apply replacements: insert new constants, remap references, erase old
        std::vector<std::unique_ptr<Instruction>>* instrs =
            const_cast<std::vector<std::unique_ptr<Instruction>>*>(&instructions_);
        for (int idx = static_cast<int>(replacements.size()) - 1; idx >= 0; --idx) {
            auto& [it, new_ptr, old_id] = replacements[idx];
            Instruction* raw_ptr = new_ptr.get();
            new_ptr.reset();
            std::unique_ptr<Instruction> new_c(raw_ptr);
            if (!new_c) {
                debug_print("FOLD_ERASE: new_c is null, skipping\n");
                continue;
            }
            uint32_t new_id = new_c->result_id();
            debug_print("FOLD_INSERT: at iterator, old_id=%u new_id=%u\n", old_id, new_id);
            uint32_t old_type_id = it->get()->type_id();
            auto new_it = instrs->insert(it, std::move(new_c));
            for (auto& other : *instrs) {
                if (other.get() != new_it->get()) {
                    remap_id_references(*other, old_id, new_id, false, old_type_id);
                    // Fix: ensure word_count matches actual words size after remap
                    // This is critical for serialize() which uses word_count() to count bytes
                    if (static_cast<uint16_t>(other->words().size()) != other->word_count()) {
                        other->mutable_words()[0] = (static_cast<uint32_t>(other->words().size()) << 16) | other->opcode();
                    }
                }
            }
            if (new_id >= bound_) {
                bound_ = new_id + 1;
            }
            debug_print("FOLD_ERASE: erasing at iterator for old_id=%u\n", old_id);
            erase(std::next(new_it));
            folded++;
            changed = true;
            constant_ids.insert(new_id);
            constant_map[new_id] = constant_value_words(*new_it->get());
        }
    }

    // After the while loop, scan all instructions to ensure bound_ covers
    // all result IDs (find_next_id can reset bound_ to a lower value).
    for (const auto& inst : instructions_) {
        uint32_t rid = inst->result_id();
        if (rid >= bound_) {
            bound_ = rid + 1;
        }
    }

    return folded;
}

// ── Helpers ──────────────────────────────────────────────────────────────

// Data-driven persistent opcode lookup (sorted by enum value for binary search).
constexpr std::array<spv::Op, 48> persistent_opcode_values = {{
    spv::Op::OpNop,
    spv::Op::OpUndef,
    spv::Op::OpSource,
    spv::Op::OpSourceExtension,
    spv::Op::OpName,
    spv::Op::OpMemberName,
    spv::Op::OpString,
    spv::Op::OpLine,
    spv::Op::OpExtension,
    spv::Op::OpExtInstImport,
    spv::Op::OpMemoryModel,
    spv::Op::OpEntryPoint,
    spv::Op::OpExecutionMode,
    spv::Op::OpCapability,
    spv::Op::OpTypeInt,
    spv::Op::OpTypeFloat,
    spv::Op::OpTypeVector,
    spv::Op::OpTypeMatrix,
    spv::Op::OpTypeImage,
    spv::Op::OpTypeSampler,
    spv::Op::OpTypeSampledImage,
    spv::Op::OpTypeArray,
    spv::Op::OpTypeRuntimeArray,
    spv::Op::OpTypeStruct,
    spv::Op::OpTypePointer,
    spv::Op::OpTypeFunction,
    spv::Op::OpConstantTrue,
    spv::Op::OpConstantFalse,
    spv::Op::OpConstant,
    spv::Op::OpConstantComposite,
    spv::Op::OpConstantSampler,
    spv::Op::OpConstantNull,
    spv::Op::OpSpecConstantTrue,
    spv::Op::OpSpecConstantFalse,
    spv::Op::OpSpecConstant,
    spv::Op::OpSpecConstantComposite,
    spv::Op::OpSpecConstantOp,
    spv::Op::OpVariable,
    spv::Op::OpDecorate,
    spv::Op::OpMemberDecorate,
    spv::Op::OpDecorationGroup,
    spv::Op::OpGroupDecorate,
    spv::Op::OpGroupMemberDecorate,
    spv::Op::OpLoopMerge,
    spv::Op::OpSelectionMerge,
    spv::Op::OpLabel,
    spv::Op::OpDecorateId,
    spv::Op::OpDecorateStringGOOGLE,
}};

static bool persistent_op_less(spv::Op lhs, spv::Op rhs) noexcept {
    return lhs < rhs;
}

// Check whether an opcode represents a persistent (non-control-flow) instruction
// that should survive dead-code elimination and other optimizations.
static bool is_persistent_opcode(spv::Op opcode) noexcept
{
    auto it = std::lower_bound(
        persistent_opcode_values.begin(),
        persistent_opcode_values.end(),
        opcode,
        persistent_op_less);
    return it != persistent_opcode_values.end() && *it == opcode;
}

// ── Module::kill_unused_variables ───────────────────────────────────────

size_t Module::kill_unused_variables() noexcept
{
    // Dead-code elimination: trace liveness from function return values
    // and OpStore targets, then erase instructions whose results are
    // unreachable.

    std::unordered_set<uint32_t> live_ids;
    std::unordered_set<uint32_t> var_ids;

    // Collect OpVariable IDs.
    for (const auto& inst : instructions_) {
        if (inst->opcode() == spv::Op::OpVariable) {
            var_ids.insert(inst->result_id());
        }
    }

    // Trace liveness for each function.
    std::vector<FunctionInfo> funcs = functions();
    bool changed = true;
    while (changed) {
        changed = false;
        for (const auto& func : funcs) {
            auto func_start = instructions_.end();
            auto func_end = instructions_.end();
            for (auto it = instructions_.begin(); it != instructions_.end(); ++it) {
                if ((*it)->result_id() == func.id) {
                    func_start = it;
                }
                if ((*it)->opcode() == spv::Op::OpFunctionEnd
                        && (*it)->result_id() == func.id) {
                    func_end = std::next(it);
                    break;
                }
            }
            if (func_start == instructions_.end() || func_end == instructions_.end()) {
                continue;
            }

            for (auto it = std::prev(func_end); it != func_start; --it) {
                Instruction& inst = **it;
                spv::Op opcode = static_cast<spv::Op>(inst.opcode());

                // OpReturnValue: the returned value is live.
                if (auto ret = spirv_rewriter::as<spirv_rewriter::ReturnInstruction>(
                        const_cast<Instruction*>(&inst))) {
                    uint32_t val = ret->value();
                    if (val != 0 && live_ids.insert(val).second) {
                        changed = true;
                    }
                }
                // OpBranchConditional: condition is live.
                else if (auto bc = spirv_rewriter::as<spirv_rewriter::BranchConditionalInstruction>(
                        const_cast<Instruction*>(&inst))) {
                    uint32_t val = bc->condition();
                    if (val != 0 && live_ids.insert(val).second) {
                        changed = true;
                    }
                }
                // OpFunctionCall: function ID and arguments are live.
                else if (auto fc = spirv_rewriter::as<spirv_rewriter::FunctionCallInstruction>(
                        const_cast<Instruction*>(&inst))) {
                    uint32_t func_id = fc->function();
                    if (func_id != 0) {
                        live_ids.insert(func_id);
                    }
                    for (uint32_t arg : fc->arguments()) {
                        if (arg != 0 && live_ids.insert(arg).second) {
                            changed = true;
                        }
                    }
                }

                // If result_id is live, all ID operands become live.
                uint32_t rid = inst.result_id();
                if (rid != 0 && live_ids.count(rid)) {
                    for (const auto& op : inst.operands()) {
                        if (op.offset < inst.words().size()) {
                            uint32_t val = inst.words()[op.offset];
                            if (val != 0 && live_ids.insert(val).second) {
                                changed = true;
                            }
                        }
                    }
                }

                // OpStore: the target variable (first operand) is live.
                if (opcode == spv::Op::OpStore) {
                    uint32_t val = inst.operand_value_at(0);
                    if (val != 0 && live_ids.insert(val).second) {
                        changed = true;
                    }
                }
            }
        }
    }

    // Build set of types referenced by persistent instructions
    std::unordered_set<uint32_t> type_ids;
    for (const auto& inst : instructions_) {
        if (is_persistent_opcode(static_cast<spv::Op>(inst->opcode()))) {
            if (inst->type_id() != 0) type_ids.insert(inst->type_id());
        }
    }

    size_t erased = 0;
    for (auto it = instructions_.begin(); it != instructions_.end(); ) {
        Instruction& inst = **it;
        spv::Op opcode = static_cast<spv::Op>(inst.opcode());
        uint32_t rid = inst.result_id();

        if (is_persistent_opcode(opcode)) {
            ++it;
            continue;
        }

        if (rid != 0 && live_ids.count(rid)) {
            ++it;
            continue;
        }

        // Keep OpVariable if it has DecorationLinkageAttributes.
        if (opcode == spv::Op::OpVariable && var_ids.count(rid)) {
            bool has_linkage = false;
            for (const auto& other : instructions_) {
                if (other->opcode() == spv::Op::OpDecorate) {
                    if (other->words().size() > 1
                            && other->words()[1] == rid) {
                        uint32_t decor = 0;
                        if (other->words().size() > 2) {
                            decor = other->words()[2];
                        }
                        if (decor == static_cast<uint32_t>(
                                spv::Decoration::DecorationLinkageAttributes)) {
                            has_linkage = true;
                            break;
                        }
                    }
                }
            }
            if (has_linkage) {
                ++it;
                continue;
            }
        }

        // Keep type instructions that are referenced by other types
        if (type_ids.count(rid)) {
            ++it;
            continue;
        }

        // Keep control-flow terminators (OpFunctionEnd, OpLabel, OpReturn, etc.)
        if (opcode == spv::Op::OpFunctionEnd ||
            opcode == spv::Op::OpFunction ||
            opcode == spv::Op::OpLabel ||
            opcode == spv::Op::OpReturn ||
            opcode == spv::Op::OpBranch ||
            opcode == spv::Op::OpBranchConditional ||
            opcode == spv::Op::OpReturnValue) {
            ++it;
            continue;
        }

        // Keep OpStore whose target is live (tracked during liveness tracing)
        if (opcode == static_cast<uint32_t>(spv::Op::OpStore)) {
            const auto& ops = inst.operands();
            if (!ops.empty() && ops[0].offset < inst.words().size()) {
                uint32_t target = inst.words()[ops[0].offset];
                if (live_ids.count(target)) {
                    ++it;
                    continue;
                }
            }
        }

        it = erase(it);
        erased++;
    }

    return erased;
}

// ── Module::fold_identities ───────────────────────────────────────────

size_t Module::fold_identities() noexcept
{
    // Identity folding: replace ops with identity operands by their other operand.
    // All replacements preserve the original result_id, so reference remapping is free.
    size_t folded = 0;

    // Build constant map (needed for identity checks).
    auto [constant_ids, constant_map] = build_constant_data(*this);

    for (auto it = instructions_.begin(); it != instructions_.end(); ) {
        Instruction& inst = **it;
        spv::Op opcode = static_cast<spv::Op>(inst.opcode());
        uint32_t rid = inst.result_id();
        
        // ── Float identity ops ──────────────────────────────────────
        if (opcode == spv::Op::OpFAdd || opcode == spv::Op::OpFSub ||
            opcode == spv::Op::OpFDiv) {
            const auto& ops = inst.operands();
            if (ops.size() >= 3) {
                uint32_t op0 = get_operand_id(inst, 0);  // result_type
                uint32_t op2 = get_operand_id(inst, 2);  // arg1
                uint32_t op3 = get_operand_id(inst, 3);  // arg2

                // fadd(x,0)->x, fsub(x,0)->x: identity=0 on arg1
                // fdiv(x,1)->x: identity=1 on arg2
                auto is_float_identity = [&](uint32_t check_arg, uint64_t v) {
                    if (opcode == spv::Op::OpFDiv && check_arg == op3 && v == 1) return true;
                    if ((opcode == spv::Op::OpFAdd || opcode == spv::Op::OpFSub) &&
                            check_arg == op2 && v == 0) return true;
                    return false;
                };

                // Check arg1 first (fadd/fsub identity)
                auto it2 = constant_map.find(op2);
                if (it2 != constant_map.end() && is_float_identity(op2, get_val64(it2->second))) {
                    remap_id_references(inst, op2, op3, false, op0);
                    it = erase(it);
                    folded++;
                    continue;
                }
                // Check arg2 (fdiv identity)
                auto it3 = constant_map.find(op3);
                if (it3 != constant_map.end() && is_float_identity(op3, get_val64(it3->second))) {
                    remap_id_references(inst, op3, op2, false, op0);
                    it = erase(it);
                    folded++;
                    continue;
                }
            }
        }

        // ── Integer identity ops ────────────────────────────────────
        if (opcode == spv::Op::OpIAdd || opcode == spv::Op::OpISub ||
            opcode == spv::Op::OpIMul || opcode == spv::Op::OpSDiv ||
            opcode == spv::Op::OpUDiv || opcode == spv::Op::OpSRem ||
            opcode == spv::Op::OpSMod || opcode == spv::Op::OpUMod) {
            const auto& ops = inst.operands();
            if (ops.size() >= 4) {
                uint32_t op0 = get_operand_id(inst, 0);  // result_type
                uint32_t op1 = get_operand_id(inst, 1);  // result
                uint32_t op2 = get_operand_id(inst, 2);  // arg1
                uint32_t op3 = get_operand_id(inst, 3);  // arg2

                auto is_int_identity = [&](uint64_t v) {
                    if ((opcode == spv::Op::OpIAdd || opcode == spv::Op::OpISub) && v == 0) return true;
                    if (opcode == spv::Op::OpIMul && v == 1) return true;
                    if ((opcode == spv::Op::OpSDiv || opcode == spv::Op::OpUDiv) && (v == 0 || v == 1)) return true;
                    if ((opcode == spv::Op::OpSRem || opcode == spv::Op::OpSMod || opcode == spv::Op::OpUMod) && (v == 0 || v == 1)) return true;
                    return false;
                };

                bool folded_any = false;

                // Check arg1: if constant matches identity, fold arg1 -> arg2
                if (try_fold_identity(*this, inst, constant_map, op2, op3, op0, is_int_identity)) {
                    // Special: mod(x, 0) -> 0, mod(x, 1) -> 0 need result remap
                    if ((opcode == spv::Op::OpSRem || opcode == spv::Op::OpSMod || opcode == spv::Op::OpUMod)) {
                        uint64_t val = get_val64(constant_map.at(op2));
                        if (val == 0 || val == 1) {
                            remap_id_references(inst, op1, op2, false, op0);
                        }
                    }
                    folded_any = true;
                }

                // Check arg2: if constant matches identity, fold arg2 -> arg1
                if (!folded_any && try_fold_identity(*this, inst, constant_map, op3, op2, op0, is_int_identity)) {
                    // Special: isub(0, x) -> x needs extra remap
                    if (opcode == spv::Op::OpISub) {
                        uint64_t val = get_val64(constant_map.at(op3));
                        if (val == 0) {
                            remap_id_references(inst, op1, op3, false, op0);
                        }
                    }
                    // Special: mod(x, 1) -> 0 needs result remap
                    if ((opcode == spv::Op::OpSRem || opcode == spv::Op::OpUMod)) {
                        uint64_t val = get_val64(constant_map.at(op3));
                        if (val == 1) {
                            remap_id_references(inst, op1, op3, false, op0);
                        }
                    }
                    folded_any = true;
                }

                if (folded_any) {
                    it = erase(it);
                    folded++;
                    continue;
                }
            }
        }

        // ── Bitwise identity ops ────────────────────────────────────
        if (opcode == spv::Op::OpBitwiseOr || opcode == spv::Op::OpBitwiseAnd ||
            opcode == spv::Op::OpBitwiseXor) {
            const auto& ops = inst.operands();
            if (ops.size() >= 3) {
                uint32_t op0 = get_operand_id(inst, 0);  // result_type
                uint32_t op2 = get_operand_id(inst, 2);  // arg1
                uint32_t op3 = get_operand_id(inst, 3);  // arg2

                auto is_bitwise_identity = [&](uint64_t v) {
                    if (opcode == spv::Op::OpBitwiseOr && v == 0) return true;
                    if (opcode == spv::Op::OpBitwiseAnd && v == 0xFFFFFFFFFFFFFFFFULL) return true;
                    if (opcode == spv::Op::OpBitwiseXor && v == 0) return true;
                    return false;
                };

                bool folded_any = false;

                if (try_fold_identity(*this, inst, constant_map, op2, op3, op0, is_bitwise_identity)) {
                    folded_any = true;
                }
                if (!folded_any && try_fold_identity(*this, inst, constant_map, op3, op2, op0, is_bitwise_identity)) {
                    folded_any = true;
                }

                if (folded_any) {
                    it = erase(it);
                    folded++;
                    continue;
                }
            }
        }

        // ── Select: select(cond, x, x) -> x ──────────────────────────
        if (opcode == spv::Op::OpSelect) {
            const auto& ops = inst.operands();
            if (ops.size() >= 4) {
                uint32_t op2 = get_operand_id(inst, 2);  // cond
                uint32_t op3 = get_operand_id(inst, 3);  // then
                uint32_t op4 = get_operand_id(inst, 4);  // else
                if (op3 != 0 && op4 != 0 && op3 == op4) {
                    // select(cond, x, x) -> x
                    remap_id_references(inst, op3, op4, false, 0);
                    remap_id_references(inst, op2, op4, false, 0);
                    it = erase(it);
                    folded++;
                    continue;
                }
            }
        }

        // ── Shift: shift(x, 0) -> x ──────────────────────────────────
        if (opcode == spv::Op::OpShiftRightLogical ||
            opcode == spv::Op::OpShiftRightArithmetic ||
            opcode == spv::Op::OpShiftLeftLogical) {
            const auto& ops = inst.operands();
            if (ops.size() >= 3) {
                uint32_t op2 = get_operand_id(inst, 2);  // value
                uint32_t op3 = get_operand_id(inst, 3);  // count

                auto it3 = constant_map.find(op3);
                if (it3 != constant_map.end()) {
                    uint64_t val = get_val64(it3->second);
                    if (val == 0) {
                        // shift(x, 0) -> x
                        remap_id_references(inst, op3, op2, false, 0);
                        it = erase(it);
                        folded++;
                        continue;
                    }
                }
            }
        }

        // ── Convert (identity): convert(x, same_type) -> x ───────────
        if (opcode == spv::Op::OpUConvert || opcode == spv::Op::OpSConvert ||
            opcode == spv::Op::OpFConvert) {
            const auto& ops = inst.operands();
            if (ops.size() >= 2) {
                uint32_t op0 = get_operand_id(inst, 0);  // result_type
                uint32_t op2 = get_operand_id(inst, 2);  // arg
                auto arg_inst = find_by_id(op2);
                if (arg_inst && arg_inst->opcode() == static_cast<uint32_t>(spv::Op::OpTypeFloat)) {
                    uint32_t arg_bits = arg_inst->words().size() > 1 ? arg_inst->words()[1] : 0;
                    if (arg_bits == op0) {
                        it = erase(it);
                        folded++;
                        continue;
                    }
                }
            }
        }

        ++it;
    }

    return folded;
}

// ── Module::kill_dead_stores ────────────────────────────────────────────

size_t Module::kill_dead_stores() noexcept
{
    size_t removed = 0;
    const auto funcs = functions();

    for (const auto& fn : funcs) {
        // Collect store indices and their target variable IDs
        struct StoreInfo {
            size_t idx;
            uint32_t target_var_id;
        };
        std::vector<StoreInfo> stores;

        for (size_t i = fn.begin_instr; i <= static_cast<size_t>(fn.end_instr); ++i) {
            if (i >= instructions_.size()) break;
            auto& inst = instructions_[i];
            if (inst->opcode() != static_cast<uint32_t>(spv::Op::OpStore)) continue;
            auto& words = inst->words();
            if (words.size() >= 2) {
#ifdef SPIRV_REWRITER_DEBUG
                std::cerr << "DEBUG collect_store: idx=" << i
                          << " target_id=" << words[1]
                          << " inst_id=" << inst->result_id() << std::endl;
#endif
                stores.push_back({i, words[1]});
            }
        }

        // For each store, check if there's a load of the same target between
        // this store and the next store (or function end).
        // Iterate backwards so that erasing doesn't affect earlier indices.
        for (ptrdiff_t i = static_cast<ptrdiff_t>(stores.size()) - 1; i >= 0; --i) {
            bool has_load = false;
            uint32_t target = stores[i].target_var_id;

            // Find the instruction after this store
            size_t store_idx = stores[i].idx;
            size_t next_store_idx = (static_cast<size_t>(i) + 1 < stores.size())
                ? stores[i + 1].idx
                : fn.end_instr + 1;

            // Check all instructions between this store and next store
            for (size_t j = store_idx + 1; j < next_store_idx && j < instructions_.size(); ++j) {
                auto& instr = instructions_[j];
                if (instr->opcode() == static_cast<uint32_t>(spv::Op::OpLoad)) {
                    auto& words = instr->words();
                    if (words.size() >= 2 && words[1] == target) {
                        has_load = true;
                        break;
                    }
                }
            }

            if (!has_load) {
                uint32_t erased_ptr_id = target;
                // Save pointer to the erased instruction before shifting
                std::shared_ptr<Instruction> erased_inst;
                if (stores[i].idx < instructions_.size()) {
                    erased_inst = std::shared_ptr<Instruction>(
                        instructions_[stores[i].idx].get(),
                        [](Instruction*) {});
                }
                instructions_.erase(instructions_.begin() + static_cast<ptrdiff_t>(stores[i].idx));
                ++removed;

#ifdef SPIRV_REWRITER_DEBUG
                std::cerr << "DEBUG kill_dead_stores: removed store to " << erased_ptr_id
                          << " at idx " << stores[i].idx << std::endl;
#endif
                // Erase the access chain that computed this pointer (if its only
                // remaining users are loads, the chain is now dead too).
                bool erased_access = false;
                for (size_t j = stores[i].idx; j > fn.begin_instr; --j) {
                    if (j >= instructions_.size()) break;
                    auto& instr = instructions_[j];
                    if (!instr) continue;
                    spv::Op opcode = static_cast<spv::Op>(instr->opcode());
                    if (opcode != spv::Op::OpAccessChain &&
                        opcode != spv::Op::OpInBoundsAccessChain &&
                        opcode != spv::Op::OpPtrAccessChain) continue;

                    auto& words = instr->words();
                    if (words.size() < 2) continue;

                    // Branch 1: the access chain's base matches the erased pointer
                    if (words[1] == erased_ptr_id) {
                        erase_by_id(instr->result_id());
                        erase_by_id(erased_ptr_id);
                        erased_access = true;
                        break;
                    }

                    // Branch 2: the access chain's result is the erased pointer —
                    // erase it only if all remaining users are loads or stores.
                    uint32_t rid = instr->result_id();
                    if (rid != 0) {
                        auto refs = find_all_referencing(rid);
                        bool all_non_stores = std::all_of(refs.begin(), refs.end(),
                            [&erased_inst](const auto& r) {
                                return r.get() == erased_inst.get() ||
                                       r->opcode() == static_cast<uint32_t>(spv::Op::OpLoad);
                            });
                        if (all_non_stores) {
                            erase_by_id(rid);
                            erase_by_id(erased_ptr_id);
                            erased_access = true;
                            break;
                        }
                    }
                }
            }
        }

        // Second pass: remove loads from variables with no stores, and loads
        // after their last store. Also remove cascading dead stores.
        std::map<uint32_t, size_t> last_store;
        for (size_t i = fn.begin_instr; i <= static_cast<size_t>(fn.end_instr); ++i) {
            if (i >= instructions_.size()) break;
            auto& inst = instructions_[i];
            if (!inst || inst->opcode() != static_cast<uint32_t>(spv::Op::OpStore)) continue;
            auto& words = inst->words();
            if (words.size() >= 2) {
                last_store[words[1]] = i;  // takes the latest position
            }
        }

        // Remove dead loads and cascade-remove their consuming stores.
        for (size_t i = fn.begin_instr; i <= static_cast<size_t>(fn.end_instr); ++i) {
            if (i >= instructions_.size()) break;
            auto& inst = instructions_[i];
            if (!inst || inst->opcode() != static_cast<uint32_t>(spv::Op::OpLoad)) continue;
            auto& words = inst->words();
            if (words.size() < 2) continue;

            uint32_t target = words[1];
            bool dead = (last_store.find(target) == last_store.end()) || (i > last_store[target]);
            if (!dead) continue;

            erase_by_id(inst->result_id());

            // Walk backwards: erase any store whose pointer operand matches this load's result.
            for (size_t j = i; j > fn.begin_instr; --j) {
                if (j >= instructions_.size()) break;
                auto& sinst = instructions_[j];
                if (!sinst || sinst->opcode() != static_cast<uint32_t>(spv::Op::OpStore)) continue;
                auto& sw = sinst->words();
                if (sw.size() >= 2 && sw[1] == inst->result_id()) {
                    erase_by_id(sinst->result_id());
                    i--;  // adjust loop index after erase
                    break;
                }
            }
        }
    }

    return removed;
}

// ── Module::coalesce_loads ──────────────────────────────────────────────

size_t Module::coalesce_loads() noexcept
{
    size_t replaced = 0;
    const auto funcs = functions();

    for (const auto& fn : funcs) {
        // Find sequences of loads from the same variable
        for (size_t i = fn.begin_instr; i <= static_cast<size_t>(fn.end_instr); ++i) {
            if (i >= instructions_.size()) break;
            auto& load_inst = instructions_[i];
            if (load_inst->opcode() != static_cast<uint32_t>(spv::Op::OpLoad)) continue;
            auto& load_words = load_inst->words();
            if (load_words.size() < 2) continue;
            uint32_t target = load_words[1];
            uint32_t first_result_id = load_inst->result_id();

            // Find subsequent consecutive loads from the same variable.
            // Collect redundant loads in a vector first, then process them
            // bottom-to-top so erasing doesn't shift earlier indices.
            struct RedundantLoad {
                size_t index;
                uint32_t result_id;
            };
            std::vector<RedundantLoad> redundants;

            for (size_t j = i + 1; j <= static_cast<size_t>(fn.end_instr); ++j) {
                if (j >= instructions_.size()) break;
                auto& instr = instructions_[j];
                if (instr->opcode() != static_cast<uint32_t>(spv::Op::OpLoad)) break;
                auto& words = instr->words();
                if (words.size() < 2) break;
                if (words[1] != target) break;

                redundants.push_back({j, instr->result_id()});
            }

            // Process from end to beginning so erase doesn't shift earlier indices
            for (auto it = redundants.rbegin(); it != redundants.rend(); ++it) {
                size_t j = it->index;
                uint32_t redundant_result = it->result_id;

                // Remap all references from redundant_result to first_result_id
                auto referencing = find_all_referencing_mut(redundant_result);
                for (auto& ref : referencing) {
                    remap_id_references(*ref, redundant_result, first_result_id, false, 0);
                    // Fix word count to match actual words size
                    if (static_cast<uint16_t>(ref->words().size()) != ref->word_count()) {
                        ref->mutable_words()[0] = (static_cast<uint32_t>(ref->words().size()) << 16) | ref->opcode();
                    }
                }

                // Erase the specific instruction at position j
                if (j < instructions_.size()) {
                    instructions_.erase(instructions_.begin() + static_cast<long>(j));
                    // Update function end_instr since we erased an instruction
                    // within this function's body.
                }
                ++replaced;
            }
        }
    }

    return replaced;
}

// ── Module::simplify_function_signatures ────────────────────────────────

size_t Module::simplify_function_signatures() noexcept
{
    size_t total_removed = 0;
    const auto funcs = functions();

    for (const auto& fn : funcs) {
        // Collect all call sites for this function
        auto call_sites = find_all_mut(spv::Op::OpFunctionCall);
        std::vector<std::shared_ptr<Instruction>> function_calls;
        for (auto& call : call_sites) {
            if (call->opcode() == static_cast<uint32_t>(spv::Op::OpFunctionCall)
                    && call->words().size() >= 2) {
                // The function ID is operand at index 4 (after type, result, control)
                if (call->words().size() >= 5) {
                    uint32_t callee_id = call->words()[4];
                    if (callee_id == fn.id) {
                        function_calls.push_back(call);
                    }
                }
            }
        }

        // Determine which parameters are actually used
        // Parameter operand indices in call: starts at index 5 (after type, result, control, func_id)
        std::vector<bool> param_used(fn.parameter_ids.size(), false);

        for (auto& call : function_calls) {
            auto& words = call->words();
            for (size_t j = 1; j < fn.parameter_ids.size() && j < words.size() - 5; ++j) {
                param_used[j - 1] = true;
            }
        }

        // Check parameter usage in function body
        for (size_t i = fn.begin_instr; i <= static_cast<size_t>(fn.end_instr); ++i) {
            if (i >= instructions_.size()) break;
            auto& inst = instructions_[i];
            for (size_t p = 0; p < fn.parameter_ids.size(); ++p) {
                auto refs = find_all_referencing(fn.parameter_ids[p]);
                for (auto& ref : refs) {
                    if (ref->opcode() != static_cast<uint32_t>(spv::Op::OpFunctionParameter)) {
                        param_used[p] = true;
                        break;
                    }
                }
            }
        }

        // Collect parameters to remove
        std::vector<uint32_t> params_to_remove;
        for (size_t p = 0; p < fn.parameter_ids.size(); ++p) {
            if (!param_used[p]) {
                params_to_remove.push_back(p);
            }
        }

        if (params_to_remove.empty()) continue;

        // Build new function type without unused parameters
        // Find the OpTypeFunction instruction
        auto type_funcs = find_all(spv::Op::OpTypeFunction);
        uint32_t type_func_id = 0;
        for (auto& tf : type_funcs) {
            if (tf->words().size() >= 3 && tf->words()[2] == fn.type_id) {
                type_func_id = tf->result_id();
                break;
            }
        }

        if (!type_func_id) continue;

        // Build new parameter list (indices of params to keep).
        std::vector<uint32_t> new_params;
        for (size_t p = 0; p < fn.parameter_ids.size(); ++p) {
            if (!std::binary_search(params_to_remove.begin(), params_to_remove.end(), static_cast<size_t>(p))) {
                new_params.push_back(p);
            }
        }

        // Create new OpTypeFunction
        uint32_t old_type_id = fn.type_id;
        uint32_t new_func_type_id = find_next_id(*this);

        // Build words for new OpTypeFunction: opcode+count, result_id, return_type, [param_types...]
        std::vector<uint32_t> new_words;
        new_words.push_back(static_cast<uint32_t>(3 + new_params.size()) << 16
                            | static_cast<uint32_t>(spv::Op::OpTypeFunction));
        new_words.push_back(new_func_type_id);
        new_words.push_back(fn.return_type_id);
        for (size_t p : new_params) {
            // Get param type from OpFunctionParameter
            size_t param_instr_idx = fn.begin_instr + 1 + static_cast<size_t>(p);
            if (param_instr_idx < instructions_.size()) {
                auto& param_inst = instructions_[param_instr_idx];
                if (param_inst->opcode() == static_cast<uint32_t>(spv::Op::OpFunctionParameter)) {
                    new_words.push_back(param_inst->type_id());
                }
            }
        }

        auto new_type = Module::create_instruction(new_words);
        if (!new_type) continue;

        // Replace the old OpTypeFunction
        auto it = std::find_if(begin(), end(),
            [&type_func_id](const auto& inst) { return inst->result_id() == type_func_id; });
        if (it != end()) {
            replace(it, std::move(new_type), type_func_id, new_func_type_id);
        }

        // Update function's type_id reference
        auto fn_inst = find_by_id(fn.id);
        if (fn_inst) {
            auto words = fn_inst->mutable_words();
            for (size_t w = 0; w < words.size(); ++w) {
                if (words[w] == old_type_id) {
                    words[w] = new_func_type_id;
                }
            }
            if (fn_inst->type_id() == old_type_id) {
                fn_inst->set_type_id(new_func_type_id);
            }
        }

        // Remove OpFunctionParameter instructions
        for (size_t p : params_to_remove) {
            size_t param_idx = fn.begin_instr + 1 + static_cast<size_t>(p);
            if (param_idx < instructions_.size()) {
                erase_by_id(instructions_[param_idx]->result_id());
            }
        }

        // Adjust call site operand indices: erase words for removed params
        // (starting at index 5) and update word_count in words[0].
        for (auto& call : function_calls) {
            std::vector<uint32_t>& words_ref = call->words();
            int offset = 0;
            for (size_t p : params_to_remove) {
                if (static_cast<size_t>(p + 1) < words_ref.size()) {
                    words_ref.erase(words_ref.begin() + static_cast<long>(5 + offset));
                    --offset;
                }
            }
            // Update word count: add number of removed params to the high 16 bits.
            uint32_t old_wc = words_ref[0] >> 16;
            words_ref[0] = static_cast<uint32_t>(
                (static_cast<uint32_t>(old_wc) + static_cast<uint32_t>(params_to_remove.size())) << 16
                | (words_ref[0] & 0xFFFF));
        }

        total_removed += params_to_remove.size();
    }

    return total_removed;
}

// ── Module::loop_unroll ──────────────────────────────────────────────────

static bool is_loop_bound_constant(Module& module, uint32_t comp_result_id, uint32_t& trip_count) noexcept
{
    // Find the OpINotEqual instruction that uses comp_result_id
    auto comp_inst = module.find_by_id(comp_result_id);
    if (!comp_inst || comp_inst->opcode() != static_cast<uint32_t>(spv::Op::OpINotEqual))
        return false;

    auto& words = comp_inst->words();
    if (words.size() < 4) return false;

    // The operands of OpINotEqual are typically (iadd, const) or (const, iadd)
    uint32_t iadd_id = 0;
    uint32_t const_id = 0;

    for (size_t i = 2; i < words.size(); ++i) {
        auto inst = module.find_by_id(words[i]);
        if (inst && inst->opcode() == static_cast<uint32_t>(spv::Op::OpIAdd)) {
            iadd_id = words[i];
        }
        else if (inst && inst->opcode() == static_cast<uint32_t>(spv::Op::OpConstant)) {
            const_id = words[i];
        }
    }

    if (!iadd_id) return false;

    // Get the constant
    auto const_inst = module.find_by_id(const_id);
    if (!const_inst) return false;

    auto& const_words = const_inst->words();
    if (const_words.size() < 2) return false;
    trip_count = const_words[1];
    return true;
}

size_t Module::loop_unroll() noexcept
{
    size_t unrolled = 0;
    const auto funcs = functions();

    for (const auto& fn : funcs) {
        // Find OpLoopMerge in the function using find_if.
        auto merge_it = std::find_if(
            instructions_.begin() + static_cast<std::vector<std::unique_ptr<Instruction>>::difference_type>(fn.begin_instr),
            instructions_.begin() + static_cast<std::vector<std::unique_ptr<Instruction>>::difference_type>(fn.end_instr) + 1,
            [](const auto& inst) {
                return inst->opcode() == static_cast<uint32_t>(spv::Op::OpLoopMerge);
            });
        if (merge_it == instructions_.begin() + static_cast<std::vector<std::unique_ptr<Instruction>>::difference_type>(fn.end_instr) + 1)
            continue;

        auto& inst = *merge_it;
        auto& words = inst->words();
        if (words.size() < 3) continue;

        uint32_t merge_id = words[1];
        uint32_t cond_id = words[2];

        // Get the comparison result ID
        uint32_t trip_count;
        if (!is_loop_bound_constant(*this, cond_id, trip_count))
            continue;

        if (trip_count == 0) {
            // Remove the loop entirely — branch directly to merge
            auto merge_block = find_by_id(merge_id);
            if (merge_block) {
                size_t merge_idx = 0;
                for (size_t k = 0; k < instructions_.size(); ++k) {
                    if (instructions_[k]->result_id() == merge_id) {
                        merge_idx = k;
                        break;
                    }
                }
                // Insert unconditional branch to merge right after OpLoopMerge
                auto br = make_branch(*this, merge_id);
                if (br) {
                    size_t merge_pos = static_cast<size_t>(merge_it - instructions_.begin());
                    insert(instructions_.begin() + static_cast<ptrdiff_t>(merge_pos) + 1, std::move(br));
                    ++merge_idx; // shift
                }
            }
            erase_by_id(inst->result_id());
            ++unrolled;
            continue;
        }

        if (trip_count == 1) {
            // Single iteration — branch to merge after body
            auto merge_block = find_by_id(merge_id);
            if (merge_block) {
                auto br = make_branch(*this, merge_id);
                if (br) {
                    size_t merge_pos = static_cast<size_t>(merge_it - instructions_.begin());
                    insert(instructions_.begin() + static_cast<ptrdiff_t>(merge_pos) + 1, std::move(br));
                }
            }
            erase_by_id(inst->result_id());
            ++unrolled;
            continue;
        }

        // Multi-iteration unroll: duplicate the loop body trip_count times
        // Find the loop body range (between OpLoopMerge and the back-edge OpBranch)
        // The back-edge is the last OpBranch before merge in the merge block
        // Find the OpBranchConditional that branches back to the loop header
        uint32_t header_id = inst->result_id();
        auto header_inst = find_by_id(header_id);
        if (!header_inst) continue;

        // Collect the loop body instructions (after OpLoopMerge, before the back-edge)
        // The back-edge is an OpBranch to the header_id
        size_t merge_pos = static_cast<size_t>(merge_it - instructions_.begin());
        size_t body_start = merge_pos + 1;
        size_t body_end = merge_pos + 1;
        for (size_t j = merge_pos + 1; j <= static_cast<size_t>(fn.end_instr) && j < instructions_.size(); ++j) {
            if (instructions_[j]->opcode() == static_cast<uint32_t>(spv::Op::OpBranch)) {
                auto& bwords = instructions_[j]->words();
                if (bwords.size() >= 2 && bwords[1] == header_id) {
                    body_end = j;
                    break;
                }
            }
            body_end = j;
        }

        if (body_end <= body_start) continue;

        // Clone the body trip_count times
        for (size_t iter = 1; iter < trip_count; ++iter) {
            // Save current offset
            size_t current_offset = merge_pos + 1 + static_cast<size_t>((iter - 1) * (body_end - body_start));

            for (size_t j = body_start; j <= body_end; ++j) {
                if (j >= instructions_.size()) break;
                auto& orig = instructions_[j];
                auto cloned = std::make_unique<Instruction>(orig->word_count());
                std::vector<uint32_t> cloned_words(orig->words().begin(), orig->words().end());
                std::span<uint32_t> cwords = cloned->mutable_words();
                for (size_t w = 0; w < cloned_words.size() && w < cwords.size(); ++w) {
                    cwords[w] = cloned_words[w];
                }

                // Remap IDs in the cloned instruction
                for (size_t w = 1; w < cwords.size(); ++w) {
                    auto remapped_inst = find_by_id(cwords[w]);
                    if (remapped_inst) {
                        if (iter > 1) {
                            remap_id_references(*cloned, remapped_inst->result_id(),
                                remapped_inst->result_id(),
                                remapped_inst->opcode() == static_cast<uint32_t>(spv::Op::OpTypeVector),
                                remapped_inst->type_id());
                        }
                    }
                }

                insert(instructions_.begin() + static_cast<ptrdiff_t>(current_offset), std::move(cloned));
            }

            // Add branch to next iteration or merge
            uint32_t target_id = (iter < trip_count - 1) ? header_id : merge_id;
            // Use a simple unconditional branch
            auto br = make_branch(*this, target_id);
            if (br) {
                insert(instructions_.begin() + static_cast<ptrdiff_t>(merge_pos + static_cast<size_t>(iter) * (body_end - body_start)), std::move(br));
            }
        }

        // Replace back-edge with branch to merge
        for (size_t j = body_start; j <= body_end; ++j) {
            if (j >= instructions_.size()) break;
            if (instructions_[j]->opcode() == static_cast<uint32_t>(spv::Op::OpBranch)) {
                std::vector<uint32_t> bwords(instructions_[j]->words().begin(), instructions_[j]->words().end());
                if (bwords.size() >= 2 && bwords[1] == header_id) {
                    bwords[1] = merge_id;
                }
                std::span<uint32_t> mw = instructions_[j]->mutable_words();
                for (size_t w = 0; w < mw.size() && w < bwords.size(); ++w) {
                    mw[w] = bwords[w];
                }
                instructions_[j]->refresh_id_fields();
            }
        }

        erase_by_id(inst->result_id());
        ++unrolled;
    }

    return unrolled;
}

// ── Module::promote_types ────────────────────────────────────────────────

size_t Module::promote_types() noexcept
{
    size_t replaced = 0;

    // Find all OpTypeInt(1, ...) instructions
    auto int1_types = find_all(spv::Op::OpTypeInt);
    for (auto& inst : int1_types) {
        if (inst->words().size() < 5) continue;
        uint32_t width = inst->words()[3];
        if (width != 1) continue;

        uint32_t signedness = inst->words()[4];
        uint32_t old_id = inst->result_id();

        // Create new OpTypeInt(32, signedness)
        auto new_type = make_type_int(*this, 32, signedness != 0);
        if (!new_type) continue;

        uint32_t new_id = new_type->result_id();

        // Remap all references
        auto referencing = find_all_referencing_mut(old_id);
        for (auto& ref : referencing) {
            remap_id_references(*ref, old_id, new_id, true, 0);
        }

        // Also remap vector component types
        auto vec_types = find_all_mut(spv::Op::OpTypeVector);
        for (auto& vec : vec_types) {
            std::vector<uint32_t> vwords(vec->words().begin(), vec->words().end());
            for (size_t w = 0; w < vwords.size(); ++w) {
                if (vwords[w] == old_id) {
                    vwords[w] = new_id;
                }
            }
            std::vector<uint32_t> mw_copy(vec->words().begin(), vec->words().end());
            for (size_t w = 0; w < mw_copy.size() && w < vwords.size(); ++w) {
                mw_copy[w] = vwords[w];
            }
            std::span<uint32_t> mw_ref = vec->mutable_words();
            for (size_t w = 0; w < mw_ref.size() && w < mw_copy.size(); ++w) {
                mw_ref[w] = mw_copy[w];
            }
            vec->refresh_id_fields();
        }

        erase_by_id(old_id);
        ++replaced;
    }

    // Find all OpTypeFloat(16) instructions
    auto float16_types = find_all(spv::Op::OpTypeFloat);
    for (auto& inst : float16_types) {
        if (inst->words().size() < 3) continue;
        uint32_t bits = inst->words()[2];
        if (bits != 16) continue;

        uint32_t old_id = inst->result_id();

        auto new_type = make_type_float(*this, 32);
        if (!new_type) continue;

        uint32_t new_id = new_type->result_id();

        auto referencing = find_all_referencing_mut(old_id);
        for (auto& ref : referencing) {
            remap_id_references(*ref, old_id, new_id, true, 0);
        }

        auto vec_types = find_all_mut(spv::Op::OpTypeVector);
        for (auto& vec : vec_types) {
            std::vector<uint32_t> vwords(vec->words().begin(), vec->words().end());
            for (size_t w = 0; w < vwords.size(); ++w) {
                if (vwords[w] == old_id) {
                    vwords[w] = new_id;
                }
            }
            std::vector<uint32_t> mw_copy(vec->words().begin(), vec->words().end());
            for (size_t w = 0; w < mw_copy.size() && w < vwords.size(); ++w) {
                mw_copy[w] = vwords[w];
            }
            std::span<uint32_t> mw_ref = vec->mutable_words();
            for (size_t w = 0; w < mw_ref.size() && w < mw_copy.size(); ++w) {
                mw_ref[w] = mw_copy[w];
            }
            vec->refresh_id_fields();
        }

        erase_by_id(old_id);
        ++replaced;
    }

    return replaced;
}

// ── Module::lower_matrix_to_vector ───────────────────────────────────────

size_t Module::lower_matrix_to_vector() noexcept
{
    size_t lowered = 0;
    uint32_t prev_new_vec_id = 0;  // track previous iteration's new_vec for fixup
    auto matrix_types = find_all_mut(spv::Op::OpTypeMatrix);
    debug_print("[LOWER_MAT] found %zu matrix types\n", matrix_types.size());
    for (std::shared_ptr<Instruction>& mat_inst : matrix_types) {
        if (mat_inst->words().size() < 4) continue;

        // Support both 4-word (parser) and 5-word (builder) layouts
        uint32_t component_vec_id;
        uint32_t column_count;
        if (mat_inst->words().size() >= 5) {
            // 5-word layout: words()[3]=col type, words()[4]=col count
            component_vec_id = mat_inst->words()[3];
            column_count = mat_inst->words()[4];
        } else {
            // 4-word layout: words()[2]=col type, words()[3]=col count
            component_vec_id = mat_inst->words()[2];
            column_count = mat_inst->words()[3];
        }

        std::shared_ptr<Instruction> comp_vec = find_by_id(component_vec_id);
        if (!comp_vec || comp_vec->opcode() != static_cast<uint32_t>(spv::Op::OpTypeVector))
            continue;

        if (comp_vec->words().size() < 4) continue;

        uint32_t component_type_id = comp_vec->words()[2];
        uint32_t vec_size = comp_vec->words()[3];

        uint32_t total_components = column_count * vec_size;
        // Create a new vector type with total_components components.
        // Also create a new matrix type with the same column count but
        // wider column type so that GLSLstd450 MatrixTimesVector still
        // validates (it requires a matrix-type left operand).
        // The column_count must equal the new vector's size for MatrixTimesVector.
        // Total columns = column_count * vec_size = total_components.
        std::unique_ptr<Instruction> new_vec =
            make_type_vector(*this, component_type_id, total_components);
        uint32_t new_vec_id = new_vec->result_id();

        // Insert new_vec at the position of the old vector type (the matrix's
        // column type).  This ensures that when modify_vector_width() later
        // replaces the old vector with a modified vector, the new_vec is
        // inserted BEFORE the modified vector, so the forward reference is
        // valid (new_vec → modified_vec, not modified_vec → new_vec).
        auto vec_it = std::find_if(instructions_.begin(), instructions_.end(),
            [&](const auto& inst) { return inst->result_id() == comp_vec->result_id(); });
        if (vec_it != instructions_.end()) {
            insert(vec_it, std::move(new_vec));
        }

        // Build new matrix type: same total structure but columns are the wider vector.
        // The underlying data layout changes (flat vec4) but the type stays
        // mat2x2 so MatrixTimesVector validates (column type == result type).
        // Use 4-word format to match the parser's layout for OpTypeMatrix.
        uint32_t new_mat_id = find_next_id(*this);
        std::unique_ptr<Instruction> new_mat(new Instruction(4));
        new_mat->mutable_words()[0] = (4U << 16) | static_cast<uint32_t>(spv::Op::OpTypeMatrix);
        new_mat->mutable_words()[1] = new_mat_id;     // IdResult
        new_mat->mutable_words()[2] = new_vec_id;      // IdRef (wider column type)
        new_mat->mutable_words()[3] = total_components; // LiteralInteger (matches new vector size)
        new_mat->opcode() = static_cast<uint32_t>(spv::Op::OpTypeMatrix);
        new_mat->set_result_id(new_mat_id);
        new_mat->set_type_id(new_vec_id);
        // Compute operands so remap_id_references works correctly.
        // We manually set up operands for the 4-word OpTypeMatrix layout:
        // words[0]=WordCount+Op, words[1]=IdResult, words[2]=IdRef(col_type), words[3]=Literal
        new_mat->operands_.clear();
        new_mat->operands_.push_back({1, static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)});
        new_mat->operands_.push_back({2, static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID)});
        // words[3] is a LiteralInteger, not an ID operand, so we don't add it

        // Find the old matrix type instruction for in-place replacement.
        auto mat_it2 = std::find_if(instructions_.begin(), instructions_.end(),
            [&](const auto& inst) { return inst->result_id() == mat_inst->result_id(); });
        if (mat_it2 == instructions_.end()) continue;

        // new_vec was already inserted above (so find_next_id sees it for
        // new_mat).  Now insert new_mat right after it.
        insert(std::next(mat_it2), std::move(new_mat));
        debug_print("[LOWER_MAT] insert returned, instructions.size()=%zu\n", instructions_.size());
        uint32_t old_mat_id = mat_inst->result_id();
        debug_print("[LOWER_MAT] OLD_MAT result_id=%u BOUND=%u NEW_MAT result_id=%u NEW_VEC result_id=%u NEW_BOUND=%u\n",
                    old_mat_id, bound(), new_mat_id, new_vec_id, bound());

        std::vector<std::shared_ptr<Instruction>> referencing = find_all_referencing_mut(old_mat_id);
        for (std::shared_ptr<Instruction>& ref : referencing) {
            // Skip the old instruction itself — its result_id stays at old_mat_id
            // while new_mat_id is the new matrix type's ID. Erasing it later
            // avoids any collision.
            if (ref->result_id() == old_mat_id) continue;
            remap_id_references(*ref, old_mat_id, new_mat_id, true, 0);
            // Fix word count to match actual words size after remap
            if (static_cast<uint16_t>(ref->words().size()) != ref->word_count()) {
                ref->mutable_words()[0] = (static_cast<uint32_t>(ref->words().size()) << 16) | ref->opcode();
            }
        }

        // Erase the old matrix type now, before scanning arrays
        // (so we don't hold shared_ptrs across the erase)
        erase_by_id(old_mat_id);

        // Remap all references from the old vector type to the new one.
        // Without this, OpTypeRuntimeArray / OpTypePointer etc. still
        // point at the erased old_vec_id and fail validation.
        // Note: the new_mat already references new_vec_id directly, so no
        // remap needed for it.
        {
            uint32_t current_bound = bound_;
            uint32_t old_type_id = 0;
            std::shared_ptr<Instruction> old_vec = find_by_id(component_vec_id);
            if (old_vec) old_type_id = old_vec->type_id();
            for (std::unique_ptr<Instruction>& instr : instructions_) {
                // Skip the old instruction itself — its result_id changes below,
                // and erasing it later would fail to find it by the old ID.
                if (instr->result_id() == component_vec_id) continue;
                remap_id_references(*instr, component_vec_id, new_vec_id,
                                    true, old_type_id);
                // For type remaps, the catch-all loop in remap_id_references
                // replaces ALL operand words matching old_id — this can
                // accidentally remap execution-mode IDs, etc.  Revert
                // replacements in operands whose type is not ID/TypeId.
                if (instr->opcode() == static_cast<uint32_t>(spv::Op::OpExecutionMode)) {
                    for (Instruction::Operand& op : instr->operands_) {
                        uint32_t spv_type = op.type;
                        if (spv_type != static_cast<uint32_t>(
                                spv_operand_type_t::SPV_OPERAND_TYPE_ID) &&
                            spv_type != static_cast<uint32_t>(
                                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID) &&
                            spv_type != static_cast<uint32_t>(
                                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
                            std::span<uint32_t> w = instr->mutable_words();
                            if (op.offset < w.size() && w[op.offset] == new_vec_id) {
                                w[op.offset] = component_vec_id;
                            }
                        }
                    }
                }
                if (static_cast<uint16_t>(instr->words().size()) != instr->word_count()) {
                    instr->mutable_words()[0] = (static_cast<uint32_t>(instr->words().size()) << 16) | instr->opcode();
                }
                // For OpTypeMatrix/OpTypeRuntimeArray, if the column/element type
                // was remapped, update the column_count to match the new vector's
                // size so that MatrixTimesVector validates.
                if (instr->opcode() == static_cast<uint32_t>(spv::Op::OpTypeMatrix) ||
                    instr->opcode() == static_cast<uint32_t>(spv::Op::OpTypeRuntimeArray)) {
                    std::span<uint32_t> w = instr->mutable_words();
                    if (w.size() > 3 && w[2] == new_vec_id) {
                        // Column type was remapped; set column count to match
                        // the new vector's component count.
                        w[3] = total_components;
                        // Update word count field.
                        w[0] = (static_cast<uint32_t>(instr->word_count()) << 16) | instr->opcode();
                    }
                }
            }
            bound_ = std::max(bound_, current_bound);
        }

        // Fix up matrix column types that were changed by the catch-all
        // remap: any matrix whose column_type was the old_vec_id is now
        // pointing to the new_vec (because the catch-all replaced it).
        // Subsequent iterations' new matrices still reference old_vec_id
        // in their column_type; remap those too so they point to the
        // current new_vec instead.
        for (std::unique_ptr<Instruction>& instr : instructions_) {
            if (instr->opcode() != static_cast<uint32_t>(spv::Op::OpTypeMatrix)) continue;
            std::span<uint32_t> w = instr->mutable_words();
            if (w.size() >= 3 && (w[2] == component_vec_id || w[2] == prev_new_vec_id)) {
                w[2] = new_vec_id;
            }
        }
        prev_new_vec_id = new_vec_id;

        // Erase the old vector type — the new_vec replaces it.
        // Without this, the SPIRV-Tools parser sees duplicate ID 17
        // (old vector + new matrix's IdRef reference).
        erase_by_id(component_vec_id);

        // Now update OpTypeArray members that might reference the matrix type
        // (arrays created before the remap may still hold a ref to old_mat_id)
        std::vector<std::shared_ptr<Instruction>> array_types = find_all_mut(spv::Op::OpTypeArray);
        for (std::shared_ptr<Instruction>& arr : array_types) {
            std::vector<uint32_t> awords(arr->words().begin(), arr->words().end());
            for (size_t w_idx = 0; w_idx < awords.size(); ++w_idx) {
                if (awords[w_idx] == old_mat_id) {
                    awords[w_idx] = new_vec_id;

                    arr->mutable_words()[w_idx] = awords[w_idx];
                }
            }
            arr->refresh_id_fields();
            // Fix word count to match actual words size
            if (static_cast<uint16_t>(arr->words().size()) != arr->word_count()) {
                arr->mutable_words()[0] = (static_cast<uint32_t>(arr->words().size()) << 16) | arr->opcode();
            }
        }

        ++lowered;
    }

    return lowered;
}

} // namespace spirv_rewriter
