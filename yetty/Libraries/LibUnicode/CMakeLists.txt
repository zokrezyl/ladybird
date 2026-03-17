# LibUnicode for Yetty
file(GLOB_RECURSE SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibUnicode/*.cpp")
add_library(LibUnicode STATIC ${SOURCES})
add_library(Lagom::unicode ALIAS LibUnicode)
target_include_directories(LibUnicode PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR})
target_link_libraries(LibUnicode PUBLIC AK)
