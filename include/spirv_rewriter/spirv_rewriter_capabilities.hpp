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

/**
 * @file spirv_rewriter_capabilities.hpp
 * @brief SPIR-V capability analysis: auto-detect required and unused capabilities.
 */

#ifndef SPIRV_REWRITER_CAPABILITIES_HPP
#define SPIRV_REWRITER_CAPABILITIES_HPP

#include <cstdint>
#include <set>
#include <span>
#include <string_view>
#include <vector>

#include <spirv_rewriter/spirv_rewriter_core.hpp>

namespace spirv_rewriter {

/**
 * @brief Bitmask representing a set of SPIR-V capabilities.
 */
using CapabilitySet = uint64_t;

// ── Capability bit flags ────────────────────────────────────────────
// Mirrors spv::Capability values for convenience.

constexpr CapabilitySet kCapabilityMatrix         = 1u << 0;
constexpr CapabilitySet kCapabilityShader         = 1u << 1;
constexpr CapabilitySet kCapabilityGeometry       = 1u << 2;
constexpr CapabilitySet kCapabilityTessellation   = 1u << 3;
constexpr CapabilitySet kCapabilityAddresses      = 1u << 4;
constexpr CapabilitySet kCapabilityLinkage        = 1u << 5;
constexpr CapabilitySet kCapabilityKernel         = 1u << 6;
constexpr CapabilitySet kCapabilityVector16       = 1u << 7;
constexpr CapabilitySet kCapabilityFloat16Buffer  = 1u << 8;
constexpr CapabilitySet kCapabilityFloat16        = 1u << 9;
constexpr CapabilitySet kCapabilityFloat64        = 1u << 10;
constexpr CapabilitySet kCapabilityInt64          = 1u << 11;
constexpr CapabilitySet kCapabilityInt64Atomics   = 1u << 12;
constexpr CapabilitySet kCapabilityImageBasic     = 1u << 13;
constexpr CapabilitySet kCapabilityImageReadWrite = 1u << 14;
constexpr CapabilitySet kCapabilityImageMipmap    = 1u << 15;
constexpr CapabilitySet kCapabilityPipes          = 1u << 17;
constexpr CapabilitySet kCapabilityGroups         = 1u << 18;
constexpr CapabilitySet kCapabilityDeviceEnqueue  = 1u << 19;
constexpr CapabilitySet kCapabilityLiteralSampler = 1u << 20;
constexpr CapabilitySet kCapabilityAtomicStorage  = 1u << 21;
constexpr CapabilitySet kCapabilityInt16         = 1u << 22;
constexpr CapabilitySet kCapabilityTessellationPointSize = 1u << 23;
constexpr CapabilitySet kCapabilityGeometryPointSize  = 1u << 24;
constexpr CapabilitySet kCapabilityImageGatherExtended = 1u << 25;
constexpr CapabilitySet kCapabilityStorageImageMultisample = 1u << 27;
constexpr CapabilitySet kCapabilityUniformBufferArrayDynamicIndexing = 1u << 28;
constexpr CapabilitySet kCapabilitySampledImageArrayDynamicIndexing = 1u << 29;
constexpr CapabilitySet kCapabilityStorageBufferArrayDynamicIndexing = 1u << 30;
constexpr CapabilitySet kCapabilityStorageImageArrayDynamicIndexing = 1ULL << 31;
constexpr CapabilitySet kCapabilityClipDistance  = 1ULL << 32;
constexpr CapabilitySet kCapabilityCullDistance  = 1ULL << 33;
constexpr CapabilitySet kCapabilityImageCubeArray = 1ULL << 34;
constexpr CapabilitySet kCapabilitySampleRateShading = 1ULL << 35;
constexpr CapabilitySet kCapabilityImageRect     = 1ULL << 36;
constexpr CapabilitySet kCapabilitySampledRect  = 1ULL << 37;
constexpr CapabilitySet kCapabilityGenericPointer = 1ULL << 38;
constexpr CapabilitySet kCapabilityInt8         = 1ULL << 39;
constexpr CapabilitySet kCapabilityInputAttachment = 1ULL << 40;
constexpr CapabilitySet kCapabilitySparseResidency = 1ULL << 41;
constexpr CapabilitySet kCapabilityMinLod        = 1ULL << 42;
constexpr CapabilitySet kCapabilitySampled1D    = 1ULL << 43;
constexpr CapabilitySet kCapabilityImage1D      = 1ULL << 44;
constexpr CapabilitySet kCapabilitySampledCubeArray = 1ULL << 45;
constexpr CapabilitySet kCapabilitySampledBuffer = 1ULL << 46;
constexpr CapabilitySet kCapabilityImageBuffer  = 1ULL << 47;
constexpr CapabilitySet kCapabilityImageMSArray = 1ULL << 48;
constexpr CapabilitySet kCapabilityStorageImageExtendedFormats = 1ULL << 49;
constexpr CapabilitySet kCapabilityImageQuery   = 1ULL << 50;
constexpr CapabilitySet kCapabilityDerivativeControl = 1ULL << 51;
constexpr CapabilitySet kCapabilityInterpolationFunction = 1ULL << 52;
constexpr CapabilitySet kCapabilityTransformFeedback = 1ULL << 53;
constexpr CapabilitySet kCapabilityGeometryStreams = 1ULL << 54;
constexpr CapabilitySet kCapabilityStorageImageReadWithoutFormat = 1ULL << 55;
constexpr CapabilitySet kCapabilityStorageImageWriteWithoutFormat = 1ULL << 56;
constexpr CapabilitySet kCapabilityMultiViewport = 1ULL << 57;
constexpr CapabilitySet kCapabilitySubgroupDispatch = 1ULL << 58;
constexpr CapabilitySet kCapabilityNamedBarrier = 1ULL << 59;
constexpr CapabilitySet kCapabilityPipeStorage  = 1ULL << 60;
constexpr CapabilitySet kCapabilityGroupNonUniform = 1ULL << 61;
constexpr CapabilitySet kCapabilityGroupNonUniformVote   = 1ULL << 62;
constexpr CapabilitySet kCapabilityGroupNonUniformArithmetic = 1ULL << 63;

// ── Opcode → required capability mapping ────────────────────────────
// Maps each SPIR-V opcode to the set of capabilities it requires.
// Instructions with no special requirement return {kCapabilityShader}.
// Instructions that are always available return an empty set.

/**
 * @brief Returns the set of capabilities required for a given opcode.
 *
 * @param opcode SPIR-V opcode.
 * @return Bitmask of required capabilities. An empty set (0) means no
 *         additional capabilities are needed beyond the target environment.
 */
CapabilitySet GetRequiredCapabilities(spv::Op opcode) noexcept;

// ── Capability analysis results ─────────────────────────────────────

/**
 * @brief Result of analyzing a module's capabilities.
 */
struct CapabilityAnalysis
{
    /**
     * @brief Capabilities declared by OpCapability instructions in the module.
     */
    std::set<spv::Capability> declared;

