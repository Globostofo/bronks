#pragma once

#include "bronks/core/component.h"
#include "bronks/core/program.h"
#include "bronks/resource/mesh.h"
#include "bronks/resource/texture.h"

namespace BronksGL
{
    
class MeshRenderer : public Component
{
public:
    MeshRenderer(const Mesh *mesh, glm::vec3 color=glm::vec3(1.0f,1.0f,1.0f), Texture *t1=nullptr, Texture *t2=nullptr);

    glm::vec3 getColor();

    void draw(const Program &program) const;

private:
    const Mesh *mesh;
    glm::vec3 color;
    Texture *texture1, *texture2;
};

} // namespace BronksGL
