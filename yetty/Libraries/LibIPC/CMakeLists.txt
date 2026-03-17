# LibIPC for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibIPC/*.cpp")
add_library(LibIPC STATIC ${SOURCES})
add_library(Lagom::ipc ALIAS LibIPC)
target_include_directories(LibIPC PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR})
target_link_libraries(LibIPC PUBLIC AK LibCore)
