#include <stdlib.h>
signed rand_int(const signed long long min, const signed long long max) {
    return (min < max) ? (rand() % (max - min + 1)) + min : (rand() % (min - max + 1)) + max;
}

unsigned rand_uint(const unsigned long long min, const unsigned long long max) {
    return (min < max) ? (rand() % (max - min + 1)) + min : (rand() % (min - max + 1)) + max;
}
float rand_float(const float min, const float max) {
    return min + ((float)rand() / (float)RAND_MAX) * (max - min);
}
