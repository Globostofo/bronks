#ifndef WINDOW_H
#define WINDOW_H

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <string>
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

namespace BronksGL
{

class Window
{
public:
    Window(const std::string &name, const glm::ivec2 &size = glm::ivec2(800, 600), const glm::dvec4 &backgroundColor = glm::dvec4(0, 0, 0, 0));
    ~Window();

    void render();

    static void framebuffer_size_callback(GLFWwindow *window, int width, int height);

    GLFWwindow *glfwWindow;
    GLuint shader;
};

}

#endif
