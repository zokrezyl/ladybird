# ImageDecoder for Yetty

set(ID_DIR "${LADYBIRD_SOURCE_DIR}/Services/ImageDecoder")

file(GLOB SOURCES "${ID_DIR}/*.cpp")

add_executable(ImageDecoder ${SOURCES})

target_include_directories(ImageDecoder PRIVATE
    ${LADYBIRD_SOURCE_DIR}
    ${LADYBIRD_SOURCE_DIR}/Libraries
    ${LADYBIRD_SOURCE_DIR}/Services
    ${CMAKE_BINARY_DIR}
    ${CMAKE_BINARY_DIR}/Services
)

target_link_libraries(ImageDecoder PRIVATE
    LibCore
    LibGfx
    LibIPC
    LibMain
)

# Install to libexec
install(TARGETS ImageDecoder RUNTIME DESTINATION libexec)
