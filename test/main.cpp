#include "bronks/camera.h"
#include "bronks/cube.h"
#include "bronks/program.h"
#include "bronks/rectangle.h"
#include "bronks/shader.h"
#include "bronks/texture.h"
#include "bronks/window.h"
#include <glm/glm.hpp>
#include <vector>

using namespace BronksGL;

void processInput(const Window &window, Camera &camera, const float delta_time)
{
    glm::vec3 input_dir(0.0f, 0.0f, 0.0f);

    if (glfwGetKey(window.get_native_window(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window.get_native_window(), true);
    if (glfwGetKey(window.get_native_window(), GLFW_KEY_W) == GLFW_PRESS)
        input_dir += glm::normalize(camera.getDirection());
    if (glfwGetKey(window.get_native_window(), GLFW_KEY_S) == GLFW_PRESS)
        input_dir -= glm::normalize(camera.getDirection());
    if (glfwGetKey(window.get_native_window(), GLFW_KEY_A) == GLFW_PRESS)
        input_dir += glm::normalize(glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), camera.getDirection()));
    if (glfwGetKey(window.get_native_window(), GLFW_KEY_D) == GLFW_PRESS)
        input_dir -= glm::normalize(glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), camera.getDirection()));
    if (glfwGetKey(window.get_native_window(), GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        input_dir -= glm::normalize(glm::cross(camera.getDirection(), glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), camera.getDirection())));
    if (glfwGetKey(window.get_native_window(), GLFW_KEY_SPACE) == GLFW_PRESS)
        input_dir += glm::normalize(glm::cross(camera.getDirection(), glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), camera.getDirection())));

    if (glm::length(input_dir))
        camera.setPosition(camera.getPosition() + glm::normalize(input_dir) * delta_time * 5.0f);
}

int main()
{
    const glm::ivec2 WINDOW_SIZE = { 800, 800 };

    Window window("My window", WINDOW_SIZE);
    Program program(Shader("res/shaders/VertexShader.vert", GL_VERTEX_SHADER), Shader("res/shaders/FragmentShader.frag", GL_FRAGMENT_SHADER));

    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glEnable(GL_DEPTH_TEST);

    Texture t1("res/textures/awesomeface.png", GL_RGBA, GL_TEXTURE0), t2("res/textures/container.jpg", GL_RGB, GL_TEXTURE1);
    program.use();
    program.set_uniform("tex1", 0);
    program.set_uniform("tex2", 1);

    Rectangle rectangle(glm::vec3(2.0f, 0.0f, -2.0f), glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(2.0f, 2.0f, 0.0f), t1, t2);
    const std::vector<Cube> cubes{
        Cube(glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.1f, 0.7f, -0.9f), glm::vec3(1.0f, 1.0f, 1.0f), t1, t2),
        Cube(glm::vec3(-3.0f, 3.0f, -10.0f), glm::vec3(0.5f, -0.5f, 0.5f), glm::vec3(1.0f, 1.0f, 1.0f), t1, t2),
    };

    Camera camera;
    camera.setAspectRatio((float)WINDOW_SIZE.x / WINDOW_SIZE.y);

    float last_time = 0.0f, current_time, delta_time;

    while (!window.should_close())
    {
        current_time = glfwGetTime();
        delta_time = current_time - last_time;
        last_time = current_time;

        processInput(window, camera, delta_time);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        program.use();

        program.set_uniform("view", camera.generateViewMatrix());
        program.set_uniform("projection", camera.generateProjectionMatrix());

        rectangle.draw(program);
        for (const Cube cube : cubes)
            cube.draw(program);
        window.render();
    }

    return 0;
}
