#pragma once

#include <vector>

namespace BronksGL
{

class Mesh
{
public:
    static const Mesh &rectangle();
    static const Mesh &cube();

    Mesh(const std::vector<float> vertices, const std::vector<unsigned> indexes);

    void draw() const;

private:
    unsigned vao, ebo, vbo;
    unsigned idx_nb;
};

} // namespace BronksGL
