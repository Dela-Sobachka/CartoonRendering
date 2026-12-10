#include "Texture.h"
#include <iostream>

// stb_image is optional for the supplied pigeon model: its MTL file uses Kd
// material colors and does not reference image textures. Add stb_image.h to
// external/stb to enable image texture loading for other models.
#if __has_include(<stb_image.h>)
    #define STB_IMAGE_IMPLEMENTATION
    #include <stb_image.h>
    #define CARTOON_HAS_STB_IMAGE 1
#else
    #define CARTOON_HAS_STB_IMAGE 0
#endif

Texture::Texture(const std::string& path) {
#if CARTOON_HAS_STB_IMAGE
    stbi_set_flip_vertically_on_load(true);
    int width = 0, height = 0, channels = 0;
    unsigned char* pixels = stbi_load(path.c_str(), &width, &height, &channels, 0);
    if (!pixels) {
        std::cerr << "Warning: could not load texture " << path
                  << ": " << stbi_failure_reason() << "\n";
        return;
    }

    GLenum format = GL_RGB;
    switch (channels) {
        case 1: format = GL_RED; break;
        case 2: format = GL_RG; break;
        case 3: format = GL_RGB; break;
        case 4: format = GL_RGBA; break;
        default:
            std::cerr << "Unsupported texture channel count: " << channels << "\n";
            stbi_image_free(pixels);
            return;
    }

    glGenTextures(1, &id_);
    glBindTexture(GL_TEXTURE_2D, id_);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, static_cast<GLint>(format), width, height, 0,
                 format, GL_UNSIGNED_BYTE, pixels);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glBindTexture(GL_TEXTURE_2D, 0);
    stbi_image_free(pixels);
#else
    std::cerr << "Texture skipped (stb_image.h is not installed): " << path << "\n";
#endif
}

Texture::~Texture() {
    if (id_) glDeleteTextures(1, &id_);
}

void Texture::bind(unsigned int unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, id_);
}
