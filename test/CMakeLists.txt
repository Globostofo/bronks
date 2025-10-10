add_custom_target(copy_resources ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${PROJECT_SOURCE_DIR}/res
    ${CMAKE_CURRENT_BINARY_DIR}/res
    COMMENT "Copying res/ into building directory"
)

macro (COMPILE_TEST target)
    add_executable(${target} ${target}.cpp)
    target_include_directories(${target} PRIVATE ../include/)
    target_link_libraries(${target} bronksgl ${ALL_LIBS} -lm)
    add_dependencies(${target} copy_resources)
endmacro()

COMPILE_TEST(getting_started)
COMPILE_TEST(lighting)
COMPILE_TEST(model_loading)
COMPILE_TEST(advanced_opengl)

COMPILE_TEST(step9)
COMPILE_TEST(step10)
COMPILE_TEST(step11)
COMPILE_TEST(step12)
