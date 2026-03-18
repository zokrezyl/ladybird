# AK - Core utility library

file(GLOB AK_SOURCES "${LADYBIRD_SOURCE_DIR}/AK/*.cpp")

# Exclude platform-specific files
list(FILTER AK_SOURCES EXCLUDE REGEX ".*Windows.*")
if(NOT APPLE)
    list(FILTER AK_SOURCES EXCLUDE REGEX ".*Darwin.*")
endif()

# Generate Backtrace.h
set(BACKTRACE_HEADER "${CMAKE_BINARY_DIR}/AK/Backtrace.h")
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/AK")
file(WRITE "${BACKTRACE_HEADER}" "#pragma once\n#include <AK/StringView.h>\nnamespace AK {\nvoid dump_backtrace();\nvoid fill_symbolicated_backtrace(Span<StringView>, Span<FlatPtr>);\n}\n")

add_library(AK STATIC ${AK_SOURCES})

target_include_directories(AK PUBLIC
    ${LADYBIRD_SOURCE_DIR}
    ${CMAKE_BINARY_DIR}
)

# simdutf for fast UTF processing
find_package(simdutf REQUIRED)
target_link_libraries(AK PRIVATE simdutf::simdutf)

# fmt for dragonbox float conversion
find_package(fmt REQUIRED)
target_link_libraries(AK PRIVATE fmt::fmt)
