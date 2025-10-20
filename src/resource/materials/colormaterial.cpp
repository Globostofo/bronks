#include "bronks/resource/materials/colormaterial.h"

void BronksGL::ColorMaterial::setAmbiant(glm::vec3 ambiant_color)
{
    this->ambiant_color = ambiant_color;
}

void BronksGL::ColorMaterial::setDiffuse(glm::vec3 diffuse_color)
{
    this->diffuse_color = diffuse_color;
}

void BronksGL::ColorMaterial::setSpecular(glm::vec3 specular_color)
{
    this->specular_color = specular_color;
}

void BronksGL::ColorMaterial::setShininess(float shininess)
{
    this->shininess = shininess;
}

void BronksGL::ColorMaterial::apply(Program *program)
{
    program->setUniform("material.ambiant", ambiant_color);
    program->setUniform("material.diffuse", diffuse_color);
    program->setUniform("material.specular", specular_color);
    program->setUniform("material.shininess", shininess);
}
