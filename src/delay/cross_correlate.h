/* 
 * Cross-correlation based delay estimation
 * Estimates time delay between two signals using cross-correlation
 */

#ifndef CROSS_CORRELATE_H
#define CROSS_CORRELATE_H

#include <stddef.h>
#include <stdint.h>

/* Cross-correlation result */
typedef struct {
    float *correlation;   /* Correlation values */
    size_t length;        /* Number of correlation values */
    int peak_index;       /* Index of peak correlation */
    float peak_value;     /* Peak correlation value */
    float delay_samples;  /* Delay in samples (sub-sample precise) */
} CrossCorrelationResult;

/* Cross-correlation configuration */
typedef struct {
    size_t max_lag;       /* Maximum lag to search (in samples) */
    int use_normalization; /* Normalize correlation */
    int use_window;       /* Apply Hanning window to input */
    int sub_sample_interp; /* Enable sub-sample interpolation */
} CrossCorrelationConfig;

/* Initialize configuration with defaults */
void cross_correlate_init_config(CrossCorrelationConfig *config);

/* Compute cross-correlation between two signals */
CrossCorrelationResult cross_correlate(
    const float *signal1,
    const float *signal2,
    size_t length,
    const CrossCorrelationConfig *config
);

/* Free results from cross-correlation */
void cross_correlate_free(CrossCorrelationResult *result);

/* Estimate delay in samples (with sub-sample precision) */
float cross_correlate_estimate_delay(
    const float *reference,
    const float *late_signal,
    size_t length,
    size_t max_lag
);

/* Fast cross-correlation using FFT (for large signals) */
CrossCorrelationResult cross_correlate_fft(
    const float *signal1,
    const float *signal2,
    size_t length,
    const CrossCorrelationConfig *config
);

#endif /* CROSS_CORRELATE_H */