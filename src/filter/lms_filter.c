/* 
 * LMS filter implementation
 * Adaptive filter for noise cancellation
 */

#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "lms_filter.h"

/* Create LMS filter */
LMSFilter *lms_filter_create(size_t filter_length, float step_size) {
    LMSFilter *filter = (LMSFilter *)malloc(sizeof(LMSFilter));
    if (!filter) return NULL;
    
    /* Allocate memory */
    filter->weights = (float *)calloc(filter_length, sizeof(float));
    filter->history = (float *)calloc(filter_length, sizeof(float));
    filter->history_squared = (float *)calloc(filter_length, sizeof(float));
    
    if (!filter->weights || !filter->history || !filter->history_squared) {
        if (filter->weights) free(filter->weights);
        if (filter->history) free(filter->history);
        if (filter->history_squared) free(filter->history_squared);
        free(filter);
        return NULL;
    }
    
    /* Initialize configuration */
    filter->filter_length = filter_length;
    filter->step_size = step_size;
    filter->leak_factor = 0.999f;
    filter->history_pos = 0;
    filter->power_estimate = 1.0f;
    filter->convergence_metric = 0.0f;
    filter->update_count = 0;
    
    return filter;
}

/* Free LMS filter */
void lms_filter_destroy(LMSFilter *filter) {
    if (filter) {
        if (filter->weights) free(filter->weights);
        if (filter->history) free(filter->history);
        if (filter->history_squared) free(filter->history_squared);
        free(filter);
    }
}

/* Process single sample */
float lms_filter_process(LMSFilter *filter, float input, float reference) {
    if (!filter || filter->filter_length == 0) return 0.0f;
    
    /* Update history buffer */
    filter->history[filter->history_pos] = reference;
    filter->history_squared[filter->history_pos] = reference * reference;
    
    /* Update power estimate */
    filter->power_estimate = filter->leak_factor * filter->power_estimate +
        (1.0f - filter->leak_factor) * filter->history_squared[filter->history_pos];
    
    /* Compute filtered output */
    float output = 0.0f;
    size_t history_idx = filter->history_pos;
    
    for (size_t i = 0; i < filter->filter_length; i++) {
        output += filter->weights[i] * filter->history[history_idx];
        history_idx = (history_idx + filter->filter_length - 1) % filter->filter_length;
    }
    
    /* Update filter weights (LMS algorithm) */
    float error = input - output;
    float step = filter->step_size / (filter->power_estimate + 1e-10f);
    
    history_idx = filter->history_pos;
    for (size_t i = 0; i < filter->filter_length; i++) {
        filter->weights[i] += step * error * filter->history[history_idx];
        history_idx = (history_idx + filter->filter_length - 1) % filter->filter_length;
    }
    
    /* Update position */
    filter->history_pos = (filter->history_pos + 1) % filter->filter_length;
    filter->update_count++;
    
    return output;
}

/* Process multiple samples */
void lms_filter_process_block(
    LMSFilter *filter,
    const float *input,
    const float *reference,
    float *output,
    size_t frame_count
) {
    if (!filter || !input || !reference || !output) return;
    
    for (size_t i = 0; i < frame_count; i++) {
        output[i] = lms_filter_process(filter, input[i], reference[i]);
    }
}

/* Get filter weight */
float lms_filter_get_weight(const LMSFilter *filter, size_t tap) {
    if (!filter || tap >= filter->filter_length) return 0.0f;
    return filter->weights[tap];
}

/* Set filter weight */
void lms_filter_set_weight(LMSFilter *filter, size_t tap, float value) {
    if (!filter || tap >= filter->filter_length) return;
    filter->weights[tap] = value;
}

/* Get filter length */
size_t lms_filter_get_length(const LMSFilter *filter) {
    if (!filter) return 0;
    return filter->filter_length;
}

/* Reset filter */
void lms_filter_reset(LMSFilter *filter) {
    if (!filter) return;
    
    memset(filter->weights, 0, filter->filter_length * sizeof(float));
    memset(filter->history, 0, filter->filter_length * sizeof(float));
    memset(filter->history_squared, 0, filter->filter_length * sizeof(float));
    filter->history_pos = 0;
    filter->power_estimate = 1.0f;
    filter->convergence_metric = 0.0f;
    filter->update_count = 0;
}

/* Set step size */
void lms_filter_set_step_size(LMSFilter *filter, float step_size) {
    if (!filter) return;
    filter->step_size = step_size;
}

/* Get step size */
float lms_filter_get_step_size(const LMSFilter *filter) {
    if (!filter) return 0.0f;
    return filter->step_size;
}
