#include "Renderer.h"
#include "physics/Solver.h"
#include "physics/Strand.h"

int main() {
    Solver solver;
    Strand hair_strand(Vec3(0,0,0), Vec3(0,-1,0), 50, 0.4);

    int width = 1280;
    int height = 720;
    render::Renderer renderer(width, height);

    renderer.setCameraTarget(0.0f, 0.5f, 0.0f);   
    renderer.setCameraDistance(2.0f);

    while (renderer.isOpen()) 
    {
        solver.step(hair_strand);
        renderer.beginFrame();
        renderer.drawGrid();
        // renderer.drawPoints(hair_strand.particles.data(), hair_strand.particles.size(), sizeof(Particle));
        renderer.drawLineStrip(hair_strand.particles.data(), hair_strand.particles.size(), sizeof(Particle));
        renderer.endFrame();
    }

    return 0;
}