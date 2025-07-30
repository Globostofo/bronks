#pragma once

#include "bronks/core/component.h"
#include <glm/vec3.hpp>

namespace BronksGL
{
    
class Light : public Component
{
public:
    Light(glm::vec3 color={ 1.0f, 1.0f, 1.0f });

    glm::vec3 getColor() const;
    void setColor(const glm::vec3 &color);

private:
    glm::vec3 color;
};

} // namespace BronksGL
