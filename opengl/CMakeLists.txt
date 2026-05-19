cmake_minimum_required(VERSION 4.0 FATAL_ERROR)

project(OpenGLrenderer LANGUAGES C)
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_C_STANDARD_REQUIRED ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR};${CMAKE_CURRENT_SOURCE_DIR}/src")

if (NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose the type of build (Debug, Release, etc.)" FORCE)
endif()

add_subdirectory(include/cglm/ EXCLUDE)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
find_package(Freetype REQUIRED)

file(GLOB_RECURSE ASSET_FILES "assets/*")

foreach(ASSET_FILE ${ASSET_FILES})
  file(RELATIVE_PATH DESTINATION_PATH "${CMAKE_CURRENT_SOURCE_DIR}" "${ASSET_FILE}")
  add_custom_command(
    OUTPUT "${CMAKE_BINARY_DIR}/${DESTINATION_PATH}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${ASSET_FILE}" "${CMAKE_BINARY_DIR}/${DESTINATION_PATH}"
    DEPENDS "${ASSET_FILE}"
  )
  message("Copying \"${ASSET_FILE}\" into \"${CMAKE_BINARY_DIR}/${DESTINATION_PATH}\"")
  list(APPEND ASSET_OUTPUTS "${CMAKE_BINARY_DIR}/${DESTINATION_PATH}")
endforeach()

add_custom_target(Assets ALL DEPENDS ${ASSET_OUTPUTS})

add_executable(OpenGLrenderer
  src/main.c
  src/renderer.c
  src/file.c
  src/font.c
)

add_dependencies(OpenGLrenderer Assets)

target_compile_definitions(OpenGLrenderer PUBLIC _POSIX_SOURCE $<$<CONFIG:Debug>:DEBUG=1>)

add_library(glad
            STATIC
            ${CMAKE_CURRENT_SOURCE_DIR}/src/glad.c
            ${CMAKE_CURRENT_SOURCE_DIR}/include/glad/glad.h
            ${CMAKE_CURRENT_SOURCE_DIR}/include/KHR/khrplatform.h)

target_include_directories(OpenGLrenderer
  PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include
  ${OPENGL_INCLUDE_DIRS}
  ${FREETYPE_INCLUDE_DIRS}
  ${GLFW_INCLUDE_DIRS}
)

target_link_libraries(OpenGLrenderer
  PRIVATE
  glad
  ${OPENGL_LIBRARIES}
  ${FREETYPE_LIBRARIES}
  glfw
  m
  cglm_headers
)
