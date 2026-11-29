#include <spirv_rewriter/spirv_rewriter.hpp>
#include <gtest/gtest.h>

#include <array>
#include <fstream>
#include <cstring>
#include <filesystem>

#include "test_shader_data.h"

namespace {

// Create a minimal valid SPIR-V module from spirv-as output.
std::vector<uint8_t> make_minimal_spv() {
    static constexpr uint8_t data[] = {
        0x03, 0x02, 0x23, 0x07,  // Magic: 0x07230203
        0x00, 0x06, 0x01, 0x00,  // Version: 1.6
        0x00, 0x00, 0x07, 0x00,  // Generator: 1
        0x01, 0x00, 0x00, 0x00,  // Bound: 1
        0x00, 0x00, 0x00, 0x00,  // Schema: 0
        0x11, 0x00, 0x02, 0x00,  // OpCapability
        0x01, 0x00, 0x00, 0x00,
        0x0e, 0x00, 0x03, 0x00,  // OpExtInstImport
        0x00, 0x00, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,  // OpMemoryModel
    };
    return std::vector<uint8_t>(data, data + sizeof(data));
}


} // namespace

// ─── Basic tests ─────────────────────────────────────────────────────────

TEST(SPIRVModule, LoadMinimalModule) {
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    EXPECT_EQ(module->version(), 0x00010600);
    EXPECT_EQ(module->bound(), 1);
    EXPECT_EQ(module->instructions().size(), 2);
}

TEST(SPIRVModule, FindByOpcode) {
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));

    auto cap = module->find_first(spv::Op::OpCapability);
    ASSERT_NE(cap, nullptr);
    EXPECT_EQ(cap->opcode(), spv::Op::OpCapability);

    EXPECT_EQ(module->find_first(spv::Op::OpVariable), nullptr);
}

TEST(SPIRVModule, FindById) {
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));

    EXPECT_EQ(module->find_by_id(3), nullptr);
    EXPECT_EQ(module->find_by_id(4), nullptr);
    EXPECT_EQ(module->find_by_id(999), nullptr);
}

TEST(SPIRVModule, SerializeAndSave) {
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));

    const auto serialized = module->serialize();
    ASSERT_GT(serialized.size(), 0u);

    const uint32_t* magic =
        reinterpret_cast<const uint32_t*>(serialized.data());
    EXPECT_EQ(*magic, spirv_rewriter::Module::MagicNumber);

    const uint32_t* version =
        reinterpret_cast<const uint32_t*>(&serialized[4]);
    EXPECT_EQ(*version, 0x00010600u);
}

TEST(SPIRVModule, SaveToTempFile) {
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));

    const std::string tmp_path = "/tmp/test-spirv-rewriter-output.spv";
    const bool saved = module->save(tmp_path);
    ASSERT_TRUE(saved);

    std::ifstream file(tmp_path, std::ios::binary);
    ASSERT_TRUE(file.is_open());

    uint32_t magic;
    file.read(reinterpret_cast<char*>(&magic), sizeof(magic));
    EXPECT_EQ(magic, spirv_rewriter::Module::MagicNumber);

    std::filesystem::remove(tmp_path);
}

// ─── Load test shader ────────────────────────────────────────────────────
// Compiled shader: layout(set=0, binding=0) buffer MyBuffer { uint data[]; };
// Variable result_id=10, type=OpTypePointer(Uniform), DescriptorSet=0, Binding=0

TEST(SPIRVModule, LoadTestShader) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    EXPECT_EQ(module->version(), 0x00010000u); // SPIR-V 1.0
    EXPECT_EQ(module->bound(), 25u);
    EXPECT_GT(module->instructions().size(), 5u);

    // Variable is at result_id=10
    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);
    EXPECT_EQ(var->opcode(), spv::Op::OpVariable);
    EXPECT_EQ(var->result_id(), 10u);
}

// ─── modify_instruction ───────────────────────────────────────────────────

