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
// IMPLIED, BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

/**
 * @file test_instruction_builders_extended.cpp
 * @brief Extended tests for instruction builder functions not covered in
 *        test_instruction_builders.cpp. Covers type builders (float, matrix,
 *        pointer, runtime array, forward pointer, opaque, event, queue, pipe),
 *        constants (int64, true/false/null/composite/sampler/spec-constant),
 *        conversion, float arithmetic/comparison, integer extended arithmetic,
 *        bitwise/shift extensions, unsigned comparison, logical operators,
 *        FP inspection, derivatives, control flow, memory barriers, atoms,
 *        composites, access chains, group non-uniform, pipes, device enqueue,
 *        event, layout, decoration, execution mode, memory model, entry point,
 *        capability, and extended instruction set builders.
 */

#include <spirv_rewriter/spirv_rewriter.hpp>
#include "test_shader.h"
#include <gtest/gtest.h>

// ── Type builders (float, matrix, pointer, etc.) ────────────────────

TEST(BuilderExt, MakeTypeFloat)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto f32 = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(f32, nullptr);
    EXPECT_EQ(f32->opcode(), spv::Op::OpTypeFloat);
    EXPECT_EQ(f32->words()[2], 32u);
    EXPECT_EQ(f32->word_count(), 4u);
}

TEST(BuilderExt, MakeTypeMatrix)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    auto mat = spirv_rewriter::make_type_matrix(*mod, float_id, 4);
    ASSERT_NE(mat, nullptr);
    EXPECT_EQ(mat->opcode(), spv::Op::OpTypeMatrix);
    EXPECT_EQ(mat->words()[2], float_id);
    EXPECT_EQ(mat->words()[3], 4u);
    EXPECT_EQ(mat->word_count(), 5u);
}

TEST(BuilderExt, MakeTypePointer)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto ptr = spirv_rewriter::make_type_pointer(*mod,
        spv::StorageClassStorageBuffer, int_id);
    ASSERT_NE(ptr, nullptr);
    EXPECT_EQ(ptr->opcode(), spv::Op::OpTypePointer);
    EXPECT_EQ(ptr->words()[2], static_cast<uint32_t>(spv::StorageClassStorageBuffer));
    EXPECT_EQ(ptr->words()[3], int_id);
    EXPECT_EQ(ptr->word_count(), 4u);
}

TEST(BuilderExt, MakeTypeRuntimeArray)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto arr = spirv_rewriter::make_type_runtime_array(*mod, int_id);
    ASSERT_NE(arr, nullptr);
    EXPECT_EQ(arr->opcode(), spv::Op::OpTypeRuntimeArray);
    EXPECT_EQ(arr->words()[2], int_id);
    EXPECT_EQ(arr->word_count(), 4u);
}

TEST(BuilderExt, MakeTypeForwardPointer)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto ptr = spirv_rewriter::make_type_forward_pointer(*mod, 1u,
        spv::StorageClassStorageBuffer);
    ASSERT_NE(ptr, nullptr);
    EXPECT_EQ(ptr->opcode(), spv::Op::OpTypeForwardPointer);
    EXPECT_EQ(ptr->words()[2], 1u);
    EXPECT_EQ(ptr->words()[3], static_cast<uint32_t>(spv::StorageClassStorageBuffer));
    EXPECT_EQ(ptr->word_count(), 4u);
}

TEST(BuilderExt, MakeTypeOpaque)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto opaque = spirv_rewriter::make_type_opaque(*mod, "MyOpaqueType");
    ASSERT_NE(opaque, nullptr);
    EXPECT_EQ(opaque->opcode(), spv::Op::OpTypeOpaque);
    // "MyOpaqueType" = 12 chars, padded to 16 bytes = 4 name words
    EXPECT_EQ(opaque->word_count(), 6u); // wc + opcode + 4 name words
}

TEST(BuilderExt, MakeTypeEvent)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto evt = spirv_rewriter::make_type_event(*mod);
    ASSERT_NE(evt, nullptr);
    EXPECT_EQ(evt->opcode(), spv::Op::OpTypeEvent);
    EXPECT_EQ(evt->word_count(), 3u);
}

TEST(BuilderExt, MakeTypeQueue)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto q = spirv_rewriter::make_type_queue(*mod);
    ASSERT_NE(q, nullptr);
    EXPECT_EQ(q->opcode(), spv::Op::OpTypeQueue);
    EXPECT_EQ(q->word_count(), 3u);
}

TEST(BuilderExt, MakeTypePipe)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto p = spirv_rewriter::make_type_pipe(*mod);
    ASSERT_NE(p, nullptr);
    EXPECT_EQ(p->opcode(), spv::Op::OpTypePipe);
    EXPECT_EQ(p->word_count(), 3u);
}

TEST(BuilderExt, MakeTypeImage)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    uint32_t sampled_id = float_type ? float_type->result_id() : 1u;

    auto img = spirv_rewriter::make_type_image(*mod, sampled_id,
        spv::Dim::Dim1D, false, false, true);
    ASSERT_NE(img, nullptr);
    EXPECT_EQ(img->opcode(), spv::Op::OpTypeImage);
    EXPECT_EQ(img->words()[2], sampled_id);
    EXPECT_EQ(img->words()[3], static_cast<uint32_t>(spv::Dim::Dim1D));
    EXPECT_EQ(img->words()[4], 0u);
    EXPECT_EQ(img->words()[5], 0u);
    EXPECT_EQ(img->words()[8], 1u); // sampled=true
    EXPECT_EQ(img->word_count(), 9u);
}

TEST(BuilderExt, MakeTypePipeStorage)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto ps = spirv_rewriter::make_type_pipe_storage(*mod);
    ASSERT_NE(ps, nullptr);
    EXPECT_EQ(ps->opcode(), spv::Op::OpTypePipeStorage);
    EXPECT_EQ(ps->word_count(), 3u);
}

