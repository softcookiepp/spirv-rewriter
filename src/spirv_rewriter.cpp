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

#include "spirv_rewriter/spirv_rewriter.hpp"

#include <spirv-tools/libspirv.h>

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
    : word_count_(word_count), opcode_(0), result_id_(0), type_id_(0) {
    words_.resize(word_count, 0);
}

spv::Op Instruction::opcode() const noexcept {
    // Opcode is in the high 16 bits of the first word.
    return static_cast<spv::Op>(words_.front() >> 16);
}

uint16_t Instruction::word_count() const noexcept {
    return static_cast<uint16_t>(word_count_);
}

uint32_t Instruction::result_id() const noexcept {
    return result_id_;
}

uint32_t Instruction::type_id() const noexcept {
    return type_id_;
}

std::span<const uint32_t> Instruction::words() const noexcept {
    return words_;
}

std::span<uint32_t> Instruction::mutable_words() noexcept {
    return words_;
}

std::span<const Instruction::Operand> Instruction::operands() const noexcept {
    return operands_;
}

void Instruction::set_result_id(const uint32_t id) noexcept {
    result_id_ = id;
}

void Instruction::set_type_id(const uint32_t id) noexcept {
    type_id_ = id;
}

void Instruction::resize(const uint16_t new_word_count) {
    const auto old_size = words_.size();
    words_.resize(new_word_count, 0);
    // Adjust operand offsets if we grew
    for (auto& op : operands_) {
        if (op.offset >= static_cast<uint32_t>(old_size)) {
            op.offset += new_word_count - old_size;
        }
    }
    word_count_ = new_word_count;
}

// ── Module ─────────────────────────────────────────────────────────────

Module::Module(const uint32_t version, const uint32_t generator,
               const uint32_t bound)
    : version_(version), generator_(generator), bound_(bound) {
    // Reserve room in id_map_ (will be resized as we parse)
    id_map_.resize(bound, -1);
}

std::unique_ptr<Module> Module::load(const std::string_view path) {
    std::ifstream file(std::string(path), std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open file: " + std::string(path));
    }

    const auto file_size = file.tellg();
    file.seekg(0, std::ios::beg);

    std::vector<uint8_t> data(static_cast<size_t>(file_size));
    if (!file.read(reinterpret_cast<char*>(data.data()), file_size)) {
        throw std::runtime_error("Failed to read file: " + std::string(path));
    }

    return load(std::span(data));
}

