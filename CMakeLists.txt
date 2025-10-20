cmake_minimum_required(VERSION "3.22")

message(STATUS "CMake version: ${CMAKE_VERSION}")

project(bronksgl
        VERSION 0.0.0
        LANGUAGES CXX C)

find_package(OpenGL REQUIRED)

add_subdirectory(external/glad)
add_subdirectory(external/glm)
add_subdirectory(external/stb_image)
add_subdirectory(external/assimp)

set(SOURCES
    src/core/scene.cpp
    src/core/window.cpp
    src/core/program.cpp
    src/core/object.cpp
    src/core/component.cpp
    src/core/modelloader.cpp
    
    src/component/camera.cpp
    src/component/directionallight.cpp
    src/component/light.cpp
    src/component/meshrenderer.cpp
    src/component/node.cpp
    src/component/pointlight.cpp
    src/component/spotlight.cpp

    src/input/inputmanager.cpp

    src/resource/materials/material.cpp
    src/resource/materials/colormaterial.cpp
    src/resource/materials/texture2dmaterial.cpp
    src/resource/mesh.cpp
    src/resource/shader.cpp
    src/resource/texture.cpp
)

set(ALL_LIBS
    ${OPENGL_LIBRARY}
    glfw
    glad
    glm
    stb_image
    assimp
)

add_library(bronksgl STATIC ${SOURCES})
target_include_directories(bronksgl PUBLIC include/)
target_link_libraries(bronksgl ${ALL_LIBS} -lm)

if (BUILD_TESTING)
    add_subdirectory(test)
endif()
