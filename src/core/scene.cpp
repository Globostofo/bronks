#include "bronks/core/scene.h"

#include "bronks/component/camera.h"
#include "bronks/component/light.h"
#include "bronks/component/meshrenderer.h"
#include "bronks/component/node.h"
#include "bronks/component/script.h"
#include "bronks/core/object.h"
#include "bronks/resource/shader.h"

BronksGL::Scene::Scene(const WindowConfig &config, const std::string &vertex_shader, const std::string &fragment_shader)
{
    window = new Window(config);
    glfwSetWindowUserPointer(window->getNativeWindow(), this);
    
    input_manager = new InputManager(*window);
    program = new Program(Shader(vertex_shader, GL_VERTEX_SHADER), Shader(fragment_shader, GL_FRAGMENT_SHADER));

    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glEnable(GL_DEPTH_TEST);
    
    program->use();
    program->setUniform("tex1", 0);
    program->setUniform("tex2", 1);

    glfwSetFramebufferSizeCallback(window->getNativeWindow(), [](GLFWwindow *window, int width, int height) {
        glViewport(0, 0, width, height);
        Scene *scene = (Scene*) glfwGetWindowUserPointer(window);
        scene->active_camera->setAspectRatio((float) width/height);
    });
}

void BronksGL::Scene::run()
{
    float last_time = 0;

    for (Component *script: getComponents<Script>())
        ((Script*) script)->onStart();

    while (!window->shouldClose())
    {
        float current_time = glfwGetTime();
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
        ((Script*) script)->onUpdate(delta_time);
}

void BronksGL::Scene::render()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    program->use();
    program->setUniform("view", active_camera->generateViewMatrix());
    program->setUniform("projection", active_camera->generateProjectionMatrix());
    program->setUniform("viewPosition", active_camera->getObject().getNode().getPosition());

    for (Component *l: getComponents<Light>())
    {
        program->setUniform("light.position", ((Light*) l)->getObject().getNode().getPosition());
        program->setUniform("light.ambiant", 0.2f * ((Light*) l)->getColor());
        program->setUniform("light.diffuse", 0.5f * ((Light*) l)->getColor());
        program->setUniform("light.specular", ((Light*) l)->getColor());
    }

    for (Component *mr: getComponents<MeshRenderer>())
        ((MeshRenderer*) mr)->draw(*program);
}

void BronksGL::Scene::setActiveCamera(Camera &camera)
{
    active_camera = &camera;
    glm::ivec2 size = window->getSize();
    active_camera->setAspectRatio((float) size.x/size.y);
}
