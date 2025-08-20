#include "bronks/component/directionallight.h"

#include "bronks/component/node.h"
#include "bronks/core/object.h"
#include <string>

void BronksGL::DirectionalLight::apply(Program &program, int index) const
{
    std::string prefix = "dirLights[" + std::to_string(index) + "]";
    program.setUniform(prefix + ".direction", getObject().getNode().computeDirection());
    program.setUniform(prefix + ".ambiant", 0.2f * getColor());
    program.setUniform(prefix + ".diffuse", 0.5f * getColor());
    program.setUniform(prefix + ".specular", getColor());
}
