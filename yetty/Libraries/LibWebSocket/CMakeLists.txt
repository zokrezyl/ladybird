# LibWebSocket for Yetty
file(GLOB_RECURSE SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibWebSocket/*.cpp")
add_library(LibWebSocket STATIC ${SOURCES})
add_library(Lagom::websocket ALIAS LibWebSocket)
target_include_directories(LibWebSocket PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibWebSocket PUBLIC AK LibCore LibCrypto LibTLS)
