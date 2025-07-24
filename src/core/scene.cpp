#include "bronks/core/scene.h"

#include "bronks/component/camera.h"
#include "bronks/component/meshrenderer.h"
#include "bronks/component/node.h"
#include "bronks/component/script.h"
#include "bronks/core/object.h"
#include "bronks/resource/shader.h"

BronksGL::Scene::Scene()
{
    window = new Window("My window", {800, 600});
    glfwSetWindowUserPointer(window->get_native_window(), this);
    
    input_manager = new InputManager(*window);
    program = new Program(Shader("res/shaders/VertexShader.vert", GL_VERTEX_SHADER), Shader("res/shaders/FragmentShader.frag", GL_FRAGMENT_SHADER));

    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glEnable(GL_DEPTH_TEST);
    
    program->use();
    program->set_uniform("tex1", 0);
    program->set_uniform("tex2", 1);

    glfwSetFramebufferSizeCallback(window->get_native_window(), [](GLFWwindow *window, int width, int height) {
        glViewport(0, 0, width, height);
        Scene *scene = (Scene*) glfwGetWindowUserPointer(window);
        scene->active_camera->setAspectRatio((float) width/height);
    });
}

void BronksGL::Scene::run()
{
    float last_time = 0, current_time;

    for (Component *script: getComponents<Script>())
        ((Script*) script)->on_start();

    while (!window->should_close())
    {
        current_time = glfwGetTime();
        delta_time = current_time - last_time;
        last_time = current_time;

        update();
        render();
        window->render();
    }
}

void BronksGL::Scene::update()
{
    for (Component *script: getComponents<Script>())
        ((Script*) script)->on_update(delta_time);
}

void BronksGL::Scene::render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    program->use();
    program->set_uniform("view", active_camera->generateViewMatrix());
    program->set_uniform("projection", active_camera->generateProjectionMatrix());

    for (Component *mr: getComponents<MeshRenderer>())
        ((MeshRenderer*) mr)->draw(*program);
}

void BronksGL::Scene::setActiveCamera(Camera &camera)
{
    this->active_camera = &camera;
}
