/* 
 * Delay estimator implementation
 * Tracks delay and provides smoothed estimates
 */

#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "delay_estimator.h"

/* Create delay estimator */
DelayEstimator *delay_estimator_create(
    size_t buffer_size,
    size_t max_lag,
    float smoothing_factor
) {
    DelayEstimator *estimator = (DelayEstimator *)malloc(sizeof(DelayEstimator));
    if (!estimator) return NULL;
    
    /* Allocate buffers */
    estimator->reference_buffer = (float *)calloc(buffer_size, sizeof(float));
    if (!estimator->reference_buffer) {
        free(estimator);
        return NULL;
    }
    
    estimator->error_buffer = (float *)calloc(buffer_size, sizeof(float));
    if (!estimator->error_buffer) {
        free(estimator->reference_buffer);
        free(estimator);
        return NULL;
    }
    
    /* Initialize configuration */
    estimator->buffer_size = buffer_size;
    estimator->max_lag = max_lag;
    estimator->smoothing_factor = smoothing_factor;
    estimator->buffer_pos = 0;
    estimator->current_delay = 0.0f;
    estimator->smoothed_delay = 0.0f;
    estimator->last_delay_update = 0.0f;
    estimator->delay_valid = 0;
    estimator->update_interval = 100;
    estimator->frames_since_update = 0;
    
    return estimator;
}

/* Free delay estimator */
void delay_estimator_destroy(DelayEstimator *estimator) {
    if (estimator) {
        if (estimator->reference_buffer) {
            free(estimator->reference_buffer);
        }
        if (estimator->error_buffer) {
            free(estimator->error_buffer);
        }
        free(estimator);
    }
}

/* Process audio frames */
void delay_estimator_process(
    DelayEstimator *estimator,
    const float *reference,
    const float *error,
    size_t frame_count
) {
    if (!estimator || !reference || !error) return;
    
    /* Copy samples to circular buffer */
    for (size_t i = 0; i < frame_count; i++) {
        estimator->reference_buffer[estimator->buffer_pos] = reference[i];
        estimator->error_buffer[estimator->buffer_pos] = error[i];
        estimator->buffer_pos = (estimator->buffer_pos + 1) % estimator->buffer_size;
    }
    
    /* Update delay estimate periodically */
    estimator->frames_since_update += frame_count;
    if (estimator->frames_since_update >= estimator->update_interval) {
        estimator->frames_since_update = 0;
        
        /* Estimate delay using cross-correlation */
        size_t buffer_len = estimator->buffer_size;
        size_t max_lag = estimator->max_lag;
        
        /* Use the most recent portion of the buffers */
        size_t estimate_len = buffer_len < 2048 ? buffer_len : 2048;
        
        float delay = cross_correlate_estimate_delay(
            estimator->reference_buffer,
            estimator->error_buffer,
            estimate_len,
            max_lag
        );
        
        /* Update current delay estimate */
        estimator->current_delay = delay;
        
        /* Smooth the delay estimate */
        if (estimator->delay_valid) {
            estimator->smoothed_delay = 
                estimator->smoothing_factor * estimator->current_delay +
                (1.0f - estimator->smoothing_factor) * estimator->smoothed_delay;
        } else {
            estimator->smoothed_delay = estimator->current_delay;
            estimator->delay_valid = 1;
        }
        
        estimator->last_delay_update = (float)estimator->frames_since_update;
    }
}

/* Get current delay estimate */
float delay_estimator_get_delay(const DelayEstimator *estimator) {
    if (!estimator) return 0.0f;
    return estimator->current_delay;
}

/* Get smoothed delay estimate */
float delay_estimator_get_smoothed_delay(const DelayEstimator *estimator) {
    if (!estimator) return 0.0f;
    return estimator->smoothed_delay;
}

/* Reset delay estimator */
void delay_estimator_reset(DelayEstimator *estimator) {
    if (!estimator) return;
    
    memset(estimator->reference_buffer, 0, estimator->buffer_size * sizeof(float));
    memset(estimator->error_buffer, 0, estimator->buffer_size * sizeof(float));
    estimator->buffer_pos = 0;
    estimator->current_delay = 0.0f;
    estimator->smoothed_delay = 0.0f;
    estimator->delay_valid = 0;
}

/* Get cross-correlation result for analysis */
const float *delay_estimator_get_correlation(
    const DelayEstimator *estimator,
    size_t *length
) {
    /* For now, return NULL - correlation result is not stored */
    if (length) {
        *length = 0;
    }
    return NULL;
}
