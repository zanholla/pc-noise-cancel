/* 
 * WASAPI loopback helper for Windows
 * Provides utilities for detecting and using WASAPI loopback devices
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "portaudio.h"

#ifdef _WIN32
#include <windows.h>

/* Find loopback devices - devices that can capture what's being played */
int find_loopback_devices(int *devices, int max_count) {
    PaError err;
    int count = 0;
    
    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Failed to initialize PortAudio: %s\n", Pa_GetErrorText(err));
        return -1;
    }
    
    int device_count = Pa_GetDeviceCount();
    
    for (int i = 0; i < device_count && count < max_count; i++) {
        const PaDeviceInfo *info = Pa_GetDeviceInfo(i);
        
        /* Check for loopback indicators in device name */
        if (strstr(info->name, "Loopback") || 
            strstr(info->name, "loopback")) {
            devices[count++] = i;
            printf("Loopback device found: %d - %s\n", i, info->name);
        }
    }
    
    Pa_Terminate();
    return count;
}

/* Find devices with full-duplex capability (both input and output channels) */
int find_full_duplex_devices(int *devices, int max_count) {
    PaError err;
    int count = 0;
    
    err = Pa_Initialize();
    if (err != paNoError) {
        fprintf(stderr, "Failed to initialize PortAudio: %s\n", Pa_GetErrorText(err));
        return -1;
    }
    
    int device_count = Pa_GetDeviceCount();
    
    for (int i = 0; i < device_count && count < max_count; i++) {
        const PaDeviceInfo *info = Pa_GetDeviceInfo(i);
        
        /* Full-duplex devices have both input and output channels */
        if (info->maxInputChannels > 0 && info->maxOutputChannels > 0) {
            devices[count++] = i;
            printf("Full-duplex device: %d - %s (in: %d, out: %d)\n", 
                   i, info->name, info->maxInputChannels, info->maxOutputChannels);
        }
    }
    
    Pa_Terminate();
    return count;
}

/* Get default input device that also has loopback capability */
int get_loopback_input_device(void) {
    PaError err;
    int default_device = -1;
    
    err = Pa_Initialize();
    if (err != paNoError) return -1;
    
    /* Try to get default loopback device if available */
    /* PortAudio doesn't have a direct API for this, so we search */
    int device_count = Pa_GetDeviceCount();
    
    for (int i = 0; i < device_count; i++) {
        const PaDeviceInfo *info = Pa_GetDeviceInfo(i);
        
        /* Look for loopback devices with input capability */
        if (strstr(info->name, "Loopback") || strstr(info->name, "loopback")) {
            if (info->maxInputChannels > 0) {
                default_device = i;
                break;
            }
        }
    }
    
    Pa_Terminate();
    return default_device;
}

/* Print usage help */
void print_wasapi_help(const char *prog_name) {
    printf("\n=== Windows WASAPI Loopback Setup ===\n");
    printf("\nTo use ANC with separate devices (microphone + speakers):\n");
    printf("\n1. Identify your loopback device:\n");
    printf("   %s\n", prog_name);
    printf("\n2. Run loopback_test.exe to find available loopback devices\n");
    printf("\n3. Use the loopback device for input:\n");
    printf("   anc_processor.exe -i LOOPBACK_DEVICE -o OUTPUT_DEVICE -s 48000\n");
    printf("\n4. Or use a headset (single full-duplex device):\n");
    printf("   anc_processor.exe -i HEADSET_DEVICE -o HEADSET_DEVICE -s 48000\n");
}

#endif /* _WIN32 */
