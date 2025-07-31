#include "bronks/component/camera.h"

#include "bronks/component/node.h"
#include "bronks/core/object.h"
#include <glm/gtc/matrix_transform.hpp>

glm::vec3 BronksGL::Camera::computeDirection()
{
    glm::vec3 rotation = getObject().getNode().getRotation();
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
    glm::vec3 position = getObject().getNode().getPosition();
    return glm::lookAt(position, position + computeDirection(), glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 BronksGL::Camera::generateProjectionMatrix()
{
    return glm::perspective(glm::radians(fov), aspect_ratio, near_plane, far_plane);
}

void BronksGL::Camera::apply(Program &program)
{
    program.setUniform("view", generateViewMatrix());
    program.setUniform("projection", generateProjectionMatrix());
    program.setUniform("viewPosition", getObject().getNode().getPosition());
}
