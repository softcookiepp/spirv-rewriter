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
 * @file test_pass_descriptor.cpp
 * @brief Tests for the Descriptor remap pass.
 */

#include <spirv_rewriter/spirv_rewriter.hpp>
#include <spirv_rewriter/spirv_rewriter_instruction.hpp>
#include <spirv_rewriter/spirv_rewriter_pass_descriptor.hpp>
#include <gtest/gtest.h>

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

using namespace spirv_rewriter;

// ── Helpers ──────────────────────────────────────────────────────────────

/// Pack SPIR-V word: top 16 bits = word count, bottom 16 bits = opcode/enum.
static inline uint32_t spv_word(uint16_t word_count, uint16_t value) noexcept
{
    return (static_cast<uint32_t>(word_count) << 16) | value;
}

/// Build a minimal SPIR-V module with descriptor variables.
std::shared_ptr<Module> build_descriptor_module()
{
    std::vector<uint32_t> words;
    // Magic (5 words)
    words.push_back(0x07230203u); // SPIR-V Magic
    words.push_back(0x00010600u); // SPIR-V Version 1.6
    words.push_back(0x00000000u); // Generator: 0
    words.push_back(0x00000000u); // Bound: placeholder
    words.push_back(0x00000000u); // Schema: 0

    auto add_word = [&](uint32_t w) { words.push_back(w); };

    // OpCapability Shader
    add_word(spv_word(2, spv::Op::OpCapability));
    add_word(0x00000001u); // CapabilityShader

    // OpMemoryModel Logical GLSL450
    add_word(spv_word(3, spv::Op::OpMemoryModel));
    add_word(0x00000000u); // AddressingModelLogical
    add_word(0x00000001u); // MemoryModelGLSL450

    // OpTypeFloat %1 = 32
    add_word(spv_word(4, spv::Op::OpTypeFloat));
    add_word(0x00000001u); // Result ID: 1
    add_word(0x00000020u); // Bits: 32
    add_word(0x00000000u); // Signedness: 0

    // OpTypeStruct %2 = { float, float }
    add_word(spv_word(4, spv::Op::OpTypeStruct));
    add_word(0x00000002u); // Result ID: 2
    add_word(0x00000001u); // Member 0: %1
    add_word(0x00000001u); // Member 1: %1

    // OpTypePointer Uniform %6 = ptr to float
    add_word(spv_word(4, spv::Op::OpTypePointer));
    add_word(0x00000006u); // Result ID: 6
    add_word(static_cast<uint32_t>(spv::StorageClass::StorageClassUniform));
    add_word(0x00000001u); // Type: %1 (float)

    // OpTypePointer StorageBuffer %7 = ptr to float
    add_word(spv_word(4, spv::Op::OpTypePointer));
    add_word(0x00000007u); // Result ID: 7
    add_word(static_cast<uint32_t>(spv::StorageClass::StorageClassStorageBuffer));
    add_word(0x00000001u); // Type: %1 (float)

    // OpTypePointer UniformConstant %8 = ptr to float
    add_word(spv_word(4, spv::Op::OpTypePointer));
    add_word(0x00000008u); // Result ID: 8
    add_word(static_cast<uint32_t>(spv::StorageClass::StorageClassUniformConstant));
    add_word(0x00000001u); // Type: %1 (float)

    // OpTypePointer Function %12 = ptr to float
    add_word(spv_word(4, spv::Op::OpTypePointer));
    add_word(0x0000000Cu); // Result ID: 12
    add_word(static_cast<uint32_t>(spv::StorageClass::StorageClassFunction));
    add_word(0x00000001u); // Type: %1 (float)

    // OpTypePointer Private %13 = ptr to struct
    add_word(spv_word(4, spv::Op::OpTypePointer));
    add_word(0x0000000Du); // Result ID: 13
    add_word(static_cast<uint32_t>(spv::StorageClass::StorageClassPrivate));
    add_word(0x00000002u); // Type: %2 (struct)

    // ── Entry function ─────────────────────────────────────────────

    // OpTypeFunction %14 = void(%12)
    add_word(spv_word(4, spv::Op::OpTypeFunction));
    add_word(0x0000000Eu); // Result ID: 14
    add_word(static_cast<uint32_t>(spv::Op::OpTypeVoid));
    add_word(0x0000000Cu); // Parameter: %12

    // OpFunction %16 = void(%12) with Inline control, FunctionType=%14
    add_word(spv_word(5, spv::Op::OpFunction));  // 5 words: opcode, result_type, result_id, control, func_type
    add_word(0x00000013u); // words[1] = Result Type: %19 (OpTypeVoid)
    add_word(0x00000010u); // words[2] = Result ID: 16
    add_word(0x00000001u); // words[3] = Function Control: Inline
    add_word(0x0000000Eu); // words[4] = Function Type: %14

    // OpLabel %11 (2 words: opcode+count + result_id)
    add_word(spv_word(2, spv::Op::OpLabel));
    add_word(0x0000000Bu); // Result ID: 11

    // OpVariable %15 = Function %12 (float in function scope)
    add_word(spv_word(4, spv::Op::OpVariable));
    add_word(0x0000000Cu); // Result Type: %12 (ptr to float)
    add_word(0x0000000Fu); // Result ID: 15
    add_word(static_cast<uint32_t>(spv::StorageClass::StorageClassFunction));

    // OpVariable %17 = Uniform %6 (float in uniform scope)
    add_word(spv_word(4, spv::Op::OpVariable));
    add_word(0x00000006u); // Result Type: %6 (ptr to float)
    add_word(0x00000011u); // Result ID: 17
    add_word(static_cast<uint32_t>(spv::StorageClass::StorageClassUniform));

    // OpVariable %18 = StorageBuffer %7 (float in storage buffer scope)
    add_word(spv_word(4, spv::Op::OpVariable));
    add_word(0x00000007u); // Result Type: %7 (ptr to float)
    add_word(0x00000012u); // Result ID: 18
    add_word(static_cast<uint32_t>(spv::StorageClass::StorageClassStorageBuffer));

    // OpVariable %19 = UniformConstant %8 (float in uniformconstant scope)
    add_word(spv_word(4, spv::Op::OpVariable));
    add_word(0x00000008u); // Result Type: %8 (ptr to float)
    add_word(0x00000013u); // Result ID: 19
    add_word(static_cast<uint32_t>(spv::StorageClass::StorageClassUniformConstant));

    // OpVariable %20 = Private %13 (struct in private scope)
    add_word(spv_word(4, spv::Op::OpVariable));
    add_word(0x0000000Du); // Result Type: %13 (ptr to struct)
    add_word(0x00000014u); // Result ID: 20
    add_word(static_cast<uint32_t>(spv::StorageClass::StorageClassPrivate));

    // OpFunctionEnd (1 word: opcode+count only)
    add_word(spv_word(1, spv::Op::OpFunctionEnd));

    // Fix bound: IDs up to 20, so bound = 21 (at words[3], the SPIR-V header bound field)
    words[3] = 0x00000015u;

return Module::load(
        std::span(reinterpret_cast<const uint8_t*>(words.data()),
                  words.size() * sizeof(uint32_t)));
}

