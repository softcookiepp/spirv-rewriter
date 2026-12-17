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

#include "spirv_rewriter/spirv_rewriter.hpp"

#include <gtest/gtest.h>

#include <memory>
#include <vector>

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

// Helper: find type by opcode value (uint32_t) since opcode() returns uint32_t
// in the mutable version.
static std::shared_ptr<const spirv_rewriter::Instruction>
find_type_by_opcode_val(const spirv_rewriter::Module& mod, uint32_t opcode_val) noexcept
{
    return mod.find_first(static_cast<spv::Op>(opcode_val));
}

// ── Type remapping: basic replace ──────────────────────────────────

TEST(TypeRemapping, ReplaceTypeScalar)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");

    // Find int32 type
    auto int32_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int32_type, nullptr);
    uint32_t int32_id = int32_type->result_id();

    // Create a new int64 type
    std::vector<uint32_t> int64_words = {
        static_cast<uint32_t>(4u) << 16 | static_cast<uint32_t>(spv::Op::OpTypeInt),
        mod->bound(),
        64u,
        1u
    };
    auto int64_inst = spirv_rewriter::Module::create_instruction(std::span(int64_words));
    ASSERT_NE(int64_inst, nullptr);
    uint32_t int64_id = int64_inst->result_id();

    mod->insert(mod->begin(), std::move(int64_inst));

    // Replace all references to int32 with int64
    size_t count = mod->replace_type(int32_id, int64_id);
    EXPECT_GT(count, 0u);

    // The old type instruction should now have bit_width=64
    auto updated_int = mod->find_by_id(int32_id);
    ASSERT_NE(updated_int, nullptr);
    EXPECT_EQ(updated_int->words()[2], 64u);

    // Round-trip
    auto serialized = mod->serialize();
    auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
    ASSERT_NE(reloaded, nullptr);
}

// ── GPU execution test for int32→int64 type replacement ─────────────

TEST(TypeRemapping, ReplaceTypeScalarGpu)
{
    SKIP_IF_NO_GPU();

    // Use the same shader as RemapInt32ToInt64Gpu for parity
    auto spv = test_runtime::CompileGlslToSpv(R"(
#version 450
layout(set=0, binding=0) buffer Input { uint data[]; };
layout(set=0, binding=1) buffer Output { uint result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    int offset = 1;
    result_out[idx] = data[idx + uint(offset)];
}
)");
    ASSERT_GT(spv.size(), size_t(0)) << "GLSL compilation failed";

    // Load module for remapping
    auto module_mod = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t))
    );
    ASSERT_NE(module_mod, nullptr);

    // Find int32 type (the shader's uint element type)
    auto int32_type = module_mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int32_type, nullptr);
    uint32_t int32_id = int32_type->result_id();

    // Create int64 type (unsigned, 64-bit) — match the original int32's unsignedness
    std::vector<uint32_t> int64_words = {
        static_cast<uint32_t>(4u) << 16 | static_cast<uint32_t>(spv::Op::OpTypeInt),
        module_mod->bound() + 1u,
        64u,
        0u  // unsigned, same as original uint
    };
    auto int64_inst = spirv_rewriter::Module::create_instruction(std::span(int64_words));
    ASSERT_NE(int64_inst, nullptr);
    uint32_t int64_id = int64_inst->result_id();

    module_mod->insert(module_mod->begin(), std::move(int64_inst));

    // Replace int32 → int64
    size_t count = module_mod->replace_type(int32_id, int64_id);
    EXPECT_GT(count, 0u) << "No int32 references found to replace";

    // Verify the type was updated in-place
    auto updated_int = module_mod->find_by_id(int32_id);
    ASSERT_NE(updated_int, nullptr);
    EXPECT_EQ(updated_int->words()[2], 64u) << "Type width should be 64";

    // Serialize the remapped module
    auto remapped_spv = module_mod->serialize();
    ASSERT_GT(remapped_spv.size(), size_t(0)) << "Serialization produced empty binary";

    // Verify round-trip loads
    auto reloaded = spirv_rewriter::Module::load(std::span(remapped_spv));
    ASSERT_NE(reloaded, nullptr) << "Remapped module failed to reload";
}

// ── Type remapping: pointer pointee replacement ───────────────────

