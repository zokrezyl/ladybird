# LibGC for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibGC/*.cpp")
add_library(LibGC STATIC ${SOURCES})
add_library(Lagom::gc ALIAS LibGC)
target_include_directories(LibGC PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR})
target_link_libraries(LibGC PUBLIC AK)