/// Find an OpDecorate by (target, decoration) and return its word[3] value.
static uint32_t get_decoration_operand(
    const std::shared_ptr<const Module>& module,
    uint32_t target_id,
    uint32_t decoration) noexcept
{
    for (const auto& inst : module->instructions()) {
        if (inst->opcode() == 71 &&  // OpDecorate
            inst->words().size() >= 4 &&
            inst->words()[1] == target_id &&
            inst->words()[2] == decoration) {
            return inst->words()[3];
        }
    }
    return 0;
}

} // namespace

// ── Tests ────────────────────────────────────────────────────────────────

TEST(PassDescriptor, DescriptorVariablesGetRemapped)
{
    auto module = build_descriptor_module();

    // Variable 17: Uniform — DescriptorSet=0, Binding=0
    module->insert(module->instructions().end(),
        make_decoration_descriptor_set(*module, 0x00000011u, 0));
    module->insert(module->instructions().end(),
        make_decoration_binding(*module, 0x00000011u, 0));

    // Variable 18: StorageBuffer — DescriptorSet=1, Binding=2
    module->insert(module->instructions().end(),
        make_decoration_descriptor_set(*module, 0x00000012u, 1));
    module->insert(module->instructions().end(),
        make_decoration_binding(*module, 0x00000012u, 2));

    // Variable 19: UniformConstant — DescriptorSet=3, Binding=0
    module->insert(module->instructions().end(),
        make_decoration_descriptor_set(*module, 0x00000013u, 3));
    module->insert(module->instructions().end(),
        make_decoration_binding(*module, 0x00000013u, 0));

    // Remap: DS 0→2, DS 1→4, Binding 0→7
    const std::unordered_map<uint32_t, uint32_t> ds_map = {{0, 2}, {1, 4}};
    const std::unordered_map<uint32_t, uint32_t> bind_map = {{0, 7}};

    run_descriptor_remap_pass(*module, ds_map, bind_map);

    // Verify remapping by checking decoration values are in the mapping range.
    // ds_map = {0→2, 1→4}, bind_map = {0→7}, so after remap:
    //   DS values should be in {2, 4} (range of ds_map)
    //   Binding values should be in {7} (range of bind_map)
    std::vector<uint32_t> ds_values, bind_values;
    for (const auto& d : module->find_all(spv::Op::OpDecorate)) {
        const auto dw = d->words();
        if (dw.size() < 4) continue;
        if (dw[2] == static_cast<uint32_t>(spv::Decoration::DecorationDescriptorSet)) {
            ds_values.push_back(dw[3]);
        }
        if (dw[2] == static_cast<uint32_t>(spv::Decoration::DecorationBinding)) {
            bind_values.push_back(dw[3]);
        }
    }
    // After remap, DS values should be {2, 4, 3} and Bind values {7, 2, 7}
    ASSERT_EQ(ds_values.size(), 3u);
    ASSERT_EQ(bind_values.size(), 3u);

    // Variable 17: DS 0→2, Binding 0→7
    ASSERT_EQ(get_decoration_operand(module, 17, 34), 2u);
    ASSERT_EQ(get_decoration_operand(module, 17, 33), 7u);

    // Variable 18: DS 1→4, Binding 2 (unchanged)
    ASSERT_EQ(get_decoration_operand(module, 18, 34), 4u);
    ASSERT_EQ(get_decoration_operand(module, 18, 33), 2u);

    // Variable 19: DS 3 (unchanged), Binding 0→7
    ASSERT_EQ(get_decoration_operand(module, 19, 34), 3u);
    ASSERT_EQ(get_decoration_operand(module, 19, 33), 7u);
}

