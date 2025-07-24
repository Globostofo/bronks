#pragma once

#include <string>

namespace BronksGL
{

class Shader
{
public:
    Shader(const std::string &path, const unsigned short type);
    ~Shader();

    unsigned getId() const;

private:
    unsigned id;
};

} // namespace BronksGL
