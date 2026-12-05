// MIT License
//
// Copyright (c) 2024 SPIRV-Rewriter contributors
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and/or to permit persons to whom the Software is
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
 * @file spirv_rewriter_decomposition.hpp
 * @brief SPIR-V operator decomposition into simpler instructions.
 *
 * Provides a framework for decomposing complex SPIR-V opcodes into sequences
 * of simpler operations. Each decomposition produces replacement instructions
 * and an ID remapping table so callers can update all references.
 *
 * Decomposition targets (Phases 1-2):
 *   Phase 1 — Bit operations: OpBitFieldInsert, OpBitFieldUExtract,
 *             OpBitFieldSExtract
 *   Phase 2 — Scalar/Vector: GLSL.std.450 Fma (OpFMA), OpSelect,
 *             OpAny, OpAll
 *
 * Usage:
 * @code
 * auto module = spirv_rewriter::load("shader.spv");
 *
 * for (auto& inst : module->instructions())
 * {
 *     auto result = DecomposeInstruction(*inst, *module);
 *     if (!result.instructions.empty())
 *     {
 *         // Insert replacement instructions at the right position
 *         // Then remap ID references
 *     }
 * }
 * @endcode
 */

#ifndef SPIRV_REWRITER_DECOMPOSITION_HPP
#define SPIRV_REWRITER_DECOMPOSITION_HPP

#include <memory>
#include <vector>
#include <unordered_map>
#include <cstdint>

namespace spirv_rewriter
{

class Instruction;
class Module;

/**
 * @brief Result of decomposing a single instruction.
 *
 * @code
 * auto result = DecomposeInstruction(*inst, *module);
 * if (result.instructions.empty())
 * {
 *     // Not decomposable
 * }
 * else
 * {
 *     // Insert result.instructions before inst
 *     // Remap result.id_remap entries
 * }
 * @endcode
 */
struct DecompositionResult
{
    /** Replacement instructions (in execution order). */
    std::vector<std::unique_ptr<Instruction>> instructions;

    /**
     * Remapping from old result_id to new result_id.
     *
     * If the original instruction has a result_id (produces a value),
     * this maps it to the result_id of the last replacement instruction.
     * If the original produces no value (e.g., OpStore), this is empty.
     */
    std::unordered_map<uint32_t, uint32_t> id_remap;
};

/**
 * @brief Try to decompose a single SPIR-V instruction into simpler ops.
 *
 * Supports the following opcodes:
 *   Phase 1 — OpBitFieldInsert, OpBitFieldSExtract, OpBitFieldUExtract
 *   Phase 2 — OpFma (GLSL.std.450), OpSelect, OpAny, OpAll
 *
 * @param inst Instruction to decompose.
 * @param module Module to allocate result IDs from.
 * @return DecompositionResult with replacements, or empty if not decomposable.
 */
DecompositionResult DecomposeInstruction(const Instruction& inst,
                                         Module& module) noexcept;

/**
 * @brief Replace an instruction in a module with its decomposition.
 *
 * Finds the instruction by ID, decomposes it, removes the original,
 * and inserts the replacement instructions at the same position.
 * Updates all ID references in the module to point to the new result IDs.
 *
 * @param old_id SPIR-V result ID of the instruction to replace.
 * @param module Module containing the instruction.
 * @return Number of replacement instructions inserted, or 0 if not decomposable.
 */
size_t ReplaceInstruction(uint32_t old_id, Module& module) noexcept;

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_DECOMPOSITION_HPP
