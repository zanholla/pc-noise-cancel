/* 
 * Audio Windows header
 * Platform-specific declarations for Windows audio implementation
 */

#ifndef AUDIO_WINDOWS_H
#define AUDIO_WINDOWS_H

#include <windows.h>
#include "audio_common.h"

/* Windows-specific audio functions */
#ifdef __cplusplus
extern "C" {
#endif

/* Get WASAPI device information */
AudioError audio_windows_get_wasapi_info(int device_id, char *name, size_t name_size);

/* Set real-time priority for audio thread */
int audio_windows_set_realtime_priority(void);

/* Get direct sound buffer size */
int audio_windows_get_ds_buffer_size(int device_id, double sample_rate);

#ifdef __cplusplus
}
#endif

#endif /* AUDIO_WINDOWS_H */