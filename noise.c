#include <stdlib.h>
#include <unistd.h>
#include <stdatomic.h>

#include "noise.h"


_Atomic float volume = .2f;
static float modifier = 0;

double white_noise() {
    return (((double)rand() / (double)RAND_MAX) * 2.0 - 1.0) * atomic_load(&volume);
}

// actually brown noise
double get_frame() {
    modifier = modifier - (0.025 * (modifier - white_noise()));
    return modifier;
}

void modify_volume(float param) {
    if (volume + param > 1 || volume + param < 0) return;

    for (int i = 0; i < 5; ++i) {
        float t = param / 5;
        atomic_store(&volume, atomic_load(&volume) + t);
        usleep(40000);
    }
}

float get_volume() {
    return atomic_load(&volume);
}
