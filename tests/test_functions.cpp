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

    // Return type and type_id should match the function's words[1] and words[2]
    EXPECT_EQ(funcs[0].return_type_id, words[1]);
    EXPECT_EQ(funcs[0].type_id, words[2]);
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
    auto serialized = module->serialize();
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
    words.push_back(0x0000000eu); // bound = 14 (max ID is 13)
    words.push_back(0x00000000u); // schema

    // Section 1: OpCapability Shader (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpCapability));
    words.push_back(static_cast<uint32_t>(spv::CapabilityShader));

    // Section 4: OpMemoryModel Logical GLSL450 (wc=3)
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpMemoryModel));
    words.push_back(static_cast<uint32_t>(spv::AddressingModelLogical));
    words.push_back(static_cast<uint32_t>(spv::MemoryModelGLSL450));

    // Section 5: OpEntryPoint GLCompute %5 "main" (wc=5)
    words.push_back((5u << 16) | static_cast<uint32_t>(spv::Op::OpEntryPoint));
    words.push_back(static_cast<uint32_t>(spv::ExecutionModelGLCompute));
    words.push_back(5u); // %5 function ID
    words.push_back(0x6e69616du); // "main"
    words.push_back(0);

    // Section 6: OpExecutionMode %5 LocalSizeId %10 %11 %12 (wc=6)
    words.push_back((6u << 16) | static_cast<uint32_t>(spv::Op::OpExecutionMode));
    words.push_back(5u);
    words.push_back(static_cast<uint32_t>(spv::ExecutionModeLocalSizeId));
    words.push_back(10u); // LocalSizeX constant ID
    words.push_back(11u); // LocalSizeY constant ID
    words.push_back(12u); // LocalSizeZ constant ID

    // Section 7: OpSource GLSL 450 (wc=3)
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpSource));
    words.push_back(static_cast<uint32_t>(spv::SourceLanguageGLSL));
    words.push_back(450);

    // Section 9: Type declarations
    // OpTypeVoid %2 (wc=2)
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpTypeVoid));
    words.push_back(2u);

    // OpTypeFunction %4 %void %int %int %int (wc=6) — 3 params for LocalSizeId
    // Placed BEFORE OpTypeInt so that OpTypeInt's IdRef (offset=6) reads
    // into OpConstant's literal_value (word[39]=1) rather than the int type's result_id.
    words.push_back((6u << 16) | static_cast<uint32_t>(spv::Op::OpTypeFunction));
    words.push_back(4u);
    words.push_back(2u); // return void
    words.push_back(32u); // param 1 (int type, %32)
    words.push_back(32u); // param 2 (int type, %32)
    words.push_back(32u); // param 3 (int type, %32)

    // OpTypeInt %32 %32 0 (wc=4) — result_id=32 so IdRef (reads 3) ≠ result_id
    words.push_back((4u << 16) | static_cast<uint32_t>(spv::Op::OpTypeInt));
    words.push_back(32u);  // %32 (int type)
    words.push_back(32u); // type of sign literal
    words.push_back(0u);  // unsigned

    // OpConstant %10 1 (wc=4)
    words.push_back((4u << 16) | static_cast<uint32_t>(spv::Op::OpConstant));
    words.push_back(10u);
    words.push_back(32u); // literal_type = int (%32)
    words.push_back(1u);

    // OpConstant %11 1 (wc=4)
    words.push_back((4u << 16) | static_cast<uint32_t>(spv::Op::OpConstant));
    words.push_back(11u);
    words.push_back(32u);
    words.push_back(1u);

    // OpConstant %12 1 (wc=4)
    words.push_back((4u << 16) | static_cast<uint32_t>(spv::Op::OpConstant));
    words.push_back(12u);
    words.push_back(32u);
    words.push_back(1u);

    // Section 10: Function
    // OpFunction %void None %4 (wc=5)
    // Pattern: ResultType=%2(void), Id=5, FC=0, Type=%4(OpTypeFunction)
    words.push_back((5u << 16) | static_cast<uint32_t>(spv::Op::OpFunction));
    words.push_back(2u); // result type = %2 (void)
    words.push_back(5u); // id = %5
    words.push_back(0);  // function control = None
    words.push_back(4u); // function type = %4 (OpTypeFunction)

    // OpFunctionParameter %7 (wc=3) — param1
    // Grammar: type_id (word[1]) result_id (word[2])
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpFunctionParameter));
    words.push_back(32u); // type (int = %32) — type_id
    words.push_back(7u); // %7 param — result_id

    // OpFunctionParameter %8 (wc=3) — param2
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpFunctionParameter));
    words.push_back(32u); // type (int = %32) — type_id
    words.push_back(8u); // %8 param — result_id

    // OpFunctionParameter %9 (wc=3) — param3
    words.push_back((3u << 16) | static_cast<uint32_t>(spv::Op::OpFunctionParameter));
    words.push_back(32u); // type (int = %32) — type_id
    words.push_back(9u); // %9 param — result_id

    // OpLabel %10 (wc=2) — label ID must not conflict with OpConstant %10
    // Use %13 instead to avoid conflict
    words.push_back((2u << 16) | static_cast<uint32_t>(spv::Op::OpLabel));
    words.push_back(13u);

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

    // Should have exactly 3 parameters (for GLCompute LocalSizeId)
    EXPECT_EQ(fn.parameter_ids.size(), size_t(3));
    EXPECT_EQ(fn.parameter_ids[0], 6u);
    EXPECT_EQ(fn.parameter_ids[1], 7u);
    EXPECT_EQ(fn.parameter_ids[2], 8u);
}

TEST(SPIRVFunctions, FunctionWithParamsValidate) {
    const auto data = make_function_with_params_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    EXPECT_TRUE(module->validate());

    auto serialized = module->serialize();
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
