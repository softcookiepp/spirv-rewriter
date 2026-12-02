# SPIRV-Rewriter — Agent Guide

Rules and conventions for agents working in this repository.

## Project Overview

SPIRV-Rewriter is a modern C++20 library for parsing, inspecting, mutating, and re-emitting SPIR-V shader binaries. It wraps the Khronos SPIRV-Tools parser and builder behind a clean, RAII-based API.

All code lives in the `spirv_rewriter` namespace. Public headers live under `include/spirv_rewriter/`, implementations under `src/`, and tests under `tests/`.

## Build System

- **CMake 3.20+** with `cmake --build .` and `ctest`.
- Tests use **Google Test**; run with `ctest` or directly via the `test-spirv-rewriter` target.
- Dependencies are vendored as Git submodules under `third_party/`:
  - **SPIRV-Headers** — SPIR-V grammar and header definitions (header-only)
  - **SPIRV-Tools** — Parsing, validation, binary utilities (static library)
  - **GoogleTest** — Test framework (only built when `SPIRV_REWRITER_BUILD_TESTS` is ON)

## Style Guide

### C++20 Usage

- Prefer `std::span`, `std::unique_ptr`, `std::vector`, and RAII.
- No raw pointers in the public API. Internally, raw pointers from `.get()` are fine as local variables.
- Use `std::string` instead of `const char*` wherever possible.
- Exception: dependency interop is OK with raw pointers (`spvBinaryParse` words, `spv_diagnostic`, `void*` user_data casts, `ofstream::write` pointers).

### Public API Pointer Policy

- Non-owning access returns `std::shared_ptr<const T>` or `std::shared_ptr<T>`.
- Promote internal pointers to shared ownership at public boundaries using the non-owning shared_ptr constructor:
  ```cpp
  return std::shared_ptr<T>(ptr.get(), [](T*) {});
  ```
  This gives callers borrowed access valid while the owner exists.

### Const / Non-Const Overloads

- Use `template<typename Vec>` helpers taking `const Vec&` and returning `T*` to avoid `const_cast`.
- When both overloads return `shared_ptr`, calling `find_by_id(id)` inside one is recursive — access `instructions_` directly instead.

### Naming Conventions

| Element | Convention |
|---|---|
| Variables, functions | `snake_case` |
| Classes, structs | `PascalCase` |

### Type Declaration

- Prefer strong, explicit types. Use `auto` only when the type is obvious or the expression is long enough that the left-hand side is clearer.

### Brace Style

- **Allman/BSD style** — braces on their own line:
  ```cpp
  if (condition)
  {
      do_something();
  }
  ```
  Never K&R / Allman-compact (`{` on same line).

### Error Handling

- `std::runtime_error` for fatal, unrecoverable errors (throw).
- `std::optional` / `std::expected` for recoverable failures.

### Headers

- Include guards: `#ifndef SPIRV_REWRITER_HPP` / `#define` / `#endif`.
- Doxygen-style `/** ... */` comments.
- Include the public header first (PIML / precompiled), then std headers, then project headers.

## Architecture

### Core Types

| Type | File | Responsibility |
|---|---|---|
| `Module` | `spirv_rewriter_core.hpp` | Container of `Instruction` objects; parsed via SPIRV-Tools callbacks; `serialize()` re-emits SPIR-V binary |
| `Instruction` | `spirv_rewriter_core.hpp` | Single parsed SPIR-V instruction; wraps SPIRV-Tools `parsed_instruction`; mutable operand access via `std::span<uint32_t>` |

### Header Dependency Graph

```
spirv_rewriter_core.hpp           (stdlib + spirv.hpp only)
        ↑
spirv_rewriter.hpp               (includes core + all modules)
        ↑
spirv_rewriter_*_module.hpp      (each includes core independently)
```

- **`spirv_rewriter_core.hpp`** — Standalone header; no project dependencies. Use when you only need `Instruction` and `Module`.
- **`spirv_rewriter.hpp`** — Umbrella header; pulls in everything.
- Individual module headers (`spirv_rewriter_*_module.hpp`) each independently include `spirv_rewriter_core.hpp`; no circular dependencies between modules.

### Module Internals

- `Module` holds a `std::vector<std::unique_ptr<Instruction>>` in module order.
- An ID map (`std::vector<int32_t> id_map_`) provides O(1) lookup by SPIR-V result ID.
- The module tracks `version`, `generator`, and `bound` (max ID + 1) from the binary header.
- `serialize()` walks instructions and emits raw SPIR-V words.
- `validate()` delegates to SPIRV-Tools `spvContextValidate` on the serialized output.

### Key Patterns

- **Instruction creation**: `make_instruction()`, `make_type_pointer()`, `make_variable()`, etc. allocate result IDs via `find_next_id()` and return `std::unique_ptr<Instruction>`.
- **ID remapping**: `remap_id_references()` walks `result_id`, `type_id`, and all operand words replacing `old_id` → `new_id`.
- **Mutators**: `modify_instruction()` and `replace_operand()` update the ID map and bound automatically.
- **Decorations**: `add_decoration()`, `remove_decoration()`, `find_decoration()` manage `OpDecorate` / `OpGroupDecorate` instructions.

## Testing

- Tests live in `tests/` and use the Google Test framework.
- Test targets are linked against `spirv-rewriter` and `GTest::gtest_main`.
- Add new tests alongside existing ones following the same pattern (entry point in `main.cpp`, individual test files per feature).
- Run the full suite: `ctest --output-on-failure`.

### SPIR-V Test Data Conventions

- **All SPIR-V used in tests must be compiled from proper source languages** such as GLSL, HLSL, or WGSL — never manually written hex/word arrays.
- **SPIR-V modules in the repository must not be manually modified.** If you need a new or updated SPIR-V binary, recompile from source rather than editing an existing word array by hand.
- SPIR-V copied from dependencies (e.g. SPIRV-Tools test fixtures) is acceptable, since it is itself the product of a compiler.
- Prefer compiling GLSL/HLSL snippets inline in the test source (using the `glslc` or `dxc` compiler) and embedding the resulting binary, rather than hand-crafting SPIR-V word arrays.
- If a test requires a specific SPIR-V binary, document the source file and compiler flags used to produce it in a comment above the embedded data.
- Manually hand-crafted SPIR-V is discouraged because agents frequently miscount operand words, misalign word boundaries, or get operand types wrong — leading to tests that pass silently on incorrect implementations.
- **Embedded format**: compiled SPIR-V is always stored as a `std::vector<uint32_t>` containing the raw binary words.
- **GLSL version**: all test shaders use `#version 450`.
- **SPIR-V target**: all test shaders target SPIR-V 1.5 (`-target-env spv1.5`).
- **GLSL source storage**: the GLSL source files used to generate test SPIR-V live in `tests/test-shader-src/`. Keep them committed so the binary is always reproducible.
- **Validation**: running `spirv-val` on compiled test shaders is not required.
- **Isolated headers**: each embedded SPIR-V binary lives in its own dedicated header file (e.g. `tests/test_shader_example.h`), not mixed into a shared test data file. Include only the headers you need in each test file.

## File Layout Reference

```
include/spirv_rewriter/
    spirv_rewriter.hpp              # Main umbrella header
    spirv_rewriter_core.hpp         # Core types: Instruction, Module
    spirv_rewriter_pass.hpp         # Pass manager
    spirv_rewriter_instruction.hpp  # Instruction builder helpers
    spirv_rewriter_entry_point.hpp  # Entry point handling
src/
    spirv_rewriter.cpp              # Core implementation (load, save, validate, serialize)
    spirv_rewriter_pass.cpp         # Pass manager
    spirv_rewriter_instruction.cpp  # Instruction builder implementations
    spirv_rewriter_entry_point.cpp  # Entry point handling
tests/
    main.cpp                        # GTest entry point
    test_module.cpp                 # Module + core tests
    test_multi_module.cpp           # Multi-module scenarios
    test_type_remapping.cpp         # Type remapping tests
    test_instruction_builders.cpp   # Instruction builder function tests
    test_shader.h                       # Embedded SPIR-V for test_module.cpp and test_functions.cpp
    test_functions.cpp                  # Function query tests
    test_shader-src/                    # GLSL source files used to generate test SPIR-V
```
