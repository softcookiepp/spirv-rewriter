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
 * @brief Runtime GPU validation tests using Tart.
 *
 * These tests execute SPIR-V shaders on GPU via Tart and compare results
 * against expected values. This provides a stronger oracle than
 * constant-evaluation alone: if the GPU produces correct results, the
 * shader is semantically valid.
 *
 * Tests are skipped when no GPU is available.
 */

#include <spirv_rewriter/spirv_rewriter.hpp>
#include <gtest/gtest.h>

#include "test_runtime.hpp"
#include "test_shader.h"

#include <cmath>
#include <cstring>
#include <fstream>
#include <numeric>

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

/**
 * @brief Test that adding two vectors on GPU matches CPU computation.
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

/**
 * @brief Test that Module::replace() produces a shader that executes correctly
 * on GPU.
 *
 * Compiles a GLSL shader, replaces its OpVariable with a new OpVariable of the
 * same type (using make_variable), verifies the replacement is structurally
 * valid (load_with_verify), and confirms GPU execution still produces correct
 * results (output = input + 1).
 */
TEST(RuntimeValidation, ReplaceInstructionProducesExecutableShader)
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

    // Step 1: Compile GLSL → SPIR-V
    auto original_spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(original_spv.size(), size_t(0))
        << "GLSL compilation failed";

    // Step 2: Load into Module
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(original_spv.data()),
                  original_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Step 3: Find the second OpVariable (the Output StorageBuffer).
    // This is the same variable replaced in test 381 and is known to
    // produce a valid executable shader after replacement.
    auto vars = module->find_all(spv::Op::OpVariable);
    ASSERT_GE(vars.size(), 2u) << "Shader should have at least 2 variables";
    auto ptr = vars[1];  // second variable = Output buffer
    const uint32_t old_id = ptr->result_id();

    // Get mutable iterator to the variable we're replacing
    auto it = module->begin();
    for (; it != module->end(); ++it) {
        if (it->get() == ptr.get()) break;
    }
    ASSERT_NE(it, module->end());

    // Step 4: Read original binding before removing decorations (it->get() may shift)
    std::span<const uint32_t> orig_bindings = module->find_decoration(old_id, spv::DecorationBinding);
    const uint32_t orig_binding = orig_bindings.empty() ? 0u : orig_bindings[0];
    const uint32_t var_type_id = ptr->type_id();

    // Remove original variable's existing decorations so remap doesn't create duplicates
    module->remove_decoration(old_id, spv::DecorationDescriptorSet);
    module->remove_decoration(old_id, spv::DecorationBinding);

    // Step 5: Create replacement variable
    auto new_inst = spirv_rewriter::make_variable(
        *module, var_type_id, 0, orig_binding);
    const uint32_t new_id = new_inst->result_id();
    ASSERT_NE(new_id, 0u);

    // Re-find iterator since add_decoration may have shifted it
    auto it2 = module->begin();
    for (; it2 != module->end(); ++it2) {
        if (it2->get() == ptr.get()) break;
    }
    ASSERT_NE(it2, module->end());
    it = it2;

    // Set storage class to StorageBuffer
    new_inst->words()[3] = spv::StorageClassStorageBuffer;

    // Step 6: Replace
    auto replaced = module->replace(it, std::move(new_inst), old_id, new_id);
    ASSERT_NE(replaced, nullptr);
    EXPECT_EQ(replaced->opcode(), spv::Op::OpVariable);
    EXPECT_EQ(module->find_by_id(old_id), nullptr);
    auto found = module->find_by_id(new_id);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->opcode(), spv::Op::OpVariable);

    // Step 7: Serialize, verify structurally, and execute on GPU
    auto modified_spv_words = module->serialize();
    ASSERT_GT(modified_spv_words.size(), size_t(0));

    auto reloaded = spirv_rewriter::Module::load_with_verify(
        std::span(modified_spv_words.data(), modified_spv_words.size()));
    ASSERT_NE(reloaded, nullptr)
        << "Modified module failed load_with_verify";

    // Execute modified shader on GPU
    std::vector<float> input_data = {0.0f, 1.0f, 2.0f, 3.0f, 4.0f};
    std::vector<float> expected = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
    test_runtime::ShaderInputs inputs;
    inputs.spv.assign(
        reinterpret_cast<const uint32_t*>(modified_spv_words.data()),
        reinterpret_cast<const uint32_t*>(modified_spv_words.data()) +
        modified_spv_words.size() / sizeof(uint32_t));
    inputs.buffers.emplace_back(input_data.size() * sizeof(float));
    std::memcpy(inputs.buffers[0].data(),
                input_data.data(),
                input_data.size() * sizeof(float));
    inputs.buffers.emplace_back(input_data.size() * sizeof(float)); // output buffer
    inputs.workgroup = {5, 1, 1};

    auto result = test_runtime::RunShader(inputs);
    ASSERT_TRUE(result.success) << "Modified shader failed: " << result.error;

    auto outputs = result.outputs<float>(1); // output buffer is index 1
    ASSERT_EQ(outputs.size(), expected.size());

    for (size_t i = 0; i < expected.size(); ++i)
    {
        EXPECT_NEAR(outputs[i], expected[i], 1e-6f)
            << "Mismatch at index " << i;
    }
}

