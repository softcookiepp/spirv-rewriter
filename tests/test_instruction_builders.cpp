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
 * @file test_instruction_builders.cpp
 * @brief Tests for the instruction builder free functions.
 */

#include <spirv_rewriter/spirv_rewriter.hpp>
#include <gtest/gtest.h>

// ── Type builders ─────────────────────────────────────────────────

TEST(Builder, MakeTypeArray)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    // Find an existing int type to use as element type
    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    // Find a constant uint to use as length
    auto const_inst = mod->find_first(spv::Op::OpConstant);
    ASSERT_NE(const_inst, nullptr);
    uint32_t len_id = const_inst->result_id();

    auto arr = spirv_rewriter::make_type_array(*mod, int_id, len_id);
    ASSERT_NE(arr, nullptr);
    EXPECT_EQ(arr->opcode(), spv::Op::OpTypeArray);
    EXPECT_EQ(arr->words()[2], int_id);
    EXPECT_EQ(arr->words()[3], len_id);

    // Insert and serialize
    mod->insert(mod->end(), std::move(arr));
    const auto serialized = mod->serialize();
    ASSERT_GT(serialized.size(), size_t(0));
    auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
    ASSERT_NE(reloaded, nullptr);
}

TEST(Builder, MakeTypeVector)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto vec = spirv_rewriter::make_type_vector(*mod, int_id, 4);
    ASSERT_NE(vec, nullptr);
    EXPECT_EQ(vec->opcode(), spv::Op::OpTypeVector);
    EXPECT_EQ(vec->words()[2], int_id);
    EXPECT_EQ(vec->words()[3], 4u);

    // Insert at end (just verify instruction creation works)
    mod->insert(mod->end(), std::move(vec));
}

TEST(Builder, MakeTypeBool)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto b = spirv_rewriter::make_type_bool(*mod);
    ASSERT_NE(b, nullptr);
    EXPECT_EQ(b->opcode(), spv::Op::OpTypeBool);
    EXPECT_EQ(b->words()[2], 0u); // no type_id for OpTypeBool

    mod->insert(mod->end(), std::move(b));
    const auto serialized = mod->serialize();
    ASSERT_GT(serialized.size(), size_t(0));
}

TEST(Builder, MakeTypeSampler)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto s = spirv_rewriter::make_type_sampler(*mod);
    ASSERT_NE(s, nullptr);
    EXPECT_EQ(s->opcode(), spv::Op::OpTypeSampler);

    mod->insert(mod->end(), std::move(s));
    const auto serialized = mod->serialize();
    ASSERT_GT(serialized.size(), size_t(0));
}

TEST(Builder, MakeTypeSampledImage)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    // Find an existing OpTypeFloat to use as sampled type
    auto float_type = mod->find_first(spv::Op::OpTypeFloat);
    if (!float_type) {
        GTEST_SKIP() << "Module has no OpTypeFloat";
    }
    uint32_t float_id = float_type->result_id();

    // Create a simple OpTypeImage first
    auto img = spirv_rewriter::make_type_image(*mod, float_id,
        spv::Dim::Dim1D, false, false, true);
    ASSERT_NE(img, nullptr);
    uint32_t img_id = img->result_id();
    mod->insert(mod->end(), std::move(img));

    // Now create sampled image type
    auto si = spirv_rewriter::make_type_sampled_image(*mod, img_id);
    ASSERT_NE(si, nullptr);
    EXPECT_EQ(si->opcode(), spv::Op::OpTypeSampledImage);
    EXPECT_EQ(si->words()[2], img_id);

    mod->insert(mod->end(), std::move(si));
    const auto serialized = mod->serialize();
    ASSERT_GT(serialized.size(), size_t(0));
}

TEST(Builder, MakeTypeFunction)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto void_type = mod->find_first(spv::Op::OpTypeVoid);
    ASSERT_NE(void_type, nullptr);
    uint32_t void_id = void_type->result_id();

    auto func = spirv_rewriter::make_type_function(*mod, void_id, {});
    ASSERT_NE(func, nullptr);
    EXPECT_EQ(func->opcode(), spv::Op::OpTypeFunction);
    EXPECT_EQ(func->words()[2], void_id);
    EXPECT_EQ(func->word_count(), 4u); // wc word + opcode word + return type

    // With parameters
    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    std::vector<uint32_t> params = {int_type->result_id()};
    auto func2 = spirv_rewriter::make_type_function(
        *mod, void_id, params);
    ASSERT_NE(func2, nullptr);
    EXPECT_EQ(func2->opcode(), spv::Op::OpTypeFunction);
    EXPECT_EQ(func2->words()[2], void_id);
    EXPECT_EQ(func2->words()[3], int_type->result_id());

    mod->insert(mod->end(), std::move(func));
    mod->insert(mod->end(), std::move(func2));
    const auto serialized = mod->serialize();
    ASSERT_GT(serialized.size(), size_t(0));
}

TEST(Builder, MakeTypeStruct)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    std::vector<uint32_t> members = {int_id, int_id};
    auto s = spirv_rewriter::make_type_struct(*mod, members);
    ASSERT_NE(s, nullptr);
    EXPECT_EQ(s->opcode(), spv::Op::OpTypeStruct);
    EXPECT_EQ(s->words()[2], int_id);
    EXPECT_EQ(s->words()[3], int_id);
    EXPECT_EQ(s->word_count(), 5u); // wc word + opcode word + 2 member types

    mod->insert(mod->end(), std::move(s));
    const auto serialized = mod->serialize();
    ASSERT_GT(serialized.size(), size_t(0));
}

// ── Load / Store builders ─────────────────────────────────────────

TEST(Builder, MakeLoad)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    // Find a pointer type
    auto ptr_type = mod->find_first(spv::Op::OpTypePointer);
    ASSERT_NE(ptr_type, nullptr);
    uint32_t ptr_id = ptr_type->result_id();

    auto var = mod->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);
    uint32_t var_id = var->result_id();

    auto load = spirv_rewriter::make_load(*mod, int_id, var_id);
    ASSERT_NE(load, nullptr);
    EXPECT_EQ(load->opcode(), spv::Op::OpLoad);
    EXPECT_EQ(load->words()[2], int_id);
    EXPECT_EQ(load->words()[3], var_id);
    EXPECT_EQ(load->word_count(), 5u);

    mod->insert(mod->end(), std::move(load));
}

TEST(Builder, MakeStore)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto var = mod->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);
    uint32_t var_id = var->result_id();

    auto const_val = mod->find_first(spv::Op::OpConstant);
    ASSERT_NE(const_val, nullptr);
    uint32_t val_id = const_val->result_id();

    auto store = spirv_rewriter::make_store(*mod, var_id, val_id);
    ASSERT_NE(store, nullptr);
    EXPECT_EQ(store->opcode(), spv::Op::OpStore);
    EXPECT_EQ(store->words()[2], var_id);
    EXPECT_EQ(store->words()[3], val_id);
    EXPECT_EQ(store->word_count(), 4u);

    mod->insert(mod->end(), std::move(store));
}
