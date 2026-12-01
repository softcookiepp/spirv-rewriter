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

#include <algorithm>
#include <cstddef>

#include "spirv_rewriter/spirv_rewriter.hpp"

#include <spirv-tools/libspirv.h>
#include <spirv-tools/libspirv.hpp>

#include <cstring>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <system_error>

namespace spirv_rewriter {

// ── Instruction ────────────────────────────────────────────────────────

namespace {

} // namespace

Instruction::Instruction(const uint32_t word_count)
    : word_count_(word_count), opcode_(0), result_id_(0), type_id_(0)
{
    words_.resize(word_count, 0);
}

spv::Op Instruction::opcode() const noexcept
{
    // Opcode is in the high 16 bits of the first word.
    return static_cast<spv::Op>(words_.front() & 0xFFFF);
}

uint16_t Instruction::word_count() const noexcept
{
    return static_cast<uint16_t>(word_count_);
}

uint32_t Instruction::result_id() const noexcept
{
    return result_id_;
}

uint32_t Instruction::type_id() const noexcept
{
    return type_id_;
}

std::span<const uint32_t> Instruction::words() const noexcept
{
    return words_;
}

std::vector<uint32_t>& Instruction::words()
{
    return words_;
}

std::span<uint32_t> Instruction::mutable_words() noexcept
{
    return words_;
}

uint32_t& Instruction::opcode()
{
    // Keep opcode_ in sync with words_[0]
    opcode_ = words_.front() & 0xFFFF;
    return opcode_;
}

std::span<const Instruction::Operand> Instruction::operands() const noexcept
{
    return operands_;
}

void Instruction::set_result_id(const uint32_t id) noexcept
{
    result_id_ = id;
}

void Instruction::set_type_id(const uint32_t id) noexcept
{
    type_id_ = id;
}

void Instruction::resize(const uint16_t new_word_count)
{
    const size_t old_size = words_.size();
    words_.resize(new_word_count, 0);
    // Adjust operand offsets if we grew
    for (Instruction::Operand& op : operands_) {
        if (op.offset >= static_cast<uint32_t>(old_size)) {
            op.offset += new_word_count - old_size;
        }
    }
    word_count_ = new_word_count;
}

// ── Module ─────────────────────────────────────────────────────────────

Module::Module(const uint32_t version, const uint32_t generator,
               const uint32_t bound)
    : version_(version), generator_(generator), bound_(bound)
{
    // Reserve room in id_map_ (will be resized as we parse)
    id_map_.resize(bound, -1);
}

std::unique_ptr<Module> Module::load(const std::string_view path)
{
    std::ifstream file(std::string(path), std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + std::string(path));
    }

    const std::streamsize file_size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<uint8_t> data(static_cast<size_t>(file_size));
    if (!file.read(reinterpret_cast<char*>(data.data()), file_size)) {
        throw std::runtime_error("Failed to read file: " + std::string(path));
    }

    return load(std::span(data));
}

