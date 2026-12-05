#include "spirv_rewriter/spirv_rewriter.hpp"
#include "tests/test-shader-src/runtime/bitfield_insert_spv.h"
#include <cstdio>
#include <unordered_map>

int main()
{
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(bitfield_insert_spv.data()),
                  bitfield_insert_spv.size() * sizeof(uint32_t)));
    if (!module) {
        fprintf(stderr, "Failed to load module\n");
        return 1;
    }

    fprintf(stderr, "Module bound=%u, instructions=%zu\n", module->bound(), module->instructions().size());

    // Count how many times each result_id appears
    std::unordered_map<uint32_t, int> id_counts;
    std::unordered_map<uint32_t, std::string> id_names;
    
    for (const auto& inst : module->instructions())
    {
        uint32_t rid = inst->result_id();
        id_counts[rid]++;
        if (id_counts[rid] == 1) {
            id_names[rid] = inst->instruction_name();
        }
    }

    fprintf(stderr, "\nDuplicate result IDs:\n");
    for (const auto& [id, count] : id_counts)
    {
        if (count > 1) {
            fprintf(stderr, "  ID %u: appears %d times (opcode: %s)\n", id, count, id_names[id].c_str());
        }
    }

    fprintf(stderr, "\nAll result IDs used in module:\n");
    for (const auto& inst : module->instructions())
    {
        if (inst->result_id() > 0) {
            fprintf(stderr, "  ID %u: %s\n", inst->result_id(), inst->instruction_name());
        }
    }

    return 0;
}
