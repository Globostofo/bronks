#pragma once

#include <string>

namespace BronksGL
{

class Texture
{
public:
    static Texture & loadFromFile(const std::string &image_path, const unsigned short format);

    Texture();

    void bind(const int unit) const;

    unsigned getId() const;

private:
    unsigned id;
};

} // namespace BronksGL
