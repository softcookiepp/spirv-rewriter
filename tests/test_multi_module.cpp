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
 * @file test_multi_module.cpp
 * @brief Load and exercise the core API against all SPIR-V modules in the
 *        SPIRV-Tools fuzzing corpus (88 files).
 *
 * Each test opens every .spv file in the corpus directory, loads it via
 * spirv_rewriter::Module::load(), and runs the same generic assertions.
 * This exercises the parser, ID map, serialization, and instruction finders
 * across many different module shapes (compute, graphics, fragment shaders).
 */

#include <spirv_rewriter/spirv_rewriter.hpp>

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <gtest/gtest.h>

namespace {

std::vector<std::string> corpus_files()
{
    const std::string base = SPIRV_TOOLS_FUZZER_CORPUS_DIR;
    std::vector<std::string> files;
    for (const auto& entry : std::filesystem::directory_iterator(base)) {
        if (entry.path().extension() == ".spv") {
            files.push_back(entry.path().string());
        }
    }
    return files;
}

std::vector<uint8_t> read_file(const std::string& path)
{
    const auto size = std::filesystem::file_size(path);
    std::vector<uint8_t> data(static_cast<size_t>(size));
    std::ifstream f(path, std::ios::binary);
    f.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(size));
    return data;
}

} // namespace

// ─── Load & metadata ─────────────────────────────────────────────────

TEST(MultiModule, LoadAll)
{
    const auto files = corpus_files();
    EXPECT_GT(files.size(), size_t(0));

    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << "Failed to load " << file;
    }
}

TEST(MultiModule, VersionAndBound)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        EXPECT_GT(mod->version(), 0u);
        EXPECT_GT(mod->bound(), 0u);
    }
}

// ─── Serialize round-trip ─────────────────────────────────────────────

TEST(MultiModule, SerializeRoundTrip)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        const auto serialized = mod->serialize();
        ASSERT_GT(serialized.size(), size_t(0));

        const uint32_t* magic =
            reinterpret_cast<const uint32_t*>(serialized.data());
        EXPECT_EQ(*magic, spirv_rewriter::Module::MagicNumber) << file;
    }
}

// ─── Instruction finders ──────────────────────────────────────────────

TEST(MultiModule, FindAllCapability)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        auto caps = mod->find_all(spv::Op::OpCapability);
        EXPECT_GT(caps.size(), 0u) << file;
    }
}

TEST(MultiModule, FindAllMemoryModel)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        auto mms = mod->find_all(spv::Op::OpMemoryModel);
        EXPECT_GT(mms.size(), 0u) << file;
    }
}

TEST(MultiModule, FindByOpcode)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        // Every module must have at least OpCapability or OpMemoryModel
        bool found = false;
        for (spv::Op op : {spv::Op::OpCapability,
                           spv::Op::OpMemoryModel,
                           spv::Op::OpExtInstImport}) {
            if (!mod->find_first(op).get()) continue;
            found = true;
            break;
        }
        EXPECT_TRUE(found) << file;
    }
}

TEST(MultiModule, FindById)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        // ID 0 means "no result ID" — the first instruction without a result ID
        // will match, so check that no instruction actually has result_id == 0.
        bool any_zero_id = false;
        for (const auto& inst : mod->instructions()) {
            if (inst->result_id() == 0) {
                any_zero_id = true;
                break;
            }
        }
        if (any_zero_id) {
            EXPECT_NE(mod->find_by_id(0), nullptr) << file;
        } else {
            EXPECT_EQ(mod->find_by_id(0), nullptr) << file;
        }
        // Very high IDs should not exist
        EXPECT_EQ(mod->find_by_id(mod->bound() + 1), nullptr) << file;
    }
}

TEST(MultiModule, FindByOpcodeNonExistent)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        // OpNop should not appear in normal modules
        auto nops = mod->find_all(spv::Op::OpNop);
        EXPECT_TRUE(nops.empty()) << file;
    }
}

// ─── find_if predicate ───────────────────────────────────────────────

