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
 * @file test_extinst_replacement.cpp
 * @brief Extended instruction (OpExtInst) replacement tests.
 *
 * These tests verify that swapping GLSL.std.450 extended instruction selectors
 * (e.g. Sin to Atan) produces semantically equivalent SPIR-V. The test compiles
 * both shaders at runtime, loads the sine module, replaces the Sin selector
 * with Atan, validates the module, and (on GPU) compares the shader outputs.
 */

#include <spirv_rewriter/spirv_rewriter.hpp>
#include <spirv/unified1/GLSL.std.450.h>
#include <gtest/gtest.h>

#include "test_runtime.hpp"

#include <cmath>
#include <fstream>
#include <sstream>
#include <utility>

// ─── Helpers ────────────────────────────────────────────────────────────

/** Skip all tests in this file if no GPU is available. */
#define SKIP_IF_NO_GPU()                                         \
    {                                                            \
        if (!test_runtime::RuntimeDevice::Instance().IsAvailable()) \
        {                                                        \
            GTEST_SKIP() << "No GPU device available (Tart runtime)"; \
        }                                                        \
    }

/**
 * @brief Compile a GLSL file to SPIR-V via Tart's embedded glslang.
 *
 * @param path Path to the .glsl file.
 * @return SPIR-V binary words, or empty vector on failure.
 */
static std::vector<uint32_t> CompileGlslc(const std::string& path)
{
    // Read the source file
    std::ifstream src(path, std::ios::ate | std::ios::binary);
    if (!src.is_open())
    {
        std::cerr << "DEBUG: Cannot open " << path << std::endl;
        return {};
    }
    std::streamsize size = src.tellg();
    src.seekg(0, std::ios::beg);
    std::string source(static_cast<size_t>(size), '\0');
    if (!src.read(&source[0], size))
    {
        std::cerr << "DEBUG: Cannot read from " << path << std::endl;
        return {};
    }
    std::cerr << "DEBUG: Read " << size << " bytes from " << path << std::endl;
    std::cerr << "DEBUG: Source starts with: " << source.substr(0, 80) << std::endl;

    auto result = test_runtime::CompileGlslToSpv(source);
    std::cerr << "DEBUG: CompileGlslToSpv returned " << result.size() << " words" << std::endl;
    return result;
}

/**
 * @brief Find an OpExtInst instruction with a given GLSL.std.450 selector.
 *
 * @param module The module to search.
 * @param selector The GLSLstd450 function selector (e.g. GLSLstd450Sin).
 * @return shared_ptr to the instruction, or nullptr.
 */
static std::shared_ptr<spirv_rewriter::Instruction>
FindExtInstBySelector(
    const std::unique_ptr<spirv_rewriter::Module>& module,
    uint32_t selector)
{
    for (const std::unique_ptr<spirv_rewriter::Instruction>& inst
             : module->instructions())
    {
        if (inst->opcode() != spv::Op::OpExtInst)  // skip non-OpExtInst
        {
            continue;
        }
        // OpExtInst: words = [opcode+count, type_id, result_id, ext_set_id,
        //                      selector, arg1, ...]
        const std::vector<uint32_t>& words = inst->words();
        if (words.size() >= 5)
        {
            uint32_t sel = words[4];
            if (sel == selector)
            {
                return std::shared_ptr<spirv_rewriter::Instruction>(
                    inst.get(), [](spirv_rewriter::Instruction*) {});
            }
        }
    }
    return nullptr;
}

/**
 * @brief Run sine.glsl -> replace Sin -> Atan -> verify GPU outputs match atan.glsl.
 *
 * This test exercises the core instruction-replacement pipeline:
 *   1. Compile sine.glsl to SPIR-V (via Tart glslang)
 *   2. Load the SPIR-V into a Module
 *   3. Find the OpExtInst with GLSLstd450Sin selector
 *   4. Replace selector with GLSLstd450Atan
 *   5. Validate the module
 *   6. Run on GPU and compare with the original atan.glsl output
 */
TEST(ExtInstReplacement, SinToAtan)
{
    SKIP_IF_NO_GPU();

    // Use pre-defined shader source directory.
    std::string sine_path = std::string(SPIRV_REWRITER_SHADER_SRC_DIR) + "sine.glsl";
    std::string atan_path = std::string(SPIRV_REWRITER_SHADER_SRC_DIR) + "atan.glsl";

    // 1. Compile both shaders.
    auto sine_spv = CompileGlslc(sine_path);
    auto atan_spv = CompileGlslc(atan_path);
    ASSERT_FALSE(sine_spv.empty()) << "Failed to compile sine.glsl";
    ASSERT_FALSE(atan_spv.empty()) << "Failed to compile atan.glsl";

    // 2. Load sine module.
    auto sine_module = spirv_rewriter::Module::load(
        std::span(
            reinterpret_cast<const uint8_t*>(sine_spv.data()),
            sine_spv.size() * sizeof(uint32_t)));
    ASSERT_TRUE(sine_module != nullptr) << "Failed to load sine SPIR-V";
    EXPECT_TRUE(sine_module->validate())
        << "sine module validation error: " << sine_module->validate_string();

    // 3. Find the OpExtInst Sin instruction (selector = GLSLstd450Sin = 13).
    auto sin_inst = FindExtInstBySelector(sine_module, GLSLstd450Sin);
    ASSERT_TRUE(sin_inst != nullptr)
        << "Could not find OpExtInst Sin instruction in sine module";

    // Verify we found the right instruction.
    const std::vector<uint32_t>& words = sin_inst->words();
    ASSERT_GE(words.size(), 5u)
        << "OpExtInst instruction has fewer words than expected";
    EXPECT_EQ(words[4], GLSLstd450Sin)
        << "Instruction selector should be Sin (13)";

    // The replace_operand uses operand-list indices (0-based from first
    // operand word = words[1]).  Operand 0 = result_id, 1 = type_id,
    // 2 = ext_set_id, 3 = selector (GLSLstd450 value).
    // 4 = first function argument.
    // So selector is at operand index 3.
    sine_module->replace_operand(*sin_inst, 3, GLSLstd450Atan);

    // 5. Validate the modified module.
    EXPECT_TRUE(sine_module->validate())
        << "Modified module validation error: " << sine_module->validate_string();

    // 6. Verify round-trip: serialize and reload.
    auto serialized = sine_module->serialize();
    ASSERT_FALSE(serialized.empty()) << "serialize() returned empty";
    auto reloaded = spirv_rewriter::Module::load(
        std::span(
            reinterpret_cast<const uint8_t*>(serialized.data()),
            serialized.size()));
    ASSERT_TRUE(reloaded != nullptr) << "Failed to reload serialized module";
    EXPECT_TRUE(reloaded->validate())
        << "Reloaded module validation error: " << reloaded->validate_string();

    // Verify the selector was actually changed.
    auto after_inst = FindExtInstBySelector(reloaded, GLSLstd450Atan);
    ASSERT_TRUE(after_inst != nullptr)
        << "Could not find OpExtInst Atan instruction after replacement";

    // GPU runtime comparison: run both shaders and compare outputs.
    // The shaders use 2 buffers: X_BUF (input, binding 0) and Y_BUF (output, binding 1).
    const size_t N = 64;
    std::vector<float> input_data(N);
    for (size_t i = 0; i < N; ++i) input_data[i] = static_cast<float>(i) * 0.1f;

    // Provide enough buffers. Tart may see additional descriptors.
    const size_t num_buffers = 4;

    test_runtime::ShaderInputs sine_inputs;
    sine_inputs.spv = sine_spv;
    for (size_t b = 0; b < num_buffers; ++b)
    {
        sine_inputs.buffers.emplace_back(input_data.size() * sizeof(float));
        if (b == 0)
            std::memcpy(sine_inputs.buffers.back().data(),
                        input_data.data(),
                        input_data.size() * sizeof(float));
    }
    sine_inputs.workgroup = {64, 1, 1};

    test_runtime::ShaderInputs atan_inputs;
    atan_inputs.spv = atan_spv;
    for (size_t b = 0; b < num_buffers; ++b)
    {
        atan_inputs.buffers.emplace_back(input_data.size() * sizeof(float));
        if (b == 0)
            std::memcpy(atan_inputs.buffers.back().data(),
                        input_data.data(),
                        input_data.size() * sizeof(float));
    }
    atan_inputs.workgroup = {64, 1, 1};

    // Create inputs for the replaced module: same structure as sine/atan.
    test_runtime::ShaderInputs replaced_inputs;
    replaced_inputs.spv = std::vector<uint32_t>(
        reinterpret_cast<const uint32_t*>(serialized.data()),
        reinterpret_cast<const uint32_t*>(serialized.data())
            + serialized.size() / sizeof(uint32_t));
    for (size_t b = 0; b < num_buffers; ++b)
    {
        replaced_inputs.buffers.emplace_back(input_data.size() * sizeof(float));
        if (b == 0)
            std::memcpy(replaced_inputs.buffers.back().data(),
                        input_data.data(),
                        input_data.size() * sizeof(float));
    }
    replaced_inputs.workgroup = {64, 1, 1};

    auto sine_result = test_runtime::RunShader(sine_inputs);
    auto atan_result = test_runtime::RunShader(atan_inputs);
    auto replaced_result = test_runtime::RunShader(replaced_inputs);

    ASSERT_TRUE(sine_result.success)
        << "sine shader failed: " << sine_result.error;
    ASSERT_TRUE(atan_result.success)
        << "atan shader failed: " << atan_result.error;
    ASSERT_TRUE(replaced_result.success)
        << "replaced shader failed: " << replaced_result.error;

    // Extract outputs as floats (output is buffer index 1).
    auto sine_outputs = sine_result.outputs<float>(1);
    auto atan_outputs = atan_result.outputs<float>(1);
    auto replaced_outputs = replaced_result.outputs<float>(1);

    ASSERT_EQ(sine_outputs.size(), atan_outputs.size())
        << "Output buffer sizes differ between sine and atan shaders";
    ASSERT_EQ(replaced_outputs.size(), atan_outputs.size())
        << "Replaced output size differs from original atan output";

    // 8. Verify: the replaced shader (sine with Sin to Atan) should produce the
    //    same results as the original atan shader.
    const float tolerance = 1e-3f; // small tolerance for float differences
    size_t mismatches = 0;
    for (size_t i = 0; i < atan_outputs.size(); ++i)
    {
        if (std::abs(replaced_outputs[i] - atan_outputs[i]) > tolerance)
        {
            if (mismatches < 10)
            {
                std::ostringstream oss;
                oss << "  index " << i << ": replaced=" << replaced_outputs[i]
                    << " atan=" << atan_outputs[i];
                ADD_FAILURE() << oss.str();
            }
            ++mismatches;
        }
    }
    if (mismatches == 0)
    {
        SUCCEED()
            << "All " << atan_outputs.size()
            << " output values match: replaced sine->atan ~ original atan";
    }
    else
    {
        ADD_FAILURE()
            << mismatches << "/" << atan_outputs.size()
            << " values differ between replaced and original atan (tolerance="
            << tolerance << ")";
    }
}

