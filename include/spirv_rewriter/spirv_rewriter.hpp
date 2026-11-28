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
 * @brief Public API for the SPIRV-Rewriter library.
 *
 * A modern C++ library for parsing, inspecting, mutating, and re-emitting
 * SPIR-V shader binaries. Built on top of SPIRV-Tools' parser and builder.
 *
 * ## Quick start
 *
 * @code
 * #include <spirv_rewriter.hpp>
 *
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

#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <span>
#include <string_view>
#include <vector>

// SPIRV-Headers opcodes (from SPIRV-Headers)
#include <spirv/unified1/spirv.hpp>

namespace spirv_rewriter {

// ── Instruction ────────────────────────────────────────────────────────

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

    /// Raw SPIR-V words for this instruction.
    std::span<const uint32_t> words() const noexcept;

    /// Mutable reference to the underlying words for in-place edits.
    std::span<uint32_t> mutable_words() noexcept;

    /// Operand at position @p index.
    struct Operand {
        uint32_t offset;    // word offset from instruction start
        uint32_t value;     // operand value
        uint32_t type;      // SPIRV-Tools operand type (spv_operand_type_t)
    };

    /// All operands parsed for this instruction.
    std::span<const Operand> operands() const noexcept;

private:
    friend class Module;
    explicit Instruction(const uint32_t word_count);

    /// Set the result ID.
    void set_result_id(uint32_t id) noexcept;

    /// Set the type ID.
    void set_type_id(uint32_t id) noexcept;

    /// Resize the instruction (adjust word_count, update words span).
    void resize(uint16_t new_word_count);

    uint32_t word_count_;
    uint32_t opcode_;
    uint32_t result_id_;
    uint32_t type_id_;
    std::vector<uint32_t> words_;
    std::vector<Operand> operands_;
};

// ── Module ─────────────────────────────────────────────────────────────

/**
 * @brief A parsed SPIR-V module with mutation and emission support.
 *
 * Holds all instructions in a std::vector, indexed by result ID for
 * O(1) lookup. Provides iteration, insertion, and deletion of
 * instructions.
 */
class Module {
public:
    /// Magic number for SPIR-V binaries.
    static constexpr uint32_t MagicNumber = 0x07230203;

    /// SPIR-V version format: major=0x0000MMMM, minor=0xNNNN0000.
    static constexpr uint32_t VersionShift = 8;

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

    // ── Module metadata ──────────────────────────────────────────

    /// SPIR-V version of this module.
    uint32_t version() const noexcept;

    /// Generator magic number.
    uint32_t generator() const noexcept;

    /// Bound (max ID + 1).
    uint32_t bound() const noexcept;

private:
    /// Constructor used by load().
    explicit Module(const uint32_t version, const uint32_t generator,
                    const uint32_t bound);

public:
    // ── Instructions ─────────────────────────────────────────────

    /// All instructions in module order.
    const std::vector<std::unique_ptr<Instruction>>& instructions() const noexcept;

    /// Find instruction by result ID. Returns empty shared_ptr if not found.
    std::shared_ptr<const Instruction> find_by_id(uint32_t id) const noexcept;
    std::shared_ptr<Instruction> find_by_id(uint32_t id) noexcept;

    /// Iterate over all instructions (mutable).
    auto begin() noexcept { return instructions_.begin(); }
    auto end() noexcept { return instructions_.end(); }
    auto begin() const noexcept { return instructions_.begin(); }
    auto end() const noexcept { return instructions_.end(); }

    /// Find instruction by opcode. Returns empty shared_ptr if not found.
    std::shared_ptr<const Instruction> find_first(spv::Op opcode) const noexcept;
    std::shared_ptr<Instruction> find_first(spv::Op opcode) noexcept;

    /// Erase instruction by iterator. Returns iterator to next.
    auto erase(std::vector<std::unique_ptr<Instruction>>::iterator it) noexcept;

    /// Insert instruction before iterator.
    auto insert(std::vector<std::unique_ptr<Instruction>>::iterator where,
                std::unique_ptr<Instruction> inst);

    // ── Instruction mutation ───────────────────────────────────────

    /**
     * @brief Modify instruction words in-place via a callback.
     * @param inst Instruction to modify.
     * @param mutator Lambda receiving mutable span of instruction words.
     *
     * Updates the ID map and bound if the result ID changes.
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

    // ── Decoration management ──────────────────────────────────────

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

    // ── Friends ──────────────────────────────────────────────────
    friend bool validate(const Module& module) noexcept;

private:
    uint32_t version_;
    uint32_t generator_;
    uint32_t bound_;
    std::vector<std::unique_ptr<Instruction>> instructions_;
    // id -> instruction index map for O(1) lookup
    std::vector<int32_t> id_map_;
};

// ── Free functions ─────────────────────────────────────────────────────

/**
 * @brief Validate a SPIR-V module.
 * @param module The module to validate.
 * @return true if the module is valid SPIR-V.
 */
bool validate(const Module& module) noexcept;

// ── Descriptor set remapper ─────────────────────────────────────────────

/**
 * @brief Remap descriptor set/binding numbers in a SPIR-V module.
 *
 * Walks all OpVariable instructions, finds their DescriptorSet/Binding
 * decorations, and remaps them according to the configured mappings.
 *
 * Usage:
 * @code
 * auto module = spirv_rewriter::load("shader.spv");
 * DescriptorSetRemapper remapper(*module);
 * remapper.map_set(0, 1);                        // remap set 0 → set 1
 * remapper.map_descriptor(spv::DescriptorTypeSampledImage, 2, 3);
 *                                                   // only sampled images
 * remapper.apply();
 * module->save("remapped.spv");
 * @endcode
 */
class DescriptorSetRemapper {
public:
    /// Construct a remapper for the given module.
    explicit DescriptorSetRemapper(Module& module) noexcept;

    /// Remap all descriptor sets: old_set → new_set.
    void map_set(uint32_t old_set, uint32_t new_set) noexcept;

    /// Remap a specific descriptor type: opcode of the type instruction → old_set → new_set.
    void map_descriptor(uint32_t type_opcode, uint32_t old_set,
                        uint32_t new_set) noexcept;

    /// Apply all configured mappings to the module.
    void apply() noexcept;

private:
    Module& module_;
    // Set → old → new mapping
    std::map<uint32_t, std::map<uint32_t, uint32_t>> set_mapping_;
    // Type opcode → set → old → new mapping
    std::map<uint32_t, std::map<uint32_t, std::map<uint32_t, uint32_t>>> type_mapping_;
};

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_HPP
