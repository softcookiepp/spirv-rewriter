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
#include <cstddef>
#include <cmath>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "spirv_rewriter/spirv_rewriter.hpp"
#include <spirv-tools/libspirv.h>
#include <spirv-tools/libspirv.hpp>
#include "/usr/include/spirv/unified1/GLSL.std.450.h"
#include <cstring>

namespace spirv_rewriter {

// ── Instruction ────────────────────────────────────────────────────────

namespace {

// Map SPIRV-Tools operand type codes to human-readable names.
const char* operand_type_name_from_code(uint32_t code) noexcept
{
    switch (static_cast<spv_operand_type_t>(code)) {
    case spv_operand_type_t::SPV_OPERAND_TYPE_NONE:
        return "None";
    case spv_operand_type_t::SPV_OPERAND_TYPE_ID:
        return "Id";
    case spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID:
        return "IdType";
    case spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID:
        return "IdResult";
    case spv_operand_type_t::SPV_OPERAND_TYPE_MEMORY_SEMANTICS_ID:
        return "IdMemorySemantics";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SCOPE_ID:
        return "IdScope";
    case spv_operand_type_t::SPV_OPERAND_TYPE_LITERAL_INTEGER:
        return "LiteralInteger";
    case spv_operand_type_t::SPV_OPERAND_TYPE_EXTENSION_INSTRUCTION_NUMBER:
        return "LiteralExtensionInstructionNumber";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SPEC_CONSTANT_OP_NUMBER:
        return "LiteralSpecConstantOpNumber";
    case spv_operand_type_t::SPV_OPERAND_TYPE_TYPED_LITERAL_NUMBER:
        return "LiteralTypedNumber";
    case spv_operand_type_t::SPV_OPERAND_TYPE_LITERAL_FLOAT:
        return "LiteralFloat";
    case spv_operand_type_t::SPV_OPERAND_TYPE_LITERAL_STRING:
        return "LiteralString";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SOURCE_LANGUAGE:
        return "SourceLanguage";
    case spv_operand_type_t::SPV_OPERAND_TYPE_EXECUTION_MODEL:
        return "ExecutionModel";
    case spv_operand_type_t::SPV_OPERAND_TYPE_ADDRESSING_MODEL:
        return "AddressingModel";
    case spv_operand_type_t::SPV_OPERAND_TYPE_MEMORY_MODEL:
        return "MemoryModel";
    case spv_operand_type_t::SPV_OPERAND_TYPE_EXECUTION_MODE:
        return "ExecutionMode";
    case spv_operand_type_t::SPV_OPERAND_TYPE_STORAGE_CLASS:
        return "StorageClass";
    case spv_operand_type_t::SPV_OPERAND_TYPE_DIMENSIONALITY:
        return "Dimensionality";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SAMPLER_ADDRESSING_MODE:
        return "SamplerAddressingMode";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SAMPLER_FILTER_MODE:
        return "SamplerFilterMode";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SAMPLER_IMAGE_FORMAT:
        return "SamplerImageFormat";
    case spv_operand_type_t::SPV_OPERAND_TYPE_IMAGE_CHANNEL_ORDER:
        return "ImageChannelOrder";
    case spv_operand_type_t::SPV_OPERAND_TYPE_IMAGE_CHANNEL_DATA_TYPE:
        return "ImageChannelDataType";
    case spv_operand_type_t::SPV_OPERAND_TYPE_FP_ROUNDING_MODE:
        return "FpRoundingMode";
    case spv_operand_type_t::SPV_OPERAND_TYPE_LINKAGE_TYPE:
        return "LinkageType";
    case spv_operand_type_t::SPV_OPERAND_TYPE_ACCESS_QUALIFIER:
        return "AccessQualifier";
    case spv_operand_type_t::SPV_OPERAND_TYPE_FUNCTION_PARAMETER_ATTRIBUTE:
        return "FunctionParameterAttribute";
    case spv_operand_type_t::SPV_OPERAND_TYPE_DECORATION:
        return "Decoration";
    case spv_operand_type_t::SPV_OPERAND_TYPE_BUILT_IN:
        return "BuiltIn";
    case spv_operand_type_t::SPV_OPERAND_TYPE_GROUP_OPERATION:
        return "GroupOperation";
    case spv_operand_type_t::SPV_OPERAND_TYPE_KERNEL_ENQ_FLAGS:
        return "KernelEnqFlags";
    case spv_operand_type_t::SPV_OPERAND_TYPE_KERNEL_PROFILING_INFO:
        return "KernelProfilingInfo";
    case spv_operand_type_t::SPV_OPERAND_TYPE_CAPABILITY:
        return "Capability";
    case spv_operand_type_t::SPV_OPERAND_TYPE_FPENCODING:
        return "FpEncoding";
    case spv_operand_type_t::SPV_OPERAND_TYPE_IMAGE:
        return "Image";
    case spv_operand_type_t::SPV_OPERAND_TYPE_FP_FAST_MATH_MODE:
        return "FpFastMathMode";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SELECTION_CONTROL:
        return "SelectionControl";
    case spv_operand_type_t::SPV_OPERAND_TYPE_LOOP_CONTROL:
        return "LoopControl";
    case spv_operand_type_t::SPV_OPERAND_TYPE_FUNCTION_CONTROL:
        return "FunctionControl";
    case spv_operand_type_t::SPV_OPERAND_TYPE_MEMORY_ACCESS:
        return "MemoryAccess";
    case spv_operand_type_t::SPV_OPERAND_TYPE_FRAGMENT_SHADING_RATE:
        return "FragmentShadingRate";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_ID:
        return "OptionalId";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_IMAGE:
        return "OptionalImage";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_MEMORY_ACCESS:
        return "OptionalMemoryAccess";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_LITERAL_INTEGER:
        return "OptionalLiteralInt";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_LITERAL_NUMBER:
        return "OptionalLiteralNumber";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_TYPED_LITERAL_INTEGER:
        return "OptionalTypedLiteralInt";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_LITERAL_STRING:
        return "OptionalLiteralString";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_ACCESS_QUALIFIER:
        return "OptionalAccessQualifier";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_CIV:
        return "OptionalConstantId";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_FPENCODING:
        return "OptionalFpEncoding";
    case spv_operand_type_t::SPV_OPERAND_TYPE_VARIABLE_ID:
        return "VariableId";
    case spv_operand_type_t::SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER:
        return "VariableLiteralInt";
    case spv_operand_type_t::SPV_OPERAND_TYPE_VARIABLE_LITERAL_INTEGER_ID:
        return "VariableLiteralIntId";
    case spv_operand_type_t::SPV_OPERAND_TYPE_VARIABLE_ID_LITERAL_INTEGER:
        return "VariableIdLiteralInt";
    case spv_operand_type_t::SPV_OPERAND_TYPE_DEBUG_INFO_FLAGS:
        return "DebugInfoFlags";
    case spv_operand_type_t::SPV_OPERAND_TYPE_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING:
        return "DebugBaseTypeAttrEncoding";
    case spv_operand_type_t::SPV_OPERAND_TYPE_DEBUG_COMPOSITE_TYPE:
        return "DebugCompositeType";
    case spv_operand_type_t::SPV_OPERAND_TYPE_DEBUG_TYPE_QUALIFIER:
        return "DebugTypeQualifier";
    case spv_operand_type_t::SPV_OPERAND_TYPE_DEBUG_OPERATION:
        return "DebugOperation";
    case spv_operand_type_t::SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_INFO_FLAGS:
        return "ClDebug100Flags";
    case spv_operand_type_t::SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING:
        return "ClDebug100BaseTypeAttrEncoding";
    case spv_operand_type_t::SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_COMPOSITE_TYPE:
        return "ClDebug100CompositeType";
    case spv_operand_type_t::SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_TYPE_QUALIFIER:
        return "ClDebug100TypeQualifier";
    case spv_operand_type_t::SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_OPERATION:
        return "ClDebug100Operation";
    case spv_operand_type_t::SPV_OPERAND_TYPE_CLDEBUG100_DEBUG_IMPORTED_ENTITY:
        return "ClDebug100ImportedEntity";
    case spv_operand_type_t::SPV_OPERAND_TYPE_FPDENORM_MODE:
        return "FpDenormMode";
    case spv_operand_type_t::SPV_OPERAND_TYPE_FPOPERATION_MODE:
        return "FpOperationMode";
    case spv_operand_type_t::SPV_OPERAND_TYPE_QUANTIZATION_MODES:
        return "QuantizationModes";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OVERFLOW_MODES:
        return "OverflowModes";
    case spv_operand_type_t::SPV_OPERAND_TYPE_RAY_FLAGS:
        return "RayFlags";
    case spv_operand_type_t::SPV_OPERAND_TYPE_RAY_QUERY_INTERSECTION:
        return "RayQueryIntersection";
    case spv_operand_type_t::SPV_OPERAND_TYPE_RAY_QUERY_COMMITTED_INTERSECTION_TYPE:
        return "RayQueryCommittedIntersectionType";
    case spv_operand_type_t::SPV_OPERAND_TYPE_RAY_QUERY_CANDIDATE_INTERSECTION_TYPE:
        return "RayQueryCandidateIntersectionType";
    case spv_operand_type_t::SPV_OPERAND_TYPE_PACKED_VECTOR_FORMAT:
        return "PackedVectorFormat";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_PACKED_VECTOR_FORMAT:
        return "OptionalPackedVectorFormat";
    case spv_operand_type_t::SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_OPERANDS:
        return "CooperativeMatrixOperands";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_COOPERATIVE_MATRIX_OPERANDS:
        return "OptionalCooperativeMatrixOperands";
    case spv_operand_type_t::SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_LAYOUT:
        return "CooperativeMatrixLayout";
    case spv_operand_type_t::SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_USE:
        return "CooperativeMatrixUse";
    case spv_operand_type_t::SPV_OPERAND_TYPE_INITIALIZATION_MODE_QUALIFIER:
        return "InitializationModeQualifier";
    case spv_operand_type_t::SPV_OPERAND_TYPE_HOST_ACCESS_QUALIFIER:
        return "HostAccessQualifier";
    case spv_operand_type_t::SPV_OPERAND_TYPE_LOAD_CACHE_CONTROL:
        return "LoadCacheControl";
    case spv_operand_type_t::SPV_OPERAND_TYPE_STORE_CACHE_CONTROL:
        return "StoreCacheControl";
    case spv_operand_type_t::SPV_OPERAND_TYPE_NAMED_MAXIMUM_NUMBER_OF_REGISTERS:
        return "NamedMaxRegCount";
    case spv_operand_type_t::SPV_OPERAND_TYPE_RAW_ACCESS_CHAIN_OPERANDS:
        return "RawAccessChainOperands";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_RAW_ACCESS_CHAIN_OPERANDS:
        return "OptionalRawAccessChainOperands";
    case spv_operand_type_t::SPV_OPERAND_TYPE_TENSOR_CLAMP_MODE:
        return "TensorClampMode";
    case spv_operand_type_t::SPV_OPERAND_TYPE_COOPERATIVE_MATRIX_REDUCE:
        return "CooperativeMatrixReduce";
    case spv_operand_type_t::SPV_OPERAND_TYPE_TENSOR_ADDRESSING_OPERANDS:
        return "TensorAddressingOperands";
    case spv_operand_type_t::SPV_OPERAND_TYPE_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS:
        return "MatrixMultiplyAccumulateOperands";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_MATRIX_MULTIPLY_ACCUMULATE_OPERANDS:
        return "OptionalMatrixMultiplyAccumulateOperands";
    case spv_operand_type_t::SPV_OPERAND_TYPE_COOPERATIVE_VECTOR_MATRIX_LAYOUT:
        return "CooperativeVectorMatrixLayout";
    case spv_operand_type_t::SPV_OPERAND_TYPE_COMPONENT_TYPE:
        return "ComponentType";
    case spv_operand_type_t::SPV_OPERAND_TYPE_KERNEL_PROPERTY_FLAGS:
        return "KernelPropertyFlags";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_BUILD_IDENTIFIER_FLAGS:
        return "ShaderDebug100BuildIdentifierFlags";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_BASE_TYPE_ATTRIBUTE_ENCODING:
        return "ShaderDebug100BaseTypeAttrEncoding";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_COMPOSITE_TYPE:
        return "ShaderDebug100CompositeType";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_IMPORTED_ENTITY:
        return "ShaderDebug100ImportedEntity";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_INFO_FLAGS:
        return "ShaderDebug100InfoFlags";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_OPERATION:
        return "ShaderDebug100Operation";
    case spv_operand_type_t::SPV_OPERAND_TYPE_SHDEBUG100_DEBUG_TYPE_QUALIFIER:
        return "ShaderDebug100TypeQualifier";
    case spv_operand_type_t::SPV_OPERAND_TYPE_TENSOR_OPERANDS:
        return "TensorOperands";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_TENSOR_OPERANDS:
        return "OptionalTensorOperands";
    case spv_operand_type_t::SPV_OPERAND_TYPE_OPTIONAL_CAPABILITY:
        return "OptionalCapability";
    case spv_operand_type_t::SPV_OPERAND_TYPE_VARIABLE_CAPABILITY:
        return "VariableCapability";
    case spv_operand_type_t::SPV_OPERAND_TYPE_GATHER_MODES:
        return "GatherModes";
    case spv_operand_type_t::SPV_OPERAND_TYPE_ACCESS_SHAPE:
        return "AccessShape";
    default:
        return "(unknown)";
    }
}

// Map SPIR-V Op codes to human-readable names.
const char* op_name(spv::Op opcode) noexcept
{
    switch (opcode) {
    case spv::Op::OpNop: return "OpNop";
    case spv::Op::OpUndef: return "OpUndef";
    case spv::Op::OpSourceContinued: return "OpSourceContinued";
    case spv::Op::OpSource: return "OpSource";
    case spv::Op::OpSourceExtension: return "OpSourceExtension";
    case spv::Op::OpMemberName: return "OpMemberName";
    case spv::Op::OpString: return "OpString";
    case spv::Op::OpConstant: return "OpConstant";
    case spv::Op::OpCapability: return "OpCapability";
    case spv::Op::OpTypeVoid: return "OpTypeVoid";
    case spv::Op::OpTypeBool: return "OpTypeBool";
    case spv::Op::OpTypeInt: return "OpTypeInt";
    case spv::Op::OpTypeFloat: return "OpTypeFloat";
    case spv::Op::OpTypeVector: return "OpTypeVector";
    case spv::Op::OpTypeMatrix: return "OpTypeMatrix";
    case spv::Op::OpTypeImage: return "OpTypeImage";
    case spv::Op::OpTypeSampler: return "OpTypeSampler";
    case spv::Op::OpTypeSampledImage: return "OpTypeSampledImage";
    case spv::Op::OpTypeArray: return "OpTypeArray";
    case spv::Op::OpTypeRuntimeArray: return "OpTypeRuntimeArray";
    case spv::Op::OpTypeStruct: return "OpTypeStruct";
    case spv::Op::OpTypeOpaque: return "OpTypeOpaque";
    case spv::Op::OpTypePointer: return "OpTypePointer";
    case spv::Op::OpTypeFunction: return "OpTypeFunction";
    case spv::Op::OpTypeEvent: return "OpTypeEvent";
    case spv::Op::OpTypeDeviceEvent: return "OpTypeDeviceEvent";
    case spv::Op::OpTypeReserveId: return "OpTypeReserveId";
    case spv::Op::OpTypeQueue: return "OpTypeQueue";
    case spv::Op::OpTypePipe: return "OpTypePipe";
    case spv::Op::OpTypeForwardPointer: return "OpTypeForwardPointer";
    case spv::Op::OpConstantTrue: return "OpConstantTrue";
    case spv::Op::OpConstantFalse: return "OpConstantFalse";
    case spv::Op::OpConstantComposite: return "OpConstantComposite";
    case spv::Op::OpConstantSampler: return "OpConstantSampler";
    case spv::Op::OpConstantNull: return "OpConstantNull";
    case spv::Op::OpSpecConstantTrue: return "OpSpecConstantTrue";
    case spv::Op::OpSpecConstantFalse: return "OpSpecConstantFalse";
    case spv::Op::OpSpecConstant: return "OpSpecConstant";
    case spv::Op::OpSpecConstantComposite: return "OpSpecConstantComposite";
    case spv::Op::OpSpecConstantOp: return "OpSpecConstantOp";
    case spv::Op::OpMemoryModel: return "OpMemoryModel";
    case spv::Op::OpVariable: return "OpVariable";
    case spv::Op::OpImageTexelPointer: return "OpImageTexelPointer";
    case spv::Op::OpLoad: return "OpLoad";
    case spv::Op::OpStore: return "OpStore";
    case spv::Op::OpCopyMemory: return "OpCopyMemory";
    case spv::Op::OpCopyMemorySized: return "OpCopyMemorySized";
    case spv::Op::OpAccessChain: return "OpAccessChain";
    case spv::Op::OpInBoundsAccessChain: return "OpInBoundsAccessChain";
    case spv::Op::OpPtrAccessChain: return "OpPtrAccessChain";
    case spv::Op::OpArrayLength: return "OpArrayLength";
    case spv::Op::OpGenericPtrMemSemantics: return "OpGenericPtrMemSemantics";
    case spv::Op::OpInBoundsPtrAccessChain: return "OpInBoundsPtrAccessChain";
    case spv::Op::OpDecorate: return "OpDecorate";
    case spv::Op::OpMemberDecorate: return "OpMemberDecorate";
    case spv::Op::OpDecorationGroup: return "OpDecorationGroup";
    case spv::Op::OpGroupDecorate: return "OpGroupDecorate";
    case spv::Op::OpGroupMemberDecorate: return "OpGroupMemberDecorate";
    case spv::Op::OpVectorExtractDynamic: return "OpVectorExtractDynamic";
    case spv::Op::OpVectorInsertDynamic: return "OpVectorInsertDynamic";
    case spv::Op::OpVectorShuffle: return "OpVectorShuffle";
    case spv::Op::OpCompositeConstruct: return "OpCompositeConstruct";
    case spv::Op::OpCompositeExtract: return "OpCompositeExtract";
    case spv::Op::OpCompositeInsert: return "OpCompositeInsert";
    case spv::Op::OpCopyObject: return "OpCopyObject";
    case spv::Op::OpTranspose: return "OpTranspose";
    case spv::Op::OpSampledImage: return "OpSampledImage";
    case spv::Op::OpImageSampleImplicitLod: return "OpImageSampleImplicitLod";
    case spv::Op::OpImageSampleExplicitLod: return "OpImageSampleExplicitLod";
    case spv::Op::OpImageSampleDrefImplicitLod: return "OpImageSampleDrefImplicitLod";
    case spv::Op::OpImageSampleDrefExplicitLod: return "OpImageSampleDrefExplicitLod";
    case spv::Op::OpImageSampleProjImplicitLod: return "OpImageSampleProjImplicitLod";
    case spv::Op::OpImageSampleProjExplicitLod: return "OpImageSampleProjExplicitLod";
    case spv::Op::OpImageSampleProjDrefImplicitLod: return "OpImageSampleProjDrefImplicitLod";
    case spv::Op::OpImageSampleProjDrefExplicitLod: return "OpImageSampleProjDrefExplicitLod";
    case spv::Op::OpImageFetch: return "OpImageFetch";
    case spv::Op::OpImageGather: return "OpImageGather";
    case spv::Op::OpImageDrefGather: return "OpImageDrefGather";
    case spv::Op::OpImageRead: return "OpImageRead";
    case spv::Op::OpImageWrite: return "OpImageWrite";
    case spv::Op::OpImage: return "OpImage";
    case spv::Op::OpImageQueryFormat: return "OpImageQueryFormat";
    case spv::Op::OpImageQueryOrder: return "OpImageQueryOrder";
    case spv::Op::OpImageQuerySizeLod: return "OpImageQuerySizeLod";
    case spv::Op::OpImageQuerySize: return "OpImageQuerySize";
    case spv::Op::OpImageQueryLod: return "OpImageQueryLod";
    case spv::Op::OpImageQueryLevels: return "OpImageQueryLevels";
    case spv::Op::OpImageQuerySamples: return "OpImageQuerySamples";
    case spv::Op::OpConvertFToU: return "OpConvertFToU";
    case spv::Op::OpConvertFToS: return "OpConvertFToS";
    case spv::Op::OpConvertSToF: return "OpConvertSToF";
    case spv::Op::OpConvertUToF: return "OpConvertUToF";
    case spv::Op::OpUConvert: return "OpUConvert";
    case spv::Op::OpSConvert: return "OpSConvert";
    case spv::Op::OpFConvert: return "OpFConvert";
    case spv::Op::OpQuantizeToF16: return "OpQuantizeToF16";
    case spv::Op::OpConvertUToPtr: return "OpConvertUToPtr";
    case spv::Op::OpPtrCastToGeneric: return "OpPtrCastToGeneric";
    case spv::Op::OpGenericCastToPtr: return "OpGenericCastToPtr";
    case spv::Op::OpGenericCastToPtrExplicit: return "OpGenericCastToPtrExplicit";
    case spv::Op::OpBitcast: return "OpBitcast";
    case spv::Op::OpSNegate: return "OpSNegate";
    case spv::Op::OpFNegate: return "OpFNegate";
    case spv::Op::OpIAdd: return "OpIAdd";
    case spv::Op::OpFAdd: return "OpFAdd";
    case spv::Op::OpISub: return "OpISub";
    case spv::Op::OpFSub: return "OpFSub";
    case spv::Op::OpIMul: return "OpIMul";
    case spv::Op::OpFMul: return "OpFMul";
    case spv::Op::OpUDiv: return "OpUDiv";
    case spv::Op::OpSDiv: return "OpSDiv";
    case spv::Op::OpFDiv: return "OpFDiv";
    case spv::Op::OpUMod: return "OpUMod";
    case spv::Op::OpSRem: return "OpSRem";
    case spv::Op::OpSMod: return "OpSMod";
    case spv::Op::OpFRem: return "OpFRem";
    case spv::Op::OpFMod: return "OpFMod";
    case spv::Op::OpVectorTimesScalar: return "OpVectorTimesScalar";
    case spv::Op::OpMatrixTimesScalar: return "OpMatrixTimesScalar";
    case spv::Op::OpVectorTimesMatrix: return "OpVectorTimesMatrix";
    case spv::Op::OpMatrixTimesVector: return "OpMatrixTimesVector";
    case spv::Op::OpMatrixTimesMatrix: return "OpMatrixTimesMatrix";
    case spv::Op::OpOuterProduct: return "OpOuterProduct";
    case spv::Op::OpDot: return "OpDot";
    case spv::Op::OpIAddCarry: return "OpIAddCarry";
    case spv::Op::OpISubBorrow: return "OpISubBorrow";
    case spv::Op::OpUMulExtended: return "OpUMulExtended";
    case spv::Op::OpSMulExtended: return "OpSMulExtended";
    case spv::Op::OpAny: return "OpAny";
    case spv::Op::OpAll: return "OpAll";
    case spv::Op::OpIsNan: return "OpIsNan";
    case spv::Op::OpIsInf: return "OpIsInf";
    case spv::Op::OpIsFinite: return "OpIsFinite";
    case spv::Op::OpIsNormal: return "OpIsNormal";
    case spv::Op::OpSignBitSet: return "OpSignBitSet";
    case spv::Op::OpBitwiseOr: return "OpBitwiseOr";
    case spv::Op::OpBitwiseXor: return "OpBitwiseXor";
    case spv::Op::OpBitwiseAnd: return "OpBitwiseAnd";
    case spv::Op::OpNot: return "OpNot";
    case spv::Op::OpLogicalEqual: return "OpLogicalEqual";
    case spv::Op::OpLogicalNotEqual: return "OpLogicalNotEqual";
    case spv::Op::OpLogicalOr: return "OpLogicalOr";
    case spv::Op::OpLogicalAnd: return "OpLogicalAnd";
    case spv::Op::OpLogicalNot: return "OpLogicalNot";
    case spv::Op::OpSelect: return "OpSelect";
    case spv::Op::OpIEqual: return "OpIEqual";
    case spv::Op::OpINotEqual: return "OpINotEqual";
    case spv::Op::OpUGreaterThan: return "OpUGreaterThan";
    case spv::Op::OpSGreaterThan: return "OpSGreaterThan";
    case spv::Op::OpUGreaterThanEqual: return "OpUGreaterThanEqual";
    case spv::Op::OpSGreaterThanEqual: return "OpSGreaterThanEqual";
    case spv::Op::OpULessThan: return "OpULessThan";
    case spv::Op::OpSLessThan: return "OpSLessThan";
    case spv::Op::OpULessThanEqual: return "OpULessThanEqual";
    case spv::Op::OpSLessThanEqual: return "OpSLessThanEqual";
    case spv::Op::OpFOrdEqual: return "OpFOrdEqual";
    case spv::Op::OpFOrdNotEqual: return "OpFOrdNotEqual";
    case spv::Op::OpFOrdLessThan: return "OpFOrdLessThan";
    case spv::Op::OpFOrdGreaterThan: return "OpFOrdGreaterThan";
    case spv::Op::OpFOrdLessThanEqual: return "OpFOrdLessThanEqual";
    case spv::Op::OpFOrdGreaterThanEqual: return "OpFOrdGreaterThanEqual";
    case spv::Op::OpFUnordEqual: return "OpFUnordEqual";
    case spv::Op::OpFUnordNotEqual: return "OpFUnordNotEqual";
    case spv::Op::OpFUnordLessThan: return "OpFUnordLessThan";
    case spv::Op::OpFUnordGreaterThan: return "OpFUnordGreaterThan";
    case spv::Op::OpFUnordLessThanEqual: return "OpFUnordLessThanEqual";
    case spv::Op::OpFUnordGreaterThanEqual: return "OpFUnordGreaterThanEqual";
    case spv::Op::OpShiftRightLogical: return "OpShiftRightLogical";
    case spv::Op::OpShiftRightArithmetic: return "OpShiftRightArithmetic";
    case spv::Op::OpShiftLeftLogical: return "OpShiftLeftLogical";
    case spv::Op::OpBitFieldInsert: return "OpBitFieldInsert";
    case spv::Op::OpBitFieldSExtract: return "OpBitFieldSExtract";
    case spv::Op::OpBitFieldUExtract: return "OpBitFieldUExtract";
    case spv::Op::OpBitReverse: return "OpBitReverse";
    case spv::Op::OpBitCount: return "OpBitCount";
    case spv::Op::OpDPdx: return "OpDPdx";
    case spv::Op::OpDPdy: return "OpDPdy";
    case spv::Op::OpFwidth: return "OpFwidth";
    case spv::Op::OpDPdxFine: return "OpDPdxFine";
    case spv::Op::OpDPdyFine: return "OpDPdyFine";
    case spv::Op::OpFwidthFine: return "OpFwidthFine";
    case spv::Op::OpDPdxCoarse: return "OpDPdxCoarse";
    case spv::Op::OpDPdyCoarse: return "OpDPdyCoarse";
    case spv::Op::OpFwidthCoarse: return "OpFwidthCoarse";
    case spv::Op::OpEmitVertex: return "OpEmitVertex";
    case spv::Op::OpEndPrimitive: return "OpEndPrimitive";
    case spv::Op::OpEmitStreamVertex: return "OpEmitStreamVertex";
    case spv::Op::OpEndStreamPrimitive: return "OpEndStreamPrimitive";
    case spv::Op::OpControlBarrier: return "OpControlBarrier";
    case spv::Op::OpMemoryBarrier: return "OpMemoryBarrier";
    case spv::Op::OpAtomicLoad: return "OpAtomicLoad";
    case spv::Op::OpAtomicStore: return "OpAtomicStore";
    case spv::Op::OpAtomicExchange: return "OpAtomicExchange";
    case spv::Op::OpAtomicCompareExchange: return "OpAtomicCompareExchange";
    case spv::Op::OpAtomicCompareExchangeWeak: return "OpAtomicCompareExchangeWeak";
    case spv::Op::OpAtomicIIncrement: return "OpAtomicIIncrement";
    case spv::Op::OpAtomicIDecrement: return "OpAtomicIDecrement";
    case spv::Op::OpAtomicIAdd: return "OpAtomicIAdd";
    case spv::Op::OpAtomicISub: return "OpAtomicISub";
    case spv::Op::OpAtomicSMin: return "OpAtomicSMin";
    case spv::Op::OpAtomicUMin: return "OpAtomicUMin";
    case spv::Op::OpAtomicSMax: return "OpAtomicSMax";
    case spv::Op::OpAtomicUMax: return "OpAtomicUMax";
    case spv::Op::OpAtomicAnd: return "OpAtomicAnd";
    case spv::Op::OpAtomicOr: return "OpAtomicOr";
    case spv::Op::OpAtomicXor: return "OpAtomicXor";
    case spv::Op::OpPhi: return "OpPhi";
    case spv::Op::OpLoopMerge: return "OpLoopMerge";
    case spv::Op::OpSelectionMerge: return "OpSelectionMerge";
    case spv::Op::OpLabel: return "OpLabel";
    case spv::Op::OpBranch: return "OpBranch";
    case spv::Op::OpBranchConditional: return "OpBranchConditional";
    case spv::Op::OpSwitch: return "OpSwitch";
    case spv::Op::OpKill: return "OpKill";
    case spv::Op::OpReturn: return "OpReturn";
    case spv::Op::OpReturnValue: return "OpReturnValue";
    case spv::Op::OpUnreachable: return "OpUnreachable";
    case spv::Op::OpLifetimeStart: return "OpLifetimeStart";
    case spv::Op::OpLifetimeStop: return "OpLifetimeStop";
    case spv::Op::OpGroupAsyncCopy: return "OpGroupAsyncCopy";
    case spv::Op::OpGroupNonUniformElect: return "OpGroupNonUniformElect";
    case spv::Op::OpGroupNonUniformAll: return "OpGroupNonUniformAll";
    case spv::Op::OpGroupNonUniformAny: return "OpGroupNonUniformAny";
    case spv::Op::OpGroupNonUniformAllEqual: return "OpGroupNonUniformAllEqual";
    case spv::Op::OpGroupNonUniformBroadcast: return "OpGroupNonUniformBroadcast";
    case spv::Op::OpGroupNonUniformBroadcastFirst: return "OpGroupNonUniformBroadcastFirst";
    case spv::Op::OpGroupNonUniformBallot: return "OpGroupNonUniformBallot";
    case spv::Op::OpGroupNonUniformShuffle: return "OpGroupNonUniformShuffle";
    case spv::Op::OpGroupNonUniformShuffleXor: return "OpGroupNonUniformShuffleXor";
    case spv::Op::OpGroupNonUniformShuffleUp: return "OpGroupNonUniformShuffleUp";
    case spv::Op::OpGroupNonUniformShuffleDown: return "OpGroupNonUniformShuffleDown";
    case spv::Op::OpGroupNonUniformIAdd: return "OpGroupNonUniformIAdd";
    case spv::Op::OpGroupNonUniformFAdd: return "OpGroupNonUniformFAdd";
    case spv::Op::OpGroupNonUniformIMul: return "OpGroupNonUniformIMul";
    case spv::Op::OpGroupNonUniformFMul: return "OpGroupNonUniformFMul";
    case spv::Op::OpGroupNonUniformSMin: return "OpGroupNonUniformSMin";
    case spv::Op::OpGroupNonUniformUMin: return "OpGroupNonUniformUMin";
    case spv::Op::OpGroupNonUniformFMin: return "OpGroupNonUniformFMin";
    case spv::Op::OpGroupNonUniformSMax: return "OpGroupNonUniformSMax";
    case spv::Op::OpGroupNonUniformUMax: return "OpGroupNonUniformUMax";
    case spv::Op::OpGroupNonUniformFMax: return "OpGroupNonUniformFMax";
    case spv::Op::OpGroupNonUniformBitwiseAnd: return "OpGroupNonUniformBitwiseAnd";
    case spv::Op::OpGroupNonUniformBitwiseOr: return "OpGroupNonUniformBitwiseOr";
    case spv::Op::OpGroupNonUniformBitwiseXor: return "OpGroupNonUniformBitwiseXor";
    case spv::Op::OpGroupNonUniformRotateKHR: return "OpGroupNonUniformRotateKHR";
    case spv::Op::OpTypeCooperativeMatrixNV: return "OpTypeCooperativeMatrixNV";
    case spv::Op::OpTypeCooperativeMatrixKHR: return "OpTypeCooperativeMatrixKHR";
    case spv::Op::OpCooperativeMatrixLoadNV: return "OpCooperativeMatrixLoadNV";
    case spv::Op::OpCooperativeMatrixLoadKHR: return "OpCooperativeMatrixLoadKHR";
    case spv::Op::OpCooperativeMatrixStoreNV: return "OpCooperativeMatrixStoreNV";
    case spv::Op::OpCooperativeMatrixStoreKHR: return "OpCooperativeMatrixStoreKHR";
    case spv::Op::OpCooperativeMatrixMulAddNV: return "OpCooperativeMatrixMulAddNV";
    case spv::Op::OpCooperativeMatrixMulAddKHR: return "OpCooperativeMatrixMulAddKHR";
    case spv::Op::OpCooperativeMatrixLengthNV: return "OpCooperativeMatrixLengthNV";
    case spv::Op::OpCooperativeMatrixLengthKHR: return "OpCooperativeMatrixLengthKHR";
    case spv::Op::OpBeginInvocationInterlockEXT: return "OpBeginInvocationInterlockEXT";
    case spv::Op::OpEndInvocationInterlockEXT: return "OpEndInvocationInterlockEXT";
    case spv::Op::OpTypeHitObjectEXT: return "OpTypeHitObjectEXT";
    case spv::Op::OpTraceRayKHR: return "OpTraceRayKHR";
    case spv::Op::OpExecuteCallableKHR: return "OpExecuteCallableKHR";
    default:
        return "(unknown_op)";
    }
}

} // namespace

Instruction::Instruction(const uint32_t word_count)
    : word_count_(word_count), opcode_(0), result_id_(0), type_id_(0)
{
    // Pre-allocate the cached words vector
    cached_words_.resize(word_count, 0);
    // Pre-populate operands_ from initial (zeroed) cache
    operands_.resize(word_count);
    set_result_id(0);  // mark cache dirty so build_words_ syncs operands_
}

spv::Op Instruction::opcode() const noexcept
{
    return static_cast<spv::Op>(build_words_()[0] & 0xFFFF);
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
    build_words_();
    return cached_words_;
}

std::vector<uint32_t>& Instruction::words()
{
    build_words_();
    words_cached_ = false;
    return cached_words_;
}

std::span<uint32_t> Instruction::mutable_words() noexcept
{
    build_words_();
    words_cached_ = false;
    return cached_words_;
}

uint32_t& Instruction::opcode()
{
    // Keep opcode_ in sync with the first word
    opcode_ = build_words_()[0] & 0xFFFF;
    return opcode_;
}

std::span<const Instruction::Operand> Instruction::operands() const noexcept
{
    return operands_;
}

void Instruction::set_operands(const std::vector<Operand>& ops)
{
    operands_ = ops;
    words_cached_ = false;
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
    return operands_[index].value;
}

void Instruction::set_result_id(const uint32_t id) noexcept
{
    result_id_ = id;
    // Update the operand value at the result_id operand index
    for (size_t i = 0; i < operands_.size(); ++i) {
        if (operands_[i].type ==
                static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            operands_[i].value = id;
            break;
        }
    }
    words_cached_ = false;
}

void Instruction::set_type_id(uint32_t id) noexcept
{
    type_id_ = id;
    // Update the operand value at the TYPE_ID operand index
    for (size_t i = 0; i < operands_.size(); ++i) {
        if (operands_[i].type ==
                static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            operands_[i].value = id;
            break;
        }
    }
    words_cached_ = false;
}

void Instruction::refresh_id_fields() noexcept
{
    uint32_t new_id = 0;
    uint32_t new_type_id = 0;
    for (const auto& op : operands_) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            new_id = op.value;
        }
        else if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            new_type_id = op.value;
        }
    }
    result_id_ = new_id;
    type_id_ = new_type_id;
}

