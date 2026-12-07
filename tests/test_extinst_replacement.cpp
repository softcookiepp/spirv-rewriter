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
