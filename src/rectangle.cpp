#include "bronks/rectangle.h"

#include <glad/glad.h>

const unsigned BronksGL::Rectangle::INDEXES[] = {
    0, 1, 2,
    1, 2, 3
};

BronksGL::Rectangle::Rectangle()
{
    vertices[0] = -0.5f;
    vertices[1] = 0.0f;
    vertices[2] = 0.0f;
    vertices[3] = 0.5f;
    vertices[4] = 0.0f;
    vertices[5] = 0.0f;
    vertices[6] = -0.5f;
    vertices[7] = -0.5f;
    vertices[8] = 0.0f;
    vertices[9] = 0.5f;
    vertices[10] = -0.5f;
    vertices[11] = 0.0f;

    // Generate 1 buffer, put the resulting identifier in vertexbuffer
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    // The following commands will talk about our 'vertexbuffer' buffer
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    // Give our vertices to OpenGL.
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(INDEXES), INDEXES, GL_STATIC_DRAW);

    glVertexAttribPointer(
        0,        // attribute 0. No particular reason for 0, but must match the layout in the shader.
        3,        // size
        GL_FLOAT, // type
        GL_FALSE, // normalized?
        0,        // stride
        (void *)0 // array buffer offset
    );
    glEnableVertexAttribArray(0);
}

BronksGL::Rectangle::~Rectangle()
{
}

void BronksGL::Rectangle::draw()
{
    glBindVertexArray(vao);
    // Draw the rectangle !
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
}
