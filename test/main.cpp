#include "window.h"

int main()
{
    BronksGL::Window win("My window");

    do
    {
        win.render();
    }
    while (glfwGetKey(win.glfwWindow, GLFW_KEY_ESCAPE ) != GLFW_PRESS &&
           glfwWindowShouldClose(win.glfwWindow) == 0);
    return 0;
}
