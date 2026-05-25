#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdatomic.h>
#include <string.h>
#include <time.h>
#include <sys/select.h>
#include <fcntl.h>
#include <signal.h>
#include <poll.h>
#include <unistd.h>
#include <termios.h>
#include <errno.h>

#include <portaudio.h>
#include "noise.h"

static struct termios original_tty;

static _Atomic float volume = 0.2f;
static PaStream *stream = NULL;

static int shutdownfd[2];

void terminate(int _) {
    write(shutdownfd[1], "x", 1);
}

float get_volume() {
    return atomic_load(&volume);
}

void mod_volume(float mod) {
    float f = get_volume() + mod;
    if (f < 0.0f) f = 0.0f;
    if (f > 1.0f) f = 1.0f;

    atomic_store(&volume, f);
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
    // prepare SIGINT handler
    struct sigaction sa;
    sa.sa_handler = terminate;
    sigemptyset(&sa.sa_mask); 
    sa.sa_flags = SA_RESTART;
    if (sigaction(SIGINT, &sa, NULL) == -1) {
        perror("sigaction");
        return 1;
    }

    // set up srand
    srand(time(NULL));

    // initialize portaudio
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

    // initialize self-pipe for a shutdown
    pipe(shutdownfd);
    fcntl(shutdownfd[0], F_SETFL, O_NONBLOCK);

    fd_set readfds;
    int maxfd = shutdownfd[0]; // STDIN_FILENO equals 0, so shutdown fd always would be greater

    // prepare TTY
    tcgetattr(STDIN_FILENO, &original_tty);
    struct termios current_tty = original_tty;
    current_tty.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSANOW, &current_tty);


    // main loop
    bool quit = false;
    while (!quit) {
        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds);
        FD_SET(shutdownfd[0], &readfds);

        int res = select(maxfd+1, &readfds, NULL, NULL, NULL);
        if (res == -1) {
            if (errno == EINTR) continue;
            perror("select");
            return 1;
        }

        if (FD_ISSET(shutdownfd[0], &readfds)) {
            printf("\nShutdown...\n");

            PaError err = Pa_StopStream(stream);
            if(err != paNoError) {
                printf("error stopping: %s", Pa_GetErrorText(err));
                return 1;
            }

            err = Pa_CloseStream(stream);
            if(err != paNoError) {
                printf("error closing: %s", Pa_GetErrorText(err));
                return 1;
            }
            
            err = Pa_Terminate();
            if(err != paNoError) {
                printf("error terminating: %s", Pa_GetErrorText(err));
                return 1;
            }

            tcsetattr(STDIN_FILENO, TCSANOW, &original_tty);

            quit = true;
        }

        if (FD_ISSET(STDIN_FILENO, &readfds)) {
            char c;
            ssize_t n = read(STDIN_FILENO, &c, 1);
            
            if (n != 1) continue;

            switch (c) {
            case 'q':
                terminate(0);
                break;

            case '+':
                mod_volume(0.05f);
                break;

            case '-':
                mod_volume(-0.05f);
                break;
            }
        }
    }

    return 0;
}
