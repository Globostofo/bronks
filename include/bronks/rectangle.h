#pragma once

#include "bronks/program.h"
#include "bronks/texture.h"
#include <glm/glm.hpp>

namespace BronksGL
{

class Rectangle
{
public:
    Rectangle(const glm::vec3 &position, const glm::vec3 &rotation, const glm::vec3 &scale, const Texture &texture1, const Texture &texture2);

    void draw(const Program &program) const;

private:
    unsigned vao, ebo, vbo;
    glm::vec3 position, rotation, scale;
    const Texture *texture1, *texture2;
};

} // namespace BronksGL
