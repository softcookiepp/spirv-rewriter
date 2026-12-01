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

#include "spirv_rewriter/spirv_rewriter.hpp"

#include <gtest/gtest.h>

#include <memory>
#include <vector>

// Helper: find type by opcode value (uint32_t) since opcode() returns uint32_t
// in the mutable version.
static std::shared_ptr<const spirv_rewriter::Instruction>
find_type_by_opcode_val(const spirv_rewriter::Module& mod, uint32_t opcode_val) noexcept
{
    return mod.find_first(static_cast<spv::Op>(opcode_val));
}

// ── Type remapping: basic replace ──────────────────────────────────

TEST(TypeRemapping, ReplaceTypeScalar)
{
    auto mod = spirv_rewriter::Module::load(
        "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/test/fuzzers/corpora/spv/simple.spv");

    // Find int32 type
    auto int32_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int32_type, nullptr);
    uint32_t int32_id = int32_type->result_id();

    // Create a new int64 type
    std::vector<uint32_t> int64_words = {
        static_cast<uint32_t>(4u) << 16 | static_cast<uint32_t>(spv::Op::OpTypeInt),
        mod->bound(),
        64u,
        1u
    };
    auto int64_inst = spirv_rewriter::Module::create_instruction(std::span(int64_words));
    ASSERT_NE(int64_inst, nullptr);
    uint32_t int64_id = int64_inst->result_id();

    mod->insert(mod->begin(), std::move(int64_inst));

    // Replace all references to int32 with int64
    size_t count = mod->replace_type(int32_id, int64_id);
    EXPECT_GT(count, 0u);

    // The old type instruction should now have bit_width=64
    auto updated_int = mod->find_by_id(int32_id);
    ASSERT_NE(updated_int, nullptr);
    EXPECT_EQ(updated_int->words()[2], 64u);

    // Round-trip
    auto serialized = mod->serialize();
    auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
    ASSERT_NE(reloaded, nullptr);
}

// ── Type remapping: pointer pointee replacement ───────────────────

TEST(TypeRemapping, ReplaceTypePointer)
{
    auto mod = spirv_rewriter::Module::load(
        "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/test/fuzzers/corpora/spv/simple.spv");

    // The array type in simple.spv has opcode 23 (OpTypeArray), id=7
    auto array_type = find_type_by_opcode_val(*mod, 23);
    ASSERT_NE(array_type, nullptr);
    uint32_t array_id = array_type->result_id();

    // Create a float type to replace the array type
    std::vector<uint32_t> float_words = {
        static_cast<uint32_t>(3u) << 16 | static_cast<uint32_t>(spv::Op::OpTypeFloat),
        mod->bound(),
        32u
    };
    auto float_inst = spirv_rewriter::Module::create_instruction(std::span(float_words));
    ASSERT_NE(float_inst, nullptr);
    uint32_t float_id = float_inst->result_id();

    mod->insert(mod->begin(), std::move(float_inst));

    // Replace all references to array with float
    size_t count = mod->replace_type(array_id, float_id);
    EXPECT_GT(count, 0u);

    // Verify: the pointer type should now point to float
    auto ptr_type = mod->find_first(spv::Op::OpTypePointer);
    ASSERT_NE(ptr_type, nullptr);
    EXPECT_EQ(ptr_type->words()[2], float_id);

    // Round-trip
    auto serialized = mod->serialize();
    auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
    ASSERT_NE(reloaded, nullptr);
}

// ── Type remapping: type parameter remapping ──────────────────────

TEST(TypeRemapping, RemapTypeParameters)
{
    auto mod = spirv_rewriter::Module::load(
        "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/test/fuzzers/corpora/spv/simple.spv");

    // Find int32 type
    auto int32_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int32_type, nullptr);
    uint32_t int32_id = int32_type->result_id();

    // Remap: change int32 to int64
    bool ok = mod->remap_type_parameters(int32_id,
        [](const std::vector<uint32_t>& params) -> std::vector<uint32_t> {
            return {64u, params[1]};
        });
    EXPECT_TRUE(ok);

    auto updated = mod->find_by_id(int32_id);
    ASSERT_NE(updated, nullptr);
    EXPECT_EQ(updated->words()[2], 64u);

    // Round-trip
    auto serialized = mod->serialize();
    auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
    ASSERT_NE(reloaded, nullptr);
}

// ── Type remapping: find_type_dependents ──────────────────────────

TEST(TypeRemapping, FindTypeDependents)
{
    auto mod = spirv_rewriter::Module::load(
        "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/test/fuzzers/corpora/spv/simple.spv");

    // Find array type (opcode 23)
    auto array_type = find_type_by_opcode_val(*mod, 23);
    ASSERT_NE(array_type, nullptr);
    uint32_t array_id = array_type->result_id();

    auto dependents = mod->find_type_dependents(array_id);
    EXPECT_GT(dependents.size(), 0u);

    // int32 type also has dependents (used in OpTypeStruct member)
    auto int32_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int32_type, nullptr);
    auto int_dependents = mod->find_type_dependents(int32_type->result_id());
    // int32 may or may not have type dependents depending on the module
    // (it has struct member references, but those aren't "type" parameters)
    EXPECT_LE(int_dependents.size(), 1u);
}

// ── Type remapping: round-trip consistency ────────────────────────

TEST(TypeRemapping, RoundTripConsistency)
{
    const auto files = {
        "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/test/fuzzers/corpora/spv/graphicsfuzz_000.spv",
        "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/test/fuzzers/corpora/spv/graphicsfuzz_027.spv",
        "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/test/fuzzers/corpora/spv/simple.spv",
    };

    for (const auto& file : files) {
        auto mod = spirv_rewriter::Module::load(file);

        // Find int32 type
        auto int_type = mod->find_first(spv::Op::OpTypeInt);
        if (!int_type) continue;

        // Remap to int64
        uint32_t type_id = int_type->result_id();
        bool ok = mod->remap_type_parameters(type_id,
            [](const std::vector<uint32_t>& params) -> std::vector<uint32_t> {
                return {64u, params[1]};
            });

        if (!ok) continue;

        auto serialized = mod->serialize();
        auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
        ASSERT_NE(reloaded, nullptr) << "Reload failed for " << file;

        auto re_serialized = reloaded->serialize();
        EXPECT_EQ(serialized, re_serialized) << "Round-trip failed for " << file;
    }
}

// ── Type remapping: no-op when old == new ─────────────────────────

TEST(TypeRemapping, ReplaceSameId)
{
    auto mod = spirv_rewriter::Module::load(
        "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/test/fuzzers/corpora/spv/simple.spv");

    auto int_type = mod->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);

    size_t count = mod->replace_type(int_type->result_id(), int_type->result_id());
    EXPECT_EQ(count, 0u);
}
