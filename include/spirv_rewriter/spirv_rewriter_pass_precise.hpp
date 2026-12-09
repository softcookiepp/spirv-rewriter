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
 * @file spirv_rewriter_pass_precise.hpp
 * @brief Run the Precise pass that adds SPIR-V "Precise" decorations to variables.
 *
 * In GLSL/HLSL, the `precise` qualifier tells the compiler to use exact
 * arithmetic (no FMA contraction, no reordering) for all operations whose
 * results contribute to the marked variable.  In SPIR-V this is represented
 * by the Precise decoration (value 52) on the target variable.
 *
 * This pass walks all OpVariable instructions in the module.  For each
 * variable whose storage class is Function, Private, or Workgroup it adds
 * the Precise decoration.  Input/Output/Uniform variables are skipped
 * because they are I/O bound and typically do not need precise arithmetic.
 *
 * The pass is idempotent: applying it twice produces the same result as
 * applying it once.
 *
 * Usage:
 * @code
 * auto module = spirv_rewriter::load("shader.spv");
 * spirv_rewriter::run_precise_pass(*module);
 * module->save("precise.spv");
 * @endcode
 */

#ifndef SPIRV_REWRITER_PASS_PRECISE_HPP
#define SPIRV_REWRITER_PASS_PRECISE_HPP

#include <span>
#include <vector>

namespace spirv_rewriter {

class Module;

/**
 * @brief Run the Precise pass on a module.
 *
 * Adds the SPIR-V Precise decoration (value 52) to all variables in
 * Function, Private, and Workgroup storage classes.  Skips Input, Output,
 * Uniform, and other I/O-bound storage classes.
 *
 * This pass is idempotent: calling it on a module that has already been
 * processed produces no additional changes.
 *
 * @param module Module to transform.
 */
void run_precise_pass(Module& module);

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_PASS_PRECISE_HPP
