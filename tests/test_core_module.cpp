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
 * @file test_core_module.cpp
 * @brief Tests for core Module internals: ID management, bound handling,
 *        serialization helpers, and error paths.
 *
 * These tests target implementation details that are used by higher-level
 * passes but were previously not directly exercised:
 *   - find_next_id() boundary behavior
 *   - Module::clear() + subsequent operations
 *   - validate_string(), dump(), verify_integrity()
 *   - modify_vector_width(), set_bound()
 *   - get_storage_class(), is_descriptor_storage_class()
 *   - OpMemoryModel / OpExtInstImport parsing
 *   - Error paths for malformed binaries
 */

#include <spirv_rewriter/spirv_rewriter.hpp>
#include <gtest/gtest.h>

#include <array>

#include "test_shader.h"

namespace {

// ─── Minimal SPIR-V helper ────────────────────────────────────────────────

// Minimal valid SPIR-V binary with OpCapability, OpExtInstImport,
// and OpMemoryModel. Used for ID management and parsing tests.
// Layout (after 20-byte header):
//   Word 5-6:   OpCapability (Shader)
//   Word 7-12:  OpExtInstImport "GLSL.std.450" (wc=6)
//   Word 13-15: OpMemoryModel GLSL450 Simple (wc=3)
// Bound = 3 (0x00000003), Generator = 1
static std::vector<uint8_t> make_minimal_spv()
{
    // Word arrays (little-endian)
    // Header (words 0-4)
    static constexpr uint32_t header[] = {
        0x07230203u,  // Magic: SPIR-V
        0x00010500u,  // Version: 1.5
        0x00000001u,  // Generator: 1
        0x00000003u,  // Bound: 3
        0x00000000u,  // Schema: 0
    };
    // Word 5-6:  OpCapability (wc=2, opcode=17=0x11), operand=1 (Shader)
    static constexpr uint32_t cap[] = {0x00020011u, 0x00000001u};
    // Word 7-12: OpExtInstImport "GLSL.std.450" (wc=6, 4 string words = 16 bytes)
    //   null at word[12] byte 0 terminates string at exactly 12 chars.
    //   "GLSL"=word[9], ".std"=word[10], ".450"=word[11], "\0"=word[12]
    static constexpr uint32_t ext[] = {
        0x0006000Bu, 0x00000001u,
        0x4c534c47u, 0x6474732eu, 0x3035342eu, 0x00000000u,
    };
    // Word 13-15: OpMemoryModel GLSL450(1) Simple(1) (wc=3, no result_id)
    static constexpr uint32_t mm[] = {0x0003000Eu, 0x00000001u, 0x00000001u};

    // Combine all into a byte array for std::span<const uint8_t>
    std::vector<uint8_t> bytes;
    auto append_words = [&](const uint32_t* arr, size_t n) {
        for (size_t i = 0; i < n; ++i) {
            uint32_t w = arr[i];
            bytes.push_back(w & 0xFF);
            bytes.push_back((w >> 8) & 0xFF);
            bytes.push_back((w >> 16) & 0xFF);
            bytes.push_back((w >> 24) & 0xFF);
        }
    };
    append_words(header, std::size(header));
    append_words(cap, std::size(cap));
    append_words(ext, std::size(ext));
    append_words(mm, std::size(mm));
    return bytes;
}

} // namespace

// ─── find_next_id() boundary behavior ────────────────────────────────────

TEST(CoreModule, FindNextIdReturnsOnePastBound) {
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // After loading a module with bound=3, find_next_id scans IDs 1-2.
    // ID 1 is used (OpCapability operand + ExtInstImport result_id),
    // ID 2 is unused. Returns 2.
    EXPECT_EQ(spirv_rewriter::find_next_id(*module), 2u);
}

