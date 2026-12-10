#include "Camera.h"
#include <GLFW/glfw3.h>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>

Camera::Camera() { updateVectors(); }
glm::mat4 Camera::viewMatrix() const { return glm::lookAt(position_, position_ + front_, up_); }
glm::mat4 Camera::projectionMatrix(float aspect) const {
    return glm::perspective(glm::radians(fov_), aspect, 0.1f, 100.0f);
}
void Camera::processKeyboard(int key, float dt) {
    float velocity = speed_ * dt;
    if (key == GLFW_KEY_W) position_ += front_ * velocity;
    if (key == GLFW_KEY_S) position_ -= front_ * velocity;
    if (key == GLFW_KEY_A) position_ -= glm::normalize(glm::cross(front_, up_)) * velocity;
    if (key == GLFW_KEY_D) position_ += glm::normalize(glm::cross(front_, up_)) * velocity;
}
void Camera::processMouse(float xOffset, float yOffset) {
    const float sensitivity = 0.12f;
    yaw_ += xOffset * sensitivity;
    pitch_ = std::clamp(pitch_ + yOffset * sensitivity, -89.0f, 89.0f);
    updateVectors();
}
void Camera::processScroll(float yOffset) {
    fov_ = std::clamp(fov_ - static_cast<float>(yOffset), 20.0f, 65.0f);
}
void Camera::updateVectors() {
    glm::vec3 direction;
    direction.x = std::cos(glm::radians(yaw_)) * std::cos(glm::radians(pitch_));
    direction.y = std::sin(glm::radians(pitch_));
    direction.z = std::sin(glm::radians(yaw_)) * std::cos(glm::radians(pitch_));
    front_ = glm::normalize(direction);
}
