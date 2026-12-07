/* 
 * Audio common definitions and types
 * Cross-platform audio I/O layer for Active Noise Cancellation
 */

#ifndef AUDIO_COMMON_H
#define AUDIO_COMMON_H

#include <stdint.h>
#include <stddef.h>

/* Error codes */
typedef enum {
    AUDIO_ERROR_NONE = 0,
    AUDIO_ERROR_INVALID_PARAMETER,
    AUDIO_ERROR_NO_DEVICE,
    AUDIO_ERROR_STREAM_OPEN,
    AUDIO_ERROR_STREAM_START,
    AUDIO_ERROR_STREAM_STOP,
    AUDIO_ERROR_STREAM_CLOSE,
    AUDIO_ERROR_MEMORY,
    AUDIO_ERROR_UNKNOWN
} AudioError;

/* Sample formats */
typedef enum {
    AUDIO_FORMAT_FLOAT32 = 0,   /* 32-bit floating point */
    AUDIO_FORMAT_FLOAT64,       /* 64-bit floating point */
    AUDIO_FORMAT_INT16,         /* 16-bit integer */
    AUDIO_FORMAT_INT32          /* 32-bit integer */
} AudioFormat;

/* Audio device information */
typedef struct {
    int id;                      /* Device ID */
    char name[256];              /* Device name */
    int max_input_channels;      /* Maximum input channels */
    int max_output_channels;     /* Maximum output channels */
    double default_low_latency;  /* Default low latency */
    double default_high_latency; /* Default high latency */
    double default_sample_rate;  /* Default sample rate */
} AudioDeviceInfo;

/* Audio stream parameters */
typedef struct {
    int input_device_id;
    int output_device_id;
    int input_channels;
    int output_channels;
    AudioFormat format;
    double sample_rate;
    unsigned int frames_per_buffer;
} AudioParameters;

/* Audio stream callback function type */
typedef int (*AudioCallback)(
    const void *input,
    void *output,
    unsigned long frames_per_buffer,
    const void *time_info,
    unsigned long status_flags,
    void *user_data
);

/* Audio stream handle (opaque) */
typedef struct AudioStream_t AudioStream;

/* Function prototypes */

#ifdef __cplusplus
extern "C" {
#endif

/* Initialize audio system */
AudioError audio_init(void);

/* Terminate audio system */
void audio_term(void);

/* Get number of available devices */
int audio_get_device_count(void);

/* Get device information */
AudioError audio_get_device_info(int device_id, AudioDeviceInfo *info);

/* Get default input device ID */
int audio_get_default_input_device(void);

/* Get default output device ID */
int audio_get_default_output_device(void);

/* Open audio stream */
AudioError audio_stream_open(
    const AudioParameters *params,
    AudioCallback callback,
    void *user_data,
    AudioStream **stream
);

/* Start audio stream */
AudioError audio_stream_start(AudioStream *stream);

/* Stop audio stream */
AudioError audio_stream_stop(AudioStream *stream);

/* Close audio stream */
AudioError audio_stream_close(AudioStream *stream);

/* Get current stream time */
double audio_stream_get_time(AudioStream *stream);

/* Get error message for error code */
const char *audio_error_string(AudioError error);

/* Format conversion utilities */
float audio_int16_to_float(int16_t sample);
int16_t audio_float_to_int16(float sample);
float audio_int32_to_float(int32_t sample);
int32_t audio_float_to_int32(float sample);

#ifdef __cplusplus
}
#endif

#endif /* AUDIO_COMMON_H */