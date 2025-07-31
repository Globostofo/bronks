#pragma once

#include "bronks/core/component.h"
#include "bronks/core/program.h"
#include <glm/glm.hpp>

namespace BronksGL
{

class Camera : public Component
{
public:
    glm::vec3 computeDirection();
    float getFov();
    float getAspectRatio();
    float getNearPlane();
    float getFarPlane();

    void setFov(const float fov);
    void setAspectRatio(const float aspect_ratio);
    void setNearPlane(const float near_plane);
    void setFarPlane(const float far_plane);

    glm::mat4 generateViewMatrix();
    glm::mat4 generateProjectionMatrix();

    void apply(Program &program);

private:
    float fov = 45.0f, aspect_ratio = 1.0f, near_plane = 0.1f, far_plane = 100.0f;
};

} // namespace BronksGL