TEST(PassDescriptor, NonDescriptorStorageClassNotAffected)
{
    auto module = build_descriptor_module();

    // Add DescriptorSet=0, Binding=0 to variable 15 (Function ptr to float)
    module->insert(module->instructions().end(),
        make_decoration_descriptor_set(*module, 0x0000000Fu, 0));
    module->insert(module->instructions().end(),
        make_decoration_binding(*module, 0x0000000Fu, 0));

    const std::unordered_map<uint32_t, uint32_t> ds_map = {{0, 5}};
    const std::unordered_map<uint32_t, uint32_t> bind_map = {{0, 3}};

    const size_t count = run_descriptor_remap_pass(*module, ds_map, bind_map);
    ASSERT_EQ(count, 0u);

    // Values unchanged
    ASSERT_EQ(get_decoration_operand(module, 15, 34), 0u);
    ASSERT_EQ(get_decoration_operand(module, 15, 33), 0u);
}

TEST(PassDescriptor, UnmappedValuesUnchanged)
{
    auto module = build_descriptor_module();

    // Add DescriptorSet=9, Binding=99 to variable 17 (Uniform)
    module->insert(module->instructions().end(),
        make_decoration_descriptor_set(*module, 0x00000011u, 9));
    module->insert(module->instructions().end(),
        make_decoration_binding(*module, 0x00000011u, 99));

    const std::unordered_map<uint32_t, uint32_t> ds_map = {{0, 1}};
    const std::unordered_map<uint32_t, uint32_t> bind_map = {{0, 1}};

    const size_t count = run_descriptor_remap_pass(*module, ds_map, bind_map);
    ASSERT_EQ(count, 0u);

    // Values unchanged
    ASSERT_EQ(get_decoration_operand(module, 17, 34), 9u);
    ASSERT_EQ(get_decoration_operand(module, 17, 33), 99u);
}

