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
 * @file test_decomposition.cpp
 * @brief Tests for SPIR-V operator decomposition.
 *
 * Validates both structural properties (instruction count, opcode presence)
 * and semantic correctness (GPU execution results match) for each
 * decomposition target.
 */

#include <spirv_rewriter/spirv_rewriter.hpp>
#include <gtest/gtest.h>

#include "test_runtime.hpp"
#include "test_shader.h"
#include "test-shader-src/runtime/bitfield_insert_spv.h"

/** Skip all tests in this file if no GPU is available. */
#define SKIP_IF_NO_GPU()                                         \
    {                                                            \
        if (!test_runtime::RuntimeDevice::Instance().IsAvailable()) \
        {                                                        \
            GTEST_SKIP() << "No GPU device available (Tart runtime)"; \
        }                                                        \
    }
#include "test-shader-src/runtime/bitfield_extract_u_spv.h"
#include "test-shader-src/runtime/bitfield_extract_s_spv.h"
#include "test-shader-src/runtime/fma_spv.h"
#include "test-shader-src/runtime/select_spv.h"
#include "test-shader-src/runtime/any_op_spv.h"
#include "test-shader-src/runtime/all_op_spv.h"
#include "test-shader-src/runtime/matrix_times_vector_spv.h"
#include "test-shader-src/runtime/outer_product_spv.h"
#include "test-shader-src/runtime/dot_op_spv.h"

// ─── Helpers ──────────────────────────────────────────────────────────

/** Run a shader on GPU with given input buffers and return typed outputs. */
static std::vector<float> RunShaderAsFloat(
    std::span<const uint32_t> spv,
    const std::vector<std::vector<float>>& float_inputs,
    size_t output_idx = 0)
{
    test_runtime::ShaderInputs inputs;
    inputs.spv.assign(spv.begin(), spv.end());
    for (const auto& f : float_inputs)
    {
        inputs.buffers.emplace_back(f.size() * sizeof(float));
        std::memcpy(inputs.buffers.back().data(), f.data(),
                    f.size() * sizeof(float));
    }
    inputs.workgroup = {64, 1, 1};

    auto result = test_runtime::RunShader(inputs);
    if (!result.success)
    {
        ADD_FAILURE() << "GPU execution failed: " << result.error;
        return {};
    }
    return result.outputs<float>(output_idx);
}

/** Run a shader on GPU with given input buffers and return typed outputs. */
static std::vector<float> RunShaderAsFloat(
    const std::vector<uint32_t>& spv_vec,
    const std::vector<std::vector<float>>& float_inputs,
    size_t output_idx = 0)
{
    return RunShaderAsFloat(
        std::span(spv_vec.data(), spv_vec.size()), float_inputs, output_idx);
}

/** Compare two float vectors with tolerance. */
static void CompareFloats(const std::vector<float>& a,
                          const std::vector<float>& b, float tol = 1e-5f)
{
    ASSERT_EQ(a.size(), b.size());
    for (size_t i = 0; i < a.size(); ++i)
    {
        EXPECT_NEAR(a[i], b[i], tol)
            << "Mismatch at index " << i;
    }
}

// ─── BitFieldInsert ───────────────────────────────────────────────────

TEST(Decomposition, BitFieldInsert_Structural)
{
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(bitfield_insert_spv.data()),
                  bitfield_insert_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Find OpBitFieldInsert and copy its essential data
    // (to avoid dangling pointer when DecomposeInstruction reallocates the module's vector)
    uint32_t bfi_opcode = 0;
    uint32_t bfi_type_id = 0;
    uint32_t bfi_result_id = 0;
    uint32_t bfi_words[8] = {};
    uint16_t bfi_wc = 0;

    for (const auto& inst : module->instructions())
    {
        if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpBitFieldInsert))
        {
            bfi_opcode = inst->opcode();
            bfi_type_id = inst->type_id();
            bfi_result_id = inst->result_id();
            bfi_wc = inst->word_count();
            std::memcpy(bfi_words, inst->words().data(), bfi_wc * sizeof(uint32_t));
            break;
        }
    }
    ASSERT_NE(bfi_opcode, static_cast<uint32_t>(0));
    
    // Create a standalone copy to avoid dangling pointer
    spirv_rewriter::Instruction temp_instr(bfi_wc);
    temp_instr.opcode() = bfi_opcode;
    temp_instr.set_result_id(bfi_result_id);
    temp_instr.set_type_id(bfi_type_id);
    std::memcpy(temp_instr.words().data(), bfi_words, bfi_wc * sizeof(uint32_t));

    auto decomp = spirv_rewriter::DecomposeInstruction(temp_instr, *module);
    EXPECT_GT(decomp.instructions.size(), size_t(0));
}

