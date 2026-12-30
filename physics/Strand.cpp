#include "Strand.h"

Strand::Strand(Vec3 root_position, Vec3 direction, std::size_t num_particles, float total_length) {
    rest_length = total_length / (num_particles - 1);
    for (std::size_t i = 0; i < num_particles; i++) {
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
