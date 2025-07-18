#pragma once

#include <glad/glad.h>

#include "bronks/core/program.h"
#include <GLFW/glfw3.h>
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>
#include <string>

namespace BronksGL
{

class Window
{
public:
    Window(const std::string &name, const glm::ivec2 &size = glm::ivec2(800, 600));
    ~Window();

    GLFWwindow *get_native_window() const;
    bool should_close() const;
    void render() const;

private:
    static void framebuffer_size_callback(GLFWwindow *window, int width, int height);

    GLFWwindow *glfw_window;
};

} // namespace BronksGL