std::unique_ptr<Module> Module::load(const std::span<const uint8_t> data)
{
    // Validate minimum size for header
    if (data.size() < 5 * sizeof(uint32_t)) {
        throw std::runtime_error("Input too small for SPIR-V header");
    }

    // Check magic number
    const uint32_t* words = reinterpret_cast<const uint32_t*>(data.data());
    if (words[0] != MagicNumber) {
        throw std::runtime_error("Invalid SPIR-V magic number: 0x" +
                                 std::to_string(words[0]));
    }

    const uint32_t version = words[1];
    const uint32_t generator = words[2];
    const uint32_t bound = words[3];

    // Create module with estimated capacity
    std::unique_ptr<Module> module(new Module(version, generator, bound));

    // Convert bytes to word vector for C++ API
    const size_t num_words = data.size() / sizeof(uint32_t);
    std::vector<uint32_t> words_vec(num_words);
    std::memcpy(words_vec.data(), words, num_words * sizeof(uint32_t));

    // Use SpirvTools::Parse() with std::function callbacks
    spvtools::SpirvTools spirv(SPV_ENV_UNIVERSAL_1_6);

    const bool result = spirv.Parse(words_vec,
        // Header parser callback
        [&module](spv_endianness_t, const spv_parsed_header_t& hdr) -> spv_result_t {
            // Header parser updates the module's bound and id_map
            module->bound_ = hdr.bound;
            module->id_map_.resize(hdr.bound + 1, -1);
            return SPV_SUCCESS;
        },
        // Instruction parser callback
        [&module](const spv_parsed_instruction_t& parsed) -> spv_result_t {
            const uint32_t word_count = parsed.num_words;
            std::unique_ptr<Instruction> inst(new Instruction(word_count));

            // Copy words
            std::memcpy(inst->words_.data(), parsed.words,
                        word_count * sizeof(uint32_t));

            // Track IDs for lookup
            if (parsed.result_id != 0) {
                const int32_t idx =
                    static_cast<int32_t>(module->instructions_.size());
                if (static_cast<uint32_t>(parsed.result_id) <
                    module->id_map_.size()) {
                    module->id_map_[parsed.result_id] = idx;
                }
            }

            // Collect operands
            inst->opcode_ = parsed.opcode;
            inst->result_id_ = parsed.result_id;
            inst->type_id_ = parsed.type_id;

            for (uint16_t i = 0; i < parsed.num_operands; ++i) {
                const spv_parsed_operand_t& op = parsed.operands[i];
                Instruction::Operand operand;
                operand.offset = op.offset;
                operand.type = static_cast<uint32_t>(op.type);

                // Read operand value from words
                operand.value =
                    inst->words_[operand.offset]; // simplified: assumes 1 word

                inst->operands_.push_back(operand);
            }

            module->instructions_.push_back(std::move(inst));
            return SPV_SUCCESS;
        });

    if (!result) {
        throw std::runtime_error("Failed to parse SPIR-V");
    }

    return module;
}

uint32_t Module::version() const noexcept
{
    return version_;
}

uint32_t Module::generator() const noexcept
{
    return generator_;
}

uint32_t Module::bound() const noexcept
{
    return bound_;
}

const std::vector<std::unique_ptr<Instruction>>&
Module::instructions() const noexcept
{
    return instructions_;
}

template<typename Vec>
static Instruction* find_first_impl(spv::Op opcode, const Vec& vec) noexcept
{
    for (const std::unique_ptr<Instruction>& inst : vec) {
        if (inst->opcode() == opcode) {
            return inst.get();
        }
    }
    return nullptr;
}

template<typename Vec>
static Instruction* find_by_id_impl(uint32_t id, const Vec& vec,
                                     const std::vector<int32_t>& id_map) noexcept
{
    if (id < id_map.size() && id_map[id] >= 0) {
        return vec[id_map[id]].get();
    }
    return nullptr;
}

// Template for opcode-based search — Ptr defaults to shared_ptr<Instruction>
template<typename Vec, typename Ptr = std::shared_ptr<Instruction>>
static std::vector<Ptr> find_all_impl(spv::Op opcode, const Vec& vec) noexcept
{
    std::vector<Ptr> results;
    for (const std::unique_ptr<Instruction>& inst : vec) {
        if (inst->opcode() == opcode) {
            results.push_back(Ptr(inst.get(), [](Instruction*) {}));
        }
    }
    return results;
}

// Update id_map_ and bound_ after a result_id change.
void update_id_map_entry(Module& mod, uint32_t old_id,
                         uint32_t new_id, const Instruction& inst) noexcept
{
    if (old_id < static_cast<uint32_t>(mod.id_map_.size()) && mod.id_map_[old_id] >= 0) {
        mod.id_map_[old_id] = -1;
    }
    if (new_id >= mod.id_map_.size()) {
        mod.id_map_.resize(new_id + 1, -1);
    }
    if (new_id < mod.id_map_.size()) {
        std::vector<std::unique_ptr<Instruction>>::const_iterator it = std::find_if(
            mod.instructions_.cbegin(), mod.instructions_.cend(),
            [&inst](const std::unique_ptr<Instruction>& p) { return p.get() == &inst; });
        if (it != mod.instructions_.cend()) {
            mod.id_map_[new_id] =
                static_cast<int32_t>(std::distance(mod.instructions_.cbegin(), it));
        }
    }
    if (new_id >= mod.bound_) {
        mod.bound_ = new_id + 1;
    }
}