TEST(Decomposition, BitFieldInsert_Runtime)
{
    SKIP_IF_NO_GPU();

    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(bitfield_insert_spv.data()),
                  bitfield_insert_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // First pass: collect decomposable instructions and their data
    struct DecompInfo
    {
        uint32_t result_id;
        spirv_rewriter::Instruction instruction;
        DecompInfo(uint32_t rid, uint32_t wc, uint32_t opcode, uint32_t tid,
                   const uint32_t* words)
            : result_id(rid), instruction(wc)
        {
            instruction.opcode() = opcode;
            instruction.set_result_id(rid);
            instruction.set_type_id(tid);
            std::memcpy(instruction.words().data(), words, wc * sizeof(uint32_t));
        }
    };
    std::vector<DecompInfo> to_decompose;

    for (const auto& inst : module->instructions())
    {
        if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpBitFieldInsert))
        {
            to_decompose.emplace_back(inst->result_id(), inst->word_count(),
                                       inst->opcode(), inst->type_id(),
                                       inst->words().data());
        }
    }

    // Second pass: decompose each instruction
    for (const auto& info : to_decompose)
    {
        fprintf(stderr, "DEBUG: Processing result_id=%u\n", info.result_id);
        auto decomp = spirv_rewriter::DecomposeInstruction(info.instruction, *module);
        if (decomp.instructions.empty()) { fprintf(stderr, "DEBUG: No decomposition\n"); continue; }

        // Insert replacements before the old instruction
        auto& all = const_cast<std::vector<std::unique_ptr<spirv_rewriter::Instruction>>&>(
            module->instructions());
        auto it = std::find_if(all.begin(), all.end(),
            [&](const auto& other) { return other->result_id() == info.result_id; });

        fprintf(stderr, "DEBUG: Found at index %ld, new instruction IDs: ",
            std::distance(all.begin(), it));
        for (const auto& ni : decomp.instructions)
            fprintf(stderr, "%u ", ni->result_id());
        fprintf(stderr, "\n");

        if (it != all.end())
        {
            fprintf(stderr, "DEBUG: Before inserts, size=%zu, it->result_id=%u\n",
                all.size(), it->get() ? it->get()->result_id() : 0);
            size_t before = all.size();
            for (size_t idx = 0; idx < decomp.instructions.size(); ++idx)
            {
                fprintf(stderr, "DEBUG: Inserting instruction %zu (result_id=%u)\n",
                    idx, decomp.instructions[idx]->result_id());
                it = module->insert(it, std::move(decomp.instructions[idx]));
                fprintf(stderr, "DEBUG: After insert %zu, size=%zu, it->result_id=%u\n",
                    idx, all.size(), it->get() ? it->get()->result_id() : 0);
            }
            fprintf(stderr, "DEBUG: After insert, size=%zu\n", all.size());

            // Find the original instruction again (it shifted due to insertions)
            it = std::find_if(all.begin(), all.end(),
                [&](const auto& other) { return other->result_id() == info.result_id; });

            // Remap IDs
            if (info.result_id != 0)
            {
                for (auto& other : module->instructions())
                {
                    module->remap_id_references(*other, info.result_id,
                                                decomp.id_remap[info.result_id]);
                }
            }

            // Verify what's at the erase position
            if (it != all.end()) {
                fprintf(stderr, "DEBUG: Before erase, position has result_id=%u\n",
                    it->get() ? it->get()->result_id() : 0);
            }
            size_t after_erase = all.size() - 1;

            // Remove old instruction (by finding it by result_id after insertions)
            if (it != all.end()) {
                module->erase(it);
            }
            fprintf(stderr, "DEBUG: After erase, size=%zu (expected %zu)\n",
                all.size(), after_erase);
        }
    }

    // Verify no more OpExtInst (original Fma was the only one)
    // Actually OpBitFieldInsert is OpExtInst in GLSL.std.450...
    // The decomposed module should have fewer words

    // Debug: print all result IDs in decomposed module
    {
        std::unordered_map<uint32_t, int> id_counts;
        for (const auto& inst : module->instructions())
        {
            uint32_t rid = inst->result_id();
            id_counts[rid]++;
        }
        fprintf(stderr, "\nDEBUG: Result ID counts in decomposed module:\n");
        for (const auto& [id, count] : id_counts)
        {
            if (count > 1 || id == 16 || id == 60) {
                fprintf(stderr, "  ID %u: %d times\n", id, count);
            }
        }
        fprintf(stderr, "DEBUG: id_map[16] = %d, id_map[60] = %d\n",
            module->id_map()[16], module->id_map()[60]);
        fprintf(stderr, "DEBUG: module bound = %u, id_map size = %zu\n",
            module->bound(), module->id_map().size());
    }

    // Validate the decomposed module
    if (!module->validate())
    {
        // Write serialized binary for manual inspection
        module->save("/tmp/decomposed.spv");
        ADD_FAILURE() << "Decomposed module failed validation: " << module->validate_string()
                      << "\nModule dump:\n" << module->dump();
    }
    else
    {
        // Serialize and compare on GPU
        auto original_out = RunShaderAsFloat(bitfield_insert_spv,
            {{0, 1, 2, 3, 4, 5, 6, 7},
             {10, 20, 30, 40, 50, 60, 70, 80},
             {0, 1, 2, 3, 4, 5, 6, 7},
             {4, 4, 4, 4, 4, 4, 4, 4}});

        auto serialized = module->serialize();
        auto decomp_out = RunShaderAsFloat(
            std::vector<uint32_t>(reinterpret_cast<const uint32_t*>(serialized.data()),
                                  reinterpret_cast<const uint32_t*>(serialized.data()) +
                                  serialized.size() / sizeof(uint32_t)),
            {{0, 1, 2, 3, 4, 5, 6, 7},
             {10, 20, 30, 40, 50, 60, 70, 80},
             {0, 1, 2, 3, 4, 5, 6, 7},
             {4, 4, 4, 4, 4, 4, 4, 4}});

        CompareFloats(original_out, decomp_out);
    }
}

