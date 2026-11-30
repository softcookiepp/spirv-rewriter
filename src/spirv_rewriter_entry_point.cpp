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

#include "spirv_rewriter/spirv_rewriter_entry_point.hpp"

#include <algorithm>

namespace spirv_rewriter {

// Extract the name string from an OpEntryPoint instruction.
// OpEntryPoint word layout:
//   [opcode+count, execution_model, function_id, name(UTF-8), ...interface_ids]
static std::string extract_entry_point_name(const Instruction& inst) {
    const auto& words = inst.words();
    if (words.size() < 4) return {};

    // Name starts at word[3] and is null-terminated UTF-8.
    // It may span multiple words if the name is longer than 31 chars.
    std::string name_str;
    for (size_t i = 3; i < words.size(); ++i) {
        uint32_t word = words[i];
        const uint8_t* bytes = reinterpret_cast<const uint8_t*>(&word);
        for (int j = 0; j < 4; ++j) {
            if (bytes[j] == '\0') {
                return name_str;
            }
            name_str += static_cast<char>(bytes[j]);
        }
    }
    return name_str;
}

// Find the index of the name string start (word[3]).
// Interface IDs follow the name string.
static size_t find_interface_start(const Instruction& inst) {
    const auto& words = inst.words();
    // Skip past the null-terminated name starting at word[3]
    for (size_t i = 3; i < words.size(); ++i) {
        uint32_t word = words[i];
        const uint8_t* bytes = reinterpret_cast<const uint8_t*>(&word);
        for (int j = 0; j < 4; ++j) {
            if (bytes[j] == '\0') {
                // Name ends here; next word is the first interface ID
                return i + 1;
            }
        }
    }
    return 0;
}

// ── Entry point queries ────────────────────────────────────────────

std::vector<EntryPoint> entry_points(const Module& module) {
    std::vector<EntryPoint> result;

    for (const auto& inst : module) {
        if (inst->opcode() != spv::Op::OpEntryPoint) continue;

        const auto& words = inst->words();
        if (words.size() < 4) continue;

        EntryPoint ep;
        ep.execution_model =
            static_cast<spv::ExecutionModel>(words[1]);
        ep.function_id = words[2];
        ep.name = std::string(extract_entry_point_name(*inst));

        // Interface IDs follow the null-terminated name
        size_t iface_start = find_interface_start(*inst);
        for (size_t i = iface_start; i < words.size(); ++i) {
            ep.interface_ids.push_back(words[i]);
        }

        result.push_back(std::move(ep));
    }

    return result;
}

std::optional<EntryPoint> find_entry_point(const Module& module,
                                           uint32_t function_id) {
    for (const auto& inst : module) {
        if (inst->opcode() != spv::Op::OpEntryPoint) continue;
        const auto& words = inst->words();
        if (words.size() >= 3 && words[2] == function_id) {
            // Reuse entry_points() to build the full struct
            auto eps = entry_points(module);
            for (auto& ep : eps) {
                if (ep.function_id == function_id) return ep;
            }
            return std::nullopt;
        }
    }
    return std::nullopt;
}

std::optional<EntryPoint> find_entry_point_by_name(const Module& module,
                                                   std::string_view name) {
    for (auto& ep : entry_points(module)) {
        if (ep.name == name) {
            return ep;
        }
    }
    return std::nullopt;
}

// ── Entry point mutation ───────────────────────────────────────────

bool rename_entry_point(Module& module, std::string_view old_name,
                        std::string_view new_name) {
    for (auto& inst : module) {
        if (inst->opcode() != spv::Op::OpEntryPoint) continue;

        // Extract name from words
        std::string current_name = std::string(extract_entry_point_name(*inst));
        if (current_name != old_name) continue;

        // Find where the null terminator is in the instruction words
        const auto& words = inst->words();
        size_t name_end_word = 0;
        size_t null_byte_in_word = 0;
        bool found = false;
        size_t total_available = 0; // total bytes available for the name

        for (size_t i = 3; i < words.size(); ++i) {
            uint32_t word = words[i];
            const uint8_t* bytes = reinterpret_cast<const uint8_t*>(&word);
            for (int j = 0; j < 4; ++j) {
                if (bytes[j] == '\0') {
                    name_end_word = i;
                    null_byte_in_word = static_cast<size_t>(j);
                    // Calculate total available bytes for the name
                    total_available = (i - 3) * 4 + j;
                    found = true;
                    goto done;
                }
                size_t pos = (i - 3) * 4 + j;
                if (pos >= old_name.size()) {
                    // Name is longer than old_name; the null terminator
                    // is within this word
                    name_end_word = i;
                    null_byte_in_word = static_cast<size_t>(j);
                    total_available = (i - 3) * 4 + j;
                    found = true;
                    goto done;
                }
            }
        }
    done:
        if (!found) continue;

        // Calculate the total bytes available in this instruction for the name
        const size_t total_bytes = (words.size() - 3) * 4;

        // Copy new name into the instruction words (truncate if too long)
        size_t write_offset = 0;
        for (size_t i = 0; i < new_name.size() && write_offset < total_bytes - 1; ++i) {
            const uint8_t byte = static_cast<uint8_t>(new_name[i]);
            const size_t word_idx = 3 + write_offset / 4;
            const size_t byte_idx = write_offset % 4;
            uint32_t& word = inst->mutable_words()[word_idx];
            uint8_t* word_bytes = reinterpret_cast<uint8_t*>(&word);
            word_bytes[byte_idx] = byte;
            write_offset++;
        }

        // Null-terminate at the end of available space
        if (write_offset < total_bytes) {
            const size_t word_idx = 3 + write_offset / 4;
            const size_t byte_idx = write_offset % 4;
            uint32_t& word = inst->mutable_words()[word_idx];
            uint8_t* word_bytes = reinterpret_cast<uint8_t*>(&word);
            word_bytes[byte_idx] = '\0';
        }

        return true;
    }

    return false;
}

bool remove_entry_point(Module& module, uint32_t function_id) {
    bool removed = false;

    // Remove the OpEntryPoint instruction
    for (auto it = module.begin(); it != module.end(); ++it) {
        if ((*it)->opcode() != spv::Op::OpEntryPoint) continue;
        const auto& words = (*it)->words();
        if (words.size() >= 3 && words[2] == function_id) {
            it = module.erase(it);
            removed = true;
            break;
        }
    }

    // Remove associated OpExecutionMode instructions
    if (removed) {
        for (auto it = module.begin(); it != module.end(); ) {
            if ((*it)->opcode() == spv::Op::OpExecutionMode) {
                const auto& words = (*it)->words();
                if (words.size() >= 3 && words[2] == function_id) {
                    it = module.erase(it);
                } else {
                    ++it;
                }
            } else {
                ++it;
            }
        }
    }

    return removed;
}

bool remove_entry_point_by_name(Module& module, std::string_view name) {
    for (auto it = module.begin(); it != module.end(); ) {
        if ((*it)->opcode() != spv::Op::OpEntryPoint) {
            ++it;
            continue;
        }
        const std::string current_name = std::string(extract_entry_point_name(**it));
        if (current_name == name) {
            const auto& words = (*it)->words();
            uint32_t function_id = (words.size() >= 3) ? words[2] : 0;
            it = module.erase(it);

            // Remove associated OpExecutionMode instructions
            for (auto it2 = module.begin(); it2 != module.end(); ) {
                if ((*it2)->opcode() == spv::Op::OpExecutionMode) {
                    const auto& words2 = (*it2)->words();
                    if (words2.size() >= 3 && words2[2] == function_id) {
                        it2 = module.erase(it2);
                    } else {
                        ++it2;
                    }
                } else {
                    ++it2;
                }
            }
            return true;
        }
    }

    return false;
}

} // namespace spirv_rewriter
