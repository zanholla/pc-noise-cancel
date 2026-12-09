/* 
 * Example: Sine wave generator
 * Tests basic audio output
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "portaudio.h"

#define NUM_SECONDS   (4)
#define SAMPLE_RATE   (44100)
#define FRAMES_PER_BUFFER (512)
#define FREQ          (440.0f)  /* A4 note */

typedef struct {
    float left_phase;
    float right_phase;
} paTestData;

/* Callback function */
static int patestCallback(
    const void *inputBuffer,
    void *outputBuffer,
    unsigned long framesPerBuffer,
    const PaStreamCallbackTimeInfo* timeInfo,
    PaStreamCallbackFlags statusFlags,
    void *userData
) {
    paTestData *data = (paTestData*)userData;
    float *out = (float*)outputBuffer;
    unsigned int i;

    (void)inputBuffer;
    (void)timeInfo;
    (void)statusFlags;

    for (i = 0; i < framesPerBuffer; i++) {
        *out++ = data->left_phase;
        *out++ = data->right_phase;

        /* Generate sine waves */
        data->left_phase += 0.01f;
        if (data->left_phase >= 1.0f) data->left_phase -= 2.0f;

        data->right_phase += 0.015f;
        if (data->right_phase >= 1.0f) data->right_phase -= 2.0f;
    }

    return 0;
}

/* Main function */
int main(void) {
    PaStream *stream;
    PaError err;
    paTestData data;

    printf("PortAudio Test: Output sine wave\n");

    /* Initialize test data */
    data.left_phase = data.right_phase = 0.0f;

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
        patestCallback,
        &data
    );
    if (err != paNoError) goto error;

    /* Start stream */
    err = Pa_StartStream(stream);
    if (err != paNoError) goto error;

    printf("Playing sine wave for %d seconds...\n", NUM_SECONDS);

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