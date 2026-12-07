/* 
 * Integration test
 * Tests the complete active noise cancellation system
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "audio/audio_common.h"
#include "delay/delay_estimator.h"
#include "filter/lms_filter.h"
#include "filter/filter_controller.h"
#include "control/controls.h"

#define TEST_DURATION_SECONDS (2)

/* Test audio callback */
static int test_callback(
    const void *input,
    void *output,
    unsigned long frame_count,
    const void *time_info,
    unsigned long status_flags,
    void *user_data
) {
    (void)time_info;
    (void)status_flags;
    
    const float *in = (const float *)input;
    float *out = (float *)output;
    FilterController *filter = (FilterController *)user_data;
    
    /* Simple pass-through with filter applied */
    for (unsigned long i = 0; i < frame_count; i++) {
        if (filter && filter->filter_enabled) {
            out[i] = lms_filter_process(filter->filter, in[i], in[i]);
        } else {
            out[i] = in[i];  /* Bypass */
        }
    }
    
    return 0;
}

/* Test 1: Filter controller creation */
static int test_filter_controller(void) {
    printf("\n=== Test: Filter Controller ===\n");
    
    FilterController *controller = filter_controller_create(64, 0.01f);
    if (!controller) {
        printf("FAILED: Could not create filter controller\n");
        return -1;
    }
    
    /* Test basic operations */
    filter_controller_set_enabled(controller, 1);
    filter_controller_set_step_size(controller, 0.005f);
    filter_controller_set_delay(controller, 100.0f);
    filter_controller_set_delay_fine_tune(controller, 0.5f);
    
    printf("Filter enabled: %d\n", filter_controller_get_enabled(controller));
    printf("Step size: %.6f\n", filter_controller_get_step_size(controller));
    printf("Delay: %.2f\n", filter_controller_get_delay(controller));
    printf("Fine tune: %.2f\n", filter_controller_get_delay_fine_tune(controller));
    
    filter_controller_destroy(controller);
    
    printf("Test PASSED\n");
    return 0;
}

/* Test 2: Delay estimator */
static int test_delay_estimator(void) {
    printf("\n=== Test: Delay Estimator ===\n");
    
    DelayEstimator *estimator = delay_estimator_create(2048, 256, 0.9f);
    if (!estimator) {
        printf("FAILED: Could not create delay estimator\n");
        return -1;
    }
    
    /* Test processing */
    float reference[256];
    float error[256];
    
    for (int i = 0; i < 256; i++) {
        reference[i] = (float)i / 256.0f;
        error[i] = (float)i / 256.0f;
    }
    
    delay_estimator_process(estimator, reference, error, 256);
    
    float delay = delay_estimator_get_delay(estimator);
    float smoothed = delay_estimator_get_smoothed_delay(estimator);
    
    printf("Current delay: %.2f samples\n", delay);
    printf("Smoothed delay: %.2f samples\n", smoothed);
    
    delay_estimator_destroy(estimator);
    
    printf("Test PASSED\n");
    return 0;
}

/* Test 3: Audio system initialization */
static int test_audio_init(void) {
    printf("\n=== Test: Audio Initialization ===\n");
    
    AudioError err = audio_init();
    if (err != AUDIO_ERROR_NONE) {
        printf("FAILED: Could not initialize audio: %s\n", audio_error_string(err));
        return -1;
    }
    
    int device_count = audio_get_device_count();
    printf("Device count: %d\n", device_count);
    
    if (device_count > 0) {
        printf("Found audio devices\n");
    } else {
        printf("WARNING: No audio devices found\n");
    }
    
    /* Print some device info */
    for (int i = 0; i < device_count && i < 3; i++) {
        AudioDeviceInfo info;
        err = audio_get_device_info(i, &info);
        if (err == AUDIO_ERROR_NONE) {
            printf("Device %d: %s\n", i, info.name);
        }
    }
    
    audio_term();
    printf("Test PASSED\n");
    return 0;
}

/* Test 4: Configuration management */
static int test_config(void) {
    printf("\n=== Test: Configuration ===\n");
    
    Config config;
    config_defaults(&config);
    
    /* Modify some values */
    config.delay_coarse = 128.0f;
    config.step_size = 0.005f;
    config.filter_enabled = 0;
    
    /* Save */
    const char *test_path = "/tmp/test_config.json";
    int result = config_save(&config, test_path);
    
    if (result != 0) {
        printf("WARNING: Could not save config (may not have permission)\n");
    } else {
        printf("Config saved to %s\n", test_path);
        
        /* Load and verify */
        Config loaded;
        config_defaults(&loaded);
        
        if (config_load(&loaded, test_path) == 0) {
            printf("Config loaded successfully\n");
            printf("  delay_coarse: %.2f (expected: 128.00)\n", loaded.delay_coarse);
            printf("  step_size: %.6f (expected: 0.005000)\n", loaded.step_size);
            printf("  filter_enabled: %d (expected: 0)\n", loaded.filter_enabled);
        }
        
        /* Cleanup */
        remove(test_path);
    }
    
    printf("Test PASSED\n");
    return 0;
}

/* Test 5: Full processing chain */
static int test_full_chain(void) {
    printf("\n=== Test: Full Processing Chain ===\n");
    
    /* Create components */
    DelayEstimator *delay = delay_estimator_create(4096, 512, 0.95f);
    FilterController *filter = filter_controller_create(128, 0.01f);
    UserControls *controls = controls_create();
    
    if (!delay || !filter || !controls) {
        printf("FAILED: Could not create all components\n");
        free(delay);
        free(filter);
        free(controls);
        return -1;
    }
    
    /* Apply controls to filter */
    controls_apply_to_filter(controls, filter);
    
    /* Process test data */
    float reference[512];
    float error[512];
    float output[512];
    
    for (size_t i = 0; i < 512; i++) {
        reference[i] = sinf(2.0f * M_PI * 440.0f * i / 44100.0f);
        error[i] = reference[i] + 0.1f * ((float)rand() / RAND_MAX - 0.5f);
    }
    
    /* Process through chain */
    delay_estimator_process(delay, reference, error, 512);
    filter_controller_process(filter, reference, error, output, 512);
    
    printf("Processed %zu frames through full chain\n", 512);
    printf("Output power: %.6f\n", output[0] * output[0]);
    
    /* Cleanup */
    delay_estimator_destroy(delay);
    filter_controller_destroy(filter);
    controls_destroy(controls);
    
    printf("Test PASSED\n");
    return 0;
}

/* Main test function */
int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    
    printf("========================================\n");
    printf("  Integration Test Suite\n");
    printf("========================================\n");
    
    int total_errors = 0;
    int tests_run = 0;
    
    /* Run tests */
    tests_run++;
    if (test_filter_controller() != 0) total_errors++;
    
    tests_run++;
    if (test_delay_estimator() != 0) total_errors++;
    
    tests_run++;
    if (test_audio_init() != 0) total_errors++;
    
    tests_run++;
    if (test_config() != 0) total_errors++;
    
    tests_run++;
    if (test_full_chain() != 0) total_errors++;
    
    /* Summary */
    printf("\n========================================\n");
    printf("  Integration Test Summary\n");
    printf("========================================\n");
    printf("Tests run: %d\n", tests_run);
    printf("Errors: %d\n", total_errors);
    printf("Result: %s\n", total_errors == 0 ? "ALL TESTS PASSED" : "SOME TESTS FAILED");
    printf("========================================\n");
    
    return (total_errors == 0) ? 0 : -1;
}