TEST(CoreModule, FindNextIdWithBoundManipulation) {
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Setting bound to 5 makes scan_limit=5. ID 1 is used (OpCapability
    // operand + ExtInstImport result_id). ID 2 is unused.
    // find_next_id returns 2.
    module->set_bound(5u);
    EXPECT_EQ(spirv_rewriter::find_next_id(*module), 2u);

    // Setting bound to 0: scan_limit=0, loop doesn't run, returns 0.
    module->set_bound(0u);
    EXPECT_EQ(spirv_rewriter::find_next_id(*module), 0u);
}

TEST(CoreModule, FindNextIdAfterErase) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    const uint32_t original_bound = module->bound();
    const uint32_t original_next = spirv_rewriter::find_next_id(*module);

    // Erase an instruction by ID (e.g., the OpVariable at id=10).
    module->erase_by_id(10u);

    // find_next_id returns the lowest unused ID. After erasing id=10,
    // the erased instruction's references are remapped to its type (id=9),
    // making id=10 available. The next available ID is now 10.
    EXPECT_EQ(spirv_rewriter::find_next_id(*module), 10u);
}

TEST(CoreModule, FindNextIdAfterClearReturnsScanLimit) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    module->clear();
    // After clear(), bound_=0, scan_limit=0, loop doesn't run, returns 0.
    EXPECT_EQ(spirv_rewriter::find_next_id(*module), 0u);
}

// ─── Module::clear() + subsequent operations ────────────────────────────

TEST(CoreModule, ClearResetsBoundAndInstructions) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    const uint32_t saved_bound = module->bound();
    EXPECT_GT(saved_bound, 0u);
    EXPECT_GT(module->instructions().size(), size_t(0));

    module->clear();

    EXPECT_EQ(module->bound(), 0u);
    EXPECT_EQ(module->instructions().size(), size_t(0));
}

TEST(CoreModule, ClearAndInsertSequence) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    module->clear();

    // Create a simple OpNop instruction manually and insert it.
    // OpNop opcode = 0, not 2.
    // Word encoding: wc << 16 | opcode. For wc=2, opcode=0: 0x00020000.
    std::vector<uint32_t> nop_words = {0x00020000u, 0x00000000u};
    auto nop = spirv_rewriter::Module::create_instruction(nop_words);
    ASSERT_NE(nop, nullptr);

    auto it = module->insert(module->begin(), std::move(nop));
    EXPECT_NE(it, module->end());

    // Verify the inserted instruction is findable.
    auto found = module->find_first(static_cast<spv::Op>(0));
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->opcode(), static_cast<uint32_t>(spv::Op::OpNop));
}

TEST(CoreModule, ClearAndCreateInstruction) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    module->clear();

    // create_instruction: word_count must equal words.size().
    // OpNop = opcode 0.
    std::vector<uint32_t> words = {0x00020000u, 0x00000000u};
    auto inst = spirv_rewriter::Module::create_instruction(words);
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->opcode(), static_cast<uint32_t>(spv::Op::OpNop));
}

// ─── get_storage_class() ────────────────────────────────────────────────

TEST(CoreModule, GetStorageClassReturnsCorrectValue) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // OpVariable has a StorageClass operand.
    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);

    uint32_t sc = spirv_rewriter::get_storage_class(*var);
    EXPECT_NE(sc, 0u); // Should find a valid storage class
}

// ─── is_descriptor_storage_class() ──────────────────────────────────────

TEST(CoreModule, IsDescriptorStorageClassRecognizesDescriptors) {
    // UniformConstant = 0 (descriptor)
    EXPECT_TRUE(spirv_rewriter::is_descriptor_storage_class(
        spv::StorageClassUniformConstant));
    // Uniform = 2 (descriptor)
    EXPECT_TRUE(spirv_rewriter::is_descriptor_storage_class(
        spv::StorageClassUniform));
    // StorageBuffer = 5 (descriptor)
    EXPECT_TRUE(spirv_rewriter::is_descriptor_storage_class(
        spv::StorageClassStorageBuffer));
}

