# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "Qt\\CMakeFiles\\Qt_module_autogen.dir\\AutogenUsed.txt"
  "Qt\\CMakeFiles\\Qt_module_autogen.dir\\ParseCache.txt"
  "Qt\\Qt_module_autogen"
  )
endif()
