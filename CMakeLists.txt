cmake_minimum_required(VERSION "3.28")

message(STATUS "CMake version: ${CMAKE_VERSION}")

project(bronksgl
        VERSION 0.0.0
        LANGUAGES CXX C)

file(COPY res DESTINATION "${CMAKE_BINARY_DIR}")

add_subdirectory(external/glm)

find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)

set(SOURCES
    src/utils.cpp
    src/window.cpp
    src/triangle.cpp
)

set(ALL_LIBS
    ${OPENGL_LIBRARY}
    glfw
    ${GLEW_LIBRARIES}
    glm
)

add_library(bronksgl STATIC ${SOURCES})
target_include_directories(bronksgl PUBLIC include/)
target_link_libraries(bronksgl ${ALL_LIBS} -lm)

add_executable(main ${SOURCES} test/main.cpp)
target_include_directories(main PRIVATE include/)
target_link_libraries(main ${ALL_LIBS} -lm)
