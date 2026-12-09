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
 * @file spirv_rewriter_pass_descriptor.hpp
 * @brief Run the Descriptor remap pass: bulk update DescriptorSet/Binding.
 *
 * This pass walks all descriptor variables (Uniform, StorageBuffer,
 * UniformConstant, AtomicCounter, Image, PushConstant, PhysicalStorageBuffer)
 * and remaps their DescriptorSet and/or Binding decorations according to the
 * supplied mappings.
 *
 * After updating the decorations, the pass also walks all OpLoad, OpStore,
 * OpImageRead, OpImageWrite, OpImageSampleExplicitLod, OpImageFetch,
 * OpImageGather, OpImageDrefGather, OpSampledImage, OpAccessChain, and
 * OpPtrAccessChain instructions that reference the remapped variables,
 * updating their pointer operands to point to the remapped variables.
 *
 * Usage:
 * @code
 * auto module = spirv_rewriter::load("shader.spv");
 *
 * std::unordered_map<uint32_t, uint32_t> ds_map = {{0, 1}, {1, 3}};
 * std::unordered_map<uint32_t, uint32_t> bind_map = {{0, 5}};
 *
 * spirv_rewriter::run_descriptor_remap_pass(*module, ds_map, bind_map);
 * module->save("remapped.spv");
 * @endcode
 */

#ifndef SPIRV_REWRITER_PASS_DESCRIPTOR_HPP
#define SPIRV_REWRITER_PASS_DESCRIPTOR_HPP

#include <cstdint>
#include <unordered_map>
#include <span>

namespace spirv_rewriter {

class Module;

/**
 * @brief Remap descriptor set and binding numbers on descriptor variables.
 *
 * Walks all OpVariable instructions with descriptor storage classes and
 * remaps their DescriptorSet and/or Binding decorations according to
 * @p descriptor_set_map and @p binding_map.  Then updates all OpLoad,
 * OpStore, OpImageRead, OpImageWrite, OpImageSampleExplicitLod,
 * OpImageFetch, OpImageGather, OpImageDrefGather, OpSampledImage,
 * OpAccessChain, and OpPtrAccessChain operands that reference the
 * remapped variables.
 *
 * @param module The module to remap.
 * @param descriptor_set_map Mapping from old DescriptorSet to new DescriptorSet.
 * @param binding_map Mapping from old Binding to new Binding.
 * @return Number of descriptor variables remapped.
 */
size_t run_descriptor_remap_pass(
    Module& module,
    const std::unordered_map<uint32_t, uint32_t>& descriptor_set_map,
    const std::unordered_map<uint32_t, uint32_t>& binding_map);

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_PASS_DESCRIPTOR_HPP
