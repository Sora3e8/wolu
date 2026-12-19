cmake_minimum_required(VERSION 3.19)
project(testkit VERSION 1.0.0 LANGUAGES CXX)

file(GLOB_RECURSE SRC_FILES src/*.cc src/*.cpp)
add_executable(${PROJECT_NAME} ${SRC_FILES})
add_subdirectory(wol_probe)
add_dependencies(testkit wol_probe)
target_link_libraries(${PROJECT_NAME} PRIVATE ${COMPONENT_NAME})
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include/")
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/../include")
target_compile_definitions(${PROJECT_NAME} PRIVATE EXECUTABLE_NAME=\"${PROJECT_NAME}\")
target_compile_definitions(${PROJECT_NAME} PRIVATE ROOTBIN_NAME=\"${ROOTBIN_NAME}\")
target_compile_definitions(${PROJECT_NAME} PRIVATE BINARY_DIR=\"${CMAKE_BINARY_DIR}\")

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

add_test(NAME "Magic integrity" COMMAND ${PROJECT_NAME} --magic)

if(DO_TEST)
  add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD COMMAND ${CMAKE_CTEST_COMMAND} -C ${CMAKE_BUILD_TYPE} --output-on-failure)
endif()


