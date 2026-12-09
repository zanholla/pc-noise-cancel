/* 
 * Dual-Stream Audio Test
 * Tests if we can use separate input and output streams
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "portaudio.h"

#define NUM_SECONDS (5)
#define SAMPLE_RATE (48000)

/* Simple callback for input-only stream */
static int input_callback(
    const void *input,
    void *output,
    unsigned long frame_count,
    const PaStreamCallbackTimeInfo *time_info,
    PaStreamCallbackFlags status_flags,
    void *user_data
) {
    (void)output;
    (void)time_info;
    
    if (status_flags & paInputOverflow) {
        fprintf(stderr, "Input overflow detected\n");
    }
    
    /* Just consume the input */
    return paContinue;
}

/* Simple callback for output-only stream */
static int output_callback(
    const void *input,
    void *output,
    unsigned long frame_count,
    const PaStreamCallbackTimeInfo *time_info,
    PaStreamCallbackFlags status_flags,
    void *user_data
) {
    (void)input;
    (void)time_info;
    
    if (status_flags & paOutputUnderflow) {
        fprintf(stderr, "Output underflow detected\n");
    }
    
    /* Generate silence */
    float *out = (float*)output;
    for (unsigned long i = 0; i < frame_count; i++) {
        *out++ = 0.0f;
    }
    
    return paContinue;
}

int main(int argc, char *argv[]) {
    PaError err;
    PaStream *input_stream = NULL;
    PaStream *output_stream = NULL;
    PaStreamParameters input_params, output_params;
    
    int input_device = 1;   /* Microphone */
    int output_device = 13; /* VoiceMeeter Input */
    
    printf("=== Dual-Stream Audio Test ===\n");
    printf("Testing with separate input and output devices\n");
    printf("Input device:  %d (Microphone)\n", input_device);
    printf("Output device: %d (VoiceMeeter Input)\n\n", output_device);
    
    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Failed to initialize: %s\n", Pa_GetErrorText(err));
        return -1;
    }
    
    /* Configure input stream */
    input_params.device = input_device;
    input_params.channelCount = 1;
    input_params.sampleFormat = paFloat32;
    input_params.suggestedLatency = Pa_GetDeviceInfo(input_device)->defaultLowInputLatency;
    input_params.hostApiSpecificStreamInfo = NULL;
    
    /* Configure output stream */
    output_params.device = output_device;
    output_params.channelCount = 1;
    output_params.sampleFormat = paFloat32;
    output_params.suggestedLatency = Pa_GetDeviceInfo(output_device)->defaultLowOutputLatency;
    output_params.hostApiSpecificStreamInfo = NULL;
    
    /* Open input stream */
    printf("Opening input stream...\n");
    err = Pa_OpenStream(&input_stream, &input_params, NULL, SAMPLE_RATE, 1024, paNoFlag, input_callback, NULL);
    if (err != paNoError) {
        fprintf(stderr, "Failed to open input stream: %s\n", Pa_GetErrorText(err));
        Pa_Terminate();
        return -1;
    }
    printf("Input stream opened successfully\n");
    
    /* Open output stream */
    printf("Opening output stream...\n");
    err = Pa_OpenStream(&output_stream, NULL, &output_params, SAMPLE_RATE, 1024, paNoFlag, output_callback, NULL);
    if (err != paNoError) {
        fprintf(stderr, "Failed to open output stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(input_stream);
        Pa_Terminate();
        return -1;
    }
    printf("Output stream opened successfully\n");
    
    /* Start both streams */
    printf("Starting streams...\n");
    err = Pa_StartStream(input_stream);
    if (err != paNoError) {
        fprintf(stderr, "Failed to start input stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(input_stream);
        Pa_CloseStream(output_stream);
        Pa_Terminate();
        return -1;
    }
    
    err = Pa_StartStream(output_stream);
    if (err != paNoError) {
        fprintf(stderr, "Failed to start output stream: %s\n", Pa_GetErrorText(err));
        Pa_StopStream(input_stream);
        Pa_CloseStream(input_stream);
        Pa_CloseStream(output_stream);
        Pa_Terminate();
        return -1;
    }
    
    printf("Both streams running for %d seconds...\n", NUM_SECONDS);
    
    /* Run for specified time */
    Sleep(NUM_SECONDS * 1000);
    
    /* Stop streams */
    printf("Stopping streams...\n");
    Pa_StopStream(input_stream);
    Pa_CloseStream(input_stream);
    
    Pa_StopStream(output_stream);
    Pa_CloseStream(output_stream);
    
    Pa_Terminate();
    
    printf("\nTest complete - streams ran without fatal errors\n");
    return 0;
}
