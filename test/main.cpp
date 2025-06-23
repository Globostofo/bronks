#include "bronks/window.h"
#include "bronks/triangle.h"

int main()
{
    BronksGL::Window window("My window");
    BronksGL::Triangle triangle = {};

    while (!window.should_close())
    {
        triangle.draw();
        window.render();
    }

    return 0;
}
