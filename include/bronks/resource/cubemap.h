#pragma once

#include <string>

namespace BronksGL
{

class CubeMap
{
public:
    static CubeMap &loadFromFiles(const std::string images_paths[6]);

    CubeMap();

    void bind(const int unit) const;

    unsigned getId() const;

private:
    unsigned id;
};

} // namespace BronksGL
