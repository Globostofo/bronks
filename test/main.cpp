#include "bronks/window.h"
#include "bronks/triangle.h"
#include "bronks/rectangle.h"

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
