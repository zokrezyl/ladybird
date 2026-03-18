# LibWasm for Yetty
file(GLOB_RECURSE SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibWasm/*.cpp")
add_library(LibWasm STATIC ${SOURCES})
add_library(Lagom::wasm ALIAS LibWasm)
target_include_directories(LibWasm PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibWasm PUBLIC AK LibCore)
