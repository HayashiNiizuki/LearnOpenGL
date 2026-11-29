get_property(executors GLOBAL PROPERTY LEARNOPENGL_EXECUTORS)
set(lesson_declarations "")
set(lesson_entries "")
foreach(executor IN LISTS executors)
    get_target_property(title ${executor} LEARNOPENGL_TITLE)
    get_target_property(width ${executor} LEARNOPENGL_WIDTH)
    get_target_property(height ${executor} LEARNOPENGL_HEIGHT)
    get_target_property(stencil_bits ${executor} LEARNOPENGL_STENCIL_BITS)
    string(REPLACE "\\" "\\\\" title "${title}")
    string(REPLACE "\"" "\\\"" title "${title}")
    string(APPEND lesson_declarations
        "namespace learn::lessons::${executor} { void execute(const LessonContext&); }\n")
    string(APPEND lesson_entries
        "    {\"${executor}\", \"${title}\", ${width}, ${height}, ${stencil_bits}, &lessons::${executor}::execute},\n")
endforeach()

configure_file(LessonRegistry.cpp.in "${CMAKE_CURRENT_BINARY_DIR}/LessonRegistry.cpp" @ONLY)
add_executable(learnopengl Main.cpp "${CMAKE_CURRENT_BINARY_DIR}/LessonRegistry.cpp")
target_include_directories(learnopengl PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_options(learnopengl PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/utf-8>)
target_link_libraries(learnopengl PRIVATE Learn::Lesson Learn::Assets ${executors})
set_target_properties(learnopengl PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${LEARNOPENGL_RUNTIME_DIR}"
    VS_DEBUGGER_WORKING_DIRECTORY "$<TARGET_FILE_DIR:learnopengl>"
    VS_DEBUGGER_COMMAND_ARGUMENTS "window"
)
