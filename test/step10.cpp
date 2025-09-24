#include "bronks/component/camera.h"
#include "bronks/component/directionallight.h"
#include "bronks/component/meshrenderer.h"
#include "bronks/component/node.h"
#include "bronks/component/pointlight.h"
#include "bronks/component/script.h"
#include "bronks/component/spotlight.h"
#include "bronks/core/object.h"
#include "bronks/core/scene.h"
#include "bronks/resource/shader.h"
#include "freecamera.h"
#include "rotating_cylinder.h"

using namespace BronksGL;

Scene scene({ "Step 10" });

Mesh *generate_cylinder(int n, float radius1, float radius2)
{
    std::vector<float> vertices(16 * n);
    std::vector<unsigned> indices(12 * n);

    for (int i=0; i<n; ++i)
    {
        // Point 1
        // Position
        vertices[16*i +  0] = glm::cos(i * 6.2831853f / n) * radius1 / 2.0f;      // 6.2831853 = 2*pi
        vertices[16*i +  1] = glm::sin(i * 6.2831853f / n) * radius1 / 2.0f;
        vertices[16*i +  2] = -0.5f;
        // Normal
        vertices[16*i +  3] = vertices[16*i + 0];
        vertices[16*i +  4] = vertices[16*i + 1];
        vertices[16*i +  5] = 0.0f;
        // Texture
        vertices[16*i +  6] = 1.0f - (float) i/n;
        vertices[16*i +  7] = 1.0f;
        
        // Point 2
        // Position
        vertices[16*i +  8] = glm::cos(i * 6.2831853f / n) * radius2 / 2.0f;      // 6.2831853 = 2*pi
        vertices[16*i +  9] = glm::sin(i * 6.2831853f / n) * radius2 / 2.0f;
        vertices[16*i + 10] = 0.5f;
        // Normal
        vertices[16*i + 11] = vertices[16*i + 8];
        vertices[16*i + 12] = vertices[16*i + 9];
        vertices[16*i + 13] = 0.0f;
        // Texture
        vertices[16*i + 14] = vertices[16*i + 6];
        vertices[16*i + 15] = 0.0f;

        // Triangle 1
        indices[12*i +  0] = (2*i + 0) % (2*n);
        indices[12*i +  1] = (2*i + 2) % (2*n);
        indices[12*i +  2] = (2*i + 3) % (2*n);

        // Triangle 2
        indices[12*i +  3] = (2*i + 0) % (2*n);
        indices[12*i +  4] = (2*i + 3) % (2*n);
        indices[12*i +  5] = (2*i + 1) % (2*n);

        // Manually added reversed triangles because face culling is enabled
        // Triangle 3
        indices[12*i +  6] = (2*i + 0) % (2*n);
        indices[12*i +  7] = (2*i + 3) % (2*n);
        indices[12*i +  8] = (2*i + 2) % (2*n);

        // Triangle 4
        indices[12*i +  9] = (2*i + 0) % (2*n);
        indices[12*i + 10] = (2*i + 1) % (2*n);
        indices[12*i + 11] = (2*i + 3) % (2*n);
    }

    return new Mesh(vertices, indices);
}

int main()
{
    Shader vs("res/shaders/VertexShader.vert", GL_VERTEX_SHADER),
           fs2("res/shaders/FragmentShader2.frag", GL_FRAGMENT_SHADER),
           fs3("res/shaders/FragmentShader3.frag", GL_FRAGMENT_SHADER);

    Object main_cyl(scene);
    Program p1(vs, fs2);
    Material mat1(&p1);
    mat1.setAmbiant({ 1.0f, 0.5f, 0.31f });
    mat1.setDiffuse({ 1.0f, 0.5f, 0.31f });
    mat1.setSpecular({ 0.5f, 0.5f, 0.5f });
    mat1.setShininess(8.0f);
    MeshRenderer mr1(generate_cylinder(30, 1.0f, 0.0f), &mat1);
    main_cyl.addComponent(mr1);
    RotatingCylinder cyl_script;
    main_cyl.addComponent<Script>(cyl_script);
    
    Object light_obj(scene);
    light_obj.getNode().setPosition({ -5.0f, 0.0f, 0.0f });
    light_obj.getNode().setScale({ 0.2f, 0.2f, 0.2f});
    Program p3(vs, fs3);
    Material mat3(&p3);
    MeshRenderer light_mr(&Mesh::cube(), &mat3);
    light_obj.addComponent(light_mr);
    PointLight light;
    light.setColor({ 1.0f, 1.0f, 1.0f });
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
