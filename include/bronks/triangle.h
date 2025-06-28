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
    float vertices[18];
    unsigned vao, vbo;
};

} // namespace BronksGL
