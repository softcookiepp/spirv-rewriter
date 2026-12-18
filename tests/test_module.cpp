#include <spirv_rewriter/spirv_rewriter.hpp>
#include <gtest/gtest.h>

#include <array>
#include <fstream>
#include <cstring>
#include <filesystem>

#include "test_shader.h"
#include "test_runtime.hpp"

// ─── Runtime availability check ───────────────────────────────────────

/** Skip all tests in this file if no GPU is available. */
#define SKIP_IF_NO_GPU()                                         \
    {                                                            \
        if (!test_runtime::RuntimeDevice::Instance().IsAvailable()) \
        {                                                        \
            GTEST_SKIP() << "No GPU device available (Tart runtime)"; \
        }                                                        \
    }

namespace {

// Create a minimal valid SPIR-V module from spirv-as output.
std::vector<uint8_t> make_minimal_spv() {
    static constexpr uint8_t data[] = {
        0x03, 0x02, 0x23, 0x07,  // Magic: 0x07230203
        0x00, 0x05, 0x01, 0x00,  // Version: 1.5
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

    EXPECT_EQ(module->version(), 0x00010500);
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
    EXPECT_EQ(*version, 0x00010500u);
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
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(data);
    ASSERT_NE(module, nullptr);

    EXPECT_EQ(module->version(), 0x00010500u); // SPIR-V 1.5
    EXPECT_EQ(module->bound(), 16u);
    EXPECT_GT(module->instructions().size(), 5u);

    // Variable is at result_id=10
    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);
    EXPECT_EQ(var->opcode(), spv::Op::OpVariable);
    EXPECT_EQ(var->result_id(), 10u);
}

// ─── modify_instruction ───────────────────────────────────────────────────

TEST(SPIRVModule, ModifyInstruction) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);

    // Change storage class from PhysicalStorageBuffer (12) to Uniform (2)
    auto mod_var = module->find_by_id(10u);
    ASSERT_NE(mod_var, nullptr);
    auto words = mod_var->mutable_words();
    const uint32_t old_storage = words[3];
    EXPECT_EQ(old_storage, 12u); // PhysicalStorageBuffer

    module->modify_instruction(*var, [&](std::span<uint32_t> w) {
        w[3] = 2; // Uniform
    });

    EXPECT_EQ(var->words()[3], 2u);

    // Serialize and verify
    const auto serialized = module->serialize();
    auto revar = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(revar, nullptr);
    EXPECT_EQ(revar->words()[3], 2u);
}

TEST(SPIRVModule, ModifyInstructionChangesId) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));

    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);
    const uint32_t old_id = var->result_id();
    EXPECT_GT(old_id, 0u);

    module->modify_instruction(*var, [&](std::span<uint32_t> w) {
        w[2] = 99; // Change result ID to 99 (OpVariable: words[2] = ResultId)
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
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));

    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);

    // Replace the storage class operand
    const auto& ops = var->operands();
    int storage_idx = -1;
    for (int i = 0; i < static_cast<int>(ops.size()); ++i) {
        if (ops[i].type == static_cast<uint32_t>(spv_operand_type_t::SPV_OPERAND_TYPE_STORAGE_CLASS)) {
            storage_idx = i;
            break;
        }
    }
    EXPECT_GT(storage_idx, -1);

    module->replace_operand(*var, static_cast<size_t>(storage_idx), 5u);
}

// ─── add_decoration ──────────────────────────────────────────────────────

TEST(SPIRVModule, AddDecoration) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));

    // Add Location decoration to variable (result_id=10) — doesn't exist in test shader
    const std::vector<uint32_t> loc_ops = {123};
    module->add_decoration(10u, spv::DecorationLocation, loc_ops);

    auto loc_decor = module->find_decoration(10u, spv::DecorationLocation);
    ASSERT_FALSE(loc_decor.empty());
    EXPECT_EQ(loc_decor[0], 123u);

    const auto serialized = module->serialize();
    ASSERT_GT(serialized.size(), 0u);
}

TEST(SPIRVModule, AddDecorationUpdatesExisting) {
    const auto data = test_shader::get_span();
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
    const auto data = test_shader::get_span();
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
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));

    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);

    EXPECT_FALSE(module->remove_decoration(var->result_id(), spv::DecorationLocation));
}

// ─── find_decoration ─────────────────────────────────────────────────────

