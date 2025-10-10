#pragma once

#include "bronks/component/meshrenderer.h"
#include "bronks/component/script.h"
#include "bronks/core/object.h"

using namespace BronksGL;

class Sea : public Script
{
public:
    void onStart() override
    {
        program = getObject().getComponent<MeshRenderer>()->getMaterial()->getProgram();
    }

    void onUpdate(float delta_time) override
    {
        program->setUniform("time", (float) glfwGetTime());
    }

private:
    Program *program;
};
