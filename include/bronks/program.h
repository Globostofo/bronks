#pragma once

#include "shader.h"

namespace BronksGL
{

class Program
{
public:
    Program(const Shader &vertex_shader, const Shader &fragment_shader);

    void use() const;
    unsigned get_id() const;

private:
    unsigned id;
};

} // namespace BronksGL
