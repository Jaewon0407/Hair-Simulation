#pragma once

#include <cstddef>

namespace platform {
class Window;
}

namespace render {

struct Color {
    float r, g, b;
};

// Draws into a window it does not own. The window must outlive the renderer.
class Renderer {
public:
    explicit Renderer(const platform::Window& window);
    ~Renderer();

    Renderer(const Renderer&) = delete;
    Renderer& operator=(const Renderer&) = delete;

    // Clears the screen and updates the camera. Call once per frame, before any draw*.
    void beginFrame();

    void drawPoints(const void* firstPosition, std::size_t count, std::size_t strideBytes,
                    Color color = {0.95f, 0.75f, 0.35f}, float sizePixels = 6.0f);

    // Connects consecutive positions with lines (one call per strand).
    void drawLineStrip(const void* firstPosition, std::size_t count, std::size_t strideBytes,
                       Color color = {0.6f, 0.45f, 0.25f});

    // Reference grid on the y = 0 plane.
    void drawGrid(float halfSize = 1.0f, int divisions = 20,
                  Color color = {0.25f, 0.25f, 0.28f});

    // Camera orbits around `target` at `distance`. Left-drag orbits, scroll zooms.
    void setCameraTarget(float x, float y, float z);
    void setCameraDistance(float distance);

private:
    void draw(unsigned mode, const void* data, std::size_t count, std::size_t strideBytes,
              Color color, float pointSize, bool roundPoints);

    void updateCamera();

    const platform::Window& window_;
    unsigned program_ = 0;
    unsigned vao_ = 0;
    unsigned vbo_ = 0;
    int uViewProj_ = -1;
    int uColor_ = -1;
    int uPointSize_ = -1;
    int uRoundPoints_ = -1;

    float viewProj_[16] = {};

    float target_[3] = {0.0f, 0.0f, 0.0f};
    float distance_ = 2.0f;
    float yaw_ = 0.6f;     // radians
    float pitch_ = 0.35f;  // radians
};

}  // namespace render
