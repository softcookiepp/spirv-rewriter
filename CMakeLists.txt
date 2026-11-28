cmake_minimum_required(VERSION 3.20)
project(spirv-rewriter
    VERSION 0.1.0
    LANGUAGES CXX
    DESCRIPTION "Modern C++ library for parsing and modifying SPIR-V binaries"
)

# ── C++20 ────────────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ── Options ──────────────────────────────────────────────────────────────
option(SPIRV_REWRITER_BUILD_TESTS "Build tests" ON)
option(SPIRV_REWRITER_FETCH_SPIRV "Fetch SPIRV-Headers and SPIRV-Tools via CMake FetchContent" ON)

# ── SPIRV-Headers + SPIRV-Tools via FetchContent ────────────────────────
if(SPIRV_REWRITER_FETCH_SPIRV)
    include(FetchContent)

    # SPIRV-Headers (minimal: headers only)
    FetchContent_Declare(spirv-headers
        GIT_REPOSITORY https://github.com/KhronosGroup/SPIRV-Headers.git
        GIT_TAG main
        GIT_SHALLOW ON
    )
    FetchContent_MakeAvailable(spirv-headers)

    # SPIRV-Tools (libspirv + libspirv-tools; minimal set of components)
    # Disable what we don't need to keep the build light.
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

    FetchContent_Declare(spirv-tools
        GIT_REPOSITORY https://github.com/KhronosGroup/SPIRV-Tools.git
        GIT_TAG main
        GIT_SHALLOW ON
    )
    FetchContent_MakeAvailable(spirv-tools)
endif()

# ── Library target ───────────────────────────────────────────────────────
add_library(spirv-rewriter
    src/spirv_rewriter.cpp
)
add_library(spirv_rewriter::spirv-rewriter ALIAS spirv-rewriter)

target_include_directories(spirv-rewriter PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(spirv-rewriter
    PUBLIC
        SPIRV-Tools-static
)

target_compile_features(spirv-rewriter PUBLIC cxx_std_20)

# ── Tests ────────────────────────────────────────────────────────────────
if(SPIRV_REWRITER_BUILD_TESTS)
    enable_testing()
    find_package(GTest QUIET)

    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.14.0
            GIT_SHALLOW ON
        )
        # Prevent GTest from overriding our C++ standard
        set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
        FetchContent_MakeAvailable(googletest)
    endif()

    add_executable(test-spirv-rewriter
        tests/main.cpp
        tests/test_module.cpp
    )

    target_link_libraries(test-spirv-rewriter
        PRIVATE
            spirv-rewriter
            GTest::gtest_main
    )

    target_include_directories(test-spirv-rewriter PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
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
