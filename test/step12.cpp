#include "bronks/component/camera.h"
#include "bronks/component/pointlight.h"
#include "bronks/component/meshrenderer.h"
#include "bronks/component/script.h"
#include "bronks/core/modelloader.h"
#include "bronks/core/object.h"
#include "bronks/core/scene.h"
#include "freecamera.h"
#include "sea.h"

using namespace BronksGL;

#include <iostream>

Mesh *generate_plane(int n)
{
    std::vector<float> vertices(8 * n * n);
    std::vector<unsigned> indices(6 * (n-1) * (n-1));

    for (int j=0; j<n; ++j)
    {
        // Position
        vertices[8*j + 0] = -0.5f;
        vertices[8*j + 1] = 0.0f;
        vertices[8*j + 2] = (float) j/(n-1) - 0.5f;
        // Normal
        vertices[8*j + 3] = 0.0f;
        vertices[8*j + 4] = 1.0f;
        vertices[8*j + 5] = 0.0f;
        // Texture
        vertices[8*j + 6] = 0.0f;
        vertices[8*j + 7] = 0.0f;
    }

    for (int i=1; i<n; ++i)
    {
        // Position
        vertices[8*i*n + 0] = (float) i/(n-1) - 0.5f;
        vertices[8*i*n + 1] = 0.0f;
        vertices[8*i*n + 2] = -0.5f;
        // Normal
        vertices[8*i*n + 3] = 0.0f;
        vertices[8*i*n + 4] = 1.0f;
        vertices[8*i*n + 5] = 0.0f;
        // Texture
        vertices[8*i*n + 6] = 0.0f;
        vertices[8*i*n + 7] = 0.0f;

        for (int j=1; j<n; ++j)
        {
            // Position
            vertices[8*(i*n+j) + 0] = (float) i/(n-1) - 0.5f;
            vertices[8*(i*n+j) + 1] = 0.0f;
            vertices[8*(i*n+j) + 2] = (float) j/(n-1) - 0.5f;
            // Normal
            vertices[8*(i*n+j) + 3] = 0.0f;
            vertices[8*(i*n+j) + 4] = 1.0f;
            vertices[8*(i*n+j) + 5] = 0.0f;
            // Texture
            vertices[8*(i*n+j) + 6] = 0.0f;
            vertices[8*(i*n+j) + 7] = 0.0f;

            // Triangle 1
            indices[6*((i-1)*(n-1)+(j-1)) + 0] = (i-1)*n + (j-1);
            indices[6*((i-1)*(n-1)+(j-1)) + 1] = i*n + j;
            indices[6*((i-1)*(n-1)+(j-1)) + 2] = (i-1)*n + j;

            // Triangle 2
            indices[6*((i-1)*(n-1)+(j-1)) + 3] = (i-1)*n + (j-1);
            indices[6*((i-1)*(n-1)+(j-1)) + 4] = i*n + (j-1);
            indices[6*((i-1)*(n-1)+(j-1)) + 5] = i*n + j;
        }
    }

    return new Mesh(vertices, indices);
}

Scene scene({ "Step 12" });

int main()
{
    Shader vs("res/shaders/VertexShader.vert", GL_VERTEX_SHADER),
           seaVs("res/shaders/SeaVertexShader.vert", GL_VERTEX_SHADER),
           fs2("res/shaders/FragmentShader2.frag", GL_FRAGMENT_SHADER),
           fs3("res/shaders/FragmentShader3.frag", GL_FRAGMENT_SHADER);
    
    Object light_obj(scene);
    light_obj.getNode().setPosition({ -2.0f, 2.0f, 0.0f });
    light_obj.getNode().setScale({ 0.2f, 0.2f, 0.2f});
    Program p3(vs, fs3);
    Material mat3(&p3);
    MeshRenderer light_mr(&Mesh::cube(), &mat3);
    light_obj.addComponent(light_mr);
    PointLight light;
    light.setLinear(0.022f);
    light.setQuadratic(0.0019);
    light_obj.addComponent(light);

    Object sea(scene);
    sea.getNode().setScale({ 10.0f, 1.0f, 10.0f});
    Program p1(seaVs, fs2);
    Material mat1(&p1);
    mat1.setAmbiant({ 0.0f, 0.0f, 0.31f });
    mat1.setDiffuse({ 0.0f, 0.0f, 0.31f });
    mat1.setSpecular({ 0.0f, 0.0f, 0.5f });
    mat1.setShininess(8.0f);
    MeshRenderer mr1(generate_plane(1000), &mat1);
    sea.addComponent(mr1);
    Sea seaScript;
    sea.addComponent<Script>(seaScript);
    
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
