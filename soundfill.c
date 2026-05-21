#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include <portaudio.h>

#define SAMPLE_RATE 44100
#define FRAMES_PER_BUFFER 256

void terminate(int _) {
    printf("\nStopping...");
    exit(0);
}

static int callback(const void *inputBuffer, void *outputBuffer,
                           unsigned long framesPerBuffer,
                           const PaStreamCallbackTimeInfo* timeInfo,
                           PaStreamCallbackFlags statusFlags,
                           void *userData) {

    float *buf = (float*)outputBuffer;
    
    for (size_t i = 0; i < framesPerBuffer; ++i) {
        *buf++ = (((double)rand() / (double)RAND_MAX) * 2.0 - 1.0) * 0.2;
        *buf++ = (((double)rand() / (double)RAND_MAX) * 2.0 - 1.0) * 0.2;
    }

    return paContinue;
}

int main(void) {
    signal(SIGINT, terminate);
    srand(time(NULL));

    PaStream *stream = NULL;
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
    while (!quit) {}

    terminate(0);
    return 0;
}
