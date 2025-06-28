cmake_minimum_required(VERSION "3.28")

message(STATUS "CMake version: ${CMAKE_VERSION}")

project(bronksgl
        VERSION 0.0.0
        LANGUAGES CXX C)

file(COPY res DESTINATION "${CMAKE_BINARY_DIR}")

find_package(OpenGL REQUIRED)

add_subdirectory(external/glad)
add_subdirectory(external/glm)

set(SOURCES
    src/window.cpp
    src/shader.cpp
    src/program.cpp
    src/triangle.cpp
    src/rectangle.cpp
)

set(ALL_LIBS
    ${OPENGL_LIBRARY}
    glfw
    glad
    glm
)

add_library(bronksgl STATIC ${SOURCES})
target_include_directories(bronksgl PUBLIC include/)
target_link_libraries(bronksgl ${ALL_LIBS} -lm)

add_executable(main ${SOURCES} test/main.cpp)
target_include_directories(main PRIVATE include/)
target_link_libraries(main ${ALL_LIBS} -lm)
