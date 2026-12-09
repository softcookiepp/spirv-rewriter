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
 * @file test_pass_invert.cpp
 * @brief Tests for the InvertPass that marks variables for negation.
 */

#include <spirv_rewriter/spirv_rewriter_core.hpp>
#include <spirv_rewriter/spirv_rewriter_instruction.hpp>
#include <spirv_rewriter/spirv_rewriter_pass_invert.hpp>

#include <gtest/gtest.h>
#include <spirv/unified1/spirv.hpp>

namespace {

/**
 * @brief Encode a SPIR-V instruction word.
 */
static inline uint32_t spv_word(uint16_t word_count, uint16_t opcode) noexcept
{
    return (static_cast<uint32_t>(word_count) << 16) | opcode;
}

/**
 * @brief Create a minimal SPIR-V module with variables of various types.
 *
 * Variables tested:
 *   - float (Function) → should get invert marker
 *   - int (Private) → should get invert marker
 *   - vec4<float> (Workgroup) → should get invert marker
 *   - bool (Input) → should NOT get invert marker
 *   - sampler (Function) → should NOT get invert marker (not numeric)
 */
static std::vector<uint32_t> make_module_with_vars()
{
    std::vector<uint32_t> words;
    words.reserve(60);

    // ── Header ────────────────────────────────────────────────────────
    words.resize(5);
    words[0] = 0x07230203u;    // Magic
    words[1] = 0x00010500u;    // Version 1.5
    words[2] = 0x00000000u;    // Generator
    words[3] = 0x00000013u;    // Bound: 19 (max ID 18 + 1)
    words[4] = 0x00000000u;    // Schema

    // ── OpCapability Shader ───────────────────────────────────────────
    words.push_back(spv_word(2, spv::Op::OpCapability));
    words.push_back(0x00000001u);  // Shader

    // ── OpMemoryModel Logical GLSL450 ─────────────────────────────────
    words.push_back(spv_word(3, spv::Op::OpMemoryModel));
    words.push_back(0x00000000u);  // Logical
    words.push_back(0x00000002u);  // GLSL450

    // ── Types ─────────────────────────────────────────────────────────
    // OpTypeFloat %1 = 32
    words.push_back(spv_word(4, spv::Op::OpTypeFloat));
    words.push_back(0x00000001u);  // Result ID: 1
    words.push_back(0x00000020u);  // Bits: 32
    words.push_back(0x00000000u);  // Signedness: 0

    // OpTypeInt %2 = 32 1 (signed)
    words.push_back(spv_word(4, spv::Op::OpTypeInt));
    words.push_back(0x00000002u);  // Result ID: 2
    words.push_back(0x00000020u);  // Bits: 32
    words.push_back(0x00000001u);  // Signedness: 1

    // OpTypeVector %3 = %1 4 (vec4<float>)
    words.push_back(spv_word(4, spv::Op::OpTypeVector));
    words.push_back(0x00000003u);  // Result ID: 3
    words.push_back(0x00000001u);  // Component: %1 (float)
    words.push_back(0x00000004u);  // Component count: 4

    // OpTypeBool %4
    words.push_back(spv_word(2, spv::Op::OpTypeBool));
    words.push_back(0x00000004u);  // Result ID: 4

    // OpTypeSampler %5
    words.push_back(spv_word(2, spv::Op::OpTypeSampler));
    words.push_back(0x00000005u);  // Result ID: 5

    // OpTypePointer %6 = Function %1 (ptr to float)
    words.push_back(spv_word(4, spv::Op::OpTypePointer));
    words.push_back(0x00000006u);  // Result ID: 6
    words.push_back(0x00000007u);  // StorageClass: Function
    words.push_back(0x00000001u);  // Type: %1

    // OpTypePointer %7 = Private %2 (ptr to int)
    words.push_back(spv_word(4, spv::Op::OpTypePointer));
    words.push_back(0x00000007u);  // Result ID: 7
    words.push_back(0x00000006u);  // StorageClass: Private
    words.push_back(0x00000002u);  // Type: %2

    // OpTypePointer %8 = Workgroup %3 (ptr to vec4<float>)
    words.push_back(spv_word(4, spv::Op::OpTypePointer));
    words.push_back(0x00000008u);  // Result ID: 8
    words.push_back(0x00000004u);  // StorageClass: Workgroup
    words.push_back(0x00000003u);  // Type: %3

    // OpTypePointer %9 = Input %4 (ptr to bool)
    words.push_back(spv_word(4, spv::Op::OpTypePointer));
    words.push_back(0x00000009u);  // Result ID: 9
    words.push_back(0x00000001u);  // StorageClass: Input
    words.push_back(0x00000004u);  // Type: %4

    // OpTypePointer %10 = Function %5 (ptr to sampler)
    words.push_back(spv_word(4, spv::Op::OpTypePointer));
    words.push_back(0x0000000Au);  // Result ID: 10
    words.push_back(0x00000007u);  // StorageClass: Function
    words.push_back(0x00000005u);  // Type: %5

    // ── Variables ─────────────────────────────────────────────────────
    // OpVariable %11 = Function %6 (float in function scope)
    words.push_back(spv_word(4, spv::Op::OpVariable));
    words.push_back(0x00000006u);  // Result Type: %6 (ptr to float)
    words.push_back(0x0000000Bu);  // Result ID: 11
    words.push_back(0x00000007u);  // StorageClass: Function

    // OpVariable %12 = Private %7 (int in private scope)
    words.push_back(spv_word(4, spv::Op::OpVariable));
    words.push_back(0x00000007u);  // Result Type: %7 (ptr to int)
    words.push_back(0x0000000Cu);  // Result ID: 12
    words.push_back(0x00000006u);  // StorageClass: Private

    // OpVariable %13 = Workgroup %8 (vec4<float> in workgroup scope)
    words.push_back(spv_word(4, spv::Op::OpVariable));
    words.push_back(0x00000008u);  // Result Type: %8 (ptr to vec4<float>)
    words.push_back(0x0000000Du);  // Result ID: 13
    words.push_back(0x00000004u);  // StorageClass: Workgroup

    return words;
}

// Helper: scan for invert decoration (9999) on a given ID
static bool has_invert_marker(uint32_t id, const std::vector<std::unique_ptr<spirv_rewriter::Instruction>>& instrs)
{
    for (const auto& inst : instrs) {
        if (inst->opcode() == 71 &&  // OpDecorate
            inst->words().size() >= 3 &&
            inst->words()[1] == id &&
            inst->words()[2] == 9999) {
            return true;
        }
    }
    return false;
}

} // namespace

