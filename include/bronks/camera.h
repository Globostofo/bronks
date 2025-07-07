#pragma once

#include <glm/glm.hpp>

namespace BronksGL
{

class Camera
{
public:
    glm::vec3 getPosition();
    glm::vec3 getRotation();
    glm::vec3 computeDirection();
    float getFov();
    float getAspectRatio();
    float getNearPlane();
    float getFarPlane();

    void setPosition(const glm::vec3 &position);
    void setRotation(const glm::vec3 &rotation);
    void setFov(const float fov);
    void setAspectRatio(const float aspect_ratio);
    void setNearPlane(const float near_plane);
    void setFarPlane(const float far_plane);

    glm::mat4 generateViewMatrix();
    glm::mat4 generateProjectionMatrix();

private:
    glm::vec3 position = { 0.0f, 0.0f, 0.0f };
    glm::vec3 rotation = { 0.0f, 0.0f, 0.0f };
    float fov = 45.0f, aspect_ratio = 1.0f, near_plane = 0.1f, far_plane = 100.0f;
};

} // namespace BronksGL
