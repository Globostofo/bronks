cmake_minimum_required(VERSION "3.22")

message(STATUS "CMake version: ${CMAKE_VERSION}")

project(bronksgl
        VERSION 0.0.0
        LANGUAGES CXX C)

add_custom_target(copy_resources ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${PROJECT_SOURCE_DIR}/res
    ${CMAKE_BINARY_DIR}/res
    COMMENT "Copying res/ into building directory"
)

find_package(OpenGL REQUIRED)

add_subdirectory(external/glad)
add_subdirectory(external/glm)
add_subdirectory(external/stb_image)

set(SOURCES
    src/core/scene.cpp
    src/core/window.cpp
    src/core/program.cpp
    src/core/object.cpp
    src/core/component.cpp
    
    src/component/node.cpp
    src/component/camera.cpp
    src/component/meshrenderer.cpp

    src/input/inputmanager.cpp

    src/resource/shader.cpp
    src/resource/mesh.cpp
    src/resource/texture.cpp
)

set(ALL_LIBS
    ${OPENGL_LIBRARY}
    glfw
    glad
    glm
    stb_image
)

add_library(bronksgl STATIC ${SOURCES})
target_include_directories(bronksgl PUBLIC include/)
target_link_libraries(bronksgl ${ALL_LIBS} -lm)

add_executable(main ${SOURCES} test/main.cpp)
target_include_directories(main PRIVATE include/)
target_link_libraries(main ${ALL_LIBS} -lm)
add_dependencies(main copy_resources)
