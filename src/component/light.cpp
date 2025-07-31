#include "bronks/component/light.h"

#include "bronks/core/object.h"
#include "bronks/component/node.h"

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

void BronksGL::Light::apply(Program &program)
{
    program.setUniform("light.position", getObject().getNode().getPosition());
    program.setUniform("light.ambiant", 0.1f * getColor());
    program.setUniform("light.diffuse", 0.5f * getColor());
    program.setUniform("light.specular", getColor());
}