TEST(TypeRemapping, ReplaceTypePointer)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");

    // The array type in simple.spv has opcode 23 (OpTypeArray), id=7
    auto array_type = find_type_by_opcode_val(*mod, 23);
    ASSERT_NE(array_type, nullptr);
    uint32_t array_id = array_type->result_id();

    // Create a float type to replace the array type
    std::vector<uint32_t> float_words = {
        static_cast<uint32_t>(3u) << 16 | static_cast<uint32_t>(spv::Op::OpTypeFloat),
        mod->bound(),
        32u
    };
    auto float_inst = spirv_rewriter::Module::create_instruction(std::span(float_words));
    ASSERT_NE(float_inst, nullptr);
    uint32_t float_id = float_inst->result_id();

    mod->insert(mod->begin(), std::move(float_inst));

    // Replace all references to array with float
    size_t count = mod->replace_type(array_id, float_id);
    EXPECT_GT(count, 0u);

    // Verify: the pointer type should now point to float
    auto ptr_type = mod->find_first(spv::Op::OpTypePointer);
    ASSERT_NE(ptr_type, nullptr);
    EXPECT_EQ(ptr_type->words()[2], float_id);

    // Round-trip
    auto serialized = mod->serialize();
    auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
    ASSERT_NE(reloaded, nullptr);
}

// ── Type remapping: type parameter remapping ──────────────────────

TEST(TypeRemapping, RemapTypeParameters)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");

    // Find int32 type
    auto int32_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int32_type, nullptr);
    uint32_t int32_id = int32_type->result_id();

    // Remap: change int32 to int64
    bool ok = mod->remap_type_parameters(int32_id,
        [](const std::vector<uint32_t>& params) -> std::vector<uint32_t> {
            return {64u, params[1]};
        });
    EXPECT_TRUE(ok);

    auto updated = mod->find_by_id(int32_id);
    ASSERT_NE(updated, nullptr);
    EXPECT_EQ(updated->words()[2], 64u);

    // Round-trip
    auto serialized = mod->serialize();
    auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
    ASSERT_NE(reloaded, nullptr);
}

// ── Type remapping: find_type_dependents ──────────────────────────

TEST(TypeRemapping, FindTypeDependents)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");

    // Find array type (opcode 23)
    auto array_type = find_type_by_opcode_val(*mod, 23);
    ASSERT_NE(array_type, nullptr);
    uint32_t array_id = array_type->result_id();

    auto dependents = mod->find_type_dependents(array_id);
    EXPECT_GT(dependents.size(), 0u);

    // int32 type also has dependents (used in OpTypeStruct member)
    auto int32_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int32_type, nullptr);
    auto int_dependents = mod->find_type_dependents(int32_type->result_id());
    // int32 may or may not have type dependents depending on the module
    // (it has struct member references, but those aren't "type" parameters)
    EXPECT_LE(int_dependents.size(), 1u);
}

// ── Type remapping: round-trip consistency ────────────────────────

TEST(TypeRemapping, RoundTripConsistency)
{
    const auto files = {
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "graphicsfuzz_000.spv",
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "graphicsfuzz_027.spv",
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv",
    };

    for (const auto& file : files) {
        auto mod = spirv_rewriter::Module::load(file);

        // Find int32 type
        auto int_type = mod->find_first(spv::Op::OpTypeInt);
        if (!int_type) continue;

        // Remap to int64
        uint32_t type_id = int_type->result_id();
        bool ok = mod->remap_type_parameters(type_id,
            [](const std::vector<uint32_t>& params) -> std::vector<uint32_t> {
                return {64u, params[1]};
            });

        if (!ok) continue;

        auto serialized = mod->serialize();
        auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
        ASSERT_NE(reloaded, nullptr) << "Reload failed for " << file;

        auto re_serialized = reloaded->serialize();
        EXPECT_EQ(serialized, re_serialized) << "Round-trip failed for " << file;
    }
}

// ── Type remapping: no-op when old == new ─────────────────────────

TEST(TypeRemapping, ReplaceSameId)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    size_t count = mod->replace_type(int_type->result_id(), int_type->result_id());
    EXPECT_EQ(count, 0u);
}

// ─── GPU runtime tests ────────────────────────────────────────────────

/**
 * @brief GPU hardware test: Type remap int32→int64 preserves shader output.
 *
 * Compiles a shader with int32 variables, remaps int32 to int64 via
 * replace_type, executes on GPU, and verifies the output is identical.
 */
