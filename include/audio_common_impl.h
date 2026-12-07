/* 
 * Audio common header for implementation
 * Internal declarations
 */

#ifndef AUDIO_COMMON_IMPL_H
#define AUDIO_COMMON_IMPL_H

#include "audio_common.h"

/* Internal data structures */

/* Audio stream implementation */
struct AudioStream_t {
    void *platform_data;    /* Platform-specific data */
    int is_open;
    int is_running;
    AudioCallback callback;
    void *user_data;
};

/* Platform-specific data structures */
#ifdef PLATFORM_WINDOWS
#include <windows.h>
typedef struct {
    /* Windows-specific audio data */
    void *pa_stream;
} PlatformAudioStream;
#elif defined(PLATFORM_UNIX)
typedef struct {
    /* Unix-specific audio data */
    void *pa_stream;
} PlatformAudioStream;
#endif

/* Internal function declarations */

/* Platform-specific audio initialization */
AudioError platform_audio_init(void);

/* Platform-specific audio termination */
void platform_audio_term(void);

/* Platform-specific stream creation */
AudioError platform_stream_create(
    const AudioParameters *params,
    AudioCallback callback,
    void *user_data,
    AudioStream *stream
);

/* Platform-specific stream start */
AudioError platform_stream_start(AudioStream *stream);

/* Platform-specific stream stop */
AudioError platform_stream_stop(AudioStream *stream);

/* Platform-specific stream close */
AudioError platform_stream_close(AudioStream *stream);

/* Platform-specific time get */
double platform_stream_get_time(AudioStream *stream);

#endif /* AUDIO_COMMON_IMPL_H */