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
#include <spirv_rewriter/spirv_rewriter_instruction_khr.hpp>
#include <spirv_rewriter/spirv_rewriter_instruction_nv.hpp>
#include <spirv_rewriter/spirv_rewriter_instruction_ext.hpp>
#include <spirv_rewriter/spirv_rewriter_instruction_intel.hpp>
#include <gtest/gtest.h>

// ── Test helper ─────────────────────────────────────────────────────
// Loads the test SPIR-V module from a file path and verifies it is non-null.
// Replaces the repetitive `auto mod = Module::load(...); ASSERT_NE(mod, nullptr)`
// pattern found in all builder tests.

static constexpr const char* kTestShaderPath =
    SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv";

static std::shared_ptr<spirv_rewriter::Module>
load_test_module()
{
    auto mod = spirv_rewriter::Module::load(kTestShaderPath);
    return mod;
}

// ── Type builders (float, matrix, pointer, etc.) ────────────────────

TEST(BuilderExt, MakeTypeFloat)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto f32 = spirv_rewriter::make_type_float(*mod, 32);
    ASSERT_NE(f32, nullptr);
    EXPECT_EQ(f32->opcode(), spv::Op::OpTypeFloat);
    EXPECT_EQ(f32->words()[2], 32u);
    EXPECT_EQ(f32->word_count(), 4u);
}

TEST(BuilderExt, MakeTypeMatrix)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    // Create a 4-wide float vector type
    auto v4float = spirv_rewriter::make_type_vector(*mod,
        spirv_rewriter::make_type_float(*mod, 32)->result_id(), 4);
    ASSERT_NE(v4float, nullptr);

    // Create a 4x4 matrix with that vector as columns
    auto mat = spirv_rewriter::make_type_matrix(*mod, v4float->result_id(), 4);
    ASSERT_NE(mat, nullptr);
    EXPECT_EQ(mat->opcode(), spv::Op::OpTypeMatrix);
    EXPECT_EQ(mat->words()[1], v4float->result_id());  // IdResultType
    EXPECT_NE(mat->words()[2], 0u);                     // IdResult (non-zero)
    EXPECT_EQ(mat->words()[4], 4u);                     // column count
    EXPECT_EQ(mat->word_count(), 5u);
}

TEST(BuilderExt, MakeTypePointer)
{
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto opaque = spirv_rewriter::make_type_opaque(*mod, "MyOpaqueType");
    ASSERT_NE(opaque, nullptr);
    EXPECT_EQ(opaque->opcode(), spv::Op::OpTypeOpaque);
    // "MyOpaqueType" = 12 chars, padded to 16 bytes = 4 name words
    EXPECT_EQ(opaque->word_count(), 6u); // wc + opcode + 4 name words
}

TEST(BuilderExt, MakeTypeEvent)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto evt = spirv_rewriter::make_type_event(*mod);
    ASSERT_NE(evt, nullptr);
    EXPECT_EQ(evt->opcode(), spv::Op::OpTypeEvent);
    EXPECT_EQ(evt->word_count(), 3u);
}

TEST(BuilderExt, MakeTypeQueue)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto q = spirv_rewriter::make_type_queue(*mod);
    ASSERT_NE(q, nullptr);
    EXPECT_EQ(q->opcode(), spv::Op::OpTypeQueue);
    EXPECT_EQ(q->word_count(), 3u);
}

TEST(BuilderExt, MakeTypePipe)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto p = spirv_rewriter::make_type_pipe(*mod);
    ASSERT_NE(p, nullptr);
    EXPECT_EQ(p->opcode(), spv::Op::OpTypePipe);
    EXPECT_EQ(p->word_count(), 3u);
}

TEST(BuilderExt, MakeTypeImage)
{
    auto mod = load_test_module();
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
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto ps = spirv_rewriter::make_type_pipe_storage(*mod);
    ASSERT_NE(ps, nullptr);
    EXPECT_EQ(ps->opcode(), spv::Op::OpTypePipeStorage);
    EXPECT_EQ(ps->word_count(), 3u);
}

TEST(BuilderExt, MakeTypeNamedBarrier)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto nb = spirv_rewriter::make_type_named_barrier(*mod);
    ASSERT_NE(nb, nullptr);
    EXPECT_EQ(nb->opcode(), spv::Op::OpTypeNamedBarrier);
    EXPECT_EQ(nb->word_count(), 3u);
}

// ── Constant builders (int64, true/false/null/composite/sampler) ────

TEST(BuilderExt, MakeConstantInt64)
{
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
        uint32_t c1_id = c1->result_id();
        uint32_t c2_id = c2->result_id();
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1_id, c2_id};
    }

    auto f = spirv_rewriter::make_fadd(*mod, float_id, consts[0], consts[1]);
    ASSERT_NE(f, nullptr);
    EXPECT_EQ(f->opcode(), spv::Op::OpFAdd);
    EXPECT_EQ(f->word_count(), 5u);
}

TEST(BuilderExt, MakeFSub)
{
    auto mod = load_test_module();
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
        uint32_t c1_id = c1->result_id();
        uint32_t c2_id = c2->result_id();
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1_id, c2_id};
    }

    auto f = spirv_rewriter::make_fsub(*mod, float_id, consts[0], consts[1]);
    ASSERT_NE(f, nullptr);
    EXPECT_EQ(f->opcode(), spv::Op::OpFSub);
    EXPECT_EQ(f->word_count(), 5u);
}

TEST(BuilderExt, MakeFMul)
{
    auto mod = load_test_module();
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
        uint32_t c1_id = c1->result_id();
        uint32_t c2_id = c2->result_id();
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1_id, c2_id};
    }

    auto f = spirv_rewriter::make_fmul(*mod, float_id, consts[0], consts[1]);
    ASSERT_NE(f, nullptr);
    EXPECT_EQ(f->opcode(), spv::Op::OpFMul);
    EXPECT_EQ(f->word_count(), 5u);
}

TEST(BuilderExt, MakeFDiv)
{
    auto mod = load_test_module();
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
        uint32_t c1_id = c1->result_id();
        uint32_t c2_id = c2->result_id();
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1_id, c2_id};
    }

    auto f = spirv_rewriter::make_fdiv(*mod, float_id, consts[0], consts[1]);
    ASSERT_NE(f, nullptr);
    EXPECT_EQ(f->opcode(), spv::Op::OpFDiv);
    EXPECT_EQ(f->word_count(), 5u);
}

TEST(BuilderExt, MakeFRem)
{
    auto mod = load_test_module();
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
        uint32_t c1_id = c1->result_id();
        uint32_t c2_id = c2->result_id();
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1_id, c2_id};
    }

    auto f = spirv_rewriter::make_frem(*mod, float_id, consts[0], consts[1]);
    ASSERT_NE(f, nullptr);
    EXPECT_EQ(f->opcode(), spv::Op::OpFRem);
    EXPECT_EQ(f->word_count(), 5u);
}

