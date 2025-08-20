#include "bronks/component/light.h"

#include "bronks/core/object.h"
#include "bronks/component/node.h"

glm::vec3 BronksGL::Light::getColor() const
{
    return color;
}

void BronksGL::Light::setColor(const glm::vec3 &color)
{
    this->color = color;
}