TEST(SPIRVModule, ModifyInstruction) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);

    // Change storage class from Uniform (2) to StorageBuffer (5)
    auto mod_var = module->find_by_id(10u);
    ASSERT_NE(mod_var, nullptr);
    auto words = mod_var->mutable_words();
    const uint32_t old_storage = words[3];
    EXPECT_EQ(old_storage, 2u); // Uniform

    module->modify_instruction(*var, [&](std::span<uint32_t> w) {
        w[3] = 5; // StorageBuffer
    });

    EXPECT_EQ(var->words()[3], 5u);

    // Serialize and verify
    const auto serialized = module->serialize();
    auto revar = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(revar, nullptr);
    EXPECT_EQ(revar->words()[3], 5u);
}

TEST(SPIRVModule, ModifyInstructionChangesId) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));

    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);
    const uint32_t old_id = var->result_id();
    EXPECT_GT(old_id, 0u);

    module->modify_instruction(*var, [&](std::span<uint32_t> w) {
        w[1] = 99; // Change result ID to 99
    });

    // Should find by new ID
    auto found = module->find_by_id(99);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->opcode(), spv::Op::OpVariable);

    // Old ID should no longer be found
    EXPECT_EQ(module->find_by_id(old_id), nullptr);
    EXPECT_EQ(module->bound(), 100u);
}

// ─── replace_operand ──────────────────────────────────────────────────────

TEST(SPIRVModule, ReplaceOperand) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));

    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);

    // Replace the storage class operand
    const auto& ops = var->operands();
    int storage_idx = -1;
    for (int i = 0; i < static_cast<int>(ops.size()); ++i) {
        if (ops[i].type == 17u) {  // SPV_OPERAND_TYPE_STORAGE_CLASS
            storage_idx = i;
            break;
        }
    }
    EXPECT_GT(storage_idx, -1);

    module->replace_operand(*var, static_cast<size_t>(storage_idx), 5u);
}

// ─── add_decoration ──────────────────────────────────────────────────────

TEST(SPIRVModule, AddDecoration) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));

    // Add BuiltIn decoration to variable (result_id=10)
    const std::vector<uint32_t> built_in_ops = {123};
    module->add_decoration(10u, spv::DecorationBuiltIn, built_in_ops);

    auto built_in_decor = module->find_decoration(10u, spv::DecorationBuiltIn);
    ASSERT_FALSE(built_in_decor.empty());
    EXPECT_EQ(built_in_decor[0], 123u);

    const auto serialized = module->serialize();
    ASSERT_GT(serialized.size(), 0u);
}

TEST(SPIRVModule, AddDecorationUpdatesExisting) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));

    // Existing DescriptorSet decoration is on ID 10. Add another operand.
    const std::vector<uint32_t> set_ops = {99};
    module->add_decoration(10u, spv::DecorationDescriptorSet, set_ops);

    auto set_decor = module->find_decoration(10u, spv::DecorationDescriptorSet);
    ASSERT_FALSE(set_decor.empty());
    // Original value was 0 (first operand)
    EXPECT_EQ(set_decor[0], 0u);
}

// ─── remove_decoration ───────────────────────────────────────────────────

TEST(SPIRVModule, RemoveDecoration) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));

    // Binding decoration is on ID 10 with value 0
    auto bind_decor = module->find_decoration(10u, spv::DecorationBinding);
    ASSERT_FALSE(bind_decor.empty());
    EXPECT_EQ(bind_decor[0], 0u);

    EXPECT_TRUE(module->remove_decoration(10u, spv::DecorationBinding));

    bind_decor = module->find_decoration(10u, spv::DecorationBinding);
    EXPECT_TRUE(bind_decor.empty());

    const auto serialized = module->serialize();
    ASSERT_GT(serialized.size(), 0u);
}

TEST(SPIRVModule, RemoveNonExistentDecoration) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));

    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);

    EXPECT_FALSE(module->remove_decoration(var->result_id(), spv::DecorationLocation));
}

