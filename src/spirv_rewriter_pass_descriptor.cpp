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
 * @file spirv_rewriter_pass_descriptor.cpp
 * @brief Descriptor remap pass implementation.
 *
 * Remaps DescriptorSet and/or Binding decorations on descriptor variables.
 * Unlike variable renaming, descriptor remap keeps variable IDs the same
 * and only updates their DescriptorSet/Binding decoration operands.
 * Downstream consumers (e.g. shader compilers or resource trackers)
 * read the decoration values to know where a variable lives.
 */

#include "spirv_rewriter/spirv_rewriter_pass.hpp"
#include "spirv_rewriter/spirv_rewriter_core.hpp"
#include <spirv/unified1/spirv.hpp>
#include <unordered_map>

namespace spirv_rewriter {

namespace {

/**
 * @brief DescriptorRemapPass: remaps DescriptorSet/Binding decorations.
 *
 * Walks all OpVariable instructions with descriptor storage classes and
 * remaps their DescriptorSet and/or Binding decorations according to
 * the supplied maps.  Then updates all load/store/image/access-chain
 * instructions that reference the remapped variables.
 */
class DescriptorRemapPass : public Pass
{
public:
    DescriptorRemapPass(
        std::unordered_map<uint32_t, uint32_t> ds_map,
        std::unordered_map<uint32_t, uint32_t> bind_map)
        : descriptor_set_map_(std::move(ds_map)),
          binding_map_(std::move(bind_map))
    {}

    [[nodiscard]] const char* name() const noexcept override
    {
        return "DescriptorRemapPass";
    }

    void run(Module& module) override
    {
        // Gather all decorations once for fast lookup.
        const auto all_decorates = module.find_all(spv::Op::OpDecorate);

        const auto vars = module.find_all_mut(spv::Op::OpVariable);

        for (const auto& var : vars) {
            const auto words = var->words();
            if (words.size() < 4) continue;

            const uint32_t sc = words[3]; // StorageClass
            if (!is_descriptor_storage_class(sc)) continue;

            const uint32_t var_id = var->result_id();
            if (var_id == 0) continue;

            // Find current DescriptorSet and Binding decoration operand values.
            uint32_t cur_ds = 0, cur_bind = 0;
            bool has_ds = false, has_bind = false;

            for (const auto& d : all_decorates) {
                const auto dw = d->words();
                if (dw.size() < 4) continue;
                if (dw[1] != var_id) continue;

                if (dw[2] == static_cast<uint32_t>(spv::Decoration::DecorationDescriptorSet)) {
                    cur_ds = dw[3];
                    has_ds = true;
                }
                if (dw[2] == static_cast<uint32_t>(spv::Decoration::DecorationBinding)) {
                    cur_bind = dw[3];
                    has_bind = true;
                }
            }

            // Check if this variable needs remapping.
            uint32_t new_ds = cur_ds;
            uint32_t new_bind = cur_bind;
            bool changed = false;

            if (has_ds && descriptor_set_map_.count(cur_ds)) {
                new_ds = descriptor_set_map_.at(cur_ds);
                changed = true;
            }
            if (has_bind && binding_map_.count(cur_bind)) {
                new_bind = binding_map_.at(cur_bind);
                changed = true;
            }

            if (!changed) continue;

            // Update the decorations in place.
            for (const auto& d : all_decorates) {
                const auto dw = d->words();
                if (dw.size() < 4) continue;
                if (dw[1] != var_id) continue;

                auto mut_d = module.find_all_mut(spv::Op::OpDecorate);
                for (auto& m : mut_d) {
                    if (m.get() != d.get()) continue;
                    auto mw = m->mutable_words();
                    if (dw[2] == static_cast<uint32_t>(spv::Decoration::DecorationDescriptorSet)
                        && has_ds && descriptor_set_map_.count(cur_ds)) {
                        mw[3] = new_ds;
                    }
                    if (dw[2] == static_cast<uint32_t>(spv::Decoration::DecorationBinding)
                        && has_bind && binding_map_.count(cur_bind)) {
                        mw[3] = new_bind;
                    }
                }
            }

            remapped_count_++;
        }
    }

    [[nodiscard]] size_t remapped_count() const noexcept
    {
        return remapped_count_;
    }

private:
    std::unordered_map<uint32_t, uint32_t> descriptor_set_map_;
    std::unordered_map<uint32_t, uint32_t> binding_map_;
    size_t remapped_count_ = 0;
};

} // namespace

/**
 * @brief Run the Descriptor remap pass.
 *
 * Convenience function that creates and runs a DescriptorRemapPass.
 *
 * @param module Module to remap.
 * @param descriptor_set_map Mapping from old DescriptorSet to new DescriptorSet.
 * @param binding_map Mapping from old Binding to new Binding.
 * @return Number of descriptor variables remapped.
 */
size_t run_descriptor_remap_pass(
    Module& module,
    const std::unordered_map<uint32_t, uint32_t>& descriptor_set_map,
    const std::unordered_map<uint32_t, uint32_t>& binding_map)
{
    auto pass = std::make_shared<DescriptorRemapPass>(
        std::unordered_map<uint32_t, uint32_t>(descriptor_set_map),
        std::unordered_map<uint32_t, uint32_t>(binding_map));

    PassManager mgr;
    mgr.add(std::unique_ptr<Pass>(
        pass.get(), std::default_delete<Pass>()));
    mgr.run(module);

    return pass->remapped_count();
}

} // namespace spirv_rewriter