TEST(BuilderExt, MakeTypeNamedBarrier)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto nb = spirv_rewriter::make_type_named_barrier(*mod);
    ASSERT_NE(nb, nullptr);
    EXPECT_EQ(nb->opcode(), spv::Op::OpTypeNamedBarrier);
    EXPECT_EQ(nb->word_count(), 3u);
}

// ── Constant builders (int64, true/false/null/composite/sampler) ────

TEST(BuilderExt, MakeConstantInt64)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    // Create a 64-bit int type
    auto int64_type = spirv_rewriter::make_type_int(*mod, 64, false);
    ASSERT_NE(int64_type, nullptr);
    uint32_t int64_id = int64_type->result_id();

    auto c = spirv_rewriter::make_constant_int64(*mod, int64_id, 0x12345678u, 0x9ABCDEF0u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpConstant);
    EXPECT_EQ(c->words()[2], int64_id);
    EXPECT_EQ(c->words()[3], 0x9ABCDEF0u);
    EXPECT_EQ(c->words()[4], 0x12345678u);
    EXPECT_EQ(c->word_count(), 5u);
}

TEST(BuilderExt, MakeConstantTrue)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto c = spirv_rewriter::make_constant_true(*mod, bool_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpConstantTrue);
    EXPECT_EQ(c->words()[2], bool_id);
    EXPECT_EQ(c->word_count(), 3u);
}

TEST(BuilderExt, MakeConstantFalse)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto c = spirv_rewriter::make_constant_false(*mod, bool_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpConstantFalse);
    EXPECT_EQ(c->words()[2], bool_id);
    EXPECT_EQ(c->word_count(), 3u);
}

TEST(BuilderExt, MakeConstantNull)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto void_type = mod->find_first(spv::Op::OpTypeVoid);
    ASSERT_NE(void_type, nullptr);
    uint32_t void_id = void_type->result_id();

    auto c = spirv_rewriter::make_constant_null(*mod, void_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpConstantNull);
    EXPECT_EQ(c->words()[2], void_id);
    EXPECT_EQ(c->word_count(), 3u);
}

TEST(BuilderExt, MakeConstantComposite)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    std::vector<uint32_t> consts;
    for (auto& inst : mod->instructions()) {
        if (inst->opcode() == spv::Op::OpConstant) {
            consts.push_back(inst->result_id());
            if (consts.size() == 2) break;
        }
    }
    if (consts.size() < 2) {
        auto c1 = spirv_rewriter::make_constant_int(*mod, int_id, 42);
        auto c2 = spirv_rewriter::make_constant_int(*mod, int_id, 99);
        uint32_t c1_id = c1->result_id();
        uint32_t c2_id = c2->result_id();
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1_id, c2_id};
    }

    auto c = spirv_rewriter::make_constant_composite(*mod, consts);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpConstantComposite);
    EXPECT_EQ(c->words()[2], consts[0]);
    EXPECT_EQ(c->words()[3], consts[1]);
    EXPECT_EQ(c->word_count(), static_cast<uint32_t>(consts.size() + 2));
}

TEST(BuilderExt, MakeConstantSampler)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto sampler_type = mod->find_first(spv::Op::OpTypeSampler);
    uint32_t sampler_id = sampler_type ? sampler_type->result_id() : 1u;

    auto s = spirv_rewriter::make_constant_sampler(*mod, false, false, sampler_id);
    ASSERT_NE(s, nullptr);
    EXPECT_EQ(s->opcode(), spv::Op::OpConstantSampler);
    EXPECT_EQ(s->words()[2], sampler_id);
    // word_count = 5 for ConstantSampler (result_type, null_coordinated_ndc, always)
    EXPECT_EQ(s->word_count(), 5u);
}

TEST(BuilderExt, MakeSpecConstant)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto sc = spirv_rewriter::make_spec_constant(*mod, int_id, 42u);
    ASSERT_NE(sc, nullptr);
    EXPECT_EQ(sc->opcode(), spv::Op::OpSpecConstant);
    EXPECT_EQ(sc->words()[2], int_id);
    EXPECT_EQ(sc->words()[3], 42u);
    EXPECT_EQ(sc->word_count(), 4u);
}

TEST(BuilderExt, MakeSpecConstantInt64)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto int64_type = spirv_rewriter::make_type_int(*mod, 64, false);
    ASSERT_NE(int64_type, nullptr);
    uint32_t int64_id = int64_type->result_id();

    auto sc = spirv_rewriter::make_spec_constant_int64(*mod, int64_id, 1u, 2u);
    ASSERT_NE(sc, nullptr);
    EXPECT_EQ(sc->opcode(), spv::Op::OpSpecConstant);
    EXPECT_EQ(sc->words()[2], int64_id);
    EXPECT_EQ(sc->words()[3], 2u);
    EXPECT_EQ(sc->words()[4], 1u);
    EXPECT_EQ(sc->word_count(), 5u);
}

TEST(BuilderExt, MakeSpecConstantComposite)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto c = spirv_rewriter::make_constant_int(*mod, int_id, 10u);
    ASSERT_NE(c, nullptr);
    uint32_t c_id = c->result_id();

    auto sc = spirv_rewriter::make_spec_constant_composite(*mod, int_id, std::vector<uint32_t>{c_id});
    ASSERT_NE(sc, nullptr);
    EXPECT_EQ(sc->opcode(), spv::Op::OpSpecConstantComposite);
    EXPECT_EQ(sc->words()[2], c_id);
    EXPECT_EQ(sc->word_count(), 4u);
}

