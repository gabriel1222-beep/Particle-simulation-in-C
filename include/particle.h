#ifndef PARTICLE_H
#define PARTICLE_H
#include <stdint.h>
#include "color.h"
struct Particle{
    int x,y;
    int radius;
    float mass;
    float speed[2];
    float aceleration[2];
    Color_t color;
    
};
struct Particle Particle_new(const int x, const int y, const int radius,const int mass, const Color_t color) ;
#endif