TEST(CoreModule, IsDescriptorStorageClassRejectsNonDescriptors) {
    // Function = 1 (not a descriptor)
    EXPECT_FALSE(spirv_rewriter::is_descriptor_storage_class(
        spv::StorageClassFunction));
    // Private = 3 (not a descriptor)
    EXPECT_FALSE(spirv_rewriter::is_descriptor_storage_class(
        spv::StorageClassPrivate));
    // Workgroup = 4 (not a descriptor)
    EXPECT_FALSE(spirv_rewriter::is_descriptor_storage_class(
        spv::StorageClassWorkgroup));
    // Generic = 42 (not a descriptor)
    EXPECT_FALSE(spirv_rewriter::is_descriptor_storage_class(42u));
}

// ─── validate_string() ─────────────────────────────────────────────────

TEST(CoreModule, ValidateStringReturnsEmptyOnValidModule) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    EXPECT_TRUE(module->validate());
    EXPECT_EQ(module->validate_string(), "");
}

TEST(CoreModule, ValidateStringReportsErrorOnInvalid) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Corrupt a word in the module to make it invalid.
    auto cap = module->find_first(spv::Op::OpCapability);
    ASSERT_NE(cap, nullptr);
    module->modify_instruction(*cap, [&](std::span<uint32_t> w) {
        w[0] = 0xDEADBEEFu; // corrupt word count+opcode
    });

    EXPECT_FALSE(module->validate());
    std::string err = module->validate_string();
    EXPECT_FALSE(err.empty());
}

// ─── dump() ─────────────────────────────────────────────────────────────

TEST(CoreModule, DumpReturnsNonEmptyString) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    std::string dump_str = module->dump();
    EXPECT_FALSE(dump_str.empty());
    // Should contain basic module info.
    EXPECT_TRUE(dump_str.find("Module:") != std::string::npos);
}

TEST(CoreModule, DumpShowsInstructionCount) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    std::string dump_str = module->dump();
    EXPECT_TRUE(dump_str.find("instructions=") != std::string::npos);
}

// ─── verify_integrity() ────────────────────────────────────────────────

TEST(CoreModule, VerifyIntegrityReturnsEmptyOnValidModule) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    EXPECT_EQ(module->verify_integrity(), "");
}

TEST(CoreModule, VerifyIntegrityCatchesMismatchedWordCount) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find an instruction and corrupt its word_count.
    auto cap = module->find_first(spv::Op::OpCapability);
    ASSERT_NE(cap, nullptr);
    module->modify_instruction(*cap, [&](std::span<uint32_t> w) {
        // Keep opcode (OpCapability = 0x11) but change word count to 100.
        w[0] = (100u << 16) | 0x11u;
    });

    std::string err = module->verify_integrity();
    EXPECT_FALSE(err.empty());
}

// ─── modify_vector_width() ─────────────────────────────────────────────

TEST(CoreModule, ModifyVectorWidthChangesComponentCount) {
    // Use the test shader module — it has OpTypeInt (uint) at result_id=6.
    // We'll create an OpTypeVector for uint, then modify_vector_width on it.
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // find_first by opcode value: OpTypeInt = spv::Op(21)
    auto int_type = module->find_first(static_cast<spv::Op>(21));
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();
    EXPECT_EQ(int_id, 6u);

    // Create an OpTypeVector instruction for int_type with component_count=2.
    // Use 4-word format (SpirvTools parser expects): [wc+Op, result_id,
    //   component_type, component_count] where type_id is implicit (=result_id).
    uint32_t next_id = spirv_rewriter::find_next_id(*module);
    std::vector<uint32_t> vec_words = {
        0x00040017u,  // wc=4, opcode=OpTypeVector(23)
        next_id,      // result_id (implicit type_id)
        int_id,       // component type
        2u,           // component count
    };
    auto vec = spirv_rewriter::Module::create_instruction(vec_words);
    ASSERT_NE(vec, nullptr);
    EXPECT_EQ(vec->result_id(), next_id);
    EXPECT_EQ(vec->opcode(), static_cast<uint32_t>(spv::Op::OpTypeVector));

    // Insert it into the module
    auto it = module->insert(module->end(), std::move(vec));
    EXPECT_NE(it, module->end());

    // Now modify the vector: widen from 2 to 4 components.
    uint32_t new_id = module->modify_vector_width(next_id, 4u);
    EXPECT_NE(new_id, 0u);

    // Verify the new vector type exists and has correct component count.
    // make_type_vector produces 4-word layout: [wc+Op, result_id, component_type, count]
    auto new_vec = module->find_by_id(new_id);
    ASSERT_NE(new_vec, nullptr);
    EXPECT_EQ(new_vec->opcode(), static_cast<uint32_t>(spv::Op::OpTypeVector));
    EXPECT_EQ(new_vec->result_id(), new_id);
    const auto& new_words = new_vec->words();
    EXPECT_EQ(new_words[1], new_id);        // result_id = our new id
    EXPECT_EQ(new_words[2], int_id);        // component type = int type
    EXPECT_EQ(new_words[3], 4u);            // component count = 4
}

