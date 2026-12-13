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
 * @file spirv_rewriter_pass_precise.cpp
 * @brief Pass that adds the SPIR-V "Precise" decoration to variables.
 *
 * In GLSL/HLSL, the `precise` keyword raises the precision of calculations
 * by adding the `Precise` decoration to the target variable.  Operations
 * whose results feed into a precise variable must use exact (non-contracted)
 * arithmetic — this is how SPIR-V represents GLSL's `precise` qualifier.
 *
 * This pass walks every OpVariable instruction in the module.  When the
 * variable's storage class is Function, Private, or Workgroup it adds the
 * Precise decoration (SPIR-V decoration value 52) so that downstream
 * consumers (e.g. the compiler backend) know that FMA / fused ops must not
 // be contracted for that variable.
 */

#include "spirv_rewriter/spirv_rewriter_core.hpp"
#include "spirv_rewriter/spirv_rewriter_pass.hpp"
#include "spirv_rewriter/spirv_rewriter_instruction_subclasses.hpp"
#include <spirv/unified1/spirv.hpp>

namespace spirv_rewriter {

namespace {

/**
 * @brief Storage classes that are candidates for the Precise decoration.
 *
 * These correspond to local / shader-private / workgroup variables in GLSL
 * — the same variables that the `precise` qualifier targets.
 *
 * Storage classes that are NOT decorated:
 *   - Input, Output: vertex/fragment I/O
 *   - Uniform, UniformConstant, StorageBuffer: buffers / textures
 *   - PushConstant, AtomicCounter, etc.
 */
static const uint32_t PRECISE_STORAGE_CLASSES[] = {
    static_cast<uint32_t>(spv::StorageClass::StorageClassFunction),
    static_cast<uint32_t>(spv::StorageClass::StorageClassPrivate),
    static_cast<uint32_t>(spv::StorageClass::StorageClassWorkgroup),
};

/**
 * @brief Check if a value is in the Precise storage class list.
 */
static bool is_precise_storage_class(uint32_t storage_class) noexcept
{
    for (uint32_t sc : PRECISE_STORAGE_CLASSES) {
        if (storage_class == sc) {
            return true;
        }
    }
    return false;
}

/**
 * @brief PrecisePass: adds the SPIR-V "Precise" decoration (value 52) to
 *        all eligible variables in the module.
 *
 * The Precise decoration (value 52 in the SPIR-V specification) tells the
 * SPIR-V consumer that calculations feeding into this variable must use
 * exact arithmetic — no FMA contraction, no reordering.
 *
 * This pass is idempotent: applying it twice has the same effect as once.
 */
class PrecisePass : public Pass
{
public:
    [[nodiscard]] const char* name() const noexcept override
    {
        return "PrecisePass";
    }

    void run(Module& module) override
    {
        // Find all OpVariable instructions.
        std::vector<std::shared_ptr<Instruction>> variables =
            module.find_all_mut(spv::Op::OpVariable);

        for (std::shared_ptr<Instruction>& var : variables) {
            if (!var) continue;

            // OpVariable word layout (per SPIR-V grammar):
            //   [0] = word count + opcode
            //   [1] = IdResultType (pointer type)
            //   [2] = IdResult (variable ID)
            //   [3] = StorageClass
            const std::span<const uint32_t> words = var->words();
            if (words.size() < 4) continue;

            uint32_t storage_class = words[3];
            if (!is_precise_storage_class(storage_class)) continue;

            uint32_t var_id = var->result_id();
            if (var_id == 0) continue;

            // Check if the variable already has the Precise decoration.
            // find_decoration returns a span of size word_count-3; since
            // Precise has no additional operands, we scan directly.
            bool has_precise = false;
            for (const auto& d : module.find_all(static_cast<spv::Op>(71))) {
                if (d->words().size() >= 3 &&
                    as<DecorateInstruction>(d)->target() == var_id &&
                    as<DecorateInstruction>(d)->decoration() ==
                        static_cast<uint32_t>(spv::Decoration(52))) {
                    has_precise = true;
                    break;
                }
            }
            if (!has_precise) {
                // Add the Precise decoration.
                // Decoration Precise (value 52) takes no additional operands.
                module.add_decoration(
                    var_id, static_cast<spv::Decoration>(52));
            }
        }
    }
};

} // namespace

/**
 * @brief Run the Precise pass on a module.
 *
 * Convenience function that creates and runs a PrecisePass in one call.
 *
 * @param module Module to transform.
 */
void run_precise_pass(Module& module)
{
    PassManager::run(module, std::make_unique<PrecisePass>());
}

} // namespace spirv_rewriter
