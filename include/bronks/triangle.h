#pragma once

namespace BronksGL
{

class Triangle
{
public:
    Triangle();

    void draw() const;

private:
    unsigned vao, vbo;
};

} // namespace BronksGL