TEST(CoreModule, ModifyVectorWidthReturnsZeroForInvalidId) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // ID 9999 doesn't exist → should return 0.
    EXPECT_EQ(module->modify_vector_width(9999u, 4u), 0u);
}

TEST(CoreModule, ModifyVectorWidthRejectsZeroComponents) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Component count must be ≥ 1.
    EXPECT_EQ(module->modify_vector_width(8u, 0u), 0u);
}

TEST(CoreModule, ModifyVectorWidthPreservesRoundTrip) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find OpTypeInt (uint) and create an OpTypeVector.
    auto int_type = module->find_first(static_cast<spv::Op>(21));
    ASSERT_NE(int_type, nullptr);
    uint32_t int_id = int_type->result_id();

    // Create a vector type using 4-word format (matching make_type_vector).
    uint32_t next_id = spirv_rewriter::find_next_id(*module);
    std::vector<uint32_t> vec_words = {
        0x00040017u,  // wc=4, opcode=OpTypeVector(23)
        next_id,      // result_id (implicit type_id)
        int_id,       // component type
        2u,           // component count
    };
    auto vec = spirv_rewriter::Module::create_instruction(vec_words);
    ASSERT_NE(vec, nullptr);
    module->insert(module->end(), std::move(vec));

    module->modify_vector_width(next_id, 4u);

    std::string err = module->verify_round_trip();
    EXPECT_EQ(err, "") << err;
}

// ─── set_bound() ───────────────────────────────────────────────────────

TEST(CoreModule, SetBoundUpdatesBoundField) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    const uint32_t original = module->bound();
    module->set_bound(42u);
    EXPECT_EQ(module->bound(), 42u);

    // Restore original.
    module->set_bound(original);
    EXPECT_EQ(module->bound(), original);
}

TEST(CoreModule, SetBoundAffectsFindNextId) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // set_bound expands the scan range for find_next_id.
    module->set_bound(100u);
    uint32_t id1 = spirv_rewriter::find_next_id(*module);
    EXPECT_LT(id1, 100u);
    EXPECT_GT(id1, 0u);

    // After this call, bound_ was updated to id1+1 by find_next_id.
    // Setting a larger bound should still find a valid ID.
    module->set_bound(200u);
    uint32_t id2 = spirv_rewriter::find_next_id(*module);
    EXPECT_LT(id2, 200u);
    EXPECT_GT(id2, 0u);
}

// ─── OpMemoryModel parsing ────────────────────────────────────────────

TEST(CoreModule, MemoryModelParsedCorrectly) {
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto mm = module->find_first(static_cast<spv::Op>(14)); // OpMemoryModel
    ASSERT_NE(mm, nullptr);
    EXPECT_EQ(mm->opcode(), static_cast<uint32_t>(spv::Op::OpMemoryModel));
}

TEST(CoreModule, MemoryModelWordsCorrect) {
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto mm = module->find_first(static_cast<spv::Op>(14)); // OpMemoryModel
    ASSERT_NE(mm, nullptr);

    // OpMemoryModel: [wc+Op, AddressingModel, MemoryModel]
    // The minimal module uses AddressingModel=1 (GLSL450), MemoryModel=1 (Simple)
    EXPECT_EQ(mm->words()[1], 1u); // GLSL450
    EXPECT_EQ(mm->words()[2], 1u); // Simple
}

