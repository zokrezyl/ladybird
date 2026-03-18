# LibRequests for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibRequests/*.cpp")
add_library(LibRequests STATIC ${SOURCES})
add_library(Lagom::requests ALIAS LibRequests)
target_include_directories(LibRequests PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibRequests PUBLIC AK LibCore LibURL)