// ─── find_decoration ─────────────────────────────────────────────────────

TEST(SPIRVModule, FindDecoration) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));

    auto var_id = 10u;

    auto desc_set = module->find_decoration(var_id, spv::DecorationDescriptorSet);
    ASSERT_FALSE(desc_set.empty());
    EXPECT_EQ(desc_set[0], 0u);

    auto binding = module->find_decoration(var_id, spv::DecorationBinding);
    ASSERT_FALSE(binding.empty());
    EXPECT_EQ(binding[0], 0u);

    auto loc = module->find_decoration(var_id, spv::DecorationLocation);
    EXPECT_TRUE(loc.empty());
}

// ─── DescriptorSetRemapper ───────────────────────────────────────────────
// The variable (ID 10) has type_id=9 (OpTypePointer, opcode=32),
// DescriptorSet=0, Binding=0, storage_class=2 (Uniform).

TEST(DescriptorSetRemapper, MapSet) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));

    // Add extra decoration to variable (ID 10)
    const std::vector<uint32_t> ds = {0};
    module->add_decoration(10u, spv::DecorationDescriptorSet, ds);

    spirv_rewriter::DescriptorSetRemapper remapper(*module);
    remapper.map_set(0, 1); // remap set 0 → set 1
    remapper.apply();

    // Original decoration on ID 10 should now be set=1
    auto desc_set = module->find_decoration(10u, spv::DecorationDescriptorSet);
    ASSERT_FALSE(desc_set.empty());
    EXPECT_EQ(desc_set[0], 1u);
}

TEST(DescriptorSetRemapper, MapSetAndBinding) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));

    // Add decorations to a different ID (ID 3) — remapper still
    // finds the existing decorations on ID 10
    const std::vector<uint32_t> ds = {0};
    module->add_decoration(3u, spv::DecorationDescriptorSet, ds);
    const std::vector<uint32_t> bind = {42};
    module->add_decoration(3u, spv::DecorationBinding, bind);

    spirv_rewriter::DescriptorSetRemapper remapper(*module);
    remapper.map_set(0, 5);
    remapper.apply();

    // The original decorations on ID 10 are remapped
    auto desc_set = module->find_decoration(10u, spv::DecorationDescriptorSet);
    ASSERT_FALSE(desc_set.empty());
    EXPECT_EQ(desc_set[0], 5u);

    auto binding = module->find_decoration(10u, spv::DecorationBinding);
    ASSERT_FALSE(binding.empty());
    // Binding was 0, remapped to 0+100=100
    EXPECT_EQ(binding[0], 100u);
}

TEST(DescriptorSetRemapper, MapDescriptor) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));

    // Add decorations to a different ID (ID 3) — remapper finds
    // decorations on ID 10 and applies type-specific mapping.
    const std::vector<uint32_t> ds = {0};
    module->add_decoration(3u, spv::DecorationDescriptorSet, ds);

    spirv_rewriter::DescriptorSetRemapper remapper(*module);
    // Variable's type is OpTypePointer (opcode=32)
    remapper.map_descriptor(spv::Op::OpTypePointer, 0, 7);
    remapper.apply();

    auto desc_set = module->find_decoration(10u, spv::DecorationDescriptorSet);
    ASSERT_FALSE(desc_set.empty());
    EXPECT_EQ(desc_set[0], 7u);
}

