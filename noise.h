#ifndef NOISE_H
#define NOISE_H

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 256

enum {
    WHITE_NOISE,
    BROWN_NOISE
};

double get_current_frame();
void modify_volume(float);

#endif // NOISE_H
