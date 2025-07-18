#pragma once

#include <string>

namespace BronksGL
{

class Texture
{
public:
    Texture(const std::string &image_path, const unsigned short format, const unsigned short unit);

    void bind() const;

    unsigned get_id() const;

private:
    unsigned id;
    unsigned short unit;
};

} // namespace BronksGL
