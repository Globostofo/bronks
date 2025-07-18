#include "bronks/component/camera.h"
#include "bronks/component/meshrenderer.h"
#include "bronks/component/node.h"
#include "bronks/core/object.h"
#include "bronks/core/scene.h"
#include "bronks/resource/mesh.h"
#include "bronks/resource/texture.h"
#include <glm/glm.hpp>
#include <vector>

using namespace BronksGL;

Scene scene;
Camera camera;
float delta_time = 0, last_x = 0, last_y = 0;

void mouse_callback(GLFWwindow* window, double x, double y)
{
    float delta_x = x - last_x, delta_y = y - last_y;
    glm::vec3 target_rotation = camera.getObject().getNode().getRotation() + glm::vec3(-delta_y, delta_x, 0.0f) * scene.delta_time * 0.05f;
    target_rotation.x = glm::clamp(target_rotation.x, -1.57f, 1.57f);
    camera.getObject().getNode().setRotation(target_rotation);
    last_x = x;
    last_y = y;
}

void scroll_callback(GLFWwindow* window, double x, double y)
{
    camera.setFov(glm::clamp(camera.getFov() - (float) y, 1.0f, 90.0f));
}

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
    camera.setAspectRatio((float)WINDOW_SIZE.x / WINDOW_SIZE.y);
    cameraObj.addComponent(camera);
    scene.setActiveCamera(camera);

    glfwSetInputMode(scene.window->get_native_window(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(scene.window->get_native_window(), mouse_callback);
    glfwSetScrollCallback(scene.window->get_native_window(), scroll_callback);

    scene.run();
    return 0;
}
