# CMake generated Testfile for 
# Source directory: /home/me/development/spirv-rewriter/third_party/SPIRV-Tools/source/lint
# Build directory: /home/me/development/spirv-rewriter/third_party/SPIRV-Tools-build/source/lint
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[spirv-tools-symbol-exports-SPIRV-Tools-lint]=] "/home/me/.hermes/installs/06a96a1ab6b32e13/environments/95853f0a338145f59d48314811f4cb71/venv/bin/python3" "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/utils/check_symbol_exports.py" "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools-build/source/lint/libSPIRV-Tools-lint.a")
set_tests_properties([=[spirv-tools-symbol-exports-SPIRV-Tools-lint]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/CMakeLists.txt;269;add_test;/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/source/lint/CMakeLists.txt;41;spvtools_check_symbol_exports;/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/source/lint/CMakeLists.txt;0;")
