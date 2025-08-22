#pragma once

#include "bronks/core/object.h"

namespace BronksGL
{

class ModelLoader
{
public:
    static Object &loadModel(Scene &scene, Program &program, const std::string &model_directory, const std::string &model_file);
};

} // namespace BronksGL
