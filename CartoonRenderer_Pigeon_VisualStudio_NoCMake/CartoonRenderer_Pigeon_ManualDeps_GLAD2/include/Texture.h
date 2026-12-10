#pragma once
#include <glad/gl.h>
#include <string>

class Texture {
public:
    explicit Texture(const std::string& path);
    ~Texture();
    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    void bind(unsigned int unit = 0) const;
    bool valid() const { return id_ != 0; }
    GLuint id() const { return id_; }

private:
    GLuint id_ = 0;
};
