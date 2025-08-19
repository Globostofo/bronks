#include "bronks/component/camera.h"
#include "bronks/component/light.h"
#include "bronks/component/meshrenderer.h"
#include "bronks/component/node.h"
#include "bronks/component/script.h"
#include "bronks/core/object.h"
#include "bronks/core/scene.h"
#include "bronks/resource/shader.h"
#include "freecamera.h"

using namespace BronksGL;

Scene scene({ "Lighting" });

int main()
{
    Shader vs("res/shaders/VertexShader.vert", GL_VERTEX_SHADER),
           fs2("res/shaders/FragmentShader2.frag", GL_FRAGMENT_SHADER),
           fs3("res/shaders/FragmentShader3.frag", GL_FRAGMENT_SHADER),
           fs4("res/shaders/FragmentShader4.frag", GL_FRAGMENT_SHADER);

    Texture tex("res/textures/container2.png", GL_RGBA, 0);
    Texture spec_tex("res/textures/container2_specular.png", GL_RGBA, 1);
    Texture emission_map("res/textures/matrix.jpg", GL_RGB, 2);

    Object main_cube(scene);
    Program p1(vs, fs2);
    Material mat1(&p1);
    mat1.setAmbiant({ 1.0f, 0.5f, 0.31f });
    mat1.setDiffuse({ 1.0f, 0.5f, 0.31f });
    mat1.setSpecular({ 0.5f, 0.5f, 0.5f });
    mat1.setShininess(64.0f);
    mat1.setTexture(&tex);
    MeshRenderer mr1(&Mesh::cube(), &mat1);
    main_cube.addComponent(mr1);
    
    Object container(scene);
    container.getNode().setPosition({ 0.0f, -1.0f, 0.0f });
    Program p2(vs, fs4);
    Material mat2(&p2);
    mat2.setShininess(32.0f);
    mat2.setTexture(&tex);
    mat2.setSpecularTexture(&spec_tex);
    mat2.setEmissionMap(&emission_map);
    MeshRenderer mr2(&Mesh::cube(), &mat2);
    container.addComponent(mr2);

    Object light_obj(scene);
    light_obj.getNode().setPosition({ 5.0f, 2.0f, 3.0f});
    light_obj.getNode().setScale({ 0.2f, 0.2f, 0.2f});
    Program p3(vs, fs3);
    Material mat3(&p3);
    MeshRenderer light_mr(&Mesh::cube(), &mat3);
    light_obj.addComponent(light_mr);
    Light light;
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
