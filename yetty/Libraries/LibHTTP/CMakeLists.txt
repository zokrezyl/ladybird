# LibHTTP for Yetty
file(GLOB_RECURSE SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibHTTP/*.cpp")
add_library(LibHTTP STATIC ${SOURCES})
add_library(Lagom::http ALIAS LibHTTP)
target_include_directories(LibHTTP PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibHTTP PUBLIC AK LibCore LibURL LibCompress LibFileSystem LibTextCodec LibDatabase LibRegex)
