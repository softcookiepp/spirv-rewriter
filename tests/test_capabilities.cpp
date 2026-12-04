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

#include <gtest/gtest.h>
#include <spirv_rewriter/spirv_rewriter_capabilities.hpp>
#include <spirv_rewriter/spirv_rewriter_instruction.hpp>

namespace spirv_rewriter {

// ── Test helper ─────────────────────────────────────────────────────

constexpr CapabilitySet test_or_caps(CapabilitySet a)
{
    return a;
}

constexpr CapabilitySet test_or_caps(CapabilitySet a, CapabilitySet b)
{
    return a | b;
}

template <typename... Ts>
constexpr CapabilitySet test_or_caps(CapabilitySet first, CapabilitySet rest, Ts... more)
{
    return test_or_caps(first | rest, more...);
}

// ── GetRequiredCapabilities tests ───────────────────────────────────

TEST(CapabilityTest, GetRequiredCapabilities_ShaderOps)
{
    // Core shader ops require Shader capability
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpFunction), kCapabilityShader);
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpLoad), kCapabilityShader);
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpStore), kCapabilityShader);
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpVariable), kCapabilityShader);
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpBranch), kCapabilityShader);
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpReturn), kCapabilityShader);
}

TEST(CapabilityTest, GetRequiredCapabilities_NoCapability)
{
    // Instructions with no specific capability requirement return empty set
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpNop), 0u);
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpDecorate), 0u);
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpTypeVoid), 0u);
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpTypeInt), 0u);
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpConstant), 0u);
}

TEST(CapabilityTest, GetRequiredCapabilities_Image)
{
    // Image ops require Shader + ImageBasic
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpImageRead),
              test_or_caps(kCapabilityShader, kCapabilityImageBasic));
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpImageWrite),
              test_or_caps(kCapabilityShader, kCapabilityImageBasic));
    EXPECT_EQ(GetRequiredCapabilities(spv::Op::OpSampledImage),
              test_or_caps(kCapabilityShader, kCapabilityImageBasic));
}

TEST(CapabilityTest, GetRequiredCapabilities_Atomic)
{
    // Atomic ops require Shader + AtomicStorage
    auto caps = GetRequiredCapabilities(spv::Op::OpAtomicLoad);
    EXPECT_EQ(caps, test_or_caps(kCapabilityShader, kCapabilityAtomicStorage));

    caps = GetRequiredCapabilities(spv::Op::OpAtomicStore);
    EXPECT_EQ(caps, test_or_caps(kCapabilityShader, kCapabilityAtomicStorage));

    caps = GetRequiredCapabilities(spv::Op::OpMemoryBarrier);
    EXPECT_EQ(caps, test_or_caps(kCapabilityShader, kCapabilityAtomicStorage));
}

TEST(CapabilityTest, GetRequiredCapabilities_GroupNonUniform)
{
    // GroupNonUniform vote ops
    auto caps = GetRequiredCapabilities(spv::Op::OpGroupNonUniformAll);
    EXPECT_EQ(caps, test_or_caps(kCapabilityShader, kCapabilityGroupNonUniform));

    // GroupNonUniform shuffle
    caps = GetRequiredCapabilities(spv::Op::OpGroupNonUniformShuffle);
    EXPECT_EQ(caps, test_or_caps(kCapabilityShader, kCapabilityGroupNonUniform));

    // GroupNonUniform arithmetic
    caps = GetRequiredCapabilities(spv::Op::OpGroupNonUniformIAdd);
    EXPECT_EQ(caps, test_or_caps(kCapabilityShader, kCapabilityGroupNonUniform,
                            kCapabilityGroupNonUniformArithmetic));
}

TEST(CapabilityTest, GetRequiredCapabilities_GenericPointer)
{
    auto caps = GetRequiredCapabilities(spv::Op::OpGenericCastToPtr);
    EXPECT_EQ(caps, test_or_caps(kCapabilityShader, kCapabilityGenericPointer));
}

TEST(CapabilityTest, GetRequiredCapabilities_Default)
{
    // Unknown instructions default to Shader capability
    EXPECT_EQ(GetRequiredCapabilities(static_cast<spv::Op>(9999)), kCapabilityShader);
}

// ── AnalyzeCapabilities tests ───────────────────────────────────────

