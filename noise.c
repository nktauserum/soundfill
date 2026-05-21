#include <stdlib.h>
#include <unistd.h>

#include "noise.h"

static float volume = 0.2f;
static int mode = BROWN_NOISE;
static float modifier = 0;

double white_noise() {
    return (((double)rand() / (double)RAND_MAX) * 2.0 - 1.0) * volume;
}

double brown_noise() {
    modifier = modifier - (0.025 * (modifier - white_noise()));
    return modifier;
}

double get_current_frame() {
    switch (mode) {
        case WHITE_NOISE:
            return white_noise();

        case BROWN_NOISE:
            return brown_noise();
    }
}

void modify_volume(float param) {
    if (volume + param > 1 || volume + param < 0) return;

    for (int i = 0; i < 5; ++i) {
        volume += param / 5;
        usleep(40000);
    }
}
