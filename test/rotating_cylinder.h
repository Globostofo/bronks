#pragma once

#include "bronks/component/camera.h"
#include "bronks/component/node.h"
#include "bronks/component/script.h"
#include "bronks/core/object.h"
#include <glm/glm.hpp>

using namespace BronksGL;

class RotatingCylinder : public Script
{
public:
    void onStart() override
    {
    }

    void onUpdate(float delta_time) override
    {
        getObject().getNode().setRotation({0.0f, glfwGetTime(), 0.0f});
    }
};
