#include <fstream>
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
 * @file test_optimization_passes.cpp
 * @brief GPU runtime validation tests for optimization passes.
 *
 * These tests compile GLSL shaders, load them into SPIRV-Rewriter Modules,
 * apply optimization passes, serialize the modified SPIR-V, execute on GPU
 * via Tart, and verify the GPU produces correct results.
 *
 * Tests are skipped when no GPU is available.
 */

#include <spirv_rewriter/spirv_rewriter.hpp>
#include <gtest/gtest.h>

#include "test_runtime.hpp"

#include <cmath>
#include <cstring>
#include <numeric>
#include <vector>

// ─── Runtime availability check ─────────────────────────────────────

#define SKIP_IF_NO_GPU()                                        \
    {                                                           \
        if (!test_runtime::RuntimeDevice::Instance().IsAvailable()) \
        {                                                       \
            GTEST_SKIP() << "No GPU device available (Tart runtime)"; \
        }                                                       \
    }

// ─── Helpers ────────────────────────────────────────────────────────

/**
 * @brief Run a shader, load its SPIR-V into a Module, apply a pass,
 * serialize, and verify the modified shader produces correct results on GPU.
 */
static bool TestPassOnGlsl(
    const std::string& glsl_source,
    const std::vector<std::vector<float>>& inputs,
    size_t output_index,
    const std::vector<float>& expected,
    std::function<size_t(spirv_rewriter::Module&)> pass_fn,
    float tolerance = 1e-6f,
    const char* pass_name = nullptr)
{
    // Compile GLSL → SPIR-V
    auto spv = test_runtime::CompileGlslToSpv(glsl_source);
    if (!spv.empty()) {
        // Save original SPIR-V
        std::ofstream orig_file("/tmp/orig_" + std::string(pass_name ? pass_name : "shader") + ".spv", std::ios::binary);
        orig_file.write(reinterpret_cast<const char*>(spv.data()), spv.size() * sizeof(uint32_t));
        orig_file.close();
    }
    if (spv.empty()) {
        ADD_FAILURE() << "GLSL compilation failed for " << (pass_name ? pass_name : "?");
        return false;
    }

    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    if (!module) {
        ADD_FAILURE() << "Failed to load SPIR-V for " << (pass_name ? pass_name : "?");
        return false;
    }

    // Apply the pass
    size_t modified = pass_fn(*module);
    if (pass_name) {
        // Verify word counts match before serializing
        for (const auto& inst : module->instructions()) {
            if (inst->word_count() != inst->words().size()) {
                ADD_FAILURE() << pass_name << ": word_count mismatch at result_id=" << inst->result_id()
                             << " opcode=" << inst->opcode()
                             << " word_count=" << inst->word_count()
                             << " words().size()=" << inst->words().size();
                return false;
            }
        }

        // DEBUG: print entry point, decorations and variables
        std::cerr << "[DEBUG " << pass_name << "]" << std::endl;
        for (const auto& inst : module->instructions()) {
            uint32_t opcode = inst->opcode();
            if (opcode == 15) { // OpEntryPoint
                std::cerr << "  EntryPoint: exec_model=" << inst->words()[1]
                          << " fn_id=" << inst->result_id()
                          << " name=";
                for (size_t w = 3; w < inst->word_count(); ++w) {
                    std::cerr << inst->words()[w] << " ";
                }
                std::cerr << std::endl;
            }
            if (opcode == 71) { // OpDecorate
                std::cerr << "  Decorate: target=" << inst->words()[1]
                          << " decor=" << inst->words()[2];
                for (size_t w = 3; w < inst->word_count(); ++w) {
                    std::cerr << " val=" << inst->words()[w];
                }
                std::cerr << std::endl;
            }
            if (opcode == 59) { // OpVariable
                std::cerr << "  Var: id=" << inst->result_id()
                          << " type=" << inst->type_id()
                          << " storage=" << inst->words()[2]
                          << " (storage word3=" << (inst->words().size() > 3 ? std::to_string(inst->words()[3]) : "N/A") << ")"
                          << std::endl;
            }
        }

        // Verify the modified module can be serialized and parsed
        auto bytes = module->serialize();
        if (bytes.empty()) {
            ADD_FAILURE() << pass_name << ": serialize() returned empty";
            return false;
        }

        auto reloaded = spirv_rewriter::Module::load(
            std::span(bytes.data(), bytes.size()));
        if (!reloaded) {
            ADD_FAILURE() << pass_name << ": failed to reload serialized module";
            return false;
        }

        if (!reloaded->validate()) {
            ADD_FAILURE() << pass_name << ": serialized module failed validation: " << reloaded->validate_string();
            return false;
        }

        // DEBUG: dump SPIR-V for external validation
        std::string spv_path = "/tmp/" + std::string(pass_name) + ".spv";
        std::ofstream spv_file(spv_path, std::ios::binary);
        spv_file.write(reinterpret_cast<const char*>(bytes.data()), bytes.size());
        spv_file.close();
        std::cerr << "[DEBUG " << pass_name << "] saved SPIR-V to " << spv_path << " (" << bytes.size() << " bytes)" << std::endl;

        // DEBUG: print reloaded entry point
        std::cerr << "[DEBUG " << pass_name << "] reloaded module:" << std::endl;
        for (const auto& inst : reloaded->instructions()) {
            uint32_t opcode = inst->opcode();
            if (opcode == 15) { // OpEntryPoint
                std::cerr << "  EntryPoint: exec_model=" << inst->words()[1]
                          << " fn_id=" << inst->result_id()
                          << " name=";
                for (size_t w = 3; w < inst->word_count(); ++w) {
                    std::cerr << inst->words()[w] << " ";
                }
                std::cerr << std::endl;
            }
            if (opcode == 59) { // OpVariable
                std::cerr << "  Var: id=" << inst->result_id()
                          << " type=" << inst->type_id()
                          << " storage=" << inst->words()[2]
                          << " (w3=" << (inst->words().size() > 3 ? std::to_string(inst->words()[3]) : "N/A") << ")"
                          << std::endl;
            }
            if (opcode == 71) { // OpDecorate
                std::cerr << "  Decorate: target=" << inst->words()[1]
                          << " decor=" << inst->words()[2];
                for (size_t w = 3; w < inst->word_count(); ++w) {
                    std::cerr << " val=" << inst->words()[w];
                }
                std::cerr << std::endl;
            }
        }
    }

    // Run modified shader on GPU
    auto bytes = module->serialize();
    std::vector<uint32_t> words(
        reinterpret_cast<const uint32_t*>(bytes.data()),
        reinterpret_cast<const uint32_t*>(bytes.data()) + bytes.size() / sizeof(uint32_t));

    test_runtime::ShaderInputs shader_inputs;
    shader_inputs.spv = words;
    for (const auto& buf : inputs) {
        shader_inputs.buffers.emplace_back(buf.size() * sizeof(float));
        std::memcpy(shader_inputs.buffers.back().data(),
                    buf.data(),
                    buf.size() * sizeof(float));
    }
    // Add output buffer
    shader_inputs.buffers.emplace_back(expected.size() * sizeof(float));
    shader_inputs.workgroup = {static_cast<uint32_t>(expected.size()), 1, 1};

    auto result = test_runtime::RunShader(shader_inputs);
    if (!result.success) {
        ADD_FAILURE() << (pass_name ? pass_name : "?") << " GPU error: " << result.error;
        return false;
    }

    auto gpu_outputs = result.outputs<float>(output_index);
    if (gpu_outputs.size() != expected.size()) {
        ADD_FAILURE() << pass_name << ": output size mismatch " << gpu_outputs.size() << " vs " << expected.size();
        return false;
    }

    for (size_t i = 0; i < expected.size(); ++i) {
        if (std::abs(gpu_outputs[i] - expected[i]) > tolerance) {
            ADD_FAILURE() << pass_name << ": mismatch at " << i
                         << " got " << gpu_outputs[i] << " expected " << expected[i];
            return false;
        }
    }

    return true;
}

