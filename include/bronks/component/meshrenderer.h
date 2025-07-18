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
    MeshRenderer(const Mesh *mesh, Texture &t1, Texture &t2);

    void draw(const Program &program) const;

private:
    const Mesh *mesh;
    Texture *texture1, *texture2;
};

} // namespace BronksGL
