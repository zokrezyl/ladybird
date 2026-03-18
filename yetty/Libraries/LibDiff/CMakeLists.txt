# LibDiff for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibDiff/*.cpp")
add_library(LibDiff STATIC ${SOURCES})
add_library(Lagom::diff ALIAS LibDiff)
target_include_directories(LibDiff PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibDiff PUBLIC AK)
