#include "bronks/component/meshrenderer.h"

#include "bronks/core/object.h"
#include "bronks/component/node.h"
#include <glm/gtc/matrix_transform.hpp>

#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/euler_angles.hpp>

BronksGL::MeshRenderer::MeshRenderer(const Mesh *mesh, glm::vec3 color, Texture *t1, Texture *t2)
{
    this->mesh = mesh;
    this->color = color;
    this->texture1 = t1;
    this->texture2 = t2;
}

glm::vec3 BronksGL::MeshRenderer::getColor()
{
    return color;
}

void BronksGL::MeshRenderer::draw(const Program &program) const
{
    Node n = getObject().getNode();
    program.setUniform("model",
        glm::translate(glm::mat4(1.0f), n.getPosition()) *
        glm::eulerAngleXYZ(n.getRotation().x, n.getRotation().y, n.getRotation().z) *
        glm::scale(glm::mat4(1.0f), n.getScale())
    );
    program.setUniform("material.ambiant", color);
    program.setUniform("material.diffuse", color);
    program.setUniform("material.specular", { 0.5f, 0.5f, 0.5f });
    program.setUniform("material.shininess", 64.0f);
    if (texture1) texture1->bind();
    if (texture2) texture2->bind();
    mesh->draw();
}
