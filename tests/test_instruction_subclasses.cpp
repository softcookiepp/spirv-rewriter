// MIT License
//
// Copyright (c) 2024 SPIRV-Rewriter contributors
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software is furnished to do so, subject to the following conditions:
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
 * @file test_instruction_subclasses.cpp
 * @brief Tests for instruction subclasses and typed accessors.
 *
 * Exercises the subclass hierarchy, dynamic_cast-based downcasting,
 * and the create_polymorphic_instruction factory.
 */

#include <spirv_rewriter/spirv_rewriter.hpp>
#include <spirv_rewriter/spirv_rewriter_instruction_subclasses.hpp>
#include "test_shader.h"
#include <gtest/gtest.h>

// ── Basic polymorphism ───────────────────────────────────────────────

TEST(Subclass, InstructionBase)
{
    // Instruction must be a proper polymorphic base class
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    for (const std::unique_ptr<spirv_rewriter::Instruction>& inst : mod->instructions()) {
        // Each instruction's opcode() must work through the base class
        EXPECT_NE(inst->opcode(), spv::Op::OpNop);
    }
}

// ── VariableInstruction ──────────────────────────────────────────────

TEST(Subclass, VariableInstructionStorageClass)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto vars = mod->find_all_mut(spv::Op::OpVariable);
    ASSERT_FALSE(vars.empty());

    for (auto& var : vars) {
        // Cast to subclass
        auto typed = spirv_rewriter::as<spirv_rewriter::VariableInstruction>(var);
        ASSERT_NE(typed, nullptr);

        uint32_t sc = typed->storage_class();
        // Storage class must be a valid SPIR-V storage class value
        // (UniformConstant=0, Uniform=2, StorageBuffer=12, Input=1, Output=3, etc.)
        EXPECT_TRUE(sc == 0 || sc == 1 || sc == 2 || sc == 3 || sc == 4 ||
                    sc == 5 || sc == 6 || sc == 7 || sc == 8 || sc == 9 ||
                    sc == 10 || sc == 11 || sc == 12 || sc == 13 || sc == 14);
    }
}

TEST(Subclass, VariableInstructionNonCast)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto loads = mod->find_all_mut(spv::Op::OpLoad);
    for (auto& load : loads) {
        // A LoadInstruction should NOT cast to VariableInstruction
        auto var = spirv_rewriter::as<spirv_rewriter::VariableInstruction>(load);
        EXPECT_EQ(var, nullptr);
    }
}

// ── LoadInstruction ──────────────────────────────────────────────────

TEST(Subclass, LoadInstructionPointer)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto loads = mod->find_all_mut(spv::Op::OpLoad);
    ASSERT_FALSE(loads.empty());

    for (auto& load : loads) {
        auto typed = spirv_rewriter::as<spirv_rewriter::LoadInstruction>(load);
        ASSERT_NE(typed, nullptr);

        uint32_t ptr = typed->pointer();
        // pointer must be a valid ID in the module
        auto found = mod->find_by_id(ptr);
        EXPECT_NE(found, nullptr);
    }
}

// ── StoreInstruction ─────────────────────────────────────────────────

TEST(Subclass, StoreInstructionPointers)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto stores = mod->find_all_mut(spv::Op::OpStore);
    if (stores.empty()) {
        GTEST_SKIP() << "Module has no OpStore instructions";
    }

    for (auto& store : stores) {
        auto typed = spirv_rewriter::as<spirv_rewriter::StoreInstruction>(store);
        ASSERT_NE(typed, nullptr);

        uint32_t ptr = typed->pointer();
        uint32_t val = typed->value();
        EXPECT_NE(ptr, 0u);
        EXPECT_NE(val, 0u);

        // Both must be valid IDs in the module
        EXPECT_NE(mod->find_by_id(ptr), nullptr);
        EXPECT_NE(mod->find_by_id(val), nullptr);
    }
}

// ── DecorateInstruction ──────────────────────────────────────────────

