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

namespace spirv_rewriter {

// ── Helpers ────────────────────────────────────────────────────────

// Parse an OpEntryPoint instruction: extract name (up to null terminator)
// and find the word index of the first interface ID.
// Returns {name, interface_start_word_index} or nullopt if malformed.
static std::optional<std::pair<std::string, size_t>> parse_entry_point_words(
    const Instruction& inst)
{
    const auto& words = inst.words();
    if (words.size() < 4) return std::nullopt;

    std::string name_str;
    size_t interface_start = words.size();  // default: no interface

    auto scan_bytes = [&](const uint8_t* bytes, size_t word_idx) -> bool {
        for (int j = 0; j < 4; ++j) {
            if (bytes[j] == '\0') {
                interface_start = word_idx + 1;
                return true;
            }
            name_str += static_cast<char>(bytes[j]);
        }
        return false;
    };

    for (size_t i = 3; i < words.size(); ++i) {
        uint32_t word = words[i];
        const uint8_t* bytes = reinterpret_cast<const uint8_t*>(&word);
        if (scan_bytes(bytes, i)) {
            break;
        }
    }

    return std::make_pair(std::move(name_str), interface_start);
}

// ── Entry point queries ────────────────────────────────────────────

std::vector<EntryPoint> entry_points(const Module& module)
{
    std::vector<EntryPoint> result;

    for (const std::unique_ptr<Instruction>& inst : module) {
        if (inst->opcode() != spv::Op::OpEntryPoint) continue;

        std::optional<std::pair<std::string, size_t>> parsed = parse_entry_point_words(*inst);
        if (!parsed) continue;

        const auto& words = inst->words();
        EntryPoint ep;
        ep.execution_model =
            static_cast<spv::ExecutionModel>(words[1]);
        ep.function_id = words[2];
        ep.name = std::move(parsed->first);

        for (size_t i = parsed->second; i < words.size(); ++i) {
            ep.interface_ids.push_back(words[i]);
        }

        result.push_back(std::move(ep));
    }

    return result;
}

std::optional<EntryPoint> find_entry_point(const Module& module,
                                           uint32_t function_id)
{
    for (const std::unique_ptr<Instruction>& inst : module) {
        if (inst->opcode() != spv::Op::OpEntryPoint) continue;
        const auto& words = inst->words();
        if (words.size() >= 3 && words[2] == function_id) {
            std::optional<std::pair<std::string, size_t>> parsed = parse_entry_point_words(*inst);
            if (!parsed) continue;

            // Build the entry point directly instead of re-scanning the module.
            EntryPoint ep;
            ep.execution_model = static_cast<spv::ExecutionModel>(words[1]);
            ep.function_id = words[2];
            ep.name = std::move(parsed->first);
            for (size_t i = parsed->second; i < words.size(); ++i) {
                ep.interface_ids.push_back(words[i]);
            }
            return ep;
        }
    }
    return std::nullopt;
}

std::optional<EntryPoint> find_entry_point_by_name(const Module& module,
                                                   std::string_view name)
{
    for (const EntryPoint& ep : entry_points(module)) {
        if (ep.name == name) {
            return ep;
        }
    }
    return std::nullopt;
}

// ── Entry point mutation ───────────────────────────────────────────

bool rename_entry_point(Module& module, std::string_view old_name,
                        std::string_view new_name)
{
    for (std::unique_ptr<Instruction>& inst : module) {
        if (inst->opcode() != spv::Op::OpEntryPoint) continue;

        std::optional<std::pair<std::string, size_t>> parsed = parse_entry_point_words(*inst);
        if (!parsed || parsed->first != old_name) continue;

        const auto& words = inst->words();
        const size_t total_bytes = (words.size() - 3) * 4;

        // Write a single byte at the given offset into the instruction words.
        auto write_byte = [&](size_t offset, uint8_t byte) {
            const size_t word_idx = 3 + offset / 4;
            const size_t byte_idx = offset % 4;
            uint8_t* word_bytes = reinterpret_cast<uint8_t*>(&inst->mutable_words()[word_idx]);
            word_bytes[byte_idx] = byte;
        };

        // Copy new name into instruction words (truncate if too long).
        size_t write_offset = 0;
        for (size_t i = 0; i < new_name.size() && write_offset < total_bytes - 1; ++i) {
            write_byte(write_offset, static_cast<uint8_t>(new_name[i]));
            write_offset++;
        }

        // Null-terminate at the end of available space.
        if (write_offset < total_bytes) {
            write_byte(write_offset, '\0');
        }

        return true;
    }

    return false;
}

// Remove all OpExecutionMode instructions referencing the given function ID.
static void remove_execution_modes_for_function(Module& module,
                                                uint32_t function_id) noexcept
{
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

bool remove_entry_point(Module& module, uint32_t function_id)
{
    bool removed = false;

    for (auto it = module.begin(); it != module.end(); ++it) {
        if ((*it)->opcode() != spv::Op::OpEntryPoint) continue;
        const auto& words = (*it)->words();
        if (words.size() >= 3 && words[2] == function_id) {
            it = module.erase(it);
            removed = true;
            break;
        }
    }

    if (removed) {
        remove_execution_modes_for_function(module, function_id);
    }

    return removed;
}

bool remove_entry_point_by_name(Module& module, std::string_view name)
{
    for (auto it = module.begin(); it != module.end(); ) {
        if ((*it)->opcode() != spv::Op::OpEntryPoint) {
            ++it;
            continue;
        }
        std::optional<std::pair<std::string, size_t>> parsed = parse_entry_point_words(**it);
        if (!parsed || parsed->first != name) {
            ++it;
            continue;
        }
        const auto& words = (*it)->words();
        uint32_t function_id = (words.size() >= 3) ? words[2] : 0;
        it = module.erase(it);
        remove_execution_modes_for_function(module, function_id);
        return true;
    }

    return false;
}

} // namespace spirv_rewriter
