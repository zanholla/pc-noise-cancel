/* 
 * Delay estimation test
 * Tests cross-correlation and delay estimation accuracy
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

/* Define M_PI if not defined (Windows compatibility) */
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Include delay estimation header */
#include "cross_correlate.h"

#define SIGNAL_LENGTH (4096)
#define MAX_LAG (512)
#define DELAY_SAMPLES (100)

/* Generate a test signal */
static void generate_test_signal(float *signal, size_t length, float frequency) {
    for (size_t i = 0; i < length; i++) {
        signal[i] = sinf(2.0f * (float)M_PI * frequency * i / 44100.0f);
    }
}

int main(void) {
    printf("Testing cross-correlation...\\n\\n");
    
    float signal1[SIGNAL_LENGTH];
    float signal2[SIGNAL_LENGTH];
    
    /* Generate test signals */
    generate_test_signal(signal1, SIGNAL_LENGTH, 1000.0f);
    
    /* Copy signal1 into signal2 with a delay */
    memset(signal2, 0, sizeof(signal2));
    for (size_t i = 0; i < SIGNAL_LENGTH - DELAY_SAMPLES; i++) {
        signal2[i + DELAY_SAMPLES] = signal1[i];
    }
    
    /* Test with normalization and window disabled */
    printf("Test with normalization and window disabled:\\n");
    CrossCorrelationConfig config = {0};
    cross_correlate_init_config(&config);
    config.max_lag = MAX_LAG;
    config.use_normalization = 0;
    config.use_window = 0;
    
    CrossCorrelationResult result = cross_correlate(
        signal1, signal2, SIGNAL_LENGTH, &config
    );
    
    printf("Peak delay: %.2f samples (expected ~%d)\\n", result.delay_samples, DELAY_SAMPLES);
    printf("Peak index: %d, Peak value: %f\\n", result.peak_index, result.peak_value);
    printf("correlation[612]=%f (lag=100)\\n", result.correlation[612]);
    printf("correlation[512]=%f (lag=0)\\n", result.correlation[512]);
    
    cross_correlate_free(&result);
    
    return 0;
}