TEST(BuilderExt, MakeSpecConstantOp)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    std::vector<uint32_t> sco_ops = {int_id};
    auto sco = spirv_rewriter::make_spec_constant_op(*mod, int_id,
        spv::Op::OpSNegate, sco_ops);
    ASSERT_NE(sco, nullptr);
    EXPECT_EQ(sco->opcode(), spv::Op::OpSpecConstantOp);
    EXPECT_EQ(sco->words()[2], int_id);
    EXPECT_EQ(sco->words()[3], static_cast<uint32_t>(spv::Op::OpSNegate));
    EXPECT_EQ(sco->words()[4], int_id);
    EXPECT_EQ(sco->word_count(), 5u);
}

// ── Conversion builders ────────────────────────────────────────────

TEST(BuilderExt, MakeConvertFToU)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    auto c = spirv_rewriter::make_convert_f_to_u(*mod, int_type->result_id(),
        float_type->result_id());
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpConvertFToU);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeConvertFToS)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    auto c = spirv_rewriter::make_convert_f_to_s(*mod, int_type->result_id(),
        float_type->result_id());
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpConvertFToS);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeConvertSToF)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    auto c = spirv_rewriter::make_convert_s_to_f(*mod, float_type->result_id(),
        int_type->result_id());
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpConvertSToF);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeConvertUToF)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    auto c = spirv_rewriter::make_convert_u_to_f(*mod, float_type->result_id(),
        int_type->result_id());
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpConvertUToF);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeUConvert)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    auto c = spirv_rewriter::make_u_convert(*mod, int_type->result_id(),
        int_type->result_id());
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpUConvert);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeSConvert)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    auto c = spirv_rewriter::make_s_convert(*mod, int_type->result_id(),
        int_type->result_id());
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpSConvert);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeFConvert)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);

    auto c = spirv_rewriter::make_f_convert(*mod, float_type->result_id(),
        float_type->result_id());
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpFConvert);
    EXPECT_EQ(c->word_count(), 4u);
}

// ── Float arithmetic (binary) ──────────────────────────────────────

TEST(BuilderExt, MakeFAdd)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    std::vector<uint32_t> consts;
    for (auto& inst : mod->instructions()) {
        if (inst->opcode() == spv::Op::OpConstant) {
            consts.push_back(inst->result_id());
            if (consts.size() == 2) break;
        }
    }
    if (consts.size() < 2) {
        auto c1 = spirv_rewriter::make_constant_int(*mod, float_id, 1u);
        auto c2 = spirv_rewriter::make_constant_int(*mod, float_id, 2u);
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1->result_id(), c2->result_id()};
    }

    auto f = spirv_rewriter::make_fadd(*mod, float_id, consts[0], consts[1]);
    ASSERT_NE(f, nullptr);
    EXPECT_EQ(f->opcode(), spv::Op::OpFAdd);
    EXPECT_EQ(f->word_count(), 5u);
}

TEST(BuilderExt, MakeFSub)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    std::vector<uint32_t> consts;
    for (auto& inst : mod->instructions()) {
        if (inst->opcode() == spv::Op::OpConstant) {
            consts.push_back(inst->result_id());
            if (consts.size() == 2) break;
        }
    }
    if (consts.size() < 2) {
        auto c1 = spirv_rewriter::make_constant_int(*mod, float_id, 1u);
        auto c2 = spirv_rewriter::make_constant_int(*mod, float_id, 2u);
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1->result_id(), c2->result_id()};
    }

    auto f = spirv_rewriter::make_fsub(*mod, float_id, consts[0], consts[1]);
    ASSERT_NE(f, nullptr);
    EXPECT_EQ(f->opcode(), spv::Op::OpFSub);
    EXPECT_EQ(f->word_count(), 5u);
}

TEST(BuilderExt, MakeFMul)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    std::vector<uint32_t> consts;
    for (auto& inst : mod->instructions()) {
        if (inst->opcode() == spv::Op::OpConstant) {
            consts.push_back(inst->result_id());
            if (consts.size() == 2) break;
        }
    }
    if (consts.size() < 2) {
        auto c1 = spirv_rewriter::make_constant_int(*mod, float_id, 1u);
        auto c2 = spirv_rewriter::make_constant_int(*mod, float_id, 2u);
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1->result_id(), c2->result_id()};
    }

    auto f = spirv_rewriter::make_fmul(*mod, float_id, consts[0], consts[1]);
    ASSERT_NE(f, nullptr);
    EXPECT_EQ(f->opcode(), spv::Op::OpFMul);
    EXPECT_EQ(f->word_count(), 5u);
}

TEST(BuilderExt, MakeFDiv)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    std::vector<uint32_t> consts;
    for (auto& inst : mod->instructions()) {
        if (inst->opcode() == spv::Op::OpConstant) {
            consts.push_back(inst->result_id());
            if (consts.size() == 2) break;
        }
    }
    if (consts.size() < 2) {
        auto c1 = spirv_rewriter::make_constant_int(*mod, float_id, 1u);
        auto c2 = spirv_rewriter::make_constant_int(*mod, float_id, 2u);
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1->result_id(), c2->result_id()};
    }

    auto f = spirv_rewriter::make_fdiv(*mod, float_id, consts[0], consts[1]);
    ASSERT_NE(f, nullptr);
    EXPECT_EQ(f->opcode(), spv::Op::OpFDiv);
    EXPECT_EQ(f->word_count(), 5u);
}

TEST(BuilderExt, MakeFRem)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    std::vector<uint32_t> consts;
    for (auto& inst : mod->instructions()) {
        if (inst->opcode() == spv::Op::OpConstant) {
            consts.push_back(inst->result_id());
            if (consts.size() == 2) break;
        }
    }
    if (consts.size() < 2) {
        auto c1 = spirv_rewriter::make_constant_int(*mod, float_id, 1u);
        auto c2 = spirv_rewriter::make_constant_int(*mod, float_id, 2u);
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1->result_id(), c2->result_id()};
    }

    auto f = spirv_rewriter::make_frem(*mod, float_id, consts[0], consts[1]);
    ASSERT_NE(f, nullptr);
    EXPECT_EQ(f->opcode(), spv::Op::OpFRem);
    EXPECT_EQ(f->word_count(), 5u);
}