void Instruction::resize(const uint16_t new_word_count)
{
    word_count_ = new_word_count;
    // Ensure the cached word vector is sized correctly
    if (cached_words_.size() > static_cast<size_t>(new_word_count)) {
        cached_words_.resize(new_word_count);
    }
    words_cached_ = false;
}

std::vector<uint32_t>& Instruction::build_words_() noexcept
{
#ifdef SPIRV_REWRITER_DEBUG
    debug_print("[BUILD_WORDS] entering, word_count_=%u operands_.size()=%zu words_cached_=%d\n",
                word_count_, operands_.size(), words_cached_);
    for (size_t i = 0; i < operands_.size(); ++i) {
        if (operands_[i].offset < cached_words_.size())
            debug_print("[BUILD_WORDS]   op[%zu] offset=%u type=%u value=%u cache[%u]=%u\n",
                        i, operands_[i].offset, operands_[i].type,
                        operands_[i].value, operands_[i].offset,
                        operands_[i].offset < cached_words_.size() ? cached_words_[operands_[i].offset] : 0);
    }
#endif
    // If operands_ is empty, use the pre-allocated cache as-is
    if (operands_.empty()) return cached_words_;

    // If cache is dirty, sync operands_ from the authoritative cache
    // (captures direct word-level modifications from mutable_words/replace).
    // Skip offset 0 since it encodes word_count + opcode (not a true operand).
    if (!words_cached_) {
        for (size_t i = 0; i < operands_.size(); ++i) {
            if (operands_[i].offset == 0) continue;
            if (operands_[i].offset < cached_words_.size()) {
                operands_[i].value = cached_words_[operands_[i].offset];
            }
        }
    }

    // Rebuild the cache from the authoritative operands_.
    // Ensure the cache is sized to word_count_.
    if (cached_words_.size() < static_cast<size_t>(word_count_)) {
        cached_words_.resize(word_count_, 0);
    }
    // Overwrite only operand slots (preserves words[0] = word count + opcode
    // when no operand exists at offset 0).
    for (const auto& op : operands_) {
        if (op.offset == 0) continue;
        if (op.offset < cached_words_.size()) {
            cached_words_[op.offset] = op.value;
        }
    }
    words_cached_ = true;
    return cached_words_;
}