std::shared_ptr<Instruction> Module::find_by_id(const uint32_t id) noexcept
{
    if (Instruction* ptr = find_by_id_impl(id, instructions_, id_map_)) {
        return std::shared_ptr<Instruction>(ptr, [](Instruction*) {});
    }
    return nullptr;
}

std::shared_ptr<const Instruction> Module::find_by_id(const uint32_t id) const noexcept
{
    if (Instruction* ptr = find_by_id_impl(id, instructions_, id_map_)) {
        return std::shared_ptr<const Instruction>(ptr, [](Instruction*) {});
    }
    return nullptr;
}

std::shared_ptr<Instruction> Module::find_first(spv::Op opcode) noexcept
{
    if (Instruction* ptr = find_first_impl(opcode, instructions_)) {
        return std::shared_ptr<Instruction>(ptr, [](Instruction*) {});
    }
    return nullptr;
}

std::shared_ptr<const Instruction> Module::find_first(spv::Op opcode) const noexcept
{
    if (Instruction* ptr = find_first_impl(opcode, instructions_)) {
        return std::shared_ptr<const Instruction>(ptr, [](Instruction*) {});
    }
    return nullptr;
}

std::vector<std::unique_ptr<Instruction>>::iterator
Module::erase(
    std::vector<std::unique_ptr<Instruction>>::iterator it) noexcept
{
    // Invalidate id_map entries for this instruction
    const int32_t idx =
        static_cast<int32_t>(std::distance(instructions_.begin(), it));
    if (idx >= 0 && static_cast<uint32_t>(idx) < id_map_.size()) {
        const std::unique_ptr<Instruction>& inst = *it;
        if (inst->result_id() < id_map_.size()) {
            id_map_[inst->result_id()] = -1;
        }
    }
    return instructions_.erase(it);
}

std::vector<std::unique_ptr<Instruction>>::iterator
Module::insert(std::vector<std::unique_ptr<Instruction>>::iterator where,
                std::unique_ptr<Instruction> inst)
{
    // Update id_map for inserted instruction
    if (inst->result_id() < id_map_.size()) {
        id_map_[inst->result_id()] =
            static_cast<int32_t>(std::distance(instructions_.begin(), where));
    }
    if (inst->result_id() >= bound_) {
        bound_ = inst->result_id() + 1;
    }
    return instructions_.insert(where, std::move(inst));
}

void Module::modify_instruction(
    Instruction& inst,
    std::function<void(std::span<uint32_t>)> mutator) noexcept
{
    // Snapshot old state
    const uint32_t old_id = inst.result_id();

    // Apply mutation
    mutator(inst.mutable_words());

    // Update word count if it changed
    const uint16_t new_wc = static_cast<uint16_t>(inst.words().size());
    if (new_wc != inst.word_count()) {
        inst.resize(new_wc);
    }

    // Update ID map if result ID changed
    // Read the actual result_id from the modified words (field at word index 1)
    const uint32_t new_id = inst.words().size() > 1 ? inst.words()[1] : 0;
    if (new_id != old_id) {
        update_id_map_entry(*this, old_id, new_id, inst);
    }
}




void Module::replace_operand(Instruction& inst, const size_t operand_index,
                             const uint32_t value) noexcept
{
    const std::span<const Instruction::Operand>& ops = inst.operands();
    if (operand_index >= ops.size()) return;

    const uint32_t offset = ops[operand_index].offset;
    inst.mutable_words()[offset] = value;
}

// ── find_all ──────────────────────────────────────────────────────────

std::vector<std::shared_ptr<const Instruction>>
Module::find_all(const spv::Op opcode) const noexcept
{
    return find_all_impl<std::vector<std::unique_ptr<Instruction>>,
                         std::shared_ptr<const Instruction>>(opcode, instructions_);
}