TEST(BuilderExt, MakeFMod)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    std::vector<uint32_t> consts;
    for (auto& inst : mod->instructions()) {
        if (inst->opcode() == spv::Op::OpConstant) {
            consts.push_back(inst->result_id());
            if (consts.size() == 2) break;
        }
    }
    if (consts.size() < 2) {
        auto c1 = spirv_rewriter::make_constant_int(*mod, float_id, 1u);
        auto c2 = spirv_rewriter::make_constant_int(*mod, float_id, 2u);
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1->result_id(), c2->result_id()};
    }

    auto f = spirv_rewriter::make_fmod(*mod, float_id, consts[0], consts[1]);
    ASSERT_NE(f, nullptr);
    EXPECT_EQ(f->opcode(), spv::Op::OpFMod);
    EXPECT_EQ(f->word_count(), 5u);
}

// ── Float comparison (ordered) ─────────────────────────────────────

TEST(BuilderExt, MakeFOrdEqual)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    auto c = spirv_rewriter::make_f_ord_equal(*mod, bool_id, float_id, float_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpFOrdEqual);
    EXPECT_EQ(c->word_count(), 5u);
}

TEST(BuilderExt, MakeFOrdLessThan)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    auto c = spirv_rewriter::make_f_ord_less_than(*mod, bool_id, float_id, float_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpFOrdLessThan);
    EXPECT_EQ(c->word_count(), 5u);
}

// ── Float comparison (unordered) ───────────────────────────────────

TEST(BuilderExt, MakeFUnordEqual)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    auto c = spirv_rewriter::make_f_unord_equal(*mod, bool_id, float_id, float_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpFUnordEqual);
    EXPECT_EQ(c->word_count(), 5u);
}

// ── Integer extended arithmetic ────────────────────────────────────

TEST(BuilderExt, MakeIAddCarry)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto c = spirv_rewriter::make_i_add_carry(*mod, int_id, int_id, int_id, int_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpIAddCarry);
    EXPECT_EQ(c->word_count(), 6u);
}

TEST(BuilderExt, MakeISubBorrow)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto c = spirv_rewriter::make_i_sub_borrow(*mod, int_id, int_id, int_id, int_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpISubBorrow);
    EXPECT_EQ(c->word_count(), 6u);
}

TEST(BuilderExt, MakeUMulExtended)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto c = spirv_rewriter::make_u_mul_extended(*mod, int_id, int_id, int_id, int_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpUMulExtended);
    EXPECT_EQ(c->word_count(), 6u);
}

TEST(BuilderExt, MakeSMulExtended)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto c = spirv_rewriter::make_s_mul_extended(*mod, int_id, int_id, int_id, int_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpSMulExtended);
    EXPECT_EQ(c->word_count(), 6u);
}

// ── Bitwise/shift extensions ──────────────────────────────────────

TEST(BuilderExt, MakeShiftRightArithmetic)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto c = spirv_rewriter::make_shift_right_arithmetic(*mod, int_id, int_id, int_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpShiftRightArithmetic);
    EXPECT_EQ(c->word_count(), 5u);
}

TEST(BuilderExt, MakeShiftLeftLogical)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto c = spirv_rewriter::make_shift_left_logical(*mod, int_id, int_id, int_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpShiftLeftLogical);
    EXPECT_EQ(c->word_count(), 5u);
}

TEST(BuilderExt, MakeBitFieldInsert)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    std::vector<uint32_t> consts;
    for (auto& inst : mod->instructions()) {
        if (inst->opcode() == spv::Op::OpConstant) {
            consts.push_back(inst->result_id());
            if (consts.size() == 4) break;
        }
    }
    while (consts.size() < 4) {
        auto c = spirv_rewriter::make_constant_int(*mod, int_id, static_cast<uint32_t>(consts.size()));
        uint32_t c_id = c->result_id();
        mod->insert(mod->end(), std::move(c));
        consts.push_back(c_id);
    }

    auto bf = spirv_rewriter::make_bit_field_insert(*mod, int_id, consts[0], consts[1], consts[2], consts[3]);
    ASSERT_NE(bf, nullptr);
    EXPECT_EQ(bf->opcode(), spv::Op::OpBitFieldInsert);
    EXPECT_EQ(bf->word_count(), 7u);
}

TEST(BuilderExt, MakeBitFieldExtract)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    std::vector<uint32_t> consts;
    for (auto& inst : mod->instructions()) {
        if (inst->opcode() == spv::Op::OpConstant) {
            consts.push_back(inst->result_id());
            if (consts.size() == 3) break;
        }
    }
    while (consts.size() < 3) {
        auto c = spirv_rewriter::make_constant_int(*mod, int_id, static_cast<uint32_t>(consts.size()));
        uint32_t c_id = c->result_id();
        mod->insert(mod->end(), std::move(c));
        consts.push_back(c_id);
    }

    auto bf = spirv_rewriter::make_bit_field_extract(*mod, int_id, consts[0], consts[1], consts[2]);
    ASSERT_NE(bf, nullptr);
    EXPECT_EQ(bf->opcode(), static_cast<spv::Op>(202));
    EXPECT_EQ(bf->word_count(), 6u);
}

TEST(BuilderExt, MakeBitReverse)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto c = spirv_rewriter::make_bit_reverse(*mod, int_id, int_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpBitReverse);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeBitCount)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    auto c = spirv_rewriter::make_bit_count(*mod, int_id, int_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpBitCount);
    EXPECT_EQ(c->word_count(), 4u);
}

// ── Unsigned comparison ────────────────────────────────────────────

