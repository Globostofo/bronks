#pragma once

namespace BronksGL
{

class Triangle
{
public:
    Triangle();
    ~Triangle();

    void draw();

private:
    float vertices[9];
    unsigned vao, vbo;
};

}
