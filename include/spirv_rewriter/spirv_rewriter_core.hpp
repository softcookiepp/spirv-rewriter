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
 * @file spirv_rewriter_core.hpp
 * @brief Core SPIR-V types: Instruction and Module.
 *
 * This header provides the fundamental building blocks for SPIR-V module
 * manipulation. It has no dependency on remapper headers, making it suitable
 * for use in lightweight translation units that only need Instruction/Module.
 *
 * Includes <ranges_algo.h> at global scope (before any namespace) to ensure
 * range-based algorithms are available in std:: for downstream users.
 */

#ifndef SPIRV_REWRITER_CORE_HPP
#define SPIRV_REWRITER_CORE_HPP

#include <algorithm>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <functional>
#include <memory>
#include <span>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

// SPIRV-Headers opcodes (from SPIRV-Headers)
#include <spirv/unified1/spirv.hpp>

// SPIRV-Tools operand type (for storage class extraction)
#include <spirv-tools/libspirv.h>

namespace spirv_rewriter {

// ── Forward declarations ─────────────────────────────────────────

/**
 * @brief Forward declaration for the pass manager.
 */
class PassManager;

/**
 * @brief A single parsed SPIR-V instruction.
 *
 * Wraps the SPIRV-Tools parsed_instruction structure with a stable
 * in-memory representation suitable for mutation.
 */
class Instruction {
public:
    /// Opcode of this instruction.
    spv::Op opcode() const noexcept;

    /// Total word count (including opcode+count word).
    uint16_t word_count() const noexcept;

    /// Result ID (if any; 0 means none).
    uint32_t result_id() const noexcept;

    /// Type ID (if any; 0 means none).
    uint32_t type_id() const noexcept;

    /// Set the result ID.
    void set_result_id(uint32_t id) noexcept;

    /// Set the type ID.
    void set_type_id(uint32_t id) noexcept;

    /// Re-sync cached result_id_ / type_id_ from raw words using the
    /// SPIRV-Tools operands_ list. Call this after any raw-word mutation
    /// that does not go through set_result_id() / set_type_id().
    void refresh_id_fields() noexcept;

    /// Raw SPIR-V words for this instruction.
    std::span<const uint32_t> words() const noexcept;

    /// Mutable reference to the underlying words for in-place edits.
    std::span<uint32_t> mutable_words() noexcept;

    /// Operand at position @p index.
    struct Operand {
        uint32_t offset;    // word offset from instruction start
        uint32_t type;      // SPIRV-Tools operand type (spv_operand_type_t)
        const char* name;   // human-readable operand name (e.g. "IdResult")
    };

    /// Human-readable name for an operand type code.
    static const char* operand_type_name(uint32_t type_code) noexcept;

    /// Return the instruction's opcode as a human-readable string
    /// (e.g. "OpVariable", "OpDecorate", "OpFunction").
    const char* instruction_name() const noexcept;

    /// Return the human-readable name for this operand's type.
    const char* operand_type_name() const noexcept;

    /// Return the decoded value of the operand at index @p index.
    uint32_t operand_value_at(size_t index) const noexcept;

    /// All operands parsed for this instruction.
    std::span<const Operand> operands() const noexcept;

    /// Replace the operands list (used by wrapper builder).
    void set_operands(const std::vector<Operand>& ops);

    // ── Construction (for builders) ────────────────────────────────

    /// Construct an instruction with the given word count.
    explicit Instruction(uint32_t word_count);

    /// Mutable reference to the underlying words for in-place edits.
    std::vector<uint32_t>& words();

    /// Opcode of this instruction (settable).
    uint32_t& opcode();

private:
    friend class Module;
    /// Resize the instruction (adjust word_count, update words span).
    void resize(uint16_t new_word_count);

    uint32_t word_count_;
    uint32_t opcode_;
    uint32_t result_id_;
    uint32_t type_id_;
    std::vector<uint32_t> words_;
    std::vector<Operand> operands_;
};

// ── Function / Block Abstractions ──────────────────────────────────────

/**
 * @brief Information about an OpFunction instruction.
 */
struct FunctionInfo {
    /// Result ID of the OpFunction instruction.
    uint32_t id = 0;

    /// Type ID returned by the function (word[1] of OpFunction).
    uint32_t return_type_id = 0;