TEST(MultiModule, FindIfPredicate)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        // Find first instruction with a result_id > 0
        auto found = mod->find_if([](const spirv_rewriter::Instruction& i) {
            return i.result_id() > 0;
        });
        EXPECT_NE(found, nullptr) << file;
    }
}

// ─── find_all_if predicate ───────────────────────────────────────────

TEST(MultiModule, FindAllIfPredicate)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        // Find all instructions with a result_id
        auto with_id = mod->find_all_if([](const spirv_rewriter::Instruction& i) {
            return i.result_id() != 0;
        });
        EXPECT_GT(with_id.size(), size_t(0)) << file;
    }
}

// ─── Entry points ────────────────────────────────────────────────────

TEST(MultiModule, EntryPointNames)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        auto eps = spirv_rewriter::entry_points(*mod);
        for (const auto& ep : eps) {
            EXPECT_FALSE(ep.name.empty()) << "Empty name in " << file;
        }
    }
}

TEST(MultiModule, FindEntryPointById)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        auto eps = spirv_rewriter::entry_points(*mod);
        for (const auto& ep : eps) {
            auto found = spirv_rewriter::find_entry_point(*mod, ep.function_id);
            ASSERT_TRUE(found.has_value()) << "find_entry_point failed for " << file;
            EXPECT_EQ(found->name, ep.name) << file;
            EXPECT_EQ(found->function_id, ep.function_id) << file;
        }
    }
}

TEST(MultiModule, FindEntryPointByName)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        auto eps = spirv_rewriter::entry_points(*mod);
        for (const auto& ep : eps) {
            auto found = spirv_rewriter::find_entry_point_by_name(*mod, ep.name);
            ASSERT_TRUE(found.has_value()) << "find_entry_point_by_name failed for " << file;
            EXPECT_EQ(found->function_id, ep.function_id) << file;
        }
    }
}

// ─── Rename entry point ──────────────────────────────────────────────

TEST(MultiModule, RenameEntryPoint)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        auto eps = spirv_rewriter::entry_points(*mod);
        if (eps.empty()) continue;

        std::string old_name = eps[0].name;
        // Use a short replacement that fits within the first instruction's
        // available space (usually 32 bytes for the name field)
        std::string new_name = "x";

        bool renamed = spirv_rewriter::rename_entry_point(*mod, old_name, new_name);
        EXPECT_TRUE(renamed) << "rename_entry_point failed for " << file;

        auto eps_after = spirv_rewriter::entry_points(*mod);
        bool found_new = false;
        for (const auto& ep : eps_after) {
            if (ep.name == new_name) { found_new = true; break; }
        }
        EXPECT_TRUE(found_new) << "renamed name not found in " << file;
    }
}

// ─── Remove entry point ──────────────────────────────────────────────

TEST(MultiModule, RemoveEntryPoint)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        auto eps = spirv_rewriter::entry_points(*mod);
        if (eps.empty()) continue;

        size_t before = eps.size();
        bool removed = spirv_rewriter::remove_entry_point_by_name(
            *mod, eps[0].name);
        EXPECT_TRUE(removed) << "remove_entry_point_by_name failed for " << file;

        auto eps_after = spirv_rewriter::entry_points(*mod);
        EXPECT_EQ(eps_after.size(), before - 1) << file;
    }
}

// ─── Validation ──────────────────────────────────────────────────────

TEST(MultiModule, ValidateRoundTrip)
{
    const auto files = corpus_files();
    for (const auto& file : files) {
        auto data = read_file(file);
        auto mod = spirv_rewriter::Module::load(std::span(data));
        ASSERT_NE(mod, nullptr) << file;

        // Serialize and re-load
        const auto serialized = mod->serialize_bytes();
        auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
        ASSERT_NE(reloaded, nullptr) << "Reload failed for " << file;

        // Both should produce the same serialized output
        const auto re_serialized = reloaded->serialize_bytes();
        EXPECT_EQ(serialized, re_serialized) << file;
    }
}