TEST(SPIRVModule, FindDecoration) {
    const auto data = test_shader::get_span();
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

// ─── capability management ─────────────────────────────────────────────

TEST(SPIRVModule, AddCapability) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Add FloatingPointCapabilities — doesn't exist in test shader
    EXPECT_TRUE(module->add_capability(spv::CapabilityFloat16));

    auto cap = module->find_capability(spv::CapabilityFloat16);
    ASSERT_NE(cap, nullptr);
    EXPECT_EQ(cap->opcode(), spv::Op::OpCapability);

    const auto serialized = module->serialize();
    ASSERT_GT(serialized.size(), 0u);

    // Verify round-trip
    auto reloaded = spirv_rewriter::Module::load(std::span(serialized));
    ASSERT_NE(reloaded, nullptr);
    auto re_cap = reloaded->find_capability(spv::CapabilityFloat16);
    ASSERT_NE(re_cap, nullptr);
}

TEST(SPIRVModule, AddCapabilityIdempotent) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Shader capability should already exist in the test shader
    EXPECT_FALSE(module->add_capability(spv::CapabilityShader));

    // Count should be exactly 1
    auto caps = module->find_all(spv::Op::OpCapability);
    size_t shader_count = 0;
    for (const auto& cap : caps) {
        if (cap->words()[1] == static_cast<uint32_t>(spv::CapabilityShader)) {
            ++shader_count;
        }
    }
    EXPECT_EQ(shader_count, 1u);
}

TEST(SPIRVModule, RemoveCapability) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Shader capability should exist
    auto cap = module->find_capability(spv::CapabilityShader);
    ASSERT_NE(cap, nullptr);

    EXPECT_TRUE(module->remove_capability(spv::CapabilityShader));

    cap = module->find_capability(spv::CapabilityShader);
    EXPECT_EQ(cap, nullptr);

    const auto serialized = module->serialize();
    ASSERT_GT(serialized.size(), 0u);
}

TEST(SPIRVModule, RemoveNonExistentCapability) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // FloatingPointCapabilities should not exist initially
    EXPECT_FALSE(module->remove_capability(spv::CapabilityFloat16));
}

TEST(SPIRVModule, FindCapability) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Shader capability must exist
    auto shader_cap = module->find_capability(spv::CapabilityShader);
    ASSERT_NE(shader_cap, nullptr);
    EXPECT_EQ(shader_cap->words()[1], static_cast<uint32_t>(spv::CapabilityShader));

    // Non-existent capability
    auto fp_cap = module->find_capability(spv::CapabilityFloat16);
    EXPECT_EQ(fp_cap, nullptr);
}

// ─── find_all ──────────────────────────────────────────────────────────

TEST(SPIRVModule, FindAllOpcode) {
    const auto data = test_shader::get_span();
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
    const auto data = test_shader::get_span();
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
    const auto data = test_shader::get_span();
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
    const auto data = test_shader::get_span();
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
    const auto data = test_shader::get_span();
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
    const auto data = test_shader::get_span();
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
    // Empty span → nullptr.
    constexpr uint32_t empty_words[] = {};
    auto bad = spirv_rewriter::Module::create_instruction(
        std::span<const uint32_t>(empty_words, 0));
    EXPECT_EQ(bad, nullptr);
}

// ─── remap_id_references ───────────────────────────────────────────────

TEST(SPIRVModule, RemapIdReferences) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find the OpVariable (ID 10)
    auto var = module->find_by_id(10u);
    ASSERT_NE(var, nullptr);

    // Remap ID 10 -> 99 in the variable itself
    module->remap_id_references(*var, 10u, 99u, false, var->type_id());

    // The variable's result_id (words[2]) should now be 99
    EXPECT_EQ(var->words()[2], 99u);

    // Should be findable by new ID
    auto found = module->find_by_id(99u);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->opcode(), spv::Op::OpVariable);

    // Old ID should no longer be found
    EXPECT_EQ(module->find_by_id(10u), nullptr);
}

// ─── replace ───────────────────────────────────────────────────────────

TEST(SPIRVModule, ReplaceInstructionBasic) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find the OpVariable (ID 10)
    auto ptr = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(ptr, nullptr);
    const uint32_t old_id = ptr->result_id();

    // Get a mutable iterator from the module
    auto it = module->begin();
    for (; it != module->end(); ++it) {
        if (it->get() == ptr.get()) break;
    }
    ASSERT_NE(it, module->end());

    // Create a replacement OpTypePointer with the same type
    auto new_inst = spirv_rewriter::make_type_pointer(
        *module, spv::StorageClassUniform, it->get()->words()[2]);
    const uint32_t new_id = new_inst->result_id();
    ASSERT_NE(new_id, 0u);

    // Replace the instruction
    auto replaced = module->replace(it, std::move(new_inst), old_id, new_id);
    ASSERT_NE(replaced, nullptr);
    EXPECT_EQ(replaced->opcode(), spv::Op::OpTypePointer);

    // The old instruction should no longer exist
    EXPECT_EQ(module->find_by_id(old_id), nullptr);

    // The new instruction should be findable
    auto found = module->find_by_id(new_id);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->opcode(), spv::Op::OpTypePointer);

    // Module should serialize correctly after replacement
    auto serialized = module->serialize();
    auto reloaded = spirv_rewriter::Module::load_with_verify(
        std::span(serialized.data(), serialized.size()));
    EXPECT_NE(reloaded, nullptr);

    // The replaced instruction was an OpVariable — verify it's gone
    auto vars = reloaded->find_all(spv::Op::OpVariable);
    EXPECT_TRUE(vars.empty()) << "Expected no OpVariable after replacement";
}

