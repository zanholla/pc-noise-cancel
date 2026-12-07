/* 
 * Audio device info example
 * Demonstrates device enumeration
 */

#include <stdio.h>
#include "portaudio.h"

int main(void) {
    PaError err;
    int deviceCount;
    
    printf("=== PortAudio Device Enumeration ===\n\n");
    
    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
        return -1;
    }
    
    deviceCount = Pa_GetDeviceCount();
    printf("Total devices: %d\n\n", deviceCount);
    
    for (int i = 0; i < deviceCount; i++) {
        const PaDeviceInfo *info = Pa_GetDeviceInfo(i);
        
        printf("Device %d: %s\n", i, info->name);
        printf("  Input channels:  %d\n", info->maxInputChannels);
        printf("  Output channels: %d\n", info->maxOutputChannels);
        printf("  Sample rate:     %.0f Hz\n\n", info->defaultSampleRate);
    }
    
    Pa_Terminate();
    return 0;
}