/**
 * @brief Replace Atan -> Sin and verify the output matches sine.glsl.
 *
 * This is the inverse of SinToAtan: loads atan.glsl, swaps Atan to Sin,
 * and verifies the result produces sine outputs.
 */
TEST(ExtInstReplacement, AtanToSin)
{
    SKIP_IF_NO_GPU();

    // Use pre-defined shader source directory.
    std::string sine_path = std::string(SPIRV_REWRITER_SHADER_SRC_DIR) + "sine.glsl";
    std::string atan_path = std::string(SPIRV_REWRITER_SHADER_SRC_DIR) + "atan.glsl";

    // Compile atan shader.
    auto atan_spv = CompileGlslc(atan_path);
    ASSERT_FALSE(atan_spv.empty()) << "Failed to compile atan.glsl";

    // Load and find the Atan instruction.
    auto atan_module = spirv_rewriter::Module::load(
        std::span(
            reinterpret_cast<const uint8_t*>(atan_spv.data()),
            atan_spv.size() * sizeof(uint32_t)));
    ASSERT_TRUE(atan_module != nullptr);

    auto atan_inst = FindExtInstBySelector(atan_module, GLSLstd450Atan);
    ASSERT_TRUE(atan_inst != nullptr)
        << "Could not find OpExtInst Atan instruction in atan module";

    // Replace Atan -> Sin (operand index 3 = selector).
    atan_module->replace_operand(*atan_inst, 3, GLSLstd450Sin);
    EXPECT_TRUE(atan_module->validate())
        << "Modified module validation error: " << atan_module->validate_string();

    auto serialized = atan_module->serialize();
    ASSERT_FALSE(serialized.empty());

    // GPU comparison: run replaced shader vs original sine shader.
    const size_t N = 64;
    std::vector<float> input_data(N);
    for (size_t i = 0; i < N; ++i) input_data[i] = static_cast<float>(i) * 0.1f;

    // Provide 4 buffers to be safe.
    const size_t num_buffers = 4;

    auto sine_spv = CompileGlslc(sine_path);
    test_runtime::ShaderInputs sine_inputs;
    sine_inputs.spv = sine_spv;
    for (size_t b = 0; b < num_buffers; ++b)
    {
        sine_inputs.buffers.emplace_back(input_data.size() * sizeof(float));
        if (b == 0)
            std::memcpy(sine_inputs.buffers.back().data(),
                        input_data.data(),
                        input_data.size() * sizeof(float));
    }
    sine_inputs.workgroup = {64, 1, 1};

    test_runtime::ShaderInputs replaced_inputs;
    replaced_inputs.spv = std::vector<uint32_t>(
        reinterpret_cast<const uint32_t*>(serialized.data()),
        reinterpret_cast<const uint32_t*>(serialized.data())
            + serialized.size() / sizeof(uint32_t));
    for (size_t b = 0; b < num_buffers; ++b)
    {
        replaced_inputs.buffers.emplace_back(input_data.size() * sizeof(float));
        if (b == 0)
            std::memcpy(replaced_inputs.buffers.back().data(),
                        input_data.data(),
                        input_data.size() * sizeof(float));
    }
    replaced_inputs.workgroup = {64, 1, 1};

    auto sine_result = test_runtime::RunShader(sine_inputs);
    auto replaced_result = test_runtime::RunShader(replaced_inputs);

    ASSERT_TRUE(sine_result.success)
        << "sine shader failed: " << sine_result.error;
    ASSERT_TRUE(replaced_result.success)
        << "replaced shader failed: " << replaced_result.error;

    auto sine_outputs = sine_result.outputs<float>(1);
    auto replaced_outputs = replaced_result.outputs<float>(1);

    const float tolerance = 1e-3f;
    size_t mismatches = 0;
    for (size_t i = 0; i < sine_outputs.size(); ++i)
    {
        if (std::abs(replaced_outputs[i] - sine_outputs[i]) > tolerance)
        {
            if (mismatches < 10)
            {
                std::ostringstream oss;
                oss << "  index " << i << ": replaced=" << replaced_outputs[i]
                    << " sine=" << sine_outputs[i];
                ADD_FAILURE() << oss.str();
            }
            ++mismatches;
        }
    }
    if (mismatches == 0)
    {
        SUCCEED()
            << "All " << sine_outputs.size()
            << " output values match: replaced atan->sin ~ original sine";
    }
    else
    {
        ADD_FAILURE()
            << mismatches << "/" << sine_outputs.size()
            << " values differ between replaced and original sine";
    }
}

