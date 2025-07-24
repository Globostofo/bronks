#pragma once

#include "bronks/resource/shader.h"
#include <glm/glm.hpp>

namespace BronksGL
{

class Program
{
public:
    Program(const Shader &vertex_shader, const Shader &fragment_shader);

    void use() const;

    int getUniformLocation(const std::string &name) const;

    void setUniform(const std::string &name, const bool value) const;
    void setUniform(const std::string &name, const int value) const;
    void setUniform(const std::string &name, const float value) const;
    void setUniform(const std::string &name, const glm::vec2 &value) const;
    void setUniform(const std::string &name, const glm::vec3 &value) const;
    void setUniform(const std::string &name, const glm::vec4 &value) const;
    void setUniform(const std::string &name, const glm::mat4 &value) const;

    unsigned getId() const;

private:
    unsigned id;
};

} // namespace BronksGL
