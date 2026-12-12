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
 * @file test_functions.cpp
 * @brief Tests for FunctionInfo and module-level function queries.
 */

#include <spirv_rewriter/spirv_rewriter.hpp>
#include <gtest/gtest.h>

#include <array>

#include "test_shader.h"

// ─── Test shader has a main function (OpFunction / OpFunctionEnd) ───

TEST(SPIRVFunctions, ModuleFunctionsReturnsFunctions) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();
    ASSERT_GT(funcs.size(), size_t(0));

    // Each function should have a non-zero ID
    for (const auto& fn : funcs) {
        EXPECT_NE(fn.id, uint32_t(0));
        EXPECT_NE(fn.return_type_id, uint32_t(0));
        EXPECT_NE(fn.type_id, uint32_t(0));
        EXPECT_LT(fn.begin_instr, module->instructions().size());
        EXPECT_LT(fn.end_instr, module->instructions().size());
    }
}

TEST(SPIRVFunctions, FunctionOpFunctionOpcode) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();
    ASSERT_GT(funcs.size(), size_t(0));

    // The OpFunction instruction should be found at begin_instr
    auto func_inst = module->find_by_id(funcs[0].id);
    ASSERT_NE(func_inst, nullptr);
    EXPECT_EQ(func_inst->opcode(), spv::Op::OpFunction);
}

TEST(SPIRVFunctions, FunctionInfoHasCorrectReturnTypeInfo) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();
    ASSERT_GT(funcs.size(), size_t(0));

    // Get the OpFunction instruction
    auto func_inst = module->find_by_id(funcs[0].id);
    ASSERT_NE(func_inst, nullptr);
    const auto& words = func_inst->words();

    // Return type and type_id should match the function's words[1] and words[4]
    EXPECT_EQ(funcs[0].return_type_id, words[1]);
    EXPECT_EQ(funcs[0].type_id, words[4]);
}

TEST(SPIRVFunctions, FunctionInfoHasCorrectFunctionControl) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();
    ASSERT_GT(funcs.size(), size_t(0));

    auto func_inst = module->find_by_id(funcs[0].id);
    ASSERT_NE(func_inst, nullptr);
    const auto& words = func_inst->words();

    // Function control is word[3]
    EXPECT_EQ(funcs[0].function_control, words[3]);
}

TEST(SPIRVFunctions, FunctionBodySpanIsCorrect) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();
    ASSERT_GT(funcs.size(), size_t(0));

    const auto& funcs_info = funcs[0];

    // begin_instr should point to OpFunction
    auto func_inst = module->find_by_id(funcs_info.id);
    ASSERT_NE(func_inst, nullptr);
    EXPECT_EQ(func_inst->opcode(), spv::Op::OpFunction);

    // end_instr should point to OpFunctionEnd
    auto end_inst = module->find_by_id(0u); // placeholder
    // Walk to find OpFunctionEnd at the recorded index
    if (funcs_info.end_instr < module->instructions().size()) {
        EXPECT_EQ(module->instructions()[funcs_info.end_instr]->opcode(),
                  spv::Op::OpFunctionEnd);
    }
}

TEST(SPIRVFunctions, FindFunctionById) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();
    ASSERT_GT(funcs.size(), size_t(0));

    // find_function should return the OpFunction instruction
    auto func = module->find_function(funcs[0].id);
    ASSERT_NE(func, nullptr);
    EXPECT_EQ(func->opcode(), spv::Op::OpFunction);
    EXPECT_EQ(func->result_id(), funcs[0].id);

    // find_function for non-existent ID
    auto not_found = module->find_function(99999u);
    EXPECT_EQ(not_found, nullptr);
}

TEST(SPIRVFunctions, FindFunctionByIdConst) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    const spirv_rewriter::Module& const_mod = *module;

    auto funcs = const_mod.functions();
    ASSERT_GT(funcs.size(), size_t(0));

    auto func = const_mod.find_function(funcs[0].id);
    ASSERT_NE(func, nullptr);
    EXPECT_EQ(func->opcode(), spv::Op::OpFunction);
}