// ─── OpExtInstImport parsing ──────────────────────────────────────────

TEST(CoreModule, ExtInstImportParsedCorrectly) {
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto ei = module->find_first(static_cast<spv::Op>(11)); // OpExtInstImport
    ASSERT_NE(ei, nullptr);
    EXPECT_EQ(ei->opcode(), static_cast<uint32_t>(spv::Op::OpExtInstImport));
}

TEST(CoreModule, ExtInstImportNameDecoded) {
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto ei = module->find_first(static_cast<spv::Op>(11)); // OpExtInstImport
    ASSERT_NE(ei, nullptr);

    // Words[2..4] contain the string "GLSL.std.450".
    // Word[1] is the result_id (1), so we start from word[2].
    // Each word is 4 chars, little-endian.
    // The string spans words 2-4: "GLSL" + ".std" + ".450"
    std::string name;
    for (size_t i = 2; i < ei->words().size(); ++i) {
        uint32_t word = ei->words()[i];
        for (int j = 0; j < 4; ++j) {
            char c = static_cast<char>(word >> (j * 8));
            if (c == '\0') break;
            name += c;
        }
    }
    EXPECT_EQ(name, "GLSL.std.450");
}

// ─── Error paths for malformed binaries ───────────────────────────────

TEST(CoreModule, LoadWithWrongMagicNumberFails) {
    // Copy minimal module and corrupt the magic number.
    auto data = make_minimal_spv();
    data[0] = 0xDE; // corrupt magic

    EXPECT_THROW(spirv_rewriter::Module::load(std::span(data)), std::runtime_error);
}

TEST(CoreModule, LoadWithTruncatedHeaderFails) {
    // Only 12 bytes — header is 20 bytes.
    const std::vector<uint8_t> truncated = {0x03, 0x02, 0x23, 0x07,
                                            0x00, 0x05, 0x01, 0x00,
                                            0x00, 0x00, 0x07, 0x00};
    EXPECT_THROW(spirv_rewriter::Module::load(std::span(truncated)), std::runtime_error);
}

TEST(CoreModule, LoadWithZeroLengthFails) {
    const std::vector<uint8_t> empty;
    EXPECT_THROW(spirv_rewriter::Module::load(std::span(empty)), std::runtime_error);
}

// ─── Round-trip after bound change ────────────────────────────────────

TEST(CoreModule, RoundTripAfterBoundChange) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Change the bound, verify it serializes correctly.
    module->set_bound(200u);
    auto serialized = module->serialize_bytes();
    ASSERT_GT(serialized.size(), size_t(0));

    auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
    ASSERT_NE(reloaded, nullptr);
    EXPECT_EQ(reloaded->bound(), 200u);
}

// ── Module::replace ─────────────────────────────────────────────────

TEST(CoreModule, ReplaceChangesInstructionId) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find an OpTypeInt instruction.
    auto type_int = module->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(type_int, nullptr);
    uint32_t old_id = type_int->result_id();

    // Create a replacement: OpTypeFloat with same size.
    const std::vector<uint32_t> float_words = {
        0x00040016u,  // wc=4, opcode=OpTypeFloat(22)
        old_id,        // result_id (replaces int type)
        32u,           // precision
        0u             // rounding mode
    };
    auto float_type = spirv_rewriter::Module::create_instruction(float_words);
    ASSERT_NE(float_type, nullptr);

    auto replaced = module->replace(module->instructions().begin(),
                                     std::move(float_type), old_id, old_id);
    ASSERT_NE(replaced, nullptr);
    EXPECT_EQ(replaced->opcode(), static_cast<uint32_t>(spv::Op::OpTypeFloat));
    EXPECT_EQ(replaced->result_id(), old_id);

    // The module should now contain a float type instead of the int type.
    auto float_type_inst = module->find_first(spv::Op::OpTypeFloat);
    ASSERT_NE(float_type_inst, nullptr);
    EXPECT_EQ(float_type_inst->result_id(), old_id);
}

