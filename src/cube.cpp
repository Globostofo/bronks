#include "bronks/cube.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

BronksGL::Cube::Cube(const glm::vec3 &position, const glm::vec3 &rotation, const glm::vec3 &scale, const Texture &texture1, const Texture &texture2)
{
    this->position = position;
    this->rotation = rotation;
    this->scale = scale;
    this->texture1 = &texture1;
    this->texture2 = &texture2;

    const float vertices[] = {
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
    };
    const unsigned indexes[] = {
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
    };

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
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indexes), indexes, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

void BronksGL::Cube::draw(const Program &program) const
{
    program.set_uniform("model", glm::scale(glm::rotate(glm::translate(glm::mat4(1.0f), position), 10.0f, rotation), scale));
    texture1->bind();
    texture2->bind();
    glBindVertexArray(vao);
    // Draw the cube !
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
}
