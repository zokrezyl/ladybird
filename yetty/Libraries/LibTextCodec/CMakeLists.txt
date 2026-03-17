# LibTextCodec for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibTextCodec/*.cpp")
add_library(LibTextCodec STATIC ${SOURCES})
add_library(Lagom::textcodec ALIAS LibTextCodec)
target_include_directories(LibTextCodec PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR})
target_link_libraries(LibTextCodec PUBLIC AK)
