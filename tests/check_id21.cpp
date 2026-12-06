#include <iostream>
#include <vector>
#include <cstdint>
#include <span>
#include <set>
#include "spirv_rewriter/spirv_rewriter.hpp"

#include "test-shader-src/runtime/bitfield_insert_spv.h"

int main()
{
    auto module = spirv_rewriter::Module::load(
        std::span(reinterpret_cast<const uint8_t*>(bitfield_insert_spv.data()),
                  bitfield_insert_spv.size() * sizeof(uint32_t)));
    
    if (!module) {
        std::cerr << "Failed to load\n";
        return 1;
    }
    
    // Print all result_ids in the module
    std::cout << "Module bound: " << module->bound() << "\n";
    
    // Collect all result IDs using linear scan (id_map_ removed)
    std::set<uint32_t> result_ids;
    std::cout << "\nAll result_ids in module:\n";
    for (const auto& inst : module->instructions()) {
        result_ids.insert(inst->result_id());
        std::cout << "  ID " << inst->result_id() << ": " << inst->instruction_name() 
                  << " type_id=" << inst->type_id() << "\n";
    }
    std::cout << "\nTotal unique result IDs: " << result_ids.size() << "\n";
    
    // Find gaps (IDs in [1, bound) not present)
    std::cout << "\nGaps in ID space:\n";
    for (uint32_t id = 1; id < module->bound(); ++id) {
        if (result_ids.find(id) == result_ids.end()) {
            std::cout << "  " << id << "\n";
        }
    }
    
    return 0;
}