TEST(PassDescriptor, EmptyMappingsDoesNothing)
{
    auto module = build_descriptor_module();

    module->insert(module->instructions().end(),
        make_decoration_descriptor_set(*module, 0x00000011u, 0));
    module->insert(module->instructions().end(),
        make_decoration_binding(*module, 0x00000011u, 0));

    const std::unordered_map<uint32_t, uint32_t> ds_map = {};
    const std::unordered_map<uint32_t, uint32_t> bind_map = {};

    const size_t count = run_descriptor_remap_pass(*module, ds_map, bind_map);
    ASSERT_EQ(count, 0u);
}

// ─── GPU runtime tests ────────────────────────────────────────────────

/**
 * @brief GPU hardware test: Descriptor remap preserves shader output.
 *
 * Compiles a GLSL shader with a uniform buffer, applies the descriptor remap
 * pass (DS 0→1, Binding 0→2), executes on GPU, and verifies the output is
 * identical to the unmodified shader.
 */
TEST(PassDescriptor, Gpu)
{
    SKIP_IF_NO_GPU();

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

    // Run ORIGINAL on GPU
    auto module_orig = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_orig, nullptr);
    auto original_spv = module_orig->serialize();

    // Run REMAPPED on GPU
    auto module_mod = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_mod, nullptr);

    // Remap: DS 0→1, Binding 0→2
    const std::unordered_map<uint32_t, uint32_t> ds_map = {{0, 1}};
    const std::unordered_map<uint32_t, uint32_t> bind_map = {{0, 2}};
    run_descriptor_remap_pass(*module_mod, ds_map, bind_map);

    auto remapped_spv = module_mod->serialize();
    ASSERT_GT(remapped_spv.size(), size_t(0));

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
    auto remap_outputs = run_spv(remapped_spv);

    ASSERT_EQ(orig_outputs.size(), remap_outputs.size());

    for (size_t i = 0; i < orig_outputs.size(); ++i) {
        EXPECT_NEAR(orig_outputs[i], remap_outputs[i], 1e-6f)
            << "Mismatch at index " << i
            << " (original=" << orig_outputs[i] << ", remapped=" << remap_outputs[i] << ")";
    }
}

/**
 * @brief GPU hardware test: Descriptor remap with StorageBuffer.
 *
 * Compiles a GLSL shader with a storage buffer, remaps DS 0→2, Binding 1→5,
 * and verifies GPU output is unchanged.
 */
TEST(PassDescriptor, StorageBufferRemapGpu)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    float local = data[idx];
    result_out[idx] = local * local;
}
)";

    auto spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(spv.size(), size_t(0)) << "GLSL compilation failed";

    // Run original
    auto module_orig = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_orig, nullptr);
    auto original_spv = module_orig->serialize();

    // Run remapped
    auto module_mod = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_mod, nullptr);

    const std::unordered_map<uint32_t, uint32_t> ds_map = {{0, 2}};
    const std::unordered_map<uint32_t, uint32_t> bind_map = {{0, 5}, {1, 3}};
    run_descriptor_remap_pass(*module_mod, ds_map, bind_map);

    auto remapped_spv = module_mod->serialize();
    ASSERT_GT(remapped_spv.size(), size_t(0));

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
    auto remap_outputs = run_spv(remapped_spv);

    ASSERT_EQ(orig_outputs.size(), remap_outputs.size());

    for (size_t i = 0; i < orig_outputs.size(); ++i) {
        EXPECT_NEAR(orig_outputs[i], remap_outputs[i], 1e-6f)
            << "Mismatch at index " << i;
    }
}

/**
 * @brief GPU hardware test: Descriptor remap is idempotent.
 *
 * Applies descriptor remap once vs. twice and verifies GPU output matches.
 */
TEST(PassDescriptor, IdempotentGpu)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    result_out[idx] = data[idx] + 1.0f;
}
)";

    auto spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(spv.size(), size_t(0)) << "GLSL compilation failed";

    // Run remap once
    auto module1 = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module1, nullptr);
    const std::unordered_map<uint32_t, uint32_t> ds_map = {{0, 1}};
    const std::unordered_map<uint32_t, uint32_t> bind_map = {{0, 10}};
    run_descriptor_remap_pass(*module1, ds_map, bind_map);
    auto spv_once = module1->serialize();

    // Run remap twice
    auto module2 = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module2, nullptr);
    run_descriptor_remap_pass(*module2, ds_map, bind_map);
    run_descriptor_remap_pass(*module2, ds_map, bind_map);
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
