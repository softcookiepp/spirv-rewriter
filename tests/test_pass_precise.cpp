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
 * @file test_pass_precise.cpp
 * @brief Tests for the PrecisePass that adds SPIR-V "Precise" decorations.
 */

#include <spirv_rewriter/spirv_rewriter_core.hpp>
#include <spirv_rewriter/spirv_rewriter_pass.hpp>
#include <spirv_rewriter/spirv_rewriter_instruction.hpp>
#include <spirv_rewriter/spirv_rewriter_pass_precise.hpp>

#include <gtest/gtest.h>
#include <spirv/unified1/spirv.hpp>

namespace {

/**
 * @brief Encode a SPIR-V instruction word.
 *
 * SPIR-V stores word_count in the high 16 bits and opcode in the low 16 bits.
 */
static inline uint32_t spv_word(uint16_t word_count, uint16_t opcode) noexcept
{
    return (static_cast<uint32_t>(word_count) << 16) | opcode;
}

/**
 * @brief Create a minimal SPIR-V module with variables in various storage classes.
 *
 * Storage classes tested:
 *   - Function (7) → should get Precise
 *   - Private (6) → should get Precise
 *   - Workgroup (4) → should get Precise
 *   - Input (1) → should NOT get Precise
 */
static std::vector<uint32_t> make_module_with_variables()
{
    std::vector<uint32_t> words;

    // Reserve space for the 5-word header
    words.reserve(50);

    // ── Header (5 words) ──────────────────────────────────────────────
    // SPIR-V header layout:
    //   word 0: magic number = 0x07230203
    //   word 1: version = (major << 16) | (minor << 8)
    //   word 2: generator
    //   word 3: bound
    //   word 4: schema = 0
    words.resize(5);
    words[0] = 0x07230203u;    // Magic number
    words[1] = 0x00010500u;    // Version 1.5
    words[2] = 0x00000000u;    // Generator: 0
    words[3] = 0x0000000Bu;    // Bound: 11
    words[4] = 0x00000000u;    // Schema: 0

    // ── OpCapability Shader ───────────────────────────────────────────
    // Word layout: [wc+opcode, capability]
    // Word count = 2 (wc+count word + capability operand)
    words.push_back(spv_word(2, spv::Op::OpCapability));
    words.push_back(0x00000001u);  // Capability: Shader (value 1)

    // ── OpMemoryModel Logical GLSL450 ─────────────────────────────────
    // Word layout: [wc+opcode, addressing_model, memory_model]
    // Word count = 3 (wc+count word + addressing_model + memory_model)
    words.push_back(spv_word(3, spv::Op::OpMemoryModel));
    words.push_back(0x00000000u);  // AddressingModel: Logical
    words.push_back(0x00000002u);  // MemoryModel: GLSL450

    // ── OpTypeFloat %1 = 32 ──────────────────────────────────────────
    // Word layout: [wc+opcode, result_id, bits, signedness]
    // Word count = 4
    words.push_back(spv_word(4, spv::Op::OpTypeFloat));
    words.push_back(0x00000001u);  // Result ID: 1
    words.push_back(0x00000020u);  // Bits: 32
    words.push_back(0x00000000u);  // Signedness: 0

    // ── OpTypePointer %2 = Function %1 ────────────────────────────────
    // Word layout: [wc+opcode, result_id, storage_class, type]
    // Word count = 4
    words.push_back(spv_word(4, spv::Op::OpTypePointer));
    words.push_back(0x00000002u);  // Result ID: 2
    words.push_back(0x00000007u);  // StorageClass: Function
    words.push_back(0x00000001u);  // Type: %1 (float)

    // ── OpTypePointer %3 = Private %1 ─────────────────────────────────
    words.push_back(spv_word(4, spv::Op::OpTypePointer));
    words.push_back(0x00000003u);  // Result ID: 3
    words.push_back(0x00000006u);  // StorageClass: Private
    words.push_back(0x00000001u);  // Type: %1 (float)

    // ── OpTypePointer %4 = Workgroup %1 ───────────────────────────────
    words.push_back(spv_word(4, spv::Op::OpTypePointer));
    words.push_back(0x00000004u);  // Result ID: 4
    words.push_back(0x00000004u);  // StorageClass: Workgroup
    words.push_back(0x00000001u);  // Type: %1 (float)

    // ── OpTypePointer %5 = Input %1 ───────────────────────────────────
    words.push_back(spv_word(4, spv::Op::OpTypePointer));
    words.push_back(0x00000005u);  // Result ID: 5
    words.push_back(0x00000001u);  // StorageClass: Input
    words.push_back(0x00000001u);  // Type: %1 (float)

    // ── OpVariable %6 = Function %2 ───────────────────────────────────
    // Word layout: [wc+opcode, result_type, result_id, storage_class]
    // Word count = 4
    words.push_back(spv_word(4, spv::Op::OpVariable));
    words.push_back(0x00000006u);  // Result Type: %2
    words.push_back(0x00000007u);  // Result ID: 6
    words.push_back(0x00000007u);  // StorageClass: Function

    // ── OpVariable %7 = Private %3 ────────────────────────────────────
    words.push_back(spv_word(4, spv::Op::OpVariable));
    words.push_back(0x00000007u);  // Result Type: %3
    words.push_back(0x00000006u);  // Result ID: 7
    words.push_back(0x00000006u);  // StorageClass: Private

    // ── OpVariable %8 = Workgroup %4 ──────────────────────────────────
    words.push_back(spv_word(4, spv::Op::OpVariable));
    words.push_back(0x00000008u);  // Result Type: %4
    words.push_back(0x00000008u);  // Result ID: 8
    words.push_back(0x00000004u);  // StorageClass: Workgroup

    // ── OpVariable %9 = Input %5 ──────────────────────────────────────
    words.push_back(spv_word(4, spv::Op::OpVariable));
    words.push_back(0x00000009u);  // Result Type: %5
    words.push_back(0x00000009u);  // Result ID: 9
    words.push_back(0x00000001u);  // StorageClass: Input

    return words;
}

} // namespace

