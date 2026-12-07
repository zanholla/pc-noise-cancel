/* 
 * Delay estimator implementation - internal utilities
 */

#include <stdlib.h>
#include <string.h>
#include "delay_estimator_internal.h"

/* Create circular buffer */
CircularBuffer *circular_buffer_create(size_t size) {
    CircularBuffer *buffer = (CircularBuffer *)malloc(sizeof(CircularBuffer));
    if (!buffer) return NULL;
    
    buffer->buffer = (float *)calloc(size, sizeof(float));
    if (!buffer->buffer) {
        free(buffer);
        return NULL;
    }
    
    buffer->size = size;
    buffer->pos = 0;
    
    return buffer;
}

/* Free circular buffer */
void circular_buffer_free(CircularBuffer *buffer) {
    if (buffer) {
        if (buffer->buffer) {
            free(buffer->buffer);
        }
        free(buffer);
    }
}

/* Push sample to buffer */
void circular_buffer_push(CircularBuffer *buffer, float sample) {
    if (!buffer || !buffer->buffer) return;
    
    buffer->buffer[buffer->pos] = sample;
    buffer->pos = (buffer->pos + 1) % buffer->size;
}

/* Get sample from buffer */
float circular_buffer_get(CircularBuffer *buffer, size_t offset) {
    if (!buffer || !buffer->buffer) return 0.0f;
    
    size_t idx = (buffer->pos - offset - 1) % buffer->size;
    if (idx >= buffer->size) {
        idx += buffer->size;
    }
    return buffer->buffer[idx];
}