    /// OpTypeFunction result ID (word[4] of OpFunction).
    uint32_t type_id = 0;

    /// Function control flags (word[3] of OpFunction).
    uint32_t function_control = 0;

    /// Index into Module::instructions() of the OpFunction instruction.
    size_t begin_instr = size_t(-1);

    /// Index into Module::instructions() of the OpFunctionEnd instruction.
    size_t end_instr = size_t(-1);

    /// Result IDs of OpFunctionParameter instructions within the function.
    std::vector<uint32_t> parameter_ids;
};

/**
 * @brief A basic block within a function.
 *
 * A basic block starts at an OpLabel and extends to the next
 * OpLabel or terminator (OpBranch, OpBranchConditional, OpReturn,
 * OpReturnValue, OpSwitch, OpKill, OpUnreachable).
 */
struct BasicBlock {
    /// Result ID of the OpLabel instruction (0 if unnamed).
    uint32_t label_id = 0;

    /// Index into Module::instructions() of the OpLabel instruction.
    size_t label_instr = size_t(-1);

    /// Index of the last instruction in the block.
    size_t end_instr = size_t(-1);

    /// Block IDs that can reach this block (predecessors).
    std::vector<uint32_t> predecessors;

    /// Block IDs reachable from this block (successors).
    std::vector<uint32_t> successors;
};

// ── Module ───────────────────────────────────────────────────────────────

/**
 * @brief A parsed SPIR-V module with mutation and emission support.
 *
 * Holds all instructions in a std::vector. Provides iteration, insertion,
 * and deletion of instructions. ID lookup is O(n).
 */
class Module {
public:
    /// Magic number for SPIR-V binaries.
    static constexpr uint32_t MagicNumber = 0x07230203;

    /// SPIR-V version format: major=0x0000MMMM, minor=0xNNNN0000.
    static constexpr uint32_t VersionShift = 8;

    /// Number of words in the SPIR-V binary header.
    static constexpr uint32_t HeaderSize = 5;

    // ── Construction ─────────────────────────────────────────────

    /**
     * @brief Load a SPIR-V module from a file.
     * @param path Path to the .spv file.
     * @return Module on success, std::string error on failure.
     */
    static std::unique_ptr<Module> load(std::string_view path);

    /**
     * @brief Load a SPIR-V module from memory.
     * @param data Pointer to SPIR-V binary data.
     * @param size Number of bytes.
     * @return Module on success, std::string error on failure.
     */
    static std::unique_ptr<Module> load(std::span<const uint8_t> data);

    /**
     * @brief Load a SPIR-V module from memory and verify integrity.
     *
     * Like load(std::span) but calls verify_integrity() after parsing
     * and throws std::runtime_error if the internal state is inconsistent.
     * @param data Pointer to SPIR-V binary data.
     * @return Module on success, std::string error on failure.
     */
    static std::unique_ptr<Module> load_with_verify(std::span<const uint8_t> data);

    /**
     * @brief Load a SPIR-V module from a file and verify integrity.
     *
     * Like load(path) but calls verify_integrity() after parsing.
     * @param path Path to the .spv file.
     * @return Module on success, std::string error on failure.
     */
    static std::unique_ptr<Module> load_with_verify(std::string_view path);

    // ── Module metadata ──────────────────────────────────────────

    /// SPIR-V version of this module.
    uint32_t version() const noexcept;

    /// Generator magic number.
    uint32_t generator() const noexcept;

    /// Bound (max ID + 1).
    uint32_t bound() const noexcept;

    /// Set the bound (for testing / manual ID management).
    void set_bound(uint32_t bound) noexcept;

    /// Constructor for creating empty modules (for testing).
    explicit Module(const uint32_t version, const uint32_t generator,
                    const uint32_t bound);

public:
    // ── Instructions ─────────────────────────────────────────────

    /// All instructions in module order.
    const std::vector<std::unique_ptr<Instruction>>& instructions() const noexcept;

    /// Non-const access to the instruction list (for replace()).
    std::vector<std::unique_ptr<Instruction>>& instructions() noexcept;

    /// Find instruction by result ID. Returns empty shared_ptr if not found.
    std::shared_ptr<const Instruction> find_by_id(uint32_t id) const noexcept;
    std::shared_ptr<Instruction> find_by_id(uint32_t id) noexcept;

