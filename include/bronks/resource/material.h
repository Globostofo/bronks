#pragma once

#include "bronks/core/program.h"
#include "bronks/resource/texture.h"

namespace BronksGL
{
    
class Material
{
public:
    Material(Program *program);

    Program *getProgram() const;

    void setAmbiant(glm::vec3 ambiant_color);
    void setDiffuse(glm::vec3 diffuse_color);
    void setSpecular(glm::vec3 specular_color);
    void setShininess(float shininess);
    void setTexture(Texture *texture);
    void setSpecularTexture(Texture *texture);
    void setEmissionMap(Texture *texture);

    void apply();

private:
    Program *program;

    glm::vec3 ambiant_color = { 1.0f, 1.0, 1.0f };
    glm::vec3 diffuse_color = { 1.0f, 1.0, 1.0f };
    glm::vec3 specular_color = { 1.0f, 1.0, 1.0f };
    float shininess = 32.0f;
    Texture *texture = nullptr;
    Texture *specular_texture = nullptr;
    Texture *emission_map = nullptr;
};

} // namespace BronksGL
