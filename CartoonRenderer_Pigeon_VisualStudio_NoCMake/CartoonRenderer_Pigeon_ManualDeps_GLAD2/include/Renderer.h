#pragma once
#include "Camera.h"
#include "Model.h"
#include "Shader.h"

class Renderer {
public:
    Renderer();
    void draw(const Model& model, const Camera& camera, int width, int height);
    void setOutlineEnabled(bool enabled) { outlineEnabled_ = enabled; }
    void setLevels(int levels) { levels_ = levels; }

private:
    Shader toonShader_;
    Shader outlineShader_;
    bool outlineEnabled_ = true;
    int levels_ = 4;
};