    /// Iterate over all instructions (mutable).
    std::vector<std::unique_ptr<Instruction>>::iterator begin() noexcept { return instructions_.begin(); }
    std::vector<std::unique_ptr<Instruction>>::iterator end() noexcept { return instructions_.end(); }
    std::vector<std::unique_ptr<Instruction>>::const_iterator begin() const noexcept { return instructions_.cbegin(); }
    std::vector<std::unique_ptr<Instruction>>::const_iterator end() const noexcept { return instructions_.cend(); }

    /// Find instruction by opcode. Returns empty shared_ptr if not found.
    std::shared_ptr<const Instruction> find_first(spv::Op opcode) const noexcept;
    std::shared_ptr<Instruction> find_first(spv::Op opcode) noexcept;

    /**
     * @brief Find all instructions matching an opcode.
     * @return Vector of shared_ptr to all matching instructions.
     */
    std::vector<std::shared_ptr<const Instruction>>
        find_all(spv::Op opcode) const noexcept;

    /**
     * @brief Find all instructions matching an opcode (mutable).
     * @return Vector of shared_ptr to all matching instructions.
     */
    std::vector<std::shared_ptr<Instruction>> find_all_mut(spv::Op opcode) noexcept;

    /**
     * @brief Find first instruction matching a predicate.
     * @param predicate Lambda receiving const Instruction&.
     * @return Instruction on success, empty shared_ptr if not found.
     */
    template<typename Pred>
    std::shared_ptr<Instruction> find_if(Pred&& predicate) noexcept
    {
        for (const std::unique_ptr<Instruction>& inst : instructions_) {
            if (predicate(*inst)) {
                return std::shared_ptr<Instruction>(inst.get(),
                    [](Instruction*) {});
            }
        }
        return nullptr;
    }

    /**
     * @brief Find first instruction matching a predicate (const).
     * @param predicate Lambda receiving const Instruction&.
     * @return Instruction on success, empty shared_ptr if not found.
     */
    template<typename Pred>
    std::shared_ptr<const Instruction> find_if(Pred&& predicate) const noexcept
    {
        for (const std::unique_ptr<Instruction>& inst : instructions_) {
            if (predicate(*inst)) {
                return std::shared_ptr<const Instruction>(inst.get(),
                    [](Instruction*) {});
            }
        }
        return nullptr;
    }

    /**
     * @brief Find all instructions matching a predicate.
     * @param predicate Lambda receiving const Instruction&.
     * @return Vector of shared_ptr to all matching instructions.
     */
    template<typename Pred>
    std::vector<std::shared_ptr<const Instruction>>
        find_all_if(Pred&& predicate) const noexcept
    {
        std::vector<std::shared_ptr<const Instruction>> results;
        for (const std::unique_ptr<Instruction>& inst : instructions_) {
            if (predicate(*inst)) {
                results.push_back(
                    std::shared_ptr<const Instruction>(inst.get(),
                        [](Instruction*) {}));
            }
        }
        return results;
    }

    /**
     * @brief Remove instructions matching a predicate.
     * @param predicate Lambda receiving const Instruction&.
     * @return Number of instructions removed.
     */
    template<typename Pred>
    size_t remove_if(Pred&& predicate) noexcept
    {
        size_t count = 0;
        for (std::vector<std::unique_ptr<Instruction>>::iterator it = instructions_.begin(); it != instructions_.end(); ) {
            if (predicate(**it)) {
                const std::vector<std::unique_ptr<Instruction>>::iterator erased = this->erase(it);
                it = erased;
                ++count;
            } else {
                ++it;
            }
        }
        return count;
    }

    /// Erase instruction by iterator. Returns iterator to next.
    std::vector<std::unique_ptr<Instruction>>::iterator
        erase(std::vector<std::unique_ptr<Instruction>>::iterator it) noexcept;

    /// Insert instruction before iterator.
    std::vector<std::unique_ptr<Instruction>>::iterator
        insert(std::vector<std::unique_ptr<Instruction>>::iterator where,
                std::unique_ptr<Instruction> inst);

