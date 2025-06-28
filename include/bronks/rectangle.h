#pragma once

namespace BronksGL
{

class Rectangle
{
public:
    Rectangle();
    ~Rectangle();

    void draw();

private:
    static const unsigned INDEXES[6];

    float vertices[12];
    unsigned vao, ebo, vbo;
};

} // namespace BronksGL