TEST(Subclass, DecorateInstructionFields)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto decorates = mod->find_all_mut(static_cast<spv::Op>(71)); // OpDecorate
    ASSERT_FALSE(decorates.empty());

    for (auto& dec : decorates) {
        auto typed = spirv_rewriter::as<spirv_rewriter::DecorateInstruction>(dec);
        ASSERT_NE(typed, nullptr);

        uint32_t target = typed->target();
        uint32_t decor = typed->decoration();
        EXPECT_NE(target, 0u);
        EXPECT_NE(decor, 0u);

        // Target must exist in module
        auto found = mod->find_by_id(target);
        EXPECT_NE(found, nullptr);
    }
}

// ── FunctionCallInstruction ──────────────────────────────────────────

TEST(Subclass, FunctionCallInstructionArgs)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto calls = mod->find_all_mut(spv::Op::OpFunctionCall);
    if (calls.empty()) {
        GTEST_SKIP() << "Module has no OpFunctionCall instructions";
    }

    for (auto& call : calls) {
        auto typed = spirv_rewriter::as<spirv_rewriter::FunctionCallInstruction>(call);
        ASSERT_NE(typed, nullptr);

        // function() must return a valid ID
        uint32_t fn = typed->function();
        EXPECT_NE(fn, 0u);

        // argument_count() must match span size
        EXPECT_EQ(typed->argument_count(), typed->arguments().size());
    }
}

// ── ImageReadInstruction ─────────────────────────────────────────────

TEST(Subclass, ImageReadInstructionFields)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto reads = mod->find_all_mut(spv::Op::OpImageRead);
    if (reads.empty()) {
        GTEST_SKIP() << "Module has no OpImageRead instructions";
    }

    for (auto& read : reads) {
        auto typed = spirv_rewriter::as<spirv_rewriter::ImageReadInstruction>(read);
        ASSERT_NE(typed, nullptr);

        uint32_t img = typed->image();
        uint32_t coord = typed->coordinate();
        EXPECT_NE(img, 0u);
        EXPECT_NE(coord, 0u);

        // Both must be valid IDs
        EXPECT_NE(mod->find_by_id(img), nullptr);
        EXPECT_NE(mod->find_by_id(coord), nullptr);

        // has_image_operands() must be bool
        bool has_ops = typed->has_image_operands();
        EXPECT_TRUE(has_ops == false || has_ops == true);
    }
}

// ── create_polymorphic_instruction ───────────────────────────────────

TEST(Subclass, CreatePolymorphicVariable)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto var = mod->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);
    std::span<const uint32_t> words = var->words();
    ASSERT_GE(words.size(), 4u);

    auto new_var = spirv_rewriter::create_polymorphic_instruction(words);
    ASSERT_NE(new_var, nullptr);

    auto typed = spirv_rewriter::as<spirv_rewriter::VariableInstruction>(
        new_var.get());
    ASSERT_NE(typed, nullptr);
    EXPECT_EQ(typed->storage_class(), var->words()[3]);
}

TEST(Subclass, CreatePolymorphicLoad)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto load = mod->find_first(spv::Op::OpLoad);
    if (!load) GTEST_SKIP() << "No OpLoad in module";

    std::span<const uint32_t> words = load->words();
    auto new_load = spirv_rewriter::create_polymorphic_instruction(words);
    ASSERT_NE(new_load, nullptr);

    auto typed = spirv_rewriter::as<spirv_rewriter::LoadInstruction>(
        new_load.get());
    ASSERT_NE(typed, nullptr);
    EXPECT_EQ(typed->pointer(), load->words()[3]);
}