    /**
     * @brief Replace an instruction at a given iterator position with a new
     *        instruction, remapping ID references from old_id to new_id.
     *
     * The old instruction is erased and the new one is inserted at the same
     * position. All instructions that referenced @p old_id will be updated to
     * reference @p new_id (via remap_id_references).
     *
     * @param it Iterator to the instruction to replace.
     * @param new_inst The replacement instruction (ownership transferred).
     * @param old_id Previous result ID of the replaced instruction.
     * @param new_id New result ID of the replacement instruction.
     * @return shared_ptr to the newly inserted instruction.
     */
    std::shared_ptr<Instruction> replace(
        std::vector<std::unique_ptr<Instruction>>::iterator it,
        std::unique_ptr<Instruction> new_inst,
        uint32_t old_id, uint32_t new_id) noexcept;

    /**
     * @brief Erase instruction by result ID.
     * @param id SPIR-V ID to erase.
     * @return true if an instruction with this ID was found and erased.
     */
    bool erase_by_id(uint32_t id) noexcept;

    /**
     * @brief Find all instructions that reference a specific SPIR-V ID.
     *
     * Scans result_id, type_id, and all operand words of every instruction.
     * Useful for finding uses of a variable or type before renaming/removing it.
     *
     * @param id SPIR-V ID to search for.
     * @return Vector of shared_ptr to all referencing instructions.
     */
    std::vector<std::shared_ptr<const Instruction>>
        find_all_referencing(uint32_t id) const noexcept;

    /**
     * @brief Find all instructions that reference a specific SPIR-V ID (mutable).
     */
    std::vector<std::shared_ptr<Instruction>>
        find_all_referencing_mut(uint32_t id) noexcept;

    /**
     * @brief Create a new instruction from raw words.
     *
     * The words vector must start with the SPIR-V word:
     *   [opcode+count << 16 | opcode, result_id, type_id, ...operands]
     *
     * The caller retains ownership; use @c insert() to add to the module.
     *
     * @param words Raw SPIR-V words for the instruction.
     * @return New Instruction on success, nullptr on invalid input.
     */
    static std::unique_ptr<Instruction> create_instruction(
        std::span<const uint32_t> words);

    /**
     * @brief Remap all ID references within an instruction.
     *
     * Walks the instruction's result_id, type_id, and operand words,
     * replacing any occurrence of @p old_id with @p new_id.
     * If @p old_is_type is true, type_id references matching old_id are
     * remapped to new_id (since the replaced instruction is a type).
     * If @p old_is_type is false, type_id matching old_id is remapped to
     * @p old_type_id (the type the replaced instruction had).
     * Updates bound_ when the new ID exceeds the current bound.
     *
     * @param inst Instruction whose ID references to remap.
     * @param old_id ID to replace.
     * @param new_id Replacement ID.
     * @param old_is_type Whether the replaced instruction is a type instruction.
     * @param old_type_id The type ID of the replaced instruction (used when
     *        old_is_type is false).
     */
    void remap_id_references(Instruction& inst, uint32_t old_id,
                             uint32_t new_id, bool old_is_type,
                             uint32_t old_type_id = 0) noexcept;

    // ── Functions ────────────────────────────────────────────────────

    /**
     * @brief Find all functions in the module.
     * @return Vector of FunctionInfo for each OpFunction...OpFunctionEnd pair.
     */
    std::vector<FunctionInfo> functions() const noexcept;

    /**
     * @brief Find the OpFunction instruction by result ID.
     * @param id SPIR-V ID of the function.
     * @return shared_ptr to the OpFunction instruction, or empty if not found.
     */
    std::shared_ptr<Instruction> find_function(uint32_t id) noexcept;

    /**
     * @brief Find the OpFunction instruction by result ID (const).
     */
    std::shared_ptr<const Instruction> find_function(uint32_t id) const noexcept;

    /**
     * @brief Find all basic blocks in a function.
     * @param function_id SPIR-V ID of the OpFunction.
     * @return Vector of BasicBlock for each block in the function.
     */
    std::vector<BasicBlock> blocks(uint32_t function_id) const noexcept;

    // ── Instruction mutation ─────────────────────────────────────

    /**
     * @brief Modify instruction words in-place via a callback.
     * @param inst Instruction to modify.
     * @param mutator Lambda receiving mutable span of instruction words.
     *
     * Updates the bound_ if the result ID changes.
     */
    void modify_instruction(Instruction& inst,
                            std::function<void(std::span<uint32_t>)> mutator) noexcept;

