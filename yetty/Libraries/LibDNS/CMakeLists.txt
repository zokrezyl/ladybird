# LibDNS for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibDNS/*.cpp")
add_library(LibDNS STATIC ${SOURCES})
add_library(Lagom::dns ALIAS LibDNS)
target_include_directories(LibDNS PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibDNS PUBLIC AK LibCore)
