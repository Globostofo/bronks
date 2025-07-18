#include "bronks/core/program.h"

#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>
#include <stdexcept>

BronksGL::Program::Program(const Shader &vertex_shader, const Shader &fragment_shader)
{
    id = glCreateProgram();
    glAttachShader(id, vertex_shader.get_id());
    glAttachShader(id, fragment_shader.get_id());
    glLinkProgram(id);

    // Check the program
    int success;
    glGetProgramiv(id, GL_LINK_STATUS, &success);
    if (!success)
    {
        char error[512];
        glGetProgramInfoLog(id, 512, NULL, error);
        throw std::runtime_error("Error while linking program : " + std::string(error));
    }

    glDetachShader(id, vertex_shader.get_id());
    glDetachShader(id, fragment_shader.get_id());
}

void BronksGL::Program::use() const
{
    glUseProgram(id);
}

int BronksGL::Program::get_uniform_location(const std::string &name) const
{
    return glGetUniformLocation(id, name.c_str());
}

void BronksGL::Program::set_uniform(const std::string &name, const bool value) const
{
    glUniform1i(get_uniform_location(name), value);
}

void BronksGL::Program::set_uniform(const std::string &name, const int value) const
{
    glUniform1i(get_uniform_location(name), value);
}

void BronksGL::Program::set_uniform(const std::string &name, const float value) const
{
    glUniform1f(get_uniform_location(name), value);
}

void BronksGL::Program::set_uniform(const std::string &name, const glm::vec2 &value) const
{
    glUniform2fv(get_uniform_location(name), 1, glm::value_ptr(value));
}

void BronksGL::Program::set_uniform(const std::string &name, const glm::vec3 &value) const
{
    glUniform3fv(get_uniform_location(name), 1, glm::value_ptr(value));
}

void BronksGL::Program::set_uniform(const std::string &name, const glm::vec4 &value) const
{
    glUniform4fv(get_uniform_location(name), 1, glm::value_ptr(value));
}

void BronksGL::Program::set_uniform(const std::string &name, const glm::mat4 &value) const
{
    glUniformMatrix4fv(get_uniform_location(name), 1, false, glm::value_ptr(value));
}

unsigned BronksGL::Program::get_id() const
{
    return id;
}
