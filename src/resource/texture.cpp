#include "bronks/resource/texture.h"

#include <glad/glad.h>
#include <stb_image.h>
#include <stdexcept>

BronksGL::Texture::Texture(const std::string &image_path, const unsigned short format, const int unit)
{
    this->unit = unit;

    int width, height, channels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char *img = stbi_load(image_path.c_str(), &width, &height, &channels, 0);
    if (!img)
        throw std::runtime_error("Cannot open image \"" + image_path + "\"");

    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, img);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(img);
}

void BronksGL::Texture::bind() const
{
    glActiveTexture(GL_TEXTURE0+unit);
    glBindTexture(GL_TEXTURE_2D, id);
}

unsigned BronksGL::Texture::getId() const
{
    return id;
}

int BronksGL::Texture::getUnit() const
{
    return unit;
}
