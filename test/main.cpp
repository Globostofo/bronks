#include "bronks/rectangle.h"
#include "bronks/triangle.h"
#include "bronks/window.h"

int main()
{
    BronksGL::Window window("My window");
    BronksGL::Triangle triangle = {};
    BronksGL::Rectangle rectangle = {};

    while (!window.should_close())
    {
        triangle.draw();
        rectangle.draw();
        window.render();
    }

    return 0;
}
