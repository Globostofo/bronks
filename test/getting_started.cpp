#include "bronks/component/camera.h"
#include "bronks/component/meshrenderer.h"
#include "bronks/component/node.h"
#include "bronks/core/object.h"
#include "bronks/core/scene.h"
#include "bronks/input/inputmanager.h"
#include "bronks/resource/mesh.h"
#include "bronks/resource/shader.h"
#include "bronks/resource/texture.h"
#include "freecamera.h"
#include <glm/glm.hpp>

using namespace BronksGL;

Scene scene({ "Getting Started" }, "res/shaders/VertexShader.vert", "res/shaders/FragmentShader.frag");

int main()
{
    Texture t1("res/textures/awesomeface.png", GL_RGBA, GL_TEXTURE0), t2("res/textures/container.jpg", GL_RGB, GL_TEXTURE1);

    Object rect(scene);
    rect.getNode().setPosition(glm::vec3(2.0f, 0.0f, -2.0f));
    rect.getNode().setRotation(glm::vec3(1.0f, 0.0f, 0.0f));
    rect.getNode().setScale(glm::vec3(2.0f, 2.0f, 1.0f));
    MeshRenderer mr1(&Mesh::rectangle(), { 1.0f, 1.0f, 1.0f }, &t1, &t2);
    rect.addComponent(mr1);

    Object cube1(scene);
    cube1.getNode().setPosition(glm::vec3(0.0f, 0.0f, -1.0f));
    cube1.getNode().setRotation(glm::vec3(0.1f, 0.7f, -0.9f));
    MeshRenderer mr2(&Mesh::cube(), { 1.0f, 1.0f, 1.0f }, &t1, &t2);
    cube1.addComponent(mr2);

    Object cube2(scene);
    cube2.getNode().setPosition(glm::vec3(-3.0f, 3.0f, -10.0f));
    cube2.getNode().setRotation(glm::vec3(0.5f, -0.5f, 0.5f));
    MeshRenderer mr3(&Mesh::cube(), { 1.0f, 1.0f, 1.0f }, &t1, &t2);
    cube2.addComponent(mr3);

    Object camera_obj(scene);
    Camera camera;
    camera_obj.addComponent(camera);
    FreeCamera camera_script;
    camera_obj.addComponent<Script>(camera_script);
    scene.setActiveCamera(camera);

    glfwSetInputMode(scene.window->getNativeWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    scene.input_manager->registerKeyCallback(GLFW_KEY_ESCAPE, [](int){ glfwSetWindowShouldClose(scene.window->getNativeWindow(), true); });
    scene.input_manager->registerKeyCallback(GLFW_KEY_W, [&camera_script](int a){ camera_script.forwardCallback(a); });
    scene.input_manager->registerKeyCallback(GLFW_KEY_S, [&camera_script](int a){ camera_script.backwardCallback(a); });
    scene.input_manager->registerKeyCallback(GLFW_KEY_A, [&camera_script](int a){ camera_script.leftCallback(a); });
    scene.input_manager->registerKeyCallback(GLFW_KEY_D, [&camera_script](int a){ camera_script.rightCallback(a); });
    scene.input_manager->registerKeyCallback(GLFW_KEY_SPACE, [&camera_script](int a){ camera_script.upCallback(a); });
    scene.input_manager->registerKeyCallback(GLFW_KEY_LEFT_SHIFT, [&camera_script](int a){ camera_script.downCallback(a); });
    scene.input_manager->registerCursorPosCallback([&camera_script](glm::vec2 p) { camera_script.mouseCallback(p); });
    scene.input_manager->registerScrollCallback([&camera_script](glm::vec2 v) { camera_script.scrollCallback(v); });

    scene.run();
    return 0;
}
