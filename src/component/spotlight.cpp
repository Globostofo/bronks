#include "bronks/component/spotlight.h"

#include "bronks/component/node.h"
#include "bronks/core/object.h"
#include <string>

float BronksGL::SpotLight::getCutOff() const
{
    return cutOff;
}

void BronksGL::SpotLight::setCutOff(float cutOff)
{
    this->cutOff = cutOff;
}

float BronksGL::SpotLight::getOuterCutOff() const
{
    return outerCutOff;
}

void BronksGL::SpotLight::setOuterCutOff(float outerCutOff)
{
    this->outerCutOff = outerCutOff;
}

float BronksGL::SpotLight::getConstant() const
{
    return constant;
}

void BronksGL::SpotLight::setConstant(float constant)
{
    this->constant = constant;
}

float BronksGL::SpotLight::getLinear() const
{
    return linear;
}

void BronksGL::SpotLight::setLinear(float linear)
{
    this->linear = linear;
}

float BronksGL::SpotLight::getQuadratic() const
{
    return quadratic;
}

void BronksGL::SpotLight::setQuadratic(float quadratic)
{
    this->quadratic = quadratic;
}

void BronksGL::SpotLight::apply(Program &program, int index) const
{
    std::string prefix = "spotLights[" + std::to_string(index) + "]";
    program.setUniform(prefix + ".position", getObject().getNode().getPosition());
    program.setUniform(prefix + ".direction", getObject().getNode().computeDirection());
    program.setUniform(prefix + ".cutOff", cutOff);
    program.setUniform(prefix + ".outerCutOff", outerCutOff);
    program.setUniform(prefix + ".constant", constant);
    program.setUniform(prefix + ".linear", linear);
    program.setUniform(prefix + ".quadratic", quadratic);
    program.setUniform(prefix + ".ambiant", 0.2f * getColor());
    program.setUniform(prefix + ".diffuse", 0.5f * getColor());
    program.setUniform(prefix + ".specular", getColor());
}
