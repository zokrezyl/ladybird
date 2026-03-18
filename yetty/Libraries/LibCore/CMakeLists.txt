# LibCore for Yetty

set(LIBCORE_DIR "${LADYBIRD_SOURCE_DIR}/Libraries/LibCore")

file(GLOB SOURCES "${LIBCORE_DIR}/*.cpp")

# Exclude platform-specific files we don't need
list(FILTER SOURCES EXCLUDE REGEX ".*MachPort.*")
list(FILTER SOURCES EXCLUDE REGEX ".*Darwin.*")
list(FILTER SOURCES EXCLUDE REGEX ".*Windows.*")
list(FILTER SOURCES EXCLUDE REGEX ".*IOSurface.*")

# Add platform-specific
if(UNIX AND NOT APPLE)
    # Linux
elseif(APPLE)
    file(GLOB DARWIN_SOURCES "${LIBCORE_DIR}/*Darwin*.cpp" "${LIBCORE_DIR}/*Darwin*.mm")
    list(APPEND SOURCES ${DARWIN_SOURCES})
endif()

add_library(LibCore STATIC ${SOURCES})
add_library(Lagom::core ALIAS LibCore)

target_include_directories(LibCore PUBLIC
    ${LADYBIRD_SOURCE_DIR}
    ${LADYBIRD_SOURCE_DIR}/Libraries
    ${CMAKE_BINARY_DIR}
)

target_link_libraries(LibCore PUBLIC AK LibURL)
target_link_libraries(LibCore PRIVATE Threads::Threads)

if(APPLE)
    target_link_libraries(LibCore PUBLIC "-framework CoreFoundation" "-framework CoreServices")
endif()
