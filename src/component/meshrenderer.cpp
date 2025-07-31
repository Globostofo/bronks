#include "bronks/component/meshrenderer.h"

#include "bronks/core/object.h"
#include "bronks/component/node.h"
#include <glm/gtc/matrix_transform.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/euler_angles.hpp>

BronksGL::MeshRenderer::MeshRenderer(const Mesh *mesh, Material *mat)
{
    this->mesh = mesh;
    this->mat = mat;
}

BronksGL::Material *BronksGL::MeshRenderer::getMaterial() const
{
    return mat;
}

void BronksGL::MeshRenderer::draw() const
{
    Node n = getObject().getNode();
    mat->getProgram()->setUniform("model",
        glm::translate(glm::mat4(1.0f), n.getPosition()) *
        glm::eulerAngleXYZ(n.getRotation().x, n.getRotation().y, n.getRotation().z) *
        glm::scale(glm::mat4(1.0f), n.getScale())
    );
    mat->apply();
    mesh->draw();
}