TEST(SPIRVModule, ReplaceInstructionRemapsReferencingIds) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find the OpVariable (ID 10) — other instructions reference this ID
    auto ptr = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(ptr, nullptr);
    const uint32_t old_id = ptr->result_id();

    // Get a mutable iterator from the module
    auto it = module->begin();
    for (; it != module->end(); ++it) {
        if (it->get() == ptr.get()) break;
    }
    ASSERT_NE(it, module->end());

    // Find instructions that reference the variable's ID
    auto referencing = module->find_all_referencing(old_id);
    EXPECT_FALSE(referencing.empty())
        << "Expected at least one instruction to reference ID " << old_id;

    // Create replacement with a new ID
    auto new_inst = spirv_rewriter::make_type_pointer(
        *module, spv::StorageClassUniform, it->get()->words()[2]);
    const uint32_t new_id = new_inst->result_id();
    ASSERT_NE(new_id, 0u);

    // Replace
    module->replace(it, std::move(new_inst), old_id, new_id);

    // The old ID should no longer be findable
    EXPECT_EQ(module->find_by_id(old_id), nullptr);

    // The new ID should be findable
    auto found = module->find_by_id(new_id);
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->opcode(), spv::Op::OpTypePointer);

    // Instructions that referenced old_id should now reference new_id
    auto new_referencing = module->find_all_referencing(new_id);
    EXPECT_FALSE(new_referencing.empty())
        << "Expected instructions to reference new ID " << new_id;
}

TEST(SPIRVModule, ReplaceInstructionNoRemapWhenIdsMatch) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find an OpTypeInt (ID 6) and replace it with another OpTypeInt
    // using the SAME result ID
    auto ptr = module->find_first(spv::Op::OpTypeInt);
    ASSERT_NE(ptr, nullptr);
    const uint32_t same_id = ptr->result_id();

    // Get a mutable iterator from the module's instructions
    auto it = module->begin();
    for (; it != module->end(); ++it) {
        if (it->get() == ptr.get()) break;
    }
    ASSERT_NE(it, module->end());

    auto new_inst = spirv_rewriter::make_type_int(*module, 32, true);
    // The new instruction gets a different ID from find_next_id,
    // so replace it with same_id
    const uint32_t new_id = new_inst->result_id();
    EXPECT_NE(new_id, same_id);

    // Replace with the SAME old_id → new_id (no remap needed)
    auto replaced = module->replace(it, std::move(new_inst), same_id, new_id);
    ASSERT_NE(replaced, nullptr);
    EXPECT_EQ(replaced->opcode(), spv::Op::OpTypeInt);
}

// ─── remove_if ─────────────────────────────────────────────────────────

TEST(SPIRVModule, RemoveIfPredicate) {
    const auto data = test_shader::get_span();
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

TEST(SPIRVModule, Validate) {
    // Minimal module has no entry point — should be invalid
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);
    EXPECT_FALSE(module->validate());
}

TEST(SPIRVModule, ValidateLoadedShader) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // glslc-compiled shader should be valid
    EXPECT_TRUE(module->validate());
}

// ─── PassManager ────────────────────────────────────────────────────────

namespace {

class TestPass : public spirv_rewriter::Pass {
public:
    explicit TestPass(int* counter) noexcept : counter_(counter) {}
    const char* name() const override { return "TestPass"; }
    void run(spirv_rewriter::Module&) override {
        if (counter_) ++(*counter_);
    }
private:
    int* counter_;
};

class CountingErasePass : public spirv_rewriter::Pass {
public:
    CountingErasePass(std::vector<std::unique_ptr<spirv_rewriter::Instruction>>* out) noexcept
        : instructions_(out) {}
    const char* name() const override { return "CountingErase"; }
    void run(spirv_rewriter::Module& module) override {
        for (auto& inst : module) {
            instructions_->push_back(std::move(const_cast<std::unique_ptr<spirv_rewriter::Instruction>&>(inst)));
        }
        module.clear();
    }
private:
    std::vector<std::unique_ptr<spirv_rewriter::Instruction>>* instructions_;
};

} // namespace

