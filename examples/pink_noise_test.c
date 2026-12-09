/* 
 * Example: Pink noise generator
 * Generates pink noise for testing
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "portaudio.h"

#define NUM_SECONDS (5)
#define SAMPLE_RATE (44100)
#define FRAMES_PER_BUFFER (512)
#define AMPLITUDE (0.5f)

typedef struct {
    float b0, b1, b2, b3, b4, b5, b6;
    float output;
} PinkNoiseState;

/* Initialize pink noise generator */
static void init_pink_noise(PinkNoiseState *state) {
    state->b0 = 0.0f;
    state->b1 = 0.0f;
    state->b2 = 0.0f;
    state->b3 = 0.0f;
    state->b4 = 0.0f;
    state->b5 = 0.0f;
    state->b6 = 0.0f;
    state->output = 0.0f;
}

/* Generate pink noise sample */
static float generate_pink_noise(PinkNoiseState *state) {
    float white = (float)rand() / RAND_MAX - 0.5f;
    
    state->b0 = 0.99886f * state->b0 + white * 0.0555179f;
    state->b1 = 0.99332f * state->b1 + white * 0.0750759f;
    state->b2 = 0.96900f * state->b2 + white * 0.1538520f;
    state->b3 = 0.86650f * state->b3 + white * 0.3104856f;
    state->b4 = 0.55000f * state->b4 + white * 0.5329522f;
    state->b5 = -0.7616f * state->b5 - white * 0.0168980f;
    
    float pink = state->b0 + state->b1 + state->b2 + state->b3 + 
                 state->b4 + state->b5 + state->b6 + white * 0.5362f;
    
    state->b6 = white * 0.115926f;
    
    return pink * AMPLITUDE;
}

/* Audio callback */
static int pinkCallback(
    const void *inputBuffer,
    void *outputBuffer,
    unsigned long framesPerBuffer,
    const PaStreamCallbackTimeInfo* timeInfo,
    PaStreamCallbackFlags statusFlags,
    void *userData
) {
    PinkNoiseState *state = (PinkNoiseState *)userData;
    float *out = (float*)outputBuffer;
    (void)inputBuffer;
    (void)timeInfo;
    (void)statusFlags;

    for (unsigned long i = 0; i < framesPerBuffer; i++) {
        *out++ = generate_pink_noise(state);  /* Left */
        *out++ = generate_pink_noise(state);  /* Right */
    }

    return 0;
}

/* Main function */
int main(void) {
    PaStream *stream;
    PaError err;
    PinkNoiseState state = {0};

    printf("PortAudio Test: Pink Noise Generator\n");
    printf("Duration: %d seconds\n", NUM_SECONDS);

    /* Initialize pink noise generator */
    init_pink_noise(&state);

    /* Initialize PortAudio */
    err = Pa_Initialize();
    if (err != paNoError) goto error;

    /* Open default stream */
    err = Pa_OpenDefaultStream(
        &stream,
        0,           /* no input */
        2,           /* stereo output */
        paFloat32,
        SAMPLE_RATE,
        FRAMES_PER_BUFFER,
        pinkCallback,
        &state
    );
    if (err != paNoError) goto error;

    /* Start stream */
    err = Pa_StartStream(stream);
    if (err != paNoError) goto error;

    printf("Playing pink noise...\n");

    /* Play for specified time */
    Pa_Sleep(NUM_SECONDS * 1000);

    /* Stop stream */
    err = Pa_StopStream(stream);
    if (err != paNoError) goto error;

    /* Close stream */
    err = Pa_CloseStream(stream);
    if (err != paNoError) goto error;

    Pa_Terminate();
    printf("Test finished.\n");

    return err;

error:
    Pa_Terminate();
    fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
    return err;
}