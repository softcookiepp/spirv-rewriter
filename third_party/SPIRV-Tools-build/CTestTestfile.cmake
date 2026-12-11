# CMake generated Testfile for 
# Source directory: /home/me/development/spirv-rewriter/third_party/SPIRV-Tools
# Build directory: /home/me/development/spirv-rewriter/third_party/SPIRV-Tools-build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test([=[spirv-tools-copyrights]=] "/home/me/.hermes/installs/06a96a1ab6b32e13/environments/95853f0a338145f59d48314811f4cb71/venv/bin/python3" "utils/check_copyright.py")
set_tests_properties([=[spirv-tools-copyrights]=] PROPERTIES  WORKING_DIRECTORY "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools" _BACKTRACE_TRIPLES "/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/CMakeLists.txt;376;add_test;/home/me/development/spirv-rewriter/third_party/SPIRV-Tools/CMakeLists.txt;0;")
subdirs("external")
subdirs("source")
subdirs("tools")
subdirs("test")
subdirs("examples")
