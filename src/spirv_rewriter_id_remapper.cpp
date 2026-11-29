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
#include <iostream>
#include <utility>

#include "spirv_rewriter/spirv_rewriter_id_remapper.hpp"
#include "spirv_rewriter/spirv_rewriter.hpp"

namespace spirv_rewriter {

// Named constants for SPIR-V opcodes (avoid magic numbers)
namespace {
    constexpr uint32_t kOpVariable = static_cast<uint32_t>(spv::Op::OpVariable);
    constexpr uint32_t kOpTypePointer = static_cast<uint32_t>(spv::Op::OpTypePointer);
    // Debug instruction indices (used for stderr output)
    constexpr int kDebugIdx1 = 28;
    constexpr int kDebugIdx2 = 26;
    constexpr int kDebugIdx3 = 11;
    constexpr int kDebugIdx4 = 16;
    constexpr int kDebugIdx5 = 17;
} // namespace

IdRemapper::IdRemapper(Module& module,
                       const std::map<uint32_t, uint32_t>& var_remap) noexcept
    : module_(module), var_remap_(var_remap) {}

size_t IdRemapper::apply() noexcept {
    // Phase 0: Resolve transitive chains.
    for (const auto& [old_id, new_id] : var_remap_) {
        uint32_t target = new_id;
        auto it = var_remap_.find(new_id);
        while (it != var_remap_.end()) {
            target = it->second;
            it = var_remap_.find(target);
        }
        resolved_map_[old_id] = target;
        target_ids_.insert(target);
    }

    // Phase 1a: Collect all IDs that will be defined (from result_id changes)
    // so we can detect words[1] collisions in Phase 1b.
    std::set<uint32_t> defined_ids;
    for (const auto& inst : module_) {
        if (inst->result_id() > 0) {
            defined_ids.insert(inst->result_id());
        }
        auto rit = resolved_map_.find(inst->result_id_);
        if (rit != resolved_map_.end()) {
            defined_ids.insert(rit->second);
        }
    }
    std::cerr << "Phase 1a complete, defined_ids size=" << defined_ids.size() << std::endl;

    // Phase 1b: Walk all instructions and remap ID references.
    size_t modified_count = 0;
    std::cerr << "Before Phase 1b: index " << kDebugIdx1 << " result_id=" 
              << module_.instructions_[kDebugIdx1]->result_id() << std::endl;
    for (auto& inst : module_) {
        bool modified = false;
        std::span<uint32_t> w = inst->mutable_words();
        const uint32_t orig_result_id = inst->result_id();
        const uint32_t orig_type_id = inst->type_id();

        // Debug: print before changes
        if (inst == module_.instructions_[kDebugIdx2]) {
            std::cerr << "Idx" << kDebugIdx2 << ": result_id=" << inst->result_id() 
                      << " result_id_=" << inst->result_id_
                      << " type_id=" << inst->type_id()
                      << " type_id_=" << inst->type_id_ << std::endl;
        }
        
        // Check all operands for IDs that need remapping
        for (auto& op : inst->operands_) {
            auto rit = resolved_map_.find(op.value);
            if (rit != resolved_map_.end() && rit->second != op.value) {
                inst->mutable_words()[op.offset] = rit->second;
                op.value = rit->second;
                modified = true;
            }
        }

        // Remap cached result_id_ and type_id_
        auto rit_result = resolved_map_.find(inst->result_id_);
        uint32_t new_result_id = inst->result_id_ > 0 && rit_result != resolved_map_.end()
                                    ? rit_result->second
                                    : inst->result_id_;
        if (inst->opcode() == kOpVariable) {
            std::cerr << "Phase1: OpVariable orig_result=" << inst->result_id()
                      << " new_result=" << new_result_id
                      << " type=" << inst->type_id() << std::endl;
        }
        if (inst->opcode() == kOpTypePointer) {
            std::cerr << "Phase1: OpTypePointer orig_result=" << inst->result_id()
                      << " new_result=" << new_result_id
                      << " type=" << inst->type_id() << std::endl;
        }
        // Debug for index kDebugIdx3
        if (inst == module_.instructions_[kDebugIdx3]) {
            std::cerr << "Idx11: result_id_=" << inst->result_id_
                      << " resolved_map_[10]=" << (rit_result != resolved_map_.end() ? rit_result->second : 0)
                      << " new_result_id=" << new_result_id << std::endl;
        }
        if (new_result_id != inst->result_id_) {
            inst->set_result_id(new_result_id);
            modified = true;
        }
        auto rit_type = resolved_map_.find(inst->type_id_);
        uint32_t new_type_id = inst->type_id_ > 0 && rit_type != resolved_map_.end()
                                   ? rit_type->second
                                   : inst->type_id_;
        if (new_type_id != inst->type_id_) {
            inst->set_type_id(new_type_id);
            modified = true;
        }

        // For instructions with result_id > 0, ensure correct layout:
        // words_[1] = result_id. Leave words_[2:] as SPIRV-Tools stored them.
        if (orig_result_id > 0) {
            if (w.size() > 1) {
                w[1] = new_result_id;
            }
        }

        // For result_id=0 instructions, check raw words[1] and words[2]
        if (orig_result_id == 0) {
            if (w.size() > 1) {
                const uint32_t old_w1 = w[1];
                auto rit_w1 = resolved_map_.find(old_w1);
                if (rit_w1 != resolved_map_.end() && rit_w1->second != old_w1) {
                    uint32_t new_w1 = rit_w1->second;
                    if (defined_ids.count(new_w1)) {
                        uint32_t candidate = new_w1 + 1;
                        while (defined_ids.count(candidate)) {
                            candidate++;
                        }
                        new_w1 = candidate;
                    }
                    inst->mutable_words()[1] = new_w1;
                    modified = true;
                }
            }
            if (w.size() > 2) {
                auto rit_w2 = resolved_map_.find(w[2]);
                if (rit_w2 != resolved_map_.end() && rit_w2->second != w[2]) {
                    w[2] = rit_w2->second;
                    modified = true;
                }
            }
        }

        if (modified) {
            ++modified_count;
        }
    }

    // Phase 2: Resolve result_id_ collisions and rebuild id_map_.
    // Debug: print all result_ids after Phase 1b
    std::cerr << "Module size after Phase 1b: " << module_.instructions_.size() << std::endl;
    for (int32_t idx = 0; idx < static_cast<int32_t>(module_.instructions_.size()); ++idx) {
        auto& inst = module_.instructions_[static_cast<size_t>(idx)];
        if (idx == kDebugIdx3 || idx == kDebugIdx4 || idx == kDebugIdx5) {
            std::cerr << "Idx " << idx << ": opcode=" << inst->opcode() 
                      << " cached_rid=" << inst->result_id()
                      << " cached_rid_=" << inst->result_id_
                      << " has_result=" << inst->has_result()
                      << " words[0]=" << inst->words_[0]
                      << " words[1]=" << (inst->words_.size() > 1 ? inst->words_[1] : 0)
                      << std::endl;
        }
    }
    uint32_t max_rid = 0;
    for (const auto& inst : module_) {
        const uint32_t rid = inst->result_id();
        if (rid > max_rid) {
            max_rid = rid;
        }
    }
    uint32_t next_unused = max_rid + 1;
    std::cerr << "Phase2: max_rid=" << max_rid << " next_unused=" << next_unused << std::endl;

    std::map<uint32_t, std::vector<int32_t>> by_rid;
    for (int32_t idx = 0; idx < static_cast<int32_t>(module_.instructions_.size());
         ++idx) {
        const uint32_t rid = module_.instructions_[static_cast<size_t>(idx)]
                                 ->result_id();
        if (rid > 0) {
            by_rid[rid].push_back(idx);
        }
    }
    for (auto& [rid, indices] : by_rid) {
        if (indices.size() <= 1) continue;
        std::cerr << "Phase2: collision at rid=" << rid << ", indices=[";
        for (int i = 0; i < (int)indices.size(); ++i) {
            if (i > 0) std::cerr << ", ";
            std::cerr << indices[i];
        }
        std::cerr << "]" << std::endl;
        for (size_t i = 1; i < indices.size(); ++i) {
            auto& victim = module_.instructions_[static_cast<size_t>(indices[i])];
            const uint32_t old_rid = victim->result_id();
            victim->set_result_id(next_unused);
            victim->has_result_ = true;
            std::span<uint32_t> vw = victim->mutable_words();
            if (vw.size() > 1) {
                vw[1] = next_unused;
            }
            if (victim->opcode() == kOpVariable) {
                std::cerr << "Phase2: OpVariable old_rid=" << old_rid
                          << " new_rid=" << next_unused << std::endl;
            }
            next_unused++;
        }
    }

    // Rebuild id_map_ and bound
    uint32_t new_bound = 0;
    for (const auto& inst : module_) {
        const uint32_t rid = inst->result_id();
        if (rid > new_bound) {
            new_bound = rid;
        }
    }
    module_.id_map_.assign(std::max(module_.id_map_.size(),
                                    static_cast<size_t>(next_unused)),
                           -1);
    module_.bound_ = new_bound + 1;

    for (int32_t idx = 0; idx < static_cast<int32_t>(module_.instructions_.size());
         ++idx) {
        auto& inst = module_.instructions_[static_cast<size_t>(idx)];
        const uint32_t rid = inst->result_id();
        if (rid > 0 && rid < module_.id_map_.size()) {
            module_.id_map_[rid] = idx;
        }
    }

    return modified_count;
}

} // namespace spirv_rewriter
