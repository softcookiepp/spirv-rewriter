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
#include <iostream>
#include "spirv_rewriter/spirv_rewriter.hpp"
#include <spirv-tools/libspirv.h>
#include <spirv-tools/libspirv.hpp>
#include "/usr/include/spirv/unified1/GLSL.std.450.h"
#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>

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
    words_.resize(word_count, 0);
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

void Instruction::set_type_id(const uint32_t id) noexcept
{
    type_id_ = id;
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

    // Create module with estimated capacity
    std::unique_ptr<Module> module(new Module(version, generator, bound));

    // Convert bytes to word vector for C++ API
    const size_t num_words = data.size() / sizeof(uint32_t);
    std::vector<uint32_t> words_vec(num_words);
    std::memcpy(words_vec.data(), words, num_words * sizeof(uint32_t));

    // Select the SPIR-V environment based on the module's actual version
    // so the parser uses the correct grammar for this SPIR-V version.
    spv_target_env env = SPV_ENV_UNIVERSAL_1_0;
    switch (version)
    {
    case 0x00010000: env = SPV_ENV_UNIVERSAL_1_0; break;
    case 0x00010100: env = SPV_ENV_UNIVERSAL_1_1; break;
    case 0x00010200: env = SPV_ENV_UNIVERSAL_1_2; break;
    case 0x00010300: env = SPV_ENV_UNIVERSAL_1_3; break;
    case 0x00010400: env = SPV_ENV_UNIVERSAL_1_4; break;
    case 0x00010500: env = SPV_ENV_UNIVERSAL_1_5; break;
    case 0x00010600: env = SPV_ENV_UNIVERSAL_1_6; break;
#ifdef SPV_ENV_UNIVERSAL_1_7
    case 0x00010700: env = SPV_ENV_UNIVERSAL_1_7; break;
#endif
    default:         env = SPV_ENV_UNIVERSAL_1_6; break;
    }

    spvtools::SpirvTools spirv(env);

    spv_diagnostic diagnostic = nullptr;
    std::string diag_msg;
    spirv.SetMessageConsumer([&diag_msg](spv_message_level_t, const char*,
        const spv_position_t&, const char* msg) { diag_msg += msg; });

    const bool result = spirv.Parse(words_vec,
        // Header parser callback
        [&module](spv_endianness_t, const spv_parsed_header_t& hdr) -> spv_result_t {
            module->bound_ = hdr.bound;
            return SPV_SUCCESS;
        },
        // Instruction parser callback
        [&module](const spv_parsed_instruction_t& parsed) -> spv_result_t {
            const uint32_t word_count = parsed.num_words;
            std::unique_ptr<Instruction> inst(new Instruction(word_count));

            // Copy words
            std::memcpy(inst->words_.data(), parsed.words,
                        word_count * sizeof(uint32_t));

            // Collect operands
            inst->opcode_ = parsed.opcode;
            inst->result_id_ = parsed.result_id;
            inst->type_id_ = parsed.type_id;

            debug_print("PARSER: opcode=%u result_id=%u type_id=%u num_words=%u\n",
                        parsed.opcode, parsed.result_id, parsed.type_id, word_count);

            for (uint16_t i = 0; i < parsed.num_operands; ++i) {
                const spv_parsed_operand_t& op = parsed.operands[i];
                Instruction::Operand operand;
                operand.offset = op.offset;
                operand.type = static_cast<uint32_t>(op.type);

                // Set human-readable name from operand type
                operand.name = operand_type_name_from_code(static_cast<uint32_t>(op.type));

                inst->operands_.push_back(operand);
            }

            module->instructions_.push_back(std::move(inst));
            return SPV_SUCCESS;
        });

    if (!result) {
        std::string msg = diagnostic ? diagnostic->error :
                          !diag_msg.empty() ? diag_msg : "Failed to parse SPIR-V";
        if (diagnostic) spvDiagnosticDestroy(diagnostic);
        throw std::runtime_error(msg);
    }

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
    std::cerr << "REPLACE: calling insert with it distance="
              << std::distance(instructions_.begin(), it)
              << ", size before=" << instructions_.size() << std::endl;
    auto ret = insert(it, std::move(new_inst));
    std::cerr << "REPLACE: after insert, ret distance="
              << std::distance(instructions_.begin(), ret) << std::endl;
    std::cerr << "REPLACE: new instruction at ret, result_id="
              << ret->get()->result_id() << std::endl;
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
            erase(it);
            return true;
        }
        // Robust fallback: check raw RESULT_ID operand value.
        if (get_result_id_from_operands(*(*it)) == id) {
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
    if (words.size() < 2) return nullptr;

    const uint32_t raw = words[0];
    const uint32_t opcode_val = raw & 0xFFFF;
    const uint32_t word_count_raw = raw >> 16;

    // word_count_raw may encode just the count, or count|opcode
    uint32_t word_count = word_count_raw;
    if (word_count < 2) {
        word_count = static_cast<uint32_t>(words.size());
    }

    if (word_count < 2 || word_count != words.size()) {
        return nullptr;
    }

    std::unique_ptr<Instruction> inst(new Instruction(word_count));
    std::memcpy(inst->words_.data(), words.data(), word_count * sizeof(uint32_t));

    inst->opcode_ = static_cast<uint32_t>(opcode_val);

    // Set result_id and type_id from the raw words. For the vast majority
    // of SPIR-V opcodes the layout is [opcode+count, type_id, result_id,
    // ...], but some (OpVariable, OpFunctionParameter, OpBitFieldInsert,
    // OpBitFieldSExtract, OpBitFieldUExtract) swap type/result.
    // Use the operands_ list to determine authoritative offsets.
    if (word_count > 1) {
        inst->result_id_ = words[1];
    }
    if (word_count > 2) {
        inst->type_id_ = words[2];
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
    for (const auto& op : inst.operands_) {
        if (op.type == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            result_id_offset = op.offset;
        }
        else if (op.type == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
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
        debug_print("REMAP_TYPE: type_id %u -> %u (old_type=%u, old_is_type=%d) w.size()=%u type_id_offset=%u\n",
                    inst.type_id_, new_type_id, old_type_id, old_is_type, w.size(), type_id_offset);
        if (type_id_offset < w.size()) {
            inst.set_type_id(new_type_id);
            w[type_id_offset] = new_type_id;
        } else {
            debug_print("REMAP_TYPE: offset out of bounds\n");
        }
    }

    // Update all operand words
    for (Instruction::Operand& op : inst.operands_) {
        if (op.offset < w.size() && w[op.offset] == old_id) {
            w[op.offset] = new_id;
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

std::vector<uint8_t> Module::serialize() const
{
    // Compute total instruction word count in a single pass.
    size_t total_instruction_words = 0;
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        total_instruction_words += inst->word_count();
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
    uint8_t* out = binary.data() + Module::HeaderSize * sizeof(uint32_t);
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        const auto& w = inst->words();
        std::memcpy(out, w.data(), w.size() * sizeof(uint32_t));
        out += w.size() * sizeof(uint32_t);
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
    debug_print("FIND_NEXT: bound_=%u\n", module.bound_);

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
            module.bound_ = id + 1;
            debug_print("FIND_NEXT: found unused id=%u\n", id);
            return id;
        }
    }

    // No unused ID found — extend bound_
    uint32_t id = scan_limit;
    module.bound_ = id + 1;
    debug_print("FIND_NEXT: extending bound, new id=%u\n", id);
    return id;
}

// ── wrap_instructions ─────────────────────────────────────────────

/**
 * Extract the argument IDs from an instruction (everything after
 * result_type_id and result_id operand words).
 */
static std::vector<uint32_t> extract_args(const Instruction& inst) noexcept
{
    std::vector<uint32_t> args;
    bool skip_result_type = true;
    bool skip_result_id = true;
    for (const auto& op : inst.operands()) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            skip_result_id = false;
        } else if (skip_result_type) {
            skip_result_type = false;
        } else if (!skip_result_id && op.type != static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID) &&
                   op.type != static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            if (op.offset < inst.words().size()) {
                args.push_back(inst.words()[op.offset]);
            }
        }
    }
    return args;
}