TEST(CapabilityTest, AnalyzeCapabilities_NoCaps)
{
    Module module(0x00010500, 0, 1);

    auto analysis = AnalyzeCapabilities(module);

    EXPECT_TRUE(analysis.declared.empty());
    EXPECT_TRUE(analysis.missing.empty());
    EXPECT_TRUE(analysis.unused.empty());
    EXPECT_TRUE(analysis.is_optimal());
}

TEST(CapabilityTest, AnalyzeCapabilities_ShaderOnly)
{
    // Create a minimal module with an OpCapability Shader
    Module module(0x00010500, 0, 3);

    // Add OpCapability Shader
    auto cap_inst = make_capability(module, spv::Capability::CapabilityShader);
    module.insert(module.begin(), std::move(cap_inst));

    // Add an OpTypeVoid (no capability required, just to have a non-capability
    // instruction)
    auto type_void = make_instruction(module, 2, spv::Op::OpTypeVoid);
    module.insert(module.end(), std::move(type_void));

    // Add OpBranch (requires Shader)
    auto branch = make_branch(module, 1);
    module.insert(module.end(), std::move(branch));

    auto analysis = AnalyzeCapabilities(module);

    ASSERT_EQ(analysis.declared.size(), 1u);
    EXPECT_TRUE(analysis.declared.count(spv::Capability::CapabilityShader) > 0);
    EXPECT_TRUE(analysis.missing.empty());
    EXPECT_TRUE(analysis.unused.empty());
    EXPECT_TRUE(analysis.is_optimal());
}

TEST(CapabilityTest, AnalyzeCapabilities_MissingImageBasic)
{
    // Module with Shader declared, but image ops need ImageBasic too
    Module module(0x00010500, 0, 1);

    auto cap_inst = make_capability(module, spv::Capability::CapabilityShader);
    module.insert(module.begin(), std::move(cap_inst));

    // Add OpImageRead (requires Shader + ImageBasic)
    auto img_read = make_instruction(module, 7, spv::Op::OpImageRead);
    img_read->words()[2] = 1;  // result type
    img_read->words()[3] = 2;  // image
    img_read->words()[4] = 3;  // coords
    img_read->words()[5] = 0;  // sampler
    img_read->words()[6] = 0;  // mask
    img_read->words()[7] = 0;  // sampling mode
    module.insert(module.end(), std::move(img_read));

    auto analysis = AnalyzeCapabilities(module);

    // ImageBasic should be missing
    ASSERT_TRUE(analysis.missing.size() > 0);
    EXPECT_TRUE(analysis.missing.count(spv::Capability::CapabilityImageBasic) > 0);
}

// ── RemoveUnusedCapabilities tests ──────────────────────────────────

TEST(CapabilityTest, RemoveUnusedCapabilities_RemovesUnused)
{
    Module module(0x00010500, 0, 1);

    // Add two unused capabilities
    auto cap1 = make_capability(module, spv::Capability::CapabilityMatrix);
    module.insert(module.begin(), std::move(cap1));
    auto cap2 = make_capability(module, spv::Capability::CapabilityGeometry);
    module.insert(module.begin(), std::move(cap2));

    auto analysis = AnalyzeCapabilities(module);

    ASSERT_EQ(analysis.unused.size(), 2u);

    size_t removed = RemoveUnusedCapabilities(module, analysis);
    EXPECT_EQ(removed, 2u);
    EXPECT_TRUE(module.instructions().empty());
}

TEST(CapabilityTest, RemoveUnusedCapabilities_KeepsRequired)
{
    Module module(0x00010500, 0, 5);

    // Add Shader and Matrix capabilities
    auto shader_cap = make_capability(module, spv::Capability::CapabilityShader);
    module.insert(module.begin(), std::move(shader_cap));
    auto matrix_cap = make_capability(module, spv::Capability::CapabilityMatrix);
    module.insert(module.begin(), std::move(matrix_cap));
    auto geometry_cap = make_capability(module, spv::Capability::CapabilityGeometry);
    module.insert(module.begin(), std::move(geometry_cap));

    // Add an OpBranch (requires Shader) so Shader isn't considered unused
    auto branch = make_branch(module, 1);
    module.insert(module.end(), std::move(branch));

    auto analysis = AnalyzeCapabilities(module);
    // Shader is required (by OpBranch), Matrix and Geometry are unused
    EXPECT_TRUE(analysis.missing.empty());
    EXPECT_EQ(analysis.unused.size(), 2u);

    size_t removed = RemoveUnusedCapabilities(module, analysis);
    EXPECT_EQ(removed, 2u);

    // Only the Shader capability should remain
    auto caps = module.find_all(spv::Op::OpCapability);
    ASSERT_EQ(caps.size(), 1u);
    EXPECT_EQ(caps[0]->words()[2], static_cast<uint32_t>(spv::Capability::CapabilityShader));
}

