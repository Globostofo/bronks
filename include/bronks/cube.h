#pragma once

#include "bronks/texture.h"

namespace BronksGL
{

class Cube
{
public:
    Cube(const Texture &texture1, const Texture &texture2);

    void draw() const;

private:
    unsigned vao, ebo, vbo;
    const Texture *texture1, *texture2;
};

} // namespace BronksGL
