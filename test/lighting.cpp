#include "bronks/component/camera.h"
#include "bronks/component/directionallight.h"
#include "bronks/component/meshrenderer.h"
#include "bronks/component/node.h"
#include "bronks/component/pointlight.h"
#include "bronks/component/script.h"
#include "bronks/component/spotlight.h"
#include "bronks/core/object.h"
#include "bronks/core/scene.h"
#include "bronks/resource/materials/colormaterial.h"
#include "bronks/resource/materials/material.h"
#include "bronks/resource/materials/texture2dmaterial.h"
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

    Texture tex = Texture::loadFromFile("res/textures/container2.png"),
            spec_tex = Texture::loadFromFile("res/textures/container2_specular.png"),
            emission_map = Texture::loadFromFile("res/textures/matrix.jpg");

    Object main_cube(scene);
    Program p1(vs, fs2);
    ColorMaterial color_mat_data;
    color_mat_data.setAmbiant({ 1.0f, 0.5f, 0.31f });
    color_mat_data.setDiffuse({ 1.0f, 0.5f, 0.31f });
    color_mat_data.setSpecular({ 0.5f, 0.5f, 0.5f });
    color_mat_data.setShininess(64.0f);
    Material mat1(&p1, &color_mat_data);
    MeshRenderer mr1(&Mesh::cube(), &mat1);
    main_cube.addComponent(mr1);
    
    int n = 15;
    Object *containers[n];
    MeshRenderer *mrc[n];
    Program p2(vs, fs4);
    Texture2dMaterial tex_mat_data;
    tex_mat_data.setShininess(32.0f);
    tex_mat_data.setTexture(&tex);
    tex_mat_data.setSpecularTexture(&spec_tex);
    tex_mat_data.setEmissionMap(&emission_map);
    Material mat2(&p2, &tex_mat_data);
    for (int i=0; i<n; ++i)
    {
        containers[i] = new Object(scene);
        containers[i]->getNode().setPosition({ rand()%10-5, rand()%10-5, rand()%10-5 });
        containers[i]->getNode().setRotation({ rand()%360, rand()%360, rand()%360 });
        mrc[i] = new MeshRenderer(&Mesh::cube(), &mat2);
        containers[i]->addComponent(*mrc[i]);
    }

    Object light_obj(scene);
    light_obj.getNode().setPosition({ -5.0f, 0.0f, 0.0f });
    light_obj.getNode().setScale({ 0.2f, 0.2f, 0.2f});
    Program p3(vs, fs3);
    Material mat3(&p3, new ColorMaterial());
    MeshRenderer light_mr(&Mesh::cube(), &mat3);
    light_obj.addComponent(light_mr);
    PointLight light;
    light.setColor({ 1.0f, 0.0f, 1.0f });
    light_obj.addComponent(light);
    
    Object light_obj2(scene);
    light_obj2.getNode().setPosition({ 5.0f, 0.0f, 0.0f });
    light_obj2.getNode().setScale({ 0.2f, 0.2f, 0.2f});
    MeshRenderer light_mr2(&Mesh::cube(), &mat3);
    light_obj2.addComponent(light_mr2);
    PointLight light2;
    light2.setColor({ 0.0f, 1.0f, 0.0f });
    light_obj2.addComponent(light2);

    Object dir_light_obj(scene);
    dir_light_obj.getNode().setRotation({ -1.57f, 0.0f, 0.0f });
    DirectionalLight dir_light;
    dir_light.setColor({ 1.0f, 1.0f, 1.0f });
    dir_light_obj.addComponent(dir_light);

    Object camera_obj(scene);
    Camera camera;
    camera_obj.addComponent(camera);
    FreeCamera camera_script;
    camera_obj.addComponent<Script>(camera_script);
    SpotLight spotLight;
    spotLight.setColor({1.0f, 1.0f, 0.0f});
    camera_obj.addComponent(spotLight);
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