    /**
     * @brief Capabilities required by instructions in the module that are
     *        missing from the OpCapability instructions.
     */
    std::set<spv::Capability> missing;

    /**
     * @brief Declared capabilities that are not needed by any instruction.
     */
    std::set<spv::Capability> unused;

    /**
     * @brief True if all required capabilities are declared and no declared
     *        capabilities are unused.
     */
    bool is_optimal() const;
};

/**
 * @brief Analyze a module to find required and unused capabilities.
 *
 * Walks all instructions in the module and determines which capabilities
 * are required by the opcodes and operands. Compares against declared
 * OpCapability instructions.
 *
 * @param module The module to analyze.
 * @return CapabilityAnalysis with declared, missing, and unused capabilities.
 */
CapabilityAnalysis AnalyzeCapabilities(const Module& module);

/**
 * @brief Remove unused OpCapability instructions from the module.
 *
 * After calling AnalyzeCapabilities, this removes any declared capability
 * that is not in the module's required set.
 *
 * @param module The module to clean up.
 * @param analysis The analysis result from AnalyzeCapabilities.
 * @return Number of OpCapability instructions removed.
 */
size_t RemoveUnusedCapabilities(Module& module,
                                const CapabilityAnalysis& analysis);

/**
 * @brief Add missing OpCapability instructions to the module.
 *
 * After calling AnalyzeCapabilities, this adds any declared capability
 * that is required by the module's instructions but not yet declared.
 *
 * @param module The module to add capabilities to.
 * @param analysis The analysis result from AnalyzeCapabilities.
 * @return Number of OpCapability instructions added.
 */
size_t AddMissingCapabilities(Module& module,
                              const CapabilityAnalysis& analysis);

/**
 * @brief Get the canonical name for a capability.
 *
 * @param capability The capability enum value.
 * @return Human-readable name (e.g. "Subgroup") or "Unknown".
 */
std::string_view CapabilityName(spv::Capability capability) noexcept;

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_CAPABILITIES_HPP
