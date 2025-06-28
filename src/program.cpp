#include "bronks/program.h"

#include <glad/glad.h>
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

unsigned BronksGL::Program::get_id() const
{
    return id;
}
