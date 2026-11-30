#include "../include/particle.h"
#include "../include/render.h"
#include "../include/color.h"
#include "../include/defer.h"
#include "../include/physicEng.h"
#include "particleArray.h"
#include <stdlib.h>
#include <time.h>
int main(){
  srand(time(NULL));
  ParticleArr arr = ParticleArr_new();
  if(Render_init() != 0) return 1;
  defer {
    ParticleArr_free(&arr);
    render_destroy();
  };
  const int N_of_particles = 100;
    while(arr.size < N_of_particles){
      ParticleArr_push(&arr,Particle_new(-1, -1, 10, 1, RAND));
    }
  while(1){
    Render_clear(COLOR_BLACK);
    step(&arr);
    Render_renderParticleArray(&arr);
    Render_present();
    
  }
}
