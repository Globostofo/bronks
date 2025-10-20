/**
 * @file meshrenderer.h
 * @brief Defines the MeshRenderer component.
 */

#pragma once

#include "bronks/core/component.h"
#include "bronks/core/program.h"
#include "bronks/resource/materials/material.h"
#include "bronks/resource/mesh.h"
#include "bronks/resource/texture.h"

namespace BronksGL
{
    
/**
 * @class MeshRenderer
 * @brief Component responsible for rendering a mesh in the scene.
 */
class MeshRenderer : public Component
{
public:
    /**
     * @brief Constructs a MeshRenderer object.
     * @param mesh Pointer to the mesh object.
     * @param mat Pointer to the material object.
     */
    MeshRenderer(const Mesh *mesh, Material *mat);

    /**
     * @brief Gets the material used by the mesh renderer.
     * @return Pointer to the material object.
     */
    Material *getMaterial() const;

    /**
     * @brief Draws the mesh with the assigned material.
     */
    void draw() const;

private:
    const Mesh *mesh; ///< Pointer to the mesh object.
    Material *mat;    ///< Pointer to the material object.
};

} // namespace BronksGL