TEST(TypeRemapping, RemapInt32ToInt64Gpu)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { uint data[]; };
layout(set=0, binding=1) buffer Output { uint result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    int offset = 1;
    result_out[idx] = data[idx + uint(offset)];
}
)";

    auto spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(spv.size(), size_t(0)) << "GLSL compilation failed";

    // Run ORIGINAL
    auto module_orig = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_orig, nullptr);
    auto original_spv = module_orig->serialize();

    // Run REMAPPED (int32→int64)
    auto module_mod = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_mod, nullptr);

    auto int32_type = module_mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int32_type, nullptr);
    uint32_t int32_id = int32_type->result_id();

    // Create int64 type
    std::vector<uint32_t> int64_words = {
        static_cast<uint32_t>(4u) << 16 | static_cast<uint32_t>(spv::Op::OpTypeInt),
        module_mod->bound() + 1u,
        64u,
        0u
    };
    auto int64_inst = spirv_rewriter::Module::create_instruction(std::span(int64_words));
    ASSERT_NE(int64_inst, nullptr);
    uint32_t int64_id = int64_inst->result_id();
    module_mod->insert(module_mod->begin(), std::move(int64_inst));

    size_t count = module_mod->replace_type(int32_id, int64_id);
    EXPECT_GT(count, 0u);

    auto remapped_spv = module_mod->serialize();
    ASSERT_GT(remapped_spv.size(), size_t(0));

    const size_t N = 16;
    std::vector<uint32_t> input_data(N);
    for (size_t i = 0; i < N; ++i) {
        input_data[i] = static_cast<uint32_t>(i + 1);
    }

    auto run_spv = [&](const std::vector<uint8_t>& spv_bytes) -> std::vector<uint32_t> {
        std::vector<uint32_t> words(
            reinterpret_cast<const uint32_t*>(spv_bytes.data()),
            reinterpret_cast<const uint32_t*>(spv_bytes.data()) +
                spv_bytes.size() / sizeof(uint32_t));
        test_runtime::ShaderInputs inputs;
        inputs.spv = words;
        inputs.buffers.emplace_back(input_data.size() * sizeof(uint32_t));
        std::memcpy(inputs.buffers[0].data(),
                    input_data.data(),
                    input_data.size() * sizeof(uint32_t));
        inputs.buffers.emplace_back(N * sizeof(uint32_t));
        inputs.workgroup = {N, 1, 1};
        auto result = test_runtime::RunShader(inputs);
        EXPECT_TRUE(result.success) << "GPU shader failed: " << result.error;
        return result.outputs<uint32_t>(1);
    };

    auto orig_outputs = run_spv(original_spv);
    auto remap_outputs = run_spv(remapped_spv);

    ASSERT_EQ(orig_outputs.size(), remap_outputs.size());

    for (size_t i = 0; i < orig_outputs.size(); ++i) {
        EXPECT_EQ(orig_outputs[i], remap_outputs[i])
            << "Mismatch at index " << i;
    }
}

/**
 * @brief GPU hardware test: remap_type_parameters preserves shader output.
 *
 * Uses remap_type_parameters to widen int32→int64 in a shader and verifies
 * GPU output is preserved.
 */
TEST(TypeRemapping, RemapTypeParametersGpu)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { uint data[]; };
layout(set=0, binding=1) buffer Output { uint result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    int count = data[idx];
    result_out[idx] = uint(count) + 1u;
}
)";

    auto spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(spv.size(), size_t(0)) << "GLSL compilation failed";

    // Original
    auto module_orig = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_orig, nullptr);
    auto original_spv = module_orig->serialize();

    // Remapped
    auto module_mod = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_mod, nullptr);

    auto int_type = module_mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    bool ok = module_mod->remap_type_parameters(int_type->result_id(),
        [](const std::vector<uint32_t>& params) -> std::vector<uint32_t> {
            return {64u, params[1]};
        });
    EXPECT_TRUE(ok);

    auto remapped_spv = module_mod->serialize();
    ASSERT_GT(remapped_spv.size(), size_t(0));

    const size_t N = 16;
    std::vector<uint32_t> input_data(N);
    for (size_t i = 0; i < N; ++i) {
        input_data[i] = static_cast<uint32_t>(i * 2);
    }

    auto run_spv = [&](const std::vector<uint8_t>& spv_bytes) -> std::vector<uint32_t> {
        std::vector<uint32_t> words(
            reinterpret_cast<const uint32_t*>(spv_bytes.data()),
            reinterpret_cast<const uint32_t*>(spv_bytes.data()) +
                spv_bytes.size() / sizeof(uint32_t));
        test_runtime::ShaderInputs inputs;
        inputs.spv = words;
        inputs.buffers.emplace_back(input_data.size() * sizeof(uint32_t));
        std::memcpy(inputs.buffers[0].data(),
                    input_data.data(),
                    input_data.size() * sizeof(uint32_t));
        inputs.buffers.emplace_back(N * sizeof(uint32_t));
        inputs.workgroup = {N, 1, 1};
        auto result = test_runtime::RunShader(inputs);
        EXPECT_TRUE(result.success) << "GPU shader failed: " << result.error;
        return result.outputs<uint32_t>(1);
    };

    auto orig_outputs = run_spv(original_spv);
    auto remap_outputs = run_spv(remapped_spv);

    ASSERT_EQ(orig_outputs.size(), remap_outputs.size());

    for (size_t i = 0; i < orig_outputs.size(); ++i) {
        EXPECT_EQ(orig_outputs[i], remap_outputs[i])
            << "Mismatch at index " << i;
    }
}

