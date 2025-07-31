#include "bronks/resource/material.h"

BronksGL::Material::Material(Program *program)
{
    this->program = program;
}

BronksGL::Program *BronksGL::Material::getProgram() const
{
    return program;
}

void BronksGL::Material::setAmbiant(glm::vec3 ambiant_color)
{
    this->ambiant_color = ambiant_color;
}

void BronksGL::Material::setDiffuse(glm::vec3 diffuse_color)
{
    this->diffuse_color = diffuse_color;
}

void BronksGL::Material::setSpecular(glm::vec3 specular_color)
{
    this->specular_color = specular_color;
}

void BronksGL::Material::setShininess(float shininess)
{
    this->shininess = shininess;
}

void BronksGL::Material::setTexture(Texture *texture)
{
    this->texture = texture;
}

void BronksGL::Material::apply()
{
    program->use();
    program->setUniform("material.ambiant", ambiant_color);
    program->setUniform("material.diffuse", diffuse_color);
    program->setUniform("material.specular", specular_color);
    program->setUniform("material.shininess", shininess);
    if (texture) texture->bind();
}
