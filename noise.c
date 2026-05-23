#include <stdlib.h>
#include <unistd.h>
#include <stdatomic.h>
#include <math.h>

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
    float target = volume + param;
    if (target > 1 || target < 0) return;

    float tau = 0.05f;
    float delay_ms = 10.0f;
    float dt = 1.0f / 100.0f;
    float alpha = 1 - exp(-dt / tau);

    for (int i = 0; i < 10; ++i) {
        float vol = atomic_load(&volume);
        float new_vol = vol + alpha * (target - vol);
        atomic_store(&volume, new_vol);
    }
}

float get_volume() {
    return atomic_load(&volume);
}
