# LibDatabase for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibDatabase/*.cpp")
add_library(LibDatabase STATIC ${SOURCES})
add_library(Lagom::database ALIAS LibDatabase)
target_include_directories(LibDatabase PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR})
target_link_libraries(LibDatabase PUBLIC AK)
