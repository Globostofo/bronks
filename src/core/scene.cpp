#include "bronks/core/scene.h"

#include "bronks/component/camera.h"
#include "bronks/component/meshrenderer.h"
#include "bronks/component/node.h"
#include "bronks/core/object.h"
#include "bronks/core/shader.h"

BronksGL::Scene::Scene()
{
    window = new Window("My window", {800, 600});
    program = new Program(Shader("res/shaders/VertexShader.vert", GL_VERTEX_SHADER), Shader("res/shaders/FragmentShader.frag", GL_FRAGMENT_SHADER));

    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glEnable(GL_DEPTH_TEST);
    
    program->use();
    program->set_uniform("tex1", 0);
    program->set_uniform("tex2", 1);
}

void BronksGL::Scene::run()
{
    float last_time = 0, current_time;
    while (!window->should_close())
    {
        current_time = glfwGetTime();
        delta_time = current_time - last_time;
        last_time = current_time;

        processInput();
        update();
        render();
        window->render();
    }
}

void BronksGL::Scene::processInput()
{
    glm::vec3 input_dir(0.0f, 0.0f, 0.0f), h_direction = glm::normalize(active_camera->computeDirection() * glm::vec3(1.0f, 0.0f, 1.0f));

    if (glfwGetKey(window->get_native_window(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window->get_native_window(), true);
    if (glfwGetKey(window->get_native_window(), GLFW_KEY_W) == GLFW_PRESS)
        input_dir += h_direction;
    if (glfwGetKey(window->get_native_window(), GLFW_KEY_S) == GLFW_PRESS)
        input_dir -= h_direction;
    if (glfwGetKey(window->get_native_window(), GLFW_KEY_A) == GLFW_PRESS)
        input_dir += glm::normalize(glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), h_direction));
    if (glfwGetKey(window->get_native_window(), GLFW_KEY_D) == GLFW_PRESS)
        input_dir -= glm::normalize(glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), h_direction));
    if (glfwGetKey(window->get_native_window(), GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        input_dir -= glm::vec3(0.0f, 1.0f, 0.0f);
    if (glfwGetKey(window->get_native_window(), GLFW_KEY_SPACE) == GLFW_PRESS)
        input_dir += glm::vec3(0.0f, 1.0f, 0.0f);

    if (glm::length(input_dir))
        active_camera->getObject().getNode().setPosition(active_camera->getObject().getNode().getPosition() + glm::normalize(input_dir) * delta_time * 5.0f);
}

void BronksGL::Scene::update()
{
    
}

void BronksGL::Scene::render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    program->use();
    program->set_uniform("view", active_camera->generateViewMatrix());
    program->set_uniform("projection", active_camera->generateProjectionMatrix());

    for (MeshRenderer *mr: getComponents<MeshRenderer>())
        mr->draw(*program);
}

void BronksGL::Scene::setActiveCamera(Camera &camera)
{
    this->active_camera = &camera;
}
