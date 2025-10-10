/**
 * @file camera.h
 * @brief Defines the Camera component for the scene graph.
 */

#pragma once

#include "bronks/core/component.h"
#include "bronks/core/program.h"
#include <glm/glm.hpp>

namespace BronksGL
{

/**
 * @class Camera
 * @brief Represents a camera in the scene, providing view and projection matrices.
 */
class Camera : public Component
{
public:
    /**
     * @brief Gets the field of view of the camera.
     * @return The field of view in degrees.
     */
    float getFov();

    /**
     * @brief Gets the aspect ratio of the camera.
     * @return The aspect ratio.
     */
    float getAspectRatio();

    /**
     * @brief Gets the near plane distance of the camera.
     * @return The near plane distance.
     */
    float getNearPlane();

    /**
     * @brief Gets the far plane distance of the camera.
     * @return The far plane distance.
     */
    float getFarPlane();

    /**
     * @brief Sets the field of view for the camera.
     * @param fov Field of view in degrees.
     */
    void setFov(const float fov);

    /**
     * @brief Sets the aspect ratio for the camera.
     * @param aspect_ratio Aspect ratio.
     */
    void setAspectRatio(const float aspect_ratio);

    /**
     * @brief Sets the near plane distance for the camera.
     * @param near_plane Near plane distance.
     */
    void setNearPlane(const float near_plane);

    /**
     * @brief Sets the far plane distance for the camera.
     * @param far_plane Far plane distance.
     */
    void setFarPlane(const float far_plane);

    /**
     * @brief Gets the view matrix of the camera.
     * @return The view matrix.
     */
    glm::mat4 generateViewMatrix();

    /**
     * @brief Gets the projection matrix of the camera.
     * @return The projection matrix.
     */
    glm::mat4 generateProjectionMatrix();

    /**
     * @brief Applies the camera settings to the given shader program.
     * @param program The shader program to apply the settings to.
     */
    void apply(Program &program);

private:
    float fov = 45.0f, aspect_ratio = 1.0f, near_plane = 0.1f, far_plane = 100.0f;
};

} // namespace BronksGL
