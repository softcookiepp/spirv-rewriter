# Tests CMakeLists.txt

# SPIR-V Renderer tests
add_executable(test_spirv_renderer
    test_spirv_renderer.cpp
    ../src/spirv_renderer.cpp
)

target_include_directories(test_spirv_renderer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../src)
add_test(NAME test_spirv_renderer COMMAND test_spirv_renderer)

# Header Writer tests
add_executable(test_header_writer
    test_header_writer.cpp
    ../src/header_writer.cpp
)

target_include_directories(test_header_writer PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../src)
add_test(NAME test_header_writer COMMAND test_header_writer)

# Integration tests (end-to-end)
add_executable(test_integration
    test_integration.cpp
)

target_include_directories(test_integration PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../src)
target_compile_definitions(test_integration PRIVATE CMAKE_BINARY_DIR="${CMAKE_BINARY_DIR}")
add_test(NAME test_integration COMMAND test_integration)
