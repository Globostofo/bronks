#include "bronks/resource/mesh.h"

#include <glad/glad.h>

const BronksGL::Mesh &BronksGL::Mesh::rectangle()
{
    static Mesh rectangle(
        {
            -0.5f, -0.5f, 0.0f, 0.0f, 0.0f,
            0.5f, 0.5f, 0.0f, 1.0f, 1.0f,
            0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
            -0.5f, 0.5f, 0.0f, 0.0f, 1.0f
        },
        {
            0, 1, 2,
            0, 1, 3,
        }
    );
    return rectangle;
}

const BronksGL::Mesh &BronksGL::Mesh::cube()
{
    static Mesh cube(
        {
            -0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
            0.5f, 0.5f, -0.5f, 1.0f, 1.0f,
            0.5f, -0.5f, -0.5f, 1.0f, 0.0f,
            -0.5f, 0.5f, -0.5f, 0.0f, 1.0f,

            -0.5f, -0.5f, 0.5f, 0.0f, 0.0f,
            0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
            0.5f, -0.5f, 0.5f, 1.0f, 0.0f,
            -0.5f, 0.5f, 0.5f, 0.0f, 1.0f,

            -0.5f, 0.5f, 0.5f, 1.0f, 1.0f,
            -0.5f, 0.5f, -0.5f, 1.0f, 0.0f,
            -0.5f, -0.5f, 0.5f, 0.0f, 1.0f,

            0.5f, -0.5f, -0.5f, 0.0f, 0.0f,
            0.5f, 0.5f, -0.5f, 1.0f, 0.0f,
            0.5f, -0.5f, 0.5f, 0.0f, 1.0f,

            0.5f, -0.5f, 0.5f, 1.0f, 1.0f,
            
            -0.5f, 0.5f, -0.5f, 0.0f, 0.0f,
        },
        {
            0, 1, 2,
            0, 1, 3,
            4, 5, 6,
            4, 5, 7,
            0, 8, 9,
            0, 8, 10,
            11, 5, 12,
            11, 5, 13,
            0, 14, 2,
            0, 14, 10,
            15, 5, 12,
            15, 5, 7,
        }
    );
    return cube;
}

BronksGL::Mesh::Mesh(const std::vector<float> vertices, const std::vector<unsigned> indexes)
{
    idx_nb = indexes.size();

    // Generate 1 buffer, put the resulting identifier in vertexbuffer
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    // The following commands will talk about our 'vertexbuffer' buffer
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    // Give our vertices to OpenGL.
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indexes.size() * sizeof(unsigned), indexes.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

void BronksGL::Mesh::draw() const
{
    glBindVertexArray(vao);
    glDrawElements(GL_TRIANGLES, idx_nb, GL_UNSIGNED_INT, 0);
}