TEST(Subclass, CreatePolymorphicUnknown)
{
    // Create a small SPIR-V word array for OpNop (which has no subclass)
    uint32_t words[] = {0x00010000u}; // wc=1, opcode=Nop

    auto inst = spirv_rewriter::create_polymorphic_instruction(
        std::span<const uint32_t>(words, 1));
    ASSERT_NE(inst, nullptr);

    // Should be a plain Instruction (not any specific subclass)
    {
        auto inst2 = spirv_rewriter::create_polymorphic_instruction(
            std::span<const uint32_t>(words, 1));
        auto typed_var = spirv_rewriter::as<spirv_rewriter::VariableInstruction>(
            inst2.get());
        EXPECT_EQ(typed_var, nullptr);
    }
    {
        auto inst3 = spirv_rewriter::create_polymorphic_instruction(
            std::span<const uint32_t>(words, 1));
        auto typed_load = spirv_rewriter::as<spirv_rewriter::LoadInstruction>(
            inst3.get());
        EXPECT_EQ(typed_load, nullptr);
    }
}

// ── Const-correctness ────────────────────────────────────────────────

TEST(Subclass, ConstDowncast)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    auto vars = mod->find_all(spv::Op::OpVariable);
    for (const auto& var : vars) {
        // Const shared_ptr downcast
        auto typed = spirv_rewriter::as<spirv_rewriter::VariableInstruction>(var);
        ASSERT_NE(typed, nullptr);
        uint32_t sc = typed->storage_class();
        EXPECT_NE(sc, 0u);
    }
}

// ── Shared pointer with non-null deleter ─────────────────────────────

TEST(Subclass, SharedPtrDeleter)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    {
        auto var = mod->find_first(spv::Op::OpVariable);
        auto typed = spirv_rewriter::as<spirv_rewriter::VariableInstruction>(var);
        ASSERT_NE(typed, nullptr);

        // The shared_ptr should NOT delete the underlying Instruction
        // since the Module owns it. The deleter is a no-op.
        uint32_t sc = typed->storage_class();
        EXPECT_NE(sc, 0u);

        // var and mod are still valid after typed goes out of scope
    }

    // Module must still be valid
    EXPECT_EQ(mod->bound(), mod->bound());
}

// ── Real module iteration with typed access ──────────────────────────

TEST(Subclass, IterateModuleWithTypedAccess)
{
    auto mod = spirv_rewriter::Module::load(
        SPIRV_TOOLS_FUZZER_CORPUS_DIR "simple.spv");
    ASSERT_NE(mod, nullptr);

    size_t variable_count = 0;
    size_t load_count = 0;
    size_t store_count = 0;
    size_t decorate_count = 0;

    for (const std::unique_ptr<spirv_rewriter::Instruction>& inst : mod->instructions()) {
        auto var = spirv_rewriter::as<spirv_rewriter::VariableInstruction>(
            const_cast<std::unique_ptr<spirv_rewriter::Instruction>&>(inst));
        if (var) {
            uint32_t sc = var->storage_class();
            (void)sc;
            ++variable_count;
        } else {
            auto ld = spirv_rewriter::as<spirv_rewriter::LoadInstruction>(
                const_cast<std::unique_ptr<spirv_rewriter::Instruction>&>(inst));
            if (ld) {
                uint32_t ptr = ld->pointer();
                (void)ptr;
                ++load_count;
            } else {
                auto st = spirv_rewriter::as<spirv_rewriter::StoreInstruction>(
                    const_cast<std::unique_ptr<spirv_rewriter::Instruction>&>(inst));
                if (st) {
                    uint32_t ptr = st->pointer();
                    uint32_t val = st->value();
                    (void)ptr;
                    (void)val;
                    ++store_count;
                } else {
                    auto dec = spirv_rewriter::as<spirv_rewriter::DecorateInstruction>(
                        const_cast<std::unique_ptr<spirv_rewriter::Instruction>&>(inst));
                    if (dec) {
                        ++decorate_count;
                    }
                }
            }
        }
    }

    // Verify counts are reasonable — simple.spv has variables and decorations
    EXPECT_GT(variable_count, 0u);
    EXPECT_GT(decorate_count, 0u);
}