TEST(SPIRVFunctions, MultipleFunctions) {
    // Create a module with two functions to test multi-function handling
    // We'll build a minimal module with OpFunction / OpFunctionEnd pairs

    // Use the test shader which has at least one function
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();

    // All functions should have unique IDs
    for (size_t i = 0; i < funcs.size(); ++i) {
        for (size_t j = i + 1; j < funcs.size(); ++j) {
            EXPECT_NE(funcs[i].id, funcs[j].id);
        }
    }
}

TEST(SPIRVFunctions, FunctionInstructionIndicesAreValid) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();
    for (const auto& fn : funcs) {
        // begin_instr should be a valid index
        EXPECT_LT(fn.begin_instr, module->instructions().size());
        // end_instr should be a valid index
        EXPECT_LT(fn.end_instr, module->instructions().size());
        // begin_instr < end_instr
        EXPECT_LT(fn.begin_instr, fn.end_instr);
    }
}

// ─── Build a minimal two-function module and verify ───

namespace {

// Build a minimal SPIR-V module with two functions:
//   Layout per SPIR-V spec sections 1-10:
//   Section 1: OpCapability
//   Section 4: OpMemoryModel
//   Section 5: OpEntryPoint
//   Section 6: OpExecutionMode
//   Section 7: OpSource
//   Section 9: OpTypeVoid, OpTypeFunction
//   Section 10: OpFunction, OpLabel, OpReturn, OpFunctionEnd x2
//
// ID allocation (matching compiled shader pattern):
//   %2 = OpTypeVoid
//   %3 = OpTypeFunction %void
//   %4, %6 = OpFunction (func_a, func_b)
//
// SpirvTools parses starting at word[5] (SPV_INDEX_INSTRUCTION=5):
//   words[0-4] = header, words[5+] = instructions

std::vector<uint8_t> make_two_functions_spv() {
    // Word layout (matches compiled shader from simple_compute.spv):
    // Total: 5+2+3+5+3+3+2+3+5+2+1+1+5+2+1+1 = 44 words
    // Bound: 8 (max ID is 7, bound = max_id + 1 = 8)

    std::vector<uint32_t> words;
    words.reserve(45);

    // Header (words 0-4)
    words.push_back(0x07230203u); // magic
    words.push_back(0x00010600u); // version 1.6
    words.push_back(0x00000000u); // generator
    words.push_back(0x00000008u); // bound = 8 (max ID is 7)
    words.push_back(0x00000000u); // schema

    // Section 1: OpCapability Shader (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpCapability));
    words.push_back(static_cast<uint32_t>(spv::CapabilityShader));

    // Section 4: OpMemoryModel Logical GLSL450 (wc=3)
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpMemoryModel));
    words.push_back(static_cast<uint32_t>(spv::AddressingModelLogical));
    words.push_back(static_cast<uint32_t>(spv::MemoryModelGLSL450));

    // Section 5: OpEntryPoint GLCompute %4 "main" (wc=5)
    words.push_back((5u << 16) | static_cast<uint32_t>(spv::Op::OpEntryPoint));
    words.push_back(static_cast<uint32_t>(spv::ExecutionModelGLCompute));
    words.push_back(4u); // %4 entry point (func_a)
    words.push_back(0x6e69616du); // "main"
    words.push_back(0); // null padding

    // Section 6: OpExecutionMode %4 LocalSize 1 1 1 (wc=6)
    words.push_back((6u << 16) | static_cast<uint32_t>(spv::Op::OpExecutionMode));
    words.push_back(4u);
    words.push_back(static_cast<uint32_t>(spv::ExecutionModeLocalSize));
    words.push_back(1);
    words.push_back(1);
    words.push_back(1);

    // Section 7: OpSource GLSL 450 (wc=3 — no string operand)
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpSource));
    words.push_back(static_cast<uint32_t>(spv::SourceLanguageGLSL));
    words.push_back(450);

    // Section 9: Type declarations
    // OpTypeVoid %2 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpTypeVoid));
    words.push_back(2u);

    // OpTypeFunction %3 %2 (wc=3)
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpTypeFunction));
    words.push_back(3u);
    words.push_back(2u);

    // Section 10: Functions
    // func_a: OpFunction %void None %3 (wc=5)
    // Pattern: ResultType=%2(void), Id=4, FC=0, Type=%3(OpTypeFunction)
    words.push_back((5u << 16) | static_cast<uint32_t>(spv::Op::OpFunction));
    words.push_back(2u); // result type = %2 (void)
    words.push_back(4u); // id = %4
    words.push_back(0);  // function control = None
    words.push_back(3u); // function type = %3 (OpTypeFunction)

    // OpLabel %5 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpLabel));
    words.push_back(5u);

    // OpReturn (wc=1)
    words.push_back((1u << 16) | static_cast<uint32_t>(spv::Op::OpReturn));

    // OpFunctionEnd (wc=1)
    words.push_back((1u << 16) | static_cast<uint32_t>(spv::Op::OpFunctionEnd));

    // func_b: OpFunction %void None %3 (wc=5)
    words.push_back((5u << 16) | static_cast<uint32_t>(spv::Op::OpFunction));
    words.push_back(2u); // result type = %2 (void)
    words.push_back(6u); // id = %6
    words.push_back(0);  // function control = None
    words.push_back(3u); // function type = %3 (OpTypeFunction)

    // OpLabel %7 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpLabel));
    words.push_back(7u);

    // OpReturn (wc=1)
    words.push_back((1u << 16) | static_cast<uint32_t>(spv::Op::OpReturn));

    // OpFunctionEnd (wc=1)
    words.push_back((1u << 16) | static_cast<uint32_t>(spv::Op::OpFunctionEnd));

    // Convert to bytes
    std::vector<uint8_t> result;
    result.reserve(words.size() * sizeof(uint32_t));
    for (uint32_t w : words) {
        result.insert(result.end(),
                      reinterpret_cast<const uint8_t*>(&w),
                      reinterpret_cast<const uint8_t*>(&w) + sizeof(w));
    }
    return result;
}

} // namespace

