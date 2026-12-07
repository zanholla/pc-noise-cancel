/* 
 * Audio I/O layer - main implementation header
 */

#ifndef AUDIO_H
#define AUDIO_H

#include "audio/audio_common.h"

/* Open audio stream with specified parameters */
AudioError audio_open_stream(
    const AudioParameters *params,
    AudioCallback callback,
    void *user_data,
    AudioStream **stream
);

/* Close audio stream */
AudioError audio_close_stream(AudioStream *stream);

/* Start audio stream */
AudioError audio_start_stream(AudioStream *stream);

/* Stop audio stream */
AudioError audio_stop_stream(AudioStream *stream);

/* Get stream time */
double audio_get_stream_time(AudioStream *stream);

#endif /* AUDIO_H */