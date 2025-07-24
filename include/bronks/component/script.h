#pragma once

#include "bronks/core/component.h"

#include <stdio.h>

namespace BronksGL
{
    
class Script : public Component
{
public:
    virtual void onStart() {}
    virtual void onUpdate(float delta_time) {}
    
};

} // namespace BronksGL
