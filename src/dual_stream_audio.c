/* 
 * Dual-Stream Audio Implementation for Windows ANC
 * Uses separate input and output streams to work around PortAudio limitation
 * 
 * For ANC with separate devices:
 * - Input stream: Captures ambient noise from microphone
 * - Output stream: Plays cancellation signal to headphones/speakers
 * - Ring buffer: Passes processed audio between the two streams
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#include "portaudio.h"
#include "dual_stream_audio.h"

/* Ring buffer for passing data between streams */
typedef struct {
    float *buffer;
    int size;
    volatile int write_pos;
    volatile int read_pos;
    CRITICAL_SECTION cs;
    HANDLE not_empty;
    HANDLE not_full;
} DsaRingBuffer;

/* Create ring buffer */
static DsaRingBuffer *ring_buffer_create(int size) {
    DsaRingBuffer *rb = (DsaRingBuffer *)malloc(sizeof(DsaRingBuffer));
    if (!rb) return NULL;
    
    rb->buffer = (float *)calloc(size, sizeof(float));
    if (!rb->buffer) {
        free(rb);
        return NULL;
    }
    
    rb->size = size;
    rb->write_pos = 0;
    rb->read_pos = 0;
    
    InitializeCriticalSection(&rb->cs);
    rb->not_empty = CreateEvent(NULL, TRUE, FALSE, NULL);
    rb->not_full = CreateEvent(NULL, TRUE, TRUE, NULL);
    
    return rb;
}

/* Destroy ring buffer */
static void ring_buffer_destroy(DsaRingBuffer *rb) {
    if (rb) {
        DeleteCriticalSection(&rb->cs);
        CloseHandle(rb->not_empty);
        CloseHandle(rb->not_full);
        free(rb->buffer);
        free(rb);
    }
}

/* Write data to ring buffer (non-blocking) */
static int ring_buffer_write(DsaRingBuffer *rb, const float *data, int count) {
    EnterCriticalSection(&rb->cs);
    
    int available = (rb->size + rb->read_pos - rb->write_pos - 1) % rb->size;
    int to_write = (count < available) ? count : available;
    
    for (int i = 0; i < to_write; i++) {
        rb->buffer[rb->write_pos] = data[i];
        rb->write_pos = (rb->write_pos + 1) % rb->size;
    }
    
    if (to_write > 0) {
        SetEvent(rb->not_empty);
    }
    
    LeaveCriticalSection(&rb->cs);
    return to_write;
}

/* Read data from ring buffer (non-blocking) */
static int ring_buffer_read(DsaRingBuffer *rb, float *data, int count) {
    EnterCriticalSection(&rb->cs);
    
    int available = (rb->size + rb->write_pos - rb->read_pos) % rb->size;
    int to_read = (count < available) ? count : available;
    
    for (int i = 0; i < to_read; i++) {
        data[i] = rb->buffer[rb->read_pos];
        rb->read_pos = (rb->read_pos + 1) % rb->size;
    }
    
    if (to_read > 0) {
        SetEvent(rb->not_full);
    }
    
    LeaveCriticalSection(&rb->cs);
    return to_read;
}

/* Check if ring buffer has data */
static int ring_buffer_has_data(DsaRingBuffer *rb) {
    EnterCriticalSection(&rb->cs);
    int available = (rb->size + rb->write_pos - rb->read_pos) % rb->size;
    LeaveCriticalSection(&rb->cs);
    return available > 0;
}

/* Create dual-stream audio */
DualStreamAudio *dsa_create(PaDeviceIndex input_device, PaDeviceIndex output_device,
                            int sample_rate, int input_channels, int output_channels,
                            unsigned int frames_per_buffer) {
    DualStreamAudio *dsa = (DualStreamAudio *)calloc(1, sizeof(DualStreamAudio));
    if (!dsa) return NULL;
    
    dsa->input_device = input_device;
    dsa->output_device = output_device;
    dsa->sample_rate = sample_rate;
    dsa->input_channels = input_channels;
    dsa->output_channels = output_channels;
    dsa->running = 0;
    dsa->input_overflow = 0;
    dsa->output_underflow = 0;
    
    /* Calculate ring buffer size (4x buffer for safety) */
    dsa->ring_buffer_size = frames_per_buffer * 4;
    dsa->ring_buffer = (float *)calloc(dsa->ring_buffer_size, sizeof(float));
    if (!dsa->ring_buffer) {
        free(dsa);
        return NULL;
    }
    
    /* Initialize synchronization primitives */
    InitializeCriticalSection(&dsa->ring_buffer_mutex);
    dsa->ring_buffer_not_empty = CreateEvent(NULL, TRUE, FALSE, NULL);
    dsa->ring_buffer_not_full = CreateEvent(NULL, TRUE, TRUE, NULL);
    
    dsa->ring_buffer_write_pos = 0;
    dsa->ring_buffer_read_pos = 0;
    
    return dsa;
}

