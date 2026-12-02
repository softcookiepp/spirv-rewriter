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
 * @file test_shader.h
 * @brief Embedded SPIR-V from tests/test-shader-src/shader.comp.
 *
 * Compiled from GLSL compute shader via glslc:
 *   glslc -O --target-env=vulkan1.3 --target-spv=spv1.5 \
 *       tests/test-shader-src/shader.comp -o test_shader.spv
 *
 * layout(set=0, binding=0) buffer MyBuffer { uint data[]; };
 * Variable: result_id=10, type=OpTypePointer(StorageBuffer), DescriptorSet=0, Binding=0
 */

#include <vector>
#include <cstdint>

namespace test_shader {

/** Returns the SPIR-V binary words as a std::vector<uint32_t>. */
inline std::vector<uint32_t> get()
{
    static constexpr uint32_t data[] = {
        0x07230203u, 0x00010500u, 0x000D000Bu, 0x00000010u,
        0x00000000u, 0x00020011u, 0x00000001u, 0x0006000Bu,
        0x00000001u, 0x4C534C47u, 0x6474732Eu, 0x3035342Eu,
        0x00000000u, 0x0003000Eu, 0x00000000u, 0x00000001u,
        0x0006000Fu, 0x00000005u, 0x00000004u, 0x6E69616Du,
        0x00000000u, 0x0000000Au, 0x00060010u, 0x00000004u,
        0x00000011u, 0x00000001u, 0x00000001u, 0x00000001u,
        0x00040047u, 0x00000007u, 0x00000006u, 0x00000004u,
        0x00050048u, 0x00000008u, 0x00000000u, 0x00000023u,
        0x00000000u, 0x00030047u, 0x00000008u, 0x00000002u,
        0x00040047u, 0x0000000Au, 0x00000022u, 0x00000000u,
        0x00040047u, 0x0000000Au, 0x00000021u, 0x00000000u,
        0x00020013u, 0x00000002u, 0x00030021u, 0x00000003u,
        0x00000002u, 0x00040015u, 0x00000006u, 0x00000020u,
        0x00000000u, 0x0003001Du, 0x00000007u, 0x00000006u,
        0x0003001Eu, 0x00000008u, 0x00000007u, 0x00040020u,
        0x00000009u, 0x0000000Cu, 0x00000008u, 0x0004003Bu,
        0x00000009u, 0x0000000Au, 0x0000000Cu, 0x00040015u,
        0x0000000Bu, 0x00000020u, 0x00000001u, 0x0004002Bu,
        0x0000000Bu, 0x0000000Cu, 0x00000000u, 0x0004002Bu,
        0x00000006u, 0x0000000Du, 0x00000000u, 0x00040020u,
        0x0000000Eu, 0x0000000Cu, 0x00000006u, 0x00050036u,
        0x00000002u, 0x00000004u, 0x00000000u, 0x00000003u,
        0x000200F8u, 0x00000005u, 0x00060041u, 0x0000000Eu,
        0x0000000Fu, 0x0000000Au, 0x0000000Cu, 0x0000000Cu,
        0x0003003Eu, 0x0000000Fu, 0x0000000Du, 0x000100FDu,
        0x00010038u,
    };
    return {std::begin(data), std::end(data)};
}

/** Returns a span suitable for Module::load(). */
inline std::span<const uint8_t> get_span()
{
    static const auto words = get();
    return std::span(
        reinterpret_cast<const uint8_t*>(words.data()),
        words.size() * sizeof(uint32_t));
}

} // namespace test_shader
