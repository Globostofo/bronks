#pragma once

#include "bronks/core/component.h"
#include "bronks/core/program.h"
#include <glm/vec3.hpp>

namespace BronksGL
{

class Light : public Component
{
public:
    glm::vec3 getColor() const;
    void setColor(const glm::vec3 &color);

    virtual void apply(Program &program, int index) const = 0;

private:
    glm::vec3 color = {1.0f, 1.0f, 1.0f};
};

} // namespace BronksGL
