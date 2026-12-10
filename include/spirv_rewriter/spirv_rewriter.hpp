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
 * @file spirv_rewriter.hpp
 * @brief SPIR-V module parser and core types.
 *
 * This is the main entry header for the SPIRV-Rewriter library. It pulls in
 * core types (Instruction, Module) and all free functions.
 *
 * For projects that only need core types (Instruction, Module) without
 * helper functions, use <spirv_rewriter/spirv_rewriter_core.hpp>.
 *
 * Usage:
 * @code
 * auto module = spirv_rewriter::load("shader.spv");
 * for (auto& inst : module->instructions()) {
 *     if (inst.opcode() == spv::Op::OpVariable) {
 *         // mutate...
 *     }
 * }
 * module->save("modified.spv");
 * @endcode
 */

#ifndef SPIRV_REWRITER_HPP
#define SPIRV_REWRITER_HPP

#include "spirv_rewriter/spirv_rewriter_core.hpp"
#include "spirv_rewriter/spirv_rewriter_pass.hpp"
#include "spirv_rewriter/spirv_rewriter_pass_descriptor.hpp"
#include "spirv_rewriter/spirv_rewriter_pass_invert.hpp"
#include "spirv_rewriter/spirv_rewriter_pass_precise.hpp"
#include "spirv_rewriter/spirv_rewriter_instruction.hpp"
#include "spirv_rewriter/spirv_rewriter_entry_point.hpp"
#include "spirv_rewriter/spirv_rewriter_capabilities.hpp"

#endif // SPIRV_REWRITER_HPP