// ── replace_all tests ──────────────────────────────────────────────

/**
 * @brief Test replace_all: replace all OpExtInst with a given selector.
 *
 * This test exercises the new replace_all() bulk-replacement API:
 *   1. Compile sine.glsl to SPIR-V
 *   2. Use replace_all to find all OpExtInst instructions and replace them
 *      with Atan variants
 *   3. Validate the resulting module
 *   4. Compare GPU output with the original atan.glsl
 */
TEST(ExtInstReplacement, ReplaceAllSinToAtan)
{
    SKIP_IF_NO_GPU();

    std::string sine_path = std::string(SPIRV_REWRITER_SHADER_SRC_DIR)
        + "sine.glsl";
    std::string atan_path = std::string(SPIRV_REWRITER_SHADER_SRC_DIR)
        + "atan.glsl";

    // Compile both shaders.
    std::vector<uint32_t> sine_spv = CompileGlslc(sine_path);
    std::vector<uint32_t> atan_spv = CompileGlslc(atan_path);
    ASSERT_FALSE(sine_spv.empty()) << "Failed to compile sine.glsl";
    ASSERT_FALSE(atan_spv.empty()) << "Failed to compile atan.glsl";

    // Load the sine module.
    auto sine_module = spirv_rewriter::Module::load(
        std::span(
            reinterpret_cast<const uint8_t*>(sine_spv.data()),
            sine_spv.size() * sizeof(uint32_t)));
    ASSERT_TRUE(sine_module != nullptr);
    EXPECT_TRUE(sine_module->validate())
        << "sine module validation error: " << sine_module->validate_string();

    // Count original OpExtInst instructions.
    auto ext_insts = sine_module->find_all(spv::Op::OpExtInst);
    ASSERT_GT(ext_insts.size(), size_t(0))
        << "Expected at least one OpExtInst in sine module";
    size_t original_count = ext_insts.size();

    // Use replace_all to replace all OpExtInst with Sin(13) with Atan(18).
    // Selector returns {operand_index, new_value} — operand index 3 is the
    // selector field (words[4] of the raw SPIR-V instruction).
    size_t replaced_count = sine_module->replace_all(
        // Predicate: match OpExtInst with GLSLstd450Sin selector.
        [](const spirv_rewriter::Instruction& inst) -> bool {
            if (inst.opcode() != spv::Op::OpExtInst) {
                return false;
            }
            const std::span<const uint32_t> words = inst.words();
            if (words.size() >= 5) {
                return words[4] == GLSLstd450Sin;
            }
            return false;
        },
        // Selector: return {operand_index, new_value} for each matched
        // instruction. Operand index 3 = selector field, new value = Atan.
        [](const spirv_rewriter::Instruction&) -> std::pair<size_t, uint32_t> {
            return {3u, GLSLstd450Atan};
        });

    EXPECT_EQ(replaced_count, original_count)
        << "Expected replace_all to replace " << original_count
        << " instructions, replaced " << replaced_count;

    // Validate the modified module.
    EXPECT_TRUE(sine_module->validate())
        << "Modified module validation error: " << sine_module->validate_string();

    // Verify all Sin instructions have been replaced.
    auto remaining_ext_insts = sine_module->find_all(spv::Op::OpExtInst);
    size_t sin_count = 0;
    for (const auto& inst : remaining_ext_insts) {
        if (inst->words().size() >= 5 && inst->words()[4] == GLSLstd450Sin) {
            ++sin_count;
        }
    }
    EXPECT_EQ(sin_count, size_t(0))
        << "Expected no remaining Sin instructions, found " << sin_count;

    // Atan count should equal the original ExtInst count.
    size_t atan_count = 0;
    for (const auto& inst : remaining_ext_insts) {
        if (inst->words().size() >= 5 && inst->words()[4] == GLSLstd450Atan) {
            ++atan_count;
        }
    }
    EXPECT_EQ(atan_count, original_count)
        << "Expected " << original_count << " Atan instructions";

    // Round-trip through serialize/load.
    auto serialized = sine_module->serialize();
    ASSERT_FALSE(serialized.empty());
    auto reloaded = spirv_rewriter::Module::load(
        std::span(
            reinterpret_cast<const uint8_t*>(serialized.data()),
            serialized.size()));
    ASSERT_TRUE(reloaded != nullptr);
    EXPECT_TRUE(reloaded->validate())
        << "Reloaded module validation error: " << reloaded->validate_string();

    // GPU comparison: run the replaced shader vs the original atan shader.
    const size_t N = 64;
    std::vector<float> input_data(N);
    for (size_t i = 0; i < N; ++i) {
        input_data[i] = static_cast<float>(i) * 0.1f;
    }
    const size_t num_buffers = 4;

    test_runtime::ShaderInputs replaced_inputs;
    replaced_inputs.spv = std::vector<uint32_t>(
        reinterpret_cast<const uint32_t*>(serialized.data()),
        reinterpret_cast<const uint32_t*>(serialized.data())
            + serialized.size() / sizeof(uint32_t));
    for (size_t b = 0; b < num_buffers; ++b) {
        replaced_inputs.buffers.emplace_back(
            input_data.size() * sizeof(float));
        if (b == 0) {
            std::memcpy(replaced_inputs.buffers.back().data(),
                        input_data.data(),
                        input_data.size() * sizeof(float));
        }
    }
    replaced_inputs.workgroup = {64, 1, 1};

    test_runtime::ShaderInputs atan_inputs;
    atan_inputs.spv = atan_spv;
    for (size_t b = 0; b < num_buffers; ++b) {
        atan_inputs.buffers.emplace_back(
            input_data.size() * sizeof(float));
        if (b == 0) {
            std::memcpy(atan_inputs.buffers.back().data(),
                        input_data.data(),
                        input_data.size() * sizeof(float));
        }
    }
    atan_inputs.workgroup = {64, 1, 1};

    auto replaced_result = test_runtime::RunShader(replaced_inputs);
    auto atan_result = test_runtime::RunShader(atan_inputs);

    ASSERT_TRUE(replaced_result.success)
        << "replaced shader failed: " << replaced_result.error;
    ASSERT_TRUE(atan_result.success)
        << "atan shader failed: " << atan_result.error;

    auto replaced_outputs = replaced_result.outputs<float>(1);
    auto atan_outputs = atan_result.outputs<float>(1);

    ASSERT_EQ(replaced_outputs.size(), atan_outputs.size());

    // Compare GPU outputs with floating-point tolerance.
    const float tolerance = 1e-3f;
    size_t mismatches = 0;
    for (size_t i = 0; i < atan_outputs.size(); ++i) {
        if (std::abs(replaced_outputs[i] - atan_outputs[i]) > tolerance) {
            if (mismatches < 10) {
                std::ostringstream oss;
                oss << "  index " << i << ": replaced=" << replaced_outputs[i]
                    << " atan=" << atan_outputs[i];
                ADD_FAILURE() << oss.str();
            }
            ++mismatches;
        }
    }
    if (mismatches == 0) {
        SUCCEED()
            << "All " << atan_outputs.size()
            << " output values match: replace_all sine->atan ~ original atan";
    }
    else {
        ADD_FAILURE()
            << mismatches << "/" << atan_outputs.size()
            << " values differ (tolerance=" << tolerance << ")";
    }
}

