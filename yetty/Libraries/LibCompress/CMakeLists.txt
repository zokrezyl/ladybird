# LibCompress for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibCompress/*.cpp")
add_library(LibCompress STATIC ${SOURCES})
add_library(Lagom::compress ALIAS LibCompress)
target_include_directories(LibCompress PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
find_package(ZLIB REQUIRED)
target_link_libraries(LibCompress PUBLIC AK ZLIB::ZLIB)
