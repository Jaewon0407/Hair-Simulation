#include "Solver.h"

#include <cmath>
#include <cstddef>

void Solver::step(Strand& strand) {
    Vec3 acc = applyForce(strand);
    integrate(strand, acc);
    for (int i = 0; i < 5; i++) {
        constraints(strand);
    }
    t += dt;
}

Vec3 Solver::applyForce(Strand& strand) {
    Vec3 gravityForce = strand.particles[0].mass * gravityAcc;

    // constant Vec3 pointing sideways added to every particle
    float strength = baseStrength + amplitude * std::sin(frequency * t);
    Vec3 windForce = windDir * strength;

    Vec3 totalAcc = (gravityForce + windForce) / strand.particles[0].mass;
    return totalAcc;
}

void Solver::integrate(Strand& strand, Vec3& acc) {
    for (auto& particle : strand.particles) {
        if (particle.pinned) {
            continue;
        }
        Vec3 new_pos = 2 * particle.curr_pos - particle.prev_pos + acc * dt * dt;
        particle.prev_pos = particle.curr_pos;
        particle.curr_pos = new_pos;
    }
}

void Solver::constraints(Strand& strand) {
    for (std::size_t i = 0; i < strand.particles.size()-1; i++) {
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