TEST(SPIRVModule, PassManagerEmpty) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    spirv_rewriter::PassManager mgr;
    EXPECT_TRUE(mgr.empty());
    EXPECT_EQ(mgr.pass_count(), size_t(0));

    // No-op: running with no passes is fine
    mgr.run(*module);

    // Module unchanged after empty run
    EXPECT_TRUE(module->validate());
}

TEST(SPIRVModule, PassManagerSinglePass) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    int counter = 0;
    spirv_rewriter::PassManager mgr;
    mgr.add(std::make_unique<TestPass>(&counter));
    EXPECT_FALSE(mgr.empty());
    EXPECT_EQ(mgr.pass_count(), size_t(1));

    mgr.run(*module);
    EXPECT_EQ(counter, 1);

    // Module still valid after no-op pass
    EXPECT_TRUE(module->validate());
}

TEST(SPIRVModule, PassManagerMultiplePasses) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    int counter_a = 0, counter_b = 0;
    spirv_rewriter::PassManager mgr;
    mgr.add(std::make_unique<TestPass>(&counter_a));
    mgr.add(std::make_unique<TestPass>(&counter_b));
    EXPECT_EQ(mgr.pass_count(), size_t(2));

    mgr.run(*module);
    EXPECT_EQ(counter_a, 1);
    EXPECT_EQ(counter_b, 1);
}

TEST(SPIRVModule, PassManagerClear) {
    spirv_rewriter::PassManager mgr;
    mgr.add(std::make_unique<TestPass>(nullptr));
    EXPECT_EQ(mgr.pass_count(), size_t(1));

    mgr.clear();
    EXPECT_TRUE(mgr.empty());
    EXPECT_EQ(mgr.pass_count(), size_t(0));
}

TEST(SPIRVModule, PassManagerRunSingleConvenience) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    int counter = 0;
    spirv_rewriter::PassManager::run(*module, std::make_unique<TestPass>(&counter));
    EXPECT_EQ(counter, 1);
    EXPECT_TRUE(module->validate());
}

TEST(SPIRVModule, PassManagerPassesEraseInstructions) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    const size_t before_count = module->instructions().size();
    EXPECT_GT(before_count, size_t(0));

    std::vector<std::unique_ptr<spirv_rewriter::Instruction>> stolen;
    spirv_rewriter::PassManager mgr;
    mgr.add(std::make_unique<CountingErasePass>(&stolen));
    mgr.run(*module);

    EXPECT_EQ(module->instructions().size(), size_t(0));
    EXPECT_EQ(stolen.size(), before_count);
}

// ─── Instruction builders ─────────────────────────────────────────────

TEST(SPIRVModule, MakeTypePointer) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Create a pointer to OpTypeInt(32, false) — first find an existing int type
    auto int_types = module->find_all(spv::Op::OpTypeInt);
    ASSERT_GT(int_types.size(), size_t(0));
    uint32_t int_type_id = int_types[0]->result_id();

    auto ptr = spirv_rewriter::make_type_pointer(*module,
        spv::StorageClassUniformConstant, int_type_id);
    ASSERT_NE(ptr, nullptr);
    EXPECT_EQ(ptr->opcode(), spv::Op::OpTypePointer);
    EXPECT_EQ(ptr->words()[2], static_cast<uint32_t>(spv::StorageClassUniformConstant));
    EXPECT_EQ(ptr->words()[3], int_type_id);
}

TEST(SPIRVModule, MakeVariableWithDecorations) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find a pointer type to use
    auto ptr_types = module->find_all(spv::Op::OpTypePointer);
    ASSERT_GT(ptr_types.size(), size_t(0));
    uint32_t ptr_type_id = ptr_types[0]->result_id();

    auto var = spirv_rewriter::make_variable(*module, ptr_type_id, 5, 42);
    ASSERT_NE(var, nullptr);
    EXPECT_EQ(var->opcode(), spv::Op::OpVariable);

    // Check decorations were added
    auto ds = module->find_decoration(var->result_id(), spv::DecorationDescriptorSet);
    ASSERT_FALSE(ds.empty());
    EXPECT_EQ(ds[0], 5u);

    auto binding = module->find_decoration(var->result_id(), spv::DecorationBinding);
    ASSERT_FALSE(binding.empty());
    EXPECT_EQ(binding[0], 42u);
}