TEST(BuilderExt, MakeUGreaterThan)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    std::vector<uint32_t> consts;
    for (auto& inst : mod->instructions()) {
        if (inst->opcode() == spv::Op::OpConstant) {
            consts.push_back(inst->result_id());
            if (consts.size() == 2) break;
        }
    }
    if (consts.size() < 2) {
        auto c1 = spirv_rewriter::make_constant_int(*mod, int_id, 1u);
        auto c2 = spirv_rewriter::make_constant_int(*mod, int_id, 2u);
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1->result_id(), c2->result_id()};
    }

    auto c = spirv_rewriter::make_u_greater_than(*mod, bool_id, consts[0], consts[1]);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpUGreaterThan);
    EXPECT_EQ(c->word_count(), 5u);
}

TEST(BuilderExt, MakeULessThan)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    std::vector<uint32_t> consts;
    for (auto& inst : mod->instructions()) {
        if (inst->opcode() == spv::Op::OpConstant) {
            consts.push_back(inst->result_id());
            if (consts.size() == 2) break;
        }
    }
    if (consts.size() < 2) {
        auto c1 = spirv_rewriter::make_constant_int(*mod, int_id, 1u);
        auto c2 = spirv_rewriter::make_constant_int(*mod, int_id, 2u);
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1->result_id(), c2->result_id()};
    }

    auto c = spirv_rewriter::make_u_less_than(*mod, bool_id, consts[0], consts[1]);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpULessThan);
    EXPECT_EQ(c->word_count(), 5u);
}

// ── Logical operators ──────────────────────────────────────────────

TEST(BuilderExt, MakeLogicalEqual)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto c = spirv_rewriter::make_logical_equal(*mod, bool_id, bool_id, bool_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpLogicalEqual);
    EXPECT_EQ(c->word_count(), 5u);
}

TEST(BuilderExt, MakeLogicalNotEqual)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto c = spirv_rewriter::make_logical_not_equal(*mod, bool_id, bool_id, bool_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpLogicalNotEqual);
    EXPECT_EQ(c->word_count(), 5u);
}

// ── FP special inspection ──────────────────────────────────────────

TEST(BuilderExt, MakeIsNan)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    uint32_t float_id = float_type ? float_type->result_id() : 1u;

    auto c = spirv_rewriter::make_is_nan(*mod, bool_id, float_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpIsNan);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeIsInf)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    uint32_t float_id = float_type ? float_type->result_id() : 1u;

    auto c = spirv_rewriter::make_is_inf(*mod, bool_id, float_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpIsInf);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeIsFinite)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    uint32_t float_id = float_type ? float_type->result_id() : 1u;

    auto c = spirv_rewriter::make_is_finite(*mod, bool_id, float_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpIsFinite);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeIsNormal)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    uint32_t float_id = float_type ? float_type->result_id() : 1u;

    auto c = spirv_rewriter::make_is_normal(*mod, bool_id, float_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpIsNormal);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeSignBitSet)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t int_id = int_type ? int_type->result_id() : 1u;

    auto c = spirv_rewriter::make_sign_bit_set(*mod, bool_id, int_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpSignBitSet);
    EXPECT_EQ(c->word_count(), 4u);
}

// ── Derivatives ────────────────────────────────────────────────────

TEST(BuilderExt, MakeDPdx)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    auto c = spirv_rewriter::make_dPdx(*mod, float_id, float_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpDPdx);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeDPdy)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    auto c = spirv_rewriter::make_dPdy(*mod, float_id, float_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpDPdy);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeFwidth)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    auto c = spirv_rewriter::make_fwidth(*mod, float_id, float_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpFwidth);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeDPdxFine)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    auto c = spirv_rewriter::make_dPdx_fine(*mod, float_id, float_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpDPdxFine);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeFwidthCoarse)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);
    uint32_t float_id = float_type->result_id();

    auto c = spirv_rewriter::make_fwidth_coarse(*mod, float_id, float_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpFwidthCoarse);
    EXPECT_EQ(c->word_count(), 4u);
}

// ── Control flow builders ──────────────────────────────────────────

TEST(BuilderExt, MakeLoopMerge)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_loop_merge(*mod, 1u, 1u, 0u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpLoopMerge);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeSelectionMerge)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_selection_merge(*mod, 1u, 0u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpSelectionMerge);
    EXPECT_EQ(c->word_count(), 3u);
}

TEST(BuilderExt, MakeUnreachable)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_unreachable(*mod);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpUnreachable);
    EXPECT_EQ(c->word_count(), 1u);
}

TEST(BuilderExt, MakeKill)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_kill(*mod);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpKill);
    EXPECT_EQ(c->word_count(), 1u);
}

TEST(BuilderExt, MakeTerminateInvocation)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_terminate_invocation(*mod);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpTerminateInvocation);
    EXPECT_EQ(c->word_count(), 1u);
}

// ── Lifetime markers ───────────────────────────────────────────────

TEST(BuilderExt, MakeLifetimeStart)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t object_id = int_type ? int_type->result_id() : 1u;
    uint32_t size_id = 1u; // known size

    auto c = spirv_rewriter::make_lifetime_start(*mod, object_id, size_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpLifetimeStart);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeLifetimeStop)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t object_id = int_type ? int_type->result_id() : 1u;

    auto c = spirv_rewriter::make_lifetime_stop(*mod, object_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpLifetimeStop);
    EXPECT_EQ(c->word_count(), 3u);
}

// ── Memory barriers ────────────────────────────────────────────────

TEST(BuilderExt, MakeMemoryBarrier)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto scope_id = 1u; // Generic scope

    auto c = spirv_rewriter::make_memory_barrier(*mod, scope_id, spv::Scope::ScopeDevice);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpMemoryBarrier);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeControlBarrier)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_control_barrier(*mod, 1u, 1u, 0u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpControlBarrier);
    EXPECT_EQ(c->word_count(), 5u);
}

