#include "bronks/triangle.h"

#include <glad/glad.h>

BronksGL::Triangle::Triangle()
{
    vertices[0] = 0.0f;
    vertices[1] = 0.5f;
    vertices[2] = 0.0f;
    vertices[3] = 1.0f;
    vertices[4] = 0.0f;
    vertices[5] = 0.0f;
    vertices[6] = -0.5f;
    vertices[7] = 0.0f;
    vertices[8] = 0.0f;
    vertices[9] = 0.0f;
    vertices[10] = 1.0f;
    vertices[11] = 0.0f;
    vertices[12] = 0.5f;
    vertices[13] = 0.0f;
    vertices[14] = 0.0f;
    vertices[15] = 0.0f;
    vertices[16] = 0.0f;
    vertices[17] = 1.0f;

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    // Generate 1 buffer, put the resulting identifier in vertexbuffer
    glGenBuffers(1, &vbo);
    // The following commands will talk about our 'vertexbuffer' buffer
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    // Give our vertices to OpenGL.
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(
        0,                 // attribute 0. No particular reason for 0, but must match the layout in the shader.
        3,                 // size
        GL_FLOAT,          // type
        GL_FALSE,          // normalized?
        6 * sizeof(float), // stride
        (void *)0          // array buffer offset
    );
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

BronksGL::Triangle::~Triangle()
{
}

void BronksGL::Triangle::draw()
{
    glBindVertexArray(vao);
    // Draw the triangle !
    glDrawArrays(GL_TRIANGLES, 0, 3); // Starting from vertex 0; 3 vertices total -> 1 triangle
}
