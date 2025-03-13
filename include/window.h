#ifndef WINDOW_H
#define WINDOW_H

#include <string>
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>
#include <GL/glew.h>
#include <GLFW/glfw3.h>

namespace BronksGL
{

class Window
{
public:
    Window(const std::string &name, const glm::ivec2 &size = glm::ivec2(800, 600), const glm::dvec4 &backgroundColor = glm::dvec4(0, 0, 0, 0));

    void render();

    GLFWwindow *glfwWindow;
    GLuint shader;
};

}

#endif
