/* 
 * Filter controller implementation
 * Manages filter operation and real-time controls
 */

#include <stdlib.h>
#include <string.h>
#include "filter_controller.h"
#include "lms_filter_internal.h"

/* Create filter controller */
FilterController *filter_controller_create(
    size_t filter_length,
    float initial_step_size
) {
    FilterController *controller = (FilterController *)malloc(sizeof(FilterController));
    if (!controller) return NULL;
    
    /* Create LMS filter */
    controller->filter = lms_filter_create(filter_length, initial_step_size);
    if (!controller->filter) {
        free(controller);
        return NULL;
    }
    
    /* Initialize configuration */
    controller->step_size = initial_step_size;
    controller->min_step_size = 0.0001f;
    controller->max_step_size = 0.1f;
    controller->delay_compensation = 0.0f;
    controller->delay_fine_tune = 0.0f;
    controller->filter_enabled = 1;
    controller->auto_tune = 0;
    
    return controller;
}

/* Free filter controller */
void filter_controller_destroy(FilterController *controller) {
    if (controller) {
        if (controller->filter) {
            lms_filter_destroy(controller->filter);
        }
        free(controller);
    }
}

/* Process audio with filter controller */
void filter_controller_process(
    FilterController *controller,
    const float *reference,
    const float *error,
    float *output,
    size_t frame_count
) {
    if (!controller || !controller->filter || !reference || !error || !output) return;
    
    if (!controller->filter_enabled) {
        /* Pass through without filtering */
        for (size_t i = 0; i < frame_count; i++) {
            output[i] = error[i];
        }
        return;
    }
    
    lms_filter_process_block(
        controller->filter,
        error,
        reference,
        output,
        frame_count
    );
}

/* Get filtered output */
float filter_controller_get_filtered(const FilterController *controller) {
    if (!controller || !controller->filter) return 0.0f;
    return lms_filter_get_weight(controller->filter, 0);
}

/* Control functions */
void filter_controller_set_enabled(FilterController *controller, int enabled) {
    if (!controller) return;
    controller->filter_enabled = enabled;
}

int filter_controller_get_enabled(const FilterController *controller) {
    if (!controller) return 0;
    return controller->filter_enabled;
}

void filter_controller_set_step_size(FilterController *controller, float step_size) {
    if (!controller || !controller->filter) return;
    
    /* Clamp to valid range */
    float clamped = lms_filter_clamp(step_size, controller->min_step_size, controller->max_step_size);
    controller->step_size = clamped;
    lms_filter_set_step_size(controller->filter, clamped);
}

float filter_controller_get_step_size(const FilterController *controller) {
    if (!controller) return 0.0f;
    return controller->step_size;
}

void filter_controller_set_delay(FilterController *controller, float delay) {
    if (!controller) return;
    controller->delay_compensation = delay;
}

float filter_controller_get_delay(const FilterController *controller) {
    if (!controller) return 0.0f;
    return controller->delay_compensation;
}

void filter_controller_set_delay_fine_tune(FilterController *controller, float tune) {
    if (!controller) return;
    controller->delay_fine_tune = tune;
}

float filter_controller_get_delay_fine_tune(const FilterController *controller) {
    if (!controller) return 0.0f;
    return controller->delay_fine_tune;
}

void filter_controller_reset(FilterController *controller) {
    if (!controller || !controller->filter) return;
    lms_filter_reset(controller->filter);
}
