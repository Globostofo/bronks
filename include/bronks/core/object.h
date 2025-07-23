#pragma once

#include "bronks/core/scene.h"
#include <stdexcept>
#include <string>
#include <typeindex>
#include <unordered_map>
#include <vector>

namespace BronksGL
{

class Component;
class Node;
    
class Object
{
public:
    Object(Scene &scene);

    Node &getNode();

    template<typename T> T &getComponent()
    {
        auto it = components.find(typeid(T));
        if (it != components.end())
            return *(T*) it->second;
        throw std::runtime_error(std::string("Object has no component of type ") + typeid(T).name());
    }

    template<typename T> void addComponent(T &component)
    {
        components[typeid(component)] = &component;
        component.setObject(*this);
        scene->registerComponent(component);
    }

private:
    Scene *scene;
    Node *node;
    std::unordered_map<std::type_index, Component *> components;
};

} // namespace BronksGL

