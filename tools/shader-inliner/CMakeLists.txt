cmake_minimum_required(VERSION 3.20)
project(shader-inliner VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
set(SOURCES
    src/main.cpp
    src/shader_compiler.cpp
    src/spirv_renderer.cpp
    src/header_writer.cpp
)

# Header files
set(HEADERS
    src/shader_compiler.h
    src/spirv_renderer.h
    src/header_writer.h
)

# Executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Include directories
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)

# Compiler warnings
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4)
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Install target
install(TARGETS ${PROJECT_NAME} DESTINATION bin)

# Tests
add_subdirectory(tests ${CMAKE_BINARY_DIR}/third_party/shader-inliner-tests-build)

# CPack configuration for Debian packages
set(CPACK_PACKAGE_NAME "shader-inliner")
set(CPACK_PACKAGE_VERSION "${PROJECT_VERSION}")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "Shader compiler: GLSL, Slang, HLSL to SPIR-V C++ headers")
set(CPACK_PACKAGE_MAINTAINER "shader-inliner")
set(CPACK_DEBIAN_PACKAGE_DEPENDS "glslc")
set(CPACK_DEBIAN_PACKAGE_RECOMMENDS "slang, hlsl2glslfork")
set(CPACK_DEBIAN_PACKAGE_SECTION "devel")
set(CPACK_DEBIAN_PACKAGE_PRIORITY "optional")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "shader-inliner")
set(CPACK_GENERATOR "DEB")
set(CPACK_PACKAGE_CONTACT "shader-inliner")
include(CPack)
