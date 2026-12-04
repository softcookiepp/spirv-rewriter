# AGENTS.md

## Project Overview

This project is a shader compiler tool that compiles GLSL, Slang, and HLSL shader source code into SPIR-V, then generates C++ header files with the compiled data.

## Build System

- **Compiler**: C++17 or later
- **Build tool**: CMake (3.20+)
- **Dependencies**: glslc or glslangValidator (for GLSL), slang (for Slang), dxc or hlsl2glslfork (for HLSL)

## Project Structure

```
shader-inliner/
├── AGENTS.md              # Project documentation
├── CMakeLists.txt         # Build configuration
├── README.md              # User-facing documentation
├── src/
│   ├── main.cpp           # CLI entry point
│   ├── shader_compiler.cpp/h   # Shader compilation logic
│   ├── spirv_renderer.cpp/h    # SPIR-V to uint32_t conversion
│   └── header_writer.cpp/h       # C++ header generation
├── tests/
│   ├── CMakeLists.txt
│   ├── test_spirv_renderer.cpp
│   ├── test_header_writer.cpp
│   ├── test_integration.cpp
│   ├── sample.vert
│   └── sample_output.h
└── build/                 # Build output
```

## Key Components

### Shader Compiler (`shader_compiler.cpp`)
- **GLSL**: Tries `glslc` first, then falls back to `glslangValidator`
- **Slang**: Uses `slang` CLI
- **HLSL**: Tries `dxc` first, then falls back to `glslc -fhlsl`, then falls back to `hlsl2glslfork`
- Outputs SPIR-V binary data
- Validates SPIR-V magic number (0x07230203) before proceeding

### SPIR-V Renderer (`spirv_renderer.cpp`)
- Reads SPIR-V binary data
- Converts each 4-byte chunk to a `uint32_t`
- Stores in a `std::vector<uint32_t>`

### Header Writer (`header_writer.cpp`)
- Generates a C++ header file
- Exports SPIR-V data as a `constexpr` array or `std::array<uint32_t>`
- User-defined output path, array name, and format

## Usage

```bash
./shader-inliner --input shader.glsl --output spirv_data.h
./shader-inliner --input shader.slang --output spirv_data.h
./shader-inliner --input shader.hlsl --output spirv_data.h
```

## Command Line Options

- `--input <path>`: Input shader file path (required)
- `--output <path>`: Output C++ header file path (required)
- `--lang <glsl|slang|hlsl>`: Specify shading language (auto-detected if omitted)
- `--format <fmt>`: Output format: `std::array` (default), `constexpr`
- `--array-name <name>`: Name for the exported array (default: `shader_spirv`)
- `--verbose`: Enable verbose output
- `--help`: Show help message

## Testing

### Building a Debian Package

```bash
mkdir build
cd build
cmake ..
cmake --build .
ctest
cpack -G DEB
```

This generates `shader-inliner-1.0.0-Linux.deb` in the build directory. Install with:
```bash
sudo dpkg -i shader-inliner-1.0.0-Linux.deb
```

### Unit Tests
- `test_spirv_renderer`: Tests SPIR-V binary to uint32_t conversion
- `test_header_writer`: Tests C++ header file generation

### Integration Tests
- `test_integration`: End-to-end tests that execute the `shader-inliner` binary with actual shaders

The integration test suite covers:
- **GLSL compilation**: Compiles a GLSL vertex shader via `glslc` and verifies the output
- **Slang compilation**: Compiles a Slang shader via `slang` CLI (skipped if compiler unavailable)
- **HLSL compilation**: Compiles an HLSL shader via `dxc` (skipped if compiler unavailable; falls back to `glslc -fhlsl`, then `hlsl2glslfork`)
- **Constexpr format**: Tests the `--format constexpr` and `--array-name` options
- **Auto-detection**: Verifies automatic language detection from file extension
- **GLSL fallback**: Verifies compiler selection (glslc preferred over glslangValidator)

To run all tests:
```bash
cd build
ctest --verbose
```

The integration tests:
1. Create temporary shader files
2. Execute the `shader-inliner` binary with appropriate arguments
3. Verify the generated header file contains valid SPIR-V data (magic number 0x07230203)
4. Clean up temporary files

## Notes

- SPIR-V output is validated before rendering
- Generated headers are compatible with C++17 and later
- Integration tests for Slang/HLSL skip gracefully if those compilers are not available