    /**
     * @brief Replace an operand by its index in the instruction.
     * @param inst Instruction whose operand to replace.
     * @param operand_index Index into the operands() list.
     * @param value New operand value.
     */
    void replace_operand(Instruction& inst, size_t operand_index,
                         uint32_t value) noexcept;

    /**
     * @brief Replace all operands matching a predicate with new values.
     *
     * This is a simple bulk-replacement primitive. For each instruction
     * matched by @p predicate, @p selector is called and its result
     * (operand index, new value) is applied via @c replace_operand.
     *
     * @param predicate Lambda receiving const Instruction&; returns true if
     *                  the instruction should be replaced.
     * @param selector Lambda receiving the matching Instruction&; returns
     *                 {operand_index, new_value}.
     * @return Number of instructions replaced.
     */
    size_t replace_all(
        std::function<bool(const Instruction&)> predicate,
        std::function<std::pair<size_t, uint32_t>(const Instruction&)>
            selector) noexcept;

    // ── Decoration management ─────────────────────────────────────

    /**
     * @brief Add a decoration to a target ID.
     * @param target_id SPIR-V ID to decorate.
     * @param decor Decoration kind (spv::Decoration).
     * @param operands Additional operands for the decoration (e.g., set/binding).
     */
    void add_decoration(uint32_t target_id, spv::Decoration decor,
                        std::span<const uint32_t> operands = {});

    /**
     * @brief Remove a decoration from a target ID.
     * @param target_id SPIR-V ID to un-decorate.
     * @param decor Decoration kind to remove.
     * @return true if a matching decoration was found and removed.
     */
    bool remove_decoration(uint32_t target_id, spv::Decoration decor);

    /**
     * @brief Find decoration operands for a target ID and decoration kind.
     * @param target_id SPIR-V ID to look up.
     * @param decor Decoration kind to find.
     * @return Span of operands (e.g., {set, binding}), empty span if not found.
     */
    std::span<const uint32_t> find_decoration(uint32_t target_id,
                                                spv::Decoration decor) const noexcept;

    // ── Capability management ────────────────────────────────────────

    /**
     * @brief Add a capability to the module (idempotent).
     * @param capability The SPIR-V capability to add.
     * @return true if the capability was added, false if already present.
     */
    bool add_capability(spv::Capability capability);

    /**
     * @brief Remove a capability from the module.
     * @param capability The SPIR-V capability to remove.
     * @return true if a matching capability was found and removed.
     */
    bool remove_capability(spv::Capability capability);

    /**
     * @brief Find a capability instruction in the module.
     * @param capability The SPIR-V capability to find.
     * @return shared_ptr to the OpCapability instruction, or empty if not found.
     */
    std::shared_ptr<const Instruction> find_capability(spv::Capability capability) const noexcept;

    /**
     * @brief Remove all instructions from the module.
     *
     * Resets the bound to 0. Use when a pass wants to completely replace
     * the module's instruction content.
     */
    void clear();

    // ── Emission ─────────────────────────────────────────────────

    /**
     * @brief Serialize the module to a SPIR-V binary.
     * @return Raw SPIR-V binary data.
     */
    std::vector<uint8_t> serialize() const;

    /**
     * @brief Save the module to a file.
     * @param path Output file path.
     * @return true on success.
     */
    bool save(std::string_view path) const;

    /**
     * @brief Save the module to a file with validation.
     *
     * Serializes the module, validates the binary, writes to file if valid.
     * Throws std::runtime_error if the serialized binary fails validation.
     * @param path Output file path.
     * @return true on success.
     */
    bool save_with_validation(std::string_view path) const;

    // ── Validation ───────────────────────────────────────────────

    /**
     * @brief Validate the serialized SPIR-V binary.
     * @return true if valid.
     */
    bool validate() const noexcept;

    /**
     * @brief Validate and return any error message.
     * @return Empty string if valid; error description if invalid.
     */
    std::string validate_string() const noexcept;

    /**
     * @brief Dump the module's instruction list to a string.
     *
     * Shows each instruction's word index, opcode, result ID, type ID,
     * and raw words. Useful for debugging serialization mismatches.
     */
    std::string dump() const noexcept;

