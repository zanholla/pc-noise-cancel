/* 
 * Filter controller implementation
 * Manages filter operation and real-time controls
 */

#include <stdlib.h>
#include <string.h>
#include <math.h>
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
    
    /* Initialize waveform buffer */
    controller->waveform_buffer = NULL;
    controller->waveform_size = 0;
    controller->waveform_pos = 0;
    filter_controller_set_waveform_size(controller, 1024);
    
    /* Initialize loop mode */
    controller->loop_mode = 0;
    controller->loop_buffer = NULL;
    controller->loop_size = 0;
    controller->loop_start = 0;
    controller->loop_end = 0;
    
    /* Initialize search */
    controller->search_step = 0.1f;
    controller->best_error = 1e30f;
    controller->best_delay = 0.0f;
    
    return controller;
}

/* Free filter controller */
void filter_controller_destroy(FilterController *controller) {
    if (controller) {
        if (controller->filter) {
            lms_filter_destroy(controller->filter);
        }
        if (controller->waveform_buffer) {
            free(controller->waveform_buffer);
        }
        if (controller->loop_buffer) {
            free(controller->loop_buffer);
        }
        free(controller);
    }
}

/* Set waveform buffer size */
void filter_controller_set_waveform_size(FilterController *controller, int size) {
    if (!controller) return;
    
    if (controller->waveform_buffer) {
        free(controller->waveform_buffer);
    }
    
    controller->waveform_size = size;
    controller->waveform_pos = 0;
    controller->waveform_buffer = (float *)calloc(size, sizeof(float));
}

/* Get waveform data */
const float *filter_controller_get_waveform(FilterController *controller, int *size) {
    if (!controller || !controller->waveform_buffer) {
        *size = 0;
        return NULL;
    }
    *size = controller->waveform_size;
    return controller->waveform_buffer;
}

/* Update waveform with new samples */
void filter_controller_update_waveform(FilterController *controller, const float *data, int count) {
    if (!controller || !controller->waveform_buffer || !data) return;
    
    for (int i = 0; i < count; i++) {
        controller->waveform_buffer[controller->waveform_pos] = data[i];
        controller->waveform_pos = (controller->waveform_pos + 1) % controller->waveform_size;
    }
}

/* Enable loop mode */
void filter_controller_enable_loop_mode(FilterController *controller, int enabled) {
    if (!controller) return;
    controller->loop_mode = enabled;
    
    if (enabled && !controller->loop_buffer) {
        controller->loop_size = 44100;  /* 1 second at 44.1kHz */
        controller->loop_buffer = (float *)calloc(controller->loop_size, sizeof(float));
        controller->loop_start = 0;
        controller->loop_end = 0;
    }
}

/* Set loop buffer size */
void filter_controller_set_loop_size(FilterController *controller, int size) {
    if (!controller) return;
    
    if (controller->loop_buffer) {
        free(controller->loop_buffer);
    }
    
    controller->loop_size = size;
    controller->loop_buffer = (float *)calloc(size, sizeof(float));
    controller->loop_start = 0;
    controller->loop_end = 0;
}

/* Set loop range */
void filter_controller_set_loop_range(FilterController *controller, int start, int end) {
    if (!controller) return;
    
    if (start < 0) start = 0;
    if (end > controller->loop_size) end = controller->loop_size;
    if (start >= end) return;
    
    controller->loop_start = start;
    controller->loop_end = end;
}

/* Get loop mode status */
int filter_controller_get_loop_mode(const FilterController *controller) {
    if (!controller) return 0;
    return controller->loop_mode;
}

/* Start assisted search */
void filter_controller_start_search(FilterController *controller, float search_range, float step) {
    if (!controller) return;
    
    controller->search_step = step;
    controller->best_error = 1e30f;
    controller->best_delay = 0.0f;
}

/* Perform one step of assisted search */
int filter_controller_search_step(FilterController *controller, float reference, float error) {
    if (!controller) return 0;
    
    float current_error = fabsf(error);
    
    if (current_error < controller->best_error) {
        controller->best_error = current_error;
        controller->best_delay = controller->delay_fine_tune;
    }
    
    controller->delay_fine_tune += controller->search_step;
    
    if (controller->delay_fine_tune > controller->delay_compensation + controller->search_step * 100) {
        return 1;
    }
    
    return 0;
}

/* Get best delay found during search */
float filter_controller_get_best_delay(FilterController *controller) {
    if (!controller) return 0.0f;
    return controller->best_delay;
}

/* Cancel search and reset */
void filter_controller_cancel_search(FilterController *controller) {
    if (!controller) return;
    controller->delay_fine_tune = controller->best_delay;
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
    controller->best_error = 1e30f;
    controller->best_delay = 0.0f;
    controller->delay_fine_tune = 0.0f;
}
