#pragma once

namespace BronksGL
{

class Triangle
{
public:
    Triangle();

    void draw() const;

private:
    float vertices[18];
    unsigned vao, vbo;
};

} // namespace BronksGL
