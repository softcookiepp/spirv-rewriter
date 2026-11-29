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
 * @file spirv_rewriter_id_remapper.hpp
 * @brief Remap all SPIR-V ID references after variable remapping.
 *
 * When remappers like DescriptorSetRemapper or ImageSamplerRemapper create new
 * variables with different IDs, all instructions that reference the old variable
 * IDs must be updated. This remapper walks every instruction and replaces
 * operands (and cached result_id/type_id) using the provided ID mapping.
 *
 * It also resolves transitive remappings (e.g. 10→20, 20→30 → all 10s and 20s
 * become 30) and updates the module's id_map_ and bound_ accordingly.
 *
 * Usage:
 * @code
 * DescriptorSetRemapper ds_remapper(*module);
 * ds_remapper.map_set(0, 1);
 * ds_remapper.apply();
 *
 * ImageSamplerRemapper img_remapper(*module);
 * img_remapper.apply();
 *
 * IdRemapper id_remapper(*module, img_remapper.var_remap());
 * id_remapper.apply();  // remap all ID references, update id_map
 *
 * // Finally update OpEntryPoint interface operands
 * EntryPointRemapper ep_remapper(*module);
 * ep_remapper.set_var_remap(img_remapper.var_remap());
 * ep_remapper.apply();
 * @endcode
 */

#ifndef SPIRV_REWRITER_ID_REMAPPER_HPP
#define SPIRV_REWRITER_ID_REMAPPER_HPP

#include <cstdint>
#include <map>
#include <set>
#include <vector>

#include "spirv_rewriter/spirv_rewriter_core.hpp"

namespace spirv_rewriter {

/**
 * @brief Remap all SPIR-V ID references after variable remapping.
 *
 * After variable remapping creates new variables with new IDs, this class
 * walks all instructions and replaces operands, cached result_id/type_id,
 * and the module's id_map_ to reflect the new IDs.
 */
class IdRemapper {
public:
    /**
     * @brief Construct an IdRemapper for the given module.
     * @param module The SPIR-V module to operate on.
     * @param var_remap Mapping of old variable ID → new variable ID.
     */
    IdRemapper(Module& module,
               const std::map<uint32_t, uint32_t>& var_remap) noexcept;

    /**
     * @brief Apply ID remapping to all instructions in the module.
     *
     * For each old_id → new_id pair in the remap table:
     * 1. Resolve transitive chains (e.g. 10→20, 20→30 → both become 30)
     * 2. Walk all instructions, remapping operands, result_id_, and type_id_
     * 3. Update id_map_ entries (swap instructions when needed)
     * 4. Update the module's bound_
     *
     * @return Number of instructions that were modified.
     */
    size_t apply() noexcept;

    /**
     * @brief Get the final resolved ID mapping after transitive resolution.
     * @return Reference to the resolved map.
     */
    const std::map<uint32_t, uint32_t>& resolved_map() const noexcept {
        return resolved_map_;
    }

private:
    Module& module_;
    // Input mapping: old_id → new_id
    std::map<uint32_t, uint32_t> var_remap_;
    // After resolve_transitive: old_id → final_target_id
    std::map<uint32_t, uint32_t> resolved_map_;
    // Set of IDs that are targets (new IDs) in the resolved map
    std::set<uint32_t> target_ids_;
};

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_ID_REMAPPER_HPP