TEST(BuilderExt, MakeFMod)
{
    auto mod = load_test_module();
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
        uint32_t c1_id = c1->result_id();
        uint32_t c2_id = c2->result_id();
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1_id, c2_id};
    }

    auto f = spirv_rewriter::make_fmod(*mod, float_id, consts[0], consts[1]);
    ASSERT_NE(f, nullptr);
    EXPECT_EQ(f->opcode(), spv::Op::OpFMod);
    EXPECT_EQ(f->word_count(), 5u);
}

// ── Float comparison (ordered) ─────────────────────────────────────

TEST(BuilderExt, MakeFOrdEqual)
{
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    EXPECT_EQ(bf->opcode(), static_cast<spv::Op>(203));
    EXPECT_EQ(bf->word_count(), 6u);
}

TEST(BuilderExt, MakeBitReverse)
{
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
        uint32_t c1_id = c1->result_id();
        uint32_t c2_id = c2->result_id();
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1_id, c2_id};
    }

    auto c = spirv_rewriter::make_u_greater_than(*mod, bool_id, consts[0], consts[1]);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpUGreaterThan);
    EXPECT_EQ(c->word_count(), 5u);
}

TEST(BuilderExt, MakeULessThan)
{
    auto mod = load_test_module();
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
        uint32_t c1_id = c1->result_id();
        uint32_t c2_id = c2->result_id();
        mod->insert(mod->end(), std::move(c1));
        mod->insert(mod->end(), std::move(c2));
        consts = {c1_id, c2_id};
    }

    auto c = spirv_rewriter::make_u_less_than(*mod, bool_id, consts[0], consts[1]);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpULessThan);
    EXPECT_EQ(c->word_count(), 5u);
}

// ── Logical operators ──────────────────────────────────────────────

TEST(BuilderExt, MakeLogicalEqual)
{
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_loop_merge(*mod, 1u, 1u, 0u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpLoopMerge);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeSelectionMerge)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_selection_merge(*mod, 1u, 0u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpSelectionMerge);
    EXPECT_EQ(c->word_count(), 3u);
}

TEST(BuilderExt, MakeUnreachable)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_unreachable(*mod);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpUnreachable);
    EXPECT_EQ(c->word_count(), 1u);
}

TEST(BuilderExt, MakeKill)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_kill(*mod);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpKill);
    EXPECT_EQ(c->word_count(), 1u);
}

TEST(BuilderExt, MakeTerminateInvocation)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_terminate_invocation(*mod);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpTerminateInvocation);
    EXPECT_EQ(c->word_count(), 1u);
}

// ── Lifetime markers ───────────────────────────────────────────────

TEST(BuilderExt, MakeLifetimeStart)
{
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto scope_id = 1u; // Generic scope

    auto c = spirv_rewriter::make_memory_barrier(*mod, scope_id, spv::Scope::ScopeDevice);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpMemoryBarrier);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeControlBarrier)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_control_barrier(*mod, 1u, 1u, 0u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpControlBarrier);
    EXPECT_EQ(c->word_count(), 5u);
}

TEST(BuilderExt, MakeCopyMemory)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_copy_memory(*mod, 1u, 1u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpCopyMemory);
    EXPECT_EQ(c->word_count(), 4u);
}

TEST(BuilderExt, MakeCopyMemorySized)
{
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_atomic_store(*mod, 1u, 1u, 1u, 1u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpAtomicStore);
    EXPECT_EQ(c->word_count(), 5u);
}

TEST(BuilderExt, MakeAtomicExchange)
{
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto c = spirv_rewriter::make_event(*mod, 1u, 1u);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), static_cast<spv::Op>(290));
    EXPECT_EQ(c->word_count(), 5u);
}

TEST(BuilderExt, MakeIsValidUserEvent)
{
    auto mod = load_test_module();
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
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto si = spirv_rewriter::make_sampled_image(*mod, 1u, 1u);
    ASSERT_NE(si, nullptr);
    EXPECT_EQ(si->opcode(), spv::Op::OpSampledImage);
    EXPECT_EQ(si->word_count(), 4u);
}

TEST(BuilderExt, MakeImageFetch)
{
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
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
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto l = spirv_rewriter::make_layout(*mod, 1u, 0u, spv::StorageClassUniformConstant);
    ASSERT_NE(l, nullptr);
    EXPECT_EQ(l->opcode(), static_cast<spv::Op>(108));
    EXPECT_EQ(l->word_count(), 5u);
}

// ── Decoration builders (group) ────────────────────────────────────

TEST(BuilderExt, MakeDecorationGroup)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto dg = spirv_rewriter::make_decoration_group(*mod);
    ASSERT_NE(dg, nullptr);
    EXPECT_EQ(dg->opcode(), spv::Op::OpDecorationGroup);
    EXPECT_EQ(dg->word_count(), 2u);
}

TEST(BuilderExt, MakeGroupDecorate)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    std::vector<uint32_t> decor_ids = {2u, 3u};
    auto gd = spirv_rewriter::make_group_decorate(*mod, 1u, decor_ids, spv::DecorationAlignment);
    ASSERT_NE(gd, nullptr);
    EXPECT_EQ(gd->opcode(), spv::Op::OpGroupDecorate);
    EXPECT_EQ(gd->word_count(), 5u);
}

TEST(BuilderExt, MakeGroupMemberDecorate)
{
    auto mod = load_test_module();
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
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto em = spirv_rewriter::make_execution_mode(*mod, 1u, spv::ExecutionModeInvocations);
    ASSERT_NE(em, nullptr);
    EXPECT_EQ(em->opcode(), spv::Op::OpExecutionMode);
    EXPECT_EQ(em->word_count(), 4u);
}

TEST(BuilderExt, MakeExecutionModeId)
{
    auto mod = load_test_module();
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
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto mm = spirv_rewriter::make_memory_model(*mod, spv::AddressingModelLogical, spv::MemoryModelGLSL450);
    ASSERT_NE(mm, nullptr);
    EXPECT_EQ(mm->opcode(), spv::Op::OpMemoryModel);
    EXPECT_EQ(mm->word_count(), 5u);
}

// ── Entry point builder ────────────────────────────────────────────

TEST(BuilderExt, MakeEntryPoint)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto ep = spirv_rewriter::make_entry_point(*mod, 1u, 1u, "main");
    ASSERT_NE(ep, nullptr);
    EXPECT_EQ(ep->opcode(), spv::Op::OpEntryPoint);
    EXPECT_EQ(ep->word_count(), 5u);
}

// ── Capability builder ─────────────────────────────────────────────

TEST(BuilderExt, MakeCapability)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto cap = spirv_rewriter::make_capability(*mod, spv::CapabilityMatrix);
    ASSERT_NE(cap, nullptr);
    EXPECT_EQ(cap->opcode(), spv::Op::OpCapability);
    EXPECT_EQ(cap->word_count(), 3u);
}

// ── Extended instruction set ────────────────────────────────────────

TEST(BuilderExt, MakeExtInst)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto ext = spirv_rewriter::make_extinst(*mod, 1u, 1u, 0u);
    ASSERT_NE(ext, nullptr);
    EXPECT_EQ(ext->opcode(), spv::Op::OpExtInst);
    EXPECT_EQ(ext->word_count(), 5u);
}