/* Destroy dual-stream audio */
void dsa_destroy(DualStreamAudio *dsa) {
    if (dsa) {
        if (dsa->ring_buffer) free(dsa->ring_buffer);
        if (dsa->ring_buffer_not_empty) CloseHandle(dsa->ring_buffer_not_empty);
        if (dsa->ring_buffer_not_full) CloseHandle(dsa->ring_buffer_not_full);
        DeleteCriticalSection(&dsa->ring_buffer_mutex);
        free(dsa);
    }
}

/* Input stream callback - captures audio from microphone */
static int dsa_input_callback(
    const void *input,
    void *output,
    unsigned long frame_count,
    const PaStreamCallbackTimeInfo *time_info,
    PaStreamCallbackFlags status_flags,
    void *user_data
) {
    DualStreamAudio *dsa = (DualStreamAudio *)user_data;
    const float *in = (const float *)input;
    
    (void)output;
    (void)time_info;
    
    if (status_flags & paInputOverflow) {
        dsa->input_overflow = 1;
    }
    
    /* Write to ring buffer */
    EnterCriticalSection(&dsa->ring_buffer_mutex);
    
    int available = dsa->ring_buffer_size - 1 - 
                    ((dsa->ring_buffer_write_pos - dsa->ring_buffer_read_pos + dsa->ring_buffer_size) % dsa->ring_buffer_size);
    
    for (unsigned long i = 0; i < frame_count && available > 0; i++) {
        dsa->ring_buffer[dsa->ring_buffer_write_pos] = in[i];
        dsa->ring_buffer_write_pos = (dsa->ring_buffer_write_pos + 1) % dsa->ring_buffer_size;
        available--;
    }
    
    LeaveCriticalSection(&dsa->ring_buffer_mutex);
    
    /* Signal that data is available */
    SetEvent(dsa->ring_buffer_not_empty);
    
    return paContinue;
}

/* Output stream callback - plays processed audio */
static int dsa_output_callback(
    const void *input,
    void *output,
    unsigned long frame_count,
    const PaStreamCallbackTimeInfo *time_info,
    PaStreamCallbackFlags status_flags,
    void *user_data
) {
    DualStreamAudio *dsa = (DualStreamAudio *)user_data;
    float *out = (float *)output;
    
    (void)input;
    (void)time_info;
    
    if (status_flags & paOutputUnderflow) {
        dsa->output_underflow = 1;
    }
    
    /* Read from ring buffer and write to output */
    EnterCriticalSection(&dsa->ring_buffer_mutex);
    
    int available = (dsa->ring_buffer_size + dsa->ring_buffer_write_pos - dsa->ring_buffer_read_pos) % dsa->ring_buffer_size;
    
    for (unsigned long i = 0; i < frame_count; i++) {
        if (available > 0) {
            out[i] = dsa->ring_buffer[dsa->ring_buffer_read_pos];
            dsa->ring_buffer_read_pos = (dsa->ring_buffer_read_pos + 1) % dsa->ring_buffer_size;
            available--;
        } else {
            out[i] = 0.0f;  /* Silence if buffer empty */
        }
    }
    
    LeaveCriticalSection(&dsa->ring_buffer_mutex);
    
    /* Signal that buffer has space */
    SetEvent(dsa->ring_buffer_not_full);
    
    return paContinue;
}

