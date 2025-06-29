#pragma once

#include <string>

namespace BronksGL
{

class Texture
{
public:
    Texture(const std::string &image_path, const unsigned short format);

    unsigned get_id() const;

private:
    unsigned id;
};

} // namespace BronksGL
