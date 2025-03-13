#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <GL/glew.h>

namespace BronksGL
{

class Utils
{
public:
    static GLuint LoadShaders(const std::string &vertex_file_path,const std::string &fragment_file_path);
};

}


#endif
