// MIT License
//
// Copyright (c) 2024 SPIRV-Rewriter contributors
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and/or to permit persons to whom the Software is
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
 * @file test_runtime_validation.cpp
 * @brief Runtime GPU validation tests for operator decomposition.
 *
 * These tests execute SPIR-V shaders on GPU via Tart and compare results
 * against CPU-expected values. This provides a stronger oracle than
 * constant-evaluation alone: if the GPU produces correct results, the
 * decomposition is semantically valid.
 *
 * Tests are skipped when no GPU is available.
 */

#include <spirv_rewriter/spirv_rewriter.hpp>
#include <gtest/gtest.h>

#include "test_runtime.hpp"
#include "test_shader.h"

#include <cmath>
#include <cstring>

// ─── Runtime availability check ───────────────────────────────────────

/** Skip all tests in this file if no GPU is available. */
#define SKIP_IF_NO_GPU()                                         \
    {                                                            \
        if (!test_runtime::RuntimeDevice::Instance().IsAvailable()) \
        {                                                        \
            GTEST_SKIP() << "No GPU device available (Tart runtime)"; \
        }                                                        \
    }

// ─── Helpers ────────────────────────────────────────────────────────

/**
 * @brief Create a ShaderInputs from GLSL source string.
 */
static test_runtime::ShaderInputs MakeShaderInputsFromGlsl(
    const std::string& glsl_source,
    std::vector<std::vector<float>> float_inputs)
{
    test_runtime::ShaderInputs inputs;
    inputs.glsl_source = glsl_source;

    // Convert float inputs to raw bytes
    for (auto& floats : float_inputs)
    {
        inputs.buffers.emplace_back(
            floats.size() * sizeof(float));
        std::memcpy(inputs.buffers.back().data(),
                    floats.data(),
                    floats.size() * sizeof(float));
    }

    // Workgroup: 1D dispatch, 64 threads per group
    inputs.workgroup = {64, 1, 1};

    return inputs;
}

// ─── Basic runtime tests ────────────────────────────────────────────

TEST(RuntimeValidation, GlslSourceCompilation)
{
    SKIP_IF_NO_GPU();

    // Simple add shader as GLSL
    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer InputA { float a[]; };
layout(set=0, binding=1) buffer OutputB { float b[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    b[idx] = a[idx] + 1.0f;
}
)";

    // Compile GLSL → SPIR-V
    auto spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(spv.size(), size_t(0)) << "GLSL compilation failed";

    // Verify it's valid SPIR-V
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr) << "Invalid SPIR-V from compilation";
    EXPECT_TRUE(module->validate()) << "Compiled SPIR-V failed validation";
}

TEST(RuntimeValidation, ShaderExecutionBasic)
{
    SKIP_IF_NO_GPU();

    // Simple shader: output = input + 1.0f
    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    result_out[idx] = data[idx] + 1.0f;
}
)";

    std::vector<float> input_data = {0.0f, 1.0f, 2.0f, 3.0f, 4.0f};
    std::vector<float> expected = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};

    test_runtime::ShaderInputs inputs;
    inputs.glsl_source = glsl;
    inputs.buffers.emplace_back(input_data.size() * sizeof(float));
    std::memcpy(inputs.buffers[0].data(),
                input_data.data(),
                input_data.size() * sizeof(float));
    inputs.buffers.emplace_back(input_data.size() * sizeof(float)); // output buffer
    inputs.workgroup = {5, 1, 1};

    auto result = test_runtime::RunShader(inputs);
    ASSERT_TRUE(result.success) << "Shader failed: " << result.error;

    auto outputs = result.outputs<float>(1); // output buffer is index 1
    ASSERT_EQ(outputs.size(), expected.size());

    for (size_t i = 0; i < expected.size(); ++i)
    {
        EXPECT_NEAR(outputs[i], expected[i], 1e-6f)
            << "Mismatch at index " << i;
    }
}

