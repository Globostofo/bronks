#pragma once

#include "bronks/component/light.h"
#include "bronks/core/program.h"
#include <glm/vec3.hpp>

namespace BronksGL
{

class PointLight : public Light
{
public:
    float getConstant() const;
    void setConstant(float constant);

    float getLinear() const;
    void setLinear(float linear);

    float getQuadratic() const;
    void setQuadratic(float quadratic);

    void apply(Program &program, int index) const override;

private:
    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;
};

} // namespace BronksGL
