# LibJS for Yetty

set(LIBJS_DIR "${LADYBIRD_SOURCE_DIR}/Libraries/LibJS")

file(GLOB_RECURSE SOURCES "${LIBJS_DIR}/*.cpp")

# Exclude ASM interpreter generator - needs special handling
list(FILTER SOURCES EXCLUDE REGEX ".*gen_asm_offsets.*")

add_library(LibJS STATIC ${SOURCES})
add_library(Lagom::js ALIAS LibJS)

target_include_directories(LibJS PUBLIC
    ${LADYBIRD_SOURCE_DIR}
    ${LADYBIRD_SOURCE_DIR}/Libraries
    ${CMAKE_BINARY_DIR}
    ${CMAKE_BINARY_DIR}/Libraries
)

target_link_libraries(LibJS PUBLIC
    AK
    LibCore
    LibCrypto
    LibFileSystem
    LibGC
    LibRegex
    LibSyntax
    LibTextCodec
    LibUnicode
    LibURL
)

# LibJS needs simdutf
find_package(simdutf REQUIRED)
target_link_libraries(LibJS PRIVATE simdutf::simdutf)
