#include "bronks/component/node.h"

#include <algorithm>

glm::vec3 BronksGL::Node::getPosition() const
{
    return position;
}

glm::vec3 BronksGL::Node::getWorldPosition() const
{
    if (parent == nullptr)
        return position;
    return parent->getWorldPosition() + position;
}

void BronksGL::Node::setPosition(const glm::vec3 &position)
{
    this->position = position;
}

glm::vec3 BronksGL::Node::getRotation() const
{
    return rotation;
}

glm::vec3 BronksGL::Node::getWorldRotation() const
{
    if (parent == nullptr)
        return rotation;
    return parent->getWorldRotation() + rotation;
}

void BronksGL::Node::setRotation(const glm::vec3 &rotation)
{
    this->rotation = rotation;
}

glm::vec3 BronksGL::Node::getScale() const
{
    return scale;
}

glm::vec3 BronksGL::Node::getWorldScale() const
{
    if (parent == nullptr)
        return scale;
    return parent->getWorldScale() * scale;
}

void BronksGL::Node::setScale(const glm::vec3 &scale)
{
    this->scale = scale;
}

BronksGL::Node *BronksGL::Node::getParent() const
{
    return parent;
}

std::vector<BronksGL::Node *> BronksGL::Node::getChildren() const
{
    return children;
}

void BronksGL::Node::addChild(Node *child)
{
    if (child->parent)
        child->parent->removeChild(child);
    children.push_back(child);
    child->parent = this;
}

void BronksGL::Node::removeChild(Node *child)
{
    child->parent = nullptr;
    children.erase(std::find(children.begin(), children.end(), child));
}

glm::vec3 BronksGL::Node::computeDirection()
{
    return glm::normalize(glm::vec3(glm::cos(rotation.y) * glm::cos(rotation.x),
                                    glm::sin(rotation.x),
                                    glm::sin(rotation.y) * glm::cos(rotation.x)));
}
