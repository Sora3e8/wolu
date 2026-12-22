cmake_minimum_required(VERSION 3.19)

file(READ "${CMAKE_SOURCE_DIR}/.cz.toml" COMMITIZEN_FILE)
string(REGEX MATCH "version[ \t]*=[ \t]*\"([^\"]+)\"" _ "${COMMITIZEN_FILE}")
set(COMMITIZEN_VERSION "${CMAKE_MATCH_1}")

project(wolu VERSION ${COMMITIZEN_VERSION} LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(ROOTBIN_NAME ${PROJECT_NAME})

option(USE_ASAN "Toggle for Asan [ON] if not arm" ON)
option(DO_TEST "Toggle for unit tests [ON] if ${PROJECT_NAME} is primary build target" ON)


include(GNUInstallDirs)
file(GLOB_RECURSE SRC_FILES src/*.cc src/*.cpp)

add_executable(${PROJECT_NAME} ${SRC_FILES})
target_compile_definitions(${PROJECT_NAME} PRIVATE EXECUTABLE_NAME=\"${PROJECT_NAME}\")
include_directories(include)

message("Platform: ${CMAKE_SYSTEM_PROCESSOR}")
message("Compiler: ${CMAKE_CXX_COMPILER_ID}")
message("Build type: ${CMAKE_BUILD_TYPE}")

if(NOT ${CMAKE_PROJECT_NAME} STREQUAL ${PROJECT_NAME})
  if (${TESTS})
    message("[${PROJECT_NAME}]: Disabling tests as not primary target of the build")
    set(DO_TEST OFF)
  endif()
  if (${USE_ASAN})
    message("[${PROJECT_NAME}]: Disabling Asan as not primary target of the build")
    set(USE_ASAN OFF)
  endif()
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(DO_TEST OFF)
endif()
if(CMAKE_BUILD_TYPE STREQUAL "Release" AND USE_ASAN)
  message(WARNING "Asan requested, but disabled because build type: Release")
  set(USE_ASAN OFF)
endif()

# Condition for arm as of now there's an upstream issue with pagesize
if(${CMAKE_SYSTEM_PROCESSOR} MATCHES "(arm|aarch64)")
  if(${USE_ASAN})
    message(WARNING "Asan requested, but platform ${CMAKE_SYSTEM_PROCESSOR} \ndisabling Asan due to pagesize issues.")
    set(USE_ASAN OFF)
  endif()
endif()

if(${USE_ASAN})
  message("Asan [enabled]")
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND USE_ASAN)
  target_compile_options(${PROJECT_NAME} PRIVATE $<$<BOOL:${USE_ASAN}>: -fsanitize=address>)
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
  target_link_options(${PROJECT_NAME} PRIVATE $<$<BOOL:${USE_ASAN}>:-fsanitize=address>)
endif()

# Compress the manpage
add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.1.gz
  COMMAND gzip -c ${CMAKE_CURRENT_SOURCE_DIR}/man/${PROJECT_NAME}.1 > ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.1.gz
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
  DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/man/wolu.1
VERBATIM)

add_custom_target(manpage ALL DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.1.gz)

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.1.gz DESTINATION ${CMAKE_INSTALL_MANDIR}/man1)

if(${CMAKE_CURRENT_SOURCE_DIR} STREQUAL ${CMAKE_SOURCE_DIR})
 enable_testing()
 add_subdirectory(tests)
endif()

# Package generator setup
set(CPACK_PACKAGE_NAME "${PROJECT_NAME}")
set(CPACK_PACKAGE_VENDOR "Sora3e8")
set(CPACK_PACKAGE_CONTACT "sora3e8@protonmail.com")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "${PROJECT_NAME} - Simple wake-on-lan utility")
set(CPACK_PACKAGE_HOMEPAGE_URL "https://github.com/Sora3e8/wolu")
set(CPACK_PACKAGE_VERSION ${COMMITIZEN_VERSION})
set(CPACK_OUTPUT_FILE_PREFIX "${CMAKE_BINARY_DIR}/packages")
set(CPACK_GENERATOR "DEB;RPM")

# Deb package
set(CPACK_DEBIAN_FILE_NAME DEB-DEFAULT)
set(CPACK_DEBIAN_PACKAGE_DESCRIPTION 
"${PROJECT_NAME} - Simple wake-on-lan utility
Allows you to wake up machine in LAN using wake-on-lan magic packet."
)
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Sora3e8 <sora3e8@protonmail.com>")
set(CPACK_DEBIAN_PACKAGE_SECTION "utils")
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)

# Rpm package
set(CPACK_RPM_FILE_NAME RPM-DEFAULT)
set(CPACK_RPM_PACKAGE_DESCRIPTION 
"${PROJECT_NAME} - Simple wake-on-lan utility
Allows you to wake up machine in LAN using wake-on-lan magic packet."
)
set(CPACK_RPM_PACKAGE_GROUP "Applications/Internet")
set(CPACK_RPM_PACKAGE_LICENSE "MIT")
set(CPACK_RPM_PACKAGE_AUTOREQ ON)

include(CPack)
