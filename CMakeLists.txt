cmake_minimum_required(VERSION 3.22)
project(WindowKill CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# Writes build/compile_commands.json so clangd / VS Code / CLion know every
# include path (including raylib.h) and stop flagging errors.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- raylib -----------------------------------------------------------------
# raylib 6.2 lives in third_party/raylib and is always built from there, so
# raylib.h is a real file in the project (third_party/raylib/src/raylib.h) and
# the build never depends on whatever raylib the system happens to have.
# (DrawCircleLinesEx only exists since raylib 6.2; 5.x does not have it.)
set(RAYLIB_DIR ${CMAKE_SOURCE_DIR}/third_party/raylib)
if(NOT EXISTS ${RAYLIB_DIR}/src/raylib.h)
  message(FATAL_ERROR "third_party/raylib is missing. Restore it (see README-linux.md).")
endif()
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
add_subdirectory(${RAYLIB_DIR} raylib)

# --- game -------------------------------------------------------------------
add_executable(windowkill src/main.cpp)
target_link_libraries(windowkill PRIVATE raylib)

# Dev multi-window support (src/multiwindow.h) talks to the GLFW that is
# already built into raylib, so it needs GLFW's header.
target_include_directories(windowkill PRIVATE
  ${RAYLIB_DIR}/src
  ${RAYLIB_DIR}/src/external/glfw/include)

# Put the fonts next to the executable (the game loads them relative to it).
add_custom_command(TARGET windowkill POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          ${CMAKE_SOURCE_DIR}/src/fonts $<TARGET_FILE_DIR:windowkill>/fonts)
