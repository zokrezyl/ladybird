# WebContent service for Yetty

set(WEBCONTENT_DIR "${LADYBIRD_SOURCE_DIR}/Services/WebContent")

file(GLOB SOURCES "${WEBCONTENT_DIR}/*.cpp")

add_executable(WebContent ${SOURCES})

target_include_directories(WebContent PRIVATE
    ${LADYBIRD_SOURCE_DIR}
    ${LADYBIRD_SOURCE_DIR}/Libraries
    ${LADYBIRD_SOURCE_DIR}/Services
    ${CMAKE_BINARY_DIR}
    ${CMAKE_BINARY_DIR}/Libraries
    ${CMAKE_BINARY_DIR}/Services
)

target_compile_definitions(WebContent PRIVATE YDRAW_RENDERING_ONLY)

target_link_libraries(WebContent PRIVATE
    LibCore
    LibFileSystem
    LibGfx
    LibIPC
    LibJS
    LibMain
    LibWeb
    LibWebView
    OpenSSL::SSL
    OpenSSL::Crypto
)

# Install to libexec
install(TARGETS WebContent RUNTIME DESTINATION libexec)
