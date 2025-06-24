#ifndef TRIANGLE_H
#define TRIANGLE_H

#include <glad/glad.h>

namespace BronksGL
{

class Triangle
{
public:
    Triangle();
    ~Triangle();

    void draw();

    float vertices[9];
    unsigned int vbo;
};

}

#endif
