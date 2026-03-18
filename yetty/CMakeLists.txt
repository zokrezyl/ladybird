# Yetty - YDraw-based headless Ladybird build
# This CMake overlay builds only what's needed for terminal rendering via YDraw

cmake_minimum_required(VERSION 3.25)

project(yetty
    VERSION 0.1.0
    LANGUAGES C CXX
    DESCRIPTION "Yetty - Ladybird browser with YDraw terminal rendering"
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Point to upstream Ladybird sources
get_filename_component(LADYBIRD_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/.." ABSOLUTE)
set(LADYBIRD_SOURCE_DIR "${LADYBIRD_SOURCE_DIR}" CACHE PATH "Ladybird source directory")

# Use vcpkg packages from upstream build if available
set(VCPKG_TARGET_TRIPLET "x64-linux-dynamic")
set(VCPKG_INSTALLED_DIR "${LADYBIRD_SOURCE_DIR}/Build/release/vcpkg_installed")
set(_VCPKG_INSTALLED_DIR "${VCPKG_INSTALLED_DIR}")
set(VCPKG_INSTALLED "${VCPKG_INSTALLED_DIR}/${VCPKG_TARGET_TRIPLET}")
if(EXISTS "${VCPKG_INSTALLED}")
    list(APPEND CMAKE_PREFIX_PATH "${VCPKG_INSTALLED}/share")
    list(APPEND CMAKE_PREFIX_PATH "${VCPKG_INSTALLED}")
    # Add vcpkg include directories globally
    include_directories(${VCPKG_INSTALLED}/include)
    include_directories(${VCPKG_INSTALLED}/include/harfbuzz)
    link_directories(${VCPKG_INSTALLED}/lib)
    message(STATUS "Using vcpkg packages from: ${VCPKG_INSTALLED}")
endif()

# Include paths
include_directories(${LADYBIRD_SOURCE_DIR})
include_directories(${LADYBIRD_SOURCE_DIR}/Libraries)
include_directories(${LADYBIRD_SOURCE_DIR}/Services)
include_directories(${CMAKE_BINARY_DIR})
include_directories(${CMAKE_BINARY_DIR}/Libraries)
include_directories(${CMAKE_BINARY_DIR}/Services)

# Use generated headers from upstream build
set(LAGOM_BUILD_DIR "${LADYBIRD_SOURCE_DIR}/Build/release/Lagom")
if(EXISTS "${LAGOM_BUILD_DIR}")
    include_directories(${LAGOM_BUILD_DIR})
    include_directories(${LAGOM_BUILD_DIR}/Libraries)
    include_directories(${LAGOM_BUILD_DIR}/Services)
    message(STATUS "Using generated headers from: ${LAGOM_BUILD_DIR}")
endif()

# Build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Compiler flags
add_compile_options(-Wall -Wextra)
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    add_compile_options(-O2)
endif()

# YDraw-only mode - no Skia for final rendering
add_compile_definitions(YDRAW_RENDERING_ONLY)

# Find required packages
find_package(Threads REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(PkgConfig REQUIRED)

# Link threads globally
link_libraries(Threads::Threads)

# Include our helper macros
include(${CMAKE_CURRENT_SOURCE_DIR}/Meta/CMake/yetty_lib.cmake)

# Configure AK/Debug.h
configure_file(${LADYBIRD_SOURCE_DIR}/AK/Debug.h.in ${CMAKE_BINARY_DIR}/AK/Debug.h @ONLY)

# Build libraries in dependency order
add_subdirectory(AK)
add_subdirectory(Libraries/LibCore)
add_subdirectory(Libraries/LibMain)
add_subdirectory(Libraries/LibFileSystem)
add_subdirectory(Libraries/LibCompress)
add_subdirectory(Libraries/LibCrypto)
add_subdirectory(Libraries/LibTextCodec)
add_subdirectory(Libraries/LibUnicode)
add_subdirectory(Libraries/LibRegex)
add_subdirectory(Libraries/LibThreading)
add_subdirectory(Libraries/LibURL)
add_subdirectory(Libraries/LibIPC)
add_subdirectory(Libraries/LibGC)
add_subdirectory(Libraries/LibSyntax)
add_subdirectory(Libraries/LibDiff)
add_subdirectory(Libraries/LibDatabase)
add_subdirectory(Libraries/LibDNS)
add_subdirectory(Libraries/LibHTTP)
add_subdirectory(Libraries/LibTLS)
add_subdirectory(Libraries/LibWebSocket)
add_subdirectory(Libraries/LibRequests)
add_subdirectory(Libraries/LibXML)
add_subdirectory(Libraries/LibWasm)
add_subdirectory(Libraries/LibJS)
add_subdirectory(Libraries/LibGfx)
add_subdirectory(Libraries/LibImageDecoderClient)
add_subdirectory(Libraries/LibWeb)
add_subdirectory(Libraries/LibWebView)

# Services (optional - require additional dependencies)
option(YETTY_BUILD_SERVICES "Build browser services (requires SDL, simdjson, etc.)" OFF)
if(YETTY_BUILD_SERVICES)
    add_subdirectory(Services/RequestServer)
    add_subdirectory(Services/ImageDecoder)
    add_subdirectory(Services/WebContent)
endif()

message(STATUS "")
message(STATUS "Yetty build configured:")
message(STATUS "  Source dir: ${LADYBIRD_SOURCE_DIR}")
message(STATUS "  Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  YDraw rendering: ON (no Skia)")
message(STATUS "")
