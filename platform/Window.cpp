#include "Window.h"

#include <glad/gl.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <cstdio>
#include <stdexcept>

namespace platform {
namespace {

void glfwErrorCallback(int code, const char* description) {
    std::fprintf(stderr, "GLFW error %d: %s\n", code, description);
}

}  // namespace

Window::Window(int width, int height, const char* title) {
    glfwSetErrorCallback(glfwErrorCallback);
    if (!glfwInit()) throw std::runtime_error("glfwInit failed");

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);  // required on macOS
    glfwWindowHint(GLFW_SAMPLES, 4);

    window_ = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if (!window_) {
        glfwTerminate();
        throw std::runtime_error("glfwCreateWindow failed");
    }
    glfwMakeContextCurrent(window_);
    glfwSwapInterval(1);  // vsync

    if (!gladLoadGL(glfwGetProcAddress)) {
        glfwDestroyWindow(window_);
        glfwTerminate();
        throw std::runtime_error("gladLoadGL failed");
    }

    glfwSetWindowUserPointer(window_, this);
    glfwSetCursorPosCallback(window_, cursorPosCallback);
    glfwSetScrollCallback(window_, scrollCallback);
    glfwSetKeyCallback(window_, keyCallback);

    updateFramebufferSize();
}

Window::~Window() {
    glfwDestroyWindow(window_);
    glfwTerminate();
}

bool Window::isOpen() const { return !glfwWindowShouldClose(window_); }

void Window::pollEvents() {
    dragX_ = 0.0f;
    dragY_ = 0.0f;
    scroll_ = 0.0f;
    glfwPollEvents();  // runs the callbacks below
    updateFramebufferSize();
}

void Window::swapBuffers() { glfwSwapBuffers(window_); }

bool Window::isKeyDown(int glfwKey) const { return glfwGetKey(window_, glfwKey) == GLFW_PRESS; }

double Window::time() const { return glfwGetTime(); }

void Window::updateFramebufferSize() {
    int winW = 0, winH = 0;
    glfwGetFramebufferSize(window_, &fbWidth_, &fbHeight_);
    glfwGetWindowSize(window_, &winW, &winH);
    pixelScale_ = winW > 0 ? static_cast<float>(fbWidth_) / static_cast<float>(winW) : 1.0f;
}

// ---- Input callbacks --------------------------------------------------------
void Window::cursorPosCallback(GLFWwindow* w, double x, double y) {
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(w));
    if (self->haveLastCursor_ && glfwGetMouseButton(w, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
        self->dragX_ += static_cast<float>(x - self->lastX_);
        self->dragY_ += static_cast<float>(y - self->lastY_);
    }
    self->lastX_ = x;
    self->lastY_ = y;
    self->haveLastCursor_ = true;
}

void Window::scrollCallback(GLFWwindow* w, double /*dx*/, double dy) {
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(w));
    self->scroll_ += static_cast<float>(dy);
}

void Window::keyCallback(GLFWwindow* w, int key, int /*scancode*/, int action, int /*mods*/) {
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) glfwSetWindowShouldClose(w, GLFW_TRUE);
}

}  // namespace platform
