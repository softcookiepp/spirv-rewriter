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
#include "spirv_rewriter/spirv_rewriter_entry_point_remapper.hpp"

#include <algorithm>

namespace spirv_rewriter {

// ── EntryPointRemapper ────────────────────────────────────────────────────

EntryPointRemapper::EntryPointRemapper(Module& module) noexcept
    : module_(module) {}

void EntryPointRemapper::set_var_remap(const std::map<uint32_t, uint32_t>& var_remap) noexcept {
    var_remap_ = var_remap;
}

void EntryPointRemapper::apply() noexcept {
    if (var_remap_.empty()) return;

    // Walk all OpEntryPoint instructions and update interface operands.
    for (auto& inst : module_) {
        if (inst->opcode() != spv::Op::OpEntryPoint) continue;

        // OpEntryPoint format:
        //   [0] = word_count
        //   [1] = execution_model (spv::ExecutionModel)
        //   [2] = entry_point_name (result_id, name string)
        //   [3..n] = interface IDs (variable IDs referenced by this entry point)
        const uint32_t word_count = inst->word_count();
        if (word_count < 4) continue; // need at least execution model + name

        bool modified = false;

        // Iterate over interface operands (words 3 through word_count-1).
        for (uint32_t i = 3; i < word_count; ++i) {
            uint32_t id = inst->words()[i];
            if (auto it = var_remap_.find(id); it != var_remap_.end()) {
                module_.replace_operand(*inst, i - 2, it->second);
                modified = true;
            }
        }

        // If any ID was remapped to a value higher than the current bound,
        // update the bound.
        if (modified) {
            for (uint32_t i = 3; i < word_count; ++i) {
                uint32_t id = inst->words()[i];
                if (id >= module_.bound()) {
                    module_.bound_ = id + 1;
                }
            }
        }
    }
}

} // namespace spirv_rewriter
