# LibWebView for Yetty

set(LIBWEBVIEW_DIR "${LADYBIRD_SOURCE_DIR}/Libraries/LibWebView")

file(GLOB SOURCES "${LIBWEBVIEW_DIR}/*.cpp")

# Exclude platform-specific files
list(FILTER SOURCES EXCLUDE REGEX ".*Mach.*")
list(FILTER SOURCES EXCLUDE REGEX ".*Darwin.*")

add_library(LibWebView STATIC ${SOURCES})
add_library(Lagom::webview ALIAS LibWebView)

target_include_directories(LibWebView PUBLIC
    ${LADYBIRD_SOURCE_DIR}
    ${LADYBIRD_SOURCE_DIR}/Libraries
    ${LADYBIRD_SOURCE_DIR}/Services
    ${CMAKE_BINARY_DIR}
    ${CMAKE_BINARY_DIR}/Libraries
    ${CMAKE_BINARY_DIR}/Services
)

target_compile_definitions(LibWebView PUBLIC YDRAW_RENDERING_ONLY)

target_link_libraries(LibWebView PUBLIC
    AK
    LibCore
    LibFileSystem
    LibGfx
    LibImageDecoderClient
    LibIPC
    LibJS
    LibMain
    LibRequests
    LibURL
    LibWeb
)

target_link_libraries(LibWebView PRIVATE OpenSSL::SSL OpenSSL::Crypto)
