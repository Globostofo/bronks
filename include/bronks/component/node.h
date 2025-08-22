#pragma once

#include "bronks/core/component.h"
#include <glm/glm.hpp>
#include <vector>

namespace BronksGL
{

class Node : public Component
{
public:
    glm::vec3 getPosition() const;
    glm::vec3 getWorldPosition() const;
    void setPosition(const glm::vec3 &position);

    glm::vec3 getRotation() const;
    glm::vec3 getWorldRotation() const;
    void setRotation(const glm::vec3 &rotation);
    
    glm::vec3 getScale() const;
    glm::vec3 getWorldScale() const;
    void setScale(const glm::vec3 &scale);

    Node *getParent() const;
    
    std::vector<Node *> getChildren() const;
    void addChild(Node *child);
    void removeChild(Node *child);

    glm::vec3 computeDirection();

private:
    glm::vec3 position = { 0.0f, 0.0f, 0.0f };
    glm::vec3 rotation = { 0.0f, 0.0f, 0.0f };
    glm::vec3 scale = { 1.0f, 1.0f, 1.0f };

    Node *parent = nullptr;
    std::vector<Node *> children;
};

} // namespace BronksGL
