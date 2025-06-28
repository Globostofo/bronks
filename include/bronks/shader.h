#pragma once

#include <string>

namespace BronksGL
{

class Shader
{
public:
    Shader(const std::string &path, const unsigned short type);
    ~Shader();
    
    unsigned get_id() const;

private:
    unsigned id;
};

} // namespace BronksGL
