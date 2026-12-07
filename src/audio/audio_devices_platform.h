/* 
 * Audio device info utility
 * Platform-specific device enumeration
 */

#ifndef AUDIO_DEVICES_PLATFORM_H
#define AUDIO_DEVICES_PLATFORM_H

#include "audio_common.h"

/* Platform-specific device enumeration */

/* Get all available audio devices */
AudioError platform_get_devices(AudioDeviceInfo *devices, int max_count, int *count);

/* Get default input device */
AudioError platform_get_default_input_device(int *device_id);

/* Get default output device */
AudioError platform_get_default_output_device(int *device_id);

#endif /* AUDIO_DEVICES_PLATFORM_H */