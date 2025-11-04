# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\FlightTicketManagementApp_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\FlightTicketManagementApp_autogen.dir\\ParseCache.txt"
  "FlightTicketManagementApp_autogen"
  )
endif()