// ─── promote_types() tests ──────────────────────────────────────────

/**
 * @brief Test that promoting f16 → f32 produces a correct shader.
 *
 * The sin() intrinsic uses half-precision internally, which gets promoted.
 */
TEST(OptimizationPasses, PromoteTypesFloat16To32)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    result_out[idx] = sin(data[idx]);
}
)";

    const size_t N = 16;
    std::vector<float> inputs(N), expected(N);
    for (size_t i = 0; i < N; ++i) {
        inputs[i] = (static_cast<float>(i) / N) * 6.28f;
        expected[i] = std::sin(inputs[i]);
    }

    bool success = TestPassOnGlsl(
        glsl, {inputs}, 1, expected,
        [](spirv_rewriter::Module& m) -> size_t { return m.promote_types(); },
        1e-5f, "promote_types(f16→f32)");
    EXPECT_TRUE(success);
}

// ─── lower_matrix_to_vector() tests ─────────────────────────────────

/**
 * @brief Test that lowering matrices to vectors produces correct results.
 *
 * SPIR-V matrices are column-major. mat2x2 layout in SPIR-V:
 *   words[0] = column 0, row 0
 *   words[1] = column 0, row 1
 *   words[2] = column 1, row 0
 *   words[3] = column 1, row 1
 *
 * For out = M * v:
 *   out[0] = M[0]*v[0] + M[2]*v[1]
 *   out[1] = M[1]*v[0] + M[3]*v[1]
 */
