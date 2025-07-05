#include "bronks/window.h"

#include "bronks/shader.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>

BronksGL::Window::Window(const std::string &name, const glm::ivec2 &size, const glm::dvec4 &background_color)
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

    // Background color
    glClearColor(background_color.x, background_color.y, background_color.z, background_color.w);

    glEnable(GL_DEPTH_TEST);

    program = new Program(Shader("res/shaders/VertexShader.vert", GL_VERTEX_SHADER), Shader("res/shaders/FragmentShader.frag", GL_FRAGMENT_SHADER));
    program->use();

    glUniform1i(glGetUniformLocation(program->get_id(), "tex1"), 0);
    glUniform1i(glGetUniformLocation(program->get_id(), "tex2"), 1);

    glUniformMatrix4fv(glGetUniformLocation(program->get_id(), "projection"), 1, GL_FALSE,
                       glm::value_ptr(glm::perspective(glm::radians(45.0f), (float)size.x / size.y, 0.1f, 100.0f)));
}

BronksGL::Window::~Window()
{
    glfwTerminate();
}

bool BronksGL::Window::should_close() const
{
    return glfwWindowShouldClose(glfw_window);
}

void BronksGL::Window::render() const
{
    // Swap buffers
    glfwSwapBuffers(glfw_window);
    glfwPollEvents();

    // Clear the screen
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Use our shaders
    program->use();

    glUniformMatrix4fv(glGetUniformLocation(program->get_id(), "model"), 1, GL_FALSE,
                       glm::value_ptr(glm::rotate(glm::mat4(1.0f), (float)glfwGetTime(), glm::vec3(1.0f, 0.0f, 0.0f))));
    glUniformMatrix4fv(glGetUniformLocation(program->get_id(), "view"), 1, GL_FALSE,
                       glm::value_ptr(glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -3.0f))));
}

void BronksGL::Window::framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    glViewport(0, 0, width, height);
}
