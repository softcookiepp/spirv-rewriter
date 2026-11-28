// MIT License
//
// Copyright (c) 2024 SPIRV-Rewriter contributors
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and/or modify it under the same terms.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

/**
 * @file spirv_rewriter_image_sampler_remapper.hpp
 * @brief Remap OpImage/OpSampler descriptor instructions in a SPIR-V module.
 *
 * The DescriptorSetRemapper updates DescriptorSet/Binding decorations on
 * OpVariable instructions, but image/sampler operations (OpImage,
 * OpSampledImage, OpImageSample*, OpImageRead, OpImageWrite) reference
 * descriptor variables by their result IDs. When a variable's type pointer
 * changes (e.g., DescriptorSet 0 → 1), the variable ID also changes.
 * This remapper updates all image/sampler instructions to reference the
 * new variable IDs, making descriptor remapping complete and correct.
 *
 * Usage:
 * @code
 * auto module = spirv_rewriter::load("shader.spv");
 * DescriptorSetRemapper ds_remapper(*module);
 * ds_remapper.map_set(0, 1);
 * ds_remapper.apply();
 *
 * ImageSamplerRemapper img_remapper(*module);
 * img_remapper.apply();
 * module->save("remapped.spv");
 * @endcode
 */

#ifndef SPIRV_REWRITER_IMAGE_SAMPLER_REMAPPERS_HPP
#define SPIRV_REWRITER_IMAGE_SAMPLER_REMAPPERS_HPP

#include "spirv_rewriter/spirv_rewriter.hpp"

#include <array>
#include <map>
#include <set>
#include <span>
#include <vector>

// Bring in spv_operand_type_t from SPIRV-Tools
#include <spirv-tools/libspirv.h>

namespace spirv_rewriter {

// ── ImageSamplerRemapper ─────────────────────────────────────────────────

/**
 * @brief Remap image/sampler descriptor instructions after DescriptorSetRemapper.
 *
 * When DescriptorSetRemapper creates new OpTypePointer instructions with
 * remapped DescriptorSet values, the variable IDs change. This remapper
 * walks all image/sampler operations and replaces their variable operand
 * with the new ID from the remapped module.
 *
 * Handles the following instructions:
 *   - OpImage (load from sampled image)
 *   - OpSampledImage (combine image + sampler)
 *   - OpImageSampleExplicitLod (sample with explicit LOD)
 *   - OpImageSample (sample with default LOD)
 *   - OpImageRead (read from storage image)
 *   - OpImageWrite (write to storage image)
 */
class ImageSamplerRemapper {
public:
    /// Construct a remapper for the given module.
    explicit ImageSamplerRemapper(Module& module) noexcept;

    /// Apply all remappings to the module.
    void apply() noexcept;

private:
    /// Image/Sampler opcodes we process.
    static constexpr std::array<spv::Op, 7> IMAGE_OPCODES = {
        spv::Op::OpImage,
        spv::Op::OpSampledImage,
        spv::Op::OpImageSampleExplicitLod,
        spv::Op::OpImageSampleImplicitLod,
        spv::Op::OpImageRead,
        spv::Op::OpImageWrite,
        spv::Op::OpImageQuerySize
    };

    Module& module_;
    // old_type_ptr_id -> new_type_ptr_id (from DescriptorSetRemapper changes)
    std::map<uint32_t, uint32_t> type_ptr_remap_;
    // old_variable_id -> new_variable_id
    std::map<uint32_t, uint32_t> var_remap_;
};

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_IMAGE_SAMPLER_REMAPPERS_HPP