// ── Phi builder ─────────────────────────────────────────────────────

TEST(BuilderExt, MakePhi)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto int_type = spirv_rewriter::make_type_int(*mod, 32, 0u);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    // Create a phi with two incoming values
    std::vector<spirv_rewriter::PhiIncomingPair> incoming{
        {100u, 10u},
        {200u, 20u},
    };
    auto phi = spirv_rewriter::make_phi(*mod, int_id, incoming);
    ASSERT_NE(phi, nullptr);
    EXPECT_EQ(phi->opcode(), spv::Op::OpPhi);
    EXPECT_EQ(phi->word_count(), 8u);  // 4 + 2*2
    EXPECT_EQ(phi->type_id(), int_id);
    EXPECT_EQ(phi->words()[2], int_id);   // result_type_id
    EXPECT_EQ(phi->words()[3], 100u);     // value_1
    EXPECT_EQ(phi->words()[4], 10u);      // selector_label_1
    EXPECT_EQ(phi->words()[5], 200u);     // value_2
    EXPECT_EQ(phi->words()[6], 20u);      // selector_label_2
}

TEST(BuilderExt, MakePhi_SingleIncoming)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto int_type = spirv_rewriter::make_type_int(*mod, 32, 0u);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    std::vector<spirv_rewriter::PhiIncomingPair> incoming{
        {42u, 1u},
    };
    auto phi = spirv_rewriter::make_phi(*mod, int_id, incoming);
    ASSERT_NE(phi, nullptr);
    EXPECT_EQ(phi->opcode(), spv::Op::OpPhi);
    EXPECT_EQ(phi->word_count(), 6u);  // 4 + 2*1
    EXPECT_EQ(phi->type_id(), int_id);
    EXPECT_EQ(phi->words()[3], 42u);
    EXPECT_EQ(phi->words()[4], 1u);
}

TEST(BuilderExt, MakePhi_IntoModule)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);

    auto int_type = spirv_rewriter::make_type_int(*mod, 32, 0u);
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    // Create some constants to use as phi operands
    auto c1 = spirv_rewriter::make_constant_int(*mod, int_id, 10u);
    auto c2 = spirv_rewriter::make_constant_int(*mod, int_id, 20u);
    uint32_t c1_id = c1->result_id();
    uint32_t c2_id = c2->result_id();
    mod->insert(mod->end(), std::move(c1));
    mod->insert(mod->end(), std::move(c2));

    std::vector<spirv_rewriter::PhiIncomingPair> incoming{
        {c1_id, 100u},
        {c2_id, 200u},
    };
    auto phi = spirv_rewriter::make_phi(*mod, int_id, incoming);
    ASSERT_NE(phi, nullptr);

    mod->insert(mod->end(), std::move(phi));

    // Verify we can find it in the module
    auto phi_found = mod->find_first(spv::Op::OpPhi);
    ASSERT_NE(phi_found, nullptr);
    EXPECT_EQ(phi_found->word_count(), 8u);
}

// ── Extension: KHR ──────────────────────────────────────────────────

TEST(BuilderExt, MakeExtInstWithForwardRefsKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto inst =
        spirv_rewriter::make_ext_inst_with_forward_refs_khr(
            *mod, int_type->result_id(), 100u, 50u, 5u);
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->words()[2], int_type->result_id());
    EXPECT_EQ(inst->words()[3], 100u);
    EXPECT_EQ(inst->words()[4], 50u);
    EXPECT_EQ(inst->words()[5], 5u);
    mod->insert(mod->end(), std::move(inst));
    auto found = mod->find_first(spv::Op::OpExtInstWithForwardRefsKHR);
    ASSERT_NE(found, nullptr);
}

