#ifndef RENDER_H
#define RENDER_H
#include "../include/particle.h"
#include "../include/particleArray.h"
void Render_renderParticle(struct Particle *particle);
int Render_init();
void Render_clear(Color_t color);
void Render_renderParticleArray(const ParticleArr* arr);
void Render_present();
void render_destroy();
void printErr(const char *str, const char *SDL_error);
#endif