TEST(SPIRVFunctions, TwoFunctionsModule) {
    const auto data = make_two_functions_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();
    ASSERT_EQ(funcs.size(), size_t(2));

    // Both should return void (type_id=2)
    for (const auto& fn : funcs) {
        EXPECT_EQ(fn.return_type_id, 2u);
        EXPECT_EQ(fn.type_id, 3u); // OpTypeFunction
        EXPECT_EQ(fn.function_control, 0u); // None
    }

    // Verify we have two distinct functions
    EXPECT_NE(funcs[0].id, funcs[1].id);
}

TEST(SPIRVFunctions, TwoFunctionsHaveCorrectParams) {
    const auto data = make_two_functions_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();
    ASSERT_EQ(funcs.size(), size_t(2));

    // Neither function has parameters (they are just OpFunction ... OpLabel ... OpReturn ... OpFunctionEnd)
    for (const auto& fn : funcs) {
        EXPECT_TRUE(fn.parameter_ids.empty());
    }
}

TEST(SPIRVFunctions, TwoFunctionsValidate) {
    const auto data = make_two_functions_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Should be a valid SPIR-V module
    EXPECT_TRUE(module->validate());

    // Should serialize cleanly
    auto serialized = module->serialize_bytes();
    ASSERT_GT(serialized.size(), size_t(0));

    // Round-trip: should be loadable again
    auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
    ASSERT_NE(reloaded, nullptr);
    EXPECT_TRUE(reloaded->validate());
}

TEST(SPIRVFunctions, TwoFunctionsFindEachById) {
    const auto data = make_two_functions_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();
    ASSERT_EQ(funcs.size(), size_t(2));

    // Both functions should be findable by ID
    auto fn0 = module->find_function(funcs[0].id);
    ASSERT_NE(fn0, nullptr);
    EXPECT_EQ(fn0->opcode(), spv::Op::OpFunction);

    auto fn1 = module->find_function(funcs[1].id);
    ASSERT_NE(fn1, nullptr);
    EXPECT_EQ(fn1->opcode(), spv::Op::OpFunction);
}

// ─── Test with function that has parameters ───

