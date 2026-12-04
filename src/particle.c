#include "../include/color.h"
#include "render.h"
#include <SDL_video.h>
#include <stdint.h>
#include <stdlib.h>
#define MAX_MASS 100
struct Particle Particle_new(const float x, const float y, const float radius, const float mass, const Color_t color){
    SDL_DisplayMode mode = {0};

    if (SDL_GetDesktopDisplayMode(0, &mode) != 0 ||
        mode.w <= 2 * radius || mode.h <= 2 * radius) {
        printErr("Failed to get usable display dimensions", SDL_GetError());
        return (struct Particle){0};
    }
    float final_x = (x< 0) ? radius + (float)(rand() % (int)(mode.w - 2 * radius)):x;
    float final_y = (y<0) ? radius + (float)(rand() % (int)(mode.h - 2 * radius)):y;
    return (struct Particle){
        .x = final_x,
        .y = final_y,
        .mass = (mass < 0) ? 1 + rand() % MAX_MASS : mass,
        .speed = {(rand() % 2)-1,(rand() % 2-1)},
        .radius = radius,
        .acceleration = {0.0f},
        .color = (color == RAND)
    ? 1 + rand() % (N_OF_COLORS - 1)
    : color
    };
}
