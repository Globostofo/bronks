#include "bronks/resource/shader.h"

#include <fstream>
#include <glad/glad.h>
#include <sstream>
#include <stdexcept>

BronksGL::Shader::Shader(const std::string &path, const unsigned short type)
{
    id = glCreateShader(type);

    std::string code;
    std::ifstream stream(path, std::ios::in);
    if (!stream.is_open())
        throw std::runtime_error("Cannot open file \"" + path + "\"");

    std::stringstream sstr;
    sstr << stream.rdbuf();
    code = sstr.str();
    stream.close();

    // Compile shader
    char const *shader_code_pointer = code.c_str();
    glShaderSource(id, 1, &shader_code_pointer, NULL);
    glCompileShader(id);

    // Check shader
    int success;
    glGetShaderiv(id, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char error[512];
        glGetShaderInfoLog(id, 512, NULL, error);
        throw std::runtime_error("Error while compiling shader \"" + path + "\" : " + error);
    }
}

BronksGL::Shader::~Shader()
{
    glDeleteShader(id);
}

unsigned BronksGL::Shader::get_id() const
{
    return id;
}