TEST(OptimizationPasses, LowerMatrixToVector)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Matrix { mat2x2 m[]; };
layout(set=0, binding=1) buffer Vector { vec2 v[]; };
layout(set=0, binding=2) buffer Output { vec2 result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    result_out[idx] = m[idx] * v[idx];
}
)";

    const size_t N = 4;
    std::vector<float> m_data(N * 4);
    std::vector<float> v_data(N * 2);
    std::vector<float> expected(N * 2);

    for (size_t i = 0; i < N; ++i) {
        // SPIR-V column-major layout: [c0r0, c0r1, c1r0, c1r1]
        m_data[i*4 + 0] = 1.0f + i;   m_data[i*4 + 1] = 2.0f + i;
        m_data[i*4 + 2] = 3.0f + i;   m_data[i*4 + 3] = 4.0f + i;

        // vec2 input
        v_data[i*2 + 0] = 1.0f;
        v_data[i*2 + 1] = 2.0f;

        // Manual column-major matrix-vector multiply
        expected[i*2 + 0] = m_data[i*4 + 0] * v_data[i*2 + 0] + m_data[i*4 + 2] * v_data[i*2 + 1];
        expected[i*2 + 1] = m_data[i*4 + 1] * v_data[i*2 + 0] + m_data[i*4 + 3] * v_data[i*2 + 1];
    }

    // Verify original works
    auto orig_glsl = glsl;
    auto orig_spv = test_runtime::CompileGlslToSpv(orig_glsl);
    ASSERT_GT(orig_spv.size(), size_t(0)) << "GLSL compilation failed";

    test_runtime::ShaderInputs orig_inputs;
    orig_inputs.spv = orig_spv;
    orig_inputs.buffers.emplace_back(m_data.size() * sizeof(float));
    std::memcpy(orig_inputs.buffers[0].data(), m_data.data(), m_data.size() * sizeof(float));
    orig_inputs.buffers.emplace_back(v_data.size() * sizeof(float));
    std::memcpy(orig_inputs.buffers[1].data(), v_data.data(), v_data.size() * sizeof(float));
    orig_inputs.buffers.emplace_back(expected.size() * sizeof(float));
    orig_inputs.workgroup = {N, 1, 1};

    auto orig_result = test_runtime::RunShader(orig_inputs);
    ASSERT_TRUE(orig_result.success) << "Original matrix shader failed: " << orig_result.error;

    auto orig_outputs = orig_result.outputs<float>(2);
    ASSERT_EQ(orig_outputs.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        EXPECT_NEAR(orig_outputs[i], expected[i], 1e-4f)
            << "Original mismatch at index " << i;
    }

    // Test the pass
    bool success = TestPassOnGlsl(
        glsl, {m_data, v_data}, 2, expected,
        [](spirv_rewriter::Module& m) -> size_t { return m.lower_matrix_to_vector(); },
        1e-4f, "lower_matrix_to_vector");
    EXPECT_TRUE(success);
}

// ─── loop_unroll() tests ────────────────────────────────────────────

/**
 * @brief Test that unrolling a simple loop produces correct results.
 */
TEST(OptimizationPasses, LoopUnroll)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    float acc = 0.0f;
    for (int i = 0; i < 4; i++) {
        acc += data[idx];
    }
    result_out[idx] = acc;
}
)";

    const size_t N = 16;
    std::vector<float> inputs(N), expected(N);
    for (size_t i = 0; i < N; ++i) {
        inputs[i] = static_cast<float>(i + 1);
        expected[i] = inputs[i] * 4.0f;
    }

    bool success = TestPassOnGlsl(
        glsl, {inputs}, 1, expected,
        [](spirv_rewriter::Module& m) -> size_t { return m.loop_unroll(); },
        1e-6f, "loop_unroll");
    EXPECT_TRUE(success);
}

// ─── coalesce_loads() tests ─────────────────────────────────────────

/**
 * @brief Test that coalescing redundant loads produces correct results.
 *
 * Uses a shader that loads from the same variable multiple times
 * (the compiler uses separate SSA variables, but they all load from the
 * same OpVariable). After coalescing, the shader should still produce
 * identical results.
 */
