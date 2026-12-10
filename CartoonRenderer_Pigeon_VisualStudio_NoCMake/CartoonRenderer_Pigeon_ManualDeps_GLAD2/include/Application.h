#pragma once
#include "Camera.h"
#include "Model.h"
#include "Renderer.h"
#include "Window.h"

class Application {
public:
    Application();
    void run();

private:
    Window window_;
    Camera camera_;
    Model model_;
    Renderer renderer_;
    float lastFrame_ = 0.0f;
    bool firstMouse_ = true;
    bool leftMouseDown_ = false;
    double lastMouseX_ = 0.0, lastMouseY_ = 0.0;

    static Application* instance_;
    static void mouseButtonCallback(GLFWwindow*, int, int, int);
    static void cursorCallback(GLFWwindow*, double, double);
    static void scrollCallback(GLFWwindow*, double, double);
    void onMouseButton(int button, int action);
    void onCursor(double x, double y);
    void onScroll(double y);
};
