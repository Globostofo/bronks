#pragma once

#include "bronks/core/component.h"
#include "bronks/core/program.h"
#include "bronks/core/window.h"
#include "bronks/input/inputmanager.h"
#include <typeindex>
#include <unordered_map>
#include <vector>

namespace BronksGL
{

class Camera;

class Scene
{
public:
    Scene(const WindowConfig &config, const std::string &vertex_shader, const std::string &fragment_shader);

    void run();
    void update();
    void render();

    void setActiveCamera(Camera &camera);

    template<typename T> void registerComponent(T &component)
    {
        components_registry[typeid(T)].push_back(&component);
    }

    template<typename T> std::vector<Component*> getComponents()
    {
        return components_registry[typeid(T)];
    }

    float delta_time;
    Window *window;
    InputManager *input_manager;
    Camera *active_camera = nullptr;
private:
    Program *program;
    std::unordered_map<std::type_index, std::vector<Component*>> components_registry;
};

} // namespace BronksGL

