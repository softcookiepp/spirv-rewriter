#----------------------------------------------------------------
# Generated CMake target import file for configuration "Release".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "tart::tart" for configuration "Release"
set_property(TARGET tart::tart APPEND PROPERTY IMPORTED_CONFIGURATIONS RELEASE)
set_target_properties(tart::tart PROPERTIES
  IMPORTED_LINK_INTERFACE_LANGUAGES_RELEASE "CXX"
  IMPORTED_LOCATION_RELEASE "${_IMPORT_PREFIX}/lib/libtart.a"
  )

list(APPEND _cmake_import_check_targets tart::tart )
list(APPEND _cmake_import_check_files_for_tart::tart "${_IMPORT_PREFIX}/lib/libtart.a" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