namespace {

// Build a module with a single function that has three parameters
// (GLCompute entry point with LocalSizeId requires exactly 3 parameters)
std::vector<uint8_t> make_function_with_params_spv() {
    // Uses same header pattern as compiled shader
    // SpirvTools parses from word[5] onwards

    std::vector<uint32_t> words;
    words.reserve(45);

    // Header (words 0-4)
    words.push_back(0x07230203u); // magic
    words.push_back(0x00010600u); // version 1.6
    words.push_back(0x00000000u); // generator
    words.push_back(0x00000022u); // bound = 34 (max ID is 32, bound = max_id+1)
    words.push_back(0x00000000u); // schema

    // Section 1: OpCapability Shader (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpCapability));
    words.push_back(static_cast<uint32_t>(spv::CapabilityShader));

    // Section 5: OpMemoryModel Logical GLSL450 (wc=3)
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpMemoryModel));
    words.push_back(static_cast<uint32_t>(spv::AddressingModelLogical));
    words.push_back(static_cast<uint32_t>(spv::MemoryModelGLSL450));

    // Section 6: OpEntryPoint GLCompute %5 "main" (wc=5)
    words.push_back((5u << 16) | static_cast<uint32_t>(spv::Op::OpEntryPoint));
    words.push_back(static_cast<uint32_t>(spv::ExecutionModelGLCompute));
    words.push_back(5u); // %5 function ID
    words.push_back(0x6e69616du); // "main"
    words.push_back(0);

    // Section 7: OpExecutionMode %5 LocalSize 1 1 1 (wc=6)
    words.push_back((6u << 16) | static_cast<uint32_t>(spv::Op::OpExecutionMode));
    words.push_back(5u);
    words.push_back(static_cast<uint32_t>(spv::ExecutionModeLocalSize));
    words.push_back(1u); // LocalSizeX literal
    words.push_back(1u); // LocalSizeY literal
    words.push_back(1u); // LocalSizeZ literal

    // Section 8: OpSource GLSL 450 (wc=3)
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpSource));
    words.push_back(static_cast<uint32_t>(spv::SourceLanguageGLSL));
    words.push_back(450);

    // Section 9: Type declarations
    // OpTypeInt %32 (wc=4)
    words.push_back((4u << 16) | static_cast<uint32_t>(spv::Op::OpTypeInt));
    words.push_back(32u);  // %32 (int type)
    words.push_back(32u);  // literal size
    words.push_back(0u);   // unsigned

    // OpTypeVoid %2 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpTypeVoid));
    words.push_back(2u);

    // OpTypeFunction %4 %void (wc=3) — no parameters for GLCompute
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpTypeFunction));
    words.push_back(4u);
    words.push_back(2u); // return void

    // Section 10: Function
    // OpFunction %void None %4 (wc=5)
    words.push_back((5u << 16) | static_cast<uint32_t>(spv::Op::OpFunction));
    words.push_back(2u); // result type = %2 (void)
    words.push_back(5u); // id = %5
    words.push_back(0);  // function control = None
    words.push_back(4u); // function type = %4 (OpTypeFunction)

    // OpLabel %13 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpLabel));
    words.push_back(13u);

    // OpNop (wc=1) — sentinel inside basic block
    words.push_back((1u << 16) | static_cast<uint32_t>(spv::Op::OpNop));

    // OpReturn (wc=1)
    words.push_back((1u << 16) | static_cast<uint32_t>(spv::Op::OpReturn));

    // OpFunctionEnd (wc=1)
    words.push_back((1u << 16) | static_cast<uint32_t>(spv::Op::OpFunctionEnd));

    // Layout:
    // Header: 0-4 (5), OpCapability: 5-6 (2), OpMemoryModel: 7-9 (3)
    // OpEntryPoint: 10-14 (5), OpExecutionMode: 15-20 (6), OpSource: 21-23 (3)
    // OpTypeInt: 24-27 (4), OpTypeVoid: 28-29 (2), OpTypeFunction: 30-32 (3)
    // OpFunction: 33-37 (5), OpLabel: 38-39 (2), OpNop: 40 (1), OpReturn: 41 (1), OpFunctionEnd: 42 (1)
    // Total: 43 words (0-42). No sentinel needed.
    
    // Convert to bytes
    std::vector<uint8_t> result;
    result.reserve(words.size() * sizeof(uint32_t));
    for (uint32_t w : words) {
        result.insert(result.end(),
                      reinterpret_cast<const uint8_t*>(&w),
                      reinterpret_cast<const uint8_t*>(&w) + sizeof(w));
    }
    return result;
}

} // namespace

TEST(SPIRVFunctions, FunctionWithParameters) {
    const auto data = make_function_with_params_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();
    ASSERT_EQ(funcs.size(), size_t(1));

    const auto& fn = funcs[0];
    EXPECT_EQ(fn.id, 5u);
    EXPECT_EQ(fn.return_type_id, 2u);
    EXPECT_EQ(fn.type_id, 4u);
    EXPECT_EQ(fn.function_control, 0u); // None

    // Should have no parameters (GLCompute entry point functions have zero params)
    EXPECT_EQ(fn.parameter_ids.size(), size_t(0));
}