TEST(BuilderExt, MakeCopyMemory)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_copy_memory(*mod, 1u, 1u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpCopyMemory);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeCopyMemorySized)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t size_id = int_type ? int_type->result_id() : 1u;

    auto c = spirv_rewriter::make_copy_memory_sized(*mod, 1u, 1u, size_id);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpCopyMemorySized);
    EXPECT_EQ(c->word_count(), 5u);
}

// ── Atomic builders ────────────────────────────────────────────────

TEST(BuilderExt, MakeAtomicLoad)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t int_id = int_type ? int_type->result_id() : 1u;

    auto c = spirv_rewriter::make_atomic_load(*mod, int_id, 1u, 1u, 1u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpAtomicLoad);
    EXPECT_EQ(c->word_count(), 6u);
}

TEST(BuilderExt, MakeAtomicStore)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_atomic_store(*mod, 1u, 1u, 1u, 1u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpAtomicStore);
    EXPECT_EQ(c->word_count(), 5u);
}

TEST(BuilderExt, MakeAtomicExchange)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t int_id = int_type ? int_type->result_id() : 1u;

    auto c = spirv_rewriter::make_atomic_exchange(*mod, int_id, 1u, 1u, 1u, 1u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpAtomicExchange);
    EXPECT_EQ(c->word_count(), 7u);
}

TEST(BuilderExt, MakeAtomicIAdd)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t int_id = int_type ? int_type->result_id() : 1u;

    auto c = spirv_rewriter::make_atomic_i_add(*mod, int_id, 1u, 1u, 1u, 1u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpAtomicIAdd);
    EXPECT_EQ(c->word_count(), 7u);
}

TEST(BuilderExt, MakeAtomicCompareExchange)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t int_id = int_type ? int_type->result_id() : 1u;

    auto c = spirv_rewriter::make_atomic_compare_exchange(*mod, int_id, 1u, 1u, 1u, 1u, 1u, int_id, 1u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpAtomicCompareExchange);
    EXPECT_EQ(c->word_count(), 10u);
}

TEST(BuilderExt, MakeAtomicIIncDec)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t int_id = int_type ? int_type->result_id() : 1u;

    auto inc = spirv_rewriter::make_atomic_i_increment(*mod, int_id, 1u, 1u, 1u);
    ASSERT_NE(inc, nullptr);
    EXPECT_EQ(inc->opcode(), spv::Op::OpAtomicIIncrement);
    EXPECT_EQ(inc->word_count(), 6u);

    auto dec = spirv_rewriter::make_atomic_i_decrement(*mod, int_id, 1u, 1u, 1u);
    ASSERT_NE(dec, nullptr);
    EXPECT_EQ(dec->opcode(), spv::Op::OpAtomicIDecrement);
    EXPECT_EQ(dec->word_count(), 6u);
}

// ── Composite builders ─────────────────────────────────────────────

TEST(BuilderExt, MakeCompositeConstruct)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    std::vector<uint32_t> consts;
    for (auto& inst : mod->instructions()) {
        if (inst->opcode() == spv::Op::OpConstant) {
            consts.push_back(inst->result_id());
            if (consts.size() == 4) break;
        }
    }
    if (consts.size() < 4) {
        auto int_type = mod->find_first(spv::Op::OpTypeInt);
        while (consts.size() < 4) {
            auto c = spirv_rewriter::make_constant_int(*mod, int_type->result_id(), static_cast<uint32_t>(consts.size()));
            uint32_t c_id = c->result_id();
            mod->insert(mod->end(), std::move(c));
            consts.push_back(c_id);
        }
    }

    auto cc = spirv_rewriter::make_composite_construct(*mod, consts);
    ASSERT_NE(cc, nullptr);
    EXPECT_EQ(cc->opcode(), spv::Op::OpCompositeConstruct);
    EXPECT_EQ(cc->word_count(), static_cast<uint32_t>(consts.size() + 3));
}

TEST(BuilderExt, MakeCompositeExtract)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    auto ce = spirv_rewriter::make_composite_extract(*mod, int_type->result_id(), 1u, 0u);
    ASSERT_NE(ce, nullptr);
    EXPECT_EQ(ce->opcode(), spv::Op::OpCompositeExtract);
    EXPECT_EQ(ce->word_count(), 5u);
}

TEST(BuilderExt, MakeCompositeInsert)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    std::vector<uint32_t> consts;
    for (auto& inst : mod->instructions()) {
        if (inst->opcode() == spv::Op::OpConstant) {
            consts.push_back(inst->result_id());
            if (consts.size() == 3) break;
        }
    }
    if (consts.size() < 3) {
        while (consts.size() < 3) {
            auto c = spirv_rewriter::make_constant_int(*mod, int_type->result_id(), static_cast<uint32_t>(consts.size()));
            uint32_t c_id = c->result_id();
            mod->insert(mod->end(), std::move(c));
            consts.push_back(c_id);
        }
    }

    auto ci = spirv_rewriter::make_composite_insert(*mod, consts[0], consts[1], consts[2], 0u);
    ASSERT_NE(ci, nullptr);
    EXPECT_EQ(ci->opcode(), spv::Op::OpCompositeInsert);
    EXPECT_EQ(ci->word_count(), 6u);
}

TEST(BuilderExt, MakeArrayLength)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    auto al = spirv_rewriter::make_array_length(*mod, int_type->result_id(), 1u, 0u);
    ASSERT_NE(al, nullptr);
    EXPECT_EQ(al->opcode(), spv::Op::OpArrayLength);
    EXPECT_EQ(al->word_count(), 5u);
}

// ── Access chain builders ──────────────────────────────────────────