TEST(BuilderExt, MakeDemoteToHelperInvocationExt)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto inst =
        spirv_rewriter::make_demote_to_helper_invocation_ext(*mod);
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 1u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpDemoteToHelperInvocation);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSubgroupAllKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto predicate = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst =
        spirv_rewriter::make_subgroup_all_khr(
            *mod, int_type->result_id(), predicate->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupAllKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeFmaKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto float_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto a = spirv_rewriter::make_constant_float(*mod, float_type->result_id(), 1.0f);
    auto b = spirv_rewriter::make_constant_float(*mod, float_type->result_id(), 2.0f);
    auto c = spirv_rewriter::make_constant_float(*mod, float_type->result_id(), 3.0f);
    auto inst = spirv_rewriter::make_fma_khr(
        *mod, float_type->result_id(), a->result_id(),
        b->result_id(), c->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpFmaKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSDotKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto a = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto b = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_sdot_khr(
        *mod, int_type->result_id(), a->result_id(), b->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSDotKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeUDotAccSatKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto a = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto b = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto c = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto inst = spirv_rewriter::make_udot_acc_sat_khr(
        *mod, int_type->result_id(), a->result_id(),
        b->result_id(), c->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpUDotAccSatKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeTypeCooperativeMatrixKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto comp_type = spirv_rewriter::make_type_float(*mod, 16u);
    auto scope = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto rows = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto cols = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto use = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_type_cooperative_matrix_khr(
        *mod, 1u, comp_type->result_id(), scope->result_id(),
        rows->result_id(), cols->result_id(), use->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 7u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpTypeCooperativeMatrixKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeTypeRayQueryKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto inst =
        spirv_rewriter::make_type_ray_query_khr(*mod, 1u);
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 2u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpTypeRayQueryKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryProceedKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto bool_type = spirv_rewriter::make_type_bool(*mod);
    auto rayquery = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_ray_query_proceed_khr(
        *mod, bool_type->result_id(), rayquery->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryProceedKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeTraceRayKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto accel = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto rayflags = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto cullmask = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto sbtoffset = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto sbtstride = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto missindex = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto origin = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto tmin = spirv_rewriter::make_constant_float(*mod, 32u, 0.0f);
    auto direction = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto tmax = spirv_rewriter::make_constant_float(*mod, 32u, 1.0f);
    auto payload = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_trace_ray_khr(
        *mod, accel->result_id(), rayflags->result_id(),
        cullmask->result_id(), sbtoffset->result_id(),
        sbtstride->result_id(), missindex->result_id(),
        origin->result_id(), tmin->result_id(),
        direction->result_id(), tmax->result_id(),
        payload->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 13u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpTraceRayKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeReportIntersectionKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto hit = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto hitkind = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_report_intersection_khr(
        *mod, int_type->result_id(), hit->result_id(), hitkind->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpReportIntersectionKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeGroupIMulKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto scope = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto op = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto x = spirv_rewriter::make_constant_int(*mod, 32u, 5u);
    auto inst = spirv_rewriter::make_group_imul_khr(
        *mod, int_type->result_id(), scope->result_id(),
        op->result_id(), x->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpGroupIMulKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeUntypedPrefetchKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto ptr_type = spirv_rewriter::make_type_pointer(
        *mod, spv::StorageClass::StorageClassFunction, 32u);
    auto ptr = spirv_rewriter::make_variable(*mod, ptr_type->result_id(), 0u, 0u);
    auto num_bytes = spirv_rewriter::make_constant_int(*mod, 32u, 64u);
    auto rw = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto locality = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto cache = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_untyped_prefetch_khr(
        *mod, ptr_type->result_id(), ptr->result_id(),
        num_bytes->result_id(), rw->result_id(),
        locality->result_id(), cache->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 7u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpUntypedPrefetchKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeGroupNonUniformRotateKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto scope = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto value = spirv_rewriter::make_constant_int(*mod, 32u, 42u);
    auto delta = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto cluster = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto inst = spirv_rewriter::make_group_non_uniform_rotate_khr(
        *mod, int_type->result_id(), scope->result_id(),
        value->result_id(), delta->result_id(), cluster->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 7u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpGroupNonUniformRotateKHR);
    mod->insert(mod->end(), std::move(inst));
}

// ── Extension: EXT ──────────────────────────────────────────────────

TEST(BuilderExt, MakeHitObjectGetHitKindExt)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto hitobject = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_hitobject_ext_get_hit_kind_ext(
        *mod, int_type->result_id(), hitobject->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpHitObjectGetHitKindEXT);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeHitObjectRecordMissExt)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto hitobject = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto rayflags = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto missindex = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto origin = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto tmin = spirv_rewriter::make_constant_float(*mod, 32u, 0.0f);
    auto direction = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto payload = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_hitobject_ext_record_miss_ext(
        *mod, hitobject->result_id(), rayflags->result_id(),
        missindex->result_id(), origin->result_id(), tmin->result_id(),
        direction->result_id(), payload->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 9u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpHitObjectRecordMissEXT);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeHitObjectTraceRayExt)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto hitobject = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto accel = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto rayflags = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto cullmask = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto sbtoffset = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto sbtstride = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_hitobject_ext_trace_ray_ext(
        *mod, hitobject->result_id(), accel->result_id(),
        rayflags->result_id(), cullmask->result_id(),
        sbtoffset->result_id(), sbtstride->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 8u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpHitObjectTraceRayEXT);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeTypeHitObjectExt)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto inst = spirv_rewriter::make_type_hitobject_ext(*mod, 1u);
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 2u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpTypeHitObjectEXT);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeAtomicFMinEXT)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto float_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto ptr_type = spirv_rewriter::make_type_pointer(
        *mod, spv::StorageClass::StorageClassFunction, 32u);
    auto ptr = spirv_rewriter::make_variable(*mod, ptr_type->result_id(), 0u, 0u);
    auto semantics = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto value = spirv_rewriter::make_constant_float(*mod, float_type->result_id(), 1.0f);
    auto inst = spirv_rewriter::make_atomic_f_min_ext(
        *mod, float_type->result_id(), ptr->result_id(),
        semantics->result_id(), value->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpAtomicFMinEXT);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeCooperativeMatrixReduceEXT)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto matrix = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto reduce_op = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto combine = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_cooperative_matrix_reduce_ext(
        *mod, int_type->result_id(), matrix->result_id(),
        reduce_op->result_id(), combine->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpCooperativeMatrixReduceEXT);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeEmitMeshTasksExt)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto gx = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto gy = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto gz = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto payload = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_emit_mesh_tasks_ext(
        *mod, gx->result_id(), gy->result_id(),
        gz->result_id(), payload->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpEmitMeshTasksEXT);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeControlBarrierArriveExt)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto exec_scope = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto mem_scope = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto semantics = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_control_barrier_arrive_ext(
        *mod, exec_scope->result_id(), mem_scope->result_id(),
        semantics->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpControlBarrierArriveEXT);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeImageSampleFootprintNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto result_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto sampled_img = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto coords = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto granularity = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto inst = spirv_rewriter::make_image_sample_footprint_nv(
        *mod, result_type->result_id(), sampled_img->result_id(),
        coords->result_id(), granularity->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpImageSampleFootprintNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeHitObjectRecordHitMotionNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto hitobject = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto accel = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto instance = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto primitive = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto geometry = spirv_rewriter::make_constant_int(*mod, 32u, 5u);
    auto inst = spirv_rewriter::make_hitobject_record_hit_motion_nv(
        *mod, hitobject->result_id(), accel->result_id(),
        instance->result_id(), primitive->result_id(),
        geometry->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 7u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpHitObjectRecordHitMotionNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeReorderThreadWithHitObjectNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto hitobject = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto hint = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto bits = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_reorder_thread_with_hitobject_nv(
        *mod, hitobject->result_id(), hint->result_id(), bits->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpReorderThreadWithHitObjectNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeTypeCooperativeMatrixNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto comp_type = spirv_rewriter::make_type_float(*mod, 16u);
    auto scope = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto rows = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto cols = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto inst = spirv_rewriter::make_type_cooperative_matrix_nv(
        *mod, 1u, comp_type->result_id(), scope->result_id(),
        rows->result_id(), cols->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpTypeCooperativeMatrixNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeExecuteCallableNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto sbtindex = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto calldata = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_execute_callable_nv(
        *mod, sbtindex->result_id(), calldata->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 3u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpExecuteCallableNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeCooperativeMatrixTransposeNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto result_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto matrix = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_cooperative_matrix_transpose_nv(
        *mod, result_type->result_id(), matrix->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpCooperativeMatrixTransposeNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeQCOMBlockMatchSSD)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto result_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto image = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto offset = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto extent = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto block = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto inst = spirv_rewriter::make_image_block_match_ssd_qcom(
        *mod, result_type->result_id(), image->result_id(),
        offset->result_id(), extent->result_id(), block->result_id(),
        offset->result_id(), extent->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 9u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpImageBlockMatchSSDQCOM);
    mod->insert(mod->end(), std::move(inst));
}

// ── Extension: INTEL ────────────────────────────────────────────────

TEST(BuilderExt, MakeConvertFToBF16INTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto bf16_type = spirv_rewriter::make_type_float(*mod, 16u);
    auto f32 = spirv_rewriter::make_constant_float(*mod, 32u, 1.5f);
    auto inst = spirv_rewriter::make_convert_f_to_bf16_inTEL(
        *mod, bf16_type->result_id(), f32->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpConvertFToBF16INTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeConvertBF16ToF)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto f32_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto bf16 = spirv_rewriter::make_constant_float(*mod, 16u, 1.5f);
    auto inst = spirv_rewriter::make_convert_bf16_to_f_inTEL(
        *mod, f32_type->result_id(), bf16->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpConvertBF16ToFINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeIAddSatINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto a = spirv_rewriter::make_constant_int(*mod, 32u, 1000000u);
    auto b = spirv_rewriter::make_constant_int(*mod, 32u, 2000000u);
    auto inst = spirv_rewriter::make_i_add_sat_inTEL(
        *mod, int_type->result_id(), a->result_id(), b->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpIAddSatINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeUAverageRoundedINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto a = spirv_rewriter::make_constant_int(*mod, 32u, 10u);
    auto b = spirv_rewriter::make_constant_int(*mod, 32u, 20u);
    auto inst = spirv_rewriter::make_u_average_rounded_inTEL(
        *mod, int_type->result_id(), a->result_id(), b->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpUAverageRoundedINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeIMul32x16INTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto a = spirv_rewriter::make_constant_int(*mod, 32u, 5u);
    auto b = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto inst = spirv_rewriter::make_i_mul_32x16_inTEL(
        *mod, int_type->result_id(), a->result_id(), b->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpIMul32x16INTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeMaskedGatherINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto ptr_vec = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto align = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto mask = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto fill = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_masked_gather_inTEL(
        *mod, int_type->result_id(), ptr_vec->result_id(),
        align->result_id(), mask->result_id(), fill->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 7u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpMaskedGatherINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeMaskedScatterINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto input = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto ptr_vec = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto align = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto mask = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_masked_scatter_inTEL(
        *mod, input->result_id(), ptr_vec->result_id(),
        align->result_id(), mask->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpMaskedScatterINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeVariableLengthArray)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto ptr_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto length = spirv_rewriter::make_constant_int(*mod, 32u, 10u);
    auto inst = spirv_rewriter::make_variable_length_array_inTEL(
        *mod, ptr_type->result_id(), length->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpVariableLengthArrayINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSaveRestoreMemory)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto ptr = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto save = spirv_rewriter::make_save_memory_inTEL(*mod, ptr->result_id());
    ASSERT_NE(save, nullptr);
    EXPECT_EQ(save->word_count(), 2u);
    EXPECT_EQ(save->opcode(), spv::Op::OpSaveMemoryINTEL);
    mod->insert(mod->end(), std::move(save));

    auto restore = spirv_rewriter::make_restore_memory_inTEL(*mod);
    ASSERT_NE(restore, nullptr);
    EXPECT_EQ(restore->word_count(), 1u);
    EXPECT_EQ(restore->opcode(), spv::Op::OpRestoreMemoryINTEL);
    mod->insert(mod->end(), std::move(restore));
}

TEST(BuilderExt, MakeSubgroupShuffleINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto data = spirv_rewriter::make_constant_int(*mod, 32u, 42u);
    auto inv = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_subgroup_shuffle_inTEL(
        *mod, int_type->result_id(), data->result_id(), inv->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupShuffleINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSubgroupShuffleDownINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto current = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto next = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto delta = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto inst = spirv_rewriter::make_subgroup_shuffle_down_inTEL(
        *mod, int_type->result_id(), current->result_id(),
        next->result_id(), delta->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupShuffleDownINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeConstantFunctionPointerINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto ptr_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto func = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_constant_function_pointer_inTEL(
        *mod, ptr_type->result_id(), func->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpConstantFunctionPointerINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeFunctionPointerCallINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto func = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto operand = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_function_pointer_call_inTEL(
        *mod, int_type->result_id(), func->result_id(), operand->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpFunctionPointerCallINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSubgroupShuffleXorINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto data = spirv_rewriter::make_constant_int(*mod, 32u, 42u);
    auto value = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto inst = spirv_rewriter::make_subgroup_shuffle_xor_inTEL(
        *mod, int_type->result_id(), data->result_id(), value->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupShuffleXorINTEL);
    mod->insert(mod->end(), std::move(inst));
}

// ── Extension: INTEL (continued) ────────────────────────────────────

TEST(BuilderExt, MakeSubgroupBlockReadINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto ptr = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_subgroup_block_read_inTEL(
        *mod, int_type->result_id(), ptr->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupBlockReadINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSubgroupBlockWriteINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto ptr = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto data = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_subgroup_block_write_inTEL(
        *mod, ptr->result_id(), data->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 3u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupBlockWriteINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSubgroupImageBlockReadINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto vec4_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto image = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto coord = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_subgroup_image_block_read_inTEL(
        *mod, vec4_type->result_id(), image->result_id(), coord->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupImageBlockReadINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeConvertHandleToImageINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto img_type = spirv_rewriter::make_type_image(
        *mod, spirv_rewriter::make_type_int(*mod, 32u, 0u)->result_id(),
        spv::Dim::Dim2D, false, false, true);
    auto handle = spirv_rewriter::make_constant_int(*mod, 32u, 42u);
    auto inst = spirv_rewriter::make_convert_handle_to_image_inTEL(
        *mod, img_type->result_id(), handle->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpConvertHandleToImageINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSubgroupImageMediaBlockWriteINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto image = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto coord = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto width = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto height = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto data = spirv_rewriter::make_constant_int(*mod, 32u, 5u);
    auto inst = spirv_rewriter::make_subgroup_image_media_block_write_inTEL(
        *mod, image->result_id(), coord->result_id(), width->result_id(),
        height->result_id(), data->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupImageMediaBlockWriteINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakePredicatedStoreINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto ptr = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto obj = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto pred = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_predicated_store_inTEL(
        *mod, ptr->result_id(), obj->result_id(), pred->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpPredicatedStoreINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeUntypedVariableLengthArrayINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto ptr_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto elem_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto length = spirv_rewriter::make_constant_int(*mod, 32u, 10u);
    auto inst = spirv_rewriter::make_untyped_variable_length_array_inTEL(
        *mod, ptr_type->result_id(), elem_type->result_id(), length->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpUntypedVariableLengthArrayINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSpecConstantTargetINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto target = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto features = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_spec_constant_target_inTEL(
        *mod, int_type->result_id(), target->result_id(), features->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSpecConstantTargetINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeAsmCallINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto asm_id = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto arg = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_asm_call_inTEL(
        *mod, int_type->result_id(), asm_id->result_id(), arg->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpAsmCallINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeStochasticRoundFToF)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto float_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto value = spirv_rewriter::make_constant_float(*mod, float_type->result_id(), 1.5f);
    auto seed = spirv_rewriter::make_constant_int(*mod, 32u, 42u);
    auto inst = spirv_rewriter::make_stochastic_round_f_to_f_inTEL(
        *mod, float_type->result_id(), value->result_id(), seed->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpStochasticRoundFToFINTEL);
    mod->insert(mod->end(), std::move(inst));
}

// ── Extension: INTEL (2DBlockIO) ────────────────────────────────────

TEST(BuilderExt, MakeSubgroup2DBlockLoadINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto elem_sz = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto bw = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto bh = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto bc = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto src = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto mw = spirv_rewriter::make_constant_int(*mod, 32u, 64u);
    auto mh = spirv_rewriter::make_constant_int(*mod, 32u, 64u);
    auto mp = spirv_rewriter::make_constant_int(*mod, 32u, 256u);
    auto coord = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto dst = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_subgroup_2d_block_load_inTEL(
        *mod, elem_sz->result_id(), bw->result_id(), bh->result_id(),
        bc->result_id(), src->result_id(), mw->result_id(),
        mh->result_id(), mp->result_id(), coord->result_id(), dst->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 11u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroup2DBlockLoadINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSubgroup2DBlockPrefetchINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto elem_sz = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto bw = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto bh = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto bc = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto src = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto mw = spirv_rewriter::make_constant_int(*mod, 32u, 64u);
    auto mh = spirv_rewriter::make_constant_int(*mod, 32u, 64u);
    auto mp = spirv_rewriter::make_constant_int(*mod, 32u, 256u);
    auto coord = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_subgroup_2d_block_prefetch_inTEL(
        *mod, elem_sz->result_id(), bw->result_id(), bh->result_id(),
        bc->result_id(), src->result_id(), mw->result_id(),
        mh->result_id(), mp->result_id(), coord->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 10u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroup2DBlockPrefetchINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSubgroupMatrixMultiplyAccumulateINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto k = spirv_rewriter::make_constant_int(*mod, 32u, 16u);
    auto a = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto b = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto c = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto inst = spirv_rewriter::make_subgroup_matrix_multiply_accumulate_inTEL(
        *mod, k->result_id(), a->result_id(), b->result_id(), c->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 7u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupMatrixMultiplyAccumulateINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeTypeTensorLayoutNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto dim = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto clamp = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_type_tensor_layout_nv(
        *mod, 100u, dim->result_id(), clamp->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpTypeTensorLayoutNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeCreateTensorLayoutNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto layout_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto inst = spirv_rewriter::make_create_tensor_layout_nv(
        *mod, layout_type->result_id(), 100u);
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 3u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpCreateTensorLayoutNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSubgroup2DBlockStoreINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto elem_sz = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto bw = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto bh = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto bc = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto src = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto dst = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto mw = spirv_rewriter::make_constant_int(*mod, 32u, 64u);
    auto mh = spirv_rewriter::make_constant_int(*mod, 32u, 64u);
    auto mp = spirv_rewriter::make_constant_int(*mod, 32u, 256u);
    auto coord = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_subgroup_2d_block_store_inTEL(
        *mod, elem_sz->result_id(), bw->result_id(), bh->result_id(),
        bc->result_id(), src->result_id(), dst->result_id(),
        mw->result_id(), mh->result_id(), mp->result_id(), coord->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 11u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroup2DBlockStoreINTEL);
    mod->insert(mod->end(), std::move(inst));
}

// ── Extension: INTEL (AvcMotionEstimation) ──────────────────────────

TEST(BuilderExt, MakeAvcMceConvertToImePayloadINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto payload = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_avc_mce_convert_to_ime_payload_inTEL(
        *mod, int_type->result_id(), payload->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupAvcMceConvertToImePayloadINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeAvcMceGetMotionVectorsINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto payload = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_avc_mce_get_motion_vectors_inTEL(
        *mod, int_type->result_id(), payload->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupAvcMceGetMotionVectorsINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeAvcMceSetInterBaseMultiReferencePenaltyINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto p1 = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto p2 = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_avc_mce_set_inter_base_multi_reference_penalty_inTEL(
        *mod, int_type->result_id(), p1->result_id(), p2->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(),
        spv::Op::OpSubgroupAvcMceSetInterBaseMultiReferencePenaltyINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeAvcSicInitializeINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto payload = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_avc_sic_initialize_inTEL(
        *mod, int_type->result_id(), payload->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupAvcSicInitializeINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeConditionalExtensionINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto ext = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_conditional_extension_inTEL(
        *mod, int_type->result_id(), ext->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpConditionalExtensionINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeConditionalCopyObjectINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto cond = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto tv = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto fv = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto inst = spirv_rewriter::make_conditional_copy_object_inTEL(
        *mod, int_type->result_id(), cond->result_id(),
        tv->result_id(), fv->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpConditionalCopyObjectINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeVmeImageINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto vme_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto img_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto sampler = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_vme_image_inTEL(
        *mod, vme_type->result_id(), img_type->result_id(), sampler->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpVmeImageINTEL);
    mod->insert(mod->end(), std::move(inst));
}

// ── Extension: INTEL (AvcMotionEstimation continued) ────────────────

TEST(BuilderExt, MakeAvcMceSetAcOnlyHaarINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto param = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto payload = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_avc_mce_set_ac_only_haar_inTEL(
        *mod, int_type->result_id(), param->result_id(), payload->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupAvcMceSetAcOnlyHaarINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeAvcImeEvaluateWithSingleReferenceINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto src = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto ref = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto payload = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto inst = spirv_rewriter::make_avc_ime_evaluate_with_single_reference_inTEL(
        *mod, int_type->result_id(), src->result_id(),
        ref->result_id(), payload->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(),
        spv::Op::OpSubgroupAvcImeEvaluateWithSingleReferenceINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeAvcSicEvaluateWithDualReferenceINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto src = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto fwd = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto bwd = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto payload = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto inst = spirv_rewriter::make_avc_sic_evaluate_with_dual_reference_inTEL(
        *mod, int_type->result_id(), src->result_id(),
        fwd->result_id(), bwd->result_id(), payload->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 7u);
    EXPECT_EQ(inst->opcode(),
        spv::Op::OpSubgroupAvcSicEvaluateWithDualReferenceINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeAsmINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto asm_type = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto target = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto instr = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto cons = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto inst = spirv_rewriter::make_asm_inTEL(*mod, int_type->result_id(),
        asm_type->result_id(), target->result_id(),
        instr->result_id(), cons->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 7u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpAsmINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeTypeAvcImePayloadINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto inst = spirv_rewriter::make_type_avc_ime_payload_inTEL(*mod, 100u);
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 2u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpTypeAvcImePayloadINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakePauseINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto clock = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_pause_inTEL(*mod, clock->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 2u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpPauseINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeBitwiseFunctionINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto a = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto b = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto c = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto lut = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto inst = spirv_rewriter::make_bitwise_function_inTEL(
        *mod, int_type->result_id(), a->result_id(), b->result_id(),
        c->result_id(), lut->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 7u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpBitwiseFunctionINTEL);
    mod->insert(mod->end(), std::move(inst));
}

// ── Extension: INTEL (FME/BME + SicConfigure + ArbitraryFloat) ─────

TEST(BuilderExt, MakeFmeInitializeINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto coord = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto mv = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto major = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto minor = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto dir = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto px_res = spirv_rewriter::make_constant_int(*mod, 32u, 5u);
    auto inst = spirv_rewriter::make_fme_initialize_inTEL(
        *mod, int_type->result_id(), coord->result_id(),
        mv->result_id(), major->result_id(), minor->result_id(),
        dir->result_id(), px_res->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 9u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupAvcFmeInitializeINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeBmeInitializeINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto coord = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto mv = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto major = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto minor = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto dir = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto px_res = spirv_rewriter::make_constant_int(*mod, 32u, 5u);
    auto inst = spirv_rewriter::make_bme_initialize_inTEL(
        *mod, int_type->result_id(), coord->result_id(),
        mv->result_id(), major->result_id(), minor->result_id(),
        dir->result_id(), px_res->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 10u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupAvcBmeInitializeINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSicConfigureSkcINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto skip = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto mask = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto mv = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto bw = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto sad = spirv_rewriter::make_constant_int(*mod, 32u, 5u);
    auto payload = spirv_rewriter::make_constant_int(*mod, 32u, 6u);
    auto inst = spirv_rewriter::make_sic_configure_skc_inTEL(
        *mod, int_type->result_id(), skip->result_id(),
        mask->result_id(), mv->result_id(), bw->result_id(),
        sad->result_id(), payload->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 9u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSubgroupAvcSicConfigureSkcINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeArbitraryFloatLogINTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto float_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto a = spirv_rewriter::make_constant_float(*mod, 32u, 1.0f);
    auto ma = spirv_rewriter::make_constant_int(*mod, 32u, 8u);
    auto mr = spirv_rewriter::make_constant_int(*mod, 32u, 16u);
    auto sn = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto rnd = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto acc = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_arbitrary_float_log_inTEL(
        *mod, float_type->result_id(), a->result_id(),
        ma->result_id(), mr->result_id(), sn->result_id(),
        rnd->result_id(), acc->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 10u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpArbitraryFloatLogINTEL);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeArbitraryFloatAtan2INTEL)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto float_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto a = spirv_rewriter::make_constant_float(*mod, 32u, 1.0f);
    auto ma = spirv_rewriter::make_constant_int(*mod, 32u, 8u);
    auto b = spirv_rewriter::make_constant_float(*mod, 32u, 2.0f);
    auto mb = spirv_rewriter::make_constant_int(*mod, 32u, 16u);
    auto mr = spirv_rewriter::make_constant_int(*mod, 32u, 32u);
    auto sn = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_arbitrary_float_atan2_inTEL(
        *mod, float_type->result_id(), a->result_id(),
        ma->result_id(), b->result_id(), mb->result_id(),
        mr->result_id(), sn->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 10u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpArbitraryFloatATan2INTEL);
    mod->insert(mod->end(), std::move(inst));
}

// ── Extension: QCOM (ImageGather + SampleWeighted) ─────────────────

TEST(BuilderExt, MakeImageGatherQCOM)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto vec4_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto sampled_img = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto coords = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto comp = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto mode = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_image_gather_qcom(
        *mod, vec4_type->result_id(), sampled_img->result_id(),
        coords->result_id(), comp->result_id(), mode->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 7u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpImageGatherQCOM);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeImageSampleWeightedQCOM)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto float_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto texture = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto coords = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto weights = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto inst = spirv_rewriter::make_image_sample_weighted_qcom(
        *mod, float_type->result_id(), texture->result_id(),
        coords->result_id(), weights->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpImageSampleWeightedQCOM);
    mod->insert(mod->end(), std::move(inst));
}

// ── Extension: NV (TensorAddressing continued) ─────────────────────

TEST(BuilderExt, MakeTensorViewSetDimensionNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto view = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto dim = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_tensor_view_set_dimension_nv(
        *mod, int_type->result_id(), 100u, view->result_id(), dim->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpTensorViewSetDimensionNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeTensorLayoutSetClampValueNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto layout = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto value = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_tensor_layout_set_clamp_value_nv(
        *mod, int_type->result_id(), 100u, layout->result_id(), value->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpTensorLayoutSetClampValueNV);
    mod->insert(mod->end(), std::move(inst));
}

// ── Extension: NV (CooperativeVector + BindlessTexture) ────────────

TEST(BuilderExt, MakeCooperativeVectorMatrixMulAddNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto a = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto b = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_cooperative_vector_matrix_mul_add_nv(
        *mod, int_type->result_id(), 100u, a->result_id(), b->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpCooperativeVectorMatrixMulAddNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeSamplerImageAddressingModeNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto bit_width = spirv_rewriter::make_constant_int(*mod, 32u, 32u);
    auto inst = spirv_rewriter::make_sampler_image_addressing_mode_nv(
        *mod, bit_width->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 2u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpSamplerImageAddressingModeNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeConvertUToImageNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto float_type = spirv_rewriter::make_type_float(*mod, 32u);
    auto img_type = spirv_rewriter::make_type_image(*mod, float_type->result_id(),
        spv::Dim::Dim2D, false, false, false);
    auto operand = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_convert_u_to_image_nv(
        *mod, img_type->result_id(), 100u, operand->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpConvertUToImageNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeConvertImageToUNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto img = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_convert_image_to_u_nv(
        *mod, int_type->result_id(), 100u, img->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpConvertImageToUNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeCooperativeVectorOuterProductAccumulateNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto va = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto vb = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto layout = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto accum = spirv_rewriter::make_constant_int(*mod, 32u, 4u);
    auto subnormal = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_cooperative_vector_outer_product_accumulate_nv(
        *mod, int_type->result_id(), 100u, va->result_id(), vb->result_id(),
        layout->result_id(), accum->result_id(), subnormal->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 8u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpCooperativeVectorOuterProductAccumulateNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeCooperativeMatrixLoadTensorNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto memory = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto tensor = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto offset = spirv_rewriter::make_constant_int(*mod, 32u, 3u);
    auto mem_acc = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto tensor_acc = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_cooperative_matrix_load_tensor_nv(
        *mod, int_type->result_id(), 100u, memory->result_id(),
        tensor->result_id(), offset->result_id(),
        mem_acc->result_id(), tensor_acc->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 8u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpCooperativeMatrixLoadTensorNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeCooperativeMatrixStoreTensorNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto memory = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto tensor = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto mem_acc = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto tensor_acc = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_cooperative_matrix_store_tensor_nv(
        *mod, int_type->result_id(), 100u, memory->result_id(),
        tensor->result_id(), mem_acc->result_id(), tensor_acc->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 7u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpCooperativeMatrixStoreTensorNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeCooperativeVectorLoadNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto memory = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto tensor = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto mem_acc = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_cooperative_vector_load_nv(
        *mod, int_type->result_id(), 100u, memory->result_id(),
        tensor->result_id(), mem_acc->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 7u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpCooperativeVectorLoadNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeTensorViewSetClipNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto tv = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto dim = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto cv = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto ce = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto ma = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_tensor_view_set_clip_nv(
        *mod, int_type->result_id(), 200u, tv->result_id(),
        dim->result_id(), cv->result_id(), ce->result_id(),
        ma->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 9u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpTensorViewSetClipNV);
    mod->insert(mod->end(), std::move(inst));
}

// ── KHR Ray Query Getters ──────────────────────────────────────────

TEST(BuilderExt, MakeRayQueryGetRayTMinKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_ray_query_get_ray_t_min_khr(
        *mod, int_type->result_id(), rq->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetRayTMinKHR);
    EXPECT_EQ(inst->words()[2], int_type->result_id());
    EXPECT_EQ(inst->words()[3], rq->result_id());
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetRayFlagsKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_ray_query_get_ray_flags_khr(
        *mod, int_type->result_id(), rq->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetRayFlagsKHR);
    EXPECT_EQ(inst->words()[2], int_type->result_id());
    EXPECT_EQ(inst->words()[3], rq->result_id());
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetWorldRayDirectionKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto vec3 = spirv_rewriter::make_type_vector(
        *mod, spirv_rewriter::make_type_float(*mod, 32)->result_id(), 3);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_ray_query_get_world_ray_direction_khr(
        *mod, vec3->result_id(), rq->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetWorldRayDirectionKHR);
    EXPECT_EQ(inst->words()[2], vec3->result_id());
    EXPECT_EQ(inst->words()[3], rq->result_id());
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetWorldRayOriginKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto vec3 = spirv_rewriter::make_type_vector(
        *mod, spirv_rewriter::make_type_float(*mod, 32)->result_id(), 3);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_ray_query_get_world_ray_origin_khr(
        *mod, vec3->result_id(), rq->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetWorldRayOriginKHR);
    EXPECT_EQ(inst->words()[2], vec3->result_id());
    EXPECT_EQ(inst->words()[3], rq->result_id());
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionTKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_t_khr(
        *mod, float_type->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetIntersectionTKHR);
    EXPECT_EQ(inst->words()[2], float_type->result_id());
    EXPECT_EQ(inst->words()[3], rq->result_id());
    EXPECT_EQ(inst->words()[4], inter->result_id());
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionInstanceIdKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_instance_id_khr(
        *mod, int_type->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetIntersectionInstanceIdKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionInstanceCustomIndexKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_instance_custom_index_khr(
        *mod, int_type->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(),
              spv::Op::OpRayQueryGetIntersectionInstanceCustomIndexKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionBarycentricsKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto vec2 = spirv_rewriter::make_type_vector(
        *mod, spirv_rewriter::make_type_float(*mod, 32)->result_id(), 2);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_barycentrics_khr(
        *mod, vec2->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetIntersectionBarycentricsKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionFrontFaceKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto bool_type = spirv_rewriter::make_type_bool(*mod);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_front_face_khr(
        *mod, bool_type->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetIntersectionFrontFaceKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionObjectToWorldKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto mat4 = spirv_rewriter::make_type_matrix(
        *mod, spirv_rewriter::make_type_float(*mod, 32)->result_id(), 4);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_object_to_world_khr(
        *mod, mat4->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetIntersectionObjectToWorldKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionWorldToObjectKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto mat4 = spirv_rewriter::make_type_matrix(
        *mod, spirv_rewriter::make_type_float(*mod, 32)->result_id(), 4);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_world_to_object_khr(
        *mod, mat4->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetIntersectionWorldToObjectKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionCandidateAABBOpaqueKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto bool_type = spirv_rewriter::make_type_bool(*mod);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_candidate_aabb_opaque_khr(
        *mod, bool_type->result_id(), rq->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 5u);
    EXPECT_EQ(inst->opcode(),
              spv::Op::OpRayQueryGetIntersectionCandidateAABBOpaqueKHR);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionTriangleVertexPositionsKHR)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto vec3 = spirv_rewriter::make_type_vector(
        *mod, spirv_rewriter::make_type_float(*mod, 32)->result_id(), 3);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_triangle_vertex_positions_khr(
        *mod, vec3->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(),
              spv::Op::OpRayQueryGetIntersectionTriangleVertexPositionsKHR);
    mod->insert(mod->end(), std::move(inst));
}

// ── AMDX At-Level Getters ──────────────────────────────────────────

TEST(BuilderExt, MakeGetInstanceCustomIndexAtLevelAMDX)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto level = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_get_instance_custom_index_at_level_amdx(
        *mod, int_type->result_id(), level->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpGetInstanceCustomIndexAtLevelAMDX);
    EXPECT_EQ(inst->words()[2], int_type->result_id());
    EXPECT_EQ(inst->words()[3], level->result_id());
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeGetInstanceIdAtLevelAMDX)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto level = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_get_instance_id_at_level_amdx(
        *mod, int_type->result_id(), level->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpGetInstanceIdAtLevelAMDX);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeGetWorldToObjectAtLevelAMDX)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto mat4 = spirv_rewriter::make_type_matrix(
        *mod, spirv_rewriter::make_type_float(*mod, 32)->result_id(), 4);
    auto level = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_get_world_to_object_at_level_amdx(
        *mod, mat4->result_id(), level->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 4u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpGetWorldToObjectAtLevelAMDX);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionInstanceLevelAMDX)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto level = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_instance_level_amdx(
        *mod, int_type->result_id(), rq->result_id(), inter->result_id(),
        level->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetIntersectionInstanceLevelAMDX);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionInstanceIdAtLevelAMDX)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto int_type = spirv_rewriter::make_type_int(*mod, 32u, 0u);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto level = spirv_rewriter::make_constant_int(*mod, 32u, 0u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_instance_id_at_level_amdx(
        *mod, int_type->result_id(), rq->result_id(), inter->result_id(),
        level->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(),
              spv::Op::OpRayQueryGetIntersectionInstanceIdAtLevelAMDX);
    mod->insert(mod->end(), std::move(inst));
}

// ── NV Ray Query & HitObject Getters ───────────────────────────────

TEST(BuilderExt, MakeRayQueryGetIntersectionSpherePositionNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto vec3 = spirv_rewriter::make_type_vector(
        *mod, spirv_rewriter::make_type_float(*mod, 32)->result_id(), 3);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_sphere_position_nv(
        *mod, vec3->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetIntersectionSpherePositionNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionSphereRadiusNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto float_type = spirv_rewriter::make_type_float(*mod, 32);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_sphere_radius_nv(
        *mod, float_type->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetIntersectionSphereRadiusNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionLSSPositionsNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto vec3 = spirv_rewriter::make_type_vector(
        *mod, spirv_rewriter::make_type_float(*mod, 32)->result_id(), 3);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_lss_positions_nv(
        *mod, vec3->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetIntersectionLSSPositionsNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryGetIntersectionLSSRadiiNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto vec2 = spirv_rewriter::make_type_vector(
        *mod, spirv_rewriter::make_type_float(*mod, 32)->result_id(), 2);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_get_intersection_lss_radii_nv(
        *mod, vec2->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryGetIntersectionLSSRadiiNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryIsSphereHitNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto bool_type = spirv_rewriter::make_type_bool(*mod);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_is_sphere_hit_nv(
        *mod, bool_type->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryIsSphereHitNV);
    mod->insert(mod->end(), std::move(inst));
}

TEST(BuilderExt, MakeRayQueryIsLSSHitNV)
{
    auto mod = load_test_module();
    ASSERT_NE(mod, nullptr);
    auto bool_type = spirv_rewriter::make_type_bool(*mod);
    auto rq = spirv_rewriter::make_constant_int(*mod, 32u, 1u);
    auto inter = spirv_rewriter::make_constant_int(*mod, 32u, 2u);
    auto inst = spirv_rewriter::make_ray_query_is_lss_hit_nv(
        *mod, bool_type->result_id(), rq->result_id(), inter->result_id());
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->word_count(), 6u);
    EXPECT_EQ(inst->opcode(), spv::Op::OpRayQueryIsLSSHitNV);
    mod->insert(mod->end(), std::move(inst));
}
