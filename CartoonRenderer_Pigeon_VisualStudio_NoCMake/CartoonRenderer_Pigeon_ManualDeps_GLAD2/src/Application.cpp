#include "Application.h"
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <stdexcept>

Application* Application::instance_ = nullptr;
namespace { bool outlineState = true; }

Application::Application()
    : window_(1280, 800, "Cartoon / Cel Shading Renderer"),
      model_("assets/model/model.obj") {
    instance_ = this;
    glfwSetWindowUserPointer(window_.native(), this);
    glfwSetMouseButtonCallback(window_.native(), mouseButtonCallback);
    glfwSetCursorPosCallback(window_.native(), cursorCallback);
    glfwSetScrollCallback(window_.native(), scrollCallback);
    std::cout << "Controls: LMB + mouse - orbit, wheel - zoom, WASD - move, O - outline, 1/2/3 - toon levels, ESC - exit\n";
}
void Application::mouseButtonCallback(GLFWwindow* w, int button, int action, int) {
    auto* app = static_cast<Application*>(glfwGetWindowUserPointer(w));
    if (app) app->onMouseButton(button, action);
}
void Application::cursorCallback(GLFWwindow* w, double x, double y) {
    auto* app = static_cast<Application*>(glfwGetWindowUserPointer(w));
    if (app) app->onCursor(x, y);
}
void Application::scrollCallback(GLFWwindow* w, double, double y) {
    auto* app = static_cast<Application*>(glfwGetWindowUserPointer(w));
    if (app) app->onScroll(y);
}
void Application::onMouseButton(int button, int action) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) leftMouseDown_ = (action == GLFW_PRESS);
}
void Application::onCursor(double x, double y) {
    if (firstMouse_) { lastMouseX_ = x; lastMouseY_ = y; firstMouse_ = false; }
    float dx = static_cast<float>(x - lastMouseX_);
    float dy = static_cast<float>(lastMouseY_ - y);
    lastMouseX_ = x; lastMouseY_ = y;
    if (leftMouseDown_) camera_.processMouse(dx, dy);
}
void Application::onScroll(double y) { camera_.processScroll(static_cast<float>(y)); }

void Application::run() {
    while (!window_.shouldClose()) {
        float current = static_cast<float>(glfwGetTime());
        float deltaTime = current - lastFrame_;
        lastFrame_ = current;

        GLFWwindow* native = window_.native();
        if (glfwGetKey(native, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(native, true);
        for (int key : {GLFW_KEY_W, GLFW_KEY_A, GLFW_KEY_S, GLFW_KEY_D})
            if (glfwGetKey(native, key) == GLFW_PRESS) camera_.processKeyboard(key, deltaTime);

        static bool oWasDown = false;
        bool oDown = glfwGetKey(native, GLFW_KEY_O) == GLFW_PRESS;
        if (oDown && !oWasDown) { outlineState = !outlineState; renderer_.setOutlineEnabled(outlineState); }
        oWasDown = oDown;

        static bool oneWasDown=false, twoWasDown=false, threeWasDown=false;
        bool one=glfwGetKey(native,GLFW_KEY_1)==GLFW_PRESS;
        bool two=glfwGetKey(native,GLFW_KEY_2)==GLFW_PRESS;
        bool three=glfwGetKey(native,GLFW_KEY_3)==GLFW_PRESS;
        if(one && !oneWasDown) renderer_.setLevels(3);
        if(two && !twoWasDown) renderer_.setLevels(4);
        if(three && !threeWasDown) renderer_.setLevels(5);
        oneWasDown=one; twoWasDown=two; threeWasDown=three;

        int width=0,height=0;
        glfwGetFramebufferSize(native,&width,&height);
        glViewport(0,0,width,height);
        glClearColor(0.12f,0.14f,0.18f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        renderer_.draw(model_,camera_,width,height);
        window_.swapBuffers();
        window_.pollEvents();
    }
}
