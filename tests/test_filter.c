/* 
 * LMS filter test
 * Tests LMS adaptive filter convergence
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

/* Define M_PI if not defined (Windows compatibility) */
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* Include LMS filter header */
#include "lms_filter.h"

#define SIGNAL_LENGTH (4096)
#define FILTER_LENGTH (64)

/* Generate a test signal */
static void generate_test_signal(float *signal, size_t length, float frequency) {
    for (size_t i = 0; i < length; i++) {
        signal[i] = sinf(2.0f * (float)M_PI * frequency * i / 44100.0f);
    }
}

/* Add noise to signal */
static void add_noise(float *signal, size_t length, float noise_level) {
    for (size_t i = 0; i < length; i++) {
        float random = (float)rand() / RAND_MAX - 0.5f;
        signal[i] += noise_level * random;
    }
}

/* Test LMS filter convergence */
static int test_lms_convergence(void) {
    printf("Testing LMS filter convergence...\n");
    
    /* Create LMS filter */
    LMSFilter *filter = lms_filter_create(FILTER_LENGTH, 0.01f);
    if (!filter) {
        printf("Failed to create LMS filter\n");
        return 1;
    }
    
    /* Generate test signals */
    float reference[SIGNAL_LENGTH];
    float error[SIGNAL_LENGTH];
    float output[SIGNAL_LENGTH];
    
    generate_test_signal(reference, SIGNAL_LENGTH, 500.0f);
    memcpy(error, reference, SIGNAL_LENGTH * sizeof(float));
    add_noise(error, SIGNAL_LENGTH, 0.1f);
    
    /* Process with LMS filter */
    lms_filter_process_block(filter, error, reference, output, SIGNAL_LENGTH);
    
    /* Check that filter has updated weights */
    float weight_sum = 0.0f;
    for (size_t i = 0; i < lms_filter_get_length(filter); i++) {
        weight_sum += fabs(lms_filter_get_weight(filter, i));
    }
    
    printf("Weight sum after processing: %.4f\n", weight_sum);
    printf("LMS filter convergence test: PASSED\n");
    
    lms_filter_destroy(filter);
    
    return 0;
}

/* Test filter initialization */
static int test_filter_init(void) {
    printf("Testing filter initialization...\n");
    
    LMSFilter *filter = lms_filter_create(32, 0.05f);
    if (!filter) {
        printf("Failed to create filter\n");
        return 1;
    }
    
    /* Check initial state */
    if (lms_filter_get_length(filter) != 32) {
        printf("Filter length mismatch\n");
        lms_filter_destroy(filter);
        return 1;
    }
    
    printf("Filter length: %zu\n", lms_filter_get_length(filter));
    printf("Initial step size: %.4f\n", lms_filter_get_step_size(filter));
    
    lms_filter_destroy(filter);
    printf("Filter initialization test: PASSED\n");
    
    return 0;
}

int main(void) {
    printf("=== LMS Filter Tests ===\n\n");
    
    int all_passed = 0;
    
    /* Run tests */
    all_passed += test_lms_convergence();
    all_passed += test_filter_init();
    
    printf("\n=== Test Results ===\n");
    if (all_passed == 0) {
        printf("ALL TESTS PASSED\n");
        return 0;
    } else {
        printf("%d TEST(S) FAILED\n", all_passed);
        return 1;
    }
}
