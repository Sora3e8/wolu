cmake_minimum_required(VERSION 3.19)
project(wol_probe VERSION 1.0.0 LANGUAGES CXX)

file(GLOB_RECURSE SRC_FILES src/*.cc src/*.cpp  ${CMAKE_SOURCE_DIR}/src/mac_parser.cc)
add_executable(${PROJECT_NAME} ${SRC_FILES})
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include/" "${CMAKE_SOURCE_DIR}/include/")

if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND USE_ASAN)
  target_compile_options(${PROJECT_NAME} PRIVATE $<$<BOOL:${USE_ASAN}>: -fsanitize=address,undefined -g>)
endif()

# MSVC specific flags
if(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  # Maximal MSVC optimizaton
  target_compile_options(${PROJECT_NAME} PRIVATE $<$<CONFIG:Release>: -O2>)
  # Extra warnings
  target_compile_options(${PROJECT_NAME} PRIVATE $<$<CONFIG:Debug>: -Wall>)
  # Fixes Asan MSVC issues
  target_compile_definitions(${PROJECT_NAME} PRIVATE $<$<BOOL:${USE_ASAN}>: _DISABLE_VECTOR_ANNOTATION _DISABLE_STRING_ANNOTATION _DISABLE_OPTIONAL_ANNOTATION>)
else()
  # Maximal optimization
  target_compile_options(${PROJECT_NAME} PRIVATE $<$<CONFIG:Release>: -O3>)
  # Extra warnings
  target_compile_options(${PROJECT_NAME} PRIVATE $<$<CONFIG:Debug>: -Wall -Wextra -Wpedantic -fno-omit-frame-pointer>)
  # Linking Asan required on linux
  target_link_options(${PROJECT_NAME} PRIVATE $<$<BOOL:${USE_ASAN}>:-fsanitize=address,undefined>)
endif()

