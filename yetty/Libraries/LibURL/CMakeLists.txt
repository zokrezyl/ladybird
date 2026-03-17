# LibURL for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibURL/*.cpp")
add_library(LibURL STATIC ${SOURCES})
add_library(Lagom::url ALIAS LibURL)
target_include_directories(LibURL PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR})
target_link_libraries(LibURL PUBLIC AK LibUnicode)
