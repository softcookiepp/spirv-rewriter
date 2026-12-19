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
- **Do not modify files inside `third_party/` submodules.** Treat them as read-only dependencies — if you need to change behavior, patch via CMake override flags, local wrapper headers, or a thin local source file that wraps the dependency.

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
| `FunctionInfo` | `spirv_rewriter_core.hpp` | Metadata for an OpFunction (return type, control flags, parameter IDs, instruction indices) |
| `BasicBlock` | `spirv_rewriter_core.hpp` | A basic block within a function (OpLabel, predecessors/successors) |
| `CapabilityAnalysis` | `spirv_rewriter_capabilities.hpp` | Result of capability analysis: declared, missing, unused capabilities |
| `Pass` | `spirv_rewriter_pass.hpp` | Abstract base for SPIR-V transformation passes (subclass `name()` and `run()`) |
| `PassManager` | `spirv_rewriter_pass.hpp` | Orchestrates a sequence of passes on a Module |
| `wrap_matching_instructions()` / `wrap_instructions(module, set, sel)` | `spirv_rewriter_instruction.hpp` | Generalized: `wrap_matching_instructions(module, predicate)` wraps any matching instructions with a wrapper function (works with OpExtInst, OpLoad, OpAtomicExchange, etc.). Convenience overload: `wrap_instructions(module, extinst_set, selector)` for ExtInst selectors. Wrapper body: OpTypeFunction, OpFunction, OpFunctionParameters, cloned instruction, OpReturnValue, OpReturn, OpFunctionEnd. Each match replaced with OpFunctionCall preserving original result ID. |

### Header Dependency Graph

```
spirv_rewriter_core.hpp           (stdlib + spirv.hpp only)
        ↑
spirv_rewriter_capabilities.hpp   (includes core)
spirv_rewriter_pass.hpp           (includes core)
spirv_rewriter_instruction.hpp    (includes core)
spirv_rewriter_entry_point.hpp    (includes core)
        ↑
spirv_rewriter.hpp                (includes core + all modules)
        ↑
spirv_rewriter_*_module.hpp       (each includes core independently)
```

- **`spirv_rewriter_core.hpp`** — Standalone header; no project dependencies. Use when you only need `Instruction` and `Module`.
- **`spirv_rewriter_capabilities.hpp`** — Capability analysis: auto-detect required and unused capabilities.
- **`spirv_rewriter_pass.hpp`** — Pass abstraction for modular transformations.
- **`spirv_rewriter_instruction.hpp`** — Instruction builder helpers and extension ops.
- **`spirv_rewriter_entry_point.hpp`** — Entry point handling utilities.
- **`spirv_rewriter.hpp`** — Umbrella header; pulls in everything.
- Individual module headers (`spirv_rewriter_*_module.hpp`) each independently include `spirv_rewriter_core.hpp`; no circular dependencies between modules.

### Module Internals

- `Module` holds a `std::vector<std::unique_ptr<Instruction>>` in module order.
- **No ID map** — `find_by_id()` performs linear scan over instructions (O(n)).
- The module tracks `version`, `generator`, and `bound` (max ID + 1) from the binary header.
- `serialize()` walks instructions and emits raw SPIR-V words.
- `validate()` delegates to SPIRV-Tools `spvContextValidate` on the serialized output.

### Key Patterns

- **Instruction creation**: `make_instruction()`, `make_type_pointer()`, `make_variable()`, etc. allocate result IDs via `find_next_id()` and return `std::unique_ptr<Instruction>`.
- **Instruction builder macros** (`src/spirv_rewriter_instruction.cpp`): Three macro families generate common builders — `MAKE_UNARY(fn, opcode)`, `MAKE_BINARY(fn, opcode)`, `MAKE_TERNARY(fn, opcode)`. Each expands to a full function definition. Use them for any new builder that shares the pattern (one `return make_X(module, wc, spv::Op::OpXXX, ...)` body).
- **ID remapping**: `remap_id_references()` walks `result_id`, `type_id`, and all operand words replacing `old_id` → `new_id`.
- **Mutators**: `modify_instruction()`, `replace_operand()`, and `replace_all()` update the bound automatically.
- **Atomic replacement**: `replace()` erases an instruction at an iterator position, inserts a new one, and remaps all references from `old_id` to `new_id`.
- **Decorations**: `add_decoration()`, `remove_decoration()`, `find_decoration()` manage `OpDecorate` / `OpGroupDecorate` instructions.
- **Capabilities**: `add_capability()`, `remove_capability()`, `find_capability()` manage `OpCapability` instructions.
- **Functions**: `functions()` returns all `FunctionInfo` for OpFunction…OpFunctionEnd pairs; `find_function(id)` looks up by result ID.
- **Blocks**: `blocks(function_id)` returns all `BasicBlock` within a function.
- **Referencing**: `find_all_referencing(id)` / `find_all_referencing_mut(id)` scans all instructions for any word matching a given ID.
- **Templates**: `find_if()`, `find_all_if()`, `remove_if()` accept predicate lambdas for flexible querying.

