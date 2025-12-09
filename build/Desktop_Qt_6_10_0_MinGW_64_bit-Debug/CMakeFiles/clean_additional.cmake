# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\praktika_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\praktika_autogen.dir\\ParseCache.txt"
  "Praktika_autogen"
  )
endif()
