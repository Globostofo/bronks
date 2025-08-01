#pragma once

#include <string>

namespace BronksGL
{

class Texture
{
public:
    Texture(const std::string &image_path, const unsigned short format, const int unit);

    void bind() const;

    unsigned getId() const;
    int getUnit() const;

private:
    unsigned id;
    int unit;
};

} // namespace BronksGL
