#include "bronks/component/camera.h"
#include "bronks/component/pointlight.h"
#include "bronks/component/meshrenderer.h"
#include "bronks/component/script.h"
#include "bronks/core/modelloader.h"
#include "bronks/core/object.h"
#include "bronks/core/scene.h"
#include "bronks/resource/materials/colormaterial.h"
#include "freecamera.h"

using namespace BronksGL;

Scene scene({ "Model Loading" });

int main()
{
    Shader vs("res/shaders/VertexShader.vert", GL_VERTEX_SHADER),
           fs3("res/shaders/FragmentShader3.frag", GL_FRAGMENT_SHADER),
           fs5("res/shaders/FragmentShader5.frag", GL_FRAGMENT_SHADER);
    Program p(vs, fs5);

    Object backpack = ModelLoader::loadModel(scene, p, "res/models/backpack/", "backpack.obj");

    Object light_obj(scene);
    light_obj.getNode().setPosition({ -5.0f, 0.0f, 0.0f });
    light_obj.getNode().setScale({ 0.2f, 0.2f, 0.2f});
    Program p3(vs, fs3);
    Material mat3(&p3, new ColorMaterial());
    MeshRenderer light_mr(&Mesh::cube(), &mat3);
    light_obj.addComponent(light_mr);
    PointLight light;
    light.setLinear(0.022f);
    light.setQuadratic(0.0019);
    light_obj.addComponent(light);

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