TEST(BuilderExt, MakeAccessChain)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    std::vector<uint32_t> idx = {1u};
    auto ac = spirv_rewriter::make_access_chain(*mod, int_id, 1u, idx);
    ASSERT_NE(ac, nullptr);
    EXPECT_EQ(ac->opcode(), spv::Op::OpAccessChain);
    EXPECT_EQ(ac->word_count(), 5u);
}

TEST(BuilderExt, MakeInBoundsAccessChain)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    std::vector<uint32_t> idx = {1u};
    auto ac = spirv_rewriter::make_in_bounds_access_chain(*mod, int_id, 1u, idx);
    ASSERT_NE(ac, nullptr);
    EXPECT_EQ(ac->opcode(), spv::Op::OpInBoundsAccessChain);
    EXPECT_EQ(ac->word_count(), 5u);
}

TEST(BuilderExt, MakePtrAccessChain)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    std::vector<uint32_t> idx = {1u};
    auto pc = spirv_rewriter::make_ptr_access_chain(*mod, int_id, 1u, idx);
    ASSERT_NE(pc, nullptr);
    EXPECT_EQ(pc->opcode(), spv::Op::OpPtrAccessChain);
    EXPECT_EQ(pc->word_count(), 7u);
}

// ── Group non-uniform builders ─────────────────────────────────────

TEST(BuilderExt, MakeGroupNonUniformElect)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    auto gn = spirv_rewriter::make_group_non_uniform_elect(*mod);
    ASSERT_NE(gn, nullptr);
    EXPECT_EQ(gn->opcode(), spv::Op::OpGroupNonUniformElect);
    EXPECT_EQ(gn->word_count(), 3u);
}

TEST(BuilderExt, MakeGroupNonUniformAll)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto gn = spirv_rewriter::make_group_non_uniform_all(*mod, bool_id, 1u);
    ASSERT_NE(gn, nullptr);
    EXPECT_EQ(gn->opcode(), spv::Op::OpGroupNonUniformAll);
    EXPECT_EQ(gn->word_count(), 4u);
}

TEST(BuilderExt, MakeGroupNonUniformAny)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto gn = spirv_rewriter::make_group_non_uniform_any(*mod, bool_id, 1u);
    ASSERT_NE(gn, nullptr);
    EXPECT_EQ(gn->opcode(), spv::Op::OpGroupNonUniformAny);
    EXPECT_EQ(gn->word_count(), 4u);
}

TEST(BuilderExt, MakeGroupNonUniformShuffle)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    auto gn = spirv_rewriter::make_group_non_uniform_shuffle(*mod, int_type->result_id(), 1u, 1u);
    ASSERT_NE(gn, nullptr);
    EXPECT_EQ(gn->opcode(), spv::Op::OpGroupNonUniformShuffle);
    EXPECT_EQ(gn->word_count(), 5u);
}

TEST(BuilderExt, MakeGroupNonUniformIAdd)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    auto gn = spirv_rewriter::make_group_non_uniform_i_add(*mod, int_type->result_id(), spv::GroupOperationReduce, 1u);
    ASSERT_NE(gn, nullptr);
    EXPECT_EQ(gn->opcode(), spv::Op::OpGroupNonUniformIAdd);
    EXPECT_EQ(gn->word_count(), 5u);
}

TEST(BuilderExt, MakeGroupNonUniformFAdd)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(float_type, nullptr);

    auto gn = spirv_rewriter::make_group_non_uniform_f_add(*mod, float_type->result_id(), spv::GroupOperationReduce, 1u);
    ASSERT_NE(gn, nullptr);
    EXPECT_EQ(gn->opcode(), spv::Op::OpGroupNonUniformFAdd);
    EXPECT_EQ(gn->word_count(), 5u);
}

// ── Pipe builders ──────────────────────────────────────────────────

TEST(BuilderExt, MakeReadPipe)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t pipe_id = int_type ? int_type->result_id() : 1u;
    uint32_t ptr_id = 1u;

    auto p = spirv_rewriter::make_read_pipe(*mod, pipe_id, 1u, ptr_id, false);
    ASSERT_NE(p, nullptr);
    EXPECT_EQ(p->opcode(), spv::Op::OpReadPipe);
    EXPECT_EQ(p->word_count(), 6u);
}

TEST(BuilderExt, MakeWritePipe)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t pipe_id = int_type ? int_type->result_id() : 1u;
    uint32_t ptr_id = 1u;

    auto p = spirv_rewriter::make_write_pipe(*mod, pipe_id, ptr_id, 1u, false);
    ASSERT_NE(p, nullptr);
    EXPECT_EQ(p->opcode(), spv::Op::OpWritePipe);
    EXPECT_EQ(p->word_count(), 6u);
}

// ── Device enqueue / event builders ────────────────────────────────

TEST(BuilderExt, MakeEvent)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_event(*mod, 1u, 1u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), static_cast<spv::Op>(290));
    EXPECT_EQ(c->word_count(), 5u);
}

TEST(BuilderExt, MakeIsValidUserEvent)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto bool_type = mod->find_first(spv::Op::OpTypeBool);
    uint32_t bool_id = bool_type ? bool_type->result_id() : 1u;

    auto c = spirv_rewriter::make_is_valid_user_event(*mod, bool_id, 1u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), static_cast<spv::Op>(291));
    EXPECT_EQ(c->word_count(), 4u);
}

// ── Image builders ─────────────────────────────────────────────────

TEST(BuilderExt, MakeSampledImage)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto si = spirv_rewriter::make_sampled_image(*mod, 1u, 1u);
    ASSERT_NE(si, nullptr);
    EXPECT_EQ(si->opcode(), spv::Op::OpSampledImage);
    EXPECT_EQ(si->word_count(), 4u);
}

