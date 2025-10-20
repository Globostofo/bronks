#pragma once

#include "bronks/resource/materials/imaterialdata.h"
#include "bronks/resource/texture.h"

namespace BronksGL
{
    
class Texture2dMaterial : public IMaterialData
{
public:
    void setTexture(Texture *texture);
    void setSpecularTexture(Texture *texture);
    void setEmissionMap(Texture *texture);
    void setShininess(float shininess);

    void apply(Program *program) override;

private:
    Texture *texture = nullptr;
    Texture *specular_texture = nullptr;
    Texture *emission_map = nullptr;
    float shininess = 32.0f;
};

} // namespace BronksGL
