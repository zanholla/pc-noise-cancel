/* 
 * Audio Linux header
 * Platform-specific declarations for Linux audio implementation
 */

#ifndef AUDIO_LINUX_H
#define AUDIO_LINUX_H

#include "audio_common.h"

/* Linux-specific audio functions */
#ifdef __cplusplus
extern "C" {
#endif

/* Get ALSA card information */
AudioError audio_linux_get_card_info(int card_id, char *name, size_t name_size);

/* Get minimum buffer size for device */
int audio_linux_get_min_buffer_size(int device_id, double sample_rate);

/* Check if device supports full-duplex */
int audio_linux_supports_full_duplex(int device_id);

#ifdef __cplusplus
}
#endif

#endif /* AUDIO_LINUX_H */