TEST(BuilderExt, MakeImageFetch)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t int_id = int_type ? int_type->result_id() : 1u;

    auto im = spirv_rewriter::make_image_fetch(*mod, int_id, 1u, 1u);
    ASSERT_NE(im, nullptr);
    EXPECT_EQ(im->opcode(), spv::Op::OpImageFetch);
    EXPECT_EQ(im->word_count(), 6u);
}

TEST(BuilderExt, MakeImageGather)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t int_id = int_type ? int_type->result_id() : 1u;

    auto ig = spirv_rewriter::make_image_gather(*mod, int_id, 1u, 1u, 0u);
    ASSERT_NE(ig, nullptr);
    EXPECT_EQ(ig->opcode(), spv::Op::OpImageGather);
    EXPECT_EQ(ig->word_count(), 6u);
}

TEST(BuilderExt, MakeImageDrefGather)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t int_id = int_type ? int_type->result_id() : 1u;

    auto idg = spirv_rewriter::make_image_dref_gather(*mod, int_id, 1u, 1u, 1u);
    ASSERT_NE(idg, nullptr);
    EXPECT_EQ(idg->opcode(), spv::Op::OpImageDrefGather);
    EXPECT_EQ(idg->word_count(), 6u);
}

TEST(BuilderExt, MakeImageTexelPointer)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    uint32_t int_id = int_type ? int_type->result_id() : 1u;

    auto itp = spirv_rewriter::make_image_texel_pointer(*mod, int_id, 1u, 1u);
    ASSERT_NE(itp, nullptr);
    EXPECT_EQ(itp->opcode(), spv::Op::OpImageTexelPointer);
    EXPECT_EQ(itp->word_count(), 5u);
}

// ── Layout builder ─────────────────────────────────────────────────

TEST(BuilderExt, MakeLayout)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto l = spirv_rewriter::make_layout(*mod, 1u, 0u, spv::StorageClassUniformConstant);
    ASSERT_NE(l, nullptr);
    EXPECT_EQ(l->opcode(), static_cast<spv::Op>(108));
    EXPECT_EQ(l->word_count(), 5u);
}

// ── Decoration builders (group) ────────────────────────────────────

TEST(BuilderExt, MakeDecorationGroup)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto dg = spirv_rewriter::make_decoration_group(*mod);
    ASSERT_NE(dg, nullptr);
    EXPECT_EQ(dg->opcode(), spv::Op::OpDecorationGroup);
    EXPECT_EQ(dg->word_count(), 2u);
}

TEST(BuilderExt, MakeGroupDecorate)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    std::vector<uint32_t> decor_ids = {2u, 3u};
    auto gd = spirv_rewriter::make_group_decorate(*mod, 1u, decor_ids, spv::DecorationAlignment);
    ASSERT_NE(gd, nullptr);
    EXPECT_EQ(gd->opcode(), spv::Op::OpGroupDecorate);
    EXPECT_EQ(gd->word_count(), 5u);
}

TEST(BuilderExt, MakeGroupMemberDecorate)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    std::vector<uint32_t> member_ids = {2u, 3u};
    auto gmd = spirv_rewriter::make_group_member_decorate(*mod, 1u, member_ids, member_ids, spv::DecorationAlignment);
    ASSERT_NE(gmd, nullptr);
    EXPECT_EQ(gmd->opcode(), spv::Op::OpGroupMemberDecorate);
    EXPECT_EQ(gmd->word_count(), 7u);
}

// ── Execution mode builders ────────────────────────────────────────

TEST(BuilderExt, MakeExecutionMode)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto em = spirv_rewriter::make_execution_mode(*mod, 1u, spv::ExecutionModeInvocations);
    ASSERT_NE(em, nullptr);
    EXPECT_EQ(em->opcode(), spv::Op::OpExecutionMode);
    EXPECT_EQ(em->word_count(), 4u);
}

TEST(BuilderExt, MakeExecutionModeId)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    std::vector<uint32_t> local_size = {8u, 8u, 1u};
    auto em = spirv_rewriter::make_execution_mode_id(*mod, 1u, 1u, local_size);
    ASSERT_NE(em, nullptr);
    EXPECT_EQ(em->opcode(), spv::Op::OpExecutionModeId);
    EXPECT_EQ(em->word_count(), 7u);
}

// ── Memory model builder ───────────────────────────────────────────

TEST(BuilderExt, MakeMemoryModel)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto mm = spirv_rewriter::make_memory_model(*mod, spv::AddressingModelLogical, spv::MemoryModelGLSL450);
    ASSERT_NE(mm, nullptr);
    EXPECT_EQ(mm->opcode(), spv::Op::OpMemoryModel);
    EXPECT_EQ(mm->word_count(), 5u);
}

// ── Entry point builder ────────────────────────────────────────────

TEST(BuilderExt, MakeEntryPoint)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto ep = spirv_rewriter::make_entry_point(*mod, 1u, 1u, "main");
    ASSERT_NE(ep, nullptr);
    EXPECT_EQ(ep->opcode(), spv::Op::OpEntryPoint);
    EXPECT_EQ(ep->word_count(), 5u);
}

// ── Capability builder ─────────────────────────────────────────────

TEST(BuilderExt, MakeCapability)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto cap = spirv_rewriter::make_capability(*mod, spv::CapabilityMatrix);
    ASSERT_NE(cap, nullptr);
    EXPECT_EQ(cap->opcode(), spv::Op::OpCapability);
    EXPECT_EQ(cap->word_count(), 3u);
}

// ── Extended instruction set ────────────────────────────────────────

TEST(BuilderExt, MakeExtInst)
{
    const auto data = test_shader::get_span();
    auto mod = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(mod, nullptr);

    auto ext = spirv_rewriter::make_extinst(*mod, 1u, 1u, 0u);
    ASSERT_NE(ext, nullptr);
    EXPECT_EQ(ext->opcode(), spv::Op::OpExtInst);
    EXPECT_EQ(ext->word_count(), 5u);
}
