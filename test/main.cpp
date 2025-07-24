#include "bronks/component/camera.h"
#include "bronks/component/meshrenderer.h"
#include "bronks/component/node.h"
#include "bronks/core/object.h"
#include "bronks/core/scene.h"
#include "bronks/input/inputmanager.h"
#include "bronks/resource/mesh.h"
#include "bronks/resource/texture.h"
#include "freecamera.h"
#include <glm/glm.hpp>

using namespace BronksGL;

Scene scene;

int main()
{
    const glm::ivec2 WINDOW_SIZE = { 800, 600 };
    
    Texture t1("res/textures/awesomeface.png", GL_RGBA, GL_TEXTURE0), t2("res/textures/container.jpg", GL_RGB, GL_TEXTURE1);

    Object rect(scene);
    rect.getNode().setPosition(glm::vec3(2.0f, 0.0f, -2.0f));
    rect.getNode().setRotation(glm::vec3(1.0f, 0.0f, 0.0f));
    rect.getNode().setScale(glm::vec3(2.0f, 2.0f, 1.0f));
    MeshRenderer mr1(&Mesh::rectangle(), t1, t2);
    rect.addComponent(mr1);

    Object cube1(scene);
    cube1.getNode().setPosition(glm::vec3(0.0f, 0.0f, -1.0f));
    cube1.getNode().setRotation(glm::vec3(0.1f, 0.7f, -0.9f));
    MeshRenderer mr2(&Mesh::cube(), t1, t2);
    cube1.addComponent(mr2);

    Object cube2(scene);
    cube2.getNode().setPosition(glm::vec3(-3.0f, 3.0f, -10.0f));
    cube2.getNode().setRotation(glm::vec3(0.5f, -0.5f, 0.5f));
    MeshRenderer mr3(&Mesh::cube(), t1, t2);
    cube2.addComponent(mr3);

    Object cameraObj(scene);
    Camera camera;
    camera.setAspectRatio((float)WINDOW_SIZE.x / WINDOW_SIZE.y);
    cameraObj.addComponent(camera);
    FreeCamera camera_script;
    cameraObj.addComponent<Script>(camera_script);
    scene.setActiveCamera(camera);

    glfwSetInputMode(scene.window->get_native_window(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    scene.input_manager->register_key_callback(GLFW_KEY_ESCAPE, [](int){ glfwSetWindowShouldClose(scene.window->get_native_window(), true); });
    scene.input_manager->register_key_callback(GLFW_KEY_W, [&camera_script](int a){ camera_script.forward_callback(a); });
    scene.input_manager->register_key_callback(GLFW_KEY_S, [&camera_script](int a){ camera_script.backward_callback(a); });
    scene.input_manager->register_key_callback(GLFW_KEY_A, [&camera_script](int a){ camera_script.left_callback(a); });
    scene.input_manager->register_key_callback(GLFW_KEY_D, [&camera_script](int a){ camera_script.right_callback(a); });
    scene.input_manager->register_key_callback(GLFW_KEY_SPACE, [&camera_script](int a){ camera_script.up_callback(a); });
    scene.input_manager->register_key_callback(GLFW_KEY_LEFT_SHIFT, [&camera_script](int a){ camera_script.down_callback(a); });
    scene.input_manager->register_cursor_pos_callback([&camera_script](glm::vec2 p) { camera_script.mouse_callback(p); });
    scene.input_manager->register_scroll_callback([&camera_script](glm::vec2 v) { camera_script.scroll_callback(v); });

    scene.run();
    return 0;
}