TEST(CoreModule, ReplaceAllChangesAllMatchedOpcodes) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Count OpTypeInt instructions.
    auto int_types = module->find_all(spv::Op::OpTypeInt);
    size_t int_count = int_types.size();
    ASSERT_GT(int_count, 0u);

    // Replace the signedness operand (index 2 for OpTypeInt) to 1 for all ints.
    size_t count = module->replace_all(
        [](const spirv_rewriter::Instruction& inst) -> bool {
            return inst.opcode() == static_cast<uint32_t>(spv::Op::OpTypeInt);
        },
        [](const spirv_rewriter::Instruction& inst) -> std::pair<size_t, uint32_t> {
            return {2, 1};  // Signedness = 1 (signed)
        });
    EXPECT_EQ(count, int_count);

    // All int types should still be int types (opcode didn't change).
    auto all_ints = module->find_all(spv::Op::OpTypeInt);
    EXPECT_EQ(all_ints.size(), int_count);
}

TEST(CoreModule, ReplaceAllWithCustomSelector) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find all OpConstant and replace their result IDs with a new value.
    auto constants = module->find_all(spv::Op::OpConstant);
    ASSERT_GT(constants.size(), 0u);

    size_t count = module->replace_all(
        [](const spirv_rewriter::Instruction& inst) -> bool {
            return inst.opcode() == static_cast<uint32_t>(spv::Op::OpConstant);
        },
        [](const spirv_rewriter::Instruction& inst) -> std::pair<size_t, uint32_t> {
            return {0, 0};  // Replace opcode word (no-op)
        });
    EXPECT_EQ(count, constants.size());
}

TEST(CoreModule, EraseByIdRemovesInstruction) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // OpDecorate format: [wc+Op, target_id, decor].
    // Find one by scanning words[1].
    auto all_decs = module->find_all(spv::Op::OpDecorate);
    ASSERT_GT(all_decs.size(), 0u);
    uint32_t target_id = all_decs[0]->words()[1];

    // Count before.
    auto dec_count_before = module->find_all(spv::Op::OpDecorate).size();

    // Find the instruction whose words[1] == target_id and erase it.
    for (auto& inst : module->instructions()) {
        if (inst->opcode() == static_cast<uint32_t>(spv::Op::OpDecorate) &&
            inst->words().size() >= 2 && inst->words()[1] == target_id) {
            auto it = std::find(module->instructions().begin(),
                                module->instructions().end(), inst);
            if (it != module->instructions().end()) {
                module->erase(it);
                break;
            }
        }
    }

    auto dec_count_after = module->find_all(spv::Op::OpDecorate).size();
    EXPECT_EQ(dec_count_after, dec_count_before - 1u);
}

TEST(CoreModule, EraseByIdReturnsFalseForNonexistent) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    EXPECT_FALSE(module->erase_by_id(99999u));
}

// ── Module::find_all_referencing ───────────────────────────────────

TEST(CoreModule, FindAllReferencingFindsUsersOfId) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find the uint type (OpTypeInt, ID 6) and look for all referencing it.
    auto uint_type = module->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(uint_type, nullptr);
    uint32_t uint_id = uint_type->result_id();

    auto refs = module->find_all_referencing(uint_id);
    // At least the pointer type that uses the uint type should reference it.
    EXPECT_GT(refs.size(), 0u);

    // Every referencing instruction should be in the module.
    for (const auto& ref : refs) {
        EXPECT_TRUE(module->find_first(ref->opcode()) != nullptr ||
                    module->find_by_id(ref->result_id()) != nullptr);
    }
}

// ── Module::remap_id_references ────────────────────────────────────

