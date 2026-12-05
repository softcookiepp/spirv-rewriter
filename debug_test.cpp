#include <cstdio>
#include <cstdlib>
#include "spirv_rewriter/spirv_rewriter.hpp"
#include "tests/test_shader.h"

int main()
{
    auto module = spirv_rewriter::Module::load(test_shader::get_span());
    if (!module) { fprintf(stderr, "Load failed\n"); return 1; }
    
    // Print id_map_ state
    const auto& id_map = module->id_map();
    fprintf(stderr, "id_map_ size: %zu, bound: %u\n", id_map.size(), module->bound());
    for (size_t i = 0; i < id_map.size(); ++i)
    {
        if (id_map[i] >= 0)
            fprintf(stderr, "  id_map_[%u] = %d\n", (unsigned)i, id_map[i]);
    }
    
    // Find instruction at id_map[10]
    auto inst = module->find_by_id(10);
    if (!inst) { fprintf(stderr, "find_by_id(10) returned nullptr\n"); return 1; }
    
    fprintf(stderr, "\nInstruction at result_id=10:\n");
    fprintf(stderr, "  opcode: 0x%04x\n", inst->opcode());
    fprintf(stderr, "  result_id_ (cached): %u\n", inst->result_id());
    fprintf(stderr, "  type_id_ (cached): %u\n", inst->type_id());
    fprintf(stderr, "  words: {");
    for (uint32_t w : inst->words())
        fprintf(stderr, " %u", w);
    fprintf(stderr, " }\n");
    fprintf(stderr, "  words()[1] = %u\n", inst->words()[1]);
    
    // Print operands
    fprintf(stderr, "  Operands:\n");
    for (size_t i = 0; i < inst->operands().size(); ++i)
    {
        const auto& op = inst->operands()[i];
        fprintf(stderr, "    [%zu] offset=%u type=%u name=%s\n",
                i, op.offset, op.type, op.name ? op.name : "(null)");
    }
    
    // Now remap
    module->remap_id_references(*inst, 10u, 99u);
    
    fprintf(stderr, "\nAfter remap_id_references(10, 99):\n");
    fprintf(stderr, "  result_id_ (cached): %u\n", inst->result_id());
    fprintf(stderr, "  type_id_ (cached): %u\n", inst->type_id());
    fprintf(stderr, "  words: {");
    for (uint32_t w : inst->words())
        fprintf(stderr, " %u", w);
    fprintf(stderr, " }\n");
    fprintf(stderr, "  words()[1] = %u (expected 99)\n", inst->words()[1]);
    
    // Also check what id_map_ looks like
    fprintf(stderr, "\nid_map_[10] = %d\n", id_map[10]);
    fprintf(stderr, "id_map_[99] = %d\n", id_map[99]);
    
    return 0;
}
