# LibTextCodec for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibTextCodec/*.cpp")

# Add generated lookup tables from upstream build
set(LAGOM_LIBTEXTCODEC_DIR "${LADYBIRD_SOURCE_DIR}/Build/release/Lagom/Libraries/LibTextCodec")
if(EXISTS "${LAGOM_LIBTEXTCODEC_DIR}/LookupTables.cpp")
    list(APPEND SOURCES "${LAGOM_LIBTEXTCODEC_DIR}/LookupTables.cpp")
endif()

add_library(LibTextCodec STATIC ${SOURCES})
add_library(Lagom::textcodec ALIAS LibTextCodec)
target_include_directories(LibTextCodec PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibTextCodec PUBLIC AK)