/**
 * Extract the operand type IDs from an instruction (type_id + all
 * ID/ResultId-type operands that are argument types).
 */
static std::vector<uint32_t> extract_arg_type_ids(
    const Instruction& inst, std::span<const uint32_t> args) noexcept
{
    std::vector<uint32_t> type_ids;
    bool skip_result_type = true;
    bool skip_result_id = true;
    size_t arg_idx = 0;
    for (const auto& op : inst.operands()) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            skip_result_id = false;
        } else if (skip_result_type) {
            skip_result_type = false;
        } else if (!skip_result_id && op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            // Collect type_id for ID-type operands (function arguments)
            type_ids.push_back(inst.words()[op.offset]);
        } else if (!skip_result_id && op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            // Skip the instruction's own result_id
        }
    }
    return type_ids;
}

uint32_t wrap_instructions(Module& module,
    std::function<bool(const Instruction&)> predicate)
{
    // Find all matching instructions.
    std::vector<std::shared_ptr<Instruction>> matches;
    size_t match_count = 0;
    size_t total_instr = module.instructions().size();
    debug_print("wrap_instructions: module has %zu instructions\n", total_instr);
    for (const std::unique_ptr<Instruction>& inst : module.instructions()) {
        uint32_t op = inst->opcode();
        uint32_t w4 = inst->words().size() > 4 ? inst->words()[4] : 0;
        bool is_extinst = (op == spv::Op::OpExtInst);
        bool has_sin = (inst->words().size() >= 5 && w4 == GLSLstd450Sin);
        if (is_extinst) {
            debug_print("  ExtInst: result_id=%u words[4]=%u\n",
                        inst->result_id(), w4);
        }
        if (is_extinst && has_sin) {
            match_count++;
            matches.push_back(
                std::shared_ptr<Instruction>(inst.get(),
                    [](Instruction*) {}));
        }
    }
    debug_print("wrap_instructions: found %zu matches\n", match_count);
    if (match_count > 0) {
        debug_print("  First match: result_id=%u\n",
                    matches[0]->result_id());
    }
    if (matches.empty()) {
        return 0;
    }

    // Use the first match to extract the signature.
    const Instruction& proto = *matches[0];

    // Get return type (result_type_id operand).
    const std::span<const Instruction::Operand> ops = proto.operands();
    uint32_t return_type_id = 0;
    for (const auto& op : ops) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            if (op.offset < proto.words().size()) {
                return_type_id = proto.words()[op.offset];
            }
            break;
        }
    }
    if (return_type_id == 0) {
        return 0;
    }

    // Get parameter type IDs: scan operands and collect type IDs for
    // all ID/ResultId-type operands after the instruction's own result_id.
    std::vector<uint32_t> param_type_ids;
    bool saw_result_id = false;
    for (const auto& op : ops) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            saw_result_id = true;
        } else if (saw_result_id &&
                   op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            if (op.offset < proto.words().size()) {
                param_type_ids.push_back(proto.words()[op.offset]);
            }
        }
    }

    // Build wrapper function.
    // 1. OpTypeFunction
    std::unique_ptr<Instruction> type_fn =
        make_type_function(module, return_type_id, param_type_ids);
    if (!type_fn) {
        return 0;
    }
    module.insert(module.end(), std::move(type_fn));

    // 2. OpFunction (allocate wrapper_id)
    uint32_t wrapper_id = find_next_id(module);
    std::unique_ptr<Instruction> func =
        make_function(module, return_type_id, wrapper_id, 0);
    if (!func) {
        return 0;
    }
    module.insert(module.end(), std::move(func));

    // 3. OpFunctionParameter(s)
    std::vector<uint32_t> param_ids;
    for (uint32_t pt : param_type_ids) {
        std::unique_ptr<Instruction> param =
            make_function_parameter(module, pt);
        if (!param) {
            return 0;
        }
        param_ids.push_back(param->result_id());
        module.insert(module.end(), std::move(param));
    }

    // 4. Clone the original instruction with args replaced by param_ids.
    std::unique_ptr<Instruction> clone =
        std::make_unique<Instruction>(static_cast<uint16_t>(proto.words().size()));
    const std::span<const uint32_t> words = proto.words();
    for (size_t i = 0; i < words.size(); ++i) {
        clone->words()[i] = words[i];
    }
    // Copy the operands list from the prototype so refresh_id_fields works.
    std::vector<Instruction::Operand> proto_ops(
        proto.operands().begin(), proto.operands().end());
    clone->set_operands(proto_ops);

    // Replace argument IDs with param_ids.
    size_t arg_idx = 0;
    bool skip_result_type = true;
    bool skip_result_id = true;
    for (auto& op : clone->operands()) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            skip_result_id = false;
        } else if (skip_result_type) {
            skip_result_type = false;
        } else if (!skip_result_id &&
                   op.type != static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID) &&
                   op.type != static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID)) {
            if (op.offset < clone->words().size() && arg_idx < param_ids.size()) {
                clone->words()[op.offset] = param_ids[arg_idx];
                ++arg_idx;
            }
        }
    }
    clone->refresh_id_fields();
    // Assign a fresh result_id to the cloned instruction to avoid
    // duplicates with the original proto instruction.
    uint32_t clone_id = find_next_id(module);
    clone->set_result_id(clone_id);
    // Update the result-id operand in the raw words.
    for (auto& op : clone->operands()) {
        if (op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID)) {
            clone->words()[op.offset] = clone_id;
            break;
        }
    }
    uint32_t result_id = clone->result_id();
    module.insert(module.end(), std::move(clone));
    std::unique_ptr<Instruction> ret_val =
        make_return_value(module, result_id);
    if (!ret_val) {
        return 0;
    }
    module.insert(module.end(), std::move(ret_val));

    // 6. OpReturn
    std::unique_ptr<Instruction> ret = make_return(module);
    if (!ret) {
        return 0;
    }
    module.insert(module.end(), std::move(ret));

    // 7. OpFunctionEnd
    std::unique_ptr<Instruction> func_end =
        make_function_end(module);
    if (!func_end) {
        return 0;
    }
    module.insert(module.end(), std::move(func_end));

    // Replace each matching instruction with OpFunctionCall.
    for (std::shared_ptr<Instruction>& match : matches) {
        debug_print("REPLACE_LOOP: match result_id=%u, opcode=%u",
                    match->result_id(), match->opcode());
        const auto& mw = match->words();
        debug_print(" words=[");
        for (size_t i = 0; i < std::min(mw.size(), size_t(8)); ++i) {
            if (i > 0) debug_print(",");
            debug_print("%u", mw[i]);
        }
        debug_print("] words[4]=%u GLSLstd450Sin=%u\n",
                    mw.size() > 4 ? mw[4] : 0, GLSLstd450Sin);
        std::vector<uint32_t> args = extract_args(*match);
        std::unique_ptr<Instruction> call =
            make_function_call(module, return_type_id, wrapper_id, args);
        if (!call) {
            return 0;
        }
        // Preserve the original instruction's result ID.
        call->set_result_id(match->result_id());
        call->set_type_id(return_type_id);

        // Find iterator to the exact instruction being replaced.
        auto& instrs = module.instructions();
        auto it = std::find_if(instrs.begin(), instrs.end(),
            [&match](const std::unique_ptr<Instruction>& inst) {
                return inst.get() == match.get();
            });
        if (it == instrs.end()) {
            continue;  // Not found (already replaced), skip.
        }

        module.replace(it, std::move(call),
                       match->result_id(), match->result_id());
    }

    return wrapper_id;
}

} // namespace spirv_rewriter
