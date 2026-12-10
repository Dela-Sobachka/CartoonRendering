#pragma once
#include <glm/glm.hpp>

class Camera {
public:
    Camera();
    glm::mat4 viewMatrix() const;
    glm::mat4 projectionMatrix(float aspect) const;
    void processKeyboard(int key, float deltaTime);
    void processMouse(float xOffset, float yOffset);
    void processScroll(float yOffset);
    glm::vec3 position() const { return position_; }

private:
    void updateVectors();
    glm::vec3 position_{0.0f, 0.0f, 4.0f};
    glm::vec3 front_{0.0f, 0.0f, -1.0f};
    glm::vec3 up_{0.0f, 1.0f, 0.0f};
    float yaw_ = -90.0f;
    float pitch_ = 0.0f;
    float fov_ = 45.0f;
    float speed_ = 2.5f;
};