    /**
     * @brief Verify internal consistency of the module.
     *
     * Checks: bound_ bounds, word_count consistency, and that
     * serialize() produces consistent word counts.
     * @return Error message if inconsistent; empty if all good.
     */
    std::string verify_integrity() const noexcept;

    /**
     * @brief Verify that serialize -> load -> serialize produces identical output.
     *
     * Serializes the module, reloads it via load_with_verify(), re-serializes
     * the reloaded module, and compares the two byte sequences. Useful for
     * regression testing of serialization/deserialization after mutations.
     * @return Empty string on success; descriptive error on mismatch.
     */
    std::string verify_round_trip() const;

    // ── Friends ──────────────────────────────────────────────────
    friend class PassManager;
    friend uint32_t find_next_id(Module& module) noexcept;

private:
    uint32_t version_;
    uint32_t generator_;
    uint32_t bound_;
    std::vector<std::unique_ptr<Instruction>> instructions_;
};

// ── Instruction builder forward declarations ─────────────────────────

/**
 * @brief Create a basic instruction skeleton with the given word count and opcode.
 *
 * Allocates a result ID via find_next_id(), sets up the opcode word count word,
 * and initializes opcode_ and result_id_. The caller fills in operand words.
 *
 * @param module Module to allocate the result ID from.
 * @param word_count Total number of words in the instruction.
 * @param opcode SPIR-V opcode.
 * @return New Instruction ready for operand filling, or nullptr.
 */
std::unique_ptr<Instruction> make_instruction(Module& module,
    uint16_t word_count, spv::Op opcode);

std::unique_ptr<Instruction> make_type_pointer(Module& module,
    spv::StorageClass storage_class, uint32_t type_id);
std::unique_ptr<Instruction> make_type_image(Module& module,
    uint32_t sampled_type_id, spv::Dim dim, bool depth, bool arrayed, bool sampled);
std::unique_ptr<Instruction> make_variable(Module& module, uint32_t type_id,
    uint32_t descriptor_set, uint32_t binding);
std::unique_ptr<Instruction> make_constant_int(Module& module,
    uint32_t type_id, uint32_t value);
std::unique_ptr<Instruction> make_constant_int64(Module& module,
    uint32_t type_id, uint32_t value_hi, uint32_t value_lo);
std::unique_ptr<Instruction> make_constant_float(Module& module,
    uint32_t type_id, float value);
std::unique_ptr<Instruction> make_constant_double(Module& module,
    uint32_t type_id, double value);
std::unique_ptr<Instruction> make_decoration_descriptor_set(Module& module,
    uint32_t target_id, uint32_t descriptor_set);
std::unique_ptr<Instruction> make_decoration_binding(Module& module,
    uint32_t target_id, uint32_t binding);
std::unique_ptr<Instruction> make_capability(Module& module,
    spv::Capability capability);
std::unique_ptr<Instruction> make_execution_mode(Module& module,
    uint32_t entry_point_id, spv::ExecutionMode mode,
    std::span<const uint32_t> operands);

// ── Free functions ─────────────────────────────────────────────────────

/**
 * @brief Find next unused SPIR-V ID, update bound_.
 * @param module Module to allocate from.
 * @return Next available ID.
 */
uint32_t find_next_id(Module& module) noexcept;

/**
 * @brief Get the storage class operand value from an instruction.
 * @param inst The instruction to inspect.
 * @return Storage class value, or 0 if none found.
 */
uint32_t get_storage_class(const Instruction& inst) noexcept;

/**
 * @brief Check if a storage class represents a descriptor variable.
 * @param sc Storage class value.
 * @return true if the storage class is one of the descriptor types.
 */
bool is_descriptor_storage_class(uint32_t sc) noexcept;

/**
 * @brief Conditional debug-print helper.
 *
 * Emits a formatted message to stderr when SPIRV_REWRITER_DEBUG is defined.
 * When the debug flag is disabled the call is a no-op.
 *
 * Usage:  debug_print("BFI: result_id=%u base=%u\n", result_id, base_id);
 */
inline void debug_print(const char* format, ...) noexcept
{
#ifdef SPIRV_REWRITER_DEBUG
    va_list args;
    va_start(args, format);
    std::vfprintf(stderr, format, args);
    va_end(args);
#endif
    (void)format;
}

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_CORE_HPP