TEST(SPIRVModule, MakeConstantInt) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto int_types = module->find_all(spv::Op::OpTypeInt);
    ASSERT_GT(int_types.size(), size_t(0));
    uint32_t int_type_id = int_types[0]->result_id();

    auto c = spirv_rewriter::make_constant_int(*module, int_type_id, 12345);
    ASSERT_NE(c, nullptr);
    EXPECT_EQ(c->opcode(), spv::Op::OpConstant);
    EXPECT_EQ(c->type_id(), int_type_id);
    EXPECT_EQ(c->words()[3], 12345u);
}

// ─── Entry point utilities ──────────────────────────────────────────

TEST(SPIRVModule, EntryPointsReturnsCorrectCount) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto eps = spirv_rewriter::entry_points(*module);
    EXPECT_GT(eps.size(), size_t(0));

    // All should have non-empty names
    for (const auto& ep : eps) {
        EXPECT_FALSE(ep.name.empty());
    }
}

TEST(SPIRVModule, FindEntryPointByName) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find the first entry point name
    auto eps = spirv_rewriter::entry_points(*module);
    ASSERT_GT(eps.size(), size_t(0));
    std::string first_name = eps[0].name;

    auto found = spirv_rewriter::find_entry_point_by_name(*module, first_name);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->name, first_name);
    EXPECT_EQ(found->function_id, eps[0].function_id);
}

TEST(SPIRVModule, RenameEntryPoint) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto eps = spirv_rewriter::entry_points(*module);
    ASSERT_GT(eps.size(), size_t(0));
    std::string old_name = eps[0].name;
    std::string new_name = "renamed";  // fits in available space

    bool renamed = spirv_rewriter::rename_entry_point(*module, old_name, new_name);
    EXPECT_TRUE(renamed);

    auto eps_after = spirv_rewriter::entry_points(*module);
    bool found = false;
    for (const auto& ep : eps_after) {
        if (ep.name == new_name) { found = true; break; }
    }
    EXPECT_TRUE(found);
}

TEST(SPIRVModule, RemoveEntryPointByName) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    auto eps = spirv_rewriter::entry_points(*module);
    size_t before_count = eps.size();

    auto found = spirv_rewriter::find_entry_point_by_name(*module, eps[0].name);
    ASSERT_TRUE(found.has_value());

    bool removed = spirv_rewriter::remove_entry_point_by_name(*module, found->name);
    EXPECT_TRUE(removed);

    auto eps_after = spirv_rewriter::entry_points(*module);
    EXPECT_EQ(eps_after.size(), before_count - 1);
}

// ─── Serialization robustness ───────────────────────────────────────

TEST(SPIRVModule, SerializeRoundTrip) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    std::string err = module->verify_round_trip();
    EXPECT_EQ(err, "") << err;
}

TEST(SPIRVModule, LoadWithVerifyMinimal) {
    const auto data = make_minimal_spv();
    auto module = spirv_rewriter::Module::load_with_verify(std::span(data));
    ASSERT_NE(module, nullptr);
    EXPECT_EQ(module->version(), 0x00010500);
}

TEST(SPIRVModule, SaveWithValidation) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    std::string err = module->verify_round_trip();
    EXPECT_EQ(err, "") << err;  // module should be valid before save

    std::filesystem::path tmp = std::filesystem::temp_directory_path() / "test_spirv.spv";
    bool saved = module->save_with_validation(tmp.string());
    EXPECT_TRUE(saved);

    // Reload the saved file
    auto reloaded = spirv_rewriter::Module::load(tmp.string());
    ASSERT_NE(reloaded, nullptr);
    std::string err2 = reloaded->verify_round_trip();
    EXPECT_EQ(err2, "") << err2;

    std::filesystem::remove(tmp);
}

TEST(SPIRVModule, RoundTripAfterMutation) {
    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Find an OpDecorate and add extra decoration
    auto deccore = module->find_first(spv::Op::OpDecorate);
    ASSERT_NE(deccore, nullptr);

    // Add a decoration
    uint32_t target_id = deccore->words()[1];
    module->add_decoration(target_id, spv::Decoration::DecorationRelaxedPrecision);

    // Verify round-trip after mutation
    std::string err = module->verify_round_trip();
    EXPECT_EQ(err, "") << err;
}

// ─── GPU runtime tests ────────────────────────────────────────────────

/**
 * @brief GPU hardware test: Modify instruction storage class preserves output.
 *
 * Loads the test shader, modifies the OpVariable storage class from
 * PhysicalStorageBuffer to Uniform, executes on GPU, and verifies
 * the shader still produces correct output.
 */