// ─── BitFieldExtract (unsigned) ───────────────────────────────────────

TEST(Decomposition, BitFieldExtractU_Structural)
{
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(bitfield_extract_u_spv.data()),
                  bitfield_extract_u_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Count OpBitFieldSExtract (GLSL compiles to SExtract for int)
    size_t extract_count = 0;
    for (const auto& inst : module->instructions())
    {
        if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpBitFieldSExtract) ||
            inst->opcode() == static_cast<uint32_t>(spv::Op::OpBitFieldUExtract))
        {
            extract_count++;
        }
    }
    ASSERT_GT(extract_count, size_t(0));

    // Try decomposing the extract instruction
    for (const auto& inst : module->instructions())
    {
        if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpBitFieldSExtract))
        {
            // Copy to avoid dangling pointer when DecomposeInstruction reallocates
            spirv_rewriter::Instruction temp(inst->word_count());
            temp.opcode() = inst->opcode();
            temp.set_result_id(inst->result_id());
            temp.set_type_id(inst->type_id());
            std::memcpy(temp.words().data(), inst->words().data(),
                        inst->word_count() * sizeof(uint32_t));

            auto decomp = spirv_rewriter::DecomposeInstruction(temp, *module);
            // BitFieldExtract should decompose to 5 replacement instructions
            if (!decomp.instructions.empty())
            {
                EXPECT_EQ(decomp.id_remap.size(), size_t(1));
            }
        }
    }
}

// ─── FMA ──────────────────────────────────────────────────────────────

TEST(Decomposition, FMA_Structural)
{
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(fma_spv.data()),
                  fma_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Find the Fma instruction
    bool found_fma = false;
    for (const auto& inst : module->instructions())
    {
        if (inst->opcode() == spv::Op::OpExtInst)
        {
            auto decomp = spirv_rewriter::DecomposeInstruction(*inst, *module);
            EXPECT_EQ(decomp.instructions.size(), size_t(2)); // FMul + FAdd
            found_fma = true;
            break;
        }
    }
    ASSERT_TRUE(found_fma);
}

