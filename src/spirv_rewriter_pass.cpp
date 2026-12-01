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

#include "spirv_rewriter/spirv_rewriter_pass.hpp"

#include "spirv_rewriter/spirv_rewriter_core.hpp"

#include <string_view>

namespace spirv_rewriter {

void PassManager::add(std::unique_ptr<Pass> pass)
{
    passes_.push_back(std::move(pass));
}

void PassManager::run(Module& module)
{
    for (std::unique_ptr<Pass>& pass : passes_) {
        pass->run(module);
    }
}

void PassManager::run(Module& module, std::unique_ptr<Pass> pass)
{
    PassManager mgr;
    mgr.add(std::move(pass));
    mgr.run(module);
}

size_t PassManager::pass_count() const noexcept
{
    return passes_.size();
}

void PassManager::clear()
{
    passes_.clear();
}

bool PassManager::empty() const noexcept
{
    return passes_.empty();
}

} // namespace spirv_rewriter