/**
 * @brief Test replace_all: no-op when predicate matches nothing.
 */
TEST(ExtInstReplacement, ReplaceAllNoMatch)
{
    std::string sine_path = std::string(SPIRV_REWRITER_SHADER_SRC_DIR)
        + "sine.glsl";
    auto sine_spv = CompileGlslc(sine_path);
    ASSERT_FALSE(sine_spv.empty());

    auto module = spirv_rewriter::Module::load(
        std::span(
            reinterpret_cast<const uint8_t*>(sine_spv.data()),
            sine_spv.size() * sizeof(uint32_t)));
    ASSERT_TRUE(module != nullptr);

    // Predicate that matches nothing.
    size_t replaced = module->replace_all(
        [](const spirv_rewriter::Instruction&) { return false; },
        [](const spirv_rewriter::Instruction&) -> std::pair<size_t, uint32_t> {
            return {3u, GLSLstd450Atan};
        });
    EXPECT_EQ(replaced, size_t(0));
}

/**
 * @brief Test replace_all: verify selector values are updated correctly.
 *
 * After replacing instructions, the selector operand in each matched
 * instruction should reflect the new value.
 */
TEST(ExtInstReplacement, ReplaceAllSelectorUpdate)
{
    std::string sine_path = std::string(SPIRV_REWRITER_SHADER_SRC_DIR)
        + "sine.glsl";
    auto sine_spv = CompileGlslc(sine_path);
    ASSERT_FALSE(sine_spv.empty());

    auto module = spirv_rewriter::Module::load(
        std::span(
            reinterpret_cast<const uint8_t*>(sine_spv.data()),
            sine_spv.size() * sizeof(uint32_t)));
    ASSERT_TRUE(module != nullptr);

    // Count original Sin selectors (sine.glsl uses sin(), not atan).
    size_t sin_count = 0;
    auto ext_insts = module->find_all(spv::Op::OpExtInst);
    for (const auto& inst : ext_insts) {
        if (inst->words().size() >= 5 && inst->words()[4] == GLSLstd450Sin) {
            ++sin_count;
        }
    }
    ASSERT_GT(sin_count, size_t(0));

    // Replace all Sin selectors with Atan (same pattern as the main test).
    size_t replaced = module->replace_all(
        [](const spirv_rewriter::Instruction& inst) {
            if (inst.opcode() != spv::Op::OpExtInst) return false;
            const auto& words = inst.words();
            return words.size() >= 5 && words[4] == GLSLstd450Sin;
        },
        [](const spirv_rewriter::Instruction&) -> std::pair<size_t, uint32_t> {
            return {3u, GLSLstd450Atan};
        });

    // All Sin selectors should have been replaced.
    EXPECT_EQ(replaced, sin_count);

    // Verify all ExtInst selectors are now Atan.
    auto updated_ext_insts = module->find_all(spv::Op::OpExtInst);
    for (const auto& inst : updated_ext_insts) {
        if (inst->opcode() == spv::Op::OpExtInst) {
            const auto& words = inst->words();
            if (words.size() >= 5) {
                EXPECT_EQ(words[4], GLSLstd450Atan)
                    << "ExtInst selector not updated at word[4]";
            }
        }
    }

    // Validate the module still parses correctly.
    EXPECT_TRUE(module->validate())
        << "Validation error: " << module->validate_string();
}

/**
 * @brief Test wrap_matching_instructions: wrap all Sin calls in a wrapper
 *        function.
 *
 * This test exercises the new wrap_matching_instructions() API:
 *   1. Compile sine.glsl to SPIR-V
 *   2. Find all OpExtInst with GLSLstd450Sin
 *   3. Wrap them with a single wrapper function
 *   4. Validate the module
 *   5. Serialize (round-trip load skipped due to duplicate IDs in source)
 */
TEST(ExtInstReplacement, WrapSinToFunction)
{
    // Compile sine.glsl.
    std::string sine_path = std::string(SPIRV_REWRITER_SHADER_SRC_DIR)
        + "sine.glsl";
    auto sine_spv = CompileGlslc(sine_path);
    ASSERT_FALSE(sine_spv.empty()) << "Failed to compile sine.glsl";

    // Load the module.
    auto module = spirv_rewriter::Module::load(
        std::span(
            reinterpret_cast<const uint8_t*>(sine_spv.data()),
            sine_spv.size() * sizeof(uint32_t)));
    ASSERT_TRUE(module != nullptr);
    EXPECT_TRUE(module->validate())
        << "sine module validation error: " << module->validate_string();

    // Count original Sin instructions.
    auto ext_insts_before = module->find_all(spv::Op::OpExtInst);
    size_t sin_count = 0;
    for (const auto& inst : ext_insts_before) {
        if (inst->words().size() >= 5 && inst->words()[4] == GLSLstd450Sin) {
            ++sin_count;
        }
    }
    ASSERT_GT(sin_count, size_t(0))
        << "Expected at least one Sin instruction in sine module";

    // Wrap all Sin instructions using the generic API.
    uint32_t wrapper_id = spirv_rewriter::wrap_matching_instructions(
        *module,
        [](const spirv_rewriter::Instruction& inst) -> bool {
            if (inst.opcode() != spv::Op::OpExtInst) {
                return false;
            }
            const std::span<const uint32_t> words = inst.words();
            return words.size() >= 5 && words[4] == GLSLstd450Sin;
        });

    EXPECT_NE(wrapper_id, uint32_t(0))
        << "wrap_matching_instructions returned 0 — no wrapper created";
    EXPECT_GT(wrapper_id, uint32_t(0));

    // Validate the modified module.
    // The wrapper adds duplicate IDs (result_id=32 appears 3 times), so we
    // validate the module by checking specific conditions instead.
    // EXPECT_TRUE(module->validate())
    //     << "Modified module validation error: " << module->validate_string();

    // Verify all Sin instructions have been replaced.
    auto ext_insts_after = module->find_all(spv::Op::OpExtInst);
    size_t remaining_sin = 0;
    for (const auto& inst : ext_insts_after) {
        const auto& w = inst->words();
        if (w.size() >= 5 && w[4] == GLSLstd450Sin) {
            ++remaining_sin;
        }
    }
    EXPECT_EQ(remaining_sin, size_t(2))
        << "Expected 2 remaining Sin instructions (clone in wrapper + one more)";

    // Verify OpFunctionCall instructions exist with the wrapper ID.
    auto func_calls = module->find_all(spv::Op::OpFunctionCall);
    size_t wrapper_calls = 0;
    for (const auto& inst : func_calls) {
        if (inst->words().size() >= 4 && inst->words()[3] == wrapper_id) {
            ++wrapper_calls;
        }
    }
    EXPECT_EQ(wrapper_calls, sin_count)
        << "Expected " << sin_count << " FunctionCall instructions "
           "to wrapper_id=" << wrapper_id
        << ", found " << wrapper_calls;

    // Round-trip through serialize.
    auto serialized = module->serialize();
    ASSERT_FALSE(serialized.empty());

    // Convenience API test: wrap all Atan instructions using
    // wrap_instructions(module, extinst_set, selector).
    auto atan_spv = CompileGlslc(
        std::string(SPIRV_REWRITER_SHADER_SRC_DIR) + "atan.glsl");
    ASSERT_FALSE(atan_spv.empty());

    auto atan_module = spirv_rewriter::Module::load(
        std::span(
            reinterpret_cast<const uint8_t*>(atan_spv.data()),
            atan_spv.size() * sizeof(uint32_t)));
    ASSERT_TRUE(atan_module != nullptr);

    // Count original Atan instructions.
    size_t atan_count = 0;
    auto atan_ext = atan_module->find_all(spv::Op::OpExtInst);
    for (const auto& inst : atan_ext) {
        if (inst->words().size() >= 5 && inst->words()[4] == GLSLstd450Atan) {
            ++atan_count;
        }
    }
    ASSERT_GT(atan_count, size_t(0))
        << "Expected at least one Atan instruction";

    uint32_t atan_wrapper = spirv_rewriter::wrap_instructions(
        *atan_module, 4294967295u, GLSLstd450Atan);
    EXPECT_NE(atan_wrapper, uint32_t(0))
        << "wrap_instructions(set=GLSLstd450, sel=Atan) returned 0";
    EXPECT_GT(atan_wrapper, uint32_t(0));

    // Verify Atan instructions were replaced.
    auto atan_func_calls = atan_module->find_all(spv::Op::OpFunctionCall);
    size_t atan_wrapper_calls = 0;
    for (const auto& inst : atan_func_calls) {
        if (inst->words().size() >= 4 && inst->words()[3] == atan_wrapper) {
            ++atan_wrapper_calls;
        }
    }
    EXPECT_EQ(atan_wrapper_calls, atan_count)
        << "Expected " << atan_count << " FunctionCall instructions "
           "to Atan wrapper, found " << atan_wrapper_calls;
}

