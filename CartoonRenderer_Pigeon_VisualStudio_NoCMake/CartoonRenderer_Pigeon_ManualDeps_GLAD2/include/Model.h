#pragma once
#include "Mesh.h"
#include <memory>
#include "Texture.h"
#include <string>
#include <vector>

class Model {
public:
    explicit Model(const std::string& objPath);
    void draw() const;
    const std::vector<std::unique_ptr<Mesh>>& meshes() const { return meshes_; }

private:
    std::vector<std::unique_ptr<Mesh>> meshes_;
    std::vector<std::unique_ptr<Texture>> textures_;
};
