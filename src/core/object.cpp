#include "bronks/core/object.h"

#include "bronks/component/node.h"
#include "bronks/core/component.h"
#include "bronks/core/scene.h"
#include <stdexcept>

BronksGL::Object::Object(Scene &scene)
{
    this->scene = &scene;
    node = new Node();
    node->setObject(*this);
}

BronksGL::Node &BronksGL::Object::getNode()
{
    return *node;
}
