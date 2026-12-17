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
            d->words()[2] == 42) {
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
            d->words()[2] == 42) {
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
            d->words()[2] == 42) {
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
            d->words()[2] == 42) {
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
            d->words()[2] == 42) {
            count++;
        }
    }
    EXPECT_EQ(count, 1)
        << "Precise decoration should be idempotent (exactly one, not " << count << ")";
}

// ─── GPU runtime tests ────────────────────────────────────────────────

/**
 * @brief GPU hardware test: Precise pass with Function-variables.
 *
 * Compiles a shader that writes to a local variable, applies the precise pass,
 * executes on GPU, and verifies correct arithmetic output.
 */
TEST(PassPrecise, FunctionVariableGpu)
{
    SKIP_IF_NO_GPU();

    // Shader with a local (function-scope) variable.
    // The compiler will emit the variable in Function storage class,
    // which the Precise pass decorates.
    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    float local = data[idx];
    local = local * 2.0f;
    result_out[idx] = local;
}
)";

    // Compile GLSL → SPIR-V
    auto spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(spv.size(), size_t(0)) << "GLSL compilation failed";

    // Load and apply precise pass
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    spirv_rewriter::run_precise_pass(*module);

    auto modified_spv = module->serialize();
    ASSERT_GT(modified_spv.size(), size_t(0));

    // Verify the module is valid after the pass
    auto reloaded = spirv_rewriter::Module::load_with_verify(
        std::span(modified_spv.data(), modified_spv.size()));
    ASSERT_NE(reloaded, nullptr) << "Precise-modified module failed validation: "
                                 << reloaded->validate_string();

    // Run on GPU
    const size_t N = 16;
    std::vector<float> input_data(N), expected(N);
    for (size_t i = 0; i < N; ++i) {
        input_data[i] = static_cast<float>(i + 1);
        expected[i] = input_data[i] * 2.0f;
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
    inputs.buffers.emplace_back(expected.size() * sizeof(float)); // output buffer
    inputs.workgroup = {N, 1, 1};

    auto result = test_runtime::RunShader(inputs);
    ASSERT_TRUE(result.success) << "GPU shader failed: " << result.error;

    auto outputs = result.outputs<float>(1); // output buffer is index 1
    ASSERT_EQ(outputs.size(), expected.size());

    for (size_t i = 0; i < expected.size(); ++i) {
        EXPECT_NEAR(outputs[i], expected[i], 1e-6f)
            << "Mismatch at index " << i
            << " (got " << outputs[i] << ", expected " << expected[i] << ")";
    }
}

/**
 * @brief GPU hardware test: Precise pass with Workgroup-variables.
 *
 * Uses a shader with a workgroup-scope variable to verify the precise pass
 * works correctly with shared memory variables on GPU.
 */
TEST(PassPrecise, WorkgroupVariableGpu)
{
    SKIP_IF_NO_GPU();

    // Shader with workgroup-scope accumulation.
    // The workgroup variable will be decorated with Precise.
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

    spirv_rewriter::run_precise_pass(*module);

    auto modified_spv = module->serialize();
    ASSERT_GT(modified_spv.size(), size_t(0));

    auto reloaded = spirv_rewriter::Module::load_with_verify(
        std::span(modified_spv.data(), modified_spv.size()));
    ASSERT_NE(reloaded, nullptr) << "Precise-modified module failed validation: "
                                 << reloaded->validate_string();

    // Run on GPU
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

/**
 * @brief GPU hardware test: Precise pass is idempotent.
 *
 * Verifies that applying the precise pass twice to a shader produces
 * the same GPU output as applying it once.
 */
TEST(PassPrecise, IdempotentGpu)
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

    // ── Run 1: apply pass once ────────────────────────────────────
    auto module1 = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module1, nullptr);
    spirv_rewriter::run_precise_pass(*module1);
    auto spv_once = module1->serialize();

    // ── Run 2: apply pass twice ───────────────────────────────────
    auto module2 = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module2, nullptr);
    spirv_rewriter::run_precise_pass(*module2);
    spirv_rewriter::run_precise_pass(*module2);
    auto spv_twice = module2->serialize();

    // ── Run both on GPU and compare ───────────────────────────────
    const size_t N = 16;
    std::vector<float> input_data(N);
    for (size_t i = 0; i < N; ++i) {
        input_data[i] = static_cast<float>(i + 1);
    }

    // Helper: run a shader from raw SPIR-V bytes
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
            << "Mismatch at index " << i
            << " (once=" << once_outputs[i] << ", twice=" << twice_outputs[i] << ")";
    }
}

/**
 * @brief GPU hardware test: Precise pass doesn't change output for
 * non-precise storage classes (Input/Output/Uniform).
 *
 * Compiles a shader that reads from Input and writes to Output, applies
 * the precise pass, and verifies the GPU output is unchanged.
 */
TEST(PassPrecise, NonPreciseStorageClassGpu)
{
    SKIP_IF_NO_GPU();

    // Shader that uses only Input/Output/StorageBuffer — none of which
    // should receive the Precise decoration.
    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    result_out[idx] = data[idx] * 2.0f;
}
)";

    auto spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(spv.size(), size_t(0)) << "GLSL compilation failed";

    // Run ORIGINAL (no pass) on GPU
    auto module_orig = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_orig, nullptr);
    auto original_spv = module_orig->serialize();

    // Run MODIFIED (precise pass applied) on GPU
    auto module_mod = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_mod, nullptr);
    spirv_rewriter::run_precise_pass(*module_mod);
    auto modified_spv = module_mod->serialize();

    const size_t N = 16;
    std::vector<float> input_data(N);
    for (size_t i = 0; i < N; ++i) {
        input_data[i] = static_cast<float>(i + 1);
    }

    // Helper: run a shader from raw SPIR-V bytes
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
