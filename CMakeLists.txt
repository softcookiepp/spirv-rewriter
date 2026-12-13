cmake_minimum_required(VERSION 3.20)
project(spirv-rewriter
    VERSION 0.1.0
    LANGUAGES CXX C
    DESCRIPTION "Modern C++ library for parsing and modifying SPIR-V binaries"
)

# ── C++20 ────────────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── Options ──────────────────────────────────────────────────────────────
option(SPIRV_REWRITER_BUILD_TESTS "Build tests" ON)
option(SPIRV_REWRITER_DEBUG "Enable verbose debug output" OFF)

if(SPIRV_REWRITER_DEBUG)
    add_compile_definitions(SPIRV_REWRITER_DEBUG)
endif()

# ── Dependencies (submodules in third_party/) ────────────────────────────

# SPIRV-Headers: header-only library
set(SPIRV_HEADERS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/SPIRV-Headers)
add_subdirectory(${SPIRV_HEADERS_DIR} ${CMAKE_BINARY_DIR}/third_party/SPIRV-Headers-build)

# SPIRV-Tools: static library + tools
set(SPIRV_TOOLS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/SPIRV-Tools)
set(SPIRV_TOOLS_BUILD_STATIC_LIB ON CACHE BOOL "" FORCE)
set(SPIRV_TOOLS_BUILD_SHARED_LIB OFF CACHE BOOL "" FORCE)
set(SPIRV_TOOLS_BUILD_APP ON CACHE BOOL "" FORCE)
set(SPIRV_TOOLS_BUILD_CPP_TESTS OFF CACHE BOOL "" FORCE)
set(SPIRV_TOOLS_BUILD_CTEST OFF CACHE BOOL "" FORCE)
set(SPIRV_TOOLS_BUILD_GREP OFF CACHE BOOL "" FORCE)
set(SPIRV_TOOLS_BUILD_REDUCE OFF CACHE BOOL "" FORCE)
set(SPIRV_TOOLS_BUILD_STATS OFF CACHE BOOL "" FORCE)
set(SPIRV_TOOLS_BUILD_FUZZERS OFF CACHE BOOL "" FORCE)
set(SPIRV_TOOLS_BUILD_WASM_FUZZERS OFF CACHE BOOL "" FORCE)
set(SPIRV_TOOLS_BUILD_WASM_REDUCE OFF CACHE BOOL "" FORCE)
set(SPIRV_TOOLS_BUILD_WASM_UTIL OFF CACHE BOOL "" FORCE)
set(SPIRV_TOOLS_BUILD_REMAP_INCLUDE OFF CACHE BOOL "" FORCE)
set(SPIRV_HEADERS_SKIP_EXAMPLES ON CACHE BOOL "" FORCE)
set(SPIRV_HEADERS_INSTALL ON CACHE BOOL "" FORCE)
add_subdirectory(${SPIRV_TOOLS_DIR} ${CMAKE_BINARY_DIR}/third_party/SPIRV-Tools-build)

# GoogleTest: only built when tests are enabled
if(SPIRV_REWRITER_BUILD_TESTS)
    set(GOOGLETEST_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/googletest)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    add_subdirectory(${GOOGLETEST_DIR} ${CMAKE_BINARY_DIR}/third_party/googletest-build EXCLUDE_FROM_ALL)
endif()

# Tart: GPU runtime for validation tests (static lib, C++17)
# Requires Vulkan + system glslang + SPIRV-Tools
set(TART_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/tart)
set(TART_ENABLE_SHADER_COMPILERS ON CACHE BOOL "" FORCE)
set(TART_USE_SYSTEM_GLSLANG ON CACHE BOOL "" FORCE)
set(TART_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
set(TART_BUILD_STATIC ON CACHE BOOL "" FORCE)
set(TART_ENABLE_VALIDATION_LAYERS OFF CACHE BOOL "" FORCE)
set(TART_ENABLE_PROFILING OFF CACHE BOOL "" FORCE)
add_subdirectory(${TART_DIR} ${CMAKE_BINARY_DIR}/third_party/tart-build)

# ── Library target ───────────────────────────────────────────────────────
add_library(spirv-rewriter STATIC
    src/spirv_rewriter.cpp
    src/spirv_rewriter_pass.cpp
    src/spirv_rewriter_pass_precise.cpp
    src/spirv_rewriter_pass_invert.cpp
    src/spirv_rewriter_pass_descriptor.cpp
    src/spirv_rewriter_instruction.cpp
    src/spirv_rewriter_instruction_intel.cpp
    src/spirv_rewriter_instruction_intel_families.cpp
    src/spirv_rewriter_entry_point.cpp
    src/spirv_rewriter_capabilities.cpp
    src/spirv_rewriter_ext_ext.cpp
    src/spirv_rewriter_ext_intel.cpp
    src/spirv_rewriter_ext_khr.cpp
    src/spirv_rewriter_ext_nv.cpp
    src/spirv_rewriter_instruction_subclasses.cpp
)
add_library(spirv_rewriter::spirv-rewriter ALIAS spirv-rewriter)

target_include_directories(spirv-rewriter PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/spirv_rewriter>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<BUILD_INTERFACE:${SPIRV_HEADERS_DIR}/include>
    $<BUILD_INTERFACE:${SPIRV_TOOLS_DIR}>
    $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/third_party/SPIRV-Tools-build>
    $<BUILD_INTERFACE:${SPIRV_TOOLS_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(spirv-rewriter
    PUBLIC
        SPIRV-Tools-static
)

target_compile_features(spirv-rewriter PUBLIC cxx_std_20)

# ── Tools ────────────────────────────────────────────────────────────────

add_subdirectory(tools/shader-inliner)

# ── Tests ────────────────────────────────────────────────────────────────
if(SPIRV_REWRITER_BUILD_TESTS)
    enable_testing()

    add_executable(test-spirv-rewriter
        tests/main.cpp
        tests/test_module.cpp
        tests/test_multi_module.cpp
        tests/test_instruction_builders.cpp
        tests/test_instruction_builders_extended.cpp
        tests/test_capabilities.cpp
        tests/test_functions.cpp
        tests/test_runtime_validation.cpp
        tests/test_extinst_replacement.cpp
        tests/test_pass_precise.cpp
        tests/test_pass_invert.cpp
        tests/test_pass_descriptor.cpp
        tests/test_core_module.cpp
        tests/test_optimization_passes.cpp
        tests/test_instruction_subclasses.cpp
    )

    target_link_libraries(test-spirv-rewriter
        PRIVATE
            spirv-rewriter
            GTest::gtest_main
            tart
    )

    target_include_directories(test-spirv-rewriter PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/tests
        ${TART_DIR}/include
    )

    # Provide the SPIRV-Tools fuzzer corpus path as a preprocessor define.
    target_compile_definitions(test-spirv-rewriter PRIVATE
        SPIRV_TOOLS_FUZZER_CORPUS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/third_party/SPIRV-Tools/test/fuzzers/corpora/spv/"
        SPIRV_REWRITER_SHADER_SRC_DIR="${CMAKE_CURRENT_SOURCE_DIR}/tests/test-shader-src/"
    )

    include(GoogleTest)
    gtest_discover_tests(test-spirv-rewriter)
endif()

# ── Install ──────────────────────────────────────────────────────────────
include(GNUInstallDirs)
install(TARGETS spirv-rewriter
    EXPORT spirv-rewriter-targets
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT spirv-rewriter-targets
    FILE spirv-rewriter-config.cmake
    NAMESPACE spirv_rewriter::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/spirv-rewriter
)


