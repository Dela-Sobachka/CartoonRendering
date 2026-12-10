#include "Renderer.h"
#include <glm/gtc/matrix_transform.hpp>

Renderer::Renderer()
    : toonShader_("shaders/toon.vert", "shaders/toon.frag"),
    outlineShader_("shaders/outline.vert", "shaders/outline.frag") {
}

void Renderer::draw(const Model& model, const Camera& camera, int width, int height) {
    if (width <= 0 || height <= 0) return;
    const glm::mat4 modelMatrix(1.0f);
    const glm::mat4 view = camera.viewMatrix();
    const glm::mat4 projection = camera.projectionMatrix(static_cast<float>(width) / static_cast<float>(height));

    if (outlineEnabled_) {
        glEnable(GL_CULL_FACE);
        glCullFace(GL_FRONT);
        outlineShader_.use();
        outlineShader_.setMat4("model", modelMatrix);
        outlineShader_.setMat4("view", view);
        outlineShader_.setMat4("projection", projection);
        outlineShader_.setFloat("outlineWidth", 0.008f);
        model.draw();
        glCullFace(GL_BACK);
    }

    toonShader_.use();
    toonShader_.setMat4("model", modelMatrix);
    toonShader_.setMat4("view", view);
    toonShader_.setMat4("projection", projection);
    toonShader_.setVec3("lightDirection", glm::normalize(glm::vec3(-0.5f, -1.0f, -0.3f)));
    toonShader_.setVec3("lightColor", glm::vec3(1.0f));
    toonShader_.setVec3("ambientColor", glm::vec3(0.32f));
    toonShader_.setVec3("viewPos", camera.position());
    toonShader_.setInt("levels", levels_);
    toonShader_.setInt("diffuseTexture", 0);

    for (const auto& mesh : model.meshes()) {
        toonShader_.setVec3("materialColor", mesh->diffuseColor());
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, mesh->textureId());
        toonShader_.setBool("hasTexture", mesh->textureId() != 0);
        mesh->draw();
    }
}