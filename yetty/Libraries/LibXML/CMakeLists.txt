# LibXML for Yetty
file(GLOB_RECURSE SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibXML/*.cpp")
add_library(LibXML STATIC ${SOURCES})
add_library(Lagom::xml ALIAS LibXML)
target_include_directories(LibXML PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibXML PUBLIC AK LibCore)
