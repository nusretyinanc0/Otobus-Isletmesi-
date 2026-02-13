# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\IsletmeUygulamasi_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\IsletmeUygulamasi_autogen.dir\\ParseCache.txt"
  "IsletmeUygulamasi_autogen"
  )
endif()
