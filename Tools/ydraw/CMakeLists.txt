set(SOURCES
    Application.cpp
    main.cpp
)

add_executable(ydraw ${SOURCES})
add_dependencies(ydraw ladybird_build_resource_files ImageDecoder RequestServer WebContent WebWorker)
target_link_libraries(ydraw PRIVATE AK LibCore LibFileSystem LibGfx LibImageDecoderClient LibIPC LibJS LibMain LibRequests LibURL LibWeb LibWebView)

if (APPLE)
    target_compile_definitions(ydraw PRIVATE LADYBIRD_BINARY_PATH="$<TARGET_FILE_DIR:ladybird>")
endif()