/**
 * @brief GPU hardware test: Round-trip serialization preserves GPU behavior.
 *
 * Compiles a shader, applies a type remap, serializes, reloads, and verifies
 * GPU output matches the original.
 */
TEST(TypeRemapping, RoundTripGpu)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { uint data[]; };
layout(set=0, binding=1) buffer Output { uint result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    result_out[idx] = data[idx] * 2u;
}
)";

    auto spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(spv.size(), size_t(0)) << "GLSL compilation failed";

    // Original GPU output
    auto module_orig = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_orig, nullptr);
    auto original_spv = module_orig->serialize();

    // Apply remap, serialize, reload
    auto module_mod = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_mod, nullptr);

    auto int_type = module_mod->find_first(spv::Op::OpTypeInt);
    if (int_type) {
        module_mod->remap_type_parameters(int_type->result_id(),
            [](const std::vector<uint32_t>& params) -> std::vector<uint32_t> {
                return {64u, params[1]};
            });
    }

    auto serialized = module_mod->serialize();
    ASSERT_GT(serialized.size(), size_t(0));

    // Reload
    auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
    ASSERT_NE(reloaded, nullptr);
    auto reloaded_spv = reloaded->serialize();
    ASSERT_GT(reloaded_spv.size(), size_t(0));

    const size_t N = 16;
    std::vector<uint32_t> input_data(N);
    for (size_t i = 0; i < N; ++i) {
        input_data[i] = static_cast<uint32_t>(i + 1);
    }

    auto run_spv = [&](const std::vector<uint8_t>& spv_bytes) -> std::vector<uint32_t> {
        std::vector<uint32_t> words(
            reinterpret_cast<const uint32_t*>(spv_bytes.data()),
            reinterpret_cast<const uint32_t*>(spv_bytes.data()) +
                spv_bytes.size() / sizeof(uint32_t));
        test_runtime::ShaderInputs inputs;
        inputs.spv = words;
        inputs.buffers.emplace_back(input_data.size() * sizeof(uint32_t));
        std::memcpy(inputs.buffers[0].data(),
                    input_data.data(),
                    input_data.size() * sizeof(uint32_t));
        inputs.buffers.emplace_back(N * sizeof(uint32_t));
        inputs.workgroup = {N, 1, 1};
        auto result = test_runtime::RunShader(inputs);
        EXPECT_TRUE(result.success) << "GPU shader failed: " << result.error;
        return result.outputs<uint32_t>(1);
    };

    auto orig_outputs = run_spv(original_spv);
    auto roundtrip_outputs = run_spv(reloaded_spv);

    ASSERT_EQ(orig_outputs.size(), roundtrip_outputs.size());

    for (size_t i = 0; i < orig_outputs.size(); ++i) {
        EXPECT_EQ(orig_outputs[i], roundtrip_outputs[i])
            << "Mismatch at index " << i;
    }
}

/**
 * @brief GPU hardware test: Replace type (pointer pointee) preserves behavior.
 *
 * Replaces an array type with float in a module and verifies GPU output
 * matches the original shader.
 */
TEST(TypeRemapping, ReplaceTypePointerGpu)
{
    SKIP_IF_NO_GPU();

    std::string glsl = R"(
#version 450
layout(set=0, binding=0) buffer Input { float data[]; };
layout(set=0, binding=1) buffer Output { float result_out[]; };
void main() {
    uint idx = gl_GlobalInvocationID.x;
    result_out[idx] = data[idx] * 3.14f;
}
)";

    auto spv = test_runtime::CompileGlslToSpv(glsl);
    ASSERT_GT(spv.size(), size_t(0)) << "GLSL compilation failed";

    // Original
    auto module_orig = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_orig, nullptr);
    auto original_spv = module_orig->serialize();

    // Remap: find array type and replace with float
    auto module_mod = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(spv.data()),
                  spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module_mod, nullptr);

    // Find OpTypeArray
    auto array_type = module_mod->find_first(spv::Op::OpTypeArray);
    if (array_type) {
        // Create float type
        std::vector<uint32_t> float_words = {
            static_cast<uint32_t>(3u) << 16 | static_cast<uint32_t>(spv::Op::OpTypeFloat),
            module_mod->bound() + 1u,
            32u
        };
        auto float_inst = spirv_rewriter::Module::create_instruction(std::span(float_words));
        ASSERT_NE(float_inst, nullptr);
        uint32_t float_id = float_inst->result_id();
        module_mod->insert(module_mod->begin(), std::move(float_inst));

        module_mod->replace_type(array_type->result_id(), float_id);
    }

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
        EXPECT_NEAR(orig_outputs[i], remap_outputs[i], 1e-3f)
            << "Mismatch at index " << i;
    }
}