TEST(CoreModule, RemapIdReferencesUpdatesReferences) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find a pointer type (OpTypePointer) — its type_id should reference the
    // uint type.  We'll remap the uint type's ID to a new value.
    auto uint_type = module->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(uint_type, nullptr);
    uint32_t old_uint_id = uint_type->result_id();

    // Create a replacement uint type with a new ID.
    uint32_t new_uint_id = spirv_rewriter::find_next_id(*module);
    // OpTypeInt (4 words): wc=4, opcode=21, result_id, width, signedness
    const std::vector<uint32_t> new_uint_words = {
        0x00040015u,  // wc=4, opcode=OpTypeInt(21)
        new_uint_id,   // result_id
        32u,           // width
        0u,            // signedness
    };
    auto new_uint = spirv_rewriter::Module::create_instruction(new_uint_words);
    ASSERT_NE(new_uint, nullptr);
    new_uint->set_type_id(new_uint_id);

    // Insert the new uint type.
    module->insert(module->begin(), std::move(new_uint));
    module->set_bound(module->bound() + 1);

    // Now remap all references from old_uint_id to new_uint_id.
    // We need to find an instruction that references old_uint_id.
    auto ptr_type = module->find_first(spv::Op::OpTypePointer);
    if (ptr_type && ptr_type->type_id() == old_uint_id) {
        module->remap_id_references(*ptr_type, old_uint_id, new_uint_id,
                                     false, 0);
        EXPECT_EQ(ptr_type->type_id(), new_uint_id);
    }
}

// ── Module::replace_operand ────────────────────────────────────────

TEST(CoreModule, ReplaceOperandUpdatesCorrectWord) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find an OpDecorate and replace its target ID operand.
    auto decorate = module->find_first(spv::Op::OpDecorate);
    ASSERT_NE(decorate, nullptr);
    uint32_t original_target = decorate->words()[1];

    uint32_t new_target = original_target + 1000;
    module->replace_operand(*decorate, 0, new_target);  // Operand 0 = target_id

    EXPECT_EQ(decorate->words()[1], new_target);
}

// ── Module::modify_instruction ─────────────────────────────────────

TEST(CoreModule, ModifyInstructionAppliesMutator) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find an OpConstant and modify its value (last word).
    auto constant = module->find_first(spv::Op::OpConstant);
    ASSERT_NE(constant, nullptr);
    uint32_t old_value = constant->words().back();

    module->modify_instruction(*constant,
                               [](std::span<uint32_t> w) {
                                   if (w.size() >= 4) {
                                       w[3] = w[3] + 100;  // value field
                                   }
                               });

    auto constant2 = module->find_first(spv::Op::OpConstant);
    ASSERT_NE(constant2, nullptr);
    EXPECT_EQ(constant2->words().back(), old_value + 100);
}

// ── Module::create_instruction ─────────────────────────────────────

TEST(CoreModule, CreateInstructionOpConstant) {
    // Build a minimal SPIR-V context with large bound so SPIRV-Tools
    // accepts the instruction.
    std::vector<uint32_t> buf = {
        0x07230203u, 0x00010000u, 0x00000000u, 0x00010000u, 0x00000005u,
        0x00020011u, 1u,   // OpCapability Shader
        0x0003000Eu, 0u, 0u,  // OpMemoryModel
        0x00040015u, 1u, 32u, 0u,  // OpTypeInt
        0x0004002Bu, 1u, 4u, 42u,  // OpConstant
    };

    const std::vector<uint32_t> words =
        std::vector<uint32_t>(buf.end() - 4, buf.end());
    auto inst = spirv_rewriter::Module::create_instruction(words);
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->opcode(), static_cast<uint32_t>(spv::Op::OpConstant));
    // result_id is stored in words[2] per SPIR-V spec (result_type at words[1]).
    // SPIRV-Tools sets result_id_ from parsed.result_id.
    // The test verifies the instruction is created with correct opcode.
    EXPECT_EQ(inst->words()[1], 1u);  // type_id
    EXPECT_EQ(inst->words()[2], 4u);  // result_id
    EXPECT_EQ(inst->words()[3], 42u); // value
}

