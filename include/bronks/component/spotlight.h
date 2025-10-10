/**
 * @file spotlight.h
 * @brief Defines the SpotLight component.
 */

#pragma once

#include "bronks/component/light.h"
#include "bronks/core/program.h"
#include <glm/vec3.hpp>

namespace BronksGL
{

/**
 * @class SpotLight
 * @brief Represents a spot light source in the scene.
 */
class SpotLight : public Light
{
public:
    /**
     * @brief Gets the inner cutoff angle of the spotlight.
     * @return Inner cutoff angle in radians.
     */
    float getCutOff() const;

    /**
     * @brief Sets the inner cutoff angle of the spotlight.
     * @param cutOff Inner cutoff angle in radians.
     */
    void setCutOff(float cutOff);

    /**
     * @brief Gets the outer cutoff angle of the spotlight.
     * @return Outer cutoff angle in radians.
     */
    float getOuterCutOff() const;

    /**
     * @brief Sets the outer cutoff angle of the spotlight.
     * @param outerCutOff Outer cutoff angle in radians.
     */
    void setOuterCutOff(float outerCutOff);
    
    /**
     * @brief Gets the constant attenuation factor.
     * @return Constant attenuation factor.
     */
    float getConstant() const;

    /**
     * @brief Sets the constant attenuation factor.
     * @param constant Constant attenuation factor.
     */
    void setConstant(float constant);

    /**
     * @brief Gets the linear attenuation factor.
     * @return Linear attenuation factor.
     */
    float getLinear() const;

    /**
     * @brief Sets the linear attenuation factor.
     * @param linear Linear attenuation factor.
     */
    void setLinear(float linear);

    /**
     * @brief Gets the quadratic attenuation factor.
     * @return Quadratic attenuation factor.
     */
    float getQuadratic() const;

    /**
     * @brief Sets the quadratic attenuation factor.
     * @param quadratic Quadratic attenuation factor.
     */
    void setQuadratic(float quadratic);

    /**
     * @brief Applies the light properties to the shader program.
     * @param program The shader program.
     * @param index The index of the light in the shader program.
     */
    void apply(Program &program, int index) const override;

private:
    float cutOff = 0.9978;
    float outerCutOff = 0.966;
    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;
};

} // namespace BronksGL
