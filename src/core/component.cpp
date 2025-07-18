#include "bronks/core/component.h"

#include "bronks/core/object.h"

BronksGL::Object &BronksGL::Component::getObject() const
{
    return *object;
}

void BronksGL::Component::setObject(Object &object)
{
    this->object = &object;
}

bool BronksGL::Component::isEnabled() const
{
    return enabled;
}

void BronksGL::Component::setEnabled(const bool enabled)
{
    this->enabled = enabled;
}
