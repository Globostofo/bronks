#pragma once

#include "bronks/core/component.h"

#include <stdio.h>

namespace BronksGL
{
    
class Script : public Component
{
public:
    virtual void on_start() {}
    virtual void on_update(float delta_time) {}
    
};

} // namespace BronksGL
