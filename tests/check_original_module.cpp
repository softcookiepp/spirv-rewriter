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
        std::cerr << "Failed to load module\n";
        return 1;
    }
    
    module->save("/tmp/original_from_lib.spv");
    std::cerr << "Saved original from lib\n";
    
    if (module->validate()) {
        std::cerr << "Original validates OK\n";
    } else {
        std::cerr << "Original failed: " << module->validate_string() << "\n";
    }
    
    return 0;
}
