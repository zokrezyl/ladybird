# LibMain for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibMain/*.cpp")
add_library(LibMain STATIC ${SOURCES})
add_library(Lagom::main ALIAS LibMain)
target_include_directories(LibMain PUBLIC ${LADYBIRD_SOURCE_DIR} ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibMain PUBLIC AK)
