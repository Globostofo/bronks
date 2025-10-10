/**
 * @file node.h
 * @brief Defines the Node component for the scene graph.
 */

#pragma once

#include "bronks/core/component.h"
#include <glm/glm.hpp>
#include <vector>

namespace BronksGL
{

/**
 * @class Node
 * @brief Represents a node in the scene graph, supporting transformations and hierarchy.
 */
class Node : public Component
{
public:
    /**
     * @brief Gets the local position of the node.
     * @return The local position.
     */
    glm::vec3 getPosition() const;

    /**
     * @brief Gets the world position of the node.
     * @return The world position.
     */
    glm::vec3 getWorldPosition() const;

    /**
     * @brief Sets the local position of the node.
     * @param position The new local position.
     */
    void setPosition(const glm::vec3 &position);

    /**
     * @brief Gets the local rotation of the node.
     * @return The local rotation.
     */
    glm::vec3 getRotation() const;

    /**
     * @brief Gets the world rotation of the node.
     * @return The world rotation.
     */
    glm::vec3 getWorldRotation() const;

    /**
     * @brief Sets the local rotation of the node.
     * @param rotation The new local rotation.
     */
    void setRotation(const glm::vec3 &rotation);
    
    /**
     * @brief Gets the local scale of the node.
     * @return The local scale.
     */
    glm::vec3 getScale() const;

    /**
     * @brief Gets the world scale of the node.
     * @return The world scale.
     */
    glm::vec3 getWorldScale() const;

    /**
     * @brief Sets the local scale of the node.
     * @param scale The new local scale.
     */
    void setScale(const glm::vec3 &scale);

    /**
     * @brief Gets the parent of the node.
     * @return Pointer to the parent node.
     */
    Node *getParent() const;
    
    /**
     * @brief Gets the children of the node.
     * @return A vector of pointers to the child nodes.
     */
    std::vector<Node *> getChildren() const;

    /**
     * @brief Adds a child node.
     * @param child Pointer to the child node.
     */
    void addChild(Node *child);

    /**
     * @brief Removes a child node.
     * @param child Pointer to the child node.
     */
    void removeChild(Node *child);

    /**
     * @brief Computes the forward direction of the node.
     * @return The forward direction vector.
     */
    glm::vec3 computeDirection();

private:
    glm::vec3 position = { 0.0f, 0.0f, 0.0f };
    glm::vec3 rotation = { 0.0f, 0.0f, 0.0f };
    glm::vec3 scale = { 1.0f, 1.0f, 1.0f };

    Node *parent = nullptr;
    std::vector<Node *> children;
};

} // namespace BronksGL
