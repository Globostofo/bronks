#pragma once

#include <glad/glad.h>

#include "bronks/core/program.h"
#include <GLFW/glfw3.h>
#include <glm/vec2.hpp>
#include <string>

namespace BronksGL
{

typedef struct
{
    std::string title = "Bronks app";
    glm::ivec2 size = { 800, 600 };
} WindowConfig;

class Window
{
public:
    Window(const WindowConfig &config);
    ~Window();

    GLFWwindow *getNativeWindow() const;
    bool shouldClose() const;
    void render() const;
    glm::ivec2 getSize() const;

private:
    GLFWwindow *glfw_window;
};

} // namespace BronksGL
