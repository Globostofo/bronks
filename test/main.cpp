#include "bronks/rectangle.h"
#include "bronks/texture.h"
#include "bronks/triangle.h"
#include "bronks/cube.h"
#include "bronks/window.h"

int main()
{
    BronksGL::Window window("My window");
    BronksGL::Triangle triangle;
    BronksGL::Rectangle rectangle(BronksGL::Texture("res/textures/awesomeface.png", GL_RGBA), BronksGL::Texture("res/textures/container.jpg", GL_RGB));
    BronksGL::Cube cube(BronksGL::Texture("res/textures/awesomeface.png", GL_RGBA), BronksGL::Texture("res/textures/wall.jpg", GL_RGB));

    while (!window.should_close())
    {
        // triangle.draw();
        // rectangle.draw();
        cube.draw();
        window.render();
    }

    return 0;
}
