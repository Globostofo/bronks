#include "bronks/utils.h"

#include <glad/glad.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>

unsigned int BronksGL::Utils::LoadShader(const std::string &shader_file_path, const unsigned short shader_type)
{
    unsigned int shader = glCreateShader(shader_type);

    std::string shader_code;
    std::ifstream shader_stream(shader_file_path, std::ios::in);
    if (shader_stream.is_open())
    {
        std::stringstream sstr;
        sstr << shader_stream.rdbuf();
        shader_code = sstr.str();
        shader_stream.close();
    }
    else
    {
        std::cerr << "Impossible to open shader " << shader_file_path << std::endl;
        return 0;
    }

    //Compile shader
    std::cout << "Compiling shader " << shader_file_path << std::endl;
    char const *shader_code_pointer = shader_code.c_str();
    glShaderSource(shader, 1, &shader_code_pointer, NULL);
    glCompileShader(shader);

    // Check shader
    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        char error[512];
        glGetShaderInfoLog(shader, 512, NULL, error);
        std::cerr << "Error while compiling shader " << shader_file_path << " :" << std::endl << error << std::endl;
    }

    return shader;
}

unsigned int BronksGL::Utils::LoadShaders(const std::string &vertex_file_path, const std::string &fragment_file_path)
{
    // Create the shaders
    int vertex_shader = LoadShader(vertex_file_path, GL_VERTEX_SHADER);
    int fragment_shader = LoadShader(fragment_file_path, GL_FRAGMENT_SHADER);

    // Link the program
    std::cout << "Linking program" << std::endl;
    unsigned int program = glCreateProgram();
    glAttachShader(program, vertex_shader);
    glAttachShader(program, fragment_shader);
    glLinkProgram(program);

    // Check the program
    int success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success)
    {
        char error[512];
        glGetProgramInfoLog(program, 512, NULL, error);
        std::cerr << "Error while linking program :" << std::endl << error << std::endl;
    }

    glDetachShader(program, vertex_shader);
    glDetachShader(program, fragment_shader);
    
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    return program;
}