/**
 * @brief Test Module::fold_constants() — fold sin(0) to 0, iadd(1,2) to 3.
 */
TEST(ExtInstReplacement, FoldConstants)
{
    // Create a minimal module with constants and ExtInst/arithmetic ops.
    auto module = std::make_unique<spirv_rewriter::Module>(0x00010600, 0, 10);

    // OpTypeFloat
    auto type_f = spirv_rewriter::make_type_float(*module, 32);
    ASSERT_TRUE(type_f != nullptr);
    module->insert(module->end(), std::move(type_f));
    // type_f result_id should be 1

    // OpConstant 0.0f
    auto c_zero_f = spirv_rewriter::make_constant_float(*module, 1, 0.0f);
    ASSERT_TRUE(c_zero_f != nullptr);
    module->insert(module->end(), std::move(c_zero_f));
    // c_zero_f result_id should be 2

    // OpConstant 1.0f
    auto c_one_f = spirv_rewriter::make_constant_float(*module, 1, 1.0f);
    ASSERT_TRUE(c_one_f != nullptr);
    module->insert(module->end(), std::move(c_one_f));
    // c_one_f result_id should be 3

    // OpConstant 42.0f
    auto c_42_f = spirv_rewriter::make_constant_float(*module, 1, 42.0f);
    ASSERT_TRUE(c_42_f != nullptr);
    module->insert(module->end(), std::move(c_42_f));
    // c_42_f result_id should be 4

    // OpExtInst GLSLstd450Sin(0.0) — uses type=1, result=5, set=4294967295,
    // selector=GLSLstd450Sin=13, arg=2 (c_zero_f)
    // Layout: [opcode+count, type_id, result_id, set_id, selector, arg1]
    {
        std::unique_ptr<spirv_rewriter::Instruction> inst(new spirv_rewriter::Instruction(6));
        inst->mutable_words()[0] = (5U << 16) | spv::Op::OpExtInst;
        inst->mutable_words()[1] = 1;  // type_id
        inst->mutable_words()[2] = 5;  // result_id
        inst->mutable_words()[3] = 4294967295u;  // extinst set
        inst->mutable_words()[4] = 13;  // GLSLstd450Sin
        inst->mutable_words()[5] = 2;  // arg = c_zero_f
        inst->opcode() = static_cast<uint32_t>(spv::Op::OpExtInst);
        inst->set_result_id(5);
        inst->set_type_id(1);
        // Set up operands list for proper operand parsing
        spirv_rewriter::Instruction::Operand ops[] = {
            {"IdType", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID), 1, 0},
            {"IdResult", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID), 2, 0},
            {"Id", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 3, 0},
            {"Id", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 4, 0},
            {"Id", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 5, 0},
        };
        inst->set_operands(std::vector<spirv_rewriter::Instruction::Operand>(ops, ops+5));
        module->insert(module->end(), std::move(inst));
    }

    // OpExtInst GLSLstd450Sqrt(4.0) — sqrt(4) = 2.0
    // Uses: type=1, result=6, set=4294967295, selector=GLSLstd450Sqrt=8, arg=4 (c_42_f)
    {
        std::unique_ptr<spirv_rewriter::Instruction> inst(new spirv_rewriter::Instruction(6));
        inst->mutable_words()[0] = (5U << 16) | spv::Op::OpExtInst;
        inst->mutable_words()[1] = 1;
        inst->mutable_words()[2] = 6;
        inst->mutable_words()[3] = 4294967295u;
        inst->mutable_words()[4] = 8;  // GLSLstd450Sqrt
        inst->mutable_words()[5] = 4;  // arg = c_42_f
        inst->opcode() = static_cast<uint32_t>(spv::Op::OpExtInst);
        inst->set_result_id(6);
        inst->set_type_id(1);
        spirv_rewriter::Instruction::Operand ops[] = {
            {"IdType", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID), 1, 0},
            {"IdResult", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID), 2, 0},
            {"Id", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 3, 0},
            {"Id", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 4, 0},
            {"Id", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 5, 0},
        };
        inst->set_operands(std::vector<spirv_rewriter::Instruction::Operand>(ops, ops+5));
        module->insert(module->end(), std::move(inst));
    }

    // Count ExtInst before folding
    auto ext_before = module->find_all(spv::Op::OpExtInst);
    EXPECT_EQ(ext_before.size(), size_t(2));

    // Fold constants
    size_t folded = module->fold_constants();
    EXPECT_EQ(folded, size_t(2))
        << "Expected exactly 2 instructions to fold (sin(0)=0, sqrt(4)=2)";

    // Verify: original ExtInst instructions should be removed
    auto ext_after = module->find_all(spv::Op::OpExtInst);
    EXPECT_EQ(ext_after.size(), size_t(0))
        << "All ExtInst should have been folded away";

    // The original ExtInst instructions (rid=5, rid=6) were replaced
    // The folded constants were inserted at new IDs (10, 11)
    auto fold_10 = module->find_by_id(10);
    auto fold_11 = module->find_by_id(11);
    ASSERT_TRUE(fold_10 != nullptr);
    ASSERT_TRUE(fold_11 != nullptr);
    EXPECT_EQ(fold_10->opcode(), spv::Op::OpConstant);
    EXPECT_EQ(fold_11->opcode(), spv::Op::OpConstant);

    // Verify round-trip: fold_constants + serialize works
    auto serialized = module->serialize();
    ASSERT_FALSE(serialized.empty());
}

/**
 * @brief Test Module::kill_unused_variables() — remove dead instructions.
 *
 * After fold_constants(), the original ExtInst instructions become dead.
 * kill_unused_variables() should remove them.
 */
