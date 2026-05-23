#include <stdlib.h>
#include <unistd.h>

#include "noise.h"

static float volume = .2f;
static float modifier = 0;

double white_noise() {
    return (((double)rand() / (double)RAND_MAX) * 2.0 - 1.0) * volume;
}

// actually brown noise
double get_frame() {
    modifier = modifier - (0.025 * (modifier - white_noise()));
    return modifier;
}

void modify_volume(float param) {
    if (volume + param > 1 || volume + param < 0) return;

    for (int i = 0; i < 5; ++i) {
        volume += param / 5;
        usleep(40000);
    }
}
