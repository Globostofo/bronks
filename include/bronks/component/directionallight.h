/**
 * @file directionallight.h
 * @brief Defines the DirectionalLight component.
 */

#pragma once

#include "bronks/component/light.h"
#include "bronks/core/program.h"
#include <glm/vec3.hpp>

namespace BronksGL
{

/**
 * @class DirectionalLight
 * @brief Represents a directional light source in the scene.
 */
class DirectionalLight : public Light
{
public:
    /**
     * @brief Applies the directional light properties to the shader program.
     * @param program The shader program.
     * @param index The index of the light in the shader program.
     */
    void apply(Program &program, int index) const override;
};

} // namespace BronksGL
