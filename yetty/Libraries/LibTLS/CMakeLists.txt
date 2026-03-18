# LibTLS for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibTLS/*.cpp")
add_library(LibTLS STATIC ${SOURCES})
add_library(Lagom::tls ALIAS LibTLS)
target_include_directories(LibTLS PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibTLS PUBLIC AK LibCore LibCrypto)
