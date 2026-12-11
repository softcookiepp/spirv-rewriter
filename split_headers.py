#!/usr/bin/env python3
"""Split spirv_rewriter_instruction.hpp into category-specific headers.

Also extracts the builder declarations into spirv_rewriter_builders.hpp.

Usage: python3 split_headers.py
"""

import pathlib

root = pathlib.Path('/home/me/development/spirv-rewriter')
hpp = root / 'include/spirv_rewriter/spirv_rewriter_instruction.hpp'
content = hpp.read_text().replace('\r\n', '\n').replace('\r', '\n')
lines = content.split('\n')

# ── Find builder section start ─────────────────────────────────────
builders_start = None
for i, l in enumerate(lines):
    if '// ── Type builders ──' in l:
        builders_start = i
        break

if builders_start is None:
    raise RuntimeError("Could not find builder section in source file")

builders_lines = lines[builders_start:]

# ── Write builders header ─────────────────────────────────────────
builders_path = root / 'include/spirv_rewriter/spirv_rewriter_builders.hpp'
header_preamble = """/// @file spirv_rewriter_builders.hpp
/// @brief Builder declarations for SPIR-V instruction builders.
///
/// Declares all free-function instruction builders (make_*).
/// Implementations live in src/spirv_rewriter_instruction.cpp and
/// src/spirv_rewriter_ext_*.cpp.

#ifndef SPIRV_REWRITER_BUILDERS_HPP
#define SPIRV_REWRITER_BUILDERS_HPP

#include <span>
#include <string_view>
#include <vector>

#include "spirv_rewriter/spirv_rewriter_core.hpp"
#include "spirv_rewriter/spirv_rewriter_ext_small.hpp"

namespace spirv_rewriter {

// Forward-declare Module (all builders need it)
class Module;

"""
header_footer = """
}  // namespace spirv_rewriter

#endif  // SPIRV_REWRITER_BUILDERS_HPP
"""
builders_text = header_preamble + '\n'.join(builders_lines) + header_footer
builders_path.write_text(builders_text)
print(f"  Wrote {builders_path} ({len(builders_lines)} lines)")

# ── Write core header (prelude only) ──────────────────────────────
prelude_lines = lines[:builders_start]
insert_idx = None
for i, l in enumerate(prelude_lines):
    if 'class Module;' in l:
        insert_idx = i + 1
        break

if insert_idx is None:
    raise RuntimeError("Could not find Module forward declaration")

core_prelude = prelude_lines[:insert_idx] + [
    '',
    '// ── Builder declarations ─────────────────────────────────────',
    '#include "spirv_rewriter/spirv_rewriter_builders.hpp"',
    '',
] + prelude_lines[insert_idx:]

core_path = root / 'include/spirv_rewriter/spirv_rewriter_instruction.hpp'
core_path.write_text('\n'.join(core_prelude))
print(f"  Wrote {core_path} ({len(core_prelude)} lines)")

# ── Update extension headers to include builders ──────────────────
ext_headers = [
    root / 'include/spirv_rewriter/spirv_rewriter_instruction_khr.hpp',
    root / 'include/spirv_rewriter/spirv_rewriter_instruction_nv.hpp',
    root / 'include/spirv_rewriter/spirv_rewriter_instruction_ext.hpp',
    root / 'include/spirv_rewriter/spirv_rewriter_instruction_intel.hpp',
    root / 'include/spirv_rewriter/spirv_rewriter_ext_small.hpp',
]

for h in ext_headers:
    content = h.read_text()
    if '#include "spirv_rewriter/spirv_rewriter_builders.hpp"' not in content:
        content = content.replace(
            '#include "spirv_rewriter/spirv_rewriter_instruction.hpp"',
            '#include "spirv_rewriter/spirv_rewriter_instruction.hpp"\n#include "spirv_rewriter/spirv_rewriter_builders.hpp"'
        )
        h.write_text(content)

print("\nDone! All headers updated.")