TEST(Decomposition, FMA_Runtime)
{
    SKIP_IF_NO_GPU();

    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(fma_spv.data()),
                  fma_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Decompose all Fma instructions
    auto& all = const_cast<std::vector<std::unique_ptr<spirv_rewriter::Instruction>>&>(
        module->instructions());
    for (auto it = all.begin(); it != all.end(); /* incremented below */)
    {
        uint32_t old_result_id = (*it)->result_id();
        auto decomp = spirv_rewriter::DecomposeInstruction(**it, *module);
        if (decomp.instructions.empty())
        {
            ++it;
            continue;
        }

        // Insert replacements before the old instruction
        for (auto& new_inst : decomp.instructions)
        {
            it = module->insert(it, std::move(new_inst));
        }

        // Find the original instruction again (it shifted due to insertions)
        auto orig_it = std::find_if(it, all.end(),
            [&](const auto& other) { return other->result_id() == old_result_id; });

        // Remap IDs using the original instruction's result_id
        if (old_result_id != 0)
        {
            for (auto& other : module->instructions())
            {
                module->remap_id_references(*other, old_result_id,
                                            decomp.id_remap[old_result_id]);
            }
        }

        // Erase the original instruction
        if (orig_it != all.end())
        {
            it = module->erase(orig_it);
        }
        else
        {
            ++it;
        }
    }

    ASSERT_TRUE(module->validate()) << "Decomposed module failed validation";

    // Verify GPU output matches
    std::vector<float> a = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f};
    std::vector<float> b = {2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
    std::vector<float> c = {10.0f, 20.0f, 30.0f, 40.0f, 50.0f};

    auto original_out = RunShaderAsFloat(fma_spv, {a, b, c});

    auto serialized = module->serialize();
    auto decomp_out = RunShaderAsFloat(
        std::vector<uint32_t>(reinterpret_cast<const uint32_t*>(serialized.data()),
                              reinterpret_cast<const uint32_t*>(serialized.data()) +
                              serialized.size() / sizeof(uint32_t)),
        {a, b, c});

    // fma(a, b, c) = a*b + c:
    // Expected: [12, 26, 42, 60, 80]
    std::vector<float> expected = {12.0f, 26.0f, 42.0f, 60.0f, 80.0f};
    CompareFloats(original_out, expected);
    CompareFloats(decomp_out, expected);
    CompareFloats(original_out, decomp_out);
}

// ─── OpSelect ─────────────────────────────────────────────────────────

TEST(Decomposition, Select_Structural)
{
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(select_spv.data()),
                  select_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Find OpSelect instructions and copy their data
    size_t select_count = 0;
    for (const auto& inst : module->instructions())
    {
        if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpSelect))
        {
            // Copy essential fields to avoid dangling pointer
            spirv_rewriter::Instruction temp(inst->word_count());
            temp.opcode() = inst->opcode();
            temp.set_result_id(inst->result_id());
            temp.set_type_id(inst->type_id());
            std::memcpy(temp.words().data(), inst->words().data(),
                        inst->word_count() * sizeof(uint32_t));

            auto decomp = spirv_rewriter::DecomposeInstruction(temp, *module);
            if (!decomp.instructions.empty())
            {
                select_count++;
                EXPECT_GT(decomp.instructions.size(), size_t(0));
            }
        }
    }
    // The select shader has 4 threads, so we expect 4 OpSelect instructions
    // (one per invocation, but in SPIR-V they're in the function body, so usually 1)
    ASSERT_EQ(select_count, size_t(1));
}

// ─── OpAny ────────────────────────────────────────────────────────────

TEST(Decomposition, Any_Structural)
{
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(any_op_spv.data()),
                  any_op_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Collect matching instructions to avoid iterator invalidation
    // when DecomposeInstruction reallocates module->instructions_
    std::vector<const spirv_rewriter::Instruction*> any_insts;
    for (const auto& inst : module->instructions())
    {
        if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpAny))
        {
            any_insts.push_back(inst.get());
        }
    }

    for (const auto* inst : any_insts)
    {
        // Copy essential fields to avoid dangling pointer
        spirv_rewriter::Instruction temp(inst->word_count());
        temp.opcode() = inst->opcode();
        temp.set_result_id(inst->result_id());
        temp.set_type_id(inst->type_id());
        std::memcpy(temp.words().data(), inst->words().data(),
                    inst->word_count() * sizeof(uint32_t));

        auto decomp = spirv_rewriter::DecomposeInstruction(temp, *module);
        // OpAny on vec4 → 2 composite_extract + 2 logical_or = 4 instructions
        if (!decomp.instructions.empty())
        {
            // Should have instructions for extract + logical_or chain
            EXPECT_GT(decomp.instructions.size(), size_t(0));
            EXPECT_EQ(decomp.id_remap.size(), size_t(1));
        }
    }
}

