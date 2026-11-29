function(learn_add_lesson target)
    cmake_parse_arguments(LESSON "" "TITLE;WIDTH;HEIGHT;STENCIL_BITS" "SOURCES;MODULES;ASSETS" ${ARGN})
    if(LESSON_UNPARSED_ARGUMENTS OR LESSON_KEYWORDS_MISSING_VALUES OR NOT LESSON_SOURCES)
        message(FATAL_ERROR "${target}: invalid lesson declaration or missing SOURCES")
    endif()
    if(NOT target MATCHES "^[a-z][a-z0-9_]*$")
        message(FATAL_ERROR "${target}: use a lowercase lesson ID for the C++ namespace")
    endif()
    if(NOT DEFINED LESSON_TITLE)
        set(LESSON_TITLE "${target}")
    endif()
    if(NOT DEFINED LESSON_WIDTH)
        set(LESSON_WIDTH 800)
    endif()
    if(NOT DEFINED LESSON_HEIGHT)
        set(LESSON_HEIGHT 600)
    endif()
    if(NOT DEFINED LESSON_STENCIL_BITS)
        set(LESSON_STENCIL_BITS 0)
    endif()
    if(NOT LESSON_WIDTH MATCHES "^[1-9][0-9]*$" OR
       NOT LESSON_HEIGHT MATCHES "^[1-9][0-9]*$" OR
       NOT LESSON_STENCIL_BITS MATCHES "^(0|[1-9][0-9]*)$")
        message(FATAL_ERROR "${target}: invalid window dimensions or stencil bit count")
    endif()

    add_library(${target} STATIC ${LESSON_SOURCES})
    target_link_libraries(${target} PRIVATE Learn::Lesson)
    foreach(module IN LISTS LESSON_MODULES)
        if(NOT TARGET Learn::${module})
            message(FATAL_ERROR "${target}: unknown framework module '${module}'")
        endif()
        target_link_libraries(${target} PRIVATE Learn::${module})
    endforeach()
    target_compile_options(${target} PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)

    get_filename_component(chapter_path "${CMAKE_CURRENT_SOURCE_DIR}" DIRECTORY)
    get_filename_component(chapter "${chapter_path}" NAME)
    set_target_properties(${target} PROPERTIES
        FOLDER "Lessons/${chapter}"
        LEARNOPENGL_TITLE "${LESSON_TITLE}"
        LEARNOPENGL_WIDTH "${LESSON_WIDTH}"
        LEARNOPENGL_HEIGHT "${LESSON_HEIGHT}"
        LEARNOPENGL_STENCIL_BITS "${LESSON_STENCIL_BITS}"
    )
    set_property(GLOBAL APPEND PROPERTY LEARNOPENGL_EXECUTORS ${target})

    if(LESSON_ASSETS)
        learn_stage_assets(${target} local "${CMAKE_CURRENT_SOURCE_DIR}" ${LESSON_ASSETS})
    endif()
endfunction()

# Asset paths keep their layout relative to asset_root and are copied only
# for the requested lesson and configuration.
function(learn_stage_assets target group asset_root)
    set(output_dir "${LEARNOPENGL_RUNTIME_DIR}/assets/${target}")
    set(files)
    foreach(asset IN LISTS ARGN)
        set(source "${asset_root}/${asset}")
        if(IS_ABSOLUTE "${asset}" OR asset MATCHES "(^|/)[.][.](/|$)")
            message(FATAL_ERROR "${target}: asset must be relative to '${asset_root}': ${asset}")
        elseif(IS_DIRECTORY "${source}")
            file(GLOB_RECURSE directory_files CONFIGURE_DEPENDS LIST_DIRECTORIES false
                RELATIVE "${asset_root}" "${source}/*")
            list(APPEND files ${directory_files})
        elseif(EXISTS "${source}")
            list(APPEND files "${asset}")
        else()
            message(FATAL_ERROR "${target}: missing asset '${source}'")
        endif()
    endforeach()
    list(REMOVE_DUPLICATES files)

    set(outputs)
    foreach(file IN LISTS files)
        set(destination "${output_dir}/${file}")
        get_filename_component(directory "${destination}" DIRECTORY)
        add_custom_command(
            OUTPUT "${destination}"
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${directory}"
            COMMAND "${CMAKE_COMMAND}" -E copy "${asset_root}/${file}" "${destination}"
            DEPENDS "${asset_root}/${file}"
            COMMENT "Staging ${target}/${file}"
            VERBATIM
        )
        list(APPEND outputs "${destination}")
    endforeach()

    if(outputs)
        set(asset_target "${target}_${group}_assets")
        add_custom_target(${asset_target} DEPENDS ${outputs})
        add_dependencies(${target} ${asset_target})
        set_target_properties(${asset_target} PROPERTIES FOLDER "Assets")
    endif()
endfunction()

