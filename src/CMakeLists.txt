
add_library(${MY_MODULE})

file(GLOB_RECURSE CXX_FILES CONFIGURE_DEPENDS "*.cpp")

# Export as module
target_sources(
  ${MY_MODULE}
  PUBLIC
  FILE_SET CXX_MODULES
  TYPE CXX_MODULES
  FILES ${CXX_FILES}
)