std::vector<std::shared_ptr<Instruction>>
Module::find_all_mut(const spv::Op opcode) noexcept
{
    return find_all_impl<std::vector<std::unique_ptr<Instruction>>>(opcode, instructions_);
}

template<typename Vec, typename Ptr>
static std::vector<Ptr> find_all_referencing_impl(
    const uint32_t id, const Vec& vec) noexcept
{
    std::vector<Ptr> results;
    for (const std::unique_ptr<Instruction>& inst : vec) {
        if (inst->result_id() == id || inst->type_id() == id) {
            results.push_back(Ptr(inst.get(),
                [](Instruction*) {}));
            continue;
        }
        // Scan operand words
        const std::span<const Instruction::Operand>& ops = inst->operands();
        for (const Instruction::Operand& op : ops) {
            if (op.value == id) {
                results.push_back(Ptr(inst.get(),
                    [](Instruction*) {}));
                break;
            }
        }
    }
    return results;
}

// ── erase_by_id ───────────────────────────────────────────────────────

bool Module::erase_by_id(const uint32_t id) noexcept
{
    if (id < id_map_.size() && id_map_[id] >= 0) {
        const int32_t idx = id_map_[id];
        if (idx >= 0 && static_cast<uint32_t>(idx) < instructions_.size()) {
            // Verify the instruction at this index actually has the expected
            // result_id (id_map_ entries may be stale after insertions)
            if (instructions_[idx]->result_id() != id) {
                id_map_[id] = -1;
                return false;
            }
            erase(instructions_.begin() + idx);
            return true;
        }
    }
    return false;
}

// ── find_all_referencing ─────────────────────────────────────────────

// Find the first instruction matching (OpDecorate, target_id, decor)
// Returns iterator to it, or end() if not found.
static std::vector<std::unique_ptr<Instruction>>::iterator
find_decoration_it(std::vector<std::unique_ptr<Instruction>>& vec,
                   uint32_t target_id, spv::Decoration decor) noexcept
{
    for (std::vector<std::unique_ptr<Instruction>>::iterator it = vec.begin(); it != vec.end(); ++it) {
        std::unique_ptr<Instruction>& inst = *it;
        if (inst->opcode() != spv::Op::OpDecorate) continue;
        if (inst->words().size() < 3) continue;
        if (inst->words()[1] != target_id) continue;
        if (inst->words()[2] != static_cast<uint32_t>(decor)) continue;
        return it;
    }
    return vec.end();
}

std::vector<std::shared_ptr<const Instruction>>
Module::find_all_referencing(const uint32_t id) const noexcept
{
    return find_all_referencing_impl<std::vector<std::unique_ptr<Instruction>>,
                                      std::shared_ptr<const Instruction>>(id, instructions_);
}

std::vector<std::shared_ptr<Instruction>>
Module::find_all_referencing_mut(const uint32_t id) noexcept
{
    return find_all_referencing_impl<std::vector<std::unique_ptr<Instruction>>,
                                      std::shared_ptr<Instruction>>(id, instructions_);
}

// ── create_instruction ───────────────────────────────────────────────

std::unique_ptr<Instruction>
Module::create_instruction(const std::span<const uint32_t> words)
{
    if (words.size() < 2) return nullptr;

    const uint32_t raw = words[0];
    const uint32_t opcode_val = raw & 0xFFFF;
    const uint32_t word_count_raw = raw >> 16;

    // word_count_raw may encode just the count, or count|opcode
    uint32_t word_count = word_count_raw;
    if (word_count < 2) {
        word_count = static_cast<uint32_t>(words.size());
    }

    if (word_count < 2 || word_count != words.size()) {
        return nullptr;
    }

    std::unique_ptr<Instruction> inst(new Instruction(word_count));
    std::memcpy(inst->words_.data(), words.data(), word_count * sizeof(uint32_t));

    inst->opcode_ = static_cast<uint32_t>(opcode_val);
    inst->result_id_ = (word_count > 1) ? words[1] : 0u;
    inst->type_id_ = (word_count > 2) ? words[2] : 0u;

    return inst;
}

