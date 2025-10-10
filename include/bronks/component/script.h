/**
 * @file script.h
 * @brief Defines the Script component for attaching custom logic.
 */

#pragma once

#include "bronks/core/component.h"

#include <stdio.h>

namespace BronksGL
{
    
/**
 * @class Script
 * @brief Base class for user-defined scripts attached to nodes.
 */
class Script : public Component
{
public:
    /**
     * @brief Called when the script is first started.
     */
    virtual void onStart() {}

    /**
     * @brief Called every frame to update the script logic.
     * @param deltaTime Time elapsed since last frame.
     */
    virtual void onUpdate(float delta_time) {}
    
};

} // namespace BronksGL