TEST(DescriptorSetRemapper, SerializeAfterRemap) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));

    const std::vector<uint32_t> ds = {0};
    module->add_decoration(3u, spv::DecorationDescriptorSet, ds);

    spirv_rewriter::DescriptorSetRemapper remapper(*module);
    remapper.map_set(0, 99);
    remapper.apply();

    const auto serialized = module->serialize();
    ASSERT_GT(serialized.size(), 0u);

    // Verify magic number
    const uint32_t* magic =
        reinterpret_cast<const uint32_t*>(serialized.data());
    EXPECT_EQ(*magic, spirv_rewriter::Module::MagicNumber);

    // Verify version (SPIR-V 1.0 = 0x00010000)
    const uint32_t* version =
        reinterpret_cast<const uint32_t*>(serialized.data() + 4);
    EXPECT_EQ(*version, 0x00010000u);

    // Save and reload
    const std::string tmp_path = "/tmp/test-remapped.spv";
    ASSERT_TRUE(module->save(tmp_path));

    auto reloaded = spirv_rewriter::Module::load(tmp_path);
    ASSERT_NE(reloaded, nullptr);

    auto desc_set = reloaded->find_decoration(10u,
                                              spv::DecorationDescriptorSet);
    ASSERT_FALSE(desc_set.empty());
    EXPECT_EQ(desc_set[0], 99u);

    std::filesystem::remove(tmp_path);
}


// ─── find_all ──────────────────────────────────────────────────────────

TEST(SPIRVModule, FindAllOpcode) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // OpDecorate appears multiple times in a real shader
    auto decores = module->find_all(spv::Op::OpDecorate);
    EXPECT_GT(decores.size(), 1u);

    // OpNop should not appear
    auto nops = module->find_all(spv::Op::OpNop);
    EXPECT_TRUE(nops.empty());

    // Mutable version
    auto decores_mut = module->find_all_mut(spv::Op::OpDecorate);
    EXPECT_EQ(decores_mut.size(), decores.size());
}

// ─── find_if ───────────────────────────────────────────────────────────

TEST(SPIRVModule, FindIfPredicate) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find first OpVariable
    auto var = module->find_if([](const spirv_rewriter::Instruction& i) {
        return i.opcode() == spv::Op::OpVariable;
    });
    ASSERT_NE(var, nullptr);
    EXPECT_EQ(var->opcode(), spv::Op::OpVariable);

    // Find first with no match
    auto not_found = module->find_if([](const spirv_rewriter::Instruction& i) {
        return i.opcode() == spv::Op::OpLine;
    });
    EXPECT_EQ(not_found, nullptr);
}

// ─── find_all_if ───────────────────────────────────────────────────────

TEST(SPIRVModule, FindAllIfPredicate) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find all instructions with a result_id
    auto with_id = module->find_all_if([](const spirv_rewriter::Instruction& i) {
        return i.result_id() != 0;
    });
    EXPECT_GT(with_id.size(), 0u);

    // Find all OpTypePointer instructions
    auto type_ptrs = module->find_all_if([](const spirv_rewriter::Instruction& i) {
        return i.opcode() == spv::Op::OpTypePointer;
    });
    EXPECT_GT(type_ptrs.size(), 0u);
}

// ─── erase_by_id ───────────────────────────────────────────────────────

TEST(SPIRVModule, EraseById) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // OpVariable has result_id=10
    const uint32_t var_id = 10u;
    auto var = module->find_by_id(var_id);
    ASSERT_NE(var, nullptr);

    const size_t before = module->instructions().size();
    EXPECT_TRUE(module->erase_by_id(var_id));
    EXPECT_EQ(module->instructions().size(), before - 1);

    // Erasing same ID again should return false
    EXPECT_FALSE(module->erase_by_id(var_id));

    // Erasing non-existent ID
    EXPECT_FALSE(module->erase_by_id(99999));

    // OpMemoryModel should still exist
    auto mm = module->find_first(spv::Op::OpMemoryModel);
    ASSERT_NE(mm, nullptr);
}

// ─── find_all_referencing ─────────────────────────────────────────────

TEST(SPIRVModule, FindAllReferencing) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // ID 10 is the OpVariable. Find all instructions referencing it.
    auto refs = module->find_all_referencing(10u);
    EXPECT_GT(refs.size(), 0u);

    // The OpVariable instruction itself references its own result_id
    bool found_self = false;
    for (const auto& r : refs) {
        if (r->result_id() == 10u) {
            found_self = true;
            break;
        }
    }
    EXPECT_TRUE(found_self);

    // ID 99999 should have no references
    auto refs_none = module->find_all_referencing(99999u);
    EXPECT_TRUE(refs_none.empty());
}

