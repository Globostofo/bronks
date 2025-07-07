#include "bronks/camera.h"

#include <glm/gtc/matrix_transform.hpp>

glm::vec3 BronksGL::Camera::getPosition()
{
    return position;
}

glm::vec3 BronksGL::Camera::getRotation()
{
    return rotation;
}

glm::vec3 BronksGL::Camera::computeDirection()
{
    return glm::normalize(glm::vec3(glm::cos(rotation.y) * glm::cos(rotation.x),
                                    glm::sin(rotation.x),
                                    glm::sin(rotation.y) * glm::cos(rotation.x)));
}

float BronksGL::Camera::getFov()
{
    return fov;
}

float BronksGL::Camera::getAspectRatio()
{
    return aspect_ratio;
}

float BronksGL::Camera::getNearPlane()
{
    return near_plane;
}

float BronksGL::Camera::getFarPlane()
{
    return far_plane;
}

void BronksGL::Camera::setPosition(const glm::vec3 &position)
{
    this->position = position;
}

void BronksGL::Camera::setRotation(const glm::vec3 &rotation)
{
    this->rotation = rotation;
}

void BronksGL::Camera::setFov(const float fov)
{
    this->fov = fov;
}

void BronksGL::Camera::setAspectRatio(const float aspect_ratio)
{
    this->aspect_ratio = aspect_ratio;
}

void BronksGL::Camera::setNearPlane(const float near_plane)
{
    this->near_plane = near_plane;
}

void BronksGL::Camera::setFarPlane(const float far_plane)
{
    this->far_plane = far_plane;
}

glm::mat4 BronksGL::Camera::generateViewMatrix()
{
    return glm::lookAt(position, position + computeDirection(), glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 BronksGL::Camera::generateProjectionMatrix()
{
    return glm::perspective(glm::radians(fov), aspect_ratio, near_plane, far_plane);
}
