#include <iostream>
#include <vector>
#include "Renderer.h"
#include "math/Vec3.h"

struct Particle {
    Vec3 curr_pos;
    Vec3 prev_pos;
    Vec3 velocity;
    float mass;
    bool pinned;

    Particle() = default;
    Particle(float x_, float y_, float z_) : curr_pos(x_, y_, z_) {}

    Vec3* data() {
        return &curr_pos;
    }
};

struct Strand {
    std::vector<Particle> particles;
    float rest_length;

    Strand(Vec3 root_position, Vec3 direction, size_t num_particles, float total_length) {
        rest_length = total_length / (num_particles - 1);
        for(size_t i = 0; i < num_particles; i++) {
            Particle particle;
            particle.curr_pos = root_position + (i * rest_length) * direction;
            particle.prev_pos = particle.curr_pos;
            particle.velocity = Vec3(0.0f, 0.0f, 0.0f);
            particle.mass = 1.0f;
            if (i == 0) {
                particle.pinned = true;
            } else {
                particle.pinned = false;
            }
            particles.push_back(particle);
        }
    }
};

class Solver {
public:
    void step(Strand& strand) {
        Vec3 acc = applyForce(strand);
        integrate(strand, acc);
        constraints(strand);
    }

private:
    Vec3 gravityAcc = Vec3(0.0f, -9.81f, 0.0f);
    int dt = 1/60;

    // apply force - work out each particle's acceleration - gravity
    Vec3 applyForce(Strand& strand) {
        // calculate the acceleration of the first particle
        Vec3 gravityForce = strand.particles[0].mass * gravityAcc;
        // totalForce = gravity + wind + drag (to do later)
        Vec3 totalAcc = gravityForce / strand.particles[0].mass;
        return totalAcc;
    }

    void integrate(Strand& strand, Vec3& acc) {
        for (auto& particle : strand.particles) {
            if (particle.pinned) {
                continue;
            }
            Vec3 new_pos = 2 * particle.curr_pos - particle.prev_pos + acc * dt * dt;
            particle.prev_pos = particle.curr_pos;
            particle.curr_pos = new_pos; 
        }
    }

    // solve constraints - pull each neighbouring pair back to rest length
    void constraints(Strand& strand) {
        for (size_t i = 0; i < strand.particles.size()-1; i++) {
            Vec3 b = strand.particles[i+1].curr_pos;
            Vec3 a = strand.particles[i].curr_pos;
            Vec3 delta = b - a;
            
            float distance = length(delta);
            if (distance == 0) {
                continue;
            }

            float error = strand.rest_length - distance;
            
            Vec3 direction = delta / distance;
            Vec3 correction = direction * error / 2;
            
            if (strand.particles[i].pinned && strand.particles[i+1].pinned) {
                continue;
            }

            if (strand.particles[i].pinned) {
                correction = direction * error;
                b += correction;
            } else {
                a -= correction;
                b += correction;
            }

            strand.particles[i+1].curr_pos = b;
            strand.particles[i].curr_pos = a;
        }
    }
};

int main() {
    Solver solver;
    Strand hair_strand(Vec3(0,0,0), Vec3(0,-1,0), 50, 0.8);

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
        renderer.drawPoints(hair_strand.particles.data(), hair_strand.particles.size(), sizeof(Particle));
        renderer.endFrame();
    }

    return 0;
}