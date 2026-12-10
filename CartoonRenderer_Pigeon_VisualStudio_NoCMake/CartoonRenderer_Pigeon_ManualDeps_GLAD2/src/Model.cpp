#include "Model.h"
#include "Texture.h"
#include <glm/geometric.hpp>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <unordered_map>
#include <tuple>
#include <stdexcept>

namespace {
    struct Material { glm::vec3 kd{ 1.0f }; std::string map; };
    struct Index { int p = 0, t = 0, n = 0; bool operator==(const Index& o) const { return p == o.p && t == o.t && n == o.n; } };
    struct IndexHash {
        size_t operator()(const Index& i) const {
            size_t h = std::hash<int>{}(i.p);
            h ^= std::hash<int>{}(i.t) + 0x9e3779b9 + (h << 6) + (h >> 2);
            h ^= std::hash<int>{}(i.n) + 0x9e3779b9 + (h << 6) + (h >> 2);
            return h;
        }
    };

    struct Vec3Key {
        int x, y, z;
        bool operator==(const Vec3Key& o) const { return x == o.x && y == o.y && z == o.z; }
    };
    struct Vec3KeyHash {
        size_t operator()(const Vec3Key& k) const {
            size_t h = std::hash<int>{}(k.x);
            h ^= std::hash<int>{}(k.y) + 0x9e3779b9 + (h << 6) + (h >> 2);
            h ^= std::hash<int>{}(k.z) + 0x9e3779b9 + (h << 6) + (h >> 2);
            return h;
        }
    };
    Vec3Key makePosKey(const glm::vec3& p) {
        return {
            static_cast<int>(std::llround(p.x * 100000.0f)),
            static_cast<int>(std::llround(p.y * 100000.0f)),
            static_cast<int>(std::llround(p.z * 100000.0f))
        };
    }

    int resolveIndex(int index, size_t count) {
        if (index > 0) return index - 1;
        if (index < 0) return static_cast<int>(count) + index;
        return -1;
    }
    Index parseFaceIndex(const std::string& token, size_t pc, size_t tc, size_t nc) {
        Index result;
        std::stringstream ss(token);
        std::string part;
        if (std::getline(ss, part, '/')) result.p = resolveIndex(std::stoi(part), pc);
        if (std::getline(ss, part, '/')) if (!part.empty()) result.t = resolveIndex(std::stoi(part), tc);
        if (std::getline(ss, part, '/')) if (!part.empty()) result.n = resolveIndex(std::stoi(part), nc);
        return result;
    }
}

