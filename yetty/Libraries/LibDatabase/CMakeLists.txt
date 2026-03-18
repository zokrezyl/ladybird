# LibDatabase for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibDatabase/*.cpp")
add_library(LibDatabase STATIC ${SOURCES})
add_library(Lagom::database ALIAS LibDatabase)
target_include_directories(LibDatabase PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)

# Static library - define LIBDATABASE_STATIC_DEFINE for proper export macros
target_compile_definitions(LibDatabase PUBLIC LIBDATABASE_STATIC_DEFINE)

find_package(SQLite3 REQUIRED)
target_link_libraries(LibDatabase PUBLIC AK)
target_link_libraries(LibDatabase PRIVATE LibCore SQLite::SQLite3)
