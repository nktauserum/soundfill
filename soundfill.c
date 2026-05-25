#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdatomic.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#include <portaudio.h>
#include "noise.h"

static _Atomic uint32_t volume = 0;
static PaStream *stream = NULL;

void terminate(int _) {
    printf("\nStopping...");

    PaError err = Pa_Terminate();
    if( err != paNoError ) {
        printf("error terminate pa: %s", Pa_GetErrorText(err));
        exit(1);
    }

    exit(0);
}

float get_volume() {
    uint32_t t = atomic_load(&volume);
    float f = 0.0f;
    memcpy(&f, &t, sizeof(float));
    return f;
}

void mod_volume(float mod) {
    float f = get_volume() + mod;
    uint32_t t = 0;
    memcpy(&t, &f, sizeof(float));
    atomic_store(&volume, t);
}

static int callback(const void *inputBuffer, void *outputBuffer,
                           unsigned long framesPerBuffer,
                           const PaStreamCallbackTimeInfo* timeInfo,
                           PaStreamCallbackFlags statusFlags,
                           void *userData) {

    float *buf = (float*)outputBuffer;
    
    for (size_t i = 0; i < framesPerBuffer; ++i) {
        float frame = get_frame();
        *buf++ = frame * get_volume();
        *buf++ = frame * get_volume();
    }

    return paContinue;
}

int main(void) {
    // set up the audio parameters, srand, etc
    signal(SIGINT, terminate);
    srand(time(NULL));
    
    mod_volume(0.2f);

    PaStreamParameters params;

    PaError err = Pa_Initialize();
    if( err != paNoError ) {
        printf("error initalise pa: %s", Pa_GetErrorText(err));
        return 1;
    }

    params.hostApiSpecificStreamInfo = NULL;
    params.device = Pa_GetDefaultOutputDevice();
    params.channelCount = 2;
    params.sampleFormat = paFloat32;
    params.suggestedLatency = Pa_GetDeviceInfo(params.device)->defaultLowOutputLatency;
    params.hostApiSpecificStreamInfo = NULL;

    err = Pa_OpenStream(&stream, NULL,
             &params,
             SAMPLE_RATE, FRAMES_PER_BUFFER, paNoFlag, 
             callback, NULL);

    if(err != paNoError) {
        printf("error opening stream: %s", Pa_GetErrorText(err));
        return 1;
    }

    err = Pa_StartStream(stream);
    if(err != paNoError) {
        printf("error starting: %s", Pa_GetErrorText(err));
        return 1;
    }

    bool quit = false;
    while (!quit) {
        printf("\r%f", get_volume());

        fflush(stdout);

        switch (getchar()) {
            case 'q':
                quit = true;
                break;
            
            case '+':
                mod_volume(0.05);
                break;

            case '-':
                mod_volume(-0.05);
                break;

        }
    }

    terminate(0);
    return 0;
}
