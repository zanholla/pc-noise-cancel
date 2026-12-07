/* 
 * LMS (Least Mean Squares) adaptive filter
 * Implements adaptive noise cancellation using LMS algorithm
 */

#ifndef LMS_FILTER_H
#define LMS_FILTER_H

#include <stddef.h>
#include <stdint.h>

/* LMS filter state */
typedef struct {
    /* Configuration */
    size_t filter_length;     /* Number of filter taps */
    float step_size;          /* Learning rate (mu) */
    float leak_factor;        /* Leaky LMS factor (0-1) */
    
    /* State */
    float *weights;           /* Filter coefficients */
    float *history;           /* Input history buffer */
    size_t history_pos;       /* Current position in history */
    float *history_squared;   /* Squared history for normalization */
    
    /* Statistics */
    float power_estimate;     /* Input signal power estimate */
    float convergence_metric; /* Convergence indicator */
    size_t update_count;      /* Number of updates performed */
} LMSFilter;

/* Initialize LMS filter */
LMSFilter *lms_filter_create(size_t filter_length, float step_size);

/* Free LMS filter */
void lms_filter_destroy(LMSFilter *filter);

/* Process single sample */
float lms_filter_process(LMSFilter *filter, float input, float reference);

/* Process multiple samples */
void lms_filter_process_block(
    LMSFilter *filter,
    const float *input,
    const float *reference,
    float *output,
    size_t frame_count
);

/* Get filter weight */
float lms_filter_get_weight(const LMSFilter *filter, size_t tap);

/* Set filter weight */
void lms_filter_set_weight(LMSFilter *filter, size_t tap, float value);

/* Get filter length */
size_t lms_filter_get_length(const LMSFilter *filter);

/* Reset filter */
void lms_filter_reset(LMSFilter *filter);

/* Set step size */
void lms_filter_set_step_size(LMSFilter *filter, float step_size);

/* Get step size */
float lms_filter_get_step_size(const LMSFilter *filter);

#endif /* LMS_FILTER_H */