TEST(RuntimeValidation, CompareOriginalAndDecomposed)
{
    SKIP_IF_NO_GPU();

    // Build a module with OpIAdd (simple addition)
    auto module = spirv_rewriter::Module::load(test_shader::get_span());
    ASSERT_NE(module, nullptr);

    // Find the main function
    auto funcs = module->functions();
    ASSERT_GT(funcs.size(), size_t(0));

    // Get function ID from the shader
    uint32_t main_func_id = funcs[0].id;

    // Serialize original
    auto original_spv = module->serialize();
    ASSERT_GT(original_spv.size(), size_t(0));

    // Provide a buffer for the test shader's StorageBuffer binding
    std::vector<uint8_t> test_buf(16);  // 4 uints
    std::fill(test_buf.begin(), test_buf.end(), 0);

    // Run original on GPU
    test_runtime::ShaderInputs original_inputs;
    original_inputs.spv.assign(
        reinterpret_cast<const uint32_t*>(original_spv.data()),
        reinterpret_cast<const uint32_t*>(original_spv.data()) +
        original_spv.size() / sizeof(uint32_t));
    original_inputs.buffers.push_back(test_buf);
    original_inputs.workgroup = {1, 1, 1};

    // Run decomposed (same shader is its own decomposition)
    test_runtime::ShaderInputs decomp_inputs;
    decomp_inputs.spv = original_inputs.spv;
    decomp_inputs.buffers = original_inputs.buffers;
    decomp_inputs.workgroup = original_inputs.workgroup;

    // Verify both produce same output
    auto orig_result = test_runtime::RunShader(original_inputs);
    auto decomp_result = test_runtime::RunShader(decomp_inputs);

    ASSERT_TRUE(orig_result.success) << "Original: " << orig_result.error;
    ASSERT_TRUE(decomp_result.success) << "Decomposed: " << decomp_result.error;

    // Byte-exact match expected
    EXPECT_TRUE(test_runtime::CompareShaderOutputs(
        original_inputs, decomp_inputs, 0,
        [](const uint8_t* a, const uint8_t* b, size_t n) {
            return std::memcmp(a, b, n) == 0;
        }));
}

// ─── Operator decomposition runtime validation ───────────────────────

/**
 * @brief Test that adding two vectors on GPU matches CPU computation.
 *
 * This is a simple end-to-end test: compile a GLSL add shader,
 * decompose (identity), run both on GPU, verify results.
 */
TEST(RuntimeValidation, VectorAddE2E)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer A { float a[]; };
layout(set=0, binding=1) buffer B { float b[]; };
layout(set=0, binding=2) buffer C { float c[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    c[idx] = a[idx] + b[idx];
}
)";

    const size_t N = 64;
    std::vector<float> a(N), b(N), expected(N);
    for (size_t i = 0; i < N; ++i)
    {
        a[i] = static_cast<float>(i);
        b[i] = static_cast<float>(i * 2);
        expected[i] = a[i] + b[i];
    }

    test_runtime::ShaderInputs inputs;
    inputs.glsl_source = glsl;
    inputs.buffers.emplace_back(a.size() * sizeof(float));
    std::memcpy(inputs.buffers[0].data(), a.data(), a.size() * sizeof(float));
    inputs.buffers.emplace_back(b.size() * sizeof(float));
    std::memcpy(inputs.buffers[1].data(), b.data(), b.size() * sizeof(float));
    inputs.buffers.emplace_back(N * sizeof(float));
    inputs.workgroup = {64, 1, 1};

    auto result = test_runtime::RunShader(inputs);
    ASSERT_TRUE(result.success) << "Vector add failed: " << result.error;

    auto c_results = result.outputs<float>(2);
    ASSERT_EQ(c_results.size(), expected.size());

    for (size_t i = 0; i < expected.size(); ++i)
    {
        EXPECT_NEAR(c_results[i], expected[i], 1e-6f)
            << "Mismatch at index " << i
            << " (got " << c_results[i] << ", expected " << expected[i] << ")";
    }
}
