/* 
 * Delay estimator module
 * Tracks and estimates audio delay for noise cancellation
 */

#ifndef DELAY_ESTIMATOR_H
#define DELAY_ESTIMATOR_H

#include "audio_common.h"
#include "cross_correlate.h"
#include <stddef.h>
#include <stdint.h>

/* Delay estimator state */
typedef struct {
    /* Configuration */
    size_t buffer_size;           /* Size of delay estimation buffer */
    size_t max_lag;               /* Maximum lag for correlation */
    float smoothing_factor;       /* For delay smoothing (0-1) */
    
    /* State */
    float *reference_buffer;      /* Circular buffer for reference signal */
    float *error_buffer;          /* Circular buffer for error signal */
    size_t buffer_pos;            /* Current write position */
    
    /* Results */
    float current_delay;          /* Current delay estimate */
    float smoothed_delay;         /* Smoothed delay estimate */
    float last_delay_update;      /* Time of last delay update */
    int delay_valid;              /* Whether delay estimate is valid */
    
    /* Tracking */
    size_t update_interval;       /* Frames between delay updates */
    size_t frames_since_update;   /* Frames since last update */
} DelayEstimator;

/* Initialize delay estimator */
DelayEstimator *delay_estimator_create(
    size_t buffer_size,
    size_t max_lag,
    float smoothing_factor
);

/* Free delay estimator */
void delay_estimator_destroy(DelayEstimator *estimator);

/* Process audio frames */
void delay_estimator_process(
    DelayEstimator *estimator,
    const float *reference,
    const float *error,
    size_t frame_count
);

/* Get current delay estimate */
float delay_estimator_get_delay(const DelayEstimator *estimator);

/* Get smoothed delay estimate */
float delay_estimator_get_smoothed_delay(const DelayEstimator *estimator);

/* Reset delay estimator */
void delay_estimator_reset(DelayEstimator *estimator);

/* Get cross-correlation result for analysis */
const float *delay_estimator_get_correlation(
    const DelayEstimator *estimator,
    size_t *length
);

#endif /* DELAY_ESTIMATOR_H */
