/* 
 * Dual-stream audio implementation for Windows
 * Uses separate input and output streams to work around PortAudio limitation
 */

#ifndef DUAL_STREAM_AUDIO_H
#define DUAL_STREAM_AUDIO_H

#include <portaudio.h>
#include <windows.h>
#include <stdint.h>

#define DSA_MAX_BUFFER_SIZE (8192)

/* Dual-stream audio state */
typedef struct {
    PaStream *input_stream;
    PaStream *output_stream;
    PaDeviceIndex input_device;
    PaDeviceIndex output_device;
    int sample_rate;
    int input_channels;
    int output_channels;
    
    /* Ring buffer for passing data between streams */
    float *ring_buffer;
    int ring_buffer_size;
    volatile int ring_buffer_write_pos;
    volatile int ring_buffer_read_pos;
    
    /* Synchronization */
    CRITICAL_SECTION ring_buffer_mutex;
    HANDLE ring_buffer_not_empty;
    HANDLE ring_buffer_not_full;
    
    volatile int running;
    volatile int input_overflow;
    volatile int output_underflow;
    
} DualStreamAudio;

/* Function prototypes */
DualStreamAudio *dsa_create(PaDeviceIndex input_device, PaDeviceIndex output_device, 
                            int sample_rate, int input_channels, int output_channels,
                            unsigned int frames_per_buffer);
void dsa_destroy(DualStreamAudio *dsa);
PaError dsa_start(DualStreamAudio *dsa);
PaError dsa_stop(DualStreamAudio *dsa);
PaError dsa_wait_for_ready(DualStreamAudio *dsa, unsigned int timeout_ms);
int dsa_has_overflow(DualStreamAudio *dsa);
int dsa_has_underflow(DualStreamAudio *dsa);
int dsa_get_ring_buffer_level(DualStreamAudio *dsa);

/* Ring buffer operations */
int dsa_ring_buffer_write(DualStreamAudio *dsa, const float *data, int count);
int dsa_ring_buffer_read(DualStreamAudio *dsa, float *data, int count);

#endif /* DUAL_STREAM_AUDIO_H */
