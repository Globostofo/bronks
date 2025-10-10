/**
 * @file light.h
 * @brief Defines the base Light component.
 */

#pragma once

#include "bronks/core/component.h"
#include "bronks/core/program.h"
#include <glm/vec3.hpp>

namespace BronksGL
{

/**
 * @class Light
 * @brief Abstract base class for all light types in the scene.
 */
class Light : public Component
{
public:
    /**
     * @brief Gets the color of the light.
     * @return The color vector.
     */
    glm::vec3 getColor() const;

    /**
     * @brief Sets the color of the light.
     * @param color The color vector.
     */
    void setColor(const glm::vec3 &color);

    /**
     * @brief Applies the light properties to the given shader program.
     * @param program The shader program to which the light properties will be applied.
     * @param index The index of the light in the shader program.
     */
    virtual void apply(Program &program, int index) const = 0;

private:
    glm::vec3 color = {1.0f, 1.0f, 1.0f};
};

} // namespace BronksGL
