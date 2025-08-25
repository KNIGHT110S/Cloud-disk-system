# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\TCPserver_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\TCPserver_autogen.dir\\ParseCache.txt"
  "TCPserver_autogen"
  )
endif()
