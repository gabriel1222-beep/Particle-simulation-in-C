#include "../include/color.h"
#include "../include/defer.h"
#include "../include/particle.h"
#include "../include/physicEng.h"
#include "../include/render.h"
#include "particleArray.h"
#include <SDL_events.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
int main() {
    srand(time(NULL));
    ParticleArr arr = ParticleArr_new();
     if (Render_init() != 0) return 1;
    defer {
        ParticleArr_free(&arr);
         render_destroy();
    };
    const int n = 10000;
    while(arr.size < n){
        ParticleArr_push(&arr, Particle_new(-1, -1, 1, 1, RAND));
    }
    bool running = true;
    while (running) {
         SDL_Event e;
         while (SDL_PollEvent(&e)) {
             if (e.type == SDL_QUIT || (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)) {
                 running = false;
             }
         }
         Render_clear(COLOR_BLACK);
        step(&arr);
         Render_renderParticleArray(&arr);
         Render_present();
    }
}
