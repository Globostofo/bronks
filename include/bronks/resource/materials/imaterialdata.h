#pragma once

#include "bronks/core/program.h"

namespace BronksGL
{

class IMaterialData
{
public:
    virtual ~IMaterialData() = default;
    virtual void apply(Program *program) = 0;
};

} // namespace BronksGL

