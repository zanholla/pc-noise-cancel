/* 
 * Audio I/O test
 * Tests basic audio capture and playback
 */

#include <stdio.h>
#include <stdlib.h>
#include "portaudio.h"

#define SAMPLE_RATE (44100)
#define FRAMES_PER_BUFFER (512)
#define NUM_SECONDS (5)

typedef struct {
    int passed;
    int failed;
} TestResults;

/* Audio callback - passes input directly to output */
static int audioCallback(
    const void *input,
    void *output,
    unsigned long frameCount,
    const PaStreamCallbackTimeInfo *timeInfo,
    PaStreamCallbackFlags statusFlags,
    void *userData
) {
    const float *in = (const float *)input;
    float *out = (float *)output;
    
    (void)timeInfo;
    (void)statusFlags;
    (void)userData;
    
    /* Copy input to output */
    for (unsigned long i = 0; i < frameCount; i++) {
        *out++ = *in++;
    }
    
    return 0;
}

/* Run audio test */
int main(void) {
    PaError err;
    PaStream *stream;
    PaStreamParameters inputParams, outputParams;
    
    printf("=== Audio I/O Test ===\n");
    printf("Duration: %d seconds\n", NUM_SECONDS);
    printf("\n");
    
    /* Initialize PortAudio */
    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Failed to initialize: %s\n", Pa_GetErrorText(err));
        return -1;
    }
    
    /* Get default devices */
    PaDeviceIndex inputDevice = Pa_GetDefaultInputDevice();
    PaDeviceIndex outputDevice = Pa_GetDefaultOutputDevice();
    
    if (inputDevice == paNoDevice) {
        fprintf(stderr, "No default input device found\n");
        Pa_Terminate();
        return -1;
    }
    
    if (outputDevice == paNoDevice) {
        fprintf(stderr, "No default output device found\n");
        Pa_Terminate();
        return -1;
    }
    
    printf("Input device:  %d\n", inputDevice);
    printf("Output device: %d\n", outputDevice);
    
    /* Configure input */
    inputParams.device = inputDevice;
    inputParams.channelCount = 1;
    inputParams.sampleFormat = paFloat32;
    inputParams.suggestedLatency = Pa_GetDeviceInfo(inputDevice)->defaultLowInputLatency;
    inputParams.hostApiSpecificStreamInfo = NULL;
    
    /* Configure output */
    outputParams.device = outputDevice;
    outputParams.channelCount = 2;
    outputParams.sampleFormat = paFloat32;
    outputParams.suggestedLatency = Pa_GetDeviceInfo(outputDevice)->defaultLowOutputLatency;
    outputParams.hostApiSpecificStreamInfo = NULL;
    
    /* Open stream */
    err = Pa_OpenStream(
        &stream,
        &inputParams,
        &outputParams,
        SAMPLE_RATE,
        FRAMES_PER_BUFFER,
        paNoFlag,
        audioCallback,
        NULL
    );
    
    if (err != paNoError) {
        fprintf(stderr, "Failed to open stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return -1;
    }
    
    printf("Stream opened successfully\n");
    
    /* Start stream */
    err = Pa_StartStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Failed to start stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(stream);
        Pa_Terminate();
        return -1;
    }
    
    printf("Audio passthrough active\n");
    printf("Speak into microphone and listen on headphones\n");
    printf("\n");
    
    /* Run for specified time */
    Pa_Sleep(NUM_SECONDS * 1000);
    
    /* Stop stream */
    err = Pa_StopStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Failed to stop stream: %s\n", Pa_GetErrorText(err));
    }
    
    /* Close stream */
    err = Pa_CloseStream(stream);
    if (err != paNoError) {
        fprintf(stderr, "Failed to close stream: %s\n", Pa_GetErrorText(err));
    }
    
    /* Cleanup */
    Pa_Terminate();
    
    printf("\nTest complete\n");
    return 0;
}