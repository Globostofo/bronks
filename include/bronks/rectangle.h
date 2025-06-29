#pragma once

#include "bronks/texture.h"

namespace BronksGL
{

class Rectangle
{
public:
    Rectangle(const Texture &texture1, const Texture &texture2);

    void draw() const;

private:
    static const unsigned INDEXES[6];

    unsigned vao, ebo, vbo;
    const Texture *texture1, *texture2;
};

} // namespace BronksGL
