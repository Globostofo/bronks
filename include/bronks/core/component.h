#pragma once

namespace BronksGL
{

class Object;

class Component
{
public:
    virtual ~Component() = default;

    Object &getObject() const;
    void setObject(Object &object);

    bool isEnabled() const;
    void setEnabled(const bool enabled);

private:
    Object *object = nullptr;
    bool enabled = true;
};

} // namespace BronksGL

