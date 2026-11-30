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
 * @file spirv_rewriter_descriptor_set_remapper.hpp
 * @brief Remap descriptor set/binding numbers in a SPIR-V module.
 *
 * Walks all OpVariable instructions, finds their DescriptorSet/Binding
 * decorations, and remaps them according to the configured mappings.
 * Creates new OpTypePointer instructions for remapped sets and duplicates
 * variables so that ImageSamplerRemapper can find both old and new descriptors.
 *
 * Usage:
 * @code
 * auto module = spirv_rewriter::load("shader.spv");
 * DescriptorSetRemapper remapper(*module);
 * remapper.map_set(0, 1);                        // remap set 0 -> set 1
 * remapper.map_descriptor(spv::OpTypeSampledImage, 2, 3);
 *                                                   // only sampled images
 * remapper.apply();
 * module->save("remapped.spv");
 * @endcode
 */

#ifndef SPIRV_REWRITER_DESCRIPTOR_SET_REMAPPER_HPP
#define SPIRV_REWRITER_DESCRIPTOR_SET_REMAPPER_HPP

#include <algorithm>
#include <cstdint>
#include <map>
#include <set>
#include <span>
#include <spirv/unified1/spirv.hpp>
#include <utility>
#include <vector>

// Bring in core Module and Instruction definitions
namespace spirv_rewriter {

#include "spirv_rewriter/spirv_rewriter_core.hpp"

// ── DescriptorSetRemapper ─────────────────────────────────────────────────

/**
 * @brief Remap descriptor set/binding numbers in a SPIR-V module.
 *
 * This remapper handles three concerns:
 * 1. Updating DescriptorSet/Binding decorations on OpVariable instructions.
 * 2. Creating new OpTypePointer instructions for remapped descriptor sets.
 * 3. Duplicating variables that use those type pointers, so that
 *    ImageSamplerRemapper can find both old and new descriptors.
 *
 * The three-phase apply() method:
 * - Phase 1: Scan OpVariables, collect by type pointer, update decorations.
 * - Phase 2: Create new OpTypePointer instructions for each remapped set.
 * - Phase 3: Duplicate variables using new type pointers with new set IDs.
 */
class DescriptorSetRemapper {
public:
    /// Construct a remapper for the given module.
    explicit DescriptorSetRemapper(Module& module) noexcept;

    /// Remap all descriptor sets: old_set → new_set.
    void map_set(uint32_t old_set, uint32_t new_set) noexcept;

    /// Remap a specific descriptor type: opcode of the type instruction → old_set → new_set.
    void map_descriptor(uint32_t type_opcode, uint32_t old_set,
                        uint32_t new_set) noexcept;

    /// Apply all configured mappings to the module.
    void apply() noexcept;

    /// Look up the mapped new set number for an opcode/set pair.
    /// Checks type_mapping_ first (for type-specific overrides), then set_mapping_.
    /// Returns new_set if a mapping exists, otherwise returns old_set unchanged.
    static uint32_t find_mapped_set(const std::map<uint32_t, std::map<uint32_t, std::map<uint32_t, uint32_t>>>& type_mapping,
                                    const std::map<uint32_t, std::map<uint32_t, uint32_t>>& set_mapping,
                                    uint32_t type_opcode,
                                    uint32_t old_set) noexcept;

    // Exposed for ImageSamplerRemapper to read mappings.
    std::map<uint32_t, std::map<uint32_t, uint32_t>> set_mapping_;
    std::map<uint32_t, std::map<uint32_t, std::map<uint32_t, uint32_t>>> type_mapping_;
    // Variable ID remapping (old → new), exposed for ImageSamplerRemapper.
    std::map<uint32_t, uint32_t> var_remap_;

    Module& module_;

private:
    /// Remap a single variable's DescriptorSet decoration.
    void remap_variable_set(Instruction& var_inst, uint32_t new_set_num);

    /// Remap a single variable's Binding decoration.
    void remap_variable_binding(Instruction& var_inst,
                                const std::span<const uint32_t>& old_bind);

    /// Create a new OpTypePointer instruction based on an existing one.
    uint32_t create_type_pointer(uint32_t ptr_id, uint32_t new_set_num);

    /// Find if an existing type pointer serves a given descriptor set.
    /// Only considers original type pointers from vars_by_type.
    uint32_t find_existing_type_pointer(uint32_t new_set_num,
                                         uint32_t type_opcode,
                                         const std::vector<uint32_t>& var_ids,
                                         const std::set<uint32_t>& orig_tp_ids) const;

    /// Find the descriptor set for a variable.
    uint32_t find_variable_set(uint32_t var_id) const;

    /// Find the type opcode for a variable.
    spv::Op find_variable_type(uint32_t var_id) const;

    /// Create a new OpVariable instruction based on an existing one.
    uint32_t create_variable(Instruction& var_inst, uint32_t new_type_id,
                             uint32_t new_set_num,
                             const std::span<const uint32_t>& old_bind);

    /// Look up the mapped new set number for an opcode/set pair.
    /// Convenience overload that uses this remapper's own mappings.
    uint32_t find_mapped_set(uint32_t type_opcode, uint32_t old_set) const noexcept;
};

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_DESCRIPTOR_SET_REMAPPER_HPP