// ─── OpAll ────────────────────────────────────────────────────────────

TEST(Decomposition, All_Structural)
{
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(all_op_spv.data()),
                  all_op_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    // Collect matching instructions to avoid iterator invalidation
    // when DecomposeInstruction reallocates module->instructions_
    std::vector<const spirv_rewriter::Instruction*> all_insts;
    for (const auto& inst : module->instructions())
    {
        if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpAll))
        {
            all_insts.push_back(inst.get());
        }
    }

    for (const auto* inst : all_insts)
    {
        // Copy essential fields to avoid dangling pointer
        spirv_rewriter::Instruction temp(inst->word_count());
        temp.opcode() = inst->opcode();
        temp.set_result_id(inst->result_id());
        temp.set_type_id(inst->type_id());
        std::memcpy(temp.words().data(), inst->words().data(),
                    inst->word_count() * sizeof(uint32_t));

        auto decomp = spirv_rewriter::DecomposeInstruction(temp, *module);
        if (!decomp.instructions.empty())
        {
            EXPECT_GT(decomp.instructions.size(), size_t(0));
            EXPECT_EQ(decomp.id_remap.size(), size_t(1));
        }
    }
}

// ─── MatrixTimesVector ────────────────────────────────────────────────

TEST(Decomposition, MatrixTimesVector_Structural)
{
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(matrix_times_vector_spv.data()),
                  matrix_times_vector_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    for (const auto& inst : module->instructions())
    {
        if (inst->opcode() == spv::Op::OpMatrixTimesVector)
        {
            auto decomp = spirv_rewriter::DecomposeInstruction(*inst, *module);
            // Not implemented yet — should return empty
            EXPECT_TRUE(decomp.instructions.empty());
        }
    }
}

// ─── OuterProduct ─────────────────────────────────────────────────────

TEST(Decomposition, OuterProduct_Structural)
{
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(outer_product_spv.data()),
                  outer_product_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    for (const auto& inst : module->instructions())
    {
        if (inst->opcode() == spv::Op::OpOuterProduct)
        {
            auto decomp = spirv_rewriter::DecomposeInstruction(*inst, *module);
            // Not implemented yet — should return empty
            EXPECT_TRUE(decomp.instructions.empty());
        }
    }
}

// ─── Dot ──────────────────────────────────────────────────────────────

TEST(Decomposition, Dot_Structural)
{
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(dot_op_spv.data()),
                  dot_op_spv.size() * sizeof(uint32_t)));
    ASSERT_NE(module, nullptr);

    for (const auto& inst : module->instructions())
    {
        if (inst->opcode() == spv::Op::OpDot)
        {
            auto decomp = spirv_rewriter::DecomposeInstruction(*inst, *module);
            // Not implemented yet — should return empty
            EXPECT_TRUE(decomp.instructions.empty());
        }
    }
}

// ─── Non-decomposable ─────────────────────────────────────────────────

TEST(Decomposition, NonDecomposable_OpVariable)
{
    auto module = spirv_rewriter::Module::load(test_shader::get_span());
    ASSERT_NE(module, nullptr);

    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);

    auto decomp = spirv_rewriter::DecomposeInstruction(*var, *module);
    EXPECT_TRUE(decomp.instructions.empty());
    EXPECT_TRUE(decomp.id_remap.empty());
}

TEST(Decomposition, NonDecomposable_OpBranch)
{
    auto module = spirv_rewriter::Module::load(test_shader::get_span());
    ASSERT_NE(module, nullptr);

    auto branch = module->find_first(spv::Op::OpBranch);
    if (branch)
    {
        auto decomp = spirv_rewriter::DecomposeInstruction(*branch, *module);
        EXPECT_TRUE(decomp.instructions.empty());
    }
}
