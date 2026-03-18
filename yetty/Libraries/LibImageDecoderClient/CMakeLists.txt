# LibImageDecoderClient for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibImageDecoderClient/*.cpp")
add_library(LibImageDecoderClient STATIC ${SOURCES})
add_library(Lagom::imagedecoderclient ALIAS LibImageDecoderClient)
target_include_directories(LibImageDecoderClient PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibImageDecoderClient PUBLIC AK LibCore LibIPC LibGfx)
