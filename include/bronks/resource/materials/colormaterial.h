#pragma once

#include "bronks/resource/materials/imaterialdata.h"
#include <glm/vec3.hpp>

namespace BronksGL
{
    
class ColorMaterial : public IMaterialData
{
public:
    void setAmbiant(glm::vec3 ambiant_color);
    void setDiffuse(glm::vec3 diffuse_color);
    void setSpecular(glm::vec3 specular_color);
    void setShininess(float shininess);

    void apply(Program *program) override;

private:
    glm::vec3 ambiant_color = { 1.0f, 1.0, 1.0f };
    glm::vec3 diffuse_color = { 1.0f, 1.0, 1.0f };
    glm::vec3 specular_color = { 1.0f, 1.0, 1.0f };
    float shininess = 32.0f;
};

} // namespace BronksGL
