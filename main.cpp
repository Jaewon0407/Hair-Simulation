#include "Renderer.h"
#include "Window.h"
#include "physics/Solver.h"
#include "physics/Strand.h"

int main() {
    Solver solver;
    Strand hair_strand(Vec3(0,0,0), Vec3(0,-1,0), 50, 0.4);

    int width = 1280;
    int height = 720;
    platform::Window window(width, height);
    render::Renderer renderer(window);

    renderer.setCameraTarget(0.0f, 0.5f, 0.0f);   
    renderer.setCameraDistance(2.0f);

    while (window.isOpen()) 
    {
        solver.step(hair_strand);
        window.pollEvents();
        renderer.beginFrame();
        renderer.drawGrid();
        // renderer.drawPoints(hair_strand.particles.data(), hair_strand.particles.size(), sizeof(Particle));
        renderer.drawLineStrip(hair_strand.particles.data(), hair_strand.particles.size(), sizeof(Particle));
        window.swapBuffers();
    }

    return 0;
}