## Testing

- Tests live in `tests/` and use the Google Test framework.
- Test targets are linked against `spirv-rewriter` and `GTest::gtest_main`.
- Add new tests alongside existing ones following the same pattern (entry point in `main.cpp`, individual test files per feature).
- **ASAN**: Tests are built with AddressSanitizer (`-fsanitize=address`). ASan wraps heap allocations with red zones and detects buffer overflows, use-after-free, and double-frees. ASan aborts on detection — the process may crash without printing a gtest summary.
- **Modules with duplicate IDs**: Some source shaders may contain duplicate result IDs (e.g., two OpTypeFloat with the same ID). In such cases, `module->validate()` and `Module::load()` may throw "Id X is defined more than once". When testing modified modules derived from such sources, skip validation/load checks or document the expected behavior.
- Run the full suite: `ctest --output-on-failure`.

### GPU Testing (tart runtime + ACO)

GPU tests use the **tart** runtime library which compiles SPIR-V via AMD's **ACO** compiler. Known limitation:

- **ACO crashes on `Uniform` storage class stores** with `"Unimplemented intrinsic instr: @store_task_payload".` This happens when an OpVariable with storage class `StorageBuffer` (12) is changed to `Uniform` (2). The ACO NIR lowering generates a `@store_task_payload` intrinsic that is not implemented in the tart version.
- **Safe GPU modifications**: Modify decoration values (`OpDecorate` operand at word[2]), replace a type with the same storage class, add capabilities, or run no-op passes. **Avoid** changing OpVariable storage class from `StorageBuffer` → `Uniform`.
- GPU test helper: `test_runtime::RunShader(ShaderInputs)` in `tests/test_runtime.hpp`. Takes SPIR-V words, buffers, push constants, and workgroup dimensions. Returns `ShaderResult` with `success` flag and error message. The function validates SPIR-V before GPU execution.
- GPU shaders typically use 1 push constant buffer + 2 storage buffers (input + output).
- GPU test decorator: `SKIP_IF_NO_GPU()` macro at the top of each test.
- Pre-existing ASan issue in `PassDescriptor.Gpu` (unrelated to spirv-rewriter code).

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
    spirv_rewriter_core.hpp         # Core types: Instruction, Module, FunctionInfo, BasicBlock
    spirv_rewriter_pass.hpp         # Pass and PassManager abstractions
    spirv_rewriter_instruction.hpp  # Instruction builder helpers
    spirv_rewriter_entry_point.hpp  # Entry point handling
    spirv_rewriter_capabilities.hpp # Capability analysis (required/unused)
src/
    spirv_rewriter.cpp              # Core implementation (load, save, validate, serialize)
    spirv_rewriter_pass.cpp         # Pass manager
    spirv_rewriter_instruction.cpp  # Core instruction builder implementations
    spirv_rewriter_entry_point.cpp  # Entry point handling
    spirv_rewriter_capabilities.cpp # Capability analysis implementation
    spirv_rewriter_ext_ext.cpp      # EXT extension op builders (HitObject, Mesh, CooperativeMatrix, etc.)
    spirv_rewriter_ext_intel.cpp    # INTEL extension op builders (IntegerFunctions2, BFloat16, FunctionPointers, VME, etc.)
    spirv_rewriter_ext_khr.cpp      # KHR extension op builders
    spirv_rewriter_ext_nv.cpp       # NV extension op builders
    spirv_rewriter_ext_small.cpp    # Small vendor extensions (NonUniformAMD, VALVE, GOOGLE, QCOM, AMDX, ARM)
tests/
    main.cpp                        # GTest entry point
    test_module.cpp                 # Module + core tests
    test_multi_module.cpp           # Multi-module scenarios
    test_type_remapping.cpp         # Type remapping tests
    test_instruction_builders.cpp   # Instruction builder function tests
    test_instruction_builders_extended.cpp # Extended instruction builder tests
    test_shader.h                   # Embedded SPIR-V for test_module.cpp and test_functions.cpp
    test_functions.cpp              # Function query tests
    test_capabilities.cpp           # Capability analysis tests
    test_extinst_replacement.cpp    # OpExtInst selector replacement tests
    test_runtime.hpp                # Runtime test helper headers
    test_runtime_validation.cpp     # Runtime validation tests
    check_id21.cpp                  # ID 21 boundary checking utility
    check_original_module.cpp       # Original module verification utility
    debug_replace.cpp               # Debug helpers for replace()
    debug_replace2.cpp              # Additional replace() debugging
    test-shader-src/                # GLSL source files used to generate test SPIR-V
    test-shader-src/runtime/        # Compiled runtime test shader headers (11 .h files)
```
