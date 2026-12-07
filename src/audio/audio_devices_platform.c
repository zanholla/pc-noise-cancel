/* 
 * Audio device info implementation
 * Platform-specific device enumeration
 */

#include <stdio.h>
#include <stdlib.h>

#include "audio_devices_platform.h"

#include <portaudio.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

/* Platform-specific device enumeration */
AudioError platform_get_devices(AudioDeviceInfo *devices, int max_count, int *count) {
    /* Use PortAudio for device enumeration */
    *count = Pa_GetDeviceCount();
    
    if (*count > max_count) {
        *count = max_count;
    }
    
    for (int i = 0; i < *count; i++) {
        const PaDeviceInfo *pa_info = Pa_GetDeviceInfo(i);
        
        devices[i].id = i;
        snprintf(devices[i].name, sizeof(devices[i].name), "%s", pa_info->name);
        devices[i].max_input_channels = pa_info->maxInputChannels;
        devices[i].max_output_channels = pa_info->maxOutputChannels;
        devices[i].default_low_latency = pa_info->defaultLowInputLatency;
        devices[i].default_high_latency = pa_info->defaultHighInputLatency;
        devices[i].default_sample_rate = pa_info->defaultSampleRate;
    }
    
    return AUDIO_ERROR_NONE;
}

/* Get default input device */
AudioError platform_get_default_input_device(int *device_id) {
    PaDeviceIndex default_dev = Pa_GetDefaultInputDevice();
    
    if (default_dev == paNoDevice) {
        return AUDIO_ERROR_NO_DEVICE;
    }
    
    *device_id = (int)default_dev;
    return AUDIO_ERROR_NONE;
}

/* Get default output device */
AudioError platform_get_default_output_device(int *device_id) {
    PaDeviceIndex default_dev = Pa_GetDefaultOutputDevice();
    
    if (default_dev == paNoDevice) {
        return AUDIO_ERROR_NO_DEVICE;
    }
    
    *device_id = (int)default_dev;
    return AUDIO_ERROR_NONE;
}
