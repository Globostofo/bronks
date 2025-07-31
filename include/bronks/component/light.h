#pragma once

#include "bronks/core/component.h"
#include "bronks/core/program.h"
#include <glm/vec3.hpp>

namespace BronksGL
{
    
class Light : public Component
{
public:
    Light(glm::vec3 color={ 1.0f, 1.0f, 1.0f });

    glm::vec3 getColor() const;
    void setColor(const glm::vec3 &color);

    void apply(Program &program);

private:
    glm::vec3 color;
};

} // namespace BronksGL
