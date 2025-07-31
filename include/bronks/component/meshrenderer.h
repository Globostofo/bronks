#pragma once

#include "bronks/core/component.h"
#include "bronks/core/program.h"
#include "bronks/resource/material.h"
#include "bronks/resource/mesh.h"
#include "bronks/resource/texture.h"

namespace BronksGL
{
    
class MeshRenderer : public Component
{
public:
    MeshRenderer(const Mesh *mesh, Material *mat);

    Material *getMaterial() const;

    void draw() const;

private:
    const Mesh *mesh;
    Material *mat;
};

} // namespace BronksGL
