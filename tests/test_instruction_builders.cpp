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

// ── Decoration builders ─────────────────────────────────────────────

TEST(Builder, MakeDecoration)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    // Find a variable to decorate
    auto var = mod->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);
    uint32_t var_id = var->result_id();

    std::vector<uint32_t> decor_ops = {8u};
    auto decor = spirv_rewriter::make_decoration(*mod, var_id,
        spv::DecorationAlignment, decor_ops);
    ASSERT_NE(decor, nullptr);
    EXPECT_EQ(decor->opcode(), spv::Op::OpDecorate);
    EXPECT_EQ(decor->words()[1], var_id);
    EXPECT_EQ(decor->words()[2], static_cast<uint32_t>(spv::DecorationAlignment));
    EXPECT_EQ(decor->words()[3], 8u);
    EXPECT_EQ(decor->word_count(), 5u);

    mod->insert(mod->end(), std::move(decor));
}

TEST(Builder, MakeMemberDecoration)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    // Find an OpTypeStruct
    auto sstruct = mod->find_first(spv::Op::OpTypeStruct);
    ASSERT_NE(sstruct, nullptr);
    uint32_t struct_id = sstruct->result_id();

    std::vector<uint32_t> decor_ops = {0u};
    auto decor = spirv_rewriter::make_member_decoration(*mod, struct_id, 0,
        spv::DecorationOffset, decor_ops);
    ASSERT_NE(decor, nullptr);
    EXPECT_EQ(decor->opcode(), spv::Op::OpMemberDecorate);
    EXPECT_EQ(decor->words()[1], struct_id);
    EXPECT_EQ(decor->words()[2], 0u);
    EXPECT_EQ(decor->words()[3], static_cast<uint32_t>(spv::DecorationOffset));
    EXPECT_EQ(decor->words()[4], 0u);
    EXPECT_EQ(decor->word_count(), 6u);

    mod->insert(mod->end(), std::move(decor));
}

TEST(Builder, MakeMemberName)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    // Find an OpTypeStruct
    auto sstruct = mod->find_first(spv::Op::OpTypeStruct);
    ASSERT_NE(sstruct, nullptr);
    uint32_t struct_id = sstruct->result_id();

    auto mname = spirv_rewriter::make_member_name(*mod, struct_id, 0, "my_field");
    ASSERT_NE(mname, nullptr);
    EXPECT_EQ(mname->opcode(), spv::Op::OpMemberName);
    // Word layout: [0]=wc+opcode, [1]=struct_id, [2]=member_index, [3..]=name
    EXPECT_EQ(mname->words()[1], struct_id);
    EXPECT_EQ(mname->words()[2], 0u);
    // "my_field" is 8 chars = 2 name words, little-endian encoding
    EXPECT_EQ(mname->words()[3], 0x665f796du);
    EXPECT_EQ(mname->words()[4], 0x646c6569u);
}

// ── Control flow builders ───────────────────────────────────────────

TEST(Builder, MakeBranch)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    // Find an existing label to branch to
    auto label = mod->find_if([](const spirv_rewriter::Instruction& i) {
        return i.opcode() == spv::Op::OpLabel;
    });
    ASSERT_NE(label, nullptr);
    uint32_t label_id = label->result_id();

    auto br = spirv_rewriter::make_branch(*mod, label_id);
    ASSERT_NE(br, nullptr);
    EXPECT_EQ(br->opcode(), spv::Op::OpBranch);
    EXPECT_EQ(br->words()[2], label_id);
    EXPECT_EQ(br->word_count(), 3u);

    mod->insert(mod->end(), std::move(br));
}

TEST(Builder, MakeBranchConditional)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    // Find a bool constant for condition
    auto bool_const = mod->find_first(spv::Op::OpTypeBool);
    uint32_t cond_id = bool_const ? bool_const->result_id() : 1u;

    // Find labels
    auto label_true = mod->find_if([](const spirv_rewriter::Instruction& i) {
        return i.opcode() == spv::Op::OpLabel;
    });
    ASSERT_NE(label_true, nullptr);
    uint32_t true_id = label_true->result_id();

    auto branch = spirv_rewriter::make_branch_conditional(
        *mod, cond_id, true_id, true_id);
    ASSERT_NE(branch, nullptr);
    EXPECT_EQ(branch->opcode(), spv::Op::OpBranchConditional);
    EXPECT_EQ(branch->words()[2], cond_id);
    EXPECT_EQ(branch->words()[3], true_id);
    EXPECT_EQ(branch->words()[4], true_id);
    EXPECT_EQ(branch->word_count(), 5u);

    mod->insert(mod->end(), std::move(branch));
}

TEST(Builder, MakeLabel)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto label = spirv_rewriter::make_label(*mod);
    ASSERT_NE(label, nullptr);
    EXPECT_EQ(label->opcode(), spv::Op::OpLabel);
    EXPECT_EQ(label->word_count(), 2u);

    mod->insert(mod->end(), std::move(label));
}

TEST(Builder, MakeReturn)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto ret = spirv_rewriter::make_return(*mod);
    ASSERT_NE(ret, nullptr);
    EXPECT_EQ(ret->opcode(), spv::Op::OpReturn);
    EXPECT_EQ(ret->word_count(), 1u);

    mod->insert(mod->end(), std::move(ret));
}

TEST(Builder, MakeReturnValue)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    // Find a constant value to return
    auto const_val = mod->find_first(spv::Op::OpConstant);
    ASSERT_NE(const_val, nullptr);
    uint32_t val_id = const_val->result_id();

    auto ret = spirv_rewriter::make_return_value(*mod, val_id);
    ASSERT_NE(ret, nullptr);
    EXPECT_EQ(ret->opcode(), spv::Op::OpReturnValue);
    EXPECT_EQ(ret->words()[2], val_id);
    EXPECT_EQ(ret->word_count(), 2u);

    mod->insert(mod->end(), std::move(ret));
}
