/* 
 * LMS filter header with internal declarations
 */

#ifndef LMS_FILTER_INTERNAL_H
#define LMS_FILTER_INTERNAL_H

#include "lms_filter.h"

/* Internal structures */

/* Extended LMS filter with normalization */
typedef struct {
    LMSFilter base;
    float *input_squared;  /* For adaptive step size */
    float step_size_init;  /* Initial step size for reference */
} LMSFilterNormalized;

/* Normalize filter weights */
void lms_filter_normalize_weights(LMSFilter *filter, float power);

/* Compute signal power estimate */
float lms_filter_compute_power(const float *history, size_t length);

/* Adaptive step size calculation */
float lms_filter_adaptive_step(LMSFilter *filter, float error);

/* Clamp value to range */
float lms_filter_clamp(float value, float min_val, float max_val);

#endif /* LMS_FILTER_INTERNAL_H */
