# LibCrypto for Yetty
file(GLOB_RECURSE SOURCES "${LADYBIRD_SOURCE_DIR}/Libraries/LibCrypto/*.cpp")
add_library(LibCrypto STATIC ${SOURCES})
add_library(Lagom::crypto ALIAS LibCrypto)
target_include_directories(LibCrypto PUBLIC ${LADYBIRD_SOURCE_DIR} ${LADYBIRD_SOURCE_DIR}/Libraries ${CMAKE_BINARY_DIR} ${CMAKE_BINARY_DIR}/Libraries)
find_package(OpenSSL REQUIRED)
# libtommath - link directly as vcpkg config has path issues
find_library(TOMMATH_LIBRARY NAMES tommath PATHS ${VCPKG_INSTALLED}/lib REQUIRED)
target_link_libraries(LibCrypto PUBLIC AK OpenSSL::SSL OpenSSL::Crypto ${TOMMATH_LIBRARY})