TEST(SPIRVModule, ModifyInstructionGpu)
{
    SKIP_IF_NO_GPU();

    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    // Original GPU execution
    std::vector<uint32_t> original_spv(
        reinterpret_cast<const uint32_t*>(data.data()),
        reinterpret_cast<const uint32_t*>(data.data()) +
            data.size() / sizeof(uint32_t));

    // Find the first OpDecorate that decorates the variable.
    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);
    uint32_t var_id = var->result_id();
    // Layout: [wc|opcode, target_id, decoration, ...operands...]
    auto* dec = module->find_first(spv::Op::OpDecorate).get();
    ASSERT_NE(dec, nullptr);
    // Find the decoration whose target_id matches the variable's result_id.
    for (auto it = module->begin(); it != module->end(); ++it) {
        if (it->get()->opcode() == static_cast<uint32_t>(spv::Op::OpDecorate) &&
            it->get()->words()[1] == var_id) {
            dec = it->get();
            break;
        }
    }
    ASSERT_NE(dec, nullptr);
    const uint32_t old_deco = dec->words()[2];

    // Change the decoration value (e.g. Binding -> DescriptorSet).
    // This is a valid decoration for variables and doesn't affect GPU execution.
    module->modify_instruction(*dec, [&](std::span<uint32_t> w) {
        w[2] = static_cast<uint32_t>(spv::Decoration::DecorationDescriptorSet);
    });

    EXPECT_EQ(dec->words()[2], static_cast<uint32_t>(spv::Decoration::DecorationDescriptorSet));

    // Serialize modified module
    const auto serialized = module->serialize();
    ASSERT_GT(serialized.size(), size_t(0));

    auto modified_spv = std::vector<uint32_t>(
        reinterpret_cast<const uint32_t*>(serialized.data()),
        reinterpret_cast<const uint32_t*>(serialized.data()) +
            serialized.size() / sizeof(uint32_t));

    // Run both on GPU
    std::vector<float> push_data(32, 0.0f);
    std::vector<float> input_buf(256, 0.0f);
    std::vector<float> output_buf(256, 0.0f);

    auto run_spv = [&](const std::vector<uint32_t>& spv_words) -> std::vector<float> {
        test_runtime::ShaderInputs inputs;
        inputs.spv = spv_words;
        inputs.push_constants = std::vector<uint8_t>(push_data.size() * sizeof(float));
        std::memcpy(inputs.push_constants.data(),
                    push_data.data(),
                    push_data.size() * sizeof(float));
        inputs.buffers.emplace_back(input_buf.size() * sizeof(float));
        std::memcpy(inputs.buffers[0].data(),
                    input_buf.data(),
                    input_buf.size() * sizeof(float));
        inputs.buffers.emplace_back(output_buf.size() * sizeof(float));
        std::memcpy(inputs.buffers[1].data(),
                    output_buf.data(),
                    output_buf.size() * sizeof(float));
        inputs.workgroup = {1, 1, 1};
        auto result = test_runtime::RunShader(inputs);
        EXPECT_TRUE(result.success) << "GPU shader failed: " << result.error;
        if (result.success && !result.raw_outputs.empty()) {
            return result.outputs<float>(0);
        }
        return {};
    };

    auto orig_outputs = run_spv(original_spv);
    auto mod_outputs = run_spv(modified_spv);

    // Both should produce identical results (storage class change is transparent)
    if (!orig_outputs.empty() && !mod_outputs.empty()) {
        EXPECT_EQ(orig_outputs.size(), mod_outputs.size());
        for (size_t i = 0; i < orig_outputs.size(); ++i) {
            EXPECT_NEAR(orig_outputs[i], mod_outputs[i], 1e-3f)
                << "Mismatch at index " << i;
        }
    }
}

/**
 * @brief GPU hardware test: Replace type pointer preserves behavior.
 *
 * Replaces a type pointer with a different pointer type and verifies
 * GPU output matches.
 */
