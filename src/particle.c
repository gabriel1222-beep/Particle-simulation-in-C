#include "../include/color.h"
#include "render.h"
#include <SDL_video.h>
#include <stdint.h>
#include <stdlib.h>
#define MAX_MASS 100
struct Particle Particle_new(
    const int x, const int y, const int radius,
    const int mass, const Color_t color
) {
    SDL_DisplayMode mode = {0};

    if (SDL_GetDesktopDisplayMode(0, &mode) != 0 ||
        mode.w <= 2 * radius || mode.h <= 2 * radius) {
        printErr("Failed to get usable display dimensions", SDL_GetError());
        return (struct Particle){0};
    }

    int final_x = (x < 0)
        ? radius + rand() % (mode.w - 2 * radius)
        : x;

    int final_y = (y < 0)
        ? radius + rand() % (mode.h - 2 * radius)
        : y;

    return (struct Particle){
        .x = final_x,
        .y = final_y,
        .mass = (mass < 0) ? 1 + rand() % MAX_MASS : mass,
        .speed = { rand() % 3, rand() % 3 },
        .aceleration = {0},
        .radius = radius,
        .color = (color == RAND)
            ? rand() % N_OF_COLORS
            : color
    };
}