// ── remap_id_references ──────────────────────────────────────────────

void Module::remap_id_references(Instruction& inst, const uint32_t old_id,
                                 const uint32_t new_id) noexcept
{
    if (old_id == new_id) return;

    // Update id_map_ for old -> new result_id change
    if (inst.result_id_ == old_id) {
        update_id_map_entry(*this, old_id, new_id, inst);
    }

    std::span<uint32_t> w = inst.mutable_words();

    // Update cached result_id and raw words
    if (inst.result_id_ == old_id) {
        inst.set_result_id(new_id);
        if (w.size() > 1) {
            w[1] = new_id;
        }
    }

    // Update cached type_id
    if (inst.type_id_ == old_id) {
        inst.set_type_id(new_id);
        if (w.size() > 2) {
            w[2] = new_id;
        }
    }

    // Update all operand words
    for (Instruction::Operand& op : inst.operands_) {
        if (op.value == old_id) {
            w[op.offset] = new_id;
            op.value = new_id;
        }
    }
}

void Module::add_decoration(uint32_t target_id, spv::Decoration decor,
                            std::span<const uint32_t> operands)
{
    // Check if an existing OpDecorate matches
    std::vector<std::unique_ptr<Instruction>>::iterator it = find_decoration_it(instructions_, target_id, decor);
    if (it != instructions_.end()) {
        // Found matching decoration — append additional operands
        std::unique_ptr<Instruction>& inst = *it;
        for (const uint32_t val : operands) {
            const uint32_t offset = static_cast<uint32_t>(inst->words_.size());
            inst->words_.push_back(val);

            Instruction::Operand op;
            op.offset = offset;
            op.value = val;
            op.type = 0;
            inst->operands_.push_back(op);
        }

        // Update word count in the first word
        inst->mutable_words()[0] =
            (static_cast<uint32_t>(inst->word_count() + operands.size()) << 16) |
            (inst->opcode() & 0xFFFF);
        inst->resize(static_cast<uint16_t>(inst->words().size()));
        return;
    }

    // No matching decoration — create new OpDecorate
    // Word layout: [opcode+count, target_id, decor, ...operands]
    const uint16_t wc = static_cast<uint16_t>(3 + operands.size());
    std::unique_ptr<Instruction> new_inst(new Instruction(wc));
    new_inst->mutable_words()[0] =
        (static_cast<uint32_t>(wc) << 16) | spv::Op::OpDecorate;
    new_inst->mutable_words()[1] = target_id;
    new_inst->mutable_words()[2] = static_cast<uint32_t>(decor);
    for (size_t i = 0; i < operands.size(); ++i) {
        new_inst->mutable_words()[3 + i] = operands[i];
    }

    // Insert after OpMemoryModel (which is typically near the start)
    std::vector<std::unique_ptr<Instruction>>::iterator mm_it = instructions_.begin();
    for (; mm_it != instructions_.end(); ++mm_it) {
        if (*mm_it && (*mm_it)->opcode() == spv::Op::OpMemoryModel) {
            ++mm_it;
            break;
        }
    }
    const int32_t insert_pos = static_cast<int32_t>(
        std::distance(instructions_.begin(), mm_it));
    insert(mm_it, std::move(new_inst));

    // Shift all id_map_ entries after insertion point
    for (int32_t& entry : id_map_) {
        if (entry >= insert_pos) {
            entry += 1;
        }
    }
}

bool Module::remove_decoration(uint32_t target_id, spv::Decoration decor)
{
    std::vector<std::unique_ptr<Instruction>>::iterator it = find_decoration_it(instructions_, target_id, decor);
    if (it != instructions_.end()) {
        erase(it);
        return true;
    }
    return false;
}

std::span<const uint32_t> Module::find_decoration(uint32_t target_id,
                                                  spv::Decoration decor) const noexcept
{
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        if (inst->opcode() != spv::Op::OpDecorate) continue;
        // OpDecorate: words[1] = target_id (spirv-tools sets result_id=0)
        if (inst->words()[1] != target_id) continue;
        if (inst->words()[2] != static_cast<uint32_t>(decor)) continue;

        // Return operands starting at word[3]
        return {inst->words().data() + 3,
                static_cast<size_t>(inst->word_count()) - 3};
    }
    return {};
}

