#include "bronks/component/pointlight.h"

#include "bronks/component/node.h"
#include "bronks/core/object.h"
#include <string>

float BronksGL::PointLight::getConstant() const
{
    return constant;
}

void BronksGL::PointLight::setConstant(float constant)
{
    this->constant = constant;
}

float BronksGL::PointLight::getLinear() const
{
    return linear;
}

void BronksGL::PointLight::setLinear(float linear)
{
    this->linear = linear;
}

float BronksGL::PointLight::getQuadratic() const
{
    return quadratic;
}

void BronksGL::PointLight::setQuadratic(float quadratic)
{
    this->quadratic = quadratic;
}

void BronksGL::PointLight::apply(Program &program, int index) const
{
    std::string prefix = "pointLights[" + std::to_string(index) + "]";
    program.setUniform(prefix + ".position", getObject().getNode().getPosition());
    program.setUniform(prefix + ".constant", constant);
    program.setUniform(prefix + ".linear", linear);
    program.setUniform(prefix + ".quadratic", quadratic);
    program.setUniform(prefix + ".ambiant", 0.2f * getColor());
    program.setUniform(prefix + ".diffuse", 0.5f * getColor());
    program.setUniform(prefix + ".specular", getColor());
}
