#include "bronks/resource/materials/material.h"

BronksGL::Material::Material(Program *program, IMaterialData *materialData)
{
    this->program = program;
    this->materialData = materialData;
}

BronksGL::Program *BronksGL::Material::getProgram() const
{
    return program;
}

BronksGL::IMaterialData *BronksGL::Material::getMaterialData() const
{
    return materialData;
}

void BronksGL::Material::apply()
{
    program->use();
    materialData->apply(program);
}