const std::vector<uint32_t>& Instruction::build_words_() const noexcept
{
    // If operands_ is empty, use the pre-allocated cache as-is
    if (operands_.empty()) return cached_words_;

    if (words_cached_) return cached_words_;

    Instruction* self = const_cast<Instruction*>(this);

    // If cache is dirty, sync operands_ from the authoritative cache
    // (captures direct word-level modifications from mutable_words/replace).
    // Skip offset 0 since it encodes word_count + opcode (not a true operand).
    if (!self->words_cached_) {
        for (size_t i = 0; i < self->operands_.size(); ++i) {
            if (self->operands_[i].offset == 0) continue;
            if (self->operands_[i].offset < self->cached_words_.size()) {
                self->operands_[i].value = self->cached_words_[self->operands_[i].offset];
            }
        }
    }

    // Rebuild the cache from the authoritative operands_.
    // Ensure the cache is sized to word_count_.
    if (self->cached_words_.size() < static_cast<size_t>(self->word_count_)) {
        self->cached_words_.resize(self->word_count_, 0);
    }
    // Overwrite only operand slots (preserves words[0] = word count + opcode
    // when no operand exists at offset 0).
    for (const auto& op : self->operands_) {
        if (op.offset == 0) continue;
        if (op.offset < self->cached_words_.size()) {
            self->cached_words_[op.offset] = op.value;
        }
    }
    self->words_cached_ = true;
    return self->cached_words_;
}

void Instruction::set_operand_value(size_t operand_index,
                                    uint32_t value) noexcept
{
    if (operand_index >= operands_.size()) return;
    operands_[operand_index].value = value;
    words_cached_ = false;
}

// ── Module ─────────────────────────────────────────────────────────────

// Scan an instruction's operand words for @p id. Returns true if found.
// Uses cached operands_.value instead of raw word access.
static bool find_id_in_operands(const Instruction& inst, uint32_t id) noexcept
{
    for (const auto& op : inst.operands()) {
        if (op.value == id) {
            return true;
        }
    }
    return false;
}