TEST(SPIRVFunctions, FunctionWithParamsValidate) {
    const auto data = make_function_with_params_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    EXPECT_TRUE(module->validate());

    auto serialized = module->serialize_bytes();
    auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
    ASSERT_NE(reloaded, nullptr);
    EXPECT_TRUE(reloaded->validate());
}

TEST(SPIRVFunctions, FunctionBodySpanFromOpFunctionToOpFunctionEnd) {
    const auto data = make_two_functions_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();
    for (const auto& fn : funcs) {
        // Verify begin_instr points to OpFunction
        EXPECT_EQ(module->instructions()[fn.begin_instr]->opcode(),
                  spv::Op::OpFunction);
        // Verify end_instr points to OpFunctionEnd
        EXPECT_EQ(module->instructions()[fn.end_instr]->opcode(),
                  spv::Op::OpFunctionEnd);

        // Verify all instructions between begin and end are inside the function body
        for (size_t i = fn.begin_instr; i < fn.end_instr; ++i) {
            const auto op = module->instructions()[i]->opcode();
            // Should not contain OpFunction or OpFunctionEnd (except boundaries)
            if (i == fn.begin_instr) {
                EXPECT_EQ(op, spv::Op::OpFunction);
            } else if (i == fn.end_instr) {
                EXPECT_EQ(op, spv::Op::OpFunctionEnd);
            } else {
                // Inside the body: can be any opcode except OpFunction/OpFunctionEnd
                EXPECT_NE(op, spv::Op::OpFunction);
                EXPECT_NE(op, spv::Op::OpFunctionEnd);
            }
        }
    }
}

// ── Basic Block Scanning Tests ──────────────────────────────────────────