Model::Model(const std::string& objPath) {
    namespace fs = std::filesystem;
    const fs::path filePath = fs::absolute(objPath);
    std::ifstream file(filePath);
    if (!file) throw std::runtime_error("Не удалось открыть OBJ: " + filePath.string());

    std::vector<glm::vec3> positions, normals;
    std::vector<glm::vec2> texcoords;
    std::unordered_map<std::string, Material> materials;
    std::unordered_map<std::string, GLuint> textureCache;

    auto loadMtl = [&](const fs::path& mtlPath) {
        std::ifstream mtl(mtlPath);
        if (!mtl) { std::cerr << "Не удалось открыть MTL: " << mtlPath << "\n"; return; }
        std::string line, current;
        while (std::getline(mtl, line)) {
            std::istringstream ss(line);
            std::string tag; ss >> tag;
            if (tag == "newmtl") { ss >> current; materials[current] = Material{}; }
            else if (tag == "Kd" && !current.empty()) ss >> materials[current].kd.r >> materials[current].kd.g >> materials[current].kd.b;
            else if (tag == "map_Kd" && !current.empty()) { std::getline(ss >> std::ws, materials[current].map); }
        }
        };

    struct RawSubMesh {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::unordered_map<Index, unsigned int, IndexHash> unique;
        std::string material;
    };
    std::vector<RawSubMesh> subMeshes;
    RawSubMesh builder;

    // Накопитель сглаженных нормалей по пространственным координатам вершины
    std::unordered_map<Vec3Key, glm::vec3, Vec3KeyHash> smoothNormals;

    auto flush = [&]() {
        if (builder.indices.empty()) return;
        subMeshes.push_back(std::move(builder));
        builder = RawSubMesh{};
        };

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string tag; ss >> tag;
        if (tag == "v") { glm::vec3 v; ss >> v.x >> v.y >> v.z; positions.push_back(v); }
        else if (tag == "vn") { glm::vec3 n; ss >> n.x >> n.y >> n.z; normals.push_back(glm::normalize(n)); }
        else if (tag == "vt") { glm::vec2 uv; ss >> uv.x >> uv.y; texcoords.push_back(uv); }
        else if (tag == "mtllib") { std::string name; ss >> name; loadMtl(filePath.parent_path() / name); }
        else if (tag == "usemtl") { flush(); ss >> builder.material; }
        else if (tag == "f") {
            std::vector<Index> face;
            std::string token;
            while (ss >> token) face.push_back(parseFaceIndex(token, positions.size(), texcoords.size(), normals.size()));
            if (face.size() < 3) continue;
            for (size_t tri = 1; tri + 1 < face.size(); ++tri) {
                Index triIndices[3] = { face[0], face[tri], face[tri + 1] };
                glm::vec3 p[3];
                for (int k = 0;k < 3;++k) p[k] = positions.at(static_cast<size_t>(triIndices[k].p));
                glm::vec3 crossProd = glm::cross(p[1] - p[0], p[2] - p[0]);
                float len = glm::length(crossProd);
                glm::vec3 generatedNormal = (len > 1e-8f) ? (crossProd / len) : glm::vec3(0.0f, 1.0f, 0.0f);

                for (int k = 0;k < 3;++k) {
                    const Index idx = triIndices[k];
                    glm::vec3 n = (idx.n >= 0 && static_cast<size_t>(idx.n) < normals.size()) ? normals[idx.n] : generatedNormal;
                    smoothNormals[makePosKey(p[k])] += n;

                    auto it = builder.unique.find(idx);
                    if (it == builder.unique.end()) {
                        Vertex v;
                        v.position = p[k];
                        v.normal = n;
                        v.uv = (idx.t >= 0 && static_cast<size_t>(idx.t) < texcoords.size()) ? texcoords[idx.t] : glm::vec2(0.0f);
                        unsigned int newIndex = static_cast<unsigned int>(builder.vertices.size());
                        builder.vertices.push_back(v);
                        builder.unique[idx] = newIndex;
                        builder.indices.push_back(newIndex);
                    }
                    else builder.indices.push_back(it->second);
                }
            }
        }
    }
    flush();

    for (auto& sm : subMeshes) {
        for (auto& v : sm.vertices) {
            auto it = smoothNormals.find(makePosKey(v.position));
            if (it != smoothNormals.end() && glm::length(it->second) > 1e-6f) {
                v.normal = glm::normalize(it->second);
            }
        }

        Material mat;
        if (materials.count(sm.material)) mat = materials[sm.material];
        GLuint textureId = 0;
        if (!mat.map.empty()) {
            fs::path texPath = filePath.parent_path() / mat.map;
            const std::string key = texPath.lexically_normal().string();
            if (!textureCache.count(key)) {
                auto texture = std::make_unique<Texture>(key);
                textureCache[key] = static_cast<GLuint>(textures_.size() + 1);
                textures_.push_back(std::move(texture));
            }
            const GLuint slot = textureCache[key];
            textureId = (slot > 0 && slot <= textures_.size()) ? textures_[slot - 1]->id() : 0;
        }
        meshes_.push_back(std::make_unique<Mesh>(sm.vertices, sm.indices, textureId, mat.kd));
    }

    if (meshes_.empty()) throw std::runtime_error("В OBJ не найдена геометрия (f): " + filePath.string());
}

void Model::draw() const { for (const auto& mesh : meshes_) mesh->draw(); }