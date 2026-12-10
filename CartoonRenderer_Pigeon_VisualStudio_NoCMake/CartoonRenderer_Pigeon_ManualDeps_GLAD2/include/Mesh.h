#pragma once
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <vector>

struct Vertex {
    glm::vec3 position{};
    glm::vec3 normal{};
    glm::vec2 uv{};
};

class Mesh {
public:
    Mesh(const std::vector<Vertex>& vertices,
         const std::vector<unsigned int>& indices,
         GLuint textureId,
         const glm::vec3& diffuseColor);
    ~Mesh();
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;

    void draw() const;
    GLuint textureId() const { return textureId_; }
    glm::vec3 diffuseColor() const { return diffuseColor_; }

private:
    GLuint vao_ = 0, vbo_ = 0, ebo_ = 0;
    GLsizei indexCount_ = 0;
    GLuint textureId_ = 0;
    glm::vec3 diffuseColor_{1.0f};
};