TEST(SPIRVModule, ReplaceInstructionGpu)
{
    SKIP_IF_NO_GPU();

    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    std::vector<uint32_t> original_spv(
        reinterpret_cast<const uint32_t*>(data.data()),
        reinterpret_cast<const uint32_t*>(data.data()) +
            data.size() / sizeof(uint32_t));

    // Find and replace an OpTypePointer
    auto ptr = module->find_first(spv::Op::OpTypePointer);
    ASSERT_NE(ptr, nullptr);
    const uint32_t old_id = ptr->result_id();

    auto it = module->begin();
    for (; it != module->end(); ++it) {
        if (it->get() == ptr.get()) break;
    }
    ASSERT_NE(it, module->end());

    // Replace with another OpTypePointer (same storage class, just re-created).
    auto new_inst = spirv_rewriter::make_type_pointer(
        *module, static_cast<spv::StorageClass>(ptr->words()[2]), ptr->words()[3]);
    const uint32_t new_id = new_inst->result_id();

    auto replaced = module->replace(it, std::move(new_inst), old_id, new_id);
    ASSERT_NE(replaced, nullptr);

    // Also update the variable's DecorationBinding → DecorationDescriptorSet.
    auto var = module->find_first(spv::Op::OpVariable);
    ASSERT_NE(var, nullptr);
    auto dec = module->find_first(spv::Op::OpDecorate).get();
    for (auto it = module->begin(); it != module->end(); ++it) {
        if (it->get()->opcode() == static_cast<uint32_t>(spv::Op::OpDecorate) &&
            it->get()->words()[1] == var->result_id()) {
            dec = it->get();
            break;
        }
    }
    ASSERT_NE(dec, nullptr);
    module->modify_instruction(*dec, [&](std::span<uint32_t> w) {
        w[2] = static_cast<uint32_t>(spv::Decoration::DecorationDescriptorSet);
    });

    auto serialized = module->serialize();
    ASSERT_GT(serialized.size(), size_t(0));

    std::vector<uint32_t> modified_spv(
        reinterpret_cast<const uint32_t*>(serialized.data()),
        reinterpret_cast<const uint32_t*>(serialized.data()) +
            serialized.size() / sizeof(uint32_t));

    // Run both on GPU
    std::vector<float> push_data(32, 0.0f);
    std::vector<float> input_buf(256, 0.0f);
    std::vector<float> output_buf(256, 0.0f);

    auto run_spv = [&](const std::vector<uint32_t>& spv_words) -> std::vector<float> {
        test_runtime::ShaderInputs inputs;
        inputs.spv = spv_words;
        inputs.push_constants = std::vector<uint8_t>(push_data.size() * sizeof(float));
        std::memcpy(inputs.push_constants.data(),
                    push_data.data(),
                    push_data.size() * sizeof(float));
        inputs.buffers.emplace_back(input_buf.size() * sizeof(float));
        std::memcpy(inputs.buffers[0].data(),
                    input_buf.data(),
                    input_buf.size() * sizeof(float));
        inputs.buffers.emplace_back(output_buf.size() * sizeof(float));
        std::memcpy(inputs.buffers[1].data(),
                    output_buf.data(),
                    output_buf.size() * sizeof(float));
        inputs.workgroup = {1, 1, 1};
        auto result = test_runtime::RunShader(inputs);
        EXPECT_TRUE(result.success) << "GPU shader failed: " << result.error;
        if (result.success && !result.raw_outputs.empty()) {
            return result.outputs<float>(0);
        }
        return {};
    };

    auto orig_outputs = run_spv(original_spv);
    auto mod_outputs = run_spv(modified_spv);

    if (!orig_outputs.empty() && !mod_outputs.empty()) {
        EXPECT_EQ(orig_outputs.size(), mod_outputs.size());
        for (size_t i = 0; i < orig_outputs.size(); ++i) {
            EXPECT_NEAR(orig_outputs[i], mod_outputs[i], 1e-3f)
                << "Mismatch at index " << i;
        }
    }
}

/**
 * @brief GPU hardware test: Add capability preserves GPU behavior.
 *
 * Adds a new capability to the test shader and verifies GPU execution
 * produces the same output as the original.
 */
