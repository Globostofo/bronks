#include "bronks/core/scene.h"

#include "bronks/component/camera.h"
#include "bronks/component/directionallight.h"
#include "bronks/component/meshrenderer.h"
#include "bronks/component/node.h"
#include "bronks/component/pointlight.h"
#include "bronks/component/script.h"
#include "bronks/component/spotlight.h"
#include "bronks/core/object.h"
#include "bronks/resource/shader.h"

BronksGL::Scene::Scene(const WindowConfig &config)
{
    window = new Window(config);
    glfwSetWindowUserPointer(window->getNativeWindow(), this);
    
    input_manager = new InputManager(*window);

    glClearColor(0.1f, 0.1f, 0.1f, 0.0f);
    glEnable(GL_DEPTH_TEST);
    // glEnable(GL_CULL_FACE);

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
    Program *last = nullptr;

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    for (Component *c: getComponents<MeshRenderer>())
    {   
        MeshRenderer *mr = (MeshRenderer *) c;
        // printf("rendering MR %p\n", mr);
        Program *p = mr->getMaterial()->getProgram();

        if (p != last)
        {
            p->use();
            active_camera->apply(*p);

            for (int i=0; i<components_registry[typeid(DirectionalLight)].size(); ++i)
                ((DirectionalLight *) components_registry[typeid(DirectionalLight)][i])->apply(*p, i);
            
            for (int i=0; i<components_registry[typeid(PointLight)].size(); ++i)
                ((PointLight *) components_registry[typeid(PointLight)][i])->apply(*p, i);

            for (int i=0; i<components_registry[typeid(SpotLight)].size(); ++i)
                ((SpotLight *) components_registry[typeid(SpotLight)][i])->apply(*p, i);

            last = p;
        }

        PointLight *pl = mr->getObject().getComponent<PointLight>();
        if (pl)
        {
            p->setUniform("light.specular", pl->getColor());
        }

        mr->draw();
    }
}

void BronksGL::Scene::setActiveCamera(Camera &camera)
{
    active_camera = &camera;
    glm::ivec2 size = window->getSize();
    active_camera->setAspectRatio((float) size.x/size.y);
}
