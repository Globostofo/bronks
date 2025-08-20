#pragma once

#include "bronks/component/camera.h"
#include "bronks/component/node.h"
#include "bronks/component/script.h"
#include "bronks/core/object.h"
#include <glm/glm.hpp>

using namespace BronksGL;

class FreeCamera : public Script
{
public:
    void onStart() override
    {
        camera = getObject().getComponent<Camera>();
    }

    void onUpdate(float delta_time) override
    {
        // position
        glm::vec3 h_direction = glm::normalize(getObject().getNode().computeDirection() * glm::vec3(1.0f, 0.0f, 1.0f));
        glm::vec3 input_dir = ((float) forward-backward)*h_direction + ((float) left-right)*glm::normalize(glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), h_direction)) + ((float) up-down)*glm::vec3(0.0f, 1.0f, 0.0f);
        if (glm::length(input_dir))
            getObject().getNode().setPosition(getObject().getNode().getPosition() + glm::normalize(input_dir) * delta_time * 5.0f);

        // direction
        glm::vec2 delta_position = current_cursor_position - last_cursor_position;
        glm::vec3 target_rotation = getObject().getNode().getRotation() + glm::vec3(-delta_position.y, delta_position.x, 0.0f) * delta_time * 0.05f;
        target_rotation.x = glm::clamp(target_rotation.x, -1.57f, 1.57f);
        getObject().getNode().setRotation(target_rotation);
        last_cursor_position = current_cursor_position;
    }

    void forwardCallback(int action)
    {
        if (action != GLFW_REPEAT) forward = action;
    }

    void backwardCallback(int action)
    {
        if (action != GLFW_REPEAT) backward = action;
    }

    void leftCallback(int action)
    {
        if (action != GLFW_REPEAT) left = action;
    }

    void rightCallback(int action)
    {
        if (action != GLFW_REPEAT) right = action;
    }

    void upCallback(int action)
    {
        if (action != GLFW_REPEAT) up = action;
    }

    void downCallback(int action)
    {
        if (action != GLFW_REPEAT) down = action;
    }
    
    void mouseCallback(glm::vec2 position)
    {
        current_cursor_position = position;
    }
    
    void scrollCallback(glm::vec2 value)
    {
        camera->setFov(glm::clamp(camera->getFov() - (float) value.y, 1.0f, 90.0f));
    }

private:
    Camera *camera = nullptr;
    bool forward = false, backward = false, left = false, right = false, up = false, down = false;
    glm::vec2 last_cursor_position = { 0, 0 }, current_cursor_position = { 0, 0 };
};