std::unique_ptr<Module> Module::load(const std::span<const uint8_t> data) {
    // Validate minimum size for header
    if (data.size() < 5 * sizeof(uint32_t)) {
        throw std::runtime_error("Input too small for SPIR-V header");
    }

    // Check magic number
    const auto* words = reinterpret_cast<const uint32_t*>(data.data());
    if (words[0] != MagicNumber) {
        throw std::runtime_error("Invalid SPIR-V magic number: 0x" +
                                 std::to_string(words[0]));
    }

    const uint32_t version = words[1];
    const uint32_t generator = words[2];
    const uint32_t bound = words[3];

    // Create module with estimated capacity
    auto module = std::unique_ptr<Module>(new Module(version, generator, bound));

    // Parse using SPIRV-Tools callback parser
    spv_diagnostic diagnostic = nullptr;
    const spv_result_t result = spvBinaryParse(
        spvContextCreate(SPV_ENV_UNIVERSAL_1_6),
        module.get(),
        words,
        data.size() / sizeof(uint32_t),
        // Header parser callback
        [](void* user_data, spv_endianness_t, uint32_t magic, uint32_t version,
           uint32_t generator, uint32_t bound, uint32_t) -> spv_result_t {
            auto* mod = static_cast<Module*>(user_data);
            // Version and generator already set in constructor
            mod->bound_ = bound;
            // Resize id_map to actual bound
            mod->id_map_.resize(bound + 1, -1);
            return SPV_SUCCESS;
        },
        // Instruction parser callback
        [](void* user_data, const spv_parsed_instruction_t* parsed) -> spv_result_t {
            auto* module = static_cast<Module*>(user_data);

            const uint32_t word_count = parsed->num_words;
            auto inst = std::unique_ptr<Instruction>(new Instruction(word_count));

            // Copy words
            std::memcpy(inst->words_.data(), parsed->words,
                        word_count * sizeof(uint32_t));

            // Track IDs for lookup
            if (parsed->result_id != 0) {
                const int32_t idx =
                    static_cast<int32_t>(module->instructions_.size());
                if (static_cast<uint32_t>(parsed->result_id) <
                    module->id_map_.size()) {
                    module->id_map_[parsed->result_id] = idx;
                }
            }
            if (parsed->type_id != 0) {
                const int32_t idx =
                    static_cast<int32_t>(module->instructions_.size());
                if (static_cast<uint32_t>(parsed->type_id) <
                    module->id_map_.size()) {
                    module->id_map_[parsed->type_id] = idx;
                }
            }

            // Collect operands
            inst->opcode_ = parsed->opcode;
            inst->result_id_ = parsed->result_id;
            inst->type_id_ = parsed->type_id;

            for (uint16_t i = 0; i < parsed->num_operands; ++i) {
                const auto& op = parsed->operands[i];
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
        },
        &diagnostic);

    if (diagnostic) {
        spvDiagnosticDestroy(diagnostic);
    }

    if (result != SPV_SUCCESS) {
        throw std::runtime_error("Failed to parse SPIR-V: error code " +
                                 std::to_string(result));
    }

    return module;
}

uint32_t Module::version() const noexcept {
    return version_;
}

uint32_t Module::generator() const noexcept {
    return generator_;
}

uint32_t Module::bound() const noexcept {
    return bound_;
}

const std::vector<std::unique_ptr<Instruction>>&
Module::instructions() const noexcept {
    return instructions_;
}

template<typename Vec>
static Instruction* find_first_impl(spv::Op opcode, const Vec& vec) noexcept {
    for (auto& inst : vec) {
        if (inst->opcode() == opcode) {
            return inst.get();
        }
    }
    return nullptr;
}

std::shared_ptr<Instruction> Module::find_by_id(const uint32_t id) noexcept {
    if (id < id_map_.size() && id_map_[id] >= 0) {
        auto* ptr = instructions_[id_map_[id]].get();
        return std::shared_ptr<Instruction>(ptr, [](Instruction*) {});
    }
    return nullptr;
}

std::shared_ptr<const Instruction> Module::find_by_id(const uint32_t id) const noexcept {
    if (id < id_map_.size() && id_map_[id] >= 0) {
        auto* ptr = instructions_[id_map_[id]].get();
        return std::shared_ptr<const Instruction>(ptr, [](Instruction*) {});
    }
    return nullptr;
}

std::shared_ptr<Instruction> Module::find_first(spv::Op opcode) noexcept {
    if (Instruction* ptr = find_first_impl(opcode, instructions_)) {
        return std::shared_ptr<Instruction>(ptr, [](Instruction*) {});
    }
    return nullptr;
}

std::shared_ptr<const Instruction> Module::find_first(spv::Op opcode) const noexcept {
    if (Instruction* ptr = find_first_impl(opcode, instructions_)) {
        return std::shared_ptr<const Instruction>(ptr, [](Instruction*) {});
    }
    return nullptr;
}

auto Module::erase(
    std::vector<std::unique_ptr<Instruction>>::iterator it) noexcept {
    // Invalidate id_map entries for this instruction
    const auto idx =
        static_cast<int32_t>(std::distance(instructions_.begin(), it));
    if (idx >= 0 && static_cast<uint32_t>(idx) < id_map_.size()) {
        const auto& inst = *it;
        if (inst->result_id() < id_map_.size()) {
            id_map_[inst->result_id()] = -1;
        }
        if (inst->type_id() < id_map_.size()) {
            id_map_[inst->type_id()] = -1;
        }
    }
    return instructions_.erase(it);
}

auto Module::insert(std::vector<std::unique_ptr<Instruction>>::iterator where,
                    std::unique_ptr<Instruction> inst) {
    // Update id_map for inserted instruction
    if (inst->result_id() < id_map_.size()) {
        id_map_[inst->result_id()] =
            static_cast<int32_t>(std::distance(instructions_.begin(), where));
    }
    if (inst->type_id() < id_map_.size()) {
        id_map_[inst->type_id()] =
            static_cast<int32_t>(std::distance(instructions_.begin(), where));
    }
    return instructions_.insert(where, std::move(inst));
}

std::vector<uint8_t> Module::serialize() const {
    // Collect all words from instructions
    std::vector<uint32_t> output_words;
    output_words.reserve(64);

    for (const auto& inst : instructions_) {
        output_words.insert(output_words.end(), inst->words_.begin(),
                            inst->words_.end());
    }

    // Build final binary: prepend header
    std::vector<uint8_t> binary;
    binary.reserve(output_words.size() * sizeof(uint32_t) + 5 * sizeof(uint32_t));

    // Write header (5 words = 20 bytes)
    const uint32_t header[5] = {
        MagicNumber,
        version_,
        generator_,
        static_cast<uint32_t>(output_words.size()), // bound
        0 // schema
    };
    binary.insert(binary.end(),
                  reinterpret_cast<const uint8_t*>(header),
                  reinterpret_cast<const uint8_t*>(header) + sizeof(header));

    // Write instruction words
    for (const auto word : output_words) {
        binary.insert(binary.end(),
                      reinterpret_cast<const uint8_t*>(&word),
                      reinterpret_cast<const uint8_t*>(&word) + sizeof(word));
    }

    return binary;
}

bool Module::save(const std::string_view path) const {
    const auto binary = serialize();
    std::ofstream file(std::string(path), std::ios::binary);
    if (!file.is_open()) {
        return false;
    }
    file.write(reinterpret_cast<const char*>(binary.data()),
               static_cast<std::streamsize>(binary.size()));
    return file.good();
}

bool validate(const Module& module) noexcept {
    const auto binary = module.serialize();
    spv_diagnostic diagnostic = nullptr;
    const auto context = spvContextCreate(SPV_ENV_UNIVERSAL_1_6);
    const spv_result_t result = spvValidateBinary(
        context,
        reinterpret_cast<const uint32_t*>(binary.data()),
        binary.size() / sizeof(uint32_t),
        &diagnostic);
    if (diagnostic) spvDiagnosticDestroy(diagnostic);
    spvContextDestroy(context);
    return result == SPV_SUCCESS;
}

} // namespace spirv_rewriter
