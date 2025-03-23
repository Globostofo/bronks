#include "bronks/triangle.h"

BronksGL::Triangle::Triangle()
{
    glGenVertexArrays(1, &vertexArrayID);
    glBindVertexArray(vertexArrayID);
    g_vertex_buffer_data[0] = -1.0f;
    g_vertex_buffer_data[1] = -1.0f;
    g_vertex_buffer_data[2] = 0.0f;
    g_vertex_buffer_data[3] = 1.0f;
    g_vertex_buffer_data[4] = -1.0f;
    g_vertex_buffer_data[5] = 0.0f;
    g_vertex_buffer_data[6] = 0.0f;
    g_vertex_buffer_data[7] = 1.0f;
    g_vertex_buffer_data[8] = 0.0f;

    // Generate 1 buffer, put the resulting identifier in vertexbuffer
    glGenBuffers(1, &vertexbuffer);
    // The following commands will talk about our 'vertexbuffer' buffer
    glBindBuffer(GL_ARRAY_BUFFER, vertexbuffer);
    // Give our vertices to OpenGL.
    glBufferData(GL_ARRAY_BUFFER, sizeof(g_vertex_buffer_data), g_vertex_buffer_data, GL_STATIC_DRAW);
}

BronksGL::Triangle::~Triangle()
{
    glDeleteVertexArrays(1, &vertexArrayID);
}

void BronksGL::Triangle::draw()
{
    // 1st attribute buffer : vertices
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, vertexbuffer);
    glVertexAttribPointer(
        0,        // attribute 0. No particular reason for 0, but must match the layout in the shader.
        3,        // size
        GL_FLOAT, // type
        GL_FALSE, // normalized?
        0,        // stride
        (void *)0 // array buffer offset
    );
    // Draw the triangle !
    glDrawArrays(GL_TRIANGLES, 0, 3); // Starting from vertex 0; 3 vertices total -> 1 triangle
    glDisableVertexAttribArray(0);
}
