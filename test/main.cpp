#include "bronks/rectangle.h"
#include "bronks/texture.h"
#include "bronks/triangle.h"
#include "bronks/window.h"

int main()
{
    BronksGL::Window window("My window");
    BronksGL::Triangle triangle;
    BronksGL::Rectangle rectangle(BronksGL::Texture("res/textures/awesomeface.png", GL_RGBA), BronksGL::Texture("res/textures/container.jpg", GL_RGB));

    while (!window.should_close())
    {
        triangle.draw();
        rectangle.draw();
        window.render();
    }

    return 0;
}
