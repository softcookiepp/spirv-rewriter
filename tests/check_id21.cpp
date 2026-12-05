#include <iostream>
#include <vector>
#include <cstdint>
#include <span>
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
    std::cout << "id_map size: " << module->id_map().size() << "\n";
    std::cout << "\nAll result_ids in module:\n";
    for (const auto& inst : module->instructions()) {
        std::cout << "  ID " << inst->result_id() << ": " << inst->instruction_name() 
                  << " type_id=" << inst->type_id() << "\n";
    }
    std::cout << "\nid_map entries:\n";
    for (size_t i = 0; i < module->id_map().size(); ++i) {
        if (module->id_map()[i] >= 0) {
            std::cout << "  id_map[" << i << "] = " << module->id_map()[i] << "\n";
        }
    }
    
    return 0;
}