TEST(SPIRVModule, FindAllReferencingMut) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto refs = module->find_all_referencing_mut(10u);
    EXPECT_GT(refs.size(), 0u);
}

// ─── create_instruction ────────────────────────────────────────────────

TEST(SPIRVModule, CreateInstruction) {
    // OpNop: word_count=2, opcode=OpNop, no result_id
    // SPIR-V words: [word_count|opcode, 0(result_id)]
    constexpr uint32_t words[] = {0x00020000u, 0u};
    auto inst = spirv_rewriter::Module::create_instruction(
        std::span<const uint32_t>(words, 2));
    EXPECT_NE(inst, nullptr);
    EXPECT_EQ(inst->opcode(), spv::Op::OpNop);
    EXPECT_EQ(inst->result_id(), 0u);
    EXPECT_EQ(inst->word_count(), 2u);
}

TEST(SPIRVModule, CreateInstructionBadInput) {
    // Too short
    constexpr uint32_t short_words[] = {0x00010000u};
    auto bad = spirv_rewriter::Module::create_instruction(
        std::span<const uint32_t>(short_words, 1));
    EXPECT_EQ(bad, nullptr);
}

// ─── remap_id_references ───────────────────────────────────────────────

TEST(SPIRVModule, RemapIdReferences) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find the OpVariable (ID 10)
    auto var = module->find_by_id(10u);
    ASSERT_NE(var, nullptr);

    // Remap ID 10 -> 99 in the variable itself
    module->remap_id_references(*var, 10u, 99u);

    // The variable's words[1] should now be 99
    EXPECT_EQ(var->words()[1], 99u);

    // Should be findable by new ID
    auto found = module->find_by_id(99u);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->opcode(), spv::Op::OpVariable);

    // Old ID should no longer be found
    EXPECT_EQ(module->find_by_id(10u), nullptr);
}

// ─── remove_if ─────────────────────────────────────────────────────────

TEST(SPIRVModule, RemoveIfPredicate) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    const size_t before = module->instructions().size();

    // Remove all OpLine instructions (if any)
    const size_t removed = module->remove_if([](const spirv_rewriter::Instruction& i) {
        return i.opcode() == spv::Op::OpLine;
    });

    // Verify no OpLine instructions remain
    auto lines = module->find_all(spv::Op::OpLine);
    EXPECT_TRUE(lines.empty());

    // Instruction count decreased by exactly the number removed
    EXPECT_EQ(module->instructions().size(), before - removed);
}

// ─── validation ─────────────────────────────────────────────────────────
// ─── validation ──────────────────────────────────────────────────────────

TEST(SPIRVModule, Validate) {
    // Minimal module has no entry point — should be invalid
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);
    EXPECT_FALSE(spirv_rewriter::validate(*module));
}

TEST(SPIRVModule, ValidateLoadedShader) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // glslc-compiled shader should be valid
    EXPECT_TRUE(spirv_rewriter::validate(*module));
}

TEST(SPIRVModule, ValidateAfterRemap) {
    const auto data = make_test_shader();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Original should be valid
    EXPECT_TRUE(spirv_rewriter::validate(*module));

    // Remap descriptor set
    spirv_rewriter::DescriptorSetRemapper remapper(*module);
    remapper.map_set(0, 5);
    remapper.apply();

    // After remapping should still be valid
    EXPECT_TRUE(spirv_rewriter::validate(*module));

    // Save and reload, then validate
    const std::string tmp = "/tmp/validate-test.spv";
    ASSERT_TRUE(module->save(tmp));
    auto reloaded = spirv_rewriter::Module::load(tmp);
    ASSERT_NE(reloaded, nullptr);
    EXPECT_TRUE(spirv_rewriter::validate(*reloaded));

    std::filesystem::remove(tmp);
}
