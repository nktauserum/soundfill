#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include <portaudio.h>
#include <ncurses.h>

#include "noise.h"

void terminate(int _) {
    endwin();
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
        *buf++ = get_frame();
        *buf++ = get_frame();
    }

    return paContinue;
}

int main(void) {
    // set up the audio parameters, srand, etc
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

    // init the ncurses window
    initscr();
    noecho();
    curs_set(0);
    timeout(50);

    bool quit = false;
    while (!quit) {
        char buffer[20]; 
        snprintf(buffer, sizeof(buffer), "%f", get_volume());
        move(1, 1);
        addstr("Volume: ");
        addstr(buffer);

        refresh();

        switch (getch()) {
            case 'q':
                quit = true;
                break;
            
            case '+':
                modify_volume(0.1);
                break;

            case '-':
                modify_volume(-0.1);
                break;

        }
    }

    terminate(0);
    return 0;
}