// Return the value stored at this instruction's RESULT_ID operand,
// or 0 if the operand is missing. Uses cached operands_.value.
static uint32_t get_result_id_from_operands(const Instruction& inst) noexcept
{
    for (const auto& op : inst.operands()) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            return op.value;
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

        // Copy words into the pre-allocated cache
        std::memcpy(inst->cached_words_.data(), parsed->words,
                    num_words * sizeof(uint32_t));

        // Collect operands
        inst->opcode_ = parsed->opcode;
        inst->result_id_ = parsed->result_id;
        inst->type_id_ = parsed->type_id;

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
                    // Skip if the found type_id is the result_id itself
                    // (e.g. OpConstantComposite: type at [1], result_id at [2])
                    if (raw_val != inst->result_id_ && raw_val != inst->type_id_) {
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
            module->id_to_type_[parsed->result_id] =
                is_type ? parsed->result_id : inst->type_id_;
        }

        debug_print("PARSER[%zu]: opcode=%u result_id=%u type_id=%u "
                    "raw_type=%u num_words=%u num_ops=%u\n",
                    module->instructions_.size(), parsed->opcode,
                    parsed->result_id, inst->type_id_, parsed->type_id,
                    num_words, parsed->num_operands);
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
            // Cache the decoded value from the raw words
            if (op.offset < num_words) {
                operand.value = parsed->words[op.offset];
            } else {
                operand.value = 0;
            }
            inst->operands_[op.offset] = operand;
        }

        module->instructions_.push_back(std::move(inst));
        return SPV_SUCCESS;
    };

    // Parse using spvBinaryParse (no internal id_to_type_id duplicate check).
    const size_t num_words = data.size() / sizeof(uint32_t);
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
    // Check that the opcode is NOT OpVariable, OpFunction, OpLabel,
    // OpConstant, OpConstantComposite, OpConstantTrue, OpConstantFalse,
    // OpConstantSampler, OpConstantNull, or OpFunctionCall
    // to distinguish from type-like opcodes (e.g. OpTypeReserveId = 36
    // shares its opcode value with OpVariable = 59 in the old enum).
    const uint32_t opcode = it->get()->opcode();
    debug_print("REPLACE: replaced opcode=%u, old_type_id=%u\n", opcode, old_type_id);
    bool old_is_type = true;
    switch (opcode) {
    case static_cast<uint32_t>(spv::Op::OpVariable):
    case static_cast<uint32_t>(spv::Op::OpFunction):
    case static_cast<uint32_t>(spv::Op::OpLabel):
    case static_cast<uint32_t>(spv::Op::OpConstant):
    case static_cast<uint32_t>(spv::Op::OpConstantComposite):
    case static_cast<uint32_t>(spv::Op::OpConstantTrue):
    case static_cast<uint32_t>(spv::Op::OpConstantFalse):
    case static_cast<uint32_t>(spv::Op::OpConstantSampler):
    case static_cast<uint32_t>(spv::Op::OpConstantNull):
    case static_cast<uint32_t>(spv::Op::OpFunctionCall):
    case static_cast<uint32_t>(spv::Op::OpStore):
    case static_cast<uint32_t>(spv::Op::OpLoad):
        old_is_type = false;
        break;
    default:
        old_is_type = true;
        break;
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
    if (new_id >= bound_) {
        bound_ = new_id + 1;
    }

    // Remap all references from old_id to new_id across all instructions
    // except the new one (at it). The new instruction already has result_id
    // = new_id, so we don't want to remap it.
    if (old_id != 0 && old_id != new_id) {
        uint32_t current_bound = bound_;
        Instruction* skip = it->get();
        debug_print("REPLACE: remap loop, old_id=%u new_id=%u old_is_type=%d old_type_id=%u\n",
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

    // If we replaced an OpTypePointer, update:
    //  1) Every OpVariable whose type_id matches the new pointer → set its
    //     storage_class (word[3]) to match the new pointer's storage class.
    //  2) Every OpAccessChain / OpPtrAccessChain / OpImageTexelPointer whose
    //     type_id (ResultType) matches the old pointer → remap to new pointer.
    if (old_is_type && replaced_opcode_raw == static_cast<uint32_t>(spv::Op::OpTypePointer)) {
        const uint32_t new_storage = it->get()->words()[2]; // storage class at [2]
        const uint32_t old_ptr_id = old_id; // result_id of the replaced instruction
        std::fprintf(stderr, "REPLACE_PTR: new_storage=%u old_ptr_id=%u new_id=%u\n", new_storage, old_ptr_id, new_id);

        // 1) Update OpVariable storage_class
        for (auto& var : instructions_) {
            if (var->opcode() == static_cast<uint32_t>(spv::Op::OpVariable) &&
                var->type_id() == new_id) {
                std::span<uint32_t> vw = var->mutable_words();
                // OpVariable layout: [wc|opcode, ResultType, ResultId, StorageClass]
                if (vw.size() > 3 && vw[3] != new_storage) {
                    std::fprintf(stderr, "REPLACE_PTR: var result_id=%u old_storage=%u -> %u\n",
                                 var->result_id(), vw[3], new_storage);
                    vw[3] = new_storage;
                }
            }
        }

        // 2) Update AccessChain ResultTypes that reference the old pointer
        const uint32_t access_ops[] = {
            static_cast<uint32_t>(spv::Op::OpAccessChain),
            static_cast<uint32_t>(spv::Op::OpInBoundsAccessChain),
            static_cast<uint32_t>(spv::Op::OpPtrAccessChain),
            static_cast<uint32_t>(spv::Op::OpInBoundsPtrAccessChain),
            static_cast<uint32_t>(spv::Op::OpImageTexelPointer),
        };
        for (auto& ai : instructions_) {
            bool is_access = false;
            for (uint32_t op : access_ops) {
                if (ai->opcode() == op) { is_access = true; break; }
            }
            if (!is_access) continue;
            // These opcodes have ResultType at type_id (word[1])
            if (ai->type_id() == old_ptr_id) {
                std::fprintf(stderr, "REPLACE_PTR: remap accesschain result_id=%u type_id %u -> %u\n",
                             ai->result_id(), old_ptr_id, new_id);
                ai->set_type_id(new_id);
            }
        }

        // 3) Determine the effective storage class from all OpVariables
        //    whose type_id was set to new_id (this is the storage class
        //    the variable was remapped to), then update ALL OpTypePointer
        //    instructions that are used as ResultType by any AccessChain
        //    to match that storage class.
        uint32_t effective_storage = new_storage;
        for (auto& var : instructions_) {
            if (var->opcode() == static_cast<uint32_t>(spv::Op::OpVariable) &&
                var->type_id() == new_id) {
                std::span<uint32_t> vw = var->mutable_words();
                if (vw.size() > 3) effective_storage = vw[3];
            }
        }
        for (auto& ti : instructions_) {
            if (ti->opcode() == static_cast<uint32_t>(spv::Op::OpTypePointer) &&
                ti->result_id() != new_id) {
                // Check if this pointer is used as ResultType by any AccessChain
                const uint32_t ptr_id = ti->result_id();
                const uint32_t ptr_storage = ti->words()[2];
                if (ptr_storage != effective_storage) {
                    for (auto& ai : instructions_) {
                        uint32_t aopc = ai->opcode();
                        if (aopc == static_cast<uint32_t>(spv::Op::OpAccessChain) ||
                            aopc == static_cast<uint32_t>(spv::Op::OpInBoundsAccessChain) ||
                            aopc == static_cast<uint32_t>(spv::Op::OpPtrAccessChain) ||
                            aopc == static_cast<uint32_t>(spv::Op::OpInBoundsPtrAccessChain) ||
                            aopc == static_cast<uint32_t>(spv::Op::OpImageTexelPointer)) {
                            if (ai->type_id() == ptr_id) {
                                std::fprintf(stderr, "REPLACE_PTR: update ptr result_id=%u storage %u -> %u\n",
                                             ti->result_id(), ti->words()[2], effective_storage);
                                ti->mutable_words()[2] = effective_storage;
                                break;
                            }
                        }
                    }
                }
            }
        }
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
    // replace the specific operand at `selector(*inst).first` in each
    // matching instruction.  Unlike a full `remap_id_references`, we
    // only touch the targeted operand index so that other operands
    // (e.g. an ExtInst's ExtSet Id at a different index) stay intact.
    //
    // Two passes:
    //   1) Collect (old_val, new_val, operand_index) tuples from all
    //      matching instructions and apply them.
    //   2) Propagate the same old→new mapping to the same operand index
    //      in every *other* instruction (handles cross-instruction refs).
    struct Mapping {
        size_t operand_index;
        uint32_t old_val;
        uint32_t new_val;
    };
    std::vector<Mapping> mappings;
    size_t count = 0;

    // Pass 1: collect mappings and apply to matching instructions
    for (std::unique_ptr<Instruction>& inst : instructions_) {
        if (predicate(*inst)) {
            std::pair<size_t, uint32_t> sel = selector(*inst);
            uint32_t old_val = inst->operands()[sel.first].value;
            uint32_t new_val = sel.second;
            if (old_val != new_val) {
                mappings.push_back({sel.first, old_val, new_val});
                replace_operand(*inst, sel.first, new_val);
            }
            ++count;
        }
    }

    // Pass 2: propagate each mapping to the same operand index in all
    // other instructions (catches cross-instruction references).
    for (const auto& map : mappings) {
        for (auto& other : instructions_) {
            if (other->operands().size() > map.operand_index) {
                uint32_t cur_val = other->operands()[map.operand_index].value;
                if (cur_val == map.old_val) {
                    other->set_operand_value(map.operand_index, map.new_val);
                }
            }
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

    // Sync operand values from the rebuilt word cache.
    // After mutable_words() invalidated the cache, rebuild it from operands_,
    // then sync back any operands that are stale (cache differs from operand).
    const auto &w = inst.words();
    for (size_t i = 0; i < inst.operands_.size(); ++i) {
        const auto &op = inst.operands_[i];
        if (op.offset < w.size() && op.value != w[op.offset]) {
            inst.operands_[i].value = w[op.offset];
        }
    }

    // Update bound and sync cached fields by scanning the operands list
    // for the authoritative RESULT_ID and TYPE_ID values. This is robust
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
            new_id = op.value;
        }
        else if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            new_type_id = op.value;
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

    // If we modified an OpTypePointer's storage class, update any other
    // OpTypePointer used as ResultType by an AccessChain to match.
    if (inst.opcode() == static_cast<uint32_t>(spv::Op::OpTypePointer)) {
        const uint32_t new_storage = inst.words()[2];
        std::fprintf(stderr, "MOD_PTR: new_storage=%u for ptr result_id=%u\n", new_storage, inst.result_id());
        for (auto& ti : instructions_) {
            if (ti->opcode() == static_cast<uint32_t>(spv::Op::OpTypePointer) &&
                ti->result_id() != inst.result_id()) {
                const uint32_t ptr_storage = ti->words()[2];
                std::fprintf(stderr, "MOD_PTR: checking ptr result_id=%u storage=%u\n",
                             ti->result_id(), ptr_storage);
                if (ptr_storage != new_storage) {
                    for (auto& ai : instructions_) {
                        uint32_t aopc = ai->opcode();
                        if (aopc == static_cast<uint32_t>(spv::Op::OpAccessChain) ||
                            aopc == static_cast<uint32_t>(spv::Op::OpInBoundsAccessChain) ||
                            aopc == static_cast<uint32_t>(spv::Op::OpPtrAccessChain) ||
                            aopc == static_cast<uint32_t>(spv::Op::OpInBoundsPtrAccessChain) ||
                            aopc == static_cast<uint32_t>(spv::Op::OpImageTexelPointer)) {
                            if (ai->type_id() == ti->result_id()) {
                                std::fprintf(stderr, "MOD_PTR: updating ptr result_id=%u storage %u -> %u\n",
                                             ti->result_id(), ptr_storage, new_storage);
                                ti->mutable_words()[2] = new_storage;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}




void Module::replace_operand(Instruction& inst, const size_t operand_index,
                             const uint32_t value) noexcept
{
    const std::span<const Instruction::Operand>& ops = inst.operands();
    if (operand_index >= ops.size()) return;

    // Get offset of the Nth real operand (skip implicit word_count entry at
    // offset 0).  operand_index is 0-based among real operands only.
    size_t real_idx = 0;
    uint32_t offset = 0;
    for (const auto& op : ops) {
        if (op.offset == 0) continue;
        if (real_idx == operand_index) {
            offset = op.offset;
            break;
        }
        ++real_idx;
    }
    if (offset == 0) return;  // operand_index out of range

    inst.mutable_words()[offset] = value;

    // Update the operand with the matching offset (same skipping logic).
    real_idx = 0;
    for (auto &op : inst.operands_) {
        if (op.offset == 0) continue;
        if (real_idx == operand_index) {
            op.value = value;
            break;
        }
        ++real_idx;
    }
    const auto &w = inst.words();
    for (size_t i = 0; i < inst.operands_.size(); ++i) {
        const auto &op = inst.operands_[i];
        if (op.offset < w.size() && op.value != w[op.offset]) {
            inst.operands_[i].value = w[op.offset];
        }
    }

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
        const auto& words = inst->words();
        if (words.size() < 5) continue; // OpFunction needs wc=5 minimum

        FunctionInfo fn;
        fn.id = inst->result_id();
        fn.return_type_id = words[1];
        fn.type_id = words[4];
        fn.function_control = words[3];
        fn.begin_instr = i;

        // Find matching OpFunctionEnd
        size_t end_idx = size_t(-1);
        for (size_t j = i + 1; j < instructions_.size(); ++j) {
            if (instructions_[j]->opcode() == spv::Op::OpFunctionEnd) {
                end_idx = j;
                break;
            }
        }
        if (end_idx == size_t(-1)) continue;
        fn.end_instr = end_idx;

        // Collect parameter IDs by scanning for OpFunctionParameter
        for (size_t k = i + 1; k < end_idx; ++k) {
            if (instructions_[k]->opcode() == spv::Op::OpFunctionParameter) {
                const auto& param_words = instructions_[k]->words();
                if (param_words.size() >= 3) {
                    fn.parameter_ids.push_back(param_words[2]);
                }
            }
        }

        result.push_back(std::move(fn));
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

static bool is_block_terminator(spv::Op op) noexcept
{
    switch (op) {
        case spv::Op::OpBranch:
        case spv::Op::OpBranchConditional:
        case spv::Op::OpReturn:
        case spv::Op::OpReturnValue:
        case spv::Op::OpSwitch:
        case spv::Op::OpKill:
        case spv::Op::OpUnreachable:
            return true;
        default:
            return false;
    }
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
    if (inst.opcode() != spv::Op::OpDecorate) return false;
    if (inst.words().size() < 3) return false;
    if (inst.words()[1] != target_id) return false;
    return inst.words()[2] == static_cast<uint32_t>(decor);
}

// Check whether an instruction matches the given capability.
static bool is_matching_capability(const Instruction& inst,
                                   spv::Capability capability) noexcept
{
    return inst.opcode() == spv::Op::OpCapability &&
           inst.words().size() >= 2 &&
           inst.words()[1] == static_cast<uint32_t>(capability);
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
            erase(it);
            return true;
        }
        // Robust fallback: check raw RESULT_ID operand value.
        if (get_result_id_from_operands(*(*it)) == id) {
            debug_print("[LOWER_MAT] erase_by_id(%u) -> erased (raw) result_id=%u opcode=%u\n",
                        id, get_result_id_from_operands(*(*it)), (*it)->opcode());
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
    std::memcpy(inst->cached_words_.data(), words.data(), word_count * sizeof(uint32_t));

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
                // Cache the decoded value from the raw words
                if (parsed.operands[i].offset < word_count) {
                    operand.value = words[parsed.operands[i].offset];
                } else {
                    operand.value = 0;
                }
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

    // Update all operand words
    for (Instruction::Operand& op : inst.operands_) {
        if (op.offset < w.size() && w[op.offset] == old_id) {
            w[op.offset] = new_id;
            op.value = new_id;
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
            const uint32_t offset = static_cast<uint32_t>(inst->word_count());
            inst->operands_.push_back(Instruction::Operand{nullptr, 0, offset, val});
        }
        inst->word_count_ += static_cast<uint32_t>(operands.size());
        // Update cached word count in the first word
        inst->build_words_();
        inst->mutable_words()[0] =
            (static_cast<uint32_t>(inst->word_count()) << 16) |
            (inst->opcode() & 0xFFFF);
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

    // Insert before the first OpEntryPoint, OpMemoryModel, OpExecutionMode,
    // OpExtInstImport, OpSource, OpString, OpDecorateId, or OpModuleProcessed.
    // This satisfies SPIR-V structural rules: capabilities must appear before
    // execution models, entry points, memory models, and most other instructions.
    std::vector<std::unique_ptr<Instruction>>::iterator insert_pos = instructions_.begin();
    for (auto it = instructions_.begin(); it != instructions_.end(); ++it) {
        uint32_t opc = (*it)->opcode();
        if (opc == spv::Op::OpEntryPoint ||
            opc == spv::Op::OpMemoryModel ||
            opc == spv::Op::OpExecutionMode ||
            opc == spv::Op::OpExtInstImport ||
            opc == spv::Op::OpSource ||
            opc == spv::Op::OpString ||
            opc == spv::Op::OpDecorateId ||
            opc == spv::Op::OpModuleProcessed) {
            insert_pos = it;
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

    const auto& old_words = old_vec->words();
    if (old_words.size() < 3) return 0;

    // 2. Extract component_type ID from the vector.
    //    SPIRV-Tools parsed vectors (5 words):
    //      [wc+Op, result_type, result_id, component_type, component_count]
    //    make_type_vector compact vectors (4 words):
    //      [wc+Op, result_id, component_type, component_count]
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
    if (component_type_id == 0) return 0;

    // 3. Determine the replacement component type.
    //    When scalarizing (new_component_count == 1) and the component is
    //    itself a vector, recursively find the underlying scalar.
    uint32_t new_component_id = component_type_id;

    if (new_component_count == 1) {
        auto comp_inst = find_by_id(component_type_id);
        if (comp_inst && comp_inst->opcode() == static_cast<uint32_t>(spv::Op::OpTypeVector)) {
            // Old component is a vector (e.g. vec4<vec2> → vec4<float>).
            // Recursively scalarize: find the underlying scalar.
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
    }

    // 4. If the component type changed (e.g. scalarizing vec4<vec2> to vec4<float>),
    //    remap struct members that referenced the old component type.
    //    For widening/narrowing (same component type) this is a no-op.
    if (new_component_id != component_type_id) {
        for (auto& inst : instructions_) {
            if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpTypeStruct)) {
                const auto& w = inst->words();
                for (size_t i = 2; i < w.size(); ++i) {
                    if (w[i] == component_type_id) {
                        std::vector<uint32_t> new_w = w;
                        new_w[i] = new_component_id;
                        inst = create_instruction(new_w);
                        break;
                    }
                }
            }
        }
    }

    // 5. Update instructions that use the old vector type as their result_type.
    //    When widening (e.g. vec2→vec4), duplicate operand values.
    //    When narrowing (e.g. vec4→vec2), truncate to the first N operands.
    //    Covers both OpConstantComposite (constants) and OpCompositeConstruct
    //    (runtime composite construction) since both have [wc+Op, result_type,
    //    result_id, operand0, operand1, ...] layout.
    for (auto& inst : instructions_) {
        // Skip the vector type instruction itself.
        if (inst.get() == old_vec.get()) continue;

        const auto& cw = inst->words();
        if (cw.size() < 4) continue;

        // Check if the instruction has the vector type as its result_type (words[1]).
        uint32_t type_id = cw[1];
        if (type_id != old_vector_type_id) continue;

        // Number of existing operands (after result_type at [1] and result_id at [2]).
        uint32_t old_count = static_cast<uint32_t>(cw.size()) - 3;
        if (old_count == 0) continue;

        // Rebuild: opcode word (updated wc), result_type, result_id,
        // then constituents.
        uint32_t new_wc = 3 + new_component_count;  // opcode + type + result + constituents
        std::vector<uint32_t> new_cw;
        new_cw.push_back((new_wc << 16) | static_cast<uint32_t>(cw[0] & 0xFFFF));
        new_cw.push_back(type_id);         // result_type
        new_cw.push_back(cw[2]);           // result_id (unchanged)

        if (new_component_count > old_count) {
            // Widening: repeat existing values to fill.
            for (uint32_t i = 0; i < new_component_count; ++i) {
                new_cw.push_back(cw[3 + (i % old_count)]);
            }
        }
        else {
            // Narrowing: keep only the first N.
            for (uint32_t i = 0; i < new_component_count; ++i) {
                new_cw.push_back(cw[3 + i]);
            }
        }

        auto new_inst = create_instruction(new_cw);
        if (new_inst) {
            // For instructions where create_instruction may set type_id_
            // from the wrong operand, fix it: words[1] is always the
            // result type for these opcodes.
            if (new_inst->opcode() == static_cast<uint32_t>(spv::Op::OpConstantComposite) ||
                new_inst->opcode() == static_cast<uint32_t>(spv::Op::OpCompositeConstruct)) {
                new_inst->type_id_ = new_inst->words()[1];
            }
            auto it = std::find_if(instructions_.begin(), instructions_.end(),
                [&inst](const std::unique_ptr<Instruction>& instr) {
                    return instr.get() == inst.get();
                });
            if (it != instructions_.end()) {
                *it = std::move(new_inst);
            }
        }
    }

    // 6. In-place: change the vector's component_count.
    //    For SPIRV-Tools parsed (5 words): component_count at words[4].
    //    For make_type_vector compact (4 words): component_count at words[3].
    auto w = old_vec->mutable_words();
    if (w.size() >= 5) {
        w[4] = static_cast<uint32_t>(new_component_count);
    }
    else if (w.size() >= 4) {
        w[3] = static_cast<uint32_t>(new_component_count);
    }
    else {
        return 0;
    }

    return old_vector_type_id;
}

std::vector<uint8_t> Module::serialize() const
{
    // Compute total instruction word count in a single pass.
    size_t total_instruction_words = 0;
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        total_instruction_words += inst->words().size();
    }

    // Build final binary: 5-word header + instruction words.
    const size_t total_size =
        (total_instruction_words + Module::HeaderSize) * sizeof(uint32_t);
    std::vector<uint8_t> binary(total_size);

    // Write header (big-endian SPIR-V magic + metadata).
    // Use the stored bound from the original parsed header rather than
    // total_instruction_words, so that a serialize -> reload -> serialize
    // round-trip produces identical output.
    const uint32_t header[Module::HeaderSize] = {
        MagicNumber,
        version_,
        generator_,
        bound_,
        0 // schema
    };
    std::memcpy(binary.data(), header, sizeof(header));

    // Bulk-copy instruction words into the binary in one pass.
    debug_print("[SERIALIZE] total_inst_words=%zu total_size=%zu\n",
                total_instruction_words, total_size);
    uint8_t* out = binary.data() + Module::HeaderSize * sizeof(uint32_t);
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        const size_t n = inst->words().size();
        if (n > 0) {
            uint32_t word0 = inst->mutable_words()[0];
            word0 = (static_cast<uint32_t>(n) << 16) | (word0 & 0xFFFF);
            inst->mutable_words()[0] = word0;
        }

        // Ensure constant-like instructions use SPIRV-Tools canonical order:
        // type_id at words[1], result_id at offset 2.
        // make_instruction sets words[1]=result_id, but SPIRV-Tools expects
        // words[1]=type_id for instructions where argnum(type)<argnum(result).
        bool swapped = false;
        bool needs_swap = false;
        if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpConstant) ||
            inst->opcode() == static_cast<uint32_t>(spv::Op::OpConstantSampler) ||
            inst->opcode() == static_cast<uint32_t>(spv::Op::OpConstantNull) ||
            inst->opcode() == static_cast<uint32_t>(spv::Op::OpConstantTrue) ||
            inst->opcode() == static_cast<uint32_t>(spv::Op::OpConstantFalse) ||
            inst->opcode() == static_cast<uint32_t>(spv::Op::OpConstantComposite)) {
            // For constant-like instructions: check if words[1] matches the
            // stored type_id. If words[1] != type_id, it's result_id -> needs
            // swap.
            if (2 < inst->words().size() && inst->words()[1] != inst->type_id()) {
                needs_swap = true;
            }
        } else {
            // For other instructions, check operands for TypeId at offset 1.
            for (const auto& op : inst->operands()) {
                if (op.type == static_cast<uint32_t>(
                        spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID) &&
                    op.offset == 1) {
                    if (2 < inst->words().size() && inst->words()[1] != inst->type_id()) {
                        needs_swap = true;
                    }
                    break;
                }
            }
        }
        if (needs_swap) {
            uint32_t tmp = inst->words()[1];
            inst->mutable_words()[1] = inst->words()[2];
            inst->mutable_words()[2] = tmp;
            swapped = true;
        }

        std::memcpy(out, inst->words().data(), inst->words().size() * sizeof(uint32_t));
        out += inst->words().size() * sizeof(uint32_t);

        // Restore canonical order
        if (swapped) {
            uint32_t tmp = inst->words()[1];
            inst->mutable_words()[1] = inst->words()[2];
            inst->mutable_words()[2] = tmp;
        }
    }

    return binary;
}

bool Module::save(const std::string_view path) const
{
    const std::vector<uint8_t> binary = serialize();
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
        const std::vector<uint8_t> binary = serialize();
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
    const std::vector<uint8_t> original = serialize();

    // Reload it with integrity checking.
    std::unique_ptr<Module> reloaded;
    try {
        reloaded = load_with_verify(std::span(original));
    }
    catch (const std::exception& e) {
        return std::string("reload failed: ") + e.what();
    }

    // Re-serialize and compare.
    const std::vector<uint8_t> re_serialized = reloaded->serialize();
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
    // Scan up to the maximum of the declared bound and the instruction count,
    // to catch any IDs that exist beyond the header's bound
    // (which can happen with sparse ID assignments or large gaps).
    const uint32_t scan_limit = std::max(
        module.bound_,
        static_cast<uint32_t>(module.instructions_.size()) + 1);
    debug_print("FIND_NEXT: scan_limit=%u bound_=%u instructions.size()=%u\\n",
                scan_limit, module.bound_, module.instructions_.size());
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
            module.bound_ = id + 1;
            debug_print("FIND_NEXT: found unused id=%u\n", id);
            return id;
        }
    }

    // No unused ID found — extend bound_ and return scan_limit + 1
    // (scan_limit itself might still be used if an instruction at that
    // position has that ID)
    uint32_t id = scan_limit + 1;
    module.bound_ = id + 1;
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
    module.insert(module.end(), std::move(type_fn));

    // 2. OpFunction (allocate wrapper_id)
    uint32_t wrapper_id = find_next_id(module);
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
    module.insert(module.end(), std::move(ret_val));

    std::unique_ptr<Instruction> ret = make_return(module);
    if (!ret) {
        return 0;
    }
    module.insert(module.end(), std::move(ret));

    std::unique_ptr<Instruction> func_end =
        make_function_end(module);
    if (!func_end) {
        return 0;
    }
    module.insert(module.end(), std::move(func_end));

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
        // Preserve the original instruction's result ID.
        call->set_result_id(match->result_id());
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

        module.replace(it, std::move(call),
                       match->result_id(), match->result_id());
    }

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

    switch (opcode) {
    case spv::Op::OpIAdd:
        if (arg_values.size() >= 2) return static_cast<uint64_t>(arg_values[0]) +
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case spv::Op::OpISub:
        if (arg_values.size() >= 2) return static_cast<uint64_t>(arg_values[0]) -
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case spv::Op::OpIMul:
        if (arg_values.size() >= 2) return static_cast<uint64_t>(arg_values[0]) *
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case spv::Op::OpSDiv:
    case spv::Op::OpUDiv:
        if (arg_values.size() >= 2 && arg_values[1] != 0) return static_cast<uint64_t>(arg_values[0]) /
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case spv::Op::OpSMod:
    case spv::Op::OpUMod:
        if (arg_values.size() >= 2 && arg_values[1] != 0) return static_cast<uint64_t>(arg_values[0]) %
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case spv::Op::OpBitwiseAnd:
        if (arg_values.size() >= 2) return static_cast<uint64_t>(arg_values[0]) &
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case spv::Op::OpBitwiseOr:
        if (arg_values.size() >= 2) return static_cast<uint64_t>(arg_values[0]) |
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case spv::Op::OpBitwiseXor:
        if (arg_values.size() >= 2) return static_cast<uint64_t>(arg_values[0]) ^
                         static_cast<uint64_t>(arg_values[1]);
        return 0;
    case spv::Op::OpShiftRightLogical:
        if (arg_values.size() >= 2) {
            uint64_t shift = arg_values[1] % 32;
            return static_cast<uint64_t>(arg_values[0]) >> shift;
        }
        return 0;
    case spv::Op::OpShiftLeftLogical:
        if (arg_values.size() >= 2) {
            uint64_t shift = arg_values[1] % 32;
            return static_cast<uint64_t>(arg_values[0]) << shift;
        }
        return 0;
    case spv::Op::OpShiftRightArithmetic:
        if (arg_values.size() >= 2) {
            uint64_t shift = arg_values[1] % 32;
            int32_t val = static_cast<int32_t>(arg_values[0]);
            return static_cast<uint32_t>(val >> shift);
        }
        return 0;
    case spv::Op::OpFAdd:
    case spv::Op::OpFSub:
    case spv::Op::OpFMul:
    case spv::Op::OpFDiv:
        if (arg_values.size() >= 2) {
            double a = static_cast<double>(arg_values[0]);
            double b = static_cast<double>(arg_values[1]);
            double result = 0;
            switch (opcode) {
            case spv::Op::OpFAdd: result = a + b; break;
            case spv::Op::OpFSub: result = a - b; break;
            case spv::Op::OpFMul: result = a * b; break;
            case spv::Op::OpFDiv:
                result = (b != 0.0) ? a / b : 0.0;
                break;
            default: result = 0.0; break;
            }
            return static_cast<uint32_t>(result);
        }
        return 0;
    case spv::Op::OpNot:
        if (arg_values.size() >= 1) return ~static_cast<uint64_t>(arg_values[0]);
        return 0;
    case spv::Op::OpLogicalNot:
        if (arg_values.size() >= 1) return arg_values[0] == 0 ? 1 : 0;
        return 0;
    case spv::Op::OpLogicalAnd:
        if (arg_values.size() >= 2) return (arg_values[0] != 0 && arg_values[1] != 0) ? 1 : 0;
        return 0;
    case spv::Op::OpLogicalOr:
        if (arg_values.size() >= 2) return (arg_values[0] != 0 || arg_values[1] != 0) ? 1 : 0;
        return 0;
    case spv::Op::OpLogicalEqual:
    case spv::Op::OpLogicalNotEqual:
        if (arg_values.size() >= 2) {
            return (opcode == spv::Op::OpLogicalEqual) ?
                (arg_values[0] == arg_values[1] ? 1 : 0) :
                (arg_values[0] != arg_values[1] ? 1 : 0);
        }
        return 0;
    case spv::Op::OpIEqual:
    case spv::Op::OpINotEqual:
        if (arg_values.size() >= 2) {
            return (opcode == spv::Op::OpIEqual) ?
                (arg_values[0] == arg_values[1] ? 1 : 0) :
                (arg_values[0] != arg_values[1] ? 1 : 0);
        }
        return 0;
    case spv::Op::OpSLessThan:
    case spv::Op::OpULessThan:
    case spv::Op::OpSLessThanEqual:
    case spv::Op::OpULessThanEqual:
    case spv::Op::OpSGreaterThan:
    case spv::Op::OpUGreaterThan:
    case spv::Op::OpSGreaterThanEqual:
    case spv::Op::OpUGreaterThanEqual: {
        if (arg_values.size() >= 2) {
            uint64_t a = arg_values[0], b = arg_values[1];
            switch (opcode) {
            case spv::Op::OpSLessThan:
            case spv::Op::OpULessThan:
                return (a < b) ? 1 : 0;
            case spv::Op::OpSLessThanEqual:
            case spv::Op::OpULessThanEqual:
                return (a <= b) ? 1 : 0;
            case spv::Op::OpSGreaterThan:
            case spv::Op::OpUGreaterThan:
                return (a > b) ? 1 : 0;
            case spv::Op::OpSGreaterThanEqual:
            case spv::Op::OpUGreaterThanEqual:
                return (a >= b) ? 1 : 0;
            default: return 0;
            }
        }
        return 0;
    }
    case spv::Op::OpSelect:
        if (arg_values.size() >= 3) {
            return arg_values[0] != 0 ? arg_values[1] : arg_values[2];
        }
        return 0;
    case spv::Op::OpConvertFToU:
    case spv::Op::OpConvertFToS:
        if (arg_values.size() >= 1) return static_cast<uint32_t>(static_cast<float>(arg_values[0]));
        return 0;
    case spv::Op::OpConvertUToF:
    case spv::Op::OpConvertSToF:
        if (arg_values.size() >= 1) return static_cast<uint32_t>(static_cast<uint32_t>(arg_values[0]));
        return 0;
    case spv::Op::OpSignBitSet:
        if (arg_values.size() >= 1) {
            int32_t val = static_cast<int32_t>(arg_values[0]);
            return (val < 0) ? 1 : 0;
        }
        return 0;
    case spv::Op::OpBitCount:
        if (arg_values.size() >= 1) {
            uint32_t v = arg_values[0];
            uint64_t result = 0;
            while (v) { result += v & 1; v >>= 1; }
            return result;
        }
        return 0;
    default:
        return 0; // opcode not supported for constant folding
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
        // All arg_ids are element IDs (collected from operand index 2+)
        // Verify all are in constant_map
        for (uint32_t aid : arg_ids) {
            auto cit = constant_map.find(aid);
            if (cit == constant_map.end() || cit->second.empty()) {
                return nullptr; // not all constant
            }
        }
        if (!arg_ids.empty()) {
            return make_constant_composite(module, arg_ids);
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
        vec_size = static_cast<int>(type_inst->words().size()) - 2;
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
    // ExtInst: opcode+count, type_id, result_id, set_id, selector, ...args
    const std::span<const uint32_t> w = inst.words();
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

    switch (selector) {
    case GLSLstd450Sin: return std::sin(arg);
    case GLSLstd450Cos: return std::cos(arg);
    case GLSLstd450Sqrt: return (arg >= 0.0) ? std::sqrt(arg) : 0.0;
    case GLSLstd450Floor: return std::floor(arg);
    case GLSLstd450Ceil: return std::ceil(arg);
    case GLSLstd450Round: return std::round(arg);
    case GLSLstd450Trunc: return std::trunc(arg);
    case GLSLstd450Fract: return arg - std::floor(arg);
    case GLSLstd450Radians: return arg * (3.14159265358979 / 180.0);
    case GLSLstd450Degrees: return arg * (180.0 / 3.14159265358979);
    case GLSLstd450Exp: return std::exp(arg);
    case GLSLstd450Exp2: return std::exp2(arg);
    case GLSLstd450Log: return (arg > 0.0) ? std::log(arg) : 0.0;
    case GLSLstd450Log2: return (arg > 0.0) ? std::log2(arg) : 0.0;
    case GLSLstd450Pow:
        return (arg >= 0.0) ? std::pow(arg, double_args.size() > 1 ? double_args[1] : arg) : 0.0;
    case GLSLstd450FSign:
        return (arg > 0.0) ? 1.0 : ((arg < 0.0) ? -1.0 : 0.0);
    case GLSLstd450FAbs: return std::abs(arg);
    case GLSLstd450FMin:
        return std::min(arg, double_args.size() > 1 ? double_args[1] : arg);
    case GLSLstd450FMax:
        return std::max(arg, double_args.size() > 1 ? double_args[1] : arg);
    case GLSLstd450Fma:
        if (double_args.size() >= 3) return double_args[0] * double_args[1] + double_args[2];
        return 0.0;
    case GLSLstd450FMix:
        if (double_args.size() >= 3)
            return double_args[0] * (1.0 - double_args[2]) + double_args[1] * double_args[2];
        return 0.0;
    case GLSLstd450UClamp:
        if (double_args.size() >= 3)
            return std::min(std::max(arg, double_args[1]), double_args[2]);
        return 0.0;
    case GLSLstd450Step:
        if (double_args.size() >= 2) return (arg >= double_args[1]) ? 1.0 : 0.0;
        return 0.0;
    case GLSLstd450SmoothStep:
        if (double_args.size() >= 3) {
            double t = (arg - double_args[0]) / (double_args[2] - double_args[0]);
            return std::min(std::max(t, 0.0), 1.0);
        }
        return 0.0;
    case GLSLstd450Modf:
        if (double_args.size() >= 2) {
            double b = double_args[1];
            return arg - std::floor(arg / b) * b;
        }
        return 0.0;
    default:
        return 0.0; // Unsupported selector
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
        vec_size = static_cast<int>(result_type->words().size()) - 2;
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

// ── Helpers ──────────────────────────────────────────────────────────────

static bool is_persistent_opcode(spv::Op opcode) noexcept
{
    switch (opcode) {
    // Types
    case spv::Op::OpTypeInt:
    case spv::Op::OpTypeFloat:
    case spv::Op::OpTypeVector:
    case spv::Op::OpTypeMatrix:
    case spv::Op::OpTypeArray:
    case spv::Op::OpTypeRuntimeArray:
    case spv::Op::OpTypeStruct:
    case spv::Op::OpTypePointer:
    case spv::Op::OpTypeFunction:
    case spv::Op::OpTypeImage:
    case spv::Op::OpTypeSampler:
    case spv::Op::OpTypeSampledImage:
        return true;
    // Constants
    case spv::Op::OpConstant:
    case spv::Op::OpConstantTrue:
    case spv::Op::OpConstantFalse:
    case spv::Op::OpConstantComposite:
    case spv::Op::OpConstantSampler:
    case spv::Op::OpConstantNull:
    case spv::Op::OpSpecConstant:
    case spv::Op::OpSpecConstantTrue:
    case spv::Op::OpSpecConstantFalse:
    case spv::Op::OpSpecConstantComposite:
    case spv::Op::OpSpecConstantOp:
        return true;
    // Decorations
    case spv::Op::OpDecorate:
    case spv::Op::OpDecorateId:
    case spv::Op::OpDecorationGroup:
    case spv::Op::OpGroupDecorate:
    case spv::Op::OpGroupMemberDecorate:
    case spv::Op::OpMemberDecorate:
    case spv::Op::OpDecorateStringGOOGLE:
        return true;
    // Module declarations
    case spv::Op::OpExtension:
    case spv::Op::OpExtInstImport:
    case spv::Op::OpMemoryModel:
    case spv::Op::OpEntryPoint:
    case spv::Op::OpExecutionMode:
        return true;
    // Debug / string
    case spv::Op::OpSource:
    case spv::Op::OpSourceExtension:
    case spv::Op::OpString:
    case spv::Op::OpName:
    case spv::Op::OpMemberName:
    case spv::Op::OpLine:
        return true;
    // Control / labels
    case spv::Op::OpSelectionMerge:
    case spv::Op::OpLoopMerge:
    case spv::Op::OpLabel:
    case spv::Op::OpCapability:
    case spv::Op::OpNop:
        return true;
    // Variables
    case spv::Op::OpVariable:
    case spv::Op::OpUndef:
        return true;
    default:
        return false;
    }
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

    // Also trace liveness from the OpEntryPoint's referenced IDs.
    // This ensures that variables referenced by the entry point interface
    // (e.g. StorageBuffer variables that have no function body access) are
    // considered live, so their decorations and OpVariable instructions
    // survive the pass and SPIRV-Reflect finds them as descriptor bindings.
    for (const auto& inst : instructions_) {
        if (inst->opcode() != static_cast<uint32_t>(spv::Op::OpEntryPoint)) {
            continue;
        }
        // OpEntryPoint: <opcode+wc> <exec_model> <function_id> <name> [refs...]
        for (size_t w = 3; w < inst->word_count(); ++w) {
            uint32_t rid = inst->words()[w];
            if (rid != 0) {
                live_ids.insert(rid);
            }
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
                if (opcode == spv::Op::OpReturnValue) {
                    const auto& ops = inst.operands();
                    if (!ops.empty() && ops[0].offset < inst.words().size()) {
                        uint32_t val = inst.words()[ops[0].offset];
                        if (val != 0 && live_ids.insert(val).second) {
                            changed = true;
                        }
                    }
                }
                // OpBranchConditional: condition is live.
                else if (opcode == spv::Op::OpBranchConditional) {
                    const auto& ops = inst.operands();
                    if (ops.size() >= 3 && ops[0].offset < inst.words().size()) {
                        uint32_t val = inst.words()[ops[0].offset];
                        if (val != 0 && live_ids.insert(val).second) {
                            changed = true;
                        }
                    }
                }
                // OpFunctionCall: function ID and arguments are live.
                else if (opcode == spv::Op::OpFunctionCall) {
                    const auto& ops = inst.operands();
                    if (ops.size() >= 3) {
                        uint32_t func_id = inst.words()[ops[2].offset];
                        if (func_id != 0) {
                            live_ids.insert(func_id);
                        }
                        for (size_t i = 3; i < ops.size(); ++i) {
                            const auto& op = ops[i];
                            if (op.offset < inst.words().size()) {
                                uint32_t val = inst.words()[op.offset];
                                if (val != 0 && live_ids.insert(val).second) {
                                    changed = true;
                                }
                            }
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

                // OpStore: the target pointer operand is live.
                if (opcode == spv::Op::OpStore) {
                    const auto& ops = inst.operands();
                    // Scan for first ID operand (the pointer).
                    bool found_ptr = false;
                    for (const auto& op : ops) {
                        if (op.type == static_cast<uint32_t>(
                                spv_operand_type_t::SPV_OPERAND_TYPE_ID) &&
                            op.offset < inst.words().size()) {
                            uint32_t val = inst.words()[op.offset];
                            if (val != 0 && live_ids.insert(val).second) {
                                changed = true;
                            }
                            found_ptr = true;
                            break;
                        }
                    }
                }
            }
        }
    }

    // Forward liveness propagation: iterate forward through all instructions
    // and mark all ID operands of live instructions as live. Also propagate
    // through OpAccessChain, OpLoad, and OpStore instructions whose pointer
    // operand is live. Repeat until fixpoint so that constants used as
    // operands of later live instructions (e.g. OpConstant indices for
    // array access) are properly retained.
    bool propagated = true;
    while (propagated) {
        propagated = false;
        for (const auto& inst : instructions_) {
            uint32_t rid = inst->result_id();
            bool result_live = (rid != 0 && live_ids.count(rid));
            spv::Op opcode = static_cast<spv::Op>(inst->opcode());
            bool extra_live = false;

            // Propagate through OpAccessChain if its pointer operand is live.
            if (opcode == spv::Op::OpAccessChain ||
                opcode == spv::Op::OpPtrAccessChain ||
                opcode == spv::Op::OpInBoundsAccessChain ||
                opcode == spv::Op::OpInBoundsPtrAccessChain) {
                size_t id_count = 0;
                for (const auto& op : inst->operands()) {
                    if (op.type == static_cast<uint32_t>(
                            spv_operand_type_t::SPV_OPERAND_TYPE_ID) &&
                        op.offset < inst->words().size()) {
                        if (id_count == 0) {  // first Id = pointer
                            uint32_t ptr = inst->words()[op.offset];
                            extra_live = (ptr != 0 && live_ids.count(ptr));
                        }
                        ++id_count;
                    }
                }
            }
            // Propagate through OpLoad if its pointer operand is live.
            else if (opcode == spv::Op::OpLoad) {
                for (const auto& op : inst->operands()) {
                    if (op.type == static_cast<uint32_t>(
                            spv_operand_type_t::SPV_OPERAND_TYPE_ID) &&
                        op.offset < inst->words().size()) {
                        uint32_t ptr = inst->words()[op.offset];
                        extra_live = (ptr != 0 && live_ids.count(ptr));
                        break;
                    }
                }
            }
            // Propagate through OpStore if its target operand is live.
            else if (opcode == spv::Op::OpStore) {
                for (const auto& op : inst->operands()) {
                    if (op.type == static_cast<uint32_t>(
                            spv_operand_type_t::SPV_OPERAND_TYPE_ID) &&
                        op.offset < inst->words().size()) {
                        uint32_t tgt = inst->words()[op.offset];
                        extra_live = (tgt != 0 && live_ids.count(tgt));
                        break;
                    }
                }
            }
            // Propagate through OpImageRead/OpImageTexelPointer if its image
            // operand is live (keeps image-load chains like OpImageRead →
            // OpImageTexelPointer that glslc emits for buffer accesses).
            else if (opcode == spv::Op::OpImageRead ||
                     opcode == spv::Op::OpImageWrite ||
                     opcode == spv::Op::OpImageTexelPointer) {
                for (const auto& op : inst->operands()) {
                    if (op.type == static_cast<uint32_t>(
                            spv_operand_type_t::SPV_OPERAND_TYPE_ID) &&
                        op.offset < inst->words().size()) {
                        uint32_t img = inst->words()[op.offset];
                        extra_live = (img != 0 && live_ids.count(img));
                        break;
                    }
                }
            }

            if (result_live || extra_live) {
                // Add result_id if this instruction itself is live.
                if (rid != 0 && !live_ids.count(rid)) {
                    live_ids.insert(rid);
                    propagated = true;
                }
                // Add all ID operands.
                for (const auto& op : inst->operands()) {
                    if (op.type == static_cast<uint32_t>(
                            spv_operand_type_t::SPV_OPERAND_TYPE_ID) &&
                        op.offset < inst->words().size()) {
                        uint32_t oid = inst->words()[op.offset];
                        if (oid != 0 && live_ids.insert(oid).second) {
                            propagated = true;
                        }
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
            // Also add result_ids of persistent computation instructions
            // (e.g. OpImageRead, OpImageTexelPointer) so the GPU runtime
            // evaluates them — these survive the erase loop but would be
            // treated as "dead" otherwise.
            uint32_t rid = inst->result_id();
            if (rid != 0) {
                live_ids.insert(rid);
            }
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
            // OpStore: first pointer operand is typically at offset 1.
            // Find it by scanning for the first SPV_OPERAND_TYPE_ID operand.
            size_t ptr_offset = 0;
            bool found = false;
            for (const auto& op : ops) {
                if (op.type == static_cast<uint32_t>(
                        spv_operand_type_t::SPV_OPERAND_TYPE_ID) &&
                    op.offset < inst.words().size()) {
                    ptr_offset = op.offset;
                    found = true;
                    break;
                }
            }
            if (found) {
                uint32_t target = inst.words()[ptr_offset];
                bool is_live = live_ids.count(target);
                if (!is_live) {
                    std::cerr << "[KILL] Erasing OpStore target=" << target
                              << " words[1]=" << (inst.words().size()>1?inst.words()[1]:0)
                              << " words[2]=" << (inst.words().size()>2?inst.words()[2]:0)
                              << " live_ids.size=" << live_ids.size() << std::endl;
                    it = erase(it);
                    erased++;
                } else {
                    ++it;
                }
            } else {
                ++it;
            }
            continue;
        }

        // Keep OpAccessChain whose pointer operand is live (e.g. StorageBuffer
        // variables that are referenced by the entry point but whose own
        // result_ids are not traced from the function body).
        if (opcode == static_cast<uint32_t>(spv::Op::OpAccessChain) ||
            opcode == static_cast<uint32_t>(spv::Op::OpPtrAccessChain) ||
            opcode == static_cast<uint32_t>(spv::Op::OpInBoundsAccessChain) ||
            opcode == static_cast<uint32_t>(spv::Op::OpInBoundsPtrAccessChain)) {
            const auto& ops = inst.operands();
            // Find the pointer operand (TypeId at offset 1, ResultId at offset 2,
            // then the first Id operand is the pointer)
            size_t ptr_offset = 0;
            bool found_ptr = false;
            size_t id_count = 0;
            for (const auto& op : ops) {
                if (op.type == static_cast<uint32_t>(
                        spv_operand_type_t::SPV_OPERAND_TYPE_ID) &&
                    op.offset < inst.words().size()) {
                    if (id_count == 0) {  // first Id operand = pointer
                        ptr_offset = op.offset;
                        found_ptr = true;
                    }
                    ++id_count;
                }
            }
            if (found_ptr) {
                uint32_t ptr = inst.words()[ptr_offset];
                if (live_ids.count(ptr)) {
                    // Also mark all ID operands as live so that constants
                    // used as indices (e.g. OpConstant indices for
                    // array access) survive the pass.
                    for (const auto& op : ops) {
                        if (op.type == static_cast<uint32_t>(
                                spv_operand_type_t::SPV_OPERAND_TYPE_ID) &&
                            op.offset < inst.words().size()) {
                            live_ids.insert(inst.words()[op.offset]);
                        }
                    }
                    ++it;
                    continue;
                }
            }
        }

        // Keep OpImageRead/OpImageTexelPointer whose image operand is live.
        if (opcode == static_cast<uint32_t>(spv::Op::OpImageRead) ||
            opcode == static_cast<uint32_t>(spv::Op::OpImageWrite) ||
            opcode == static_cast<uint32_t>(spv::Op::OpImageTexelPointer)) {
            const auto& ops = inst.operands();
            for (const auto& op : ops) {
                if (op.type == static_cast<uint32_t>(
                        spv_operand_type_t::SPV_OPERAND_TYPE_ID) &&
                    op.offset < inst.words().size()) {
                    uint32_t img = inst.words()[op.offset];
                    if (live_ids.count(img)) {
                        ++it;
                        continue;
                    }
                }
            }
        }

        it = erase(it);
        erased++;
    }

    // DEBUG: print surviving instructions
    std::cerr << "[DEBUG kill_unused] Surviving instructions after erase:" << std::endl;
    for (const auto& inst : instructions_) {
        uint32_t op = inst->opcode();
        uint32_t rid = inst->result_id();
        std::cerr << "  id=" << rid << " op=" << op << std::endl;
    }

    // Remap decorations from non-variable instruction IDs to surviving variable IDs.
    // Some pre-pass modules have decorations targeting non-variable instructions
    // (e.g. OpName) whose source_id matches a surviving OpVariable's source_id.
    // After erasing dead instructions, remap those decoration targets to the
    // surviving variable that uses that source.
    // Remap decoration targets: fix decorations that target a surviving
    // OpVariable's type_id or source_id rather than the variable's result_id.
    //
    // During serialization, SPIRV-Tools swaps words[1] and words[2] for
    // OpVariable (words[1]=result_id, words[2]=type_id in the output).
    // If a decoration targets words[2] (type_id) or words[1] (type_id in
    // SPIRV-Tools' internal layout), remap it to the variable's result_id
    // so external parsers (Tart) see the decoration on the variable.
    for (auto& inst : instructions_) {
        if (inst->opcode() != static_cast<uint32_t>(spv::Op::OpDecorate)) {
            continue;
        }
        if (inst->words().size() < 2) {
            continue;
        }
        uint32_t target = inst->words()[1];
        if (target == 0) {
            continue;
        }
        for (const auto& other : instructions_) {
            if (other->opcode() != static_cast<uint32_t>(spv::Op::OpVariable)) {
                continue;
            }
            const auto& w = other->words();
            if (w.size() < 2) {
                continue;
            }
            uint32_t var_result_id = other->result_id();
            uint32_t var_type_id = w.size() > 1 ? w[1] : 0;
            uint32_t var_src_id = w.size() > 2 ? w[2] : 0;
            if (target == var_type_id || target == var_src_id) {
                uint32_t new_target = var_result_id;
                if (new_target != target) {
                    inst->mutable_words()[1] = new_target;
                    if (inst->operands_.size() > 0) {
                        inst->operands_[0].value = new_target;
                    }
                }
                break;
            }
        }
    }

    // Debug: print access chain base_ids
    for (const auto& inst : instructions_) {
        if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpAccessChain)) {
            std::cerr << "[DEBUG kill_unused] AccessChain words=";
            for (size_t i = 0; i < inst->words().size(); ++i) std::cerr << inst->words()[i] << " ";
            std::cerr << std::endl;
        }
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
                uint32_t op0 = get_operand_id(inst, 0); // result_type
                uint32_t op1 = get_operand_id(inst, 1); // result
                uint32_t op2 = get_operand_id(inst, 2); // arg1
                uint32_t op3 = get_operand_id(inst, 3); // arg2 (or for FMA)

                // Get the constant value words of op2
                auto it2 = constant_map.find(op2);
                if (it2 != constant_map.end()) {
                    const auto& vals = it2->second;
                    uint32_t val0 = get_val32(vals, 0);
                    if (opcode == spv::Op::OpFAdd || opcode == spv::Op::OpFSub) {
                        if (val0 == 0) {
                            // fadd(x, 0) → x, fsub(x, 0) → x
                            remap_id_references(inst, op2, op3, false, op0);
                            it = erase(it);
                            folded++;
                            continue;
                        }
                    }
                    if (opcode == spv::Op::OpFDiv && val0 == 1) {
                        // fdiv(x, 1) → x
                        remap_id_references(inst, op2, op3, false, op0);
                        it = erase(it);
                        folded++;
                        continue;
                    }
                }
            }
        }

        // ── Integer identity ops ────────────────────────────────────
        if (opcode == spv::Op::OpIAdd || opcode == spv::Op::OpISub ||
            opcode == spv::Op::OpIMul || opcode == spv::Op::OpSDiv
            || opcode == spv::Op::OpUDiv || opcode == spv::Op::OpSRem
            || opcode == spv::Op::OpSMod || opcode == spv::Op::OpUMod) {
            const auto& ops = inst.operands();
            if (ops.size() >= 4) {
                uint32_t op0 = get_operand_id(inst, 0);
                uint32_t op1 = get_operand_id(inst, 1);
                uint32_t op2 = get_operand_id(inst, 2); // arg1
                uint32_t op3 = get_operand_id(inst, 3); // arg2

                auto it2 = constant_map.find(op2);
                auto it3 = constant_map.find(op3);
                bool folded2 = false;
                bool folded3 = false;

                if (it2 != constant_map.end()) {
                    const auto& vals = it2->second;
                    uint32_t val0 = get_val32(vals, 0);
                    uint32_t val1 = get_val32(vals, 1);
                    bool is32bit = (vals.size() == 1);
                    if (is32bit) {
                        // 32-bit: single value word
                        if ((opcode == spv::Op::OpIAdd || opcode == spv::Op::OpISub)
                                && val0 == 0) {
                            // iadd(x, 0) → x, isub(x, 0) → x
                            remap_id_references(inst, op2, op3, false, op0);
                            folded2 = true;
                        }
                        if (opcode == spv::Op::OpSRem || opcode == spv::Op::OpSMod
                                || opcode == spv::Op::OpUMod) {
                            if (val0 == 0) {
                                // imod(x, 0) → 0 (undefined but foldable)
                                remap_id_references(inst, op1, op2, false, op0);
                                remap_id_references(inst, op3, op2, false, op0);
                                folded2 = true;
                            }
                        }
                        if (opcode == spv::Op::OpSDiv || opcode == spv::Op::OpUDiv) {
                            if (val0 == 0) {
                                remap_id_references(inst, op2, op3, false, op0);
                                folded2 = true;
                            } else if (val0 == 1) {
                                remap_id_references(inst, op2, op3, false, op0);
                                folded2 = true;
                            }
                        }
                    } else {
                        // 64-bit: two 32-bit words
                        uint64_t val64 = static_cast<uint64_t>(val0)
                            | (static_cast<uint64_t>(val1) << 32);
                        if ((opcode == spv::Op::OpIAdd || opcode == spv::Op::OpISub)
                                && val64 == 0) {
                            remap_id_references(inst, op2, op3, false, op0);
                            folded2 = true;
                        }
                        if (opcode == spv::Op::OpSRem || opcode == spv::Op::OpSMod
                                || opcode == spv::Op::OpUMod) {
                            if (val64 == 0) {
                                remap_id_references(inst, op1, op2, false, op0);
                                remap_id_references(inst, op3, op2, false, op0);
                                folded2 = true;
                            }
                        }
                        if (opcode == spv::Op::OpSDiv || opcode == spv::Op::OpUDiv) {
                            if (val64 == 0 || val64 == 1) {
                                remap_id_references(inst, op2, op3, false, op0);
                                folded2 = true;
                            }
                        }
                    }
                }

                if (!folded2 && it3 != constant_map.end()) {
                    const auto& vals = it3->second;
                    uint32_t val0 = get_val32(vals, 0);
                    uint32_t val1 = get_val32(vals, 1);
                    bool is32bit = (vals.size() == 1);
                    if (is32bit) {
                        // iadd(x, 0) → x, isub(x, 0) → x
                        if ((opcode == spv::Op::OpIAdd || opcode == spv::Op::OpISub)
                                && val0 == 0) {
                            remap_id_references(inst, op3, op2, false, op0);
                            folded3 = true;
                        }
                        // imul(x, 1) → x
                        if (opcode == spv::Op::OpIMul && val0 == 1) {
                            remap_id_references(inst, op3, op2, false, op0);
                            folded3 = true;
                        }
                        if (opcode == spv::Op::OpSDiv || opcode == spv::Op::OpUDiv) {
                            if (val0 == 1) {
                                remap_id_references(inst, op3, op2, false, op0);
                                folded3 = true;
                            }
                            if ((opcode == spv::Op::OpSRem || opcode == spv::Op::OpUMod)
                                    && val0 == 1) {
                                remap_id_references(inst, op3, op2, false, op0);
                                remap_id_references(inst, op1, op2, false, op0);
                                folded3 = true;
                            }
                        }
                        if (opcode == spv::Op::OpISub && val0 == 0) {
                            remap_id_references(inst, op2, op3, false, op0);
                            remap_id_references(inst, op1, op3, false, op0);
                            inst.mutable_words()[0] = ((inst.word_count()) << 16)
                                | static_cast<uint32_t>(spv::Op::OpISub);
                            inst.mutable_words()[2] = op3;
                            folded3 = true;
                        }
                    } else {
                        uint64_t val64 = static_cast<uint64_t>(val0)
                            | (static_cast<uint64_t>(val1) << 32);
                        // iadd(x, 0) → x, isub(x, 0) → x
                        if ((opcode == spv::Op::OpIAdd || opcode == spv::Op::OpISub)
                                && val64 == 0) {
                            remap_id_references(inst, op3, op2, false, op0);
                            folded3 = true;
                        }
                        // imul(x, 1) → x
                        if (opcode == spv::Op::OpIMul && val64 == 1) {
                            remap_id_references(inst, op3, op2, false, op0);
                            folded3 = true;
                        }
                        if (opcode == spv::Op::OpSDiv || opcode == spv::Op::OpUDiv) {
                            if (val64 == 1) {
                                remap_id_references(inst, op3, op2, false, op0);
                                folded3 = true;
                            }
                            if ((opcode == spv::Op::OpSRem || opcode == spv::Op::OpUMod)
                                    && val64 == 1) {
                                remap_id_references(inst, op3, op2, false, op0);
                                remap_id_references(inst, op1, op2, false, op0);
                                folded3 = true;
                            }
                        }
                        if (opcode == spv::Op::OpISub && val64 == 0) {
                            remap_id_references(inst, op2, op3, false, op0);
                            remap_id_references(inst, op1, op3, false, op0);
                            inst.mutable_words()[0] = ((inst.word_count()) << 16)
                                | static_cast<uint32_t>(spv::Op::OpISub);
                            inst.mutable_words()[2] = op3;
                            folded3 = true;
                        }
                    }
                }

                if (folded3) {
                    it = erase(it);
                    folded++;
                    continue;
                }
                if (folded2) {
                    it = erase(it);
                    folded++;
                    continue;
                }
            }
        }

        // ── Bitwise identity ops ────────────────────────────────────
        if (opcode == spv::Op::OpBitwiseOr || opcode == spv::Op::OpBitwiseAnd
                || opcode == spv::Op::OpBitwiseXor) {
            const auto& ops = inst.operands();
            if (ops.size() >= 3) {
                uint32_t op0 = get_operand_id(inst, 0);
                uint32_t op2 = get_operand_id(inst, 2); // arg1
                uint32_t op3 = get_operand_id(inst, 3); // arg2

                // op2 check
                auto it2 = constant_map.find(op2);
                bool folded2 = false;
                if (it2 != constant_map.end()) {
                    const auto& vals = it2->second;
                    uint32_t val0 = get_val32(vals, 0);
                    uint32_t val1 = get_val32(vals, 1);
                    bool is32bit = (vals.size() == 1);
                    if (is32bit) {
                        if ((opcode == spv::Op::OpBitwiseOr && val0 == 0)
                                || (opcode == spv::Op::OpBitwiseAnd && val0 == 0xFFFFFFFFu)
                                || (opcode == spv::Op::OpBitwiseXor && val0 == 0)) {
                            // or(x,0)→x, and(x,-1)→x, xor(x,0)→x
                            remap_id_references(inst, op2, op3, false, op0);
                            folded2 = true;
                        }
                    } else {
                        uint64_t v64 = static_cast<uint64_t>(val0)
                            | (static_cast<uint64_t>(val1) << 32);
                        uint64_t mask = (opcode == spv::Op::OpBitwiseAnd) ? 0xFFFFFFFFFFFFFFFFULL : 0;
                        if (v64 == mask || v64 == 0) {
                            if ((opcode == spv::Op::OpBitwiseOr && v64 == 0)
                                    || (opcode == spv::Op::OpBitwiseAnd && v64 == 0xFFFFFFFFFFFFFFFFULL)
                                    || (opcode == spv::Op::OpBitwiseXor && v64 == 0)) {
                                remap_id_references(inst, op2, op3, false, op0);
                                folded2 = true;
                            }
                        }
                    }
                }
                // op3 check
                bool folded3 = false;
                if (!folded2) {
                    auto it3 = constant_map.find(op3);
                    if (it3 != constant_map.end()) {
                        const auto& vals = it3->second;
                        uint32_t val0 = get_val32(vals, 0);
                        uint32_t val1 = get_val32(vals, 1);
                        bool is32bit = (vals.size() == 1);
                        if (is32bit) {
                            if ((opcode == spv::Op::OpBitwiseOr && val0 == 0)
                                    || (opcode == spv::Op::OpBitwiseAnd && val0 == 0xFFFFFFFFu)
                                    || (opcode == spv::Op::OpBitwiseXor && val0 == 0)) {
                                remap_id_references(inst, op3, op2, false, op0);
                                folded3 = true;
                            }
                        } else {
                            uint64_t v64 = static_cast<uint64_t>(val0)
                                | (static_cast<uint64_t>(val1) << 32);
                            uint64_t mask = (opcode == spv::Op::OpBitwiseAnd) ? 0xFFFFFFFFFFFFFFFFULL : 0;
                            if (v64 == mask || v64 == 0) {
                                if ((opcode == spv::Op::OpBitwiseOr && v64 == 0)
                                        || (opcode == spv::Op::OpBitwiseAnd && v64 == 0xFFFFFFFFFFFFFFFFULL)
                                        || (opcode == spv::Op::OpBitwiseXor && v64 == 0)) {
                                    remap_id_references(inst, op3, op2, false, op0);
                                    folded3 = true;
                                }
                            }
                        }
                    }
                }
                if (folded2) {
                    it = erase(it);
                    folded++;
                    continue;
                }
                if (folded3) {
                    it = erase(it);
                    folded++;
                    continue;
                }
            }
        }

// ── Select: select(cond, x, x) → x ──────────────────────────
        if (opcode == spv::Op::OpSelect) {
            const auto& ops = inst.operands();
            if (ops.size() >= 4) {
                uint32_t op2 = get_operand_id(inst, 2); // cond
                uint32_t op3 = get_operand_id(inst, 3); // then
                uint32_t op4 = get_operand_id(inst, 4); // else
                if (op2 != 0 && op3 != 0 && op4 != 0 && op3 == op4) {
                    // select(cond, x, x) → x
                    remap_id_references(inst, op3, op4, false, 0);
                    remap_id_references(inst, op2, op4, false, 0);
                    it = erase(it);
                    folded++;
                    continue;
                }
            }
        }

        // ── Shift: shift(x, 0) → x ──────────────────────────────────
        if (opcode == spv::Op::OpShiftRightLogical ||
            opcode == spv::Op::OpShiftRightArithmetic ||
            opcode == spv::Op::OpShiftLeftLogical) {
            const auto& ops = inst.operands();
            if (ops.size() >= 3) {
                uint32_t op2 = get_operand_id(inst, 2); // value
                uint32_t op3 = get_operand_id(inst, 3); // count

                auto it3 = constant_map.find(op3);
                if (it3 != constant_map.end()) {
                    const auto& vals = it3->second;
                    uint32_t val0 = get_val32(vals, 0);
                    if (val0 == 0) {
                        // shift(x, 0) → x
                        remap_id_references(inst, op3, op2, false, 0);
                        it = erase(it);
                        folded++;
                        continue;
                    }
                }
            }
        }

        // ── Convert (identity): convert(x, same_type) → x ───────────
        if (opcode == spv::Op::OpUConvert || opcode == spv::Op::OpSConvert
                || opcode == spv::Op::OpFConvert) {
            const auto& ops = inst.operands();
            if (ops.size() >= 2) {
                uint32_t op0 = get_operand_id(inst, 0); // result_type
                uint32_t op2 = get_operand_id(inst, 2); // arg
                auto arg_inst = find_by_id(op2);
                if (arg_inst && arg_inst->opcode() == static_cast<uint32_t>(spv::Op::OpTypeFloat)) {
                    uint32_t arg_bits = arg_inst->words().size() > 1 ? arg_inst->words()[1] : 0;
                    uint32_t res_bits = op0;
                    if (arg_bits == res_bits) {
                        it = erase(it);
                        folded++;
                        continue;
                    }
                }
            }
        }

        // ── All-constant ExtInst: fold to constant ──────────────────
        if (opcode == spv::Op::OpExtInst) {
            uint32_t ext_set, ext_sel;
            if (get_extinst_selector(inst, ext_set, ext_sel)) {
                // Check only argument operands (offset >= 5 in words, operand index >= 4)
                bool all_const = true;
                std::vector<uint32_t> arg_ids;
                for (size_t i = 4; i < inst.operands().size(); ++i) {
                    uint32_t t = get_operand_type(inst, i);
                    if (t == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID) ||
                        t == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
                        uint32_t aid = get_operand_id(inst, i);
                        arg_ids.push_back(aid);
                        if (constant_ids.find(aid) == constant_ids.end()) {
                            all_const = false;
                            break;
                        }
                    }
                }
                if (all_const && !arg_ids.empty()) {
                    std::unique_ptr<Instruction> new_const = evaluate_extinst(
                        *this, inst, ext_set, ext_sel, constant_map, inst.type_id());
                    if (new_const) {
                    uint32_t new_id = find_next_id(*this);
                    new_const->set_result_id(new_id);
                    new_const->mutable_words()[1] = new_id;
                    bound_ = new_id + 1;
                    auto new_it = insert(std::next(it), std::move(new_const));
                    uint32_t old_rid = inst.result_id();
                    auto referencing = find_all_referencing_mut(old_rid);
                    for (auto& ref : referencing) {
                        remap_id_references(*ref, old_rid, new_id, false, 0);
                        if (static_cast<uint16_t>(ref->words().size()) != ref->word_count()) {
                            ref->mutable_words()[0] = (static_cast<uint32_t>(ref->words().size()) << 16) | ref->opcode();
                        }
                    }
                    it = erase(it);
                    constant_ids.insert(new_id);
                    ++folded;
                    continue;
                }
            }
        }
        }

        // ── All-constant composite: fold to constant ────────────────
        if ((opcode == spv::Op::OpCompositeConstruct ||
             opcode == spv::Op::OpCompositeExtract ||
             opcode == spv::Op::OpCompositeInsert ||
             opcode == spv::Op::OpVectorShuffle) &&
            opcode != spv::Op::OpConstantComposite) {
            bool all_const = true;
            std::vector<uint32_t> arg_ids;
            for (size_t j = 2; j < inst.operands().size(); ++j) {
                uint32_t t = get_operand_type(inst, j);
                if (t == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID) ||
                    t == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
                    uint32_t aid = get_operand_id(inst, j);
                    arg_ids.push_back(aid);
                    if (constant_ids.find(aid) == constant_ids.end()) {
                        all_const = false;
                        break;
                    }
                }
            }
            if (all_const && !arg_ids.empty()) {
                std::unique_ptr<Instruction> new_const = build_constant_from_ops(
                    *this, static_cast<spv::Op>(opcode), inst.type_id(),
                    arg_ids, constant_map, constant_ids);
                if (new_const) {
                    uint32_t new_id = find_next_id(*this);
                    new_const->set_result_id(new_id);
                    new_const->mutable_words()[1] = new_id;
                    bound_ = new_id + 1;
                    auto new_it = insert(std::next(it), std::move(new_const));
                    uint32_t old_rid = inst.result_id();
                    auto referencing = find_all_referencing_mut(old_rid);
                    for (auto& ref : referencing) {
                        remap_id_references(*ref, old_rid, new_id, false, 0);
                        if (static_cast<uint16_t>(ref->words().size()) != ref->word_count()) {
                            ref->mutable_words()[0] = (static_cast<uint32_t>(ref->words().size()) << 16) | ref->opcode();
                        }
                    }
                    it = erase(it);
                    constant_ids.insert(new_id);
                    ++folded;
                    continue;
                }
            }
        }

        ++it;
    }

    return folded;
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
        auto call_sites = find_all_mut(static_cast<spv::Op>(54)); // OpFunctionCall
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
        auto type_funcs = find_all(static_cast<spv::Op>(36)); // OpTypeFunction
        uint32_t type_func_id = 0;
        for (auto& tf : type_funcs) {
            if (tf->words().size() >= 3 && tf->words()[2] == fn.type_id) {
                type_func_id = tf->result_id();
                break;
            }
        }

        if (!type_func_id) continue;

        // Build new parameter list
        std::vector<uint32_t> new_params;
        for (size_t p = 0; p < fn.parameter_ids.size(); ++p) {
            bool removed = false;
            for (auto r : params_to_remove) {
                if (r == static_cast<size_t>(p)) {
                    removed = true;
                    break;
                }
            }
            if (!removed) new_params.push_back(p);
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

        // Adjust call site operand indices
        for (auto& call : function_calls) {
            std::vector<uint32_t>& words_ref = call->words();
            // Remove the operand words for removed parameters (starting at index 5)
            size_t offset = 0;
            for (size_t p : params_to_remove) {
                if (p + 1 < words_ref.size()) {
                    words_ref.erase(words_ref.begin() + static_cast<long>(5 + offset));
                    --offset;
                }
            }
            words_ref[0] = static_cast<uint32_t>((static_cast<uint32_t>(words_ref[0]) >> 16)
                                                 + static_cast<uint32_t>(params_to_remove.size())) << 16
                         | static_cast<uint32_t>(words_ref[0] & 0xFFFF);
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
        // Find OpLoopMerge in the function
        for (size_t i = fn.begin_instr; i <= static_cast<size_t>(fn.end_instr); ++i) {
            if (i >= instructions_.size()) break;
            auto& inst = instructions_[i];
            if (inst->opcode() != static_cast<uint32_t>(spv::Op::OpLoopMerge))
                continue;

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
                        insert(instructions_.begin() + static_cast<ptrdiff_t>(i) + 1, std::move(br));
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
                        insert(instructions_.begin() + static_cast<ptrdiff_t>(i) + 1, std::move(br));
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
            size_t body_start = i + 1;
            size_t body_end = i + 1;
            for (size_t j = i + 1; j <= static_cast<size_t>(fn.end_instr) && j < instructions_.size(); ++j) {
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
                size_t current_offset = i + 1 + static_cast<size_t>((iter - 1) * (body_end - body_start));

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
                    insert(instructions_.begin() + static_cast<ptrdiff_t>(i + 1 + static_cast<size_t>(iter) * (body_end - body_start)), std::move(br));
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
    }

    return unrolled;
}

// ── Module::promote_types ────────────────────────────────────────────────

size_t Module::promote_types() noexcept
{
    size_t replaced = 0;

    // Find all OpTypeInt(1, ...) instructions
    auto int1_types = find_all(static_cast<spv::Op>(28)); // OpTypeInt = 28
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
        auto vec_types = find_all_mut(static_cast<spv::Op>(29)); // OpTypeVector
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
    auto float16_types = find_all(static_cast<spv::Op>(23));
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

        auto vec_types = find_all_mut(static_cast<spv::Op>(29));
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

size_t Module::replace_type(uint32_t old_type_id, uint32_t new_type_id) noexcept
{
    if (old_type_id == new_type_id) return 0;

    // Find both type instructions
    auto new_type_inst = find_by_id(new_type_id);
    if (!new_type_inst) return 0;

    auto old_type_inst = find_by_id(old_type_id);
    if (!old_type_inst) return 0;

    // Save the original result_id before any modifications
    uint32_t orig_old_result_id = old_type_inst->result_id();
    uint32_t orig_new_result_id = new_type_inst->result_id();

    size_t replaced = 0;

    // 1. Copy definition parameters from new_type to old_type
    //    For OpTypeInt: word[1]=TypeId, word[2]=ResultId, word[3]=Width, word[4]=Signedness
    //    We copy all definition words from new_type to old_type
    auto old_words = old_type_inst->mutable_words();
    auto new_words = new_type_inst->words();
    for (size_t i = 1; i < old_words.size() && i < new_words.size(); ++i) {
        old_words[i] = new_words[i];
    }
    // Ensure type_id (word[1]) points to old_type_id (self-referential)
    // and result_id (word[2]) matches the old type's result_id
    old_words[1] = static_cast<uint32_t>(old_type_id);
    old_words[2] = static_cast<uint32_t>(old_type_inst->result_id());

    // 2. Update type_id of all instructions that used old_type_id as their type
    //    (skip both the old type instruction AND the new type instruction itself)
    for (auto& inst : instructions_) {
        if (inst->result_id() == old_type_id) continue;  // skip the old type instruction
        if (inst->result_id() == new_type_id) continue;  // skip the new type instruction
        if (inst->type_id() == old_type_id) {
            inst->set_type_id(new_type_id);
            ++replaced;
        }
    }

    // Find the last instruction with old_type_id to erase all copies via replace()
    std::unique_ptr<Instruction> skip = nullptr;
    for (auto it = instructions_.begin(); it != instructions_.end(); ++it) {
        if ((*it)->result_id() == old_type_id) {
            skip = std::move(*it);
        }
    }

    // 3. Update the id_to_type_ map entry
    id_to_type_[old_type_id] = new_type_id;

    // 4. Replace old type instruction with new one (erasing any duplicates)
    if (old_type_inst && new_type_inst) {
        // Find the iterator for the old type instruction
        auto it = std::find_if(instructions_.begin(), instructions_.end(),
            [&old_type_id](const std::unique_ptr<Instruction>& instr) {
                return instr->result_id() == old_type_id;
            });
        if (it != instructions_.end()) {
            uint32_t skip_id = skip ? skip->result_id() : old_type_id;
            // Convert shared_ptr to unique_ptr by creating from words
            auto unique_inst = Module::create_instruction(
                std::span<const uint32_t>(new_type_inst->words()));
            replace(it, std::move(unique_inst), old_type_id, skip_id);
        }
    }

    // Fix up: ensure the new type instruction's definition is self-referential
    // (its definition words may have been corrupted by cascading remaps)
    if (new_type_inst) {
        auto nw = new_type_inst->mutable_words();
        // For OpTypeInt/Float/Bool: word[1]=type_id, word[2]=result_id
        // Ensure both are self-referential
        if (nw.size() >= 2) {
            nw[1] = static_cast<uint32_t>(new_type_inst->result_id());
        }
        if (nw.size() >= 3) {
            nw[2] = static_cast<uint32_t>(new_type_inst->result_id());
        }
    }

    fprintf(stderr, "[RT] new_type: rid=%u tid=%u words: ", new_type_inst->result_id(), new_type_inst->type_id());
    for (size_t _i=0; _i<new_type_inst->words().size(); ++_i) fprintf(stderr, "[%zu]=%u ", _i, new_type_inst->words()[_i]);
    fprintf(stderr, "\n");

    return replaced;
}

bool Module::remap_type_parameters(
    uint32_t type_id,
    std::function<std::vector<uint32_t>(const std::vector<uint32_t>&)> remap_fn) noexcept
{
    auto inst = find_by_id(type_id);
    if (!inst) return false;

    // Extract current operands (skip opcode+count word[0] and result_id word[1])
    std::vector<uint32_t> params;
    const auto& words = inst->words();
    if (words.size() >= 2) {
        for (size_t i = 2; i < words.size(); ++i) {
            params.push_back(words[i]);
        }
    }

    auto new_params = remap_fn(params);

    // Update the instruction words
    auto mw = inst->mutable_words();
    for (size_t i = 0; i < new_params.size() && (2 + i) < mw.size(); ++i) {
        mw[2 + i] = new_params[i];
    }
    // If new params are longer, resize
    if (new_params.size() > params.size()) {
        inst->resize(static_cast<uint16_t>(new_params.size() + 2));
        for (size_t i = 0; i < new_params.size(); ++i) {
            mw[2 + i] = new_params[i];
        }
    }
    inst->refresh_id_fields();

    return true;
}

std::vector<std::shared_ptr<const Instruction>>
Module::find_type_dependents(uint32_t type_id) const noexcept
{
    std::vector<std::shared_ptr<const Instruction>> results;
    for (const auto& inst : instructions_) {
        // Check type_id field
        if (inst->type_id() == type_id) {
            results.push_back(
                std::shared_ptr<const Instruction>(inst.get(), [](Instruction*) {}));
            continue;
        }
        // Check operand words
        for (const auto& op : inst->operands()) {
            if (op.offset < inst->words().size() && inst->words()[op.offset] == type_id) {
                results.push_back(
                    std::shared_ptr<const Instruction>(inst.get(), [](Instruction*) {}));
                break;
            }
        }
    }
    return results;
}

} // namespace spirv_rewriter
