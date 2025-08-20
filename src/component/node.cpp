#include "bronks/component/node.h"

glm::vec3 BronksGL::Node::getPosition() const
{
    return position;
}

void BronksGL::Node::setPosition(const glm::vec3 &position)
{
    this->position = position;
}

glm::vec3 BronksGL::Node::getRotation() const
{
    return rotation;
}

void BronksGL::Node::setRotation(const glm::vec3 &rotation)
{
    this->rotation = rotation;
}

glm::vec3 BronksGL::Node::getScale() const
{
    return scale;
}

void BronksGL::Node::setScale(const glm::vec3 &scale)
{
    this->scale = scale;
}

glm::vec3 BronksGL::Node::computeDirection()
{
    return glm::normalize(glm::vec3(glm::cos(rotation.y) * glm::cos(rotation.x),
                                    glm::sin(rotation.x),
                                    glm::sin(rotation.y) * glm::cos(rotation.x)));
}
