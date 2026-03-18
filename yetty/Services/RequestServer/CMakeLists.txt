# RequestServer for Yetty

set(RS_DIR "${LADYBIRD_SOURCE_DIR}/Services/RequestServer")

file(GLOB SOURCES "${RS_DIR}/*.cpp")

add_executable(RequestServer ${SOURCES})

target_include_directories(RequestServer PRIVATE
    ${LADYBIRD_SOURCE_DIR}
    ${LADYBIRD_SOURCE_DIR}/Libraries
    ${LADYBIRD_SOURCE_DIR}/Services
    ${CMAKE_BINARY_DIR}
    ${CMAKE_BINARY_DIR}/Services
)

find_package(CURL REQUIRED)

target_link_libraries(RequestServer PRIVATE
    LibCore
    LibCrypto
    LibDNS
    LibFileSystem
    LibHTTP
    LibIPC
    LibMain
    LibRequests
    LibTLS
    LibURL
    LibWebSocket
    OpenSSL::SSL
    OpenSSL::Crypto
    CURL::libcurl
)

# Install to libexec
install(TARGETS RequestServer RUNTIME DESTINATION libexec)
