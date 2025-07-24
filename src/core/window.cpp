#include "bronks/core/window.h"

#include "bronks/resource/shader.h"
#include <iostream>

BronksGL::Window::Window(const std::string &name, const glm::ivec2 &size)
{
    // Initialise GLFW
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return;
    }

    glfwWindowHint(GLFW_SAMPLES, 4);               // 4x antialiasing
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4); // We want OpenGL 4.6
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // We don't want the old OpenGL
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);           // To make MacOS happy; should not be needed

    // Open a window and create its OpenGL context
    glfw_window = glfwCreateWindow(size.x, size.y, name.c_str(), NULL, NULL);
    if (glfw_window == NULL)
    {
        std::cerr << "Failed to open GLFW window." << std::endl;
        glfwTerminate();
        return;
    }
    glfwMakeContextCurrent(glfw_window);

    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return;
    }

    glfwSetFramebufferSizeCallback(glfw_window, framebuffer_size_callback);

    // Ensure we can capture the escape key being pressed below
    glfwSetInputMode(glfw_window, GLFW_STICKY_KEYS, GL_TRUE);
}

BronksGL::Window::~Window()
{
    glfwTerminate();
}

GLFWwindow *BronksGL::Window::get_native_window() const
{
    return glfw_window;
}

bool BronksGL::Window::should_close() const
{
    return glfwWindowShouldClose(glfw_window);
}

void BronksGL::Window::render() const
{
    glfwSwapBuffers(glfw_window);
    glfwPollEvents();
}

void BronksGL::Window::framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}
