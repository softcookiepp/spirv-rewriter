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

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .
ctest
```

### Dependencies

- **C++20** compiler (GCC 11+, Clang 14+, MSVC 19.30+)
- **CMake 3.20+**
- **SPIRV-Headers** (fetched automatically)
- **SPIRV-Tools** (fetched automatically)
- **Google Test** (fetched automatically for tests)

### Pre-built dependencies

To use system-installed SPIRV-Tools instead of FetchContent:

```bash
cmake .. -DSPIRV_REWRITER_FETCH_SPIRV=OFF
```

You'll need the SPIRV-Tools CMake config on your `CMAKE_PREFIX_PATH`.

## Project structure

```
include/
    spirv_rewriter/
        spirv_rewriter.hpp      # Public API
src/
    spirv_rewriter.cpp          # Implementation
tests/
    main.cpp                    # GTest entry point
    test_module.cpp             # Module tests
CMakeLists.txt
LICENSE
README.md
```

## Design principles

- **Modern C++20**: `std::span`, `std::unique_ptr`, RAII, no raw pointers in the public API
- **Minimal dependencies**: Only SPIRV-Tools + SPIRV-Headers
- **Callback-free API**: Instructions are stored in stable containers, not callbacks
- **No assembly round-trip**: Direct binary parse → mutate → re-emit
- **Header-only feel**: Single public header; implementation in a single `.cpp` file

## License

MIT — see `LICENSE` for details.