TEST(PassPrecise, FunctionVariableGetsPrecise)
{
    std::vector<uint32_t> words = make_module_with_variables();
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Run the precise pass
    spirv_rewriter::run_precise_pass(*module);

    // Check that the function-scoped variable got the Precise decoration.
    // find_decoration returns a span of size word_count-3; since Precise has
    // no additional operands, the span has size 0 even when the decoration
    // was found. We verify by scanning for the decoration directly.
    bool found = false;
    for (const auto& d : module->find_all(static_cast<spv::Op>(71))) {
        if (d->words().size() >= 3 &&
            d->words()[1] == 6 &&
            d->words()[2] == 52) {
            found = true;
            break;
        }
    }
    EXPECT_TRUE(found)
        << "Function-scoped variable (id 6) should have Precise decoration";
}

TEST(PassPrecise, PrivateVariableGetsPrecise)
{
    std::vector<uint32_t> words = make_module_with_variables();
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Run the precise pass
    spirv_rewriter::run_precise_pass(*module);

    // Check that the private-scoped variable got the Precise decoration
    bool found = false;
    for (const auto& d : module->find_all(static_cast<spv::Op>(71))) {
        if (d->words().size() >= 3 &&
            d->words()[1] == 7 &&
            d->words()[2] == 52) {
            found = true;
            break;
        }
    }
    EXPECT_TRUE(found)
        << "Private-scoped variable (id 7) should have Precise decoration";
}

TEST(PassPrecise, WorkgroupVariableGetsPrecise)
{
    std::vector<uint32_t> words = make_module_with_variables();
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Run the precise pass
    spirv_rewriter::run_precise_pass(*module);

    // Check that the workgroup-scoped variable got the Precise decoration
    bool found = false;
    for (const auto& d : module->find_all(static_cast<spv::Op>(71))) {
        if (d->words().size() >= 3 &&
            d->words()[1] == 8 &&
            d->words()[2] == 52) {
            found = true;
            break;
        }
    }
    EXPECT_TRUE(found)
        << "Workgroup-scoped variable (id 8) should have Precise decoration";
}

TEST(PassPrecise, InputVariableDoesNotGetPrecise)
{
    std::vector<uint32_t> words = make_module_with_variables();
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Run the precise pass
    spirv_rewriter::run_precise_pass(*module);

    // Check that the input-scoped variable does NOT get the Precise decoration
    bool found = false;
    for (const auto& d : module->find_all(static_cast<spv::Op>(71))) {
        if (d->words().size() >= 3 &&
            d->words()[1] == 9 &&
            d->words()[2] == 52) {
            found = true;
            break;
        }
    }
    EXPECT_FALSE(found)
        << "Input-scoped variable (id 9) should NOT have Precise decoration";
}

TEST(PassPrecise, Idempotent)
{
    std::vector<uint32_t> words = make_module_with_variables();
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Run the precise pass twice
    spirv_rewriter::run_precise_pass(*module);
    spirv_rewriter::run_precise_pass(*module);

    // Check that running twice doesn't double-add the decoration
    int count = 0;
    for (const auto& d : module->find_all(static_cast<spv::Op>(71))) {
        if (d->words().size() >= 3 &&
            d->words()[1] == 6 &&
            d->words()[2] == 52) {
            count++;
        }
    }
    EXPECT_EQ(count, 1)
        << "Precise decoration should be idempotent (exactly one, not " << count << ")";
}
