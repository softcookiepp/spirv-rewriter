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
 * @file spirv_rewriter_instruction.hpp
 * @brief Instruction builders for common SPIR-V opcodes.
 *
 * Provides factory functions that construct SPIR-V instructions from their
 * logical components, so callers don't need to know the exact word layout
 * for each opcode.
 *
 * Usage:
 * @code
 * // Create an OpVariable instruction
 * auto var = spirv_rewriter::make_variable(
 *     module.get(),       // module to allocate IDs from
 *     type_id,            // OpTypePointer for the variable
 *     spv::StorageClassUniform,
 *     0,                  // descriptor set (added as decoration)
 *     0                   // binding (added as decoration)
 * );
 * module->insert(module->end(), std::move(var));
 * @endcode
 */

#ifndef SPIRV_REWRITER_INSTRUCTION_HPP
#define SPIRV_REWRITER_INSTRUCTION_HPP

#include <span>
#include <string_view>
#include <vector>

#include "spirv_rewriter/spirv_rewriter_core.hpp"
#include "spirv_rewriter/spirv_rewriter_instruction_subclasses.hpp"
#include <functional>

// ── Forward declarations ─────────────────────────────────────────

// ── Extension helpers ────────────────────────────────────────────
// Included inside namespace so inline functions see Module/Instruction.
// Also included at global scope by core → builders for static helpers.
#include "spirv_rewriter/spirv_rewriter_ext_small.hpp"

// ── Builder declarations ───────────────────────────────────────
#include "spirv_rewriter/spirv_rewriter_builders.hpp"

#endif // SPIRV_REWRITER_INSTRUCTION_HPP