std::vector<uint8_t> Module::serialize() const
{
    // Collect all words from instructions
    std::vector<uint32_t> output_words;
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        const auto& w = inst->words();
        output_words.insert(output_words.end(), w.begin(), w.end());
    }

    // Build final binary: prepend header
    const size_t total_size =
        output_words.size() * sizeof(uint32_t) + 5 * sizeof(uint32_t);
    std::vector<uint8_t> binary;
    binary.reserve(total_size);

    // Write header (5 words = 20 bytes)
    // Use the stored bound from the original parsed header rather than
    // output_words.size() (total instruction word count), so that a
    // serialize -> reload -> serialize round-trip produces identical
    // output.
    const uint32_t header[5] = {
        MagicNumber,
        version_,
        generator_,
        bound_,
        0 // schema
    };
    binary.insert(binary.end(),
                  reinterpret_cast<const uint8_t*>(header),
                  reinterpret_cast<const uint8_t*>(header) + sizeof(header));

    // Resize to total size FIRST so that subsequent memcpy doesn't get
    // overwritten by resize's zero-fill
    binary.resize(total_size);

    // Write instruction words
    std::memcpy(binary.data() + 20, output_words.data(),
                output_words.size() * sizeof(uint32_t));

    return binary;
}

bool Module::save(const std::string_view path) const
{
    const std::vector<uint8_t> binary = serialize();
    std::ofstream file(std::string(path), std::ios::binary);
    if (!file.is_open()) {
        return false;
    }
    file.write(reinterpret_cast<const char*>(binary.data()),
               static_cast<std::streamsize>(binary.size()));
    return file.good();
}

void Module::clear()
{
    instructions_.clear();
    id_map_.clear();
    bound_ = 0;
}

bool Module::validate() const noexcept
{
    return validate_string().empty();
}

std::string Module::validate_string() const noexcept
{
    try {
        const std::vector<uint8_t> binary = serialize();
        if (binary.size() % sizeof(uint32_t) != 0) return "binary size not word-aligned";

        // Copy words into a properly aligned vector
        const size_t word_count = binary.size() / sizeof(uint32_t);
        std::vector<uint32_t> words(word_count);
        std::memcpy(words.data(), binary.data(), binary.size());

        spv_context_t* context = spvContextCreate(SPV_ENV_UNIVERSAL_1_6);
        if (!context) return "spvContextCreate returned nullptr";
        spv_const_binary_t bin = {words.data(), word_count};
        spv_diagnostic_t* diag = nullptr;
        const bool valid = spvValidate(context, &bin, &diag) == SPV_SUCCESS;
        std::string msg;
        if (!valid && diag && diag->error) {
            msg = diag->error;
        }
        if (diag) spvDiagnosticDestroy(diag);
        spvContextDestroy(context);
        return valid ? "" : msg;
    } catch (...) {
        return "validate() threw exception";
    }
}

std::string Module::dump() const noexcept
{
    std::ostringstream out;
    out << "Module: version=0x" << std::hex << version_
        << " generator=0x" << generator_
        << " bound=" << std::dec << bound_
        << " instructions=" << instructions_.size() << "\n";

    size_t word_offset = 0;
    for (size_t idx = 0; idx < instructions_.size(); ++idx) {
        const Instruction& inst = *instructions_[idx];
        const std::span<const uint32_t> w = inst.words();
        const uint32_t raw = w.empty() ? 0 : w[0];
        const uint16_t wc = static_cast<uint16_t>(raw >> 16);
        const uint16_t op = static_cast<uint16_t>(raw & 0xFFFF);
        const uint32_t rid = inst.result_id();
        const uint32_t tid = inst.type_id();

        out << "  [" << idx << "] word=" << word_offset
            << " wc=" << wc
            << " op=" << op
            << " (0x" << std::hex << op << std::dec << ")"
            << " result_id=" << rid
            << " type_id=" << tid << "\n";
        if (wc > 0 && !w.empty()) {
            out << "    words=[";
            for (uint16_t i = 0; i < wc; ++i) {
                out << w[i];
                if (i + 1 < wc) out << ", ";
            }
            out << "]\n";
        }
        word_offset += wc;
    }
    return out.str();
}

