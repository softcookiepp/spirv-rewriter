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
 * @file test_modify_vector_width_gpu.cpp
 * @brief GPU runtime validation tests for modify_vector_width().
 *
 * These tests compile GLSL shaders, widen a vec2 type to vec4 via
 * modify_vector_width(), serialize the modified SPIR-V, execute on GPU
 * via Tart, and verify the GPU produces correct results.
 *
 * Tests are skipped when no GPU is available.
 */

#include <spirv_rewriter/spirv_rewriter.hpp>
#include <gtest/gtest.h>

#include "test_runtime.hpp"

#include <cmath>
#include <cstring>
#include <vector>

// ─── Runtime availability check ─────────────────────────────────────

#define SKIP_IF_NO_GPU()                                        \
    {                                                           \
        if (!test_runtime::RuntimeDevice::Instance().IsAvailable()) \
        {                                                       \
            GTEST_SKIP() << "No GPU device available (Tart runtime)"; \
        }                                                       \
    }

// ─── modify_vector_width() GPU tests ───────────────────────────────

/**
 * @brief Test that widening vec2 → vec4 produces a correct shader.
 *
 * Compile a shader where vec2 is used for a local accumulator. After
 * widening, the first two components of vec4 match the original vec2,
 * so acc.x + acc.y is unchanged.
 */
TEST(OptimizationPasses, ModifyVectorWidthWidenVec2ToVec4)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    vec2 acc = vec2(0.0f, 0.0f);
    acc.x = data[idx] * 2.0f;
    acc.y = data[idx] + 1.0f;
    result_out[idx] = acc.x + acc.y;
}
)";

    const size_t N = 16;
    std::vector<float> inputs(N), expected(N);
    for (size_t i = 0; i < N; ++i) {
        inputs[i] = static_cast<float>(i + 1);
        expected[i] = inputs[i] * 2.0f + inputs[i] + 1.0f;
    }

    // Compile and run original.
    auto orig_spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(orig_spv.size(), size_t(0)) << "GLSL compilation failed";

    test_runtime::ShaderInputs orig_inputs;
    orig_inputs.spv = orig_spv;
    orig_inputs.buffers.emplace_back(inputs.size() * sizeof(float));
    std::memcpy(orig_inputs.buffers[0].data(), inputs.data(), inputs.size() * sizeof(float));
    orig_inputs.buffers.emplace_back(expected.size() * sizeof(float));
    orig_inputs.workgroup = {static_cast<uint32_t>(N), 1, 1};

    auto orig_result = test_runtime::RunShader(orig_inputs);
    ASSERT_TRUE(orig_result.success) << "Original shader failed: " << orig_result.error;

    // Load into module and find the vec2 type.
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(orig_spv.data()),
                  orig_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Find OpTypeVector with component_count == 2 (the vec2 type).
    uint32_t vec2_type_id = 0;
    for (const auto& inst : module->instructions()) {
        if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpTypeVector)
            && inst->words().size() >= 4
            && inst->words()[3] == 2u) {
            vec2_type_id = inst->result_id();
            break;
        }
    }
    ASSERT_NE(vec2_type_id, uint32_t(0))
        << "Could not find vec2 type in compiled shader";

    // Widen vec2 → vec4.
    uint32_t new_vec4_id = module->modify_vector_width(vec2_type_id, 4);
    ASSERT_NE(new_vec4_id, uint32_t(0))
        << "modify_vector_width(vec2, 4) returned 0";

    // Debug: print all IDs and their types
    for (const auto& inst : module->instructions()) {
        if (inst->result_id() != 0) {
            printf("  DEBUG: id=%u opcode=%u words[1]=%u words[3]=%u\n",
                   inst->result_id(),
                   inst->opcode(),
                   inst->words().size() >= 2 ? inst->words()[1] : 0,
                   inst->words().size() >= 4 ? inst->words()[3] : 0);
        }
    }
    printf("  DEBUG new_vec4_id=%u, bound=%u\n", new_vec4_id, module->bound());

    // verify: the new ID points to a vec4.
    auto vec4_inst = module->find_by_id(new_vec4_id);
    ASSERT_NE(vec4_inst, nullptr)
        << "New vec4 type ID should exist";
    EXPECT_EQ(vec4_inst->opcode(), static_cast<uint32_t>(spv::Op::OpTypeVector));
    EXPECT_EQ(vec4_inst->words()[3], 4u)
        << "The widened vector should have component count 4";

    // Remove the old vec2 instruction — modify_vector_width inserts the
    // new one but leaves the old vec2 in the module, causing duplicate IDs.
    module->erase_by_id(vec2_type_id);

    // Serialize and run on GPU.
    auto modified_spv = module->serialize();
    ASSERT_FALSE(modified_spv.empty())
        << "serialize() returned empty after modify_vector_width";

    test_runtime::ShaderInputs modified_inputs;
    modified_inputs.spv = std::vector<uint32_t>(
        reinterpret_cast<const uint32_t*>(modified_spv.data()),
        reinterpret_cast<const uint32_t*>(modified_spv.data()) +
        modified_spv.size() / sizeof(uint32_t));
    modified_inputs.buffers.emplace_back(inputs.size() * sizeof(float));
    std::memcpy(modified_inputs.buffers[0].data(), inputs.data(), inputs.size() * sizeof(float));
    modified_inputs.buffers.emplace_back(expected.size() * sizeof(float));
    modified_inputs.workgroup = {static_cast<uint32_t>(N), 1, 1};

    auto modified_result = test_runtime::RunShader(modified_inputs);
    ASSERT_TRUE(modified_result.success)
        << "Modified shader failed: " << modified_result.error;

    auto outputs = modified_result.outputs<float>(1);
    ASSERT_EQ(outputs.size(), expected.size());

    for (size_t i = 0; i < expected.size(); ++i) {
        EXPECT_NEAR(outputs[i], expected[i], 1e-6f)
            << "Mismatch at index " << i;
    }
}