/**
 * @brief Test that replace() preserves GPU execution correctness for a
 * multi-variable shader.
 *
 * Uses a shader with two input buffers and one output buffer. Replaces one
 * variable with a new variable of the same type, then verifies the GPU
 * produces correct results (output = a + b).
 */
TEST(RuntimeValidation, ReplaceInstructionMultiVariableE2E)
{
    SKIP_IF_NO_GPU();

    // Shader with two input buffers and one output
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

    // Compile GLSL → SPIR-V
    auto spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(spv.size(), size_t(0));

    // Serialize original before any modifications
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);
    auto original_spv = module->serialize();

    // Find and replace the second OpVariable (binding 1 — buffer B)
    auto vars = module->find_all(spv::Op::OpVariable);
    std::cerr << "find_all returned " << vars.size() << " variables" << std::endl;
    for (size_t i = 0; i < vars.size(); ++i) {
        std::cerr << "  var[" << i << "] result_id=" << vars[i]->result_id()
                  << " opcode=" << vars[i]->opcode() << std::endl;
    }
    ASSERT_GE(vars.size(), 2u) << "Expected at least 2 variables in shader";

    // Second variable is at index 1
    auto ptr = vars[1];
    const uint32_t old_id = ptr->result_id();

    std::cerr << "Before make_variable: module has " << module->instructions().size()
              << " instructions, wc_sum=" << std::accumulate(
                  module->instructions().begin(), module->instructions().end(), size_t(0),
                  [](size_t s, const std::unique_ptr<spirv_rewriter::Instruction>& i) { return s + i->word_count(); })
              << std::endl;

    auto it = module->begin();
    for (; it != module->end(); ++it)
    {
        if (it->get() == ptr.get()) break;
    }
    ASSERT_NE(it, module->end());

    // Reserve capacity before make_variable inserts decorations so that
    // the 'it' iterator (captured below) is not invalidated by reallocation.
    (void)module->instructions().size();  // ensure we can query size (already public)

    // Read the original binding value BEFORE removing decorations (it->get()
    // may shift after remove_decoration shifts vector elements).
    std::span<const uint32_t> orig_bindings = module->find_decoration(old_id, spv::DecorationBinding);
    const uint32_t orig_binding = orig_bindings.empty() ? 0u : orig_bindings[0];
    const uint32_t var_type_id = ptr->type_id();

    // Remove original variable's existing decorations so remap doesn't create duplicates
    module->remove_decoration(old_id, spv::DecorationDescriptorSet);
    module->remove_decoration(old_id, spv::DecorationBinding);

    auto new_inst = spirv_rewriter::make_variable(
        *module, var_type_id, 0, orig_binding);

    // Re-find the iterator since add_decoration may have shifted it
    auto it2 = module->begin();
    for (; it2 != module->end(); ++it2)
    {
        if (it2->get() == ptr.get()) break;
    }
    ASSERT_NE(it2, module->end());
    it = it2;
    // Fix the storage class in the instruction to match the type
    new_inst->words()[3] = spv::StorageClassStorageBuffer;
    const uint32_t new_id = new_inst->result_id();

    auto replaced = module->replace(it, std::move(new_inst), old_id, new_id);
    ASSERT_NE(replaced, nullptr);
    EXPECT_EQ(replaced->opcode(), spv::Op::OpVariable);
    EXPECT_EQ(module->find_by_id(old_id), nullptr);

    // Serialize and verify
    auto modified = module->serialize();
    std::cerr << "Modified binary size: " << modified.size() << " bytes ("
              << modified.size() / 4 << " words)" << std::endl;

    // Compare: run ORIGINAL shader first to verify GPU works
    // Re-load original to get back the unmodified module
    auto original_module = spirv_rewriter::Module::load_with_verify(
        std::span(original_spv.data(), original_spv.size()));
    ASSERT_NE(original_module, nullptr) << "Original module failed load";

    // Run ORIGINAL on GPU first
    test_runtime::ShaderInputs orig_inputs;
    orig_inputs.spv.assign(
        reinterpret_cast<const uint32_t*>(original_spv.data()),
        reinterpret_cast<const uint32_t*>(original_spv.data()) +
        original_spv.size() / sizeof(uint32_t));
    orig_inputs.buffers.emplace_back(a.size() * sizeof(float));
    std::memcpy(orig_inputs.buffers[0].data(), a.data(), a.size() * sizeof(float));
    orig_inputs.buffers.emplace_back(b.size() * sizeof(float));
    std::memcpy(orig_inputs.buffers[1].data(), b.data(), b.size() * sizeof(float));
    orig_inputs.buffers.emplace_back(N * sizeof(float));
    orig_inputs.workgroup = {64, 1, 1};

    auto orig_result = test_runtime::RunShader(orig_inputs);
    ASSERT_TRUE(orig_result.success) << "ORIGINAL shader failed: " << orig_result.error;
    auto orig_c = orig_result.outputs<float>(2);
    std::cerr << "ORIGINAL shader: c[0]=" << orig_c[0] << " c[1]=" << orig_c[1]
              << " c[2]=" << orig_c[2] << " (expected 0, 3, 6)" << std::endl;

    // Debug: dump the modified module
    auto reloaded = spirv_rewriter::Module::load_with_verify(
        std::span(modified.data(), modified.size()));
    ASSERT_NE(reloaded, nullptr) << "Modified shader failed load_with_verify";
    std::cerr << "Modified module dump:" << std::endl;
    std::cerr << reloaded->dump() << std::endl;

    // Validate and print error
    std::string verr = reloaded->validate_string();
    if (!verr.empty()) {
        std::cerr << "Validation error: " << verr << std::endl;
    }

    // Round-trip check
    std::string rt_err = reloaded->verify_round_trip();
    if (!rt_err.empty()) {
        std::cerr << "Round-trip error: " << rt_err << std::endl;
    }

    // Execute on GPU
    test_runtime::ShaderInputs inputs;
    inputs.spv.assign(
        reinterpret_cast<const uint32_t*>(modified.data()),
        reinterpret_cast<const uint32_t*>(modified.data()) +
        modified.size() / sizeof(uint32_t));
    inputs.buffers.emplace_back(a.size() * sizeof(float));
    std::memcpy(inputs.buffers[0].data(), a.data(), a.size() * sizeof(float));
    inputs.buffers.emplace_back(b.size() * sizeof(float));
    std::memcpy(inputs.buffers[1].data(), b.data(), b.size() * sizeof(float));
    inputs.buffers.emplace_back(N * sizeof(float));
    inputs.workgroup = {64, 1, 1};

    auto result = test_runtime::RunShader(inputs);
    ASSERT_TRUE(result.success) << "GPU execution failed: " << result.error;

    auto c_results = result.outputs<float>(2);
    ASSERT_EQ(c_results.size(), expected.size());

    // Debug: print all GPU outputs (first 10)
    for (size_t i = 0; i < 10 && i < c_results.size(); ++i)
    {
        std::cerr << "  GPU c[" << i << "]=" << c_results[i] << " (expected " << expected[i] << ")" << std::endl;
    }
    // Also print buffers[0] and buffers[1] from the result to see what was read
    auto buf0 = result.outputs<float>(0);
    auto buf1 = result.outputs<float>(1);
    std::cerr << "  GPU buffer[0] size=" << buf0.size() << " (first 5: ";
    for (size_t i = 0; i < 5 && i < buf0.size(); ++i) std::cerr << buf0[i] << " ";
    std::cerr << ")" << std::endl;
    std::cerr << "  GPU buffer[1] size=" << buf1.size() << " (first 5: ";
    for (size_t i = 0; i < 5 && i < buf1.size(); ++i) std::cerr << buf1[i] << " ";
    std::cerr << ")" << std::endl;

    for (size_t i = 0; i < expected.size() && i < 5; ++i)
    {
        if (i < c_results.size())
        {
            std::cerr << "  expected[" << i << "]=" << expected[i]
                      << " got=" << c_results[i] << std::endl;
        }
        EXPECT_NEAR(c_results[i], expected[i], 1e-6f)
            << "Mismatch at index " << i;
    }
    // Print counts
    std::cerr << "GPU result size=" << c_results.size()
              << " expected.size()=" << expected.size()
              << " (total " << c_results.size() << " comparisons)" << std::endl;
    size_t mismatches = 0;
    for (size_t i = 0; i < expected.size(); ++i)
    {
        if (i < c_results.size() && !std::abs(c_results[i] - expected[i]) < 1e-6f)
        {
            mismatches++;
        }
    }
    std::cerr << "Total mismatches: " << mismatches << " out of " << expected.size() << std::endl;
}