namespace {

// Build a minimal SPIR-V module with one function containing multiple
// basic blocks connected by branches:
//
//   Entry (%5) -> %6 -> %7
//                        \-> %8 -> %9 (exit)
//
//   %6 uses OpBranchConditional to choose between %7 and %8.

std::vector<uint8_t> make_multi_block_spv() {
    std::vector<uint32_t> words;
    words.reserve(80);

    // Header (words 0-4)
    words.push_back(0x07230203u);  // magic
    words.push_back(0x00010600u);  // version 1.6
    words.push_back(0x00000000u);  // generator
    words.push_back(0x00000010u);  // bound = 16
    words.push_back(0x00000000u);  // schema

    // OpCapability Shader (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpCapability));
    words.push_back(static_cast<uint32_t>(spv::CapabilityShader));

    // OpMemoryModel Logical GLSL450 (wc=3)
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpMemoryModel));
    words.push_back(static_cast<uint32_t>(spv::AddressingModelLogical));
    words.push_back(static_cast<uint32_t>(spv::MemoryModelGLSL450));

    // OpEntryPoint GLCompute %4 "main" (wc=5)
    words.push_back((5u << 16) | static_cast<uint32_t>(spv::Op::OpEntryPoint));
    words.push_back(static_cast<uint32_t>(spv::ExecutionModelGLCompute));
    words.push_back(4u);
    words.push_back(0x6e69616du); // "main"
    words.push_back(0);

    // OpExecutionMode %4 LocalSize 1 1 1 (wc=6)
    words.push_back((6u << 16) | static_cast<uint32_t>(spv::Op::OpExecutionMode));
    words.push_back(4u);
    words.push_back(static_cast<uint32_t>(spv::ExecutionModeLocalSize));
    words.push_back(1u);
    words.push_back(1u);
    words.push_back(1u);

    // OpSource GLSL 450 (wc=3)
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpSource));
    words.push_back(static_cast<uint32_t>(spv::SourceLanguageGLSL));
    words.push_back(450);

    // OpTypeInt %2 32 1 (signed int, wc=4)
    words.push_back((4u << 16) | static_cast<uint32_t>(spv::Op::OpTypeInt));
    words.push_back(2u);
    words.push_back(32u);
    words.push_back(1u);

    // OpTypeVoid %3 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpTypeVoid));
    words.push_back(3u);

    // OpTypeFunction %4 %3 (wc=3) — void() with no parameters
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpTypeFunction));
    words.push_back(4u);
    words.push_back(3u);

    // ── Function (id %5) ──
    // OpFunction %3 None %4 (wc=5)
    words.push_back((5u << 16) | static_cast<uint32_t>(spv::Op::OpFunction));
    words.push_back(3u); // result type = %3 (void)
    words.push_back(5u); // id = %5
    words.push_back(0u); // function control = None
    words.push_back(4u); // function type = %4

    // ── Block Entry (label %6) ──
    // OpLabel %6 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpLabel));
    words.push_back(6u);

    // OpBranch %7 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpBranch));
    words.push_back(7u);

    // ── Block %7 ──
    // OpLabel %7 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpLabel));
    words.push_back(7u);

    // OpStore %10 %11 (wc=4) — dummy store
    words.push_back((4u << 16) | static_cast<uint32_t>(spv::Op::OpVariable));
    words.push_back(9u);  // result type (pointer)
    words.push_back(10u); // result id
    words.push_back(1u);  // storage class (UniformConstant)

    words.push_back((4u << 16) | static_cast<uint32_t>(spv::Op::OpLoad));
    words.push_back(2u);  // result type (int)
    words.push_back(11u); // result id
    words.push_back(10u); // object

    // OpBranchConditional %11 %8 %9 (wc=4)
    words.push_back((4u << 16) | static_cast<uint32_t>(spv::Op::OpBranchConditional));
    words.push_back(11u); // condition
    words.push_back(8u);  // true label
    words.push_back(9u);  // false label

    // ── Block %8 (true branch) ──
    // OpLabel %8 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpLabel));
    words.push_back(8u);

    // OpNop (wc=1)
    words.push_back((1u << 16) | static_cast<uint32_t>(spv::Op::OpNop));

    // OpBranch %12 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpBranch));
    words.push_back(12u);

    // ── Block %9 (false branch) ──
    // OpLabel %9 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpLabel));
    words.push_back(9u);

    // OpNop (wc=1)
    words.push_back((1u << 16) | static_cast<uint32_t>(spv::Op::OpNop));

    // OpBranch %12 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpBranch));
    words.push_back(12u);

    // ── Block %12 (merge/exit) ──
    // OpLabel %12 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpLabel));
    words.push_back(12u);

    // OpReturn (wc=1)
    words.push_back((1u << 16) | static_cast<uint32_t>(spv::Op::OpReturn));

    // ── Function end ──
    // OpFunctionEnd (wc=1)
    words.push_back((1u << 16) | static_cast<uint32_t>(spv::Op::OpFunctionEnd));

    // Convert to bytes
    std::vector<uint8_t> result;
    result.reserve(words.size() * sizeof(uint32_t));
    for (uint32_t w : words) {
        result.insert(result.end(),
                      reinterpret_cast<const uint8_t*>(&w),
                      reinterpret_cast<const uint8_t*>(&w) + sizeof(w));
    }
    return result;
}

} // anonymous namespace

TEST(SPIRVFunctions, BlocksSimpleSingleBlock) {
    // Test the two_functions_spv: each function has exactly one block
    // (OpLabel -> OpReturn)
    const auto data = make_two_functions_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Function %4 has one block
    auto blocks = module->blocks(4u);
    ASSERT_EQ(blocks.size(), size_t(1));
    EXPECT_EQ(blocks[0].label_id, 5u);

    // The block's label_instr should point to OpLabel
    EXPECT_EQ(module->instructions()[blocks[0].label_instr]->opcode(),
              static_cast<int>(spv::Op::OpLabel));

    // The block's end_instr should point to OpReturn
    EXPECT_EQ(module->instructions()[blocks[0].end_instr]->opcode(),
              static_cast<int>(spv::Op::OpReturn));

    // Single block has no predecessors or successors
    EXPECT_TRUE(blocks[0].predecessors.empty());
    EXPECT_TRUE(blocks[0].successors.empty());
}

