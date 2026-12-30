#pragma once

#include "Strand.h"

// Moves a strand forward in time: forces -> integrate -> constraints.
class Solver {
public:
    void step(Strand& strand);

private:
    Vec3 gravityAcc = Vec3(0.0f, -9.81f, 0.0f);
    Vec3 windDir = Vec3(1.0f, 0.0f, 0.0f);
    float t = 0.0f;
    float dt = 1.0f / 60.0f;
    float amplitude = 0.4f;
    float frequency = 1.0f;
    float baseStrength = 5.0f;

    Vec3 applyForce(Strand& strand);
    void integrate(Strand& strand, Vec3& acc);

    // solve constraints - pull each neighbouring pair back to rest length
    void constraints(Strand& strand);
};