TEST(PassInvert, FunctionFloatGetsInvertMarker)
{
    std::vector<uint32_t> words = make_module_with_vars();
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    spirv_rewriter::run_invert_pass(*module);

    const auto& instrs = module->instructions();
    EXPECT_TRUE(has_invert_marker(11, instrs))
        << "Function-scope float variable (id 11) should have invert marker";
}

TEST(PassInvert, PrivateIntGetsInvertMarker)
{
    std::vector<uint32_t> words = make_module_with_vars();
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    spirv_rewriter::run_invert_pass(*module);

    const auto& instrs = module->instructions();
    EXPECT_TRUE(has_invert_marker(12, instrs))
        << "Private-scope int variable (id 12) should have invert marker";
}

TEST(PassInvert, WorkgroupVec4FloatGetsInvertMarker)
{
    std::vector<uint32_t> words = make_module_with_vars();
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    spirv_rewriter::run_invert_pass(*module);

    const auto& instrs = module->instructions();
    EXPECT_TRUE(has_invert_marker(13, instrs))
        << "Workgroup-scope vec4<float> variable (id 13) should have invert marker";
}

TEST(PassInvert, InputBoolDoesNotGetInvertMarker)
{
    std::vector<uint32_t> words = make_module_with_vars();
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Add an Input bool variable (id 14)
    words.push_back(spv_word(4, spv::Op::OpTypePointer));
    words.push_back(0x0000000Eu);  // Result ID: 14
    words.push_back(0x00000001u);  // StorageClass: Input
    words.push_back(0x00000004u);  // Type: %4 (bool)

    words.push_back(spv_word(4, spv::Op::OpVariable));
    words.push_back(0x0000000Eu);  // Result Type: %14 (ptr to bool)
    words.push_back(0x0000000Fu);  // Result ID: 15
    words.push_back(0x00000001u);  // StorageClass: Input

    module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    spirv_rewriter::run_invert_pass(*module);

    const auto& instrs = module->instructions();
    EXPECT_FALSE(has_invert_marker(15, instrs))
        << "Input-scope bool variable (id 15) should NOT have invert marker";
}

TEST(PassInvert, SamplerDoesNotGetInvertMarker)
{
    std::vector<uint32_t> words = make_module_with_vars();
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Add a sampler variable (id 16) — sampler is not numeric
    words.push_back(spv_word(4, spv::Op::OpTypePointer));
    words.push_back(0x00000010u);  // Result ID: 16
    words.push_back(0x00000007u);  // StorageClass: Function
    words.push_back(0x00000005u);  // Type: %5 (sampler)

    words.push_back(spv_word(4, spv::Op::OpVariable));
    words.push_back(0x00000010u);  // Result Type: %16 (ptr to sampler)
    words.push_back(0x00000011u);  // Result ID: 17
    words.push_back(0x00000007u);  // StorageClass: Function

    module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    spirv_rewriter::run_invert_pass(*module);

    const auto& instrs = module->instructions();
    EXPECT_FALSE(has_invert_marker(17, instrs))
        << "Function-scope sampler variable (id 17) should NOT have invert marker (not numeric)";
}

TEST(PassInvert, Idempotent)
{
    std::vector<uint32_t> words = make_module_with_vars();
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Run twice
    spirv_rewriter::run_invert_pass(*module);
    spirv_rewriter::run_invert_pass(*module);

    // Count invert decorations on each variable
    const auto& instrs = module->instructions();

    int count_11 = 0, count_12 = 0, count_13 = 0;
    for (const auto& inst : instrs) {
        if (inst->opcode() == 71 &&  // OpDecorate
            inst->words().size() >= 3 &&
            inst->words()[2] == 9999) {
            if (inst->words()[1] == 11) count_11++;
            if (inst->words()[1] == 12) count_12++;
            if (inst->words()[1] == 13) count_13++;
        }
    }

    EXPECT_EQ(count_11, 1) << "Variable 11 should have exactly 1 invert marker (not " << count_11 << ")";
    EXPECT_EQ(count_12, 1) << "Variable 12 should have exactly 1 invert marker (not " << count_12 << ")";
    EXPECT_EQ(count_13, 1) << "Variable 13 should have exactly 1 invert marker (not " << count_13 << ")";
}
