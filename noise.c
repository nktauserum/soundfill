#include <stdlib.h>
#include <unistd.h>
#include <stdatomic.h>
#include <math.h>

#include "noise.h"

static float modifier = 0;

double white_noise() {
    return (((double)rand() / (double)RAND_MAX) * 2.0 - 1.0);
}

// actually brown noise
double get_frame() {
    modifier = modifier - (0.025 * (modifier - white_noise()));
    return modifier;
}
