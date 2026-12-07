/* 
 * Delay estimator header with internal declarations
 */

#ifndef DELAY_ESTIMATOR_INTERNAL_H
#define DELAY_ESTIMATOR_INTERNAL_H

#include "delay_estimator.h"

/* Internal structures and functions */

/* Circular buffer implementation */
typedef struct {
    float *buffer;
    size_t size;
    size_t pos;
} CircularBuffer;

/* Initialize circular buffer */
CircularBuffer *circular_buffer_create(size_t size);

/* Free circular buffer */
void circular_buffer_free(CircularBuffer *buffer);

/* Push sample to buffer */
void circular_buffer_push(CircularBuffer *buffer, float sample);

/* Get sample from buffer */
float circular_buffer_get(CircularBuffer *buffer, size_t offset);

#endif /* DELAY_ESTIMATOR_INTERNAL_H */