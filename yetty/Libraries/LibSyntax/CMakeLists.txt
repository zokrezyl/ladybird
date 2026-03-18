# LibSyntax for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibSyntax/*.cpp")
add_library(LibSyntax STATIC ${SOURCES})
add_library(Lagom::syntax ALIAS LibSyntax)
target_include_directories(LibSyntax PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibSyntax PUBLIC AK)
