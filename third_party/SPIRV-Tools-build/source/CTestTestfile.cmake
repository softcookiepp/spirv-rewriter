# CMake generated Testfile for 
# Source directory: /home/me/development/spirv-rewriter/third_party/SPIRV-Tools/source
# Build directory: /home/me/development/spirv-rewriter/third_party/SPIRV-Tools-build/source
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[spirv-tools-symbol-exports-SPIRV-Tools-shared]=] "/home/me/.hermes/installs/06a96a1ab6b32e13/environments/95853f0a338145f59d48314811f4cb71/venv/bin/python3" "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/utils/check_symbol_exports.py" "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools-build/source/libSPIRV-Tools-shared.so")
set_tests_properties([=[spirv-tools-symbol-exports-SPIRV-Tools-shared]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/CMakeLists.txt;269;add_test;/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/source/CMakeLists.txt;342;spvtools_check_symbol_exports;/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/source/CMakeLists.txt;352;spirv_tools_default_target_options;/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/source/CMakeLists.txt;0;")
add_test([=[spirv-tools-symbol-exports-SPIRV-Tools-static]=] "/home/me/.hermes/installs/06a96a1ab6b32e13/environments/95853f0a338145f59d48314811f4cb71/venv/bin/python3" "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/utils/check_symbol_exports.py" "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools-build/source/libSPIRV-Tools.a")
set_tests_properties([=[spirv-tools-symbol-exports-SPIRV-Tools-static]=] PROPERTIES  _BACKTRACE_TRIPLES "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/CMakeLists.txt;269;add_test;/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/source/CMakeLists.txt;342;spvtools_check_symbol_exports;/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/source/CMakeLists.txt;364;spirv_tools_default_target_options;/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/source/CMakeLists.txt;0;")
subdirs("opt")
subdirs("reduce")
subdirs("fuzz")
subdirs("link")
subdirs("lint")
subdirs("diff")