TEST(CapabilityTest, RemoveUnusedCapabilities_NoUnused)
{
    Module module(0x00010500, 0, 1);

    auto analysis = AnalyzeCapabilities(module);
    size_t removed = RemoveUnusedCapabilities(module, analysis);
    EXPECT_EQ(removed, 0u);
}

TEST(CapabilityTest, AddMissingCapabilities_NoMissing)
{
    Module module(0x00010500, 0, 1);

    auto analysis = AnalyzeCapabilities(module);
    size_t added = AddMissingCapabilities(module, analysis);
    EXPECT_EQ(added, 0u);
}

TEST(CapabilityTest, AddMissingCapabilities_AddsMissing)
{
    // Module has Shader declared, but OpImageRead requires ImageBasic too
    Module module(0x00010500, 0, 1);

    auto cap_inst = make_capability(module, spv::Capability::CapabilityShader);
    module.insert(module.begin(), std::move(cap_inst));

    // Add OpImageRead (requires Shader + ImageBasic)
    auto img_read = make_instruction(module, 7, spv::Op::OpImageRead);
    img_read->words()[2] = 1;  // result type
    img_read->words()[3] = 2;  // image
    img_read->words()[4] = 3;  // coords
    img_read->words()[5] = 0;  // sampler
    img_read->words()[6] = 0;  // mask
    img_read->words()[7] = 0;  // sampling mode
    module.insert(module.end(), std::move(img_read));

    auto analysis = AnalyzeCapabilities(module);
    ASSERT_TRUE(analysis.missing.count(spv::Capability::CapabilityImageBasic) > 0);

    size_t added = AddMissingCapabilities(module, analysis);
    EXPECT_EQ(added, 1u);

    // ImageBasic capability should now be present
    auto caps = module.find_all(spv::Op::OpCapability);
    ASSERT_EQ(caps.size(), 2u);
    bool found_image_basic = false;
    for (const auto& cap : caps) {
        if (static_cast<spv::Capability>(cap->words()[2]) ==
            spv::Capability::CapabilityImageBasic) {
            found_image_basic = true;
        }
    }
    EXPECT_TRUE(found_image_basic);
}

TEST(CapabilityTest, AddMissingCapabilities_Multiple)
{
    // Module with only Shader declared; need GroupNonUniform and
    // GenericPointer added
    Module module(0x00010500, 0, 1);

    auto cap = make_capability(module, spv::Capability::CapabilityShader);
    module.insert(module.begin(), std::move(cap));

    // Add OpGroupNonUniformShuffle (requires Shader + GroupNonUniform)
    auto shuffle = make_instruction(module, 5, spv::Op::OpGroupNonUniformShuffle);
    shuffle->words()[2] = 1;  // result type
    shuffle->words()[3] = 2;  // group
    shuffle->words()[4] = 3;  // id
    module.insert(module.end(), std::move(shuffle));

    // Add OpGenericCastToPtr (requires Shader + GenericPointer)
    auto cast = make_instruction(module, 5, spv::Op::OpGenericCastToPtr);
    cast->words()[2] = 4;  // result type
    cast->words()[3] = 5;  // object
    cast->words()[4] = 0;  // control
    module.insert(module.end(), std::move(cast));

    auto analysis = AnalyzeCapabilities(module);
    EXPECT_TRUE(analysis.missing.count(spv::Capability::CapabilityGroupNonUniform) > 0);
    EXPECT_TRUE(analysis.missing.count(spv::Capability::CapabilityGenericPointer) > 0);
    EXPECT_EQ(analysis.missing.size(), size_t(2));

    size_t added = AddMissingCapabilities(module, analysis);
    EXPECT_EQ(added, 2u);

    // Should have 3 capabilities now: Shader + 2 added
    auto caps = module.find_all(spv::Op::OpCapability);
    ASSERT_EQ(caps.size(), 3u);
}