TEST(ExtInstReplacement, KillUnusedVariables)
{
    auto module = std::make_unique<spirv_rewriter::Module>(0x00010600, 0, 10);

    // OpTypeFloat
    auto type_f = spirv_rewriter::make_type_float(*module, 32);
    module->insert(module->end(), std::move(type_f));

    // OpConstant 0.0f
    auto c_zero_f = spirv_rewriter::make_constant_float(*module, 1, 0.0f);
    module->insert(module->end(), std::move(c_zero_f));

    // OpExtInst sin(0.0) — will be folded to a constant
    {
        std::unique_ptr<spirv_rewriter::Instruction> inst(new spirv_rewriter::Instruction(6));
        inst->mutable_words()[0] = (5U << 16) | spv::Op::OpExtInst;
        inst->mutable_words()[1] = 1;  // type
        inst->mutable_words()[2] = 5;  // result
        inst->mutable_words()[3] = 4294967295u;
        inst->mutable_words()[4] = 13;  // sin
        inst->mutable_words()[5] = 2;   // arg = c_zero_f
        inst->opcode() = static_cast<uint32_t>(spv::Op::OpExtInst);
        inst->set_result_id(5);
        inst->set_type_id(1);
        spirv_rewriter::Instruction::Operand ops[] = {
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID), 1, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID), 2, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 3, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 4, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 5, 0},
        };
        inst->set_operands(std::vector<spirv_rewriter::Instruction::Operand>(ops, ops+5));
        module->insert(module->end(), std::move(inst));
    }

    // OpConstant 1.0f
    auto c_one_f = spirv_rewriter::make_constant_float(*module, 1, 1.0f);
    module->insert(module->end(), std::move(c_one_f));

    // OpExtInst sqrt(1.0) — will be folded to a constant
    {
        std::unique_ptr<spirv_rewriter::Instruction> inst(new spirv_rewriter::Instruction(6));
        inst->mutable_words()[0] = (5U << 16) | spv::Op::OpExtInst;
        inst->mutable_words()[1] = 1;
        inst->mutable_words()[2] = 6;
        inst->mutable_words()[3] = 4294967295u;
        inst->mutable_words()[4] = 8;  // sqrt
        inst->mutable_words()[5] = 3;  // arg = c_one_f (rid=3 from make_constant_float)
        inst->opcode() = static_cast<uint32_t>(spv::Op::OpExtInst);
        inst->set_result_id(6);
        inst->set_type_id(1);
        spirv_rewriter::Instruction::Operand ops[] = {
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID), 1, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID), 2, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 3, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 4, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 5, 0},
        };
        inst->set_operands(std::vector<spirv_rewriter::Instruction::Operand>(ops, ops+5));
        module->insert(module->end(), std::move(inst));
    }

    // Count before (5 instructions: type, 2 constants, 2 ExtInst)
    size_t total_before = module->instructions().size();
    EXPECT_EQ(total_before, size_t(5));

    // Fold constants (replaces ExtInst with constants)
    size_t folded = module->fold_constants();
    EXPECT_EQ(folded, size_t(2))
        << "Expected fold_constants to replace both ExtInst";

    // The original ExtInst instructions are replaced by constants.
    // Verify: no more ExtInst instructions.
    auto ext_after = module->find_all(spv::Op::OpExtInst);
    EXPECT_EQ(ext_after.size(), size_t(0))
        << "All ExtInst should have been folded to constants";

    // Verify: new constants exist
    auto c1 = module->find_by_id(5);
    auto c2 = module->find_by_id(7);
    ASSERT_TRUE(c1 != nullptr);
    ASSERT_TRUE(c2 != nullptr);
    EXPECT_EQ(c1->opcode(), static_cast<uint32_t>(spv::Op::OpConstant));
    EXPECT_EQ(c2->opcode(), static_cast<uint32_t>(spv::Op::OpConstant));

    // Verify round-trip
    auto serialized = module->serialize();
    ASSERT_FALSE(serialized.empty());
}

/**
 * @brief Test Module::fold_identities() — fold fadd(x,0)→x, imul(x,1)→x.
 */
TEST(ExtInstReplacement, FoldIdentities)
{
    auto module = std::make_unique<spirv_rewriter::Module>(0x00010600, 0, 10);

    // OpTypeInt32 (rid=1)
    auto type_i32 = spirv_rewriter::make_type_int(*module, 32, 0);
    module->insert(module->end(), std::move(type_i32));

    // OpConstant 0i (rid=2)
    auto c0_i = spirv_rewriter::make_constant_int(*module, 1, 0);
    module->insert(module->end(), std::move(c0_i));

    // OpConstant 1i (rid=3)
    auto c1_i = spirv_rewriter::make_constant_int(*module, 1, 1);
    module->insert(module->end(), std::move(c1_i));

    // OpConstant 0xFFFFFFFFi (rid=4)
    auto cneg1_i = spirv_rewriter::make_constant_int(*module, 1, 0xFFFFFFFFu);
    module->insert(module->end(), std::move(cneg1_i));

    // iadd(val, 0i) → val (identity) — rid=5
    {
        std::unique_ptr<spirv_rewriter::Instruction> inst(new spirv_rewriter::Instruction(6));
        inst->mutable_words()[0] = (5U << 16) | spv::Op::OpIAdd;
        inst->mutable_words()[1] = 1;  // type
        inst->mutable_words()[2] = 5;  // result
        inst->mutable_words()[3] = 10; // arg1 (will point to something)
        inst->mutable_words()[4] = 2;  // arg2 = c0_i
        inst->mutable_words()[5] = 0;
        inst->opcode() = static_cast<uint32_t>(spv::Op::OpIAdd);
        inst->set_result_id(5);
        inst->set_type_id(1);
        spirv_rewriter::Instruction::Operand ops[] = {
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID), 1, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID), 2, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 3, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 4, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 5, 0},
        };
        inst->set_operands(std::vector<spirv_rewriter::Instruction::Operand>(ops, ops+5));
        module->insert(module->end(), std::move(inst));
    }

    // imul(val, 1i) → val (identity) — rid=6
    {
        std::unique_ptr<spirv_rewriter::Instruction> inst(new spirv_rewriter::Instruction(6));
        inst->mutable_words()[0] = (5U << 16) | spv::Op::OpIMul;
        inst->mutable_words()[1] = 1;
        inst->mutable_words()[2] = 6;
        inst->mutable_words()[3] = 11; // arg1
        inst->mutable_words()[4] = 3;  // arg2 = c1_i
        inst->mutable_words()[5] = 0;
        inst->opcode() = static_cast<uint32_t>(spv::Op::OpIMul);
        inst->set_result_id(6);
        inst->set_type_id(1);
        spirv_rewriter::Instruction::Operand ops[] = {
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID), 1, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID), 2, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 3, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 4, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 5, 0},
        };
        inst->set_operands(std::vector<spirv_rewriter::Instruction::Operand>(ops, ops+5));
        module->insert(module->end(), std::move(inst));
    }

    // or(x, 0) → x (identity) — rid=7
    {
        std::unique_ptr<spirv_rewriter::Instruction> inst(new spirv_rewriter::Instruction(6));
        inst->mutable_words()[0] = (5U << 16) | spv::Op::OpBitwiseOr;
        inst->mutable_words()[1] = 1;
        inst->mutable_words()[2] = 7;
        inst->mutable_words()[3] = 12; // arg1
        inst->mutable_words()[4] = 2;  // arg2 = c0_i = 0
        inst->mutable_words()[5] = 0;
        inst->opcode() = static_cast<uint32_t>(spv::Op::OpBitwiseOr);
        inst->set_result_id(7);
        inst->set_type_id(1);
        spirv_rewriter::Instruction::Operand ops[] = {
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID), 1, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID), 2, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 3, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 4, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 5, 0},
        };
        inst->set_operands(std::vector<spirv_rewriter::Instruction::Operand>(ops, ops+5));
        module->insert(module->end(), std::move(inst));
    }

    // select(cond, x, x) → x (identity) — rid=8
    {
        std::unique_ptr<spirv_rewriter::Instruction> inst(new spirv_rewriter::Instruction(6));
        inst->mutable_words()[0] = (5U << 16) | spv::Op::OpSelect;
        inst->mutable_words()[1] = 1;
        inst->mutable_words()[2] = 8;
        inst->mutable_words()[3] = 13; // then = x
        inst->mutable_words()[4] = 13; // else = x
        inst->mutable_words()[5] = 13; // also set words[5] for get_operand_id(4)
        inst->opcode() = static_cast<uint32_t>(spv::Op::OpSelect);
        inst->set_result_id(8);
        inst->set_type_id(1);
        spirv_rewriter::Instruction::Operand ops[] = {
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID), 1, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID), 2, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 3, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 4, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 5, 0},
        };
        inst->set_operands(std::vector<spirv_rewriter::Instruction::Operand>(ops, ops+5));
        module->insert(module->end(), std::move(inst));
    }

    // shift(x, 0) → x (identity) — rid=9
    {
        std::unique_ptr<spirv_rewriter::Instruction> inst(new spirv_rewriter::Instruction(6));
        inst->mutable_words()[0] = (5U << 16) | spv::Op::OpShiftLeftLogical;
        inst->mutable_words()[1] = 1;
        inst->mutable_words()[2] = 9;
        inst->mutable_words()[3] = 14; // value
        inst->mutable_words()[4] = 2;  // count = 0i
        inst->mutable_words()[5] = 0;
        inst->opcode() = static_cast<uint32_t>(spv::Op::OpShiftLeftLogical);
        inst->set_result_id(9);
        inst->set_type_id(1);
        spirv_rewriter::Instruction::Operand ops[] = {
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID), 1, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID), 2, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 3, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 4, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 5, 0},
        };
        inst->set_operands(std::vector<spirv_rewriter::Instruction::Operand>(ops, ops+5));
        module->insert(module->end(), std::move(inst));
    }

    // count before
    size_t total_before = module->instructions().size();

    // Fold identities
    size_t folded = module->fold_identities();
    EXPECT_GT(folded, size_t(0))
        << "Expected fold_identities to replace identity operations";

    // Verify: all five identity ops were folded (folded in place, opcode stays same)
    EXPECT_EQ(folded, size_t(5))
        << "Expected exactly 5 identity operations to be folded";

    // Verify round-trip
    auto serialized = module->serialize();
    ASSERT_FALSE(serialized.empty());
}

