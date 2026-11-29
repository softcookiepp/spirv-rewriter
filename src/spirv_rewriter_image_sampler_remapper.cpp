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

#include <algorithm>

#include "spirv_rewriter/spirv_rewriter.hpp"
#include "spirv_rewriter/spirv_rewriter_image_sampler_remapper.hpp"

#include <algorithm>

#include <utility>

namespace spirv_rewriter {

// ── ImageSamplerRemapper ─────────────────────────────────────────────────

ImageSamplerRemapper::ImageSamplerRemapper(
    Module& module,
    const std::map<uint32_t, std::map<uint32_t, uint32_t>>& set_mapping,
    const std::map<uint32_t, std::map<uint32_t, std::map<uint32_t, uint32_t>>>& type_mapping) noexcept
    : module_(module), set_mapping_(set_mapping), type_mapping_(type_mapping) {}

void ImageSamplerRemapper::apply() noexcept {
    // Phase 1: Collect old OpTypePointer instructions that have DescriptorSet
    // decorations. These are the type pointers that DescriptorSetRemapper has
    // changed, creating new copies. We build a mapping from old to new
    // type pointers.
    std::map<uint32_t, std::vector<uint32_t>> old_type_ptrs_by_set;
    // For each set number, collect all old OpTypePointer result IDs.
    for (auto& inst : module_) {
        if (inst->opcode() != spv::Op::OpTypePointer) continue;

        auto desc_set = module_.find_decoration(inst->result_id(),
                                               spv::DecorationDescriptorSet);
        if (!desc_set.empty()) {
            old_type_ptrs_by_set[desc_set[0]].push_back(inst->result_id());
        }
    }

    // Phase 2: For each old set, find the new type pointer using the actual
    // set_mapping_/type_mapping_ and build the type pointer remapping.
    for (auto& [old_set, old_ptr_ids] : old_type_ptrs_by_set) {
        uint32_t new_set = old_set;
        bool mapped = false;

        // Check type-specific mapping first (use a dummy opcode to get the set mapping)
        if (auto it = type_mapping_.find(spv::Op::OpTypePointer); it != type_mapping_.end()) {
            if (auto sit = it->second.find(old_set); sit != it->second.end()) {
                for (auto& [k, v] : sit->second) {
                    if (k == old_set) {
                        new_set = v;
                        mapped = true;
                        break;
                    }
                }
            }
        }
        // Fall back to set_mapping_ if no type-specific mapping
        if (!mapped) {
            if (auto it = set_mapping_.find(old_set); it != set_mapping_.end()) {
                for (auto& [k, v] : it->second) {
                    if (k == old_set) {
                        new_set = v;
                        mapped = true;
                        break;
                    }
                }
            }
        }
        if (!mapped) continue;

        for (auto old_id : old_ptr_ids) {
            auto old_inst = module_.find_by_id(old_id);
            if (!old_inst) continue;

            auto storage_class_op = std::find_if(
                old_inst->operands().begin(), old_inst->operands().end(),
                [](const Instruction::Operand& op) {
                    return op.type == spv_operand_type_t::SPV_OPERAND_TYPE_STORAGE_CLASS;
                });

            if (storage_class_op == old_inst->operands().end()) continue;
            uint32_t sc = old_inst->words()[storage_class_op->offset];

            // Find the new OpTypePointer with DescriptorSet = new_set and same storage class
            for (auto& new_inst : module_) {
                if (new_inst->opcode() != spv::Op::OpTypePointer) continue;
                if (new_inst->result_id() == old_id) continue;

                auto new_desc_set = module_.find_decoration(
                    new_inst->result_id(), spv::DecorationDescriptorSet);
                if (new_desc_set.empty() || new_desc_set[0] != new_set) continue;

                auto new_sc_op = std::find_if(
                    new_inst->operands().begin(), new_inst->operands().end(),
                    [](const Instruction::Operand& op) {
                        return op.type == spv_operand_type_t::SPV_OPERAND_TYPE_STORAGE_CLASS;
                    });

                if (new_sc_op == new_inst->operands().end()) continue;
                if (new_inst->words()[new_sc_op->offset] != sc) continue;

                type_ptr_remap_[old_id] = new_inst->result_id();
                break;
            }
        }
    }

    // Phase 3: Build variable remapping from type pointer remapping.
    // For each OpVariable, if its type_id maps to a new type pointer,
    // find the variable that uses the new type pointer.
    for (auto& [old_ptr_id, new_ptr_id] : type_ptr_remap_) {
        auto new_ptr_inst = module_.find_by_id(new_ptr_id);
        if (!new_ptr_inst) continue;

        // Find the variable that uses the new type pointer
        for (auto& var : module_) {
            if (var->opcode() != spv::Op::OpVariable) continue;
            if (var->words()[1] != new_ptr_id) continue;

            // Find the variable that used the old type pointer (same set+binding)
            for (auto& old_var : module_) {
                if (old_var->opcode() != spv::Op::OpVariable) continue;
                if (old_var->words()[1] != old_ptr_id) continue;

                auto old_ds = module_.find_decoration(old_var->result_id(),
                                                      spv::DecorationDescriptorSet);
                auto new_ds = module_.find_decoration(new_ptr_inst->result_id(),
                                                      spv::DecorationDescriptorSet);
                if (old_ds.empty() || new_ds.empty()) continue;
                if (old_ds[0] != new_ds[0]) continue;

                auto old_bind = module_.find_decoration(old_var->result_id(),
                                                        spv::DecorationBinding);
                auto new_bind = module_.find_decoration(new_ptr_inst->result_id(),
                                                        spv::DecorationBinding);
                if (old_bind.empty() || new_bind.empty()) continue;
                if (old_bind[0] != new_bind[0]) continue;

                var_remap_[old_var->result_id()] = var->result_id();
                break;
            }
        }
    }

    // Phase 4: Update all image/sampler instructions.
    for (auto& [opcode, info] : IMAGE_OPERAND_MAP) {
        for (auto& inst : module_) {
            if (inst->opcode() != opcode) continue;
            if (inst->words().size() < 3) continue;

            // Remap descriptor variable operand
            if (info.var_word_idx < static_cast<uint32_t>(inst->words().size())) {
                uint32_t var_id = inst->words()[info.var_word_idx];
                if (auto it = var_remap_.find(var_id); it != var_remap_.end()) {
                    module_.replace_operand(*inst, info.var_word_idx - 2, it->second);
                }
            }

            // Remap sampler operand for OpSampledImage (and similar)
            if (info.sampler_word_idx > 0 &&
                info.sampler_word_idx < static_cast<uint32_t>(inst->words().size())) {
                uint32_t sampler_id = inst->words()[info.sampler_word_idx];
                if (auto it = var_remap_.find(sampler_id); it != var_remap_.end()) {
                    module_.replace_operand(*inst, info.sampler_word_idx - 2, it->second);
                }
            }
        }
    }
}

} // namespace spirv_rewriter