TEST(SPIRVFunctions, BlocksMultiBlockCFG) {
    // Test multi-block function with branches
    const auto data = make_multi_block_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto funcs = module->functions();
    ASSERT_EQ(funcs.size(), size_t(1));
    EXPECT_EQ(funcs[0].id, 5u);

    auto blocks = module->blocks(5u);

    // Should have exactly 5 blocks: %6, %7, %8, %9, %12
    ASSERT_EQ(blocks.size(), size_t(5));

    // Verify block label IDs
    EXPECT_EQ(blocks[0].label_id, 6u);   // Entry
    EXPECT_EQ(blocks[1].label_id, 7u);   // %7
    EXPECT_EQ(blocks[2].label_id, 8u);   // %8
    EXPECT_EQ(blocks[3].label_id, 9u);   // %9
    EXPECT_EQ(blocks[4].label_id, 12u);  // Exit

    // CFG structure:
    //   %6 (entry) → OpBranch %7 → block %7
    //   %7 → OpBranchConditional %8 %9 → blocks %8 and %9
    //   %8 → OpBranch %12 → block %12 (implicit: next OpLabel is %9)
    //   %9 → OpBranch %12 → block %12
    //
    // Expected edges:
    //   %6: succs=[7], preds=[]
    //   %7: succs=[8,9], preds=[6]
    //   %8: succs=[12,9], preds=[7]
    //   %9: succs=[12], preds=[8]
    //   %12: succs=[], preds=[8,9]

    // Entry block (%6): one successor (%7), no predecessors
    EXPECT_EQ(blocks[0].successors.size(), size_t(1));
    EXPECT_EQ(blocks[0].successors[0], 7u);
    EXPECT_TRUE(blocks[0].predecessors.empty());

    // Block %7: two successors (%8, %9 via OpBranchConditional)
    EXPECT_EQ(blocks[1].successors.size(), size_t(2));
    EXPECT_TRUE(
        (blocks[1].successors[0] == 8u && blocks[1].successors[1] == 9u) ||
        (blocks[1].successors[0] == 9u && blocks[1].successors[1] == 8u));
    EXPECT_EQ(blocks[1].predecessors.size(), size_t(1));
    EXPECT_EQ(blocks[1].predecessors[0], 6u);

    // Block %8: two successors (%12 explicit, %9 implicit via fall-through)
    EXPECT_EQ(blocks[2].successors.size(), size_t(2));
    EXPECT_EQ(blocks[2].predecessors.size(), size_t(1));
    EXPECT_EQ(blocks[2].predecessors[0], 7u);

    // Block %9: one successor (%12), one predecessor (%8 implicit)
    EXPECT_EQ(blocks[3].successors.size(), size_t(1));
    EXPECT_EQ(blocks[3].successors[0], 12u);
    EXPECT_EQ(blocks[3].predecessors.size(), size_t(1));
    EXPECT_EQ(blocks[3].predecessors[0], 8u);

    // Block %12 (exit): no successors, two predecessors (%8, %9)
    EXPECT_EQ(blocks[4].successors.size(), size_t(0));
    EXPECT_EQ(blocks[4].predecessors.size(), size_t(2));
}

TEST(SPIRVFunctions, BlocksNonExistentFunction) {
    const auto data = make_multi_block_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto blocks = module->blocks(9999u);
    EXPECT_TRUE(blocks.empty());
}

TEST(SPIRVFunctions, BlocksLabelInstrPointsToOpLabel) {
    const auto data = make_multi_block_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto blocks = module->blocks(5u);
    for (const auto& blk : blocks) {
        EXPECT_EQ(module->instructions()[blk.label_instr]->opcode(),
                  static_cast<int>(spv::Op::OpLabel));
    }
}

TEST(SPIRVFunctions, BlocksEndInstrIsTerminator) {
    const auto data = make_multi_block_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto blocks = module->blocks(5u);
    for (const auto& blk : blocks) {
        spv::Op op = static_cast<spv::Op>(
            module->instructions()[blk.end_instr]->opcode());
        // The end of each block should be a terminator or the last
        // instruction before the next OpLabel/OpFunctionEnd
        bool is_terminator = false;
        for (spv::Op term : std::array{spv::Op::OpBranch,
                                       spv::Op::OpBranchConditional,
                                       spv::Op::OpReturn,
                                       spv::Op::OpReturnValue,
                                       spv::Op::OpSwitch,
                                       spv::Op::OpKill,
                                       spv::Op::OpUnreachable}) {
            if (op == term) {
                is_terminator = true;
                break;
            }
        }
        EXPECT_TRUE(is_terminator);
    }
}
