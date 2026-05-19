cmake_minimum_required(VERSION 4.0)

project(autoBuild)

add_executable(autoBuild)

target_sources(autoBuild
              PRIVATE
              main.cpp
)

set(CONFIG_FILE "${CMAKE_CURRENT_SOURCE_DIR}/project.conf")
if(NOT EXISTS ${CONFIG_FILE})
  message(FATAL_ERROR "Config not found: ${CONFIG_FILE}")
endif()

file(READ ${CONFIG_FILE} CONFIG_CONTENT)

string(REGEX MATCHALL "^([a-zA-Z_][a-zA-Z0-9_]+)=?[a-zA-Z0-9_]+\\\n[a-zA-Z0-9_])*")

set(CURRENT_LIST "")

foreach(line IN LISTS CONFIG_LINES)
  string(STRIP "${line}" line)

  if(line STREQUAL "" OR line MATCHES "^//")
    continue()
  endif()

  if(line MATCHES "^\\[([a-zA-Z0-9_]+)\\]$")
    set(SECTION_NAME "${CMAKE_MATCH_1}")
    string(TOLOWER "${SECTION_NAME}" SECTION_NAME)
    set(CURRENT_LIST "SECTION_${SECTION_NAME}_LIST")
    message(STATUS "Entering section ${SECTION_NAME} (${CURRENT_LIST_VAR})")
  else()
    if(NOT CURRENT_LIST)
      message(WARNING "ignoring data before first section (\"${line}\")")
      continue()
    endif()

    if(line MATCHES "^([^=]+)=(.*)$")
      string(STRIP "${CMAKE_MATCH_1}" key)
      string(STRIP "${CMAKE_MATCH_2}" value)
      set(entry "${key}=${value}")
    else()
      set(entry "${line}")
    endif()

    list(APPEND ${CURRENT_LIST} "${entry}")
  endif()
endforeach()

if(DEFINED SECTION_define_LIST)
  message(STATUS "define list found:[")
  foreach(define IN LISTS SECTION_define_LIST)
    message(STATUS "\t${define}")
  endforeach()
  message(STATUS "]")
else()
  message(ERROR "failed to parse config")
endif()

