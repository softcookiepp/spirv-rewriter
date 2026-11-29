# SPIRV-Rewriter

A modern C++ library for parsing, inspecting, mutating, and re-emitting SPIR-V shader binaries.

## Overview

SPIRV-Rewriter provides a clean, RAII-based C++20 API over the Khronos SPIRV-Tools parser and builder. It lets you:

- Load a `.spv` binary into a `Module` object
- Iterate, search, insert, and delete instructions by opcode or result ID
- Mutate instruction operands in place
- Serialize the module back to a valid SPIR-V binary
- Validate output with the SPIR-V validator

## Quick Start

```cpp
#include <spirv_rewriter.hpp>

// Load a module
auto module = spirv_rewriter::load("shader.spv");

// Find all OpVariable instructions
for (auto& inst : module->instructions()) {
    if (inst->opcode() == spv::Op::OpVariable) {
        // Mutate the storage class operand
        inst->mutable_words()[2] = spv::StorageClassPhysicalStorageBuffer;
    }
}

// Validate and save
if (spirv_rewriter::validate(*module)) {
    module->save("modified.spv");
}
```

## Building

### Prerequisites

- **C++20** compiler (GCC 11+, Clang 14+, MSVC 19.30+)
- **CMake 3.20+**
- **Git** (for submodules)

### Quick build

```bash
# 1. Clone with submodules
git clone --recursive https://github.com/<you>/spirv-rewriter.git
cd spirv-rewriter

# 2. If you already cloned, fetch submodules
git submodule update --init --recursive

# 3. Configure and build
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build . -j$(nproc)

# 4. Run tests
ctest --output-on-failure
```

### Dependencies

All third-party dependencies are vendored as Git submodules under `third_party/`:

| Dependency | Purpose |
|---|---|
| **SPIRV-Headers** | SPIR-V grammar and header definitions |
| **SPIRV-Tools** | Parsing, validation, and binary utilities |
| **Google Test** | Test framework (only built when tests are enabled) |

### Build options

| Option | Default | Description |
|---|---|---|
| `SPIRV_REWRITER_BUILD_TESTS` | `ON` | Build and install Google Test + run tests |
| `CMAKE_BUILD_TYPE` | `Release` | Build type (`Release`, `Debug`, `RelWithDebInfo`) |

## Project structure

```
include/
    spirv_rewriter/
        spirv_rewriter.hpp              # Main umbrella header (includes all)
        spirv_rewriter_core.hpp         # Core types: Instruction, Module
        spirv_rewriter_descriptor_set_remapper.hpp
        spirv_rewriter_entry_point_remapper.hpp
        spirv_rewriter_image_sampler_remapper.hpp
src/
    spirv_rewriter.cpp                  # Core implementation
    spirv_rewriter_descriptor_set_remapper.cpp
    spirv_rewriter_entry_point_remapper.cpp
    spirv_rewriter_image_sampler_remapper.cpp
tests/
    main.cpp                            # GTest entry point
    test_module.cpp                     # Module + DescriptorSetRemapper tests
    test_image_sampler.cpp              # ImageSamplerRemapper tests
CMakeLists.txt
LICENSE
README.md
```

### Header dependency graph

```
spirv_rewriter_core.hpp           (stdlib + spirv.hpp only)
        ↑
spirv_rewriter.hpp               (includes core + all remappers)
        ↑
spirv_rewriter_*_remapper.hpp    (each includes core independently)
```

- **`spirv_rewriter_core.hpp`** — Standalone header; no project dependencies.
  Use this when you only need `Instruction` and `Module`.
- **`spirv_rewriter.hpp`** — Pulls in everything.
- **`spirv_rewriter_*_remapper.hpp`** — Each header independently includes
  `spirv_rewriter_core.hpp`; no circular dependencies between remappers.
- **Namespace policy** — All headers and source files use a single
  `namespace spirv_rewriter` wrapper. Standard library types (`std::`) are
  provided by core's includes at global scope before the namespace opens.

## Design principles

- **Modern C++20**: `std::span`, `std::unique_ptr`, RAII, no raw pointers in the public API
- **Minimal dependencies**: Only SPIRV-Tools + SPIRV-Headers
- **Callback-free API**: Instructions are stored in stable containers, not callbacks
- **No assembly round-trip**: Direct binary parse → mutate → re-emit
- **Header-only feel**: Single public header; implementation in a single `.cpp` file

## License

MIT — see `LICENSE` for details.
