#pragma once

#include "bronks/core/component.h"
#include "bronks/core/program.h"
#include "bronks/core/window.h"
#include <typeindex>
#include <unordered_map>
#include <vector>

namespace BronksGL
{

class Camera;

class Scene
{
public:
    Scene();

    void run();
    void processInput();
    void update();
    void render();

    void setActiveCamera(Camera &camera);

    template<typename T> void registerComponent(T &component)
    {
        components_registry[typeid(T)].push_back(&component);
    }

    template<typename T> std::vector<T*> getComponents()
    {
        return reinterpret_cast<std::vector<T*>&>(components_registry[std::type_index(typeid(T))]);
    }

    float delta_time;
    Window *window;
private:
    Program *program;
    Camera *active_camera = nullptr;
    std::unordered_map<std::type_index, std::vector<Component*>> components_registry;
};

} // namespace BronksGL

