# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\TCPclient_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\TCPclient_autogen.dir\\ParseCache.txt"
  "TCPclient_autogen"
  )
endif()