std::string Module::verify_integrity() const noexcept
{
    // 1. Check every instruction's word_count matches words().size()
    for (size_t idx = 0; idx < instructions_.size(); ++idx) {
        const Instruction& inst = *instructions_[idx];
        if (inst.words().size() != inst.word_count()) {
            std::ostringstream err;
            err << "instruction[" << idx << "]: word_count="
                << inst.word_count() << " but words().size()="
                << inst.words().size();
            return err.str();
        }
    }

    // 2. Check id_map_ entries point to valid instructions with correct result_id
    for (uint32_t id = 0; id < static_cast<uint32_t>(id_map_.size()); ++id) {
        int32_t entry = id_map_[id];
        if (entry >= 0 && static_cast<size_t>(entry) < instructions_.size()) {
            const Instruction* inst = instructions_[entry].get();
            if (inst->result_id() != id) {
                std::ostringstream err;
                err << "id_map_[" << id << "]=" << entry
                    << " but instruction at index " << entry
                    << " has result_id=" << inst->result_id();
                return err.str();
            }
        }
    }

    // 3. Check bound_ >= all known IDs
    for (uint32_t id = 0; id < static_cast<uint32_t>(id_map_.size()); ++id) {
        int32_t entry = id_map_[id];
        if (entry >= 0 && static_cast<size_t>(entry) < instructions_.size()) {
            if (id >= bound_) {
                std::ostringstream err;
                err << "bound_=" << bound_ << " but id_map_ references id=" << id;
                return err.str();
            }
        }
    }

    // 4. Check that serialized binary has consistent word counts
    std::vector<uint32_t> output_words;
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        output_words.insert(output_words.end(), inst->words().begin(),
                            inst->words().end());
    }
    size_t word_offset = 5; // after 5-word header
    size_t inst_idx = 0;
    for (const std::unique_ptr<Instruction>& inst : instructions_) {
        if (word_offset >= output_words.size()) break;
        const uint16_t wc = static_cast<uint16_t>(inst->word_count());
        if (wc == 0) {
            std::ostringstream err;
            err << "serialized instruction[" << inst_idx << "]: word_count=0";
            return err.str();
        }
        if (word_offset + wc > output_words.size()) {
            std::ostringstream err;
            err << "serialized instruction[" << inst_idx << "] at word " << word_offset
                << ": wc=" << wc << " but only "
                << output_words.size() - word_offset << " words remain";
            return err.str();
        }
        word_offset += wc;
        ++inst_idx;
    }

    return "";
}

uint32_t get_storage_class(const Instruction& inst) noexcept
{
    auto it = std::find_if(
        inst.operands().begin(), inst.operands().end(),
        [](const Instruction::Operand& op) {
            return op.type == static_cast<uint32_t>(
                spv_operand_type_t::SPV_OPERAND_TYPE_STORAGE_CLASS);
        });
    return it != inst.operands().end() ? inst.words()[it->offset] : 0;
}

bool is_descriptor_storage_class(uint32_t sc) noexcept
{
    return sc == spv::StorageClassUniformConstant ||
           sc == spv::StorageClassUniform ||
           sc == spv::StorageClassStorageBuffer ||
           sc == spv::StorageClassInput ||
           sc == spv::StorageClassOutput;
}

uint32_t find_next_id(Module& module) noexcept
{
    uint32_t id = module.bound_;
    while (id < module.id_map_.size() && module.id_map_[id] >= 0) {
        ++id;
    }
    if (id >= module.id_map_.size()) {
        module.id_map_.resize(id + 1, -1);
    }
    module.bound_ = id + 1;
    return id;
}

} // namespace spirv_rewriter
