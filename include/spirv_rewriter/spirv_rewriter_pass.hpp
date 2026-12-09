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
 * @file spirv_rewriter_pass.hpp
 * @brief Pass abstraction for modular SPIR-V transformations.
 *
 * Every SPIR-V transformation (descriptor remapping, type rewriting, DCE,
 * constant folding, etc.) is implemented as a subclass of Pass. A PassManager
 * holds a sequence of passes and executes them in order against a Module.
 *
 * Usage:
 * @code
 * auto module = spirv_rewriter::load("shader.spv");
 *
 * spirv_rewriter::PassManager mgr;
 * mgr.add(std::make_unique<MyPass>());
 * mgr.add(std::make_unique<AnotherPass>());
 * mgr.run(*module);
 *
 * module->save("modified.spv");
 * @endcode
 *
 * Each pass receives a non-const reference to the Module and may call any
 * Module method: find, erase, insert, modify, add_decoration, etc.
 *
 * Passes are idempotent: calling run() on the same Module twice produces
 * the same result, because each pass should be self-contained and not
 * rely on ordering with respect to other instances of itself.
 */

#ifndef SPIRV_REWRITER_PASS_HPP
#define SPIRV_REWRITER_PASS_HPP

#include <memory>
#include <span>
#include <string_view>
#include <vector>

namespace spirv_rewriter {

class Module;
class PassManager;

/**
 * @brief A single SPIR-V transformation pass.
 *
 * Subclasses implement name() to identify the pass and run() to apply the
 * transformation. The base class provides no-op defaults.
 */
class Pass {
public:
    virtual ~Pass() = default;

    /**
     * @brief Return a human-readable pass name.
     *
     * Used for logging, progress reporting, and debugging. Must not return
     * an empty string.
     *
     * @return Pass name (e.g. "DescriptorSetRemapper", "DeadCodeElimination").
     */
    [[nodiscard]] virtual const char* name() const = 0;

    /**
     * @brief Apply this pass to the module.
     *
     * The pass may inspect, mutate, insert, or erase instructions. It may
     * also add or remove decorations, update the ID map, and change the
     * module bound.
     *
     * @param module Module to transform.
     */
    virtual void run(Module& module) = 0;
};

/**
 * @brief Orchestrates a sequence of passes on a Module.
 *
 * Passes are applied in registration order, exactly once. The manager owns
 * the passes (std::unique_ptr) and keeps them alive for the duration of run().
 */
class PassManager {
public:
    /**
     * @brief Register a pass for execution.
     *
     * Passes are executed in the order they are registered. Each pass is
     * moved into the manager; the caller transfers ownership.
     *
     * @param pass Pass to register (ownership transferred).
     */
    void add(std::unique_ptr<Pass> pass);

    /**
     * @brief Apply all registered passes in order.
     *
     * Each pass is run exactly once. If any pass throws, remaining passes
     * are skipped and the exception propagates.
     *
     * @param module Module to transform.
     */
    void run(Module& module);

    /**
     * @brief Run a single pass on a module (convenience function).
     *
     * Equivalent to passing a PassManager with one pass.
     *
     * @param module Module to transform.
     * @param pass Pass to run (ownership transferred to PassManager internally).
     */
    static void run(Module& module, std::unique_ptr<Pass> pass);

    /**
     * @brief Return the number of registered passes.
     *
     * @return Number of passes.
     */
    [[nodiscard]] size_t pass_count() const noexcept;

    /**
     * @brief Clear all registered passes.
     */
    void clear();

    /**
     * @brief Check if there are any passes registered.
     *
     * @return true if no passes are registered.
     */
    [[nodiscard]] bool empty() const noexcept;

private:
    std::vector<std::unique_ptr<Pass>> passes_;
};

} // namespace spirv_rewriter

#endif // SPIRV_REWRITER_PASS_HPP
