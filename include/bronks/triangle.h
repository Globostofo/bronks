#ifndef TRIANGLE_H
#define TRIANGLE_H

#include <glad/glad.h>

namespace BronksGL
{

class Triangle
{
public:
    Triangle();
    ~Triangle();

    void draw();

    GLuint vertexArrayID;
    GLfloat g_vertex_buffer_data[9];
    GLuint vertexbuffer;                // This will identify our vertex buffer
};

}

#endif
