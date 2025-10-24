#include "bronks/resource/cubemap.h"

#include <glad/glad.h>
#include <stb_image.h>
#include <stdexcept>

BronksGL::CubeMap &BronksGL::CubeMap::loadFromFiles(const std::string images_paths[6])
{
    unsigned char *img;
    int width, height, channels;
    GLenum format;
    stbi_set_flip_vertically_on_load(true);
    CubeMap *cube_map = new CubeMap();

    for (int i=0; i<6; ++i)
    {
        img = stbi_load(images_paths[i].c_str(), &width, &height, &channels, 0);
        if (!img)
            throw std::runtime_error("Cannot open image \"" + images_paths[i] + "\"");

        if (channels == 1) format = GL_RED;
        else if (channels == 3) format = GL_RGB;
        else if (channels == 4) format = GL_RGBA;
        
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X+i, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, img);
        // glGenerateMipmap(GL_TEXTURE_CUBE_MAP);

        stbi_image_free(img);
    }

    return *cube_map;
}

BronksGL::CubeMap::CubeMap()
{
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_CUBE_MAP, id);

    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

void BronksGL::CubeMap::bind(const int unit) const
{
    glActiveTexture(GL_TEXTURE0+unit);
    glBindTexture(GL_TEXTURE_CUBE_MAP, id);
}

unsigned BronksGL::CubeMap::getId() const
{
    return id;
}
