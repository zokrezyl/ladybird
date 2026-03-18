# Yetty CMake helper macros

# Helper to create a library from upstream sources
# Usage: yetty_lib(LibFoo foo SOURCES file1.cpp file2.cpp)
function(yetty_lib name short_name)
    cmake_parse_arguments(PARSE_ARGV 2 LIB "" "" "SOURCES;DEPENDS")

    # Prepend source directory to all sources
    set(full_sources "")
    foreach(src ${LIB_SOURCES})
        if(IS_ABSOLUTE ${src})
            list(APPEND full_sources ${src})
        else()
            list(APPEND full_sources "${LADYBIRD_SOURCE_DIR}/Libraries/${name}/${src}")
        endif()
    endforeach()

    add_library(${name} STATIC ${full_sources})
    add_library(Lagom::${short_name} ALIAS ${name})

    target_include_directories(${name} PUBLIC
        ${LADYBIRD_SOURCE_DIR}
        ${LADYBIRD_SOURCE_DIR}/Libraries
        ${CMAKE_BINARY_DIR}
        ${CMAKE_BINARY_DIR}/Libraries
    )

    if(LIB_DEPENDS)
        target_link_libraries(${name} PUBLIC ${LIB_DEPENDS})
    endif()
endfunction()

# Helper to glob sources from upstream
# Usage: yetty_glob_sources(VAR LibFoo "*.cpp" EXCLUDE "Skia*.cpp")
function(yetty_glob_sources var lib_name pattern)
    cmake_parse_arguments(PARSE_ARGV 3 GLOB "" "" "EXCLUDE")

    file(GLOB sources "${LADYBIRD_SOURCE_DIR}/Libraries/${lib_name}/${pattern}")

    if(GLOB_EXCLUDE)
        foreach(excl ${GLOB_EXCLUDE})
            file(GLOB excl_files "${LADYBIRD_SOURCE_DIR}/Libraries/${lib_name}/${excl}")
            list(REMOVE_ITEM sources ${excl_files})
        endforeach()
    endif()

    set(${var} ${sources} PARENT_SCOPE)
endfunction()

# Compile IPC definitions
function(compile_ipc source output)
    get_filename_component(output_dir ${CMAKE_BINARY_DIR}/${output} DIRECTORY)
    file(MAKE_DIRECTORY ${output_dir})

    add_custom_command(
        OUTPUT ${CMAKE_BINARY_DIR}/${output}
        COMMAND ${CMAKE_COMMAND} -E echo "IPC: ${source} -> ${output}"
        # TODO: Run actual IPC compiler
        DEPENDS ${LADYBIRD_SOURCE_DIR}/${source}
    )
endfunction()
