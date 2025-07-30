#include "bronks/component/light.h"

BronksGL::Light::Light(glm::vec3 color)
{
    this->color = color;
}

glm::vec3 BronksGL::Light::getColor() const
{
    return color;
}

void BronksGL::Light::setColor(const glm::vec3 &color)
{
    this->color = color;
}
