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
 * @file spirv_rewriter_entry_point_remapper.hpp
 * @brief Remap entry point interface IDs after variable ID changes.
 *
 * When variable IDs change (e.g. DescriptorSetRemapper + ImageSamplerRemapper
 * create new variables with new IDs), OpEntryPoint instructions must be updated
 * so their interface operand list references the new IDs instead of the old.
 *
 * Usage:
 * @code
 * DescriptorSetRemapper ds_remapper(*module);
 * ds_remapper.map_set(0, 1);
 * ds_remapper.apply();
 *
 * ImageSamplerRemapper img_remapper(*module, ds_remapper.set_mapping_,
 *                                    ds_remapper.type_mapping_);
 * img_remapper.apply();
 *
 * EntryPointRemapper ep_remapper(*module);
 * ep_remapper.apply();  // updates OpEntryPoint interface IDs
 * @endcode
 */

#ifndef SPIRV_REWRITER_ENTRY_POINT_REMAPPER_HPP
#define SPIRV_REWRITER_ENTRY_POINT_REMAPPER_HPP

#include <algorithm>
#include <cstdint>
#include <map>
#include <set>
#include <spirv/unified1/spirv.hpp>

// Bring in core Module and Instruction definitions
namespace spirv_rewriter {

#include "spirv_rewriter/spirv_rewriter_core.hpp"

/**
 * @brief Remap OpEntryPoint interface operand IDs after variable remapping.
 *
 * After DescriptorSetRemapper and/or ImageSamplerRemapper change variable IDs,
 * this class walks all OpEntryPoint instructions and updates any interface
 * operand that appears in the provided ID mapping.
 */
class EntryPointRemapper {
public:
    /**
     * @brief Construct an EntryPointRemapper for the given module.
     * @param module The SPIR-V module to operate on.
     */
    explicit EntryPointRemapper(Module& module) noexcept;

    /**
     * @brief Set the variable ID remapping map.
     *
     * This map is typically built by DescriptorSetRemapper and
     * ImageSamplerRemapper and shared here so the entry point updates use
     * the same remappings.
     *
     * @param var_remap Mapping of old variable ID → new variable ID.
     */
    void set_var_remap(const std::map<uint32_t, uint32_t>& var_remap) noexcept;

    /**
     * @brief Apply the entry point ID updates.
     *
     * Iterates all OpEntryPoint instructions and replaces any interface
     * operand ID that appears in @c var_remap_ with the mapped new ID.
     * Also updates the module's bound if a new ID is higher than the old bound.
     */
    void apply() noexcept;

    /**
     * @brief Expose the remap map for sharing with ImageSamplerRemapper.
     * @return Reference to the current variable ID remapping map.
     */
    const std::map<uint32_t, uint32_t>& var_remap() const noexcept {
        return var_remap_;
    }

private:
    Module& module_;
    std::map<uint32_t, uint32_t> var_remap_;
};

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_ENTRY_POINT_REMAPPER_HPP
