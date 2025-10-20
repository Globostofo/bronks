#include "bronks/resource/materials/texture2dmaterial.h"

void BronksGL::Texture2dMaterial::setTexture(Texture *texture)
{
    this->texture = texture;
}

void BronksGL::Texture2dMaterial::setSpecularTexture(Texture *specular_texture)
{
    this->specular_texture = specular_texture;
}

void BronksGL::Texture2dMaterial::setEmissionMap(Texture *emission_map)
{
    this->emission_map = emission_map;
}

void BronksGL::Texture2dMaterial::setShininess(float shininess)
{
    this->shininess = shininess;
}

void BronksGL::Texture2dMaterial::apply(Program *program)
{
    if (texture)
    {
        program->setUniform("material.diffuse", 0);
        texture->bind(0);
    }
    if (specular_texture)
    {
        program->setUniform("material.specular", 1);
        specular_texture->bind(1);
    }
    if (emission_map)
    {
        program->setUniform("material.emission", 2);
        emission_map->bind(2);
    }
    program->setUniform("material.shininess", shininess);
}