/* Start dual-stream audio */
PaError dsa_start(DualStreamAudio *dsa) {
    PaError err;
    PaStreamParameters input_params, output_params;
    
    if (!dsa) return paInvalidDevice;
    
    /* Get device info */
    const PaDeviceInfo *input_info = Pa_GetDeviceInfo(dsa->input_device);
    const PaDeviceInfo *output_info = Pa_GetDeviceInfo(dsa->output_device);
    
    /* Configure input parameters */
    input_params.device = dsa->input_device;
    input_params.channelCount = dsa->input_channels;
    input_params.sampleFormat = paFloat32;
    input_params.suggestedLatency = input_info->defaultLowInputLatency;
    input_params.hostApiSpecificStreamInfo = NULL;
    
    /* Configure output parameters */
    output_params.device = dsa->output_device;
    output_params.channelCount = dsa->output_channels;
    output_params.sampleFormat = paFloat32;
    output_params.suggestedLatency = output_info->defaultLowOutputLatency;
    output_params.hostApiSpecificStreamInfo = NULL;
    
    printf("Opening input stream on device %d (%s)...\n", 
           dsa->input_device, input_info->name);
    printf("  Input channels: %d, Sample rate: %d Hz\n", 
           dsa->input_channels, dsa->sample_rate);
    
    /* Open input stream */
    err = Pa_OpenStream(&dsa->input_stream, &input_params, NULL,
                       dsa->sample_rate, 256, paNoFlag, dsa_input_callback, dsa);
    if (err != paNoError) {
        fprintf(stderr, "Failed to open input stream: %s\n", Pa_GetErrorText(err));
        return err;
    }
    
    printf("Input stream opened successfully\n");
    
    printf("Opening output stream on device %d (%s)...\n",
           dsa->output_device, output_info->name);
    printf("  Output channels: %d, Sample rate: %d Hz\n",
           dsa->output_channels, dsa->sample_rate);
    
    /* Open output stream */
    err = Pa_OpenStream(&dsa->output_stream, NULL, &output_params,
                       dsa->sample_rate, 256, paNoFlag, dsa_output_callback, dsa);
    if (err != paNoError) {
        fprintf(stderr, "Failed to open output stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(dsa->input_stream);
        dsa->input_stream = NULL;
        return err;
    }
    
    printf("Output stream opened successfully\n");
    
    /* Start input stream */
    err = Pa_StartStream(dsa->input_stream);
    if (err != paNoError) {
        fprintf(stderr, "Failed to start input stream: %s\n", Pa_GetErrorText(err));
        Pa_CloseStream(dsa->input_stream);
        Pa_CloseStream(dsa->output_stream);
        dsa->input_stream = NULL;
        dsa->output_stream = NULL;
        return err;
    }
    
    printf("Input stream started\n");
    
    /* Start output stream */
    err = Pa_StartStream(dsa->output_stream);
    if (err != paNoError) {
        fprintf(stderr, "Failed to start output stream: %s\n", Pa_GetErrorText(err));
        Pa_StopStream(dsa->input_stream);
        Pa_CloseStream(dsa->input_stream);
        Pa_CloseStream(dsa->output_stream);
        dsa->input_stream = NULL;
        dsa->output_stream = NULL;
        return err;
    }
    
    printf("Output stream started\n");
    dsa->running = 1;
    return paNoError;
}

/* Stop dual-stream audio */
PaError dsa_stop(DualStreamAudio *dsa) {
    if (!dsa) return paInvalidDevice;
    
    if (dsa->input_stream) {
        Pa_StopStream(dsa->input_stream);
        Pa_CloseStream(dsa->input_stream);
        dsa->input_stream = NULL;
    }
    
    if (dsa->output_stream) {
        Pa_StopStream(dsa->output_stream);
        Pa_CloseStream(dsa->output_stream);
        dsa->output_stream = NULL;
    }
    
    dsa->running = 0;
    return paNoError;
}

/* Wait for streams to be ready */
PaError dsa_wait_for_ready(DualStreamAudio *dsa, unsigned int timeout_ms) {
    if (!dsa) return paInvalidDevice;
    
    DWORD result = WaitForSingleObject(dsa->ring_buffer_not_empty, timeout_ms);
    if (result == WAIT_TIMEOUT) {
        return paTimedOut;
    }
    return paNoError;
}

/* Check for overflow */
int dsa_has_overflow(DualStreamAudio *dsa) {
    if (!dsa) return 0;
    return dsa->input_overflow;
}

/* Check for underflow */
int dsa_has_underflow(DualStreamAudio *dsa) {
    if (!dsa) return 0;
    return dsa->output_underflow;
}

/* Get ring buffer level (0-100%) */
int dsa_get_ring_buffer_level(DualStreamAudio *dsa) {
    if (!dsa) return 0;
    
    EnterCriticalSection(&dsa->ring_buffer_mutex);
    int available = (dsa->ring_buffer_size + dsa->ring_buffer_write_pos - dsa->ring_buffer_read_pos) % dsa->ring_buffer_size;
    LeaveCriticalSection(&dsa->ring_buffer_mutex);
    
    return (available * 100) / dsa->ring_buffer_size;
}

/* Write to ring buffer (called from input callback) */
int dsa_ring_buffer_write(DualStreamAudio *dsa, const float *data, int count) {
    if (!dsa || !data) return 0;
    
    EnterCriticalSection(&dsa->ring_buffer_mutex);
    
    int available = dsa->ring_buffer_size - 1 - 
                    ((dsa->ring_buffer_write_pos - dsa->ring_buffer_read_pos + dsa->ring_buffer_size) % dsa->ring_buffer_size);
    int to_write = (count < available) ? count : available;
    
    for (int i = 0; i < to_write; i++) {
        dsa->ring_buffer[dsa->ring_buffer_write_pos] = data[i];
        dsa->ring_buffer_write_pos = (dsa->ring_buffer_write_pos + 1) % dsa->ring_buffer_size;
    }
    
    SetEvent(dsa->ring_buffer_not_empty);
    LeaveCriticalSection(&dsa->ring_buffer_mutex);
    
    return to_write;
}

/* Read from ring buffer (called from output callback) */
int dsa_ring_buffer_read(DualStreamAudio *dsa, float *data, int count) {
    if (!dsa || !data) return 0;
    
    EnterCriticalSection(&dsa->ring_buffer_mutex);
    
    int available = (dsa->ring_buffer_size + dsa->ring_buffer_write_pos - dsa->ring_buffer_read_pos) % dsa->ring_buffer_size;
    int to_read = (count < available) ? count : available;
    
    for (int i = 0; i < to_read; i++) {
        data[i] = dsa->ring_buffer[dsa->ring_buffer_read_pos];
        dsa->ring_buffer_read_pos = (dsa->ring_buffer_read_pos + 1) % dsa->ring_buffer_size;
    }
    
    SetEvent(dsa->ring_buffer_not_full);
    LeaveCriticalSection(&dsa->ring_buffer_mutex);
    
    return to_read;
}