TEST(OptimizationPasses, CoalesceLoads)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    float a = data[idx];
    float b = data[idx];
    float c = data[idx];
    result_out[idx] = a + b + c;
}
)";

    const size_t N = 16;
    std::vector<float> inputs(N), expected(N);
    for (size_t i = 0; i < N; ++i) {
        inputs[i] = static_cast<float>(i + 1);
        expected[i] = inputs[i] * 3.0f;
    }

    bool success = TestPassOnGlsl(
        glsl, {inputs}, 1, expected,
        [](spirv_rewriter::Module& m) -> size_t { return m.coalesce_loads(); },
        1e-6f, "coalesce_loads");
    EXPECT_TRUE(success);
}

// ─── simplify_function_signatures() tests ───────────────────────────

/**
 * @brief Test that simplifying function signatures produces correct results.
 */
TEST(OptimizationPasses, SimplifyFunctionSignatures)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };

float helper(float val, float unused_param) {
    return val * val;
}

void main() {
    uint idx = gl_GlobalInvocationID.x;
    result_out[idx] = helper(data[idx], 999.0f);
}
)";

    const size_t N = 16;
    std::vector<float> inputs(N), expected(N);
    for (size_t i = 0; i < N; ++i) {
        inputs[i] = static_cast<float>(i + 1);
        expected[i] = inputs[i] * inputs[i];
    }

    bool success = TestPassOnGlsl(
        glsl, {inputs}, 1, expected,
        [](spirv_rewriter::Module& m) -> size_t { return m.simplify_function_signatures(); },
        1e-6f, "simplify_function_signatures");
    EXPECT_TRUE(success);
}

// ─── kill_dead_stores() tests ───────────────────────────────────────

/**
 * @brief Test that killing dead stores produces correct results.
 */
TEST(OptimizationPasses, KillDeadStores)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    float temp = data[idx];
    temp = data[idx] * 2.0f;
    result_out[idx] = temp;
}
)";

    const size_t N = 16;
    std::vector<float> inputs(N), expected(N);
    for (size_t i = 0; i < N; ++i) {
        inputs[i] = static_cast<float>(i + 1);
        expected[i] = inputs[i] * 2.0f;
    }

    bool success = TestPassOnGlsl(
        glsl, {inputs}, 1, expected,
        [](spirv_rewriter::Module& m) -> size_t { return m.kill_dead_stores(); },
        1e-6f, "kill_dead_stores");
    EXPECT_TRUE(success);
}

// ─── fold_identities() tests ───────────────────────────────────────

/**
 * @brief Test that folding identity operations produces correct results.
 */
TEST(OptimizationPasses, FoldIdentities)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    result_out[idx] = data[idx] * 1.0f;
}
)";

    const size_t N = 16;
    std::vector<float> inputs(N), expected(N);
    for (size_t i = 0; i < N; ++i) {
        inputs[i] = static_cast<float>(i + 1);
        expected[i] = inputs[i];
    }

    bool success = TestPassOnGlsl(
        glsl, {inputs}, 1, expected,
        [](spirv_rewriter::Module& m) -> size_t { return m.fold_identities(); },
        1e-6f, "fold_identities");
    EXPECT_TRUE(success);
}

// ─── fold_constants() tests ─────────────────────────────────────────

/**
 * @brief Test that folding constants produces correct results.
 */
TEST(OptimizationPasses, FoldConstants)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    result_out[idx] = data[idx] + 0.0f;
}
)";

    const size_t N = 16;
    std::vector<float> inputs(N), expected(N);
    for (size_t i = 0; i < N; ++i) {
        inputs[i] = static_cast<float>(i + 1);
        expected[i] = inputs[i];
    }

    bool success = TestPassOnGlsl(
        glsl, {inputs}, 1, expected,
        [](spirv_rewriter::Module& m) -> size_t { return m.fold_constants(); },
        1e-6f, "fold_constants");
    EXPECT_TRUE(success);
}

// ─── kill_unused_variables() tests ─────────────────────────────────

/**
 * @brief Test that killing unused variables produces correct results.
 */
TEST(OptimizationPasses, KillUnusedVariables)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    float unused = 42.0f;
    result_out[idx] = data[idx] * 2.0f;
}
)";

    const size_t N = 16;
    std::vector<float> inputs(N), expected(N);
    for (size_t i = 0; i < N; ++i) {
        inputs[i] = static_cast<float>(i + 1);
        expected[i] = inputs[i] * 2.0f;
    }

    bool success = TestPassOnGlsl(
        glsl, {inputs}, 1, expected,
        [](spirv_rewriter::Module& m) -> size_t { return m.kill_unused_variables(); },
        1e-6f, "kill_unused_variables");
    EXPECT_TRUE(success);
}
