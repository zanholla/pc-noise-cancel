/* 
 * Loopback auto-detection for Windows
 * Automatically finds and suggests loopback devices
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "portaudio.h"

/* Find the best loopback device for a given output device */
static int find_loopback_for_output(int output_device) {
    if (output_device < 0) return -1;
    
    PaError err = Pa_Initialize();
    if (err != paNoError) return -1;
    
    const PaDeviceInfo *output_info = Pa_GetDeviceInfo(output_device);
    if (!output_info) {
        Pa_Terminate();
        return -1;
    }
    
    /* Get the output device's host API info */
    const PaHostApiInfo *output_api = Pa_GetHostApiInfo(output_info->hostApi);
    
    int device_count = Pa_GetDeviceCount();
    int best_loopback = -1;
    int best_loopback_inputs = 0;
    
    /* Search for loopback device in the same API */
    for (int i = 0; i < device_count; i++) {
        const PaDeviceInfo *info = Pa_GetDeviceInfo(i);
        const PaHostApiInfo *api = Pa_GetHostApiInfo(info->hostApi);
        
        /* Must be in same API and support input */
        if (api->type == output_api->type && info->maxInputChannels > 0) {
            /* Check for loopback indicators */
            if (strstr(info->name, "Loopback") || 
                strstr(info->name, "loopback") ||
                strstr(info->name, "[Loopback]")) {
                
                /* Found a loopback device - prefer same name pattern */
                if (best_loopback == -1 || info->maxInputChannels > best_loopback_inputs) {
                    best_loopback = i;
                    best_loopback_inputs = info->maxInputChannels;
                }
            }
        }
    }
    
    Pa_Terminate();
    return best_loopback;
}

/* Auto-configure devices for ANC with separate hardware */
void configure_anc_devices(int *input_device, int *output_device, double *sample_rate) {
    PaError err = Pa_Initialize();
    if (err != paNoError) return;
    
    /* If input device doesn't support output and output device doesn't support input */
    const PaDeviceInfo *input_info = Pa_GetDeviceInfo(*input_device);
    const PaDeviceInfo *output_info = Pa_GetDeviceInfo(*output_device);
    
    int input_can_output = input_info->maxOutputChannels > 0;
    int output_can_input = output_info->maxInputChannels > 0;
    
    if (!input_can_output && !output_can_input) {
        /* Neither device supports both operations - need loopback */
        int loopback_device = find_loopback_for_output(*output_device);
        
        if (loopback_device >= 0) {
            printf("Note: Using loopback device %d for reference signal\n", loopback_device);
            printf("  (Captures what's being played to output device)\n");
            *input_device = loopback_device;
        }
    }
    
    /* Set sample rate to output device's default if not specified */
    if (*sample_rate == 44100.0) {  /* Default value */
        *sample_rate = output_info->defaultSampleRate;
    }
    
    Pa_Terminate();
}
