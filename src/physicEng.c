#include "particleArray.h"
#include <math.h>
#include <stddef.h>
#include "../include/physicEng.h"
#define G_CONST 6.67430f
#define T_STEP  0.1f
#define SOFTENING 4.0f // Prevents division-by-zero slingshots on close passes

void step(ParticleArr *particles) {
    const size_t n = particles->size;
    struct Particle *data = particles->data;

    // 1. Reset accelerations for this frame
    for (size_t i = 0; i < n; i++) {
        data[i].aceleration[0] = 0.0f;
        data[i].aceleration[1] = 0.0f;
    }

    // 2. Pairwise gravity using symmetry (j > i cuts work in half!)
    for (size_t i = 0; i < n; i++) {
        const float ax = data[i].x;
        const float ay = data[i].y;
        const float amass = data[i].mass;
        float acc_x = 0.0f;
        float acc_y = 0.0f;

        for (size_t j = i + 1; j < n; j++) {
            const float dx = data[j].x - ax;
            const float dy = data[j].y - ay;
            const float dist2 = (dx * dx) + (dy * dy) + SOFTENING;

            // inv_dist3 = 1 / (r^2 * r) = 1 / r^3
            const float inv_dist = 1.0f / sqrtf(dist2);
            const float inv_dist3 = inv_dist * inv_dist * inv_dist;
            const float s = G_CONST * inv_dist3;

            // Apply equal and opposite gravitational acceleration to both A and B
            const float scale_a = s * data[j].mass;
            const float scale_b = s * amass;

            acc_x += dx * scale_a;
            acc_y += dy * scale_a;

            data[j].aceleration[0] -= dx * scale_b;
            data[j].aceleration[1] -= dy * scale_b;
        }

        data[i].aceleration[0] += acc_x;
        data[i].aceleration[1] += acc_y;
    }

    // 3. Integrate velocity and position in a single pass
    for (size_t i = 0; i < n; i++) {
        data[i].speed[0] += data[i].aceleration[0] * T_STEP;
        data[i].speed[1] += data[i].aceleration[1] * T_STEP;
        data[i].x += data[i].speed[0] * T_STEP;
        data[i].y += data[i].speed[1] * T_STEP;
    }
}
