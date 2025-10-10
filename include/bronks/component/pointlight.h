/**
 * @file pointlight.h
 * @brief Defines the PointLight component.
 */

#pragma once

#include "bronks/component/light.h"
#include "bronks/core/program.h"
#include <glm/vec3.hpp>

namespace BronksGL
{

/**
 * @class PointLight
 * @brief Represents a point light source in the scene.
 */
class PointLight : public Light
{
public:
    /**
     * @brief Gets the constant attenuation factor.
     * @return The constant attenuation factor.
     */
    float getConstant() const;

    /**
     * @brief Sets the constant attenuation factor.
     * @param constant The constant attenuation factor.
     */
    void setConstant(float constant);

    /**
     * @brief Gets the linear attenuation factor.
     * @return The linear attenuation factor.
     */
    float getLinear() const;

    /**
     * @brief Sets the linear attenuation factor.
     * @param linear The linear attenuation factor.
     */
    void setLinear(float linear);

    /**
     * @brief Gets the quadratic attenuation factor.
     * @return The quadratic attenuation factor.
     */
    float getQuadratic() const;

    /**
     * @brief Sets the quadratic attenuation factor.
     * @param quadratic The quadratic attenuation factor.
     */
    void setQuadratic(float quadratic);

    /**
     * @brief Applies the point light settings to the shader program.
     * @param program The shader program.
     * @param index The index of the light in the shader.
     */
    void apply(Program &program, int index) const override;

private:
    float constant = 1.0f; ///< Constant attenuation factor
    float linear = 0.09f;  ///< Linear attenuation factor
    float quadratic = 0.032f; ///< Quadratic attenuation factor
};

} // namespace BronksGL