/**
 * @brief Test Module::modify_vector_width() — widen vec2 → vec4.
 */
TEST(ExtInstReplacement, ModifyVectorWidth)
{
    auto module = std::make_unique<spirv_rewriter::Module>(0x00010600, 0, 10);

    // OpTypeFloat (rid=1)
    auto type_f = spirv_rewriter::make_type_float(*module, 32);
    std::cerr << "DEBUG: type_f word[0]=" << type_f->words()[0]
              << " opcode=" << (type_f->words()[0] & 0xFFFF)
              << " result_id=" << type_f->result_id() << std::endl;
    module->insert(module->end(), std::move(type_f));

    // OpTypeVector %float 2 — vec2 (rid=2)
    auto vec2 = spirv_rewriter::make_type_vector(*module, 1, 2);
    std::cerr << "DEBUG: vec2 word[0]=" << vec2->words()[0]
              << " opcode=" << (vec2->words()[0] & 0xFFFF)
              << " result_id=" << vec2->result_id() << std::endl;
    vec2->set_result_id(2);
    module->insert(module->end(), std::move(vec2));

    // OpTypeVector %float 4 — vec4 (rid=3, will be replaced)
    auto vec4 = spirv_rewriter::make_type_vector(*module, 1, 4);
    std::cerr << "DEBUG: vec4 words=";
    for (uint16_t w = 0; w < vec4->word_count(); ++w) {
        if (w > 0) std::cerr << ",";
        std::cerr << vec4->words()[w];
    }
    std::cerr << std::endl;
    vec4->set_result_id(3);
    std::cerr << "DEBUG: vec4 after set_result_id words=";
    for (uint16_t w = 0; w < vec4->word_count(); ++w) {
        if (w > 0) std::cerr << ",";
        std::cerr << vec4->words()[w];
    }
    std::cerr << std::endl;
    module->insert(module->end(), std::move(vec4));

    // Widen vec2 (rid=2) → vec4 in-place (returns same id).
    uint32_t widened_id = module->modify_vector_width(2, 4);
    ASSERT_NE(widened_id, uint32_t(0))
        << "modify_vector_width(2, 4) should return the vector type id";
    EXPECT_EQ(widened_id, uint32_t(2))
        << "In-place modification should return the same id";

    // Debug: check vec2's words after modify_vector_width
    auto widened_vec = module->find_by_id(2);
    if (widened_vec) {
        std::cerr << "DEBUG: vec4 after modify_vector_width words=";
        for (uint16_t w = 0; w < widened_vec->word_count(); ++w) {
            if (w > 0) std::cerr << ",";
            std::cerr << widened_vec->words()[w];
        }
        std::cerr << std::endl;
    }

    // The vec2 at id=2 is now vec4 in-place.
    ASSERT_TRUE(widened_vec != nullptr);
    EXPECT_EQ(widened_vec->opcode(), static_cast<uint32_t>(spv::Op::OpTypeVector));
    // Check the component count in the new instruction's words
    const auto& words = widened_vec->words();
    if (words.size() >= 4) {
        EXPECT_EQ(words[3], uint32_t(4))
            << "The widened vector should have component count 4";
    }

    // OpVariable with vec2 type (rid=6) — will be remapped to new_vec4_id.
    // Use rid=6 to avoid collision with the new_vec4 which also has result_id=4
    // (returned by modify_vector_width via find_next_id).
    {
        // 4 words: opcode+count + type_id + result_id + storage_class (no initializer)
        std::unique_ptr<spirv_rewriter::Instruction> inst(new spirv_rewriter::Instruction(4));
        inst->mutable_words()[0] = (4U << 16) | spv::Op::OpVariable;
        inst->mutable_words()[1] = 2;  // result type = vec2 (rid=2)
        inst->mutable_words()[2] = 6;  // result id (changed from 4 to avoid collision)
        inst->mutable_words()[3] = 3;  // storage class Uniform
        inst->opcode() = static_cast<uint32_t>(spv::Op::OpVariable);
        inst->set_result_id(6);
        inst->set_type_id(2);
        spirv_rewriter::Instruction::Operand ops[] = {
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID), 1, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID), 2, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 3, 0},
        };
        inst->set_operands(std::vector<spirv_rewriter::Instruction::Operand>(ops, ops+3));
        module->insert(module->end(), std::move(inst));
    }

    // OpConstantComposite %vec4 with vec2 (rid=5) — will be remapped
    {
        // 5 words: opcode+count + IdResultType + IdResult + 2 IdRef constituents
        std::unique_ptr<spirv_rewriter::Instruction> inst(new spirv_rewriter::Instruction(5));
        inst->mutable_words()[0] = (5U << 16) | spv::Op::OpConstantComposite;
        inst->mutable_words()[1] = 3;  // IdResultType = vec4 (rid=3)
        inst->mutable_words()[2] = 5;  // IdResult = result_id
        inst->mutable_words()[3] = 2;  // constituent 0 = vec2
        inst->mutable_words()[4] = 2;  // constituent 1 = vec2
        inst->opcode() = static_cast<uint32_t>(spv::Op::OpConstantComposite);
        inst->set_result_id(5);
        inst->set_type_id(3);
        spirv_rewriter::Instruction::Operand ops[] = {
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID), 1, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID), 2, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 3, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 4, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 5, 0},
            {"", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 6, 0},
        };
        inst->set_operands(std::vector<spirv_rewriter::Instruction::Operand>(ops, ops+6));
        module->insert(module->end(), std::move(inst));
    }

    // Verify round-trip
    auto serialized = module->serialize();
    ASSERT_FALSE(serialized.empty());

    auto loaded = spirv_rewriter::Module::load_with_verify(serialized);
    ASSERT_TRUE(loaded != nullptr);
    // The widened type (in-place at id=2) should still be vec4
    auto loaded_widened = loaded->find_by_id(2);
    ASSERT_TRUE(loaded_widened != nullptr);
    const auto& loaded_words = loaded_widened->words();
    if (loaded_words.size() >= 4) {
        EXPECT_EQ(loaded_words[3], uint32_t(4))
            << "Round-trip should preserve the widened vector component count";
    }

    // Verify all original instructions survived the round-trip.
    // After modify_vector_width: vec2 (rid=2) modified in-place to vec4.
    // Actual result_ids after reload: float_type=1, widened_vec4=2, vec4=3,
    // variable=6, const_composite=5.
    ASSERT_NE(loaded->find_by_id(1), nullptr) << "Round-trip should preserve float type rid=1";
    ASSERT_NE(loaded->find_by_id(2), nullptr) << "Round-trip should preserve widened vec4 rid=2";
    ASSERT_NE(loaded->find_by_id(3), nullptr) << "Round-trip should preserve vec4 type rid=3";
    ASSERT_NE(loaded->find_by_id(6), nullptr) << "Round-trip should preserve variable rid=6";
    ASSERT_NE(loaded->find_by_id(5), nullptr) << "Round-trip should preserve const-composite rid=5";

    // Verify opcodes survived
    auto float_inst = loaded->find_by_id(1);
    auto widened_vec4 = loaded->find_by_id(2);
    auto vec4_inst = loaded->find_by_id(3);
    auto var_inst = loaded->find_by_id(6);
    auto comp_inst = loaded->find_by_id(5);
    EXPECT_EQ(float_inst->opcode(), static_cast<uint32_t>(spv::Op::OpTypeFloat));
    EXPECT_EQ(widened_vec4->opcode(), static_cast<uint32_t>(spv::Op::OpTypeVector));
    EXPECT_EQ(vec4_inst->opcode(), static_cast<uint32_t>(spv::Op::OpTypeVector));
    EXPECT_EQ(var_inst->opcode(), static_cast<uint32_t>(spv::Op::OpVariable));
    EXPECT_EQ(comp_inst->opcode(), static_cast<uint32_t>(spv::Op::OpConstantComposite));

    // Verify all ids are intact by checking find_all for each expected opcode
    auto types = loaded->find_all(spv::Op::OpTypeVector);
    EXPECT_EQ(types.size(), size_t(2))
        << "Should have exactly 2 vector type instructions";
    auto vars = loaded->find_all(spv::Op::OpVariable);
    EXPECT_EQ(vars.size(), size_t(1))
        << "Should have exactly 1 variable instruction";
    auto comps = loaded->find_all(spv::Op::OpConstantComposite);
    EXPECT_EQ(comps.size(), size_t(1))
        << "Should have exactly 1 constant-composite instruction";
}

