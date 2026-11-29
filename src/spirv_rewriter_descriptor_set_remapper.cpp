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

#include "spirv_rewriter/spirv_rewriter_descriptor_set_remapper.hpp"

#include <algorithm>
#include <cstring>
#include <functional>
#include <iostream>
#include <set>
#include <spirv-tools/libspirv.h>

namespace spirv_rewriter {

DescriptorSetRemapper::DescriptorSetRemapper(Module& module) noexcept
    : module_(module) {}

void DescriptorSetRemapper::map_set(const uint32_t old_set,
                                    const uint32_t new_set) noexcept {
    set_mapping_[old_set][old_set] = new_set;
}

void DescriptorSetRemapper::map_descriptor(const uint32_t type_opcode,
                                            const uint32_t old_set,
                                            const uint32_t new_set) noexcept {
    type_mapping_[type_opcode][old_set][old_set] = new_set;
}

// ── Helpers ──────────────────────────────────────────────────────────────────

uint32_t DescriptorSetRemapper::find_variable_set(const uint32_t var_id) const {
    const auto ds_decor = module_.find_decoration(var_id, spv::DecorationDescriptorSet);
    if (ds_decor.empty()) return 0;
    return ds_decor[0];
}

spv::Op DescriptorSetRemapper::find_variable_type(const uint32_t var_id) const {
    auto var_inst = module_.find_by_id(var_id);
    if (!var_inst || var_inst->type_id() == 0) return spv::Op::OpNop;

    // The variable's type_id points to an OpTypePointer.
    // Return the OpTypePointer's opcode (32) for lookup in type_mapping_.
    return spv::Op::OpTypePointer;
}

uint32_t DescriptorSetRemapper::find_existing_type_pointer(
    const uint32_t new_set_num, const uint32_t type_opcode,
    const std::vector<uint32_t>& var_ids,
    const std::set<uint32_t>& orig_tp_ids) const {
    // Build set of variable IDs we care about (those using the current type pointer)
    std::set<uint32_t> var_set(var_ids.begin(), var_ids.end());

    // Get the storage class and pointee type from the first original type pointer (via its variable)
    const auto orig_var = module_.find_by_id(var_ids.front());
    if (!orig_var || orig_var->type_id() == 0) return 0;
    const auto orig_ptr = module_.find_by_id(orig_var->type_id());
    if (!orig_ptr) return 0;
    const auto orig_sc_op = std::find_if(
        orig_ptr->operands().begin(), orig_ptr->operands().end(),
        [](const Instruction::Operand& op) {
            return op.type == spv_operand_type_t::SPV_OPERAND_TYPE_STORAGE_CLASS;
        });
    if (orig_sc_op == orig_ptr->operands().end()) return 0;
    const uint32_t orig_sc = orig_ptr->words()[orig_sc_op->offset];

    // Get pointee type from the type pointer (third operand word)
    const uint32_t orig_pointee = orig_ptr->words()[2];

    for (const auto& inst : module_) {
        // Only consider original type pointers (skip newly-created ones)
        if (orig_tp_ids.find(inst->result_id()) == orig_tp_ids.end()) continue;
        if (inst->opcode() != spv::Op::OpTypePointer) continue;

        // Check storage class matches
        const auto sc_op = std::find_if(
            inst->operands().begin(), inst->operands().end(),
            [](const Instruction::Operand& op) {
                return op.type == spv_operand_type_t::SPV_OPERAND_TYPE_STORAGE_CLASS;
            });
        if (sc_op == inst->operands().end()) continue;
        if (inst->words()[sc_op->offset] != orig_sc) continue;

        // Check pointee type matches
        if (inst->words()[2] != orig_pointee) continue;

        // Check if a variable using this type pointer has the new set
        for (const auto& var : module_) {
            if (var->opcode() != spv::Op::OpVariable) continue;
            if (var->type_id() != inst->result_id()) continue;
            if (var_set.find(var->result_id()) == var_set.end()) continue;
            const auto ds = module_.find_decoration(var->result_id(),
                                                     spv::DecorationDescriptorSet);
            if (!ds.empty() && ds[0] == new_set_num) {
                return inst->result_id();
            }
        }
    }
    return 0;
}

uint32_t DescriptorSetRemapper::create_type_pointer(const uint32_t ptr_id,
                                                     const uint32_t new_set_num) {
    const auto inst = module_.find_by_id(ptr_id);
    if (!inst) return 0;

    // Find next available ID
    uint32_t new_ptr_id = module_.bound_;
    while (new_ptr_id < module_.id_map_.size() &&
           module_.id_map_[new_ptr_id] >= 0) {
        ++new_ptr_id;
    }
    module_.bound_ = new_ptr_id + 1;
    if (new_ptr_id >= module_.id_map_.size()) {
        module_.id_map_.resize(new_ptr_id + 1, -1);
    }

    // Copy the original type pointer instruction
    auto new_inst =
        std::unique_ptr<Instruction>(new Instruction(inst->word_count()));
    std::memcpy(new_inst->words_.data(), inst->words_.data(),
                inst->words_.size() * sizeof(uint32_t));
    new_inst->result_id_ = new_ptr_id;
    new_inst->words_[1] = new_ptr_id;
    new_inst->type_id_ = inst->type_id();

    // Find original instruction and insert after it
    const auto old_idx = static_cast<int32_t>(std::distance(
        module_.instructions_.begin(),
        std::find_if(module_.instructions_.begin(), module_.instructions_.end(),
                     [&ptr_id](const auto& p) {
                         return p->result_id() == ptr_id;
                     })));

    auto insert_pos = module_.instructions_.begin() + (old_idx + 1);
    module_.instructions_.insert(insert_pos, std::move(new_inst));
    module_.id_map_[new_ptr_id] = old_idx + 1;

    // Shift all id_map_ entries after insertion point
    for (auto& entry : module_.id_map_) {
        if (entry >= old_idx + 1) {
            ++entry;
        }
    }

    // Add DescriptorSet decoration to the new type pointer
    const std::vector<uint32_t> new_ds{new_set_num};
    module_.add_decoration(new_ptr_id, spv::DecorationDescriptorSet,
                           std::span<const uint32_t>(new_ds));

    return new_ptr_id;
}

void DescriptorSetRemapper::remap_variable_set(Instruction& var_inst,
                                                const uint32_t new_set_num) {
    // Find and update the DescriptorSet decoration
    for (auto& di : module_) {
        if (di->opcode() != spv::Op::OpDecorate) continue;
        if (di->words().size() < 3) continue;
        if (di->words()[1] != var_inst.result_id()) continue;
        if (di->words()[2] != static_cast<uint32_t>(spv::DecorationDescriptorSet))
            continue;
        di->mutable_words()[3] = new_set_num;
        return;
    }
}

void DescriptorSetRemapper::remap_variable_binding(
    Instruction& var_inst, const std::span<const uint32_t>& old_bind) {
    if (old_bind.empty()) return;

    const uint32_t old_bind_num = old_bind[0];
    const uint32_t new_bind_num = static_cast<uint32_t>(old_bind_num + 100);
    if (old_bind_num == new_bind_num) return;

    for (auto& di : module_) {
        if (di->opcode() != spv::Op::OpDecorate) continue;
        if (di->words().size() < 3) continue;
        if (di->words()[1] != var_inst.result_id()) continue;
        if (di->words()[2] != static_cast<uint32_t>(spv::DecorationBinding))
            continue;
        di->mutable_words()[3] = new_bind_num;
        return;
    }
}

uint32_t DescriptorSetRemapper::create_variable(
    Instruction& var_inst, const uint32_t new_type_id,
    const uint32_t new_set_num,
    const std::span<const uint32_t>& old_bind) {
    auto new_var =
        std::unique_ptr<Instruction>(new Instruction(var_inst.word_count()));
    std::memcpy(new_var->words_.data(), var_inst.words_.data(),
                var_inst.words_.size() * sizeof(uint32_t));

    // Find next available ID
    uint32_t new_var_id = module_.bound_;
    while (new_var_id < module_.id_map_.size() &&
           module_.id_map_[new_var_id] >= 0) {
        ++new_var_id;
    }
    new_var->result_id_ = new_var_id;
    new_var->words_[1] = new_var_id;
    new_var->type_id_ = new_type_id;
    module_.bound_ = new_var_id + 1;
    if (new_var_id >= module_.id_map_.size()) {
        module_.id_map_.resize(new_var_id + 1, -1);
    }

    // Append at end
    const auto idx = static_cast<int32_t>(std::distance(
        module_.instructions_.begin(), module_.instructions_.end()));
    module_.instructions_.push_back(std::move(new_var));
    module_.id_map_[new_var_id] = idx;

    // Add DescriptorSet decoration
    const std::vector<uint32_t> ds{new_set_num};
    module_.add_decoration(new_var_id, spv::DecorationDescriptorSet,
                           std::span<const uint32_t>(ds));

    // Add Binding decoration
    if (!old_bind.empty()) {
        module_.add_decoration(new_var_id, spv::DecorationBinding,
                               std::span<const uint32_t>(old_bind));
    }

    return new_var_id;
}

// ── Main apply ───────────────────────────────────────────────────────────────

void DescriptorSetRemapper::apply() noexcept {
    std::cerr << "=== apply() START ===\n";
    // Phase 1: Process all OpVariable instructions.
    // Update DescriptorSet/Binding decorations and collect variables by type
    // pointer.
    std::map<uint32_t, std::vector<uint32_t>> vars_by_type;  // type_ptr_id →
                                                              // [var_ids]
    std::map<uint32_t, spv::Op> type_opcode_by_ptr;  // type_ptr_id →
                                                      // type_opcode

    for (auto& inst : module_) {
        if (inst->opcode() != spv::Op::OpVariable) continue;

        // Storage class is operand at word offset 3 for OpVariable
        const auto& ops = inst->operands();
        uint32_t storage_class = 0;
        for (const auto& op : ops) {
            if (op.type == spv_operand_type_t::SPV_OPERAND_TYPE_STORAGE_CLASS) {
                storage_class = inst->words()[op.offset];
                break;
            }
        }

        // Only remap descriptor variables (UniformConstant, Uniform,
        // StorageBuffer, etc.)
        if (storage_class != spv::StorageClassUniformConstant &&
            storage_class != spv::StorageClassUniform &&
            storage_class != spv::StorageClassStorageBuffer &&
            storage_class != spv::StorageClassInput &&
            storage_class != spv::StorageClassOutput) {
            continue;
        }

        // Determine type opcode from the variable's type
        const spv::Op type_opcode = find_variable_type(inst->result_id());

        // Get DescriptorSet and Binding decorations
        const auto desc_set_decor = module_.find_decoration(
            inst->result_id(), spv::DecorationDescriptorSet);
        const auto bind_decor = module_.find_decoration(
            inst->result_id(), spv::DecorationBinding);
        if (desc_set_decor.empty()) continue;

        const uint32_t old_set_num = desc_set_decor[0];
        uint32_t new_set_num = old_set_num;
        bool mapped = false;

        // Check type-specific mapping first
        if (const auto type_it = type_mapping_.find(type_opcode);
            type_it != type_mapping_.end()) {
            if (const auto set_it = type_it->second.find(old_set_num);
                set_it != type_it->second.end()) {
                for (const auto& [old_set, new_set] : set_it->second) {
                    if (old_set == old_set_num) {
                        new_set_num = new_set;
                        mapped = true;
                        break;
                    }
                }
            }
        }
        if (!mapped) {
            if (const auto set_it = set_mapping_.find(old_set_num);
                set_it != set_mapping_.end()) {
                for (const auto& [old_set, new_set] : set_it->second) {
                    if (old_set == old_set_num) {
                        new_set_num = new_set;
                        mapped = true;
                        break;
                    }
                }
            }
        }
        if (!mapped) continue;  // No mapping for this set

        // Update variable decorations in-place
        remap_variable_set(*inst, new_set_num);
        remap_variable_binding(*inst, bind_decor);

        // Track variable by its type pointer
        if (inst->type_id() > 0) {
            vars_by_type[inst->type_id()].push_back(inst->result_id());
            type_opcode_by_ptr[inst->type_id()] = type_opcode;
        }
    }

    std::cerr << "After Phase 1: vars_by_type size=" << vars_by_type.size() << std::endl;

    // Phase 2: Create new OpTypePointer instructions for each remapped set.
    // We need to ensure: old type pointer has set=old_set,
    // new type pointer has set=new_set. This lets ImageSamplerRemapper
    // find both correctly.
    std::map<uint32_t, uint32_t> old_ptr_to_new_ptr;  // old type_ptr_id → new
                                                       // type_ptr_id
    std::map<uint32_t, uint32_t> type_ptr_old_set;  // type_ptr_id → old_set

    // Collect original type pointer IDs (those in vars_by_type)
    std::set<uint32_t> orig_tp_ids;
    for (const auto& [tp_id, _] : vars_by_type) {
        orig_tp_ids.insert(tp_id);
    }

    // Collect type pointers first, then iterate (module_ may grow)
    std::vector<uint32_t> ptr_ids;
    for (const auto& inst : module_) {
        if (inst->opcode() == spv::Op::OpTypePointer) {
            ptr_ids.push_back(inst->result_id());
        }
    }

    for (const uint32_t ptr_id : ptr_ids) {
        // Only create new type pointers for type pointers used by remapped
        // variables
        const auto vit = vars_by_type.find(ptr_id);
        if (vit == vars_by_type.end()) continue;

        const spv::Op type_opcode =
            type_opcode_by_ptr.contains(ptr_id) ? type_opcode_by_ptr.at(ptr_id)
                                                 : spv::Op::OpNop;

        // Find the ORIGINAL set for this type pointer from its variables.
        // The type pointer may not have its own DescriptorSet decoration,
        // but its variables do.
        uint32_t old_set_num = 0;
        bool found_set = false;
        for (const uint32_t var_id : vit->second) {
            const auto ds_decor = module_.find_decoration(
                var_id, spv::DecorationDescriptorSet);
            if (!ds_decor.empty()) {
                old_set_num = ds_decor[0];
                found_set = true;
                break;
            }
        }
        if (!found_set) continue;

        // Look up mapping for this type opcode and set
        uint32_t new_set_num = old_set_num;
        bool mapped = false;

        if (const auto type_it = type_mapping_.find(
                static_cast<uint32_t>(type_opcode));
            type_it != type_mapping_.end()) {
            if (const auto set_it = type_it->second.find(old_set_num);
                set_it != type_it->second.end()) {
                for (const auto& [old_set, new_set] : set_it->second) {
                    if (old_set == old_set_num) {
                        new_set_num = new_set;
                        mapped = true;
                        break;
                    }
                }
            }
        }
        if (!mapped) {
            if (const auto set_it = set_mapping_.find(old_set_num);
                set_it != set_mapping_.end()) {
                for (const auto& [old_set, new_set] : set_it->second) {
                    if (old_set == old_set_num) {
                        new_set_num = new_set;
                        mapped = true;
                        break;
                    }
                }
            }
        }
        if (!mapped) continue;

        // Check if we already created a new type pointer for this set
        // (multiple variables may share the same type pointer)
        if (old_ptr_to_new_ptr.contains(ptr_id)) continue;

        // Check if there's already an existing type pointer with the new set
        const uint32_t existing_new_ptr = find_existing_type_pointer(
            new_set_num, static_cast<uint32_t>(type_opcode), vit->second, orig_tp_ids);

        std::cerr << "  ptr_id=" << ptr_id << " old_set=" << old_set_num
                  << " new_set=" << new_set_num << " existing=" << existing_new_ptr << std::endl;

        if (existing_new_ptr > 0) {
            old_ptr_to_new_ptr[ptr_id] = existing_new_ptr;
            type_ptr_old_set[ptr_id] = old_set_num;
            continue;
        }

        const uint32_t new_ptr_id = create_type_pointer(ptr_id, new_set_num);
        old_ptr_to_new_ptr[ptr_id] = new_ptr_id;
        type_ptr_old_set[ptr_id] = old_set_num;
    }

    // Phase 3: Create duplicate variables using the new type pointers.
    // The new variables have set=new_set_num so ImageSamplerRemapper can match
    // them.
    for (const auto& [old_ptr_id, new_ptr_id] : old_ptr_to_new_ptr) {
        const uint32_t old_set_num = type_ptr_old_set.at(old_ptr_id);

        // Determine new_set_num from the new type pointer's set decoration
        const auto new_ds_decor = module_.find_decoration(
            new_ptr_id, spv::DecorationDescriptorSet);
        const uint32_t new_set_num =
            new_ds_decor.empty() ? old_set_num : new_ds_decor[0];

        for (const uint32_t var_id : vars_by_type.at(old_ptr_id)) {
            const auto var_inst = module_.find_by_id(var_id);
            if (!var_inst) continue;

            const auto bind_decor = module_.find_decoration(
                var_id, spv::DecorationBinding);

            const uint32_t new_var_id = create_variable(
                *var_inst, new_ptr_id, new_set_num, bind_decor);
            var_remap_[var_id] = new_var_id;
        }

        // Copy the Binding decoration from the variable to the new type pointer
        // so ImageSamplerRemapper can match by binding.
        if (auto first_var = module_.find_by_id(vars_by_type.at(old_ptr_id).front())) {
            auto bind_decor = module_.find_decoration(
                first_var->result_id(), spv::DecorationBinding);
            if (!bind_decor.empty()) {
                module_.add_decoration(new_ptr_id, spv::DecorationBinding,
                                       std::span<const uint32_t>(bind_decor));
            }
        }
    }

    // Update the original variable's type_id to use the new type pointer
    for (const auto& [old_ptr_id, new_ptr_id] : old_ptr_to_new_ptr) {
        for (const uint32_t var_id : vars_by_type.at(old_ptr_id)) {
            if (auto var_inst = module_.find_by_id(var_id)) {
                var_inst->set_type_id(new_ptr_id);
            }
        }
    }
}

} // namespace spirv_rewriter
