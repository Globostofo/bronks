#ifndef UTILS_H
#define UTILS_H

#include <string>

namespace BronksGL
{

class Utils
{
private:
    static unsigned int LoadShader(const std::string &shader_file_path, const unsigned short shader_type);
public:
    static unsigned int LoadShaders(const std::string &vertex_file_path,const std::string &fragment_file_path);
};

}

#endif
