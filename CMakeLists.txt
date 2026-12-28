cmake_minimum_required(VERSION 3.24)
project(adventure_town LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "Build type" FORCE)
endif()

# --- Dependencies: use the system package if suitable, otherwise download ---
include(FetchContent)

# SDL's build stops if these optional X11 extensions lack headers, so only
# enable the ones that are present.
if(UNIX AND NOT APPLE)
  include(CheckIncludeFile)
  set(CMAKE_REQUIRED_FLAGS "-include X11/Xlib.h")
  check_include_file(X11/extensions/scrnsaver.h HAVE_XSCRNSAVER_H)
  check_include_file(X11/extensions/XTest.h HAVE_XTEST_H)
  unset(CMAKE_REQUIRED_FLAGS)
  if(NOT HAVE_XSCRNSAVER_H)
    set(SDL_X11_XSCRNSAVER OFF CACHE BOOL "" FORCE)
  endif()
  if(NOT HAVE_XTEST_H)
    set(SDL_X11_XTEST OFF CACHE BOOL "" FORCE)
  endif()
endif()

# 3.4 is the first version with built-in PNG loading (SDL_LoadPNG).
FetchContent_Declare(SDL3
  GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
  GIT_TAG release-3.4.22
  GIT_SHALLOW TRUE
  SYSTEM
  FIND_PACKAGE_ARGS 3.4)
FetchContent_MakeAvailable(SDL3)

# --- Our own libraries, independent of the engine ---
add_subdirectory(libs/tiled)

# --- Engine: reusable, knows nothing about this particular game ---
add_library(engine STATIC
  engine/assets/asset_manager.cpp
  engine/core/clock.cpp
  engine/core/engine.cpp
  engine/core/input.cpp
  engine/render/renderer.cpp)
target_include_directories(engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(engine PUBLIC SDL3::SDL3 tiled::tiled)
target_compile_options(engine PRIVATE $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra>)

# --- Game ---
add_executable(adventure_town
  game/main.cpp
  game/camera_controller.cpp
  game/adventure_town.cpp)
target_link_libraries(adventure_town PRIVATE engine)
target_compile_options(adventure_town PRIVATE $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra>)

# Link assets next to the executable, so maps saved in Tiled show up on the
# next run without a rebuild.
add_custom_command(TARGET adventure_town POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E create_symlink
    ${CMAKE_CURRENT_SOURCE_DIR}/assets $<TARGET_FILE_DIR:adventure_town>/assets)
