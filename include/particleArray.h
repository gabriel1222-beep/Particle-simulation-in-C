#ifndef PARTICLEARRAY_H
#define PARTICLEARRAY_H
#include "../include/dynamicArrayDefs.h"
#include "../include/particle.h"
#include <stddef.h>
DYNAMIC_ARRAY_DECLARE(ParticleArr, struct Particle)
DYNAMIC_ARRAY_DECLARE(ParticlePtrArr, struct Particle *)

#endif
