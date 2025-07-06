#include "bronks/camera.h"

#include <glm/gtc/matrix_transform.hpp>

glm::vec3 BronksGL::Camera::getPosition()
{
    return position;
}

glm::vec3 BronksGL::Camera::getDirection()
{
    return direction;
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

void BronksGL::Camera::setDirection(const glm::vec3 &direction)
{
    this->direction = direction;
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
    return glm::lookAt(position, position+direction, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 BronksGL::Camera::generateProjectionMatrix()
{
    return glm::perspective(glm::radians(fov), aspect_ratio, near_plane, far_plane);
}
