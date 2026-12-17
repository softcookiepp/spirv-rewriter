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

#include <spirv_rewriter/spirv_rewriter.hpp>
#include <spirv_rewriter/spirv_rewriter_instruction.hpp>
#include <spirv_rewriter/spirv_rewriter_pass_invert.hpp>

#include <gtest/gtest.h>
#include <spirv/unified1/spirv.hpp>

#include "test_runtime.hpp"

// ─── Runtime availability check ───────────────────────────────────────

/** Skip all tests in this file if no GPU is available. */
#define SKIP_IF_NO_GPU()                                         \
    {                                                            \
        if (!test_runtime::RuntimeDevice::Instance().IsAvailable()) \
        {                                                        \
            GTEST_SKIP() << "No GPU device available (Tart runtime)"; \
        }                                                        \
    }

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

// Helper: scan for invert decoration (74) on a given ID
static bool has_invert_marker(uint32_t id, const std::vector<std::unique_ptr<spirv_rewriter::Instruction>>& instrs)
{
    for (const auto& inst : instrs) {
        if (inst->opcode() == 71 &&  // OpDecorate
            inst->words().size() >= 3 &&
            inst->words()[1] == id &&
            inst->words()[2] == 42) {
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
            inst->words()[2] == 42) {
            if (inst->words()[1] == 11) count_11++;
            if (inst->words()[1] == 12) count_12++;
            if (inst->words()[1] == 13) count_13++;
        }
    }

    EXPECT_EQ(count_11, 1) << "Variable 11 should have exactly 1 invert marker (not " << count_11 << ")";
    EXPECT_EQ(count_12, 1) << "Variable 12 should have exactly 1 invert marker (not " << count_12 << ")";
    EXPECT_EQ(count_13, 1) << "Variable 13 should have exactly 1 invert marker (not " << count_13 << ")";
}

// ─── GPU runtime tests ────────────────────────────────────────────────

/**
 * @brief GPU hardware test: Invert pass preserves shader output.
 *
 * Compiles a GLSL shader with local numeric variables, applies the invert pass
 * (which adds decoration 9999 metadata), executes on GPU, and verifies
 * the output is identical to the unmodified shader.
 */
TEST(PassInvert, Gpu)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    float local = data[idx];
    result_out[idx] = local * 2.0f;
}
)";

    auto spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(spv.size(), size_t(0)) << "GLSL compilation failed";

    // ── Run original on GPU ──────────────────────────────────────────
    auto module_orig = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_orig, nullptr);
    auto original_spv = module_orig->serialize();

    // ── Run modified (invert pass applied) on GPU ────────────────────
    auto module_mod = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_mod, nullptr);
    spirv_rewriter::run_invert_pass(*module_mod);
    auto modified_spv = module_mod->serialize();

    const size_t N = 16;
    std::vector<float> input_data(N);
    for (size_t i = 0; i < N; ++i) {
        input_data[i] = static_cast<float>(i + 1);
    }

    auto run_spv = [&](const std::vector<uint8_t>& spv_bytes) -> std::vector<float> {
        std::vector<uint32_t> words(
            reinterpret_cast<const uint32_t*>(spv_bytes.data()),
            reinterpret_cast<const uint32_t*>(spv_bytes.data()) +
                spv_bytes.size() / sizeof(uint32_t));
        test_runtime::ShaderInputs inputs;
        inputs.spv = words;
        inputs.buffers.emplace_back(input_data.size() * sizeof(float));
        std::memcpy(inputs.buffers[0].data(),
                    input_data.data(),
                    input_data.size() * sizeof(float));
        inputs.buffers.emplace_back(N * sizeof(float));
        inputs.workgroup = {N, 1, 1};
        auto result = test_runtime::RunShader(inputs);
        EXPECT_TRUE(result.success) << "GPU shader failed: " << result.error;
        return result.outputs<float>(1);
    };

    auto orig_outputs = run_spv(original_spv);
    auto mod_outputs  = run_spv(modified_spv);

    ASSERT_EQ(orig_outputs.size(), mod_outputs.size());

    for (size_t i = 0; i < orig_outputs.size(); ++i) {
        EXPECT_NEAR(orig_outputs[i], mod_outputs[i], 1e-6f)
            << "Mismatch at index " << i
            << " (original=" << orig_outputs[i] << ", modified=" << mod_outputs[i] << ")";
    }
}

