#include "bronks/component/meshrenderer.h"

#include "bronks/core/object.h"
#include "bronks/component/node.h"
#include <glm/gtc/matrix_transform.hpp>

BronksGL::MeshRenderer::MeshRenderer(const Mesh *mesh, Texture &t1, Texture &t2)
{
    this->mesh = mesh;
    this->texture1 = &t1;
    this->texture2 = &t2;
}

void BronksGL::MeshRenderer::draw(const Program &program) const
{
    Node n = getObject().getNode();
    program.set_uniform("model", glm::scale(glm::rotate(glm::translate(glm::mat4(1.0f), n.getPosition()), 2.0f, n.getRotation()), n.getScale()));
    texture1->bind();
    texture2->bind();
    mesh->draw();
}
