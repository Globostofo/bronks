#include "bronks/core/window.h"

#include "bronks/resource/shader.h"
#include <stdexcept>

BronksGL::Window::Window(const WindowConfig &config)
{
    // Initialise GLFW
    if (!glfwInit())
        throw std::runtime_error("Failed to initialize GLFW");

    glfwWindowHint(GLFW_SAMPLES, 4);               // 4x antialiasing
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4); // We want OpenGL 4.6
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // We don't want the old OpenGL
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);           // To make MacOS happy; should not be needed

    // Open a window and create its OpenGL context
    glfw_window = glfwCreateWindow(config.size.x, config.size.y, config.title.c_str(), NULL, NULL);
    if (glfw_window == NULL)
    {
        glfwTerminate();
        throw std::runtime_error("Failed to open GLFW window");
    }
    glfwMakeContextCurrent(glfw_window);

    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        throw std::runtime_error("Failed to initialize GLAD");

    // Ensure we can capture the escape key being pressed below
    glfwSetInputMode(glfw_window, GLFW_STICKY_KEYS, GL_TRUE);
}

BronksGL::Window::~Window()
{
    glfwDestroyWindow(glfw_window);
    glfwTerminate();
}

GLFWwindow *BronksGL::Window::getNativeWindow() const
{
    return glfw_window;
}

bool BronksGL::Window::shouldClose() const
{
    return glfwWindowShouldClose(glfw_window);
}

void BronksGL::Window::render() const
{
    glfwSwapBuffers(glfw_window);
    glfwPollEvents();
}

glm::ivec2 BronksGL::Window::getSize() const
{
    int w, h;
    glfwGetWindowSize(glfw_window, &w, &h);
    return { w, h };
}
