#pragma once

#include <cstddef>
#include <vector>

#include "Particle.h"

// One hair: a chain of particles, with the first one (the root) pinned.
struct Strand {
    std::vector<Particle> particles;
    float rest_length;

    Strand(Vec3 root_position, Vec3 direction, std::size_t num_particles, float total_length);
};
