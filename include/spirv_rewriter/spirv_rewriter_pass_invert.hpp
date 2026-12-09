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
 * @file spirv_rewriter_pass_invert.hpp
 * @brief Run the Invert pass that marks variables for value negation.
 *
 * This pass walks all OpVariable instructions in the module. For each
 * variable whose storage class is Function, Private, or Workgroup, it adds
 * a custom inversion mark (SPIR-V decoration value 9999) to the result ID.
 *
 * Downstream consumers (e.g. a code generator or optimizer) can scan for
 * this decoration and negate the variable's value at load time.
 *
 * The pass is idempotent: applying it twice produces the same result as once.
 *
 * Usage:
 * @code
 * auto module = spirv_rewriter::load("shader.spv");
 * spirv_rewriter::run_invert_pass(*module);
 * module->save("inverted.spv");
 * @endcode
 */

#ifndef SPIRV_REWRITER_PASS_INVERT_HPP
#define SPIRV_REWRITER_PASS_INVERT_HPP

namespace spirv_rewriter {

class Module;

/**
 * @brief Run the Invert pass on a module.
 *
 * Marks variables in Function, Private, and Workgroup storage classes for
 * value negation by adding decoration 9999 (user-defined invert marker).
 * Skips Input, Output, Uniform, and other I/O-bound storage classes.
 *
 * This pass is idempotent: calling it on a module that has already been
 * processed produces no additional changes.
 *
 * @param module Module to transform.
 */
void run_invert_pass(Module& module);

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_PASS_INVERT_HPP
