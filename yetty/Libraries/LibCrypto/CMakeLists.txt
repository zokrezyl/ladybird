# LibCrypto for Yetty
file(GLOB_RECURSE SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibCrypto/*.cpp")
add_library(LibCrypto STATIC ${SOURCES})
add_library(Lagom::crypto ALIAS LibCrypto)
target_include_directories(LibCrypto PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR})
target_link_libraries(LibCrypto PUBLIC AK)