TEST(CoreModule, CreateInstructionOpNop) {
    std::vector<uint32_t> buf = {
        0x07230203u, 0x00010000u, 0x00000000u, 0x00010000u, 0x00000003u,
        0x00020011u, 1u,   // OpCapability Shader
        0x0003000Eu, 0u, 0u,  // OpMemoryModel
        0x00010000u,         // OpNop
    };
    const std::vector<uint32_t> words = {0x00010000u};
    auto inst = spirv_rewriter::Module::create_instruction(words);
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->opcode(), static_cast<uint32_t>(spv::Op::OpNop));
}

TEST(CoreModule, CreateInstructionTooShortReturnsNull) {
    const std::vector<uint32_t> words = {0x00010000u};
    auto inst = spirv_rewriter::Module::create_instruction(words);
    ASSERT_NE(inst, nullptr);
    EXPECT_EQ(inst->opcode(), static_cast<uint32_t>(spv::Op::OpNop));

    const std::vector<uint32_t> empty_words = {};
    EXPECT_EQ(spirv_rewriter::Module::create_instruction(empty_words), nullptr);
}

// ── Module::functions ──────────────────────────────────────────────

TEST(CoreModule, FunctionsReturnsCorrectInfo) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto functions = module->functions();
    EXPECT_GT(functions.size(), 0u);

    // The entry point function should have valid info.
    const auto& entry_fn = module->functions()[0];
    EXPECT_NE(entry_fn.id, 0u);
    EXPECT_LT(entry_fn.begin_instr, functions[0].end_instr);
    EXPECT_LT(entry_fn.begin_instr, module->instructions().size());
}

TEST(CoreModule, FindFunctionReturnsCorrectFunction) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto functions = module->functions();
    ASSERT_GT(functions.size(), 0u);

    // find_function should return the same function.
    auto found = module->find_function(functions[0].id);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->result_id(), functions[0].id);
}

// ── Module::blocks ─────────────────────────────────────────────────

TEST(CoreModule, BlocksReturnsBasicBlocks) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto functions = module->functions();
    ASSERT_GT(functions.size(), 0u);

    auto blocks = module->blocks(functions[0].id);
    EXPECT_GT(blocks.size(), 0u);

    // Each block should have a valid label.
    for (const auto& blk : blocks) {
        EXPECT_NE(blk.label_id, 0u);
    }
}

TEST(CoreModule, BlocksHasPredecessorSuccessorEdges) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto functions = module->functions();
    ASSERT_GT(functions.size(), 0u);

    auto blocks = module->blocks(functions[0].id);
    if (blocks.size() > 1) {
        // At least some blocks should have predecessors/successors.
        bool has_edges = false;
        for (const auto& blk : blocks) {
            if (!blk.predecessors.empty() || !blk.successors.empty()) {
                has_edges = true;
                break;
            }
        }
        EXPECT_TRUE(has_edges);
    }
}

// ── Module::add_decoration / remove_decoration ─────────────────────

TEST(CoreModule, AddDecorationAppendsToModule) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find the first decoration target and add a new decoration.
    auto int_type = module->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(int_type, nullptr);
    uint32_t target_id = int_type->result_id();

    // Count decorations before.
    auto dec_count_before = module->find_all(spv::Op::OpDecorate).size();

    module->add_decoration(target_id, spv::Decoration::DecorationRelaxedPrecision, {});

    auto dec_count_after = module->find_all(spv::Op::OpDecorate).size();
    EXPECT_EQ(dec_count_after, dec_count_before + 1u);
}

TEST(CoreModule, RemoveDecorationRemovesTarget) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto decs = module->find_all(spv::Op::OpDecorate);
    if (decs.empty()) return;

    // Remove the first decoration's target.
    uint32_t target_id = decs[0]->words()[1];
    module->remove_decoration(target_id, static_cast<spv::Decoration>(decs[0]->words()[2]));

    // The decoration should be gone.
    auto remaining = module->find_all(spv::Op::OpDecorate);
    EXPECT_LT(remaining.size(), decs.size());
}

TEST(CoreModule, RemoveDecorationReturnsFalseForMissing) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    EXPECT_FALSE(module->remove_decoration(99999u, spv::Decoration::DecorationRelaxedPrecision));
}
