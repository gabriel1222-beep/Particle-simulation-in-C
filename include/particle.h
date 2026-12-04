#ifndef PARTICLE_H
#define PARTICLE_H

#include <stdint.h>
#include "color.h"

struct Particle {
    float x, y;          // <--- Must be float for smooth sub-pixel movement!
    float radius;
    float mass;
    float speed[2];
    float acceleration[2];
    Color_t color;
};

struct Particle Particle_new(const float x, const float y, const float radius, const float mass, const Color_t color);

#endif
