# LibFileSystem for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibFileSystem/*.cpp")
add_library(LibFileSystem STATIC ${SOURCES})
add_library(Lagom::filesystem ALIAS LibFileSystem)
target_include_directories(LibFileSystem PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibFileSystem PUBLIC AK LibCore)
