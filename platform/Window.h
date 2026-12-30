#pragma once

struct GLFWwindow;

namespace platform {

// Owns the OS window, the OpenGL context and keyboard/mouse input.
// Create it before anything that calls OpenGL, and destroy it last.
class Window {
public:
    Window(int width, int height, const char* title = "Hair Simulation");
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool isOpen() const;

    // Call once per frame: pollEvents before drawing, swapBuffers after.
    void pollEvents();
    void swapBuffers();

    int framebufferWidth() const { return fbWidth_; }
    int framebufferHeight() const { return fbHeight_; }
    float pixelScale() const { return pixelScale_; }  // framebuffer px per window px (2 on Retina)

    // Input gathered by the last pollEvents call.
    float dragX() const { return dragX_; }  // pixels moved with the left button held
    float dragY() const { return dragY_; }
    float scroll() const { return scroll_; }

    bool isKeyDown(int glfwKey) const;
    double time() const;  // seconds since start

private:
    void updateFramebufferSize();

    static void cursorPosCallback(GLFWwindow* w, double x, double y);
    static void scrollCallback(GLFWwindow* w, double dx, double dy);
    static void keyCallback(GLFWwindow* w, int key, int scancode, int action, int mods);

    GLFWwindow* window_ = nullptr;
    int fbWidth_ = 0;
    int fbHeight_ = 0;
    float pixelScale_ = 1.0f;

    float dragX_ = 0.0f;
    float dragY_ = 0.0f;
    float scroll_ = 0.0f;
    double lastX_ = 0.0;
    double lastY_ = 0.0;
    bool haveLastCursor_ = false;
};

}  // namespace platform
