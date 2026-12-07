/* 
 * Cross-correlation header with internal declarations
 */

#ifndef CROSS_CORRELATE_INTERNAL_H
#define CROSS_CORRELATE_INTERNAL_H

#include "cross_correlate.h"

/* Internal function declarations */

/* Compute correlation for single lag */
float cross_correlate_single_lag(
    const float *signal1,
    const float *signal2,
    size_t length,
    int32_t lag,
    const CrossCorrelationConfig *config
);

/* Find peak in correlation array */
int find_correlation_peak(
    const float *correlation,
    size_t length,
    float *peak_value
);

/* Parabolic interpolation for sub-sample precision */
float parabolic_interpolation(
    float y_minus_1,
    float y_zero,
    float y_plus_1,
    float *peak_value
);

/* Compute Hanning window coefficients */
void compute_hanning_window(float *window, size_t length);

#endif /* CROSS_CORRELATE_INTERNAL_H */