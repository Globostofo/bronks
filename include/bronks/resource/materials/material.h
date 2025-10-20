#pragma once

#include "bronks/core/program.h"
#include "bronks/resource/materials/imaterialdata.h"

namespace BronksGL
{
    
class Material
{
public:
    Material(Program *program, IMaterialData *materialData);

    Program *getProgram() const;
    IMaterialData *getMaterialData() const;

    void apply();

private:
    Program *program;
    IMaterialData *materialData;
};

} // namespace BronksGL
