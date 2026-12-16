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
 * @file spirv_rewriter_pass_invert.cpp
 * @brief Invert pass implementation: mark variables for negation.
 */

#include "spirv_rewriter/spirv_rewriter_pass.hpp"
#include "spirv_rewriter/spirv_rewriter_core.hpp"
#include <spirv/unified1/spirv.hpp>

namespace spirv_rewriter {

namespace {

// Storage classes eligible for inversion marking
static const uint32_t INVERT_STORAGE_CLASSES[] = {
    static_cast<uint32_t>(spv::StorageClass::StorageClassFunction),
    static_cast<uint32_t>(spv::StorageClass::StorageClassPrivate),
    static_cast<uint32_t>(spv::StorageClass::StorageClassWorkgroup),
};

static bool is_invert_eligible_storage_class(uint32_t storage_class) noexcept
{
    for (uint32_t sc : INVERT_STORAGE_CLASSES) {
        if (storage_class == sc) {
            return true;
        }
    }
    return false;
}

/**
 * @brief Check if a type is numeric (scalar int/float or vector thereof).
 */
static bool is_numeric_type(uint32_t type_id, const Module& module) noexcept
{
    const std::shared_ptr<const Instruction> type_inst = module.find_by_id(type_id);
    if (!type_inst) {
        return false;
    }

    const spv::Op op = static_cast<spv::Op>(type_inst->opcode());

    // Direct numeric scalar types
    if (op == spv::Op::OpTypeInt || op == spv::Op::OpTypeFloat) {
        return true;
    }

    // Vector of numeric
    if (op == spv::Op::OpTypeVector) {
        // word[2] = component type
        const auto words = type_inst->words();
        if (words.size() >= 3) {
            return is_numeric_type(words[2], module);
        }
    }

    return false;
}

/**
 * @brief InvertPass: adds decoration 9999 to eligible variables.
 *
 * Variables must be in Function, Private, or Workgroup storage class and
 * have a numeric type (int or float, scalar or vector).
 *
 * The pass is idempotent: if a variable already carries decoration 9999 it
 * is left untouched.
 */
class InvertPass : public Pass
{
public:
    [[nodiscard]] const char* name() const noexcept override
    {
        return "InvertPass";
    }

    void run(Module& module) override
    {
        const auto vars = module.find_all_mut(spv::Op::OpVariable);

        for (const auto& var : vars) {
            const auto words = var->words();
            if (words.size() < 4) {
                continue;
            }

            // word[3] = StorageClass
            const uint32_t storage_class = words[3];
            if (!is_invert_eligible_storage_class(storage_class)) {
                continue;
            }

            // word[1] = ResultType (the pointer type)
            const uint32_t ptr_type_id = words[1];
            const std::shared_ptr<const Instruction> ptr_type = module.find_by_id(ptr_type_id);
            if (!ptr_type || ptr_type->words().size() < 4) {
                continue;
            }
            const uint32_t element_type_id = ptr_type->words()[3];

            if (!is_numeric_type(element_type_id, module)) {
                continue;
            }

            const uint32_t var_id = var->result_id();
            if (var_id == 0) {
                continue;
            }

            // Check if already marked
            const auto decor_insts = module.find_all(spv::Op::OpDecorate);
            bool already_marked = false;
            for (const auto& d : decor_insts) {
                const auto words = d->words();
                if (words.size() >= 3 &&
                    words[1] == var_id &&
                    words[2] == 9999) {
                    already_marked = true;
                    break;
                }
            }
            if (already_marked) {
                continue;
            }

            // Add the inversion marker decoration (value 9999)
            module.add_decoration(var_id, static_cast<spv::Decoration>(9999));
        }
    }
};

} // namespace

/**
 * @brief Run the Invert pass on a module.
 *
 * Convenience function that creates and runs an InvertPass.
 *
 * @param module Module to transform.
 */
void run_invert_pass(Module& module)
{
    PassManager::run(module, std::make_unique<InvertPass>());
}

} // namespace spirv_rewriter
