# LibWeb for Yetty - with YDraw rendering

set(LIBWEB_DIR "${LADYBIRD_SOURCE_DIR}/Libraries/LibWeb")

# Glob all sources recursively
file(GLOB_RECURSE ALL_SOURCES "${LIBWEB_DIR}/*.cpp")

# Exclude Skia-specific files
list(FILTER ALL_SOURCES EXCLUDE REGEX ".*DisplayListPlayerSkia.*")
# Exclude YDraw player for now - it needs Skia headers removed
list(FILTER ALL_SOURCES EXCLUDE REGEX ".*DisplayListPlayerYDraw.*")
# Exclude SVG (not needed for terminal rendering)
list(FILTER ALL_SOURCES EXCLUDE REGEX ".*/SVG/.*")
# Exclude video/audio (not needed)
list(FILTER ALL_SOURCES EXCLUDE REGEX ".*Video.*")
list(FILTER ALL_SOURCES EXCLUDE REGEX ".*Audio.*")
list(FILTER ALL_SOURCES EXCLUDE REGEX ".*Media.*")
# Exclude WebGL (needs Skia)
list(FILTER ALL_SOURCES EXCLUDE REGEX ".*/WebGL/.*")

set(SOURCES ${ALL_SOURCES})

add_library(LibWeb STATIC ${SOURCES})
add_library(Lagom::web ALIAS LibWeb)

target_include_directories(LibWeb PUBLIC
    ${LADYBIRD_SOURCE_DIR}
    ${LADYBIRD_SOURCE_DIR}/Libraries
    ${LADYBIRD_SOURCE_DIR}/Services
    ${CMAKE_BINARY_DIR}
    ${CMAKE_BINARY_DIR}/Libraries
    ${CMAKE_BINARY_DIR}/Services
)

target_compile_definitions(LibWeb PUBLIC YDRAW_RENDERING_ONLY)

target_link_libraries(LibWeb PUBLIC
    AK
    LibCore
    LibCompress
    LibCrypto
    LibDNS
    LibFileSystem
    LibGC
    LibGfx
    LibHTTP
    LibIPC
    LibJS
    LibMain
    LibRegex
    LibRequests
    LibSyntax
    LibTextCodec
    LibTLS
    LibUnicode
    LibURL
    LibWasm
    LibWebSocket
    LibXML
)

target_link_libraries(LibWeb PRIVATE OpenSSL::SSL OpenSSL::Crypto)
