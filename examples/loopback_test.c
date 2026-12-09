/* 
 * WASAPI loopback device detection for Windows
 * Finds loopback devices that can be used for reference signal capture
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "portaudio.h"

int main(void) {
    PaError err;
    int deviceCount;
    int loopbackDevices = 0;
    
    printf("=== PortAudio Loopback Device Detection ===\n");
    printf("Looking for devices that support loopback (capture of playback)...\n\n");
    
    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Error: %s\n", Pa_GetErrorText(err));
        return -1;
    }
    
    deviceCount = Pa_GetDeviceCount();
    printf("Total devices: %d\n\n", deviceCount);
    
    for (int i = 0; i < deviceCount; i++) {
        const PaDeviceInfo *info = Pa_GetDeviceInfo(i);
        
        /* Check if this is a loopback device (has input but 0 output channels) */
        /* or if it's a typical input device that could be used for loopback */
        
        /* Look for devices marked as loopback in their name */
        int isLoopback = 0;
        if (strstr(info->name, "loopback") || 
            strstr(info->name, "Loopback") ||
            strstr(info->name, "[Loopback]")) {
            isLoopback = 1;
        }
        
        /* Look for virtual audio devices that might support loopback */
        if (strstr(info->name, "CABLE") ||
            strstr(info->name, "VB-Audio") ||
            strstr(info->name, "VoiceMeeter")) {
            isLoopback = 1;
        }
        
        if (isLoopback) {
            printf(">>> Loopback candidate Device %d: %s\n", i, info->name);
            printf("    Input channels:  %d\n", info->maxInputChannels);
            printf("    Output channels: %d\n", info->maxOutputChannels);
            printf("    Sample rate:     %.0f Hz\n", info->defaultSampleRate);
            
            /* Check for low latency settings */
            if (info->defaultLowInputLatency > 0) {
                printf("    Low latency:     %.3f ms\n", 
                       info->defaultLowInputLatency * 1000.0);
            }
            printf("\n");
            loopbackDevices++;
        }
    }
    
    if (loopbackDevices == 0) {
        printf("No loopback devices detected.\n");
        printf("\nTo enable loopback recording:\n");
        printf("1. Install VB-Audio Virtual Cable\n");
        printf("2. Set 'Loopback' devices in Windows Sound Settings\n");
        printf("3. Use a headset with both input and output capabilities\n");
    } else {
        printf("\nTotal loopback candidates: %d\n", loopbackDevices);
    }
    
    Pa_Terminate();
    return 0;
}
