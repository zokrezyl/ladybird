# LibURL for Yetty
file(GLOB SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibURL/*.cpp")

# Add generated PublicSuffixData from upstream build
set(LAGOM_LIBURL_DIR "${LADYBIRD_SOURCE_DIR}/Build/release/Lagom/Libraries/LibURL")
if(EXISTS "${LAGOM_LIBURL_DIR}/PublicSuffixData.cpp")
    list(APPEND SOURCES "${LAGOM_LIBURL_DIR}/PublicSuffixData.cpp")
endif()

add_library(LibURL STATIC ${SOURCES})
add_library(Lagom::url ALIAS LibURL)
target_include_directories(LibURL PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
target_link_libraries(LibURL PUBLIC AK LibUnicode LibTextCodec)
