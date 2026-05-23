#ifndef NOISE_H
#define NOISE_H

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 256

void modify_volume(float);
double get_frame();
float get_volume();

#endif // NOISE_H
