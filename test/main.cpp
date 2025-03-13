#include "window.h"
#include "triangle.h"

int main()
{
    BronksGL::Window window("My window");
    BronksGL::Triangle triangle = {};

    do
    {
        triangle.draw();
        window.render();
    }
    while (glfwGetKey(window.glfwWindow, GLFW_KEY_ESCAPE ) != GLFW_PRESS &&
           glfwWindowShouldClose(window.glfwWindow) == 0);

    return 0;
}
