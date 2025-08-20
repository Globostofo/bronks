#pragma once

#include "bronks/component/light.h"
#include "bronks/core/program.h"
#include <glm/vec3.hpp>

namespace BronksGL
{

class DirectionalLight : public Light
{
public:
    void apply(Program &program, int index) const override;
};

} // namespace BronksGL
