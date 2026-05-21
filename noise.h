#ifndef NOISE_H
#define NOISE_H

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 256

enum noise_mode {
    WHITE_NOISE,
    BROWN_NOISE
};

double get_current_frame();
void set_noise_node(enum noise_mode);
void modify_volume(float);

#endif // NOISE_H
