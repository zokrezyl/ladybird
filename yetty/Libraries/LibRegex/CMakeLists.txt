# LibRegex for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibRegex/*.cpp")
add_library(LibRegex STATIC ${SOURCES})
add_library(Lagom::regex ALIAS LibRegex)
target_include_directories(LibRegex PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibRegex PUBLIC AK LibUnicode)
