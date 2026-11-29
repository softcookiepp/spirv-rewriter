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

#include <algorithm>
#include <array>
#include <cstdint>
#include <map>
#include <set>
#include <span>
#include <utility>
#include <vector>

// SPIRV opcodes
#include <spirv/unified1/spirv.hpp>

// Bring in spv_operand_type_t from SPIRV-Tools
#include <spirv-tools/libspirv.h>

// Bring in core Module and Instruction definitions
namespace spirv_rewriter {

#include "spirv_rewriter/spirv_rewriter_core.hpp"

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
 *   - OpImageSampleExplicitLod/ImplicitLod (sample with LOD)
 *   - OpImageSampleDrefExplicitLod/ImplicitLod (sample with depth ref)
 *   - OpImageSparseFetch/Gather/DrefGather (sparse texel access)
 *   - OpImageSparseRead (sparse read without sampler)
 *   - OpImageRead (read from storage image)
 *   - OpImageWrite (write to storage image)
 *   - OpImageQuerySize/SizeLod (query image dimensions)
 *   - OpImageQueryLod (query mipmap level)
 *   - OpImageQueryLevels/QuerySamples (query texture metadata)
 */
class ImageSamplerRemapper {
public:
    /// Construct a remapper for the given module.
    explicit ImageSamplerRemapper(Module& module,
                                  const std::map<uint32_t, std::map<uint32_t, uint32_t>>& set_mapping,
                                  const std::map<uint32_t, std::map<uint32_t, std::map<uint32_t, uint32_t>>>& type_mapping) noexcept;

    /// Apply all remappings to the module.
    void apply() noexcept;

private:
    /// Image/Sampler opcode -> descriptor operand layout.
    struct OperandInfo {
        uint32_t var_word_idx;       // word index of the descriptor variable ID
        uint32_t sampler_word_idx;   // word index of the sampler ID (0 if none)
    };
    static constexpr std::array<std::pair<spv::Op, OperandInfo>, 17> IMAGE_OPERAND_MAP = {{
        // Image opcodes — descriptor variable at word[2]
        {spv::Op::OpImage,                    {2, 0}},
        // OpSampledImage: [type, result, image, sampler] -> image at word[2], sampler at word[3]
        {spv::Op::OpSampledImage,             {2, 3}},
        // Sparse image sampling (sample with LOD) — descriptor at word[2]
        {spv::Op::OpImageSampleExplicitLod,   {2, 0}},
        {spv::Op::OpImageSampleImplicitLod,   {2, 0}},
        {spv::Op::OpImageSampleDrefExplicitLod,{2, 0}},
        {spv::Op::OpImageSampleDrefImplicitLod,{2, 0}},
        // Sparse image fetch/gather/drefGather — Image at word[2] (5+ word layout)
        {spv::Op::OpImageSparseFetch,         {2, 0}},
        {spv::Op::OpImageSparseGather,        {2, 0}},
        {spv::Op::OpImageSparseDrefGather,    {2, 0}},
        // Sparse image read — descriptor at word[2]
        {spv::Op::OpImageSparseRead,          {2, 0}},
        // Storage image read — descriptor at word[2]
        {spv::Op::OpImageRead,               {2, 0}},
        // Storage image write — Image operand at word[1] (no Result Type)
        {spv::Op::OpImageWrite,              {1, 0}},
        // Query size (no LOD) — descriptor at word[2]
        {spv::Op::OpImageQuerySize,          {2, 0}},
        {spv::Op::OpImageQuerySizeLod,       {2, 0}},
        // Query LOD — Image at word[2], Sampler at word[3]
        {spv::Op::OpImageQueryLod,           {2, 3}},
        // Query levels/samples — Image at word[2]
        {spv::Op::OpImageQueryLevels,        {2, 0}},
        {spv::Op::OpImageQuerySamples,       {2, 0}},
    }};

    Module& module_;
    // old_type_ptr_id -> new_type_ptr_id (from DescriptorSetRemapper changes)
    std::map<uint32_t, uint32_t> type_ptr_remap_;
    // old_variable_id -> new_variable_id
    std::map<uint32_t, uint32_t> var_remap_;
    // set -> (old_set -> new_set) mapping from DescriptorSetRemapper
    const std::map<uint32_t, std::map<uint32_t, uint32_t>>& set_mapping_;
    // type_opcode -> set -> (old_set -> new_set) mapping from DescriptorSetRemapper
    const std::map<uint32_t, std::map<uint32_t, std::map<uint32_t, uint32_t>>>& type_mapping_;
};

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_IMAGE_SAMPLER_REMAPPERS_HPP