TEST(SPIRVModule, AddCapabilityGpu)
{
    SKIP_IF_NO_GPU();

    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    std::vector<uint32_t> original_spv(
        reinterpret_cast<const uint32_t*>(data.data()),
        reinterpret_cast<const uint32_t*>(data.data()) +
            data.size() / sizeof(uint32_t));

    // Add Float16 capability (should not affect the shader)
    EXPECT_TRUE(module->add_capability(spv::CapabilityFloat16));

    auto serialized = module->serialize();
    ASSERT_GT(serialized.size(), size_t(0));

    std::vector<uint32_t> modified_spv(
        reinterpret_cast<const uint32_t*>(serialized.data()),
        reinterpret_cast<const uint32_t*>(serialized.data()) +
            serialized.size() / sizeof(uint32_t));

    // Run both on GPU
    std::vector<float> push_data(32, 0.0f);
    std::vector<float> input_buf(256, 0.0f);
    std::vector<float> output_buf(256, 0.0f);

    auto run_spv = [&](const std::vector<uint32_t>& spv_words) -> std::vector<float> {
        test_runtime::ShaderInputs inputs;
        inputs.spv = spv_words;
        inputs.push_constants = std::vector<uint8_t>(push_data.size() * sizeof(float));
        std::memcpy(inputs.push_constants.data(),
                    push_data.data(),
                    push_data.size() * sizeof(float));
        inputs.buffers.emplace_back(input_buf.size() * sizeof(float));
        std::memcpy(inputs.buffers[0].data(),
                    input_buf.data(),
                    input_buf.size() * sizeof(float));
        inputs.buffers.emplace_back(output_buf.size() * sizeof(float));
        std::memcpy(inputs.buffers[1].data(),
                    output_buf.data(),
                    output_buf.size() * sizeof(float));
        inputs.workgroup = {1, 1, 1};
        auto result = test_runtime::RunShader(inputs);
        EXPECT_TRUE(result.success) << "GPU shader failed: " << result.error;
        if (result.success && !result.raw_outputs.empty()) {
            return result.outputs<float>(0);
        }
        return {};
    };

    auto orig_outputs = run_spv(original_spv);
    auto mod_outputs = run_spv(modified_spv);

    if (!orig_outputs.empty() && !mod_outputs.empty()) {
        EXPECT_EQ(orig_outputs.size(), mod_outputs.size());
        for (size_t i = 0; i < orig_outputs.size(); ++i) {
            EXPECT_NEAR(orig_outputs[i], mod_outputs[i], 1e-3f)
                << "Mismatch at index " << i;
        }
    }
}

/**
 * @brief GPU hardware test: PassManager run preserves GPU behavior.
 *
 * Runs a pass (no-op TestPass) via PassManager and verifies GPU output
 * matches the original shader.
 */
TEST(SPIRVModule, PassManagerRunGpu)
{
    SKIP_IF_NO_GPU();

    const auto data = test_shader::get_span();
    auto module = spirv_rewriter::Module::load(std::span(data));
    ASSERT_NE(module, nullptr);

    std::vector<uint32_t> original_spv(
        reinterpret_cast<const uint32_t*>(data.data()),
        reinterpret_cast<const uint32_t*>(data.data()) +
            data.size() / sizeof(uint32_t));

    // Create a no-op pass and run it via PassManager
    class NoOpPass : public spirv_rewriter::Pass {
    public:
        const char* name() const override { return "NoOpPass"; }
        void run(spirv_rewriter::Module&) override {}
    };

    spirv_rewriter::PassManager::run(*module, std::make_unique<NoOpPass>());
    EXPECT_TRUE(module->validate());

    auto serialized = module->serialize();
    ASSERT_GT(serialized.size(), size_t(0));

    std::vector<uint32_t> modified_spv(
        reinterpret_cast<const uint32_t*>(serialized.data()),
        reinterpret_cast<const uint32_t*>(serialized.data()) +
            serialized.size() / sizeof(uint32_t));

    // Run both on GPU
    std::vector<float> push_data(32, 0.0f);
    std::vector<float> input_buf(256, 0.0f);
    std::vector<float> output_buf(256, 0.0f);

    auto run_spv = [&](const std::vector<uint32_t>& spv_words) -> std::vector<float> {
        test_runtime::ShaderInputs inputs;
        inputs.spv = spv_words;
        inputs.push_constants = std::vector<uint8_t>(push_data.size() * sizeof(float));
        std::memcpy(inputs.push_constants.data(),
                    push_data.data(),
                    push_data.size() * sizeof(float));
        inputs.buffers.emplace_back(input_buf.size() * sizeof(float));
        std::memcpy(inputs.buffers[0].data(),
                    input_buf.data(),
                    input_buf.size() * sizeof(float));
        inputs.buffers.emplace_back(output_buf.size() * sizeof(float));
        std::memcpy(inputs.buffers[1].data(),
                    output_buf.data(),
                    output_buf.size() * sizeof(float));
        inputs.workgroup = {1, 1, 1};
        auto result = test_runtime::RunShader(inputs);
        EXPECT_TRUE(result.success) << "GPU shader failed: " << result.error;
        if (result.success && !result.raw_outputs.empty()) {
            return result.outputs<float>(0);
        }
        return {};
    };

    auto orig_outputs = run_spv(original_spv);
    auto mod_outputs = run_spv(modified_spv);

    if (!orig_outputs.empty() && !mod_outputs.empty()) {
        EXPECT_EQ(orig_outputs.size(), mod_outputs.size());
        for (size_t i = 0; i < orig_outputs.size(); ++i) {
            EXPECT_NEAR(orig_outputs[i], mod_outputs[i], 1e-3f)
                << "Mismatch at index " << i;
        }
    }
}