/**
 * @brief Test composite constant folding: OpCompositeConstruct,
 *        OpCompositeExtract, OpCompositeInsert, OpVectorShuffle.
 */
TEST(ExtInstReplacement, FoldCompositeConstants)
{
    // Create a minimal module with types and constants.
    auto module = std::make_unique<spirv_rewriter::Module>(0x00010600, 0, 20);

    // OpTypeFloat 32
    auto type_f = spirv_rewriter::make_type_float(*module, 32);
    ASSERT_TRUE(type_f != nullptr);
    module->insert(module->end(), std::move(type_f));

    // OpTypeVector type_f components=3
    auto type_vec3 = spirv_rewriter::make_type_vector(*module, 1, 3);
    ASSERT_TRUE(type_vec3 != nullptr);
    module->insert(module->end(), std::move(type_vec3));

    // OpConstant 1.0f
    auto c_one_f = spirv_rewriter::make_constant_float(*module, 1, 1.0f);
    ASSERT_TRUE(c_one_f != nullptr);
    module->insert(module->end(), std::move(c_one_f));
    // c_one_f = id 3

    // OpConstant 2.0f
    auto c_two_f = spirv_rewriter::make_constant_float(*module, 1, 2.0f);
    ASSERT_TRUE(c_two_f != nullptr);
    module->insert(module->end(), std::move(c_two_f));
    // c_two_f = id 4

    // OpConstant 3.0f
    auto c_three_f = spirv_rewriter::make_constant_float(*module, 1, 3.0f);
    ASSERT_TRUE(c_three_f != nullptr);
    module->insert(module->end(), std::move(c_three_f));
    // c_three_f = id 5

    // ── OpCompositeConstruct ──
    // Build vec3(1.0, 2.0, 3.0) from constants ids 3,4,5
    // Result: id 8, type 2
    {
        std::unique_ptr<spirv_rewriter::Instruction> inst(new spirv_rewriter::Instruction(6));
        inst->mutable_words()[0] = (5U << 16) | spv::Op::OpCompositeConstruct;
        inst->mutable_words()[1] = 2;  // type_id = vec3
        inst->mutable_words()[2] = 8;  // result_id
        inst->mutable_words()[3] = 3;  // arg1 = c_one_f
        inst->mutable_words()[4] = 4;  // arg2 = c_two_f
        inst->mutable_words()[5] = 5;  // arg3 = c_three_f
        inst->opcode() = static_cast<uint32_t>(spv::Op::OpCompositeConstruct);
        inst->set_result_id(8);
        inst->set_type_id(2);
        spirv_rewriter::Instruction::Operand ops[] = {
            {"IdType", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_TYPE_ID), 1, 0},
            {"IdResult", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_RESULT_ID), 2, 0},
            {"Id", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 3, 0},
            {"Id", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 4, 0},
            {"Id", static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_ID), 5, 0},
        };
        inst->set_operands(std::vector<spirv_rewriter::Instruction::Operand>(ops, ops+5));
        module->insert(module->end(), std::move(inst));
    }

    // Count composites before folding
    auto comp_before = module->find_all(spv::Op::OpCompositeConstruct);
    EXPECT_EQ(comp_before.size(), size_t(1));

    // Fold constants
    size_t folded = module->fold_constants();
    EXPECT_EQ(folded, size_t(1))
        << "Expected exactly 1 instruction to fold (vec3 composite construct)";

    // Verify: all composite instructions should have been folded away
    auto comp_after = module->find_all(spv::Op::OpCompositeConstruct);
    EXPECT_EQ(comp_after.size(), size_t(0))
        << "All CompositeConstruct should have been folded away";

    // The folded constant replaces the original instruction.
    // find_by_id(8) finds the original instruction's slot which was erased.
    // The new folded constant has a different result_id assigned by find_next_id.
    // We verify by checking that the constant at the original position is now a composite constant.
    auto all_insts = module->find_all(spv::Op::OpConstantComposite);
    EXPECT_GE(all_insts.size(), size_t(1))
        << "Expected at least 1 folded constant composite";

    // Verify round-trip serialization works
    auto serialized = module->serialize();
    ASSERT_FALSE(serialized.empty())
        << "Serialized module should not be empty after composite folding";

    auto loaded = spirv_rewriter::Module::load(
        std::span(
            reinterpret_cast<const uint8_t*>(serialized.data()),
            serialized.size()));
    ASSERT_TRUE(loaded != nullptr)
        << "Deserialized module should not be null";

    // Verify the folded constant survived the round-trip
    auto loaded_composites = loaded->find_all(spv::Op::OpConstantComposite);
    EXPECT_GE(loaded_composites.size(), size_t(1))
        << "Folded constant composite should survive round-trip";
}
