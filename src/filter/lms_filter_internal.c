/* 
 * LMS filter implementation - internal utilities
 */

#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "lms_filter_internal.h"

/* Normalize filter weights */
void lms_filter_normalize_weights(LMSFilter *filter, float power) {
    if (!filter || power <= 0.0f) return;
    
    float norm = sqrtf(power);
    for (size_t i = 0; i < filter->filter_length; i++) {
        filter->weights[i] /= norm;
    }
}

/* Compute signal power estimate */
float lms_filter_compute_power(const float *signal, size_t length) {
    if (!signal || length == 0) return 0.0f;
    
    float sum = 0.0f;
    for (size_t i = 0; i < length; i++) {
        sum += signal[i] * signal[i];
    }
    
    return sum / length;
}

/* Clamp value to range */
float lms_filter_clamp(float value, float min_val, float max_val) {
    if (value < min_val) return min_val;
    if (value > max_val) return max_val;
    return value;
}

/* Get filter weight at position */
float lms_filter_get_weight_at(const LMSFilter *filter, size_t pos) {
    if (!filter || pos >= filter->filter_length) return 0.0f;
    return filter->weights[pos];
}

/* Set filter weight at position */
void lms_filter_set_weight_at(LMSFilter *filter, size_t pos, float value) {
    if (!filter || pos >= filter->filter_length) return;
    filter->weights[pos] = value;
}