TEST(CapabilityTest, AddMissingCapabilities_PreservesOrder)
{
    // Added capabilities should be inserted at the beginning of the module
    Module module(0x00010500, 0, 5);

    // Add Shader capability
    auto shader_cap = make_capability(module, spv::Capability::CapabilityShader);
    module.insert(module.begin(), std::move(shader_cap));

    // Add a non-capability instruction
    auto func_call = make_instruction(module, 6, spv::Op::OpFunctionCall);
    func_call->words()[2] = 1;  // result type
    func_call->words()[3] = 2;  // function
    module.insert(module.end(), std::move(func_call));

    // Add Matrix capability (unused but present)
    auto matrix_cap = make_capability(module, spv::Capability::CapabilityMatrix);
    module.insert(module.begin(), std::move(matrix_cap));

    // Add an OpImageRead (requires ImageBasic)
    auto img_read = make_instruction(module, 7, spv::Op::OpImageRead);
    img_read->words()[2] = 3;
    img_read->words()[3] = 4;
    img_read->words()[4] = 5;
    img_read->words()[5] = 0;
    img_read->words()[6] = 0;
    img_read->words()[7] = 0;
    module.insert(module.end(), std::move(img_read));

    auto analysis = AnalyzeCapabilities(module);
    EXPECT_TRUE(analysis.missing.count(spv::Capability::CapabilityImageBasic) > 0);

    size_t added = AddMissingCapabilities(module, analysis);
    EXPECT_EQ(added, 1u);

    // First instruction should be the newly added ImageBasic capability
    const auto& insts = module.instructions();
    ASSERT_GT(insts.size(), 0u);
    EXPECT_EQ(insts[0]->opcode(), static_cast<int>(spv::Op::OpCapability));
    EXPECT_EQ(static_cast<spv::Capability>(insts[0]->words()[2]),
              spv::Capability::CapabilityImageBasic);
}

TEST(CapabilityTest, AddMissingCapabilities_AfterRemoveUnused)
{
    // Remove unused then add missing — common cleanup sequence
    Module module(0x00010500, 0, 5);

    // Add Shader (required), Matrix (unused), ImageBasic (will be required)
    auto shader_cap = make_capability(module, spv::Capability::CapabilityShader);
    module.insert(module.begin(), std::move(shader_cap));
    auto matrix_cap = make_capability(module, spv::Capability::CapabilityMatrix);
    module.insert(module.begin(), std::move(matrix_cap));
    auto img_cap = make_capability(module, spv::Capability::CapabilityImageBasic);
    module.insert(module.begin(), std::move(img_cap));

    // Add OpImageRead (requires Shader + ImageBasic)
    auto img_read = make_instruction(module, 7, spv::Op::OpImageRead);
    img_read->words()[2] = 1;
    img_read->words()[3] = 2;
    img_read->words()[4] = 3;
    img_read->words()[5] = 0;
    img_read->words()[6] = 0;
    img_read->words()[7] = 0;
    module.insert(module.end(), std::move(img_read));

    auto analysis = AnalyzeCapabilities(module);
    EXPECT_EQ(analysis.unused.size(), 1u);  // Matrix
    EXPECT_EQ(analysis.missing.size(), 0u);

    // Remove unused
    size_t removed = RemoveUnusedCapabilities(module, analysis);
    EXPECT_EQ(removed, 1u);

    // Add missing (should find none since ImageBasic was already there)
    auto analysis2 = AnalyzeCapabilities(module);
    EXPECT_TRUE(analysis2.missing.empty());
    size_t added = AddMissingCapabilities(module, analysis2);
    EXPECT_EQ(added, 0u);
}

// ── CapabilityName tests ────────────────────────────────────────────

TEST(CapabilityTest, CapabilityName_ReturnsKnownNames)
{
    EXPECT_EQ(CapabilityName(spv::Capability::CapabilityShader), "Shader");
    EXPECT_EQ(CapabilityName(spv::Capability::CapabilityGeometry), "Geometry");
    EXPECT_EQ(CapabilityName(spv::Capability::CapabilityMatrix), "Matrix");
    EXPECT_EQ(CapabilityName(spv::Capability::CapabilityImageBasic), "ImageBasic");
    EXPECT_EQ(CapabilityName(spv::Capability::CapabilityGroupNonUniform), "GroupNonUniform");
    EXPECT_EQ(CapabilityName(spv::Capability::CapabilityGroupNonUniformArithmetic), "GroupNonUniformArithmetic");
}

TEST(CapabilityTest, CapabilityName_Unknown)
{
    EXPECT_EQ(CapabilityName(static_cast<spv::Capability>(999)), "Unknown");
}

} // namespace spirv_rewriter
