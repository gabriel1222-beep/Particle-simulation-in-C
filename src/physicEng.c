#include "../include/physicEng.h"
#include "particle.h"
#include "particleArray.h"
#include <SDL_config.h>
#include <SDL_image.h>
#include <SDL_shape.h>
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#define G_CONST 6.67430f
#define T_STEP 0.1f
#define SOFTENING 4.0f // Prevents division-by-zero slingshots on close passes
static inline float distance(struct Particle *A, struct Particle *B) {
    const float dx = B->x - A->x;
    const float dy = B->y - A->y;
    return sqrtf((dx * dx) + (dy * dy) + SOFTENING) - A->radius - B->radius;
}
static void printErr(const char *str, const char *SDL_error) {
    printf("[\x1b[91mERROR\x1b[0m]: %s -> %s", str, SDL_error);
    fflush(stderr);
}
static bool divided = false;
#define N_SCREEN_DIVISIONS 1000
typedef struct {
    float xbegins[N_SCREEN_DIVISIONS];
    float xends[N_SCREEN_DIVISIONS];
} Divisions_t;
static Divisions_t divs;
Divisions_t *subdivideX() {
    SDL_DisplayMode mode;
    if (SDL_GetDesktopDisplayMode(0, &mode) != 0) {
        printErr("Failed to get window dimensions", SDL_GetError());
        exit(EXIT_FAILURE);
    }
    const float divisions = (float)mode.w / N_SCREEN_DIVISIONS;
    float n = 0;
    for (size_t i = 0; i < N_SCREEN_DIVISIONS; i++, n++) {
        divs.xbegins[i] = n * divisions;
        divs.xends[i] = (n + 1.0f) * divisions;
    }
    divided = true;
    return &divs;
}
ParticlePtrArr ptrs;
void getParticlesInsideSlice(const ParticleArr *arr, const int division_i_begin, const int division_i_end) {
    ParticlePtrArr_free(&ptrs);
    ptrs = (ParticlePtrArr){0};
    ParticlePtrArr_reserve(&ptrs,  100);
    for (size_t i = 0; i < arr->size; i++) {
        if (arr->data[i].x >= division_i_begin && arr->data[i].x <= division_i_end) {
            ParticlePtrArr_push(&ptrs, &arr->data[i]);
        }
    }
}
bool ParticleArr_remove_by_ptr(ParticleArr *arr, struct Particle *ptr)
{

    for (size_t i = 0; i < arr->size; i++) {
        if (&arr->data[i] == ptr) {
            ParticleArr_remove_unordered(arr,i , NULL);
            return true;
        }
    }

    return false;
}

void step(ParticleArr *particles) {
    size_t n = particles->size;
    struct Particle *data = particles->data;
    // 1. Reset accelerations for this frame
    for (size_t i = 0; i < n; i++) {
        data[i].acceleration[0] = 0;
        data[i].acceleration[1] = 0;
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
            const float scale_b = -s * amass;

            acc_x += dx * scale_a;
            acc_y += dy * scale_a;

            data[i].acceleration[0] -= dx * scale_b;
            data[i].acceleration[1] -= dy * scale_b;
        }

        data[i].acceleration[0] += acc_x;
        data[i].acceleration[1] += acc_y;
    }

    // 3. Integrate velocity and position in a single pass
    for (size_t i = 0; i < n; i++) {
        data[i].speed[0] += data[i].acceleration[0] * T_STEP;
        data[i].speed[1] += data[i].acceleration[1] * T_STEP;
        data[i].x += data[i].speed[0] * T_STEP;
        data[i].y += data[i].speed[1] * T_STEP;
    }
    if (!divided) {
        subdivideX();
    }
    for (size_t n = 0; n < N_SCREEN_DIVISIONS; n++) {
        getParticlesInsideSlice(particles, divs.xbegins[n], divs.xends[n]);
        if(ptrs.size < 2){
            continue;
        }
        for (size_t i = 0; i < ptrs.size; i++) {
            struct Particle *const a = ptrs.data[i];
            for (size_t j = 0; j < ptrs.size; j++) {
                if (j == i) continue;
                const float dist = distance(ptrs.data[i], ptrs.data[j]);
                if (dist > 1) continue;
                struct Particle *const b = ptrs.data[j];

                const float total_mass = a->mass + b->mass;
                const float merged_vx = (a->mass * a->speed[0] + b->mass * b->speed[0]) / total_mass;
                const float merged_vy = (a->mass * a->speed[1] + b->mass * b->speed[1]) / total_mass;
                if (particles->data[j].mass >= particles->data[i].mass) {
                    b->speed[0] = merged_vx;
                    b->speed[1] = merged_vy;
                    b->mass = total_mass;
                    b->radius += a->radius / 4;
                    ParticleArr_remove_by_ptr(particles, ptrs.data[i]);
                } else {
                    a->speed[0] = merged_vx;
                    a->speed[1] = merged_vy;
                    a->mass = total_mass;
                    a->radius += b->radius / 4;
                    ParticleArr_remove_by_ptr(particles, ptrs.data[j]);
                }
            }
        }
    }
}
