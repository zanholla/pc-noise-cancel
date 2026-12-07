/* 
 * Cross-correlation implementation
 * Computes cross-correlation for delay estimation
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "cross_correlate.h"

/* Define M_PI if not defined (Windows compatibility) */
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Hanning window coefficients */
static void compute_hanning_window(float *window, size_t length) {
    for (size_t i = 0; i < length; i++) {
        window[i] = 0.5f * (1.0f - cosf(2.0f * (float)M_PI * i / (length - 1)));
    }
}

/* Initialize configuration with defaults */
void cross_correlate_init_config(CrossCorrelationConfig *config) {
    if (!config) return;
    
    config->max_lag = 1024;
    config->use_normalization = 1;
    config->use_window = 1;
    config->sub_sample_interp = 1;
}

/* Compute cross-correlation between two signals */
CrossCorrelationResult cross_correlate(
    const float *signal1,
    const float *signal2,
    size_t length,
    const CrossCorrelationConfig *config
) {
    CrossCorrelationResult result;
    memset(&result, 0, sizeof(result));
    
    if (!signal1 || !signal2 || length == 0 || !config) {
        return result;
    }
    
    /* Allocate correlation buffer */
    size_t result_length = 2 * config->max_lag + 1;
    result.correlation = (float *)calloc(result_length, sizeof(float));
    if (!result.correlation) {
        return result;
    }
    result.length = result_length;
    
    /* Compute correlation for each lag */
    for (int lag = -(int)config->max_lag; lag <= (int)config->max_lag; lag++) {
        int idx = lag + config->max_lag;
        float sum = 0.0f;
        
        for (size_t i = 0; i < length; i++) {
            int j = i + lag;
            if (j >= 0 && j < (int)length) {
                float s1 = signal1[i];
                float s2 = signal2[j];
                
                if (config->use_window) {
                    s1 *= 0.5f * (1.0f - cosf(2.0f * (float)M_PI * i / (length - 1)));
                    s2 *= 0.5f * (1.0f - cosf(2.0f * (float)M_PI * j / (length - 1)));
                }
                
                sum += s1 * s2;
            }
        }
        
        if (config->use_normalization) {
            float norm = sqrtf((length - abs(lag)) * 0.5f);
            if (norm > 0.001f) {
                result.correlation[idx] = sum / norm;
            } else {
                result.correlation[idx] = 0.0f;
            }
        } else {
            result.correlation[idx] = sum;
        }
    }
    
    /* Find peak */
    result.peak_index = 0;
    result.peak_value = result.correlation[0];
    for (size_t i = 1; i < result.length; i++) {
        if (result.correlation[i] > result.peak_value) {
            result.peak_value = result.correlation[i];
            result.peak_index = (int)i;
        }
    }
    
    /* Calculate delay in samples */
    result.delay_samples = (float)(result.peak_index - config->max_lag);
    
    /* Sub-sample interpolation if enabled */
    if (config->sub_sample_interp && result.peak_index > 0 && result.peak_index < (int)result.length - 1) {
        float y0 = result.correlation[result.peak_index - 1];
        float y1 = result.correlation[result.peak_index];
        float y2 = result.correlation[result.peak_index + 1];
        
        /* Quadratic interpolation */
        float delta = 0.5f * (y0 - y2) / (y0 - 2.0f * y1 + y2 + 0.001f);
        if (delta > -0.5f && delta < 0.5f) {
            result.delay_samples += delta;
        }
    }
    
    return result;
}

/* Free results from cross-correlation */
void cross_correlate_free(CrossCorrelationResult *result) {
    if (result && result->correlation) {
        free(result->correlation);
        result->correlation = NULL;
        result->length = 0;
    }
}

/* Estimate delay in samples (with sub-sample precision) */
float cross_correlate_estimate_delay(
    const float *reference,
    const float *late_signal,
    size_t length,
    size_t max_lag
) {
    CrossCorrelationConfig config = {0};
    cross_correlate_init_config(&config);
    config.max_lag = max_lag;
    
    CrossCorrelationResult result = cross_correlate(reference, late_signal, length, &config);
    float delay = result.delay_samples;
    cross_correlate_free(&result);
    
    return delay;
}

/* Fast cross-correlation using FFT (for large signals) */
CrossCorrelationResult cross_correlate_fft(
    const float *signal1,
    const float *signal2,
    size_t length,
    const CrossCorrelationConfig *config
) {
    /* For now, fall back to direct computation */
    return cross_correlate(signal1, signal2, length, config);
}
