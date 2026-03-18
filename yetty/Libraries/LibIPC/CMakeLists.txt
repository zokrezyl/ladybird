# LibIPC for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibIPC/*.cpp")
list(FILTER SOURCES EXCLUDE REGEX ".*Windows.*")
add_library(LibIPC STATIC ${SOURCES})
add_library(Lagom::ipc ALIAS LibIPC)
target_include_directories(LibIPC PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibIPC PUBLIC AK LibCore LibThreading)