/**
 * @brief GPU hardware test: Invert pass is idempotent.
 *
 * Applies the invert pass once vs. twice on a shader and verifies GPU output
 * is identical.
 */
TEST(PassInvert, IdempotentGpu)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    float local = data[idx];
    result_out[idx] = local + 1.0f;
}
)";

    auto spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(spv.size(), size_t(0)) << "GLSL compilation failed";

    // Run pass once
    auto module1 = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module1, nullptr);
    spirv_rewriter::run_invert_pass(*module1);
    auto spv_once = module1->serialize();

    // Run pass twice
    auto module2 = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module2, nullptr);
    spirv_rewriter::run_invert_pass(*module2);
    spirv_rewriter::run_invert_pass(*module2);
    auto spv_twice = module2->serialize();

    const size_t N = 16;
    std::vector<float> input_data(N);
    for (size_t i = 0; i < N; ++i) {
        input_data[i] = static_cast<float>(i + 1);
    }

    auto run_spv = [&](const std::vector<uint8_t>& spv_bytes) -> std::vector<float> {
        std::vector<uint32_t> words(
            reinterpret_cast<const uint32_t*>(spv_bytes.data()),
            reinterpret_cast<const uint32_t*>(spv_bytes.data()) +
                spv_bytes.size() / sizeof(uint32_t));
        test_runtime::ShaderInputs inputs;
        inputs.spv = words;
        inputs.buffers.emplace_back(input_data.size() * sizeof(float));
        std::memcpy(inputs.buffers[0].data(),
                    input_data.data(),
                    input_data.size() * sizeof(float));
        inputs.buffers.emplace_back(N * sizeof(float));
        inputs.workgroup = {N, 1, 1};
        auto result = test_runtime::RunShader(inputs);
        EXPECT_TRUE(result.success) << "GPU shader failed: " << result.error;
        return result.outputs<float>(1);
    };

    auto once_outputs = run_spv(spv_once);
    auto twice_outputs = run_spv(spv_twice);

    ASSERT_EQ(once_outputs.size(), twice_outputs.size());

    for (size_t i = 0; i < once_outputs.size(); ++i) {
        EXPECT_NEAR(once_outputs[i], twice_outputs[i], 1e-6f)
            << "Mismatch at index " << i;
    }
}

/**
 * @brief GPU hardware test: Invert pass with Workgroup variables.
 *
 * Compiles a shader with a shared (workgroup) float variable, applies the
 * invert pass, and verifies GPU output is correct.
 */
TEST(PassInvert, WorkgroupVariableGpu)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
shared float acc;
void main() {
    uint idx = gl_GlobalInvocationID.x;
    acc = data[idx];
    acc = acc + acc;
    result_out[idx] = acc;
}
)";

    auto spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(spv.size(), size_t(0)) << "GLSL compilation failed";

    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);
    spirv_rewriter::run_invert_pass(*module);

    auto modified_spv = module->serialize();
    ASSERT_GT(modified_spv.size(), size_t(0));

    auto reloaded = spirv_rewriter::Module::load_with_verify(
        std::span(modified_spv.data(), modified_spv.size()));
    ASSERT_NE(reloaded, nullptr) << "Invert-modified module failed validation: "
                                 << reloaded->validate_string();

    const size_t N = 16;
    std::vector<float> input_data(N), expected(N);
    for (size_t i = 0; i < N; ++i) {
        input_data[i] = static_cast<float>(i + 1);
        expected[i] = input_data[i] + input_data[i];
    }

    test_runtime::ShaderInputs inputs;
    inputs.spv.assign(
        reinterpret_cast<const uint32_t*>(modified_spv.data()),
        reinterpret_cast<const uint32_t*>(modified_spv.data()) +
            modified_spv.size() / sizeof(uint32_t));
    inputs.buffers.emplace_back(input_data.size() * sizeof(float));
    std::memcpy(inputs.buffers[0].data(),
                input_data.data(),
                input_data.size() * sizeof(float));
    inputs.buffers.emplace_back(expected.size() * sizeof(float));
    inputs.workgroup = {N, 1, 1};

    auto result = test_runtime::RunShader(inputs);
    ASSERT_TRUE(result.success) << "GPU shader failed: " << result.error;

    auto outputs = result.outputs<float>(1);
    ASSERT_EQ(outputs.size(), expected.size());

    for (size_t i = 0; i < expected.size(); ++i) {
        EXPECT_NEAR(outputs[i], expected[i], 1e-6f)
            << "Mismatch at index " << i;
    }
}
