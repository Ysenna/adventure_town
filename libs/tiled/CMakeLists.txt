# Standalone reader for Tiled maps. Depends only on the standard library and,
# internally, on tinyxml2.
include(FetchContent)
FetchContent_Declare(tinyxml2
  GIT_REPOSITORY https://github.com/leethomason/tinyxml2.git
  GIT_TAG 11.0.0
  GIT_SHALLOW TRUE
  SYSTEM
  FIND_PACKAGE_ARGS)
FetchContent_MakeAvailable(tinyxml2)

add_library(tiled STATIC src/loader.cpp)
add_library(tiled::tiled ALIAS tiled)
target_compile_features(tiled PUBLIC cxx_std_20)
target_include_directories(tiled PUBLIC include)
target_link_libraries(tiled PRIVATE tinyxml2::tinyxml2)
target_compile_options(tiled PRIVATE $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra>)
