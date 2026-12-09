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
 * @file spirv_rewriter_entry_point.hpp
 * @brief Entry point utilities for SPIR-V modules.
 *
 * Provides functions to find, rename, and remove entry points in a module.
 * Entry points are represented by OpEntryPoint instructions in SPIR-V.
 *
 * Usage:
 * @code
 * // Find entry points by name
 * for (auto& ep : spirv_rewriter::entry_points(module.get())) {
 *     std::cout << "Entry point: " << ep.name << "\n";
 * }
 *
 * // Rename an entry point
 * if (spirv_rewriter::rename_entry_point(module.get(), "old_name", "new_name")) {
 *     module->save("renamed.spv");
 * }
 * @endcode
 */

#ifndef SPIRV_REWRITER_ENTRY_POINT_HPP
#define SPIRV_REWRITER_ENTRY_POINT_HPP

#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "spirv_rewriter/spirv_rewriter_core.hpp"

#include <functional>

namespace spirv_rewriter {

/**
 * @brief Information about an entry point.
 */
struct EntryPoint {
    /// Entry point function ID.
    uint32_t function_id;
    /// Execution model (spv::ExecutionModel).
    spv::ExecutionModel execution_model;
    /// Entry point name.
    std::string name;
    /// Interface operand IDs (variables used by this entry point).
    std::vector<uint32_t> interface_ids;
};

// ── Entry point queries ────────────────────────────────────────────

/**
 * @brief Find all entry points in the module.
 *
 * @param module The module to search.
 * @return Vector of EntryPoint structs describing each entry point.
 */
std::vector<EntryPoint> entry_points(const Module& module);

/**
 * @brief Find an entry point by its SPIR-V function ID.
 *
 * @param module The module to search.
 * @param function_id The entry point function ID.
 * @return EntryPoint on success, nullopt if not found.
 */
std::optional<EntryPoint> find_entry_point(const Module& module,
                                           uint32_t function_id);

/**
 * @brief Find an entry point by its name.
 *
 * @param module The module to search.
 * @param name The entry point name to find.
 * @return EntryPoint on success, nullopt if not found.
 */
std::optional<EntryPoint> find_entry_point_by_name(const Module& module,
                                                   std::string_view name);

// ── Entry point mutation ───────────────────────────────────────────

/**
 * @brief Rename an entry point.
 *
 * Updates the name operand in the OpEntryPoint instruction.
 *
 * @param module The module to modify.
 * @param old_name Current entry point name.
 * @param new_name New entry point name.
 * @return true if the entry point was found and renamed.
 */
bool rename_entry_point(Module& module, std::string_view old_name,
                        std::string_view new_name);

/**
 * @brief Remove an entry point from the module.
 *
 * Removes the OpEntryPoint instruction and any associated OpExecutionMode
 * instructions for the given function.
 *
 * @param module The module to modify.
 * @param function_id The entry point function ID to remove.
 * @return true if the entry point was found and removed.
 */
bool remove_entry_point(Module& module, uint32_t function_id);

/**
 * @brief Remove an entry point by name.
 *
 * @param module The module to modify.
 * @param name The entry point name to remove.
 * @return true if the entry point was found and removed.
 */
bool remove_entry_point_by_name(Module& module, std::string_view name);

// ── Extension instruction wrapping ───────────────────────────────────

/**
 * @brief Wrap all matching OpExtInst instructions with a wrapper function.
 *
 * Finds OpExtInst instructions whose selector matches the given value,
 * builds a wrapper function containing a copy of the original instruction
 * body, then replaces each match with an OpFunctionCall to the wrapper.
 *
 * @param module The module to modify.
 * @param extinst_set The OpExtInst set ID to match.
 * @param selector The function selector within the set to match.
 * @return ID of the created wrapper function, or 0 if no matches found.
 */
uint32_t wrap_instructions(Module& module, uint32_t extinst_set,
                           uint32_t selector) noexcept;

/**
 * @brief Wrap all matching instructions with a wrapper function.
 *
 * Finds instructions matching the predicate, builds a wrapper function
 * containing a copy of the original instruction body, then replaces each
 * match with an OpFunctionCall to the wrapper.
 *
 * @param module The module to modify.
 * @param predicate A function that returns true for instructions to wrap.
 * @return ID of the created wrapper function, or 0 if no matches found.
 */
uint32_t wrap_matching_instructions(Module& module,
                                    std::function<bool(const Instruction&)>
                                        predicate) noexcept;

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_ENTRY_POINT_HPP