/**
 * @brief Test that widening vec2 → vec4 preserves GPU output for a
 *        shader using vec2 in an array-element computation.
 *
 * The shader uses vec2 to combine two adjacent floats into a pair,
 * then writes the sum. After widening, the vec4 reads 4 floats per
 * element but only the first 2 are used for computation.
 */
TEST(OptimizationPasses, ModifyVectorWidthArrayPairing)
{
    SKIP_IF_NO_GPU();

    // Shader: pair adjacent array elements into vec2, then sum.
    // After widening vec2→vec4, vec4 reads 4 floats (pairing 4 elements)
    // but the first 2 are summed the same way.
    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    vec2 pair = vec2(data[idx * 2], data[idx * 2 + 1]);
    result_out[idx] = pair.x + pair.y;
}
)";

    const size_t N = 8;  // 2*N = 16 floats in input
    std::vector<float> input(2 * N), expected(N);
    for (size_t i = 0; i < 2 * N; ++i) {
        input[i] = static_cast<float>(i + 1);
    }
    for (size_t i = 0; i < N; ++i) {
        expected[i] = input[i * 2] + input[i * 2 + 1];
    }

    // Compile and run original.
    auto orig_spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(orig_spv.size(), size_t(0)) << "GLSL compilation failed";

    test_runtime::ShaderInputs orig_inputs;
    orig_inputs.spv = orig_spv;
    orig_inputs.buffers.emplace_back(input.size() * sizeof(float));
    std::memcpy(orig_inputs.buffers[0].data(), input.data(), input.size() * sizeof(float));
    orig_inputs.buffers.emplace_back(expected.size() * sizeof(float));
    orig_inputs.workgroup = {static_cast<uint32_t>(N), 1, 1};

    auto orig_result = test_runtime::RunShader(orig_inputs);
    ASSERT_TRUE(orig_result.success) << "Original shader failed: " << orig_result.error;

    auto orig_outputs = orig_result.outputs<float>(1);
    ASSERT_EQ(orig_outputs.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        EXPECT_NEAR(orig_outputs[i], expected[i], 1e-6f);
    }

    // Load into module, find vec2 type, widen to vec4.
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(orig_spv.data()),
                  orig_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    uint32_t vec2_type_id = 0;
    for (const auto& inst : module->instructions()) {
        if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpTypeVector)
            && inst->words().size() >= 4
            && inst->words()[3] == 2u) {
            vec2_type_id = inst->result_id();
            break;
        }
    }
    ASSERT_NE(vec2_type_id, uint32_t(0))
        << "Could not find vec2 type";

    uint32_t new_vec4_id = module->modify_vector_width(vec2_type_id, 4);
    ASSERT_NE(new_vec4_id, uint32_t(0))
        << "modify_vector_width failed";

    // Remove the old vec2 instruction.
    module->erase_by_id(vec2_type_id);

    // Serialize and run on GPU.
    auto modified_spv = module->serialize();
    ASSERT_FALSE(modified_spv.empty());

    test_runtime::ShaderInputs modified_inputs;
    modified_inputs.spv = std::vector<uint32_t>(
        reinterpret_cast<const uint32_t*>(modified_spv.data()),
        reinterpret_cast<const uint32_t*>(modified_spv.data()) +
        modified_spv.size() / sizeof(uint32_t));
    modified_inputs.buffers.emplace_back(input.size() * sizeof(float));
    std::memcpy(modified_inputs.buffers[0].data(), input.data(), input.size() * sizeof(float));
    modified_inputs.buffers.emplace_back(expected.size() * sizeof(float));
    modified_inputs.workgroup = {static_cast<uint32_t>(N), 1, 1};

    auto modified_result = test_runtime::RunShader(modified_inputs);
    ASSERT_TRUE(modified_result.success)
        << "Modified shader failed: " << modified_result.error;

    auto outputs = modified_result.outputs<float>(1);
    ASSERT_EQ(outputs.size(), expected.size());
    for (size_t i = 0; i < expected.size(); ++i) {
        EXPECT_NEAR(outputs[i], expected[i], 1e-6f)
            << "Mismatch at index " << i;
    }
}
