#include "window.h"

#include <iostream>

#include "utils.h"

BronksGL::Window::Window(const std::string &name, const glm::ivec2 &size, const glm::dvec4 &backgroundColor)
{
    // Initialise GLFW
    if (!glfwInit())
    {
        fprintf(stderr, "Failed to initialize GLFW\n");
        return;
    }

    glfwWindowHint(GLFW_SAMPLES, 4);               // 4x antialiasing
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); // We want OpenGL 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);           // To make MacOS happy; should not be needed
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); // We don't want the old OpenGL

    // Open a window and create its OpenGL context
    glfwWindow = glfwCreateWindow(size.x, size.y, name.c_str(), NULL, NULL);
    if (glfwWindow == NULL)
    {
        fprintf(stderr, "Failed to open GLFW window.\n");
        glfwTerminate();
        return;
    }
    glfwMakeContextCurrent(glfwWindow); // Initialize GLEW
    glewExperimental = true;            // Needed in core profile
    if (glewInit() != GLEW_OK)
    {
        fprintf(stderr, "Failed to initialize GLEW\n");
        return;
    }

    // Ensure we can capture the escape key being pressed below
    glfwSetInputMode(glfwWindow, GLFW_STICKY_KEYS, GL_TRUE);

    // Background color
    glClearColor(backgroundColor.x, backgroundColor.y, backgroundColor.z, backgroundColor.w);

    shader = Utils::LoadShaders("res/VertexShader.vert", "res/FragmentShader.frag");
}

void BronksGL::Window::render()
{
    // Swap buffers
    glfwSwapBuffers(glfwWindow);
    glfwPollEvents();

    // Clear the screen
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    
    // Use our shader
    glUseProgram(shader);
}
