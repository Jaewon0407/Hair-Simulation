#pragma once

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
