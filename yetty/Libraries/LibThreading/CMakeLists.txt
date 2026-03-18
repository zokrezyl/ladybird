# LibThreading for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibThreading/*.cpp")
add_library(LibThreading STATIC ${SOURCES})
add_library(Lagom::threading ALIAS LibThreading)
target_include_directories(LibThreading PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibThreading PUBLIC AK